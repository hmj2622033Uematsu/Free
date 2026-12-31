#include "DxLib.h"
#include "MessageSystem.h"
#include "TargetSystem.h"
#include <string.h>

// (コンストラクタ
MessageSystem::MessageSystem()
{
	lineCount = 0;
	currentPage = 0;

	enterKeyPrev = false;
	finished = true;

	openingMode = false;
}

// メッセージを設定する補助関数
void MessageSystem::SetLines(const char* lines[], int count)
{
	lineCount = count;

	if (lineCount > MAX_LINES)
	{
		lineCount = MAX_LINES;
	}

	for (int i = 0; i < lineCount; i++)
	{
		messageLines[i] = lines[i];
	}

	currentPage = 0;
	finished = false;

	// 決定時のEnter長押しを防ぐ
	enterKeyPrev = CheckHitKey(KEY_INPUT_RETURN);
}

// メッセージを設定
void MessageSystem::SetMessage(int place, int commandIndex, const char* targetName)
{
	openingMode = false;

	// コマンドと対象に応じて文章を変更
	if (commandIndex == 0) // 見る
	{
		bool messageFound = false; // 既読

		// 駅のホームで見る
		if (place == PLACE_STATION)
		{
			if (strcmp(targetName, "線路") == 0)
			{
				const char* lines[] =
				{
					"雪に覆われている。"
				};
				SetLines(lines, 1);
				messageFound = true;
			}
			else if (strcmp(targetName, "周囲の雪") == 0)
			{
				const char* lines[] =
				{
					"周囲は一面の銀世界だ。"
				};
				SetLines(lines, 1);
			}
			else if (strcmp(targetName, "待合室") == 0)
			{
				const char* lines[] =
				{
					"誰もいない静かな待合室だ。"
				};
				SetLines(lines, 1);
			}
		}
		// 待合室で見る
		else if (place == PLACE_WAITINGROOM)
		{
			if (strcmp(targetName, "自販機") == 0)
			{
				const char* lines[] =
				{
					"古びた自動販売機が置かれている。",
					"",
					"",
					"外装は少し錆びつき、商品を照らすランプもいくつか消えている。"
				};
				SetLines(lines, 4);
			}
			else if (strcmp(targetName, "ベンチ") == 0)
			{
				const char* lines[] =
				{
					"どこにでもあるようなベンチだ。"
				};
				SetLines(lines, 1);
			}
			else if (strcmp(targetName, "時刻表") == 0)
			{
				const char* lines[] =
				{
					"古びた時刻表がぽつんと掲示されている。",
					"",
					"",
					"紙は凍り付き、端のほうは風雪によって破れかけている。",
					"記載された時刻の大半は雪や汚れで読み取れない。"
				};
				SetLines(lines, 5);
			}
		}
		// 駅の外でみる
		else if (place == PLACE_OUTSIDE)
		{
			if (strcmp(targetName, "雪に埋もれた道路") == 0)
			{
				const char* lines[] =
				{
					"道路は深い雪に覆われている。",
					"この先へ進むのは難しそうだ。"
				};
				SetLines(lines, 2);
			}
			else if (strcmp(targetName, "駅舎") == 0)
			{
				const char* lines[] =
				{
					"駅舎の窓は割れている。"
				};
				SetLines(lines, 1);
			}
		}
		// 地下居住区で見る
		else if (place == PLACE_SHELTER)
		{
			if (strcmp(targetName, "居住区の通路") == 0)
			{
				const char* lines[] =
				{
					"居住区の通路には、誰の声もない。",
					"いつも聞こえていた住民たちの声も聞こえない。"
				};
				SetLines(lines, 2);
			}
			else if (strcmp(targetName, "配給掲示板") == 0)
			{
				const char* lines[] =
				{
					"配給掲示板には、住民の名前が並んでいる。",
					"",
					""
				};
				SetLines(lines, 3);
			}
			else if (strcmp(targetName, "非常灯") == 0)
			{
				const char* lines[] =
				{
					"非常灯が弱々しく点滅している。",
					"施設の電力が不安定になっているようだ。"
				};
				SetLines(lines, 2);
			}
		}
	}
	else if (commandIndex == 1) // 調べる
	{
		// 駅で調べる
		if (place == PLACE_STATION)
		{
			if (strcmp(targetName, "駅名標") == 0)
			{
				const char* lines[] =
				{
					"駅名標には、白鷺駅と書かれている。",
					"",
					"",
					"文字の一部ははがれ、錆びついている。"
				};
				SetLines(lines, 4);
			}
			else if (strcmp(targetName, "雪の上の足跡") == 0)
			{
				if (!eventTrigger)
				{
					// 初回
					const char* lines[] =
					{
						"足跡を詳しく調べてみた。",
						"足跡は線路の方向へ続いている。",
						"しかし、その先を見てみると、",
						"足跡は線路の途中で突然途切れていた。",
						"",
						"",
						"今も雪が降り積もっているのに、ついさっきつけられたような足跡がある。"
					};
					SetLines(lines, 7);

					eventTrigger = true;
				}
				else
				{
					const char* lines[] =
					{
						"もう一度、足跡を調べてみた。",
						"やはり線路の途中で途切れている。"
					};
					SetLines(lines, 2);
				}
			}
			else if (strcmp(targetName, "古い時計") == 0)
			{
				const char* lines[] =
				{
					"時計は3時17分を指している。",
					"針は止まったまま、動く気配がない。"
				};
				SetLines(lines, 2);
			}
		}
		// 待合室で調べる
		else if (place == PLACE_WAITINGROOM)
		{
			if (strcmp(targetName, "自販機") == 0)
			{
				const char* lines[] =
				{
					"自動販売機の扉を調べてみた。",
					"電源は切れているが、内部に何か挟まっている。",
					"",
					"取り出すことはできそうにない。"
				};
				SetLines(lines, 4);
			}
			else if (strcmp(targetName, "掲示板") == 0)
			{
				const char* lines[] =
				{
					"古い掲示物の日付を確認した。",
					"どれも三年前の日付で止まっている。"
				};
				SetLines(lines, 2);
			}
			else if (strcmp(targetName, "時刻表") == 0)
			{
				const char* lines[] =
				{
					"時刻表を詳しく調べてみた。",
					"全ての列車に運休の印がついている。"
				};
				SetLines(lines, 2);
			}
		}
		// 駅の外
		else if (place == PLACE_OUTSIDE)
		{
			if (strcmp(targetName, "街灯") == 0)
			{
				const char* lines[] =
				{
					"街灯は少し点滅している。",
				};
				SetLines(lines, 1);
			}
			else if (strcmp(targetName, "雪に埋もれた看板") == 0)
			{
				const char* lines[] =
				{
					"看板の雪を払ってみた。",
					"かすれた文字で白鷺駅と書かれている。"
				};
				SetLines(lines, 2);
			}
		}
		// 地下居住区で調べる
		else if (place == PLACE_SHELTER)
		{
			if (strcmp(targetName, "配給掲示板") == 0)
			{
				const char* lines[] =
				{
					"掲示板を詳しく調べてみた。",
					"住民の名前の横には、配給済みの印がある。",
					"",
					"しかし、一部の住民の名前には印がついていない。"
				};
				SetLines(lines, 4);
			}
			else if (strcmp(targetName, "備蓄棚") == 0)
			{
				const char* lines[] =
				{
					"備蓄棚には食料が残されている。",
					"誰かが急いで立ち去ったように見える。"
				};
				SetLines(lines, 2);
			}
			else if (strcmp(targetName, "管理端末") == 0)
			{
				const char* lines[] =
				{
					"管理端末の画面はまだ点灯している。",
					"さらに、未確認のデータが一つ残っている。",
					"",
					"「零へ」",
					"「もしこのデータを見ているなら、もうここには誰もいないはずだ。」",
					"「南へ行け。地下にあるものを見つけろ。」",
					"「そして、彼女を信じるな。」",
					"",
					"",
					"「白瀬雪乃は、もう死んでいる。」"
				};
				SetLines(lines, 10);
				chapterEnd = true;
			}
		}
	}
	else if (commandIndex == 2) // 話す
	{
		if (strcmp(targetName, "白瀬雪乃") == 0)
		{
			const char* lines[] =
			{
				"零「...君は」",
				"",
				"",
				"少女「また会えたね」",
				"",
				"",
				"零「夢に出てきたのは君だったのか」",
				"",
				"",
				"少女「そうだよ」",
				"",
				"",
				"零「君は何者なんだ？」",
				"",
				"",
				"少女「白瀬雪乃」",
				"",
				"",
				"零「どうして俺の夢に出てきた？」",
				"",
				"",
				"雪乃「あなたが、ここへ来ることを知っていたから」",
				"",
				"",
				"零「未来が見えるのか？」",
				"",
				"",
				"雪乃「そうかもね。でも、未来は一つじゃない」",
				"雪乃はホームの先を見つめた。",
				"",
				"雪乃「この街で起きていることには理由がある。",
				"南にある研究施設へ行って」",
				"",
				"零「研究施設？」",
				"",
				"",
				"雪乃「そこに行けば、きっと分かる」",
				"",
				"",
				"零「君も一緒に来てくれないか？」",
				"",
				"",
				"雪乃「私は、ここにいなければならないの」",
				"",
				"",
				"零「どうして？」",
				"",
				"",
				"雪乃「......まだ、終わっていないから」",
				"雪乃は少しだけ笑った。",
				"",
				"雪乃「明日は、雪が止むよ」",
				"",
				"",
				"その言葉を最後に、彼女の姿は雪の中へ消えていった。",
				"",
				"",
				"零「待ってくれ！」",
				"返事はなかった。",
				"待合室には、零だけが残されていた。"
			};
			SetLines(lines, 60);
		}
	}
	else if (commandIndex == 3) // 移動
	{
		const char* lines[] =
		{
			"その場所へ移動した。。"
		};
		SetLines(lines, 1);
	}
	else if (commandIndex == 4) // 持ち物
	{
		const char* lines[] =
		{
			"それを手に取って眺めた。"
		};
		SetLines(lines, 1);
	}
	else if (commandIndex == 5) // 考える
	{
		const char* lines[] =
		{
			"ここで何が起こったのだろう...。"
		};
		SetLines(lines, 1);
	}

	// 該当する文章がなかった場合
	if (finished) // !messagefound
	{
		const char* lines[] =
		{
			"何も起こらなかった。"
		};
		SetLines(lines, 1);
	}


}

