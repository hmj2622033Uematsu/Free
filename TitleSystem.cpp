#include "TitleSystem.h"
#include "DxLib.h"

// コンストラクタ
TitleSystem::TitleSystem()
{
	titleSelect = 0;


	titleUpPrev = false;
	titleDownPrev = false;
	titleEnterPrev = false;

	startSelected = false;
	exitSelected = false;
}

// 更新
void TitleSystem::Update()
{
	startSelected = false;
	exitSelected = false;

	// キー入力
	bool upNow = CheckHitKey(KEY_INPUT_UP);
	bool downNow = CheckHitKey(KEY_INPUT_DOWN);
	bool enterNow = CheckHitKey(KEY_INPUT_RETURN);

	if (upNow && !titleUpPrev)
	{
		titleSelect--;
		if (titleSelect < 0) titleSelect = 1;
	}
	if (downNow && !titleDownPrev)
	{
		titleSelect++;
		if (titleSelect > 1) titleSelect = 0;
	}

	if (enterNow && !titleEnterPrev)
	{
		if (titleSelect == 0)
		{
			startSelected = true;
		}
		else if (titleSelect == 1)
		{
			exitSelected = true;
		}
	}

	titleUpPrev = upNow;
	titleDownPrev = downNow;
	titleEnterPrev = enterNow;
}

// 描画
void TitleSystem::Draw()
{
	ClearDrawScreen(); // 画面をクリアする

	// 画像

	// メニュー
	DrawString(400, 320, titleSelect == 0 ? "t 第一章" : "第一章", GetColor(255, 255, 255));

	DrawString(400, 370, titleSelect == 1 ? "t 終了" : "終了", GetColor(255, 255, 255));
}

// 第一章が選択されたか
bool TitleSystem::IsStartSelected()
{
	return startSelected;
}
// 終了が選択されたか
bool TitleSystem::IsExitSelected()
{
	return exitSelected;
}

// キー状態のリセット
void TitleSystem::ResetKeyState()
{
	titleUpPrev = CheckHitKey(KEY_INPUT_UP);
	titleDownPrev = CheckHitKey(KEY_INPUT_DOWN);
	titleEnterPrev = CheckHitKey(KEY_INPUT_RETURN);
}