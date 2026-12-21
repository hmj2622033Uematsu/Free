#include "DxLib.h"
#include "TargetSystem.h"

// 対象一覧

//// 0 見る
//const char* lookTargets[] =
//{
//	"駅のホーム",
//	"周囲の雪",
//	"待合室"
//};
//
//// 1 調べる
//const char* searchTargets[] =
//{
//	"掲示板",
//	"古いベンチ",
//	"古い時計"
//};

// 話す
const char* talkTargets[] =
{
	"白瀬雪乃"
};

// 駅のホームから移動
const char* stationMoveTargets[] =
{
	"待合室",
	"駅の外"
};
// 待合室から移動
const char* waitingRoomMoveTargets[] =
{
	"駅のホーム",
	"駅の外"
};
// イベント前駅の外から移動
const char* outsideMoveTargetsBefore[] =
{
	"待合室",
	"駅のホーム"
};
// イベント後駅の外から移動
const char* outsideMoveTargetsAfter[] =
{
	"待合室",
	"駅のホーム",
	"地下居住区"
};
//
//// 4 持ち物
//const char* itemTargets[] =
//{
//	"懐中時計",
//	"宛先"
//};
//
//// 5 考える
//const char* thinkTargets[] =
//{
//	"この駅について",
//	"幸について"
//};

// 待合室で見る
const char* waitingRoomLookTargets[] =
{
	"自販機",
	"ベンチ",
	"時刻表"
};
// 待合室で調べる
const char* waitingRoomSearchTargets[] =
{
	"自販機",
	"掲示板",
	"時刻表"
};
// 駅で見る
const char* stationLookTargets[] =
{
	"線路",
	"周囲の雪",
	"待合室"
};
// 駅で調べる
const char* stationSearchTargets[] =
{
	"駅名標",
	"雪の上の足跡",
	"古い時計"
};
// 駅の外で見る
const char* outsideLookTargets[] =
{
	"雪に埋もれた道路",
	"駅舎"
};
// 駅の外で調べる
const char* outsideSearchTargets[] =
{
	"雪に埋もれた看板",
	"街灯"
};
// 地下居住区で見る
const char* shelterLookTargets[] =
{
	"居住区の通路",
	"配給掲示板",
	"非常灯"
};
// 地下居住区で調べる 
const char* shelterSearchTargets[] =
{
	"配給掲示板",
	"備蓄棚",
	"管理端末"
};

// コンストラクタ
TargetSystem::TargetSystem()
{
	targets = nullptr;

	targetCount = 0;
	selectTarget = 0;

	upKeyPrev = false;
	downKeyPrev = false;
	enterKeyPrev = false;
	escKeyPrev = false;

	decision = false;
	cancel = false;

	currentPlace = PLACE_OUTSIDE; // 初期位置
}

// 対象を設定
void TargetSystem::SetTargets(int commandIndex, bool eventTrigger, bool TalkFinished)
{
	selectTarget = 0;

	switch (commandIndex)
	{
	case 0: // 見る
		// 現在地によって対象を変更
		switch (currentPlace)
		{
		case PLACE_STATION:
			targets = stationLookTargets;
			targetCount = 3;
			break;

		case PLACE_WAITINGROOM:
			targets = waitingRoomLookTargets;
			targetCount = 3;
			break;
		case PLACE_OUTSIDE:
			targets = outsideLookTargets;
			targetCount = 2;
			break;
		case PLACE_SHELTER:
			targets = shelterLookTargets;
			targetCount = 3;
			break;
		}
		break;

	case 1: // 調べる
		switch (currentPlace)
		{
		case PLACE_STATION:
			targets = stationSearchTargets;
			targetCount = 3;
			break;

		case PLACE_WAITINGROOM:
			targets = waitingRoomSearchTargets;
			targetCount = 3;
			break;
		case PLACE_OUTSIDE:
			targets = outsideSearchTargets;
			targetCount = 2;
			break;
		case PLACE_SHELTER:
			targets = shelterSearchTargets;
			targetCount = 3;
			break;
		}
		break;

	case 2: // 話す
		if (currentPlace == PLACE_WAITINGROOM && eventTrigger && !TalkFinished)
		{
			// 足跡イベントを見た後、待合室に現れる
			targets = talkTargets;
			targetCount = 1;
		}
		else
		{
			// まだ誰もいない
			targets = nullptr;
			targetCount = 0;
		}
		break;

	case 3: // 移動
		switch (currentPlace)
		{
		case PLACE_STATION:
			targets = stationMoveTargets;
			targetCount = 2;
			break;

		case PLACE_WAITINGROOM:
			targets = waitingRoomMoveTargets;
			targetCount = 2;
			break;
		case PLACE_OUTSIDE:
			if (TalkFinished)
			{
				targets = outsideMoveTargetsAfter;
				targetCount = 3;
			}
			else
			{
				// 会話終了前
				targets = outsideMoveTargetsBefore;
				targetCount = 2;
			}
			break;
		}
		break;

	//case 4:
	//	targets = itemTargets;
	//	targetCount = 2;
	//	break;

	//case 5:
	//	targets = thinkTargets;
	//	targetCount = 2;
	//	break;
		
	default:
		targets = nullptr;
		targetCount = 0;
		break;

		//画面切り替え直後の連続入力を防止
		upKeyPrev = CheckHitKey(KEY_INPUT_UP);
		downKeyPrev = CheckHitKey(KEY_INPUT_DOWN);
		escKeyPrev = CheckHitKey(KEY_INPUT_ESCAPE);

		// enterキーの連続入力を防ぐ
		enterKeyPrev = true;
		
		// 状態を初期化
		cancel = false;
		decision = false;
	}
}