// オープニング開始
void MessageSystem::StartOpening()
{
	openingMode = true;
	openingBackgroundState = 0;

	const char* lines[] =
	{
		"暗闇の中、雪が降っている。",
		"どこまでも続く線路。人の気配がない駅のホーム。",
		"冬木零は、そこに一人で立っていた。",
		"？？？「やっと会えたね」",
		"",
		"背後から声がした。",
		"振り返ると、白いコートを着た少女が立っていた。", // 
		"銀色の髪。透き通るような白い肌。そして、どこか悲しそうな表情。",
		"",
		"零「.....誰だ?」",
		"",
		"",
		"少女は答えず、線路の向こうを指さした。",
		"",
		"そこには、人影が立っていた。",
		"少女「よく見て、あれは、あなたの未来だから」",
		"",
		"",
		"少女「それじゃあね」",
		"",
		"",
		"零「待て！」",
		"",
		"",
		"少女の姿が雪の中に溶けていく。",
		"その瞬間、駅の時計が大きな音を立てた。",
		"",
		"午前3時17分。",
		"",
		"",
		"零「...!」",
		"",
		"零は目を覚ました。",
		"2044年12月21日。", // 
		"午前7時42分。",
		"",
		"零「.....夢か」",
		"",
		"",
		"冬木零、17歳。",
		"かつて高校生だった彼は、現在、白鷺市の地下居住区で生活している。",
		"",
		"3年前、世界を襲った急激な寒冷化によって文明は崩壊した。",
		"雪は止むことなく降り続け、街の多くは氷に閉ざされた。",
		"",
		"零はベッドから起き上がり、机の上に置かれたノートを開いた。",
		"そこには、夢で見た光景が書き留められている。",
		"",
		"零「また、あの夢か...」",
		"",
		"",
		"零は時々、未来の出来事を夢に見る。",
		"ただし、その内容は曖昧で、必ずしも正確とは限らない。",
		"その時、ドアをたたく音がした。",
		"相沢「おーい、零。起きてるか？」",
		"",
		"",
		"零「起きてるよ」",
		"",
		"",
		"相沢「食道に来いよ。今日の配給、少し多いらしいぞ」",
		"",
		"",
		"相沢は20歳の元配送員で、零とはこの居住区で知り合った。",
		"",
		"",
		"零「今行く」",
		"",
		"零はノートを閉じ、部屋を出た。", // 
		"食堂には数十人の住民が集まっていた。",
		"暖房の効きは悪く、誰もが厚着をしている。",
		"",
		"相沢「最近、妙な噂が増えたよな」",
		"",
		"",
		"零「どんな？」",
		"",
		"",
		"相沢「南の監視塔に、誰もいないのに人影が見えるらしい」",
		"",
		"",
		"零は黙って食事をつづけた。",
		"壁に掛けられたカレンダーには、誰かの文字でこう書かれていた。",
		"",
		"「雪が止むまで、ここにいろ」",
		"",
		"",
		"零「...誰が書いたんだろう」",
		"",
		"",
		"相沢「さあな。昔からあった気がするけど」",
		"",
		"",
		"食事を終えた零は、外の様子を見ていく事にした。",
		"",
		"",
		"相沢「気をつけろよ。今日は吹雪が強い。」",
		"",
		"",
		"零「分かってる」", 
		"",
		"",
		"零は商店街へ向かった。", //
		"目的は発電機に使える部品を探すことだった。",
		"店のシャッターは閉じられ、道路には膝の高さまで雪が積もっている。",
		"しばらく歩くと、古い自動販売機が目に入った。",
		"ほとんどの商品は売り切れている。",
		"しかし、一番下の段に缶コーヒーが一本だけ残っていた。",
		"零「まだ動いているのか...?」",
		"",
		"",
		"零は缶を取り出した。",
		"賞味期限は2044年12月21日。今日の日付と同じだった。",
		"だが、缶の裏側には小さな文字が書かれていた。",
		"「ルルイエ　オデオン」",
		"",
		"",
		"零「...誰がこんなことを？」",
		"",
		"その時、無線機から声が聞こえた。",
		"相沢「零、聞こえるか？」",
		"",
		"",
		"零「聞こえるよ」",
		"",
		"",
		"相沢「すぐに戻ってこい。居住区で妙なことが起きてる」",
		"",
		"",
		"零「何があった？」",
		"",
		"",
		"相沢「いいから、早く戻れ！」",
		"",
		"通信が途切れた。",
		"零は缶コーヒーを持ったまま、居住区へ戻ることにした。",
		"",
		"",
		"居住区へ戻る途中、零は駅の前で足を止めた。", //
		"夢に出てきた駅だった。",
		"",
		"零「...ここだ」",
		"",
		"",
		"普段は立ち入ることのない古い駅。",
		"零はそこへ寄ることにした。"
	};
	SetLines(lines, 146);
}

