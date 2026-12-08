#include "DxLib.h"
#include "TargetSystem.h"

// 対象一覧

// 0 見る
const char* lookTargets[] =
{
	"駅のホーム",
	"周囲の雪",
	"待合室"
};

// 1 調べる
const char* searchTargets[] =
{
	"掲示板",
	"古いベンチ",
	"古い時計"
};

// 2 話す
const char* talkTargets[] =
{
	"幸"
};

// 3 移動
const char* moveTargets[] =
{
	"待合室",
	"駅"
};

// 4 持ち物
const char* itemTargets[] =
{
	"懐中時計",
	"宛先"
};

// 5 考える
const char* thinkTargets[] =
{
	"この駅について",
	"幸について"
};

// 待合室で見る
const char* waitingRoomLookTargets[] =
{
	"自販機",
	"ベンチ",
	"時刻表"
};
// 駅で見る
const char* stationLookTargets[] =
{
	"駅のホーム",
	"周囲の雪",
	"待合室"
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

	currentPlace = PLACE_STATION;
}

// 対象を設定
void TargetSystem::SetTargets(int commandIndex)
{
	selectTarget = 0;

	switch (commandIndex)
	{
	case 0:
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
		}
		break;

	case 1:
		targets = searchTargets;
		targetCount = 3;
		break;

	case 2:
		targets = talkTargets;
		targetCount = 1;
		break;

	case 3:
		targets = moveTargets;
		targetCount = 2;
		break;

	case 4:
		targets = itemTargets;
		targetCount = 2;
		break;

	case 5:
		targets = thinkTargets;
		targetCount = 2;
		break;
		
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