// 対象の更新
void TargetSystem::Update()
{
	decision = false;

	bool upKeyNow = CheckHitKey(KEY_INPUT_UP);
	bool downKeyNow = CheckHitKey(KEY_INPUT_DOWN);
	bool enterKeyNow = CheckHitKey(KEY_INPUT_RETURN);
	bool escKeyNow = CheckHitKey(KEY_INPUT_ESCAPE);

	// 上キー
	if (upKeyNow && !upKeyPrev) // 連続入力を防ぐ
	{
		selectTarget--;
		if (selectTarget < 0)
		{
			selectTarget = targetCount - 1;
		}
	}
	// 左キー
	if (downKeyNow && !downKeyPrev)
	{
		selectTarget++;
		if (selectTarget >= targetCount)
		{
			selectTarget = 0;
		}
	}
	// Enterキー
	if (enterKeyNow && !enterKeyPrev)
	{
		decision = true;
	}
	// ESCキー
	if (escKeyNow && !escKeyPrev)
	{
		cancel = true;
	}

	// キー状態を保存
	
	upKeyPrev = upKeyNow;
	downKeyPrev = downKeyNow;
	enterKeyPrev = enterKeyNow;
	escKeyPrev = escKeyNow;
}

// 対象の描画
void TargetSystem::Draw()
{
	// タイトル
	DrawString(55, 465, "TARGET", GetColor(180, 210, 230));

	// 対象一覧
	for (int i = 0; i < targetCount; i++)
	{
		// 縦に表示
		int x = 50;
		int y = 490 + i * 35;

		unsigned int color;

		if (i == selectTarget)
		{
			color = GetColor(0, 175, 204);
		}
		else
		{
			color = GetColor(255, 255, 255);
		}

		DrawString(x, y, targets[i], color);

		// 操作説明
		DrawString(480, 475, "↑↓ : 選択", GetColor(180, 210, 230));
		DrawString(480, 500, "ENTER : 決定", GetColor(180, 210, 230));
		DrawString(480, 525, "ESC : 戻る", GetColor(180, 210, 230));
	}
};

// キャンセル状態をリセット
void TargetSystem::Reset()
{
	cancel = false;
	decision = false;

	// キー状態もリセット
	upKeyPrev = CheckHitKey(KEY_INPUT_UP);
	downKeyPrev = CheckHitKey(KEY_INPUT_DOWN);
	escKeyPrev = CheckHitKey(KEY_INPUT_ESCAPE);
	// enterキーの連続入力を防ぐ
	enterKeyPrev = true;
}

// 開始時の初期化
void TargetSystem::StartNewGame()
{
	// 開始地点
	currentPlace = PLACE_OUTSIDE;

	// 対象選択状態をリセット
	Reset();
}

// 決定確認
bool TargetSystem::IsDecided()
{
	return decision;
}
// キャンセル確認
bool TargetSystem::IsCanceled()
{
	return cancel;
}
// 選択中の対象番号
int TargetSystem::GetSelectedTarget()
{
	return selectTarget;
}

// 選択中の対象名
const char* TargetSystem::GetSelectedTargetName()
{
	if (targets == nullptr || targetCount == 0)
	{
		return "";
	}

	return targets[selectTarget];
}

// 場所を変更
void TargetSystem::SetPlace(int place)
{
	currentPlace = place;
}
int TargetSystem::GetCurrentPlace() // 現在地を取得
{
	return currentPlace;
}