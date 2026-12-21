#include "DxLib.h"
#include "CommandSystem.h"

void CommandSystem::Update()
{
	decision = false;

	// 左キー
	bool leftKeyNow = CheckHitKey(KEY_INPUT_LEFT);

	if (leftKeyNow && !leftKeyPrev) // 連続入力を防ぐ
	{
		selectCommand--;
		if (selectCommand < 0)
		{
			selectCommand = CommandCount - 1;
		}
	}
	// 右キー
	bool rightKeyNow = CheckHitKey(KEY_INPUT_RIGHT);
	if (rightKeyNow && !rightKeyPrev)
	{
		selectCommand++;
		if (selectCommand >= CommandCount)
		{
			selectCommand = 0;
		}
	}

	// Enterキー
	bool enterKeyNow = CheckHitKey(KEY_INPUT_RETURN);
	if (enterKeyNow && !enterKeyPrev)
	{
		decision = true;
	}

	// キー状態を保存
	leftKeyPrev = leftKeyNow;
	rightKeyPrev = rightKeyNow;
	enterKeyPrev = enterKeyNow;
}

void CommandSystem::Draw()
{
	// コマンドタイトル
	DrawString(55, 465, "COMMAND", GetColor(180, 210, 230));

	// コマンドを描画
	for (int i = 0; i < CommandCount; i++)
	{
		//３列２行
		int x = 60 + (i % 3) * 200;
		int y = 500 + (i / 3) * 45;

		//選択中の色
		unsigned int color;


		if (i == selectCommand)
		{
			color = GetColor(0, 175, 204);
		}
		else
		{
			color = GetColor(255, 255, 255);
		}

		// コマンド文字
		DrawString(x, y, commands[i], color);
	}
	// 操作説明
	DrawString(550, 575, "←→ : 選択", GetColor(255, 255, 255));
}

void CommandSystem::ResetKeyState() // キー状態のリセット
{
	//enterKeyPrev = CheckHitKey(KEY_INPUT_RETURN);
	leftKeyPrev = CheckHitKey(KEY_INPUT_LEFT);
	rightKeyPrev = CheckHitKey(KEY_INPUT_RIGHT);

	// enterキーの連続入力を防ぐ
	enterKeyPrev = true;
}

// 開始時の初期化
void CommandSystem::StartNewGame()
{
	selectCommand = 0;
	decision = false;
	ResetKeyState();
}

// 選択中のコマンドを取得
int CommandSystem::GetSelectCommand()
{
	return selectCommand;
}

// コマンド決定の確認
bool CommandSystem::IsDecided()
{
	return decision;
}