// 更新
void MessageSystem::Update()
{
	if (finished)return;

	bool enterKeyNow = CheckHitKey(KEY_INPUT_RETURN);

	// Enterを押した瞬間だけ判定
	if (enterKeyNow && !enterKeyPrev)
	{
		int pageCount = (lineCount + 2) / 3;

		// 次のページがある場合
		if (currentPage + 1 < pageCount)
		{
			currentPage++;

			// オープニング背景の切り替え
			if (currentPage >= 2)
			{
				openingBackgroundState = 1; // 雪乃
			}
			if (currentPage >= 11)
			{
				openingBackgroundState = 2; // 地下居住区
			}
			if (currentPage >= 34)
			{
				openingBackgroundState = 3; // 商店街
			}
			if (currentPage >= 46)
			{
				openingBackgroundState = 4; // 駅
			}
		}
		// 最後のページなら終了
		else
		{
			finished = true;
		}
	}
	enterKeyPrev = enterKeyNow;
}

// 描画
void MessageSystem::Draw()
{
	if (finished)return;

	// 現在のページのメッセージ表示
	int startLine = currentPage * 3;

	for (int i = 0; i < 3; i++)
	{
		int lineIndex = startLine + i;

		if (lineIndex < lineCount)
		{
			DrawString(60, 485 + i * 28, messageLines[lineIndex], GetColor(255, 255, 255));
		}
	}

	// 操作説明
	int pageCount = (lineCount + 2) / 3;

	if (currentPage + 1 < pageCount)
	{
		DrawString(560, 575, "ENTER: 進む", GetColor(255, 255, 255));
	}
	else
	{
		DrawString(560, 575, "ENTER: 閉じる", GetColor(255, 255, 255));
	}
}

