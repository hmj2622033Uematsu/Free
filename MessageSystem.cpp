#include "DxLib.h"
#include "MessageSystem.h"
#include <string.h>

// 
MessageSystem::MessageSystem()
{
	lineCount = 0;
	currentPage = 0;

	enterKeyPrev = false;
	finished = true;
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
void MessageSystem::SetMessage(int commandIndex, const char* targetName)
{
	// コマンドと対象に応じて文章を変更
	if (commandIndex == 0) // 見る
	{
		if (strcmp(targetName, "駅のホーム") == 0) // 駅
		{
			const char* lines[] =
			{
				"雪が静かに降り注いでいる。"
			};
			SetLines(lines, 1);
		}
		else if (strcmp(targetName, "周囲の雪") == 0)
		{
			const char* lines[] =
			{
				"周囲は一面の銀世界だ。",
				"足跡一つない雪が広がっている。",
			};
			SetLines(lines, 2);
		}
		else if (strcmp(targetName, "待合室") == 0)
		{
			const char* lines[] =
			{
				"誰もいない静かな待合室だ。"
			};
			SetLines(lines, 1);
		}
		else if (strcmp(targetName, "ベンチ") == 0) // 待合室
		{
			const char* lines[] =
			{
				"どこにでもあるようなベンチだ。"
			};
			SetLines(lines, 1);
		}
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
	else if (commandIndex == 1) // 調べる
	{
		if (strcmp(targetName, "掲示板") == 0)
		{
			const char* lines[] =
			{
				"色褪せた紙が何枚も貼られている。",
				"",
				"",
				"そのほとんどは、文字が読めない。"
			};
			SetLines(lines, 4);
		}
		else if (strcmp(targetName, "古いベンチ") == 0)
		{
			const char* lines[] =
			{
				"深く雪が積もっている。"
			};
			SetLines(lines, 1);
		}
		else if (strcmp(targetName, "古い時計") == 0)
		{
			const char* lines[] =
			{
				"時計の針は止まっている。"
			};
			SetLines(lines, 1);
		}
	}
	else if (commandIndex == 2) // 話す
	{
		const char* lines[] =
		{
			"静かにこちらを見つめている。"
		};
		SetLines(lines, 1);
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
	if (finished)
	{
		const char* lines[] =
		{
			"何も起こらなかった。"
		};
		SetLines(lines, 1);
	}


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

// メッセージ終了確認
bool MessageSystem::IsFinished()
{
	return finished;
}