// ゲーム開始時の初期化
void MessageSystem::Reset()
{
	for (int i = 0; i < MAX_LINES; i++)
	{
		messageLines[i] = nullptr;
	}

	lineCount = 0;
	currentPage = 0;

	enterKeyPrev = false;
	finished = false;

	eventTrigger = false;
	chapterEnd = false;
	openingMode = false;
	endingMode = false;
}

// メッセージ終了確認
bool MessageSystem::IsFinished()
{
	return finished;
}

// イベント
bool MessageSystem::IsEventTrigger()
{
	return eventTrigger;
}

// 終わる
bool MessageSystem::IsChapterEnd()
{
	return chapterEnd;
}

// エンディング文章を開始
void MessageSystem::StartEnding()
{
	const char* lines[] =
	{
		"零は一晩すると、居住区を出た。",
		"",
		"",
		"雪は降っていない。",
		"昨日までの雪が嘘のように、街は静まり返っていた。",
		"",
		"雪乃は何者なのか。",
		"なぜ自分の夢に現れるのか。",
		"そして、地下居住区に何があったのか。",
		"答えは南の研究施設にあると信じ、",
		"零は歩き出した。"
	};

	endingMode = true;
	chapterEnd = false;

	SetLines(lines, 11);

	// enterキーの連続入力を防ぐ
	enterKeyPrev = true;
}

// エンディング中か確認
bool MessageSystem::IsEnding()
{
	return endingMode;
}

// オープニング中か確認
bool MessageSystem::IsOpening()
{
	return openingMode;
}

// 背景画像を返す
int MessageSystem::GetOpeningBackgroundState()
{
	return openingBackgroundState;
}