#include "DxLib.h"
#include "MessageSystem.h"
#include <string.h>

MessageSystem::MessageSystem()
{
	currentMessage = "";
	enterKeyPrev = false;
	finished = true;
}

// メッセージを設定
void MessageSystem::SetMessage(int commandIndex, const char* targetName)
{
	finished = false;

	// Enterキーの長押し防止
	enterKeyPrev = CheckHitKey(KEY_INPUT_RETURN);

	// コマンドと対象に応じて文章を変更
	if (commandIndex == 0) // 見る
	{
		if (strcmp(targetName, "駅のホーム") == 0) currentMessage = "雪が静かに降り続けている。";
		else if (strcmp(targetName, "周囲の雪") == 0) currentMessage = "一面が白い雪に覆われている。";
		else if (strcmp(targetName, "待合室") == 0) currentMessage = "誰もいない静かな待合室だ。";
	}
	else if (commandIndex == 1) // 調べる
	{
		if (strcmp(targetName, "掲示板") == 0) currentMessage = "古い掲示物が残されている。";
		else if (strcmp(targetName, "ベンチ") == 0) currentMessage = "薄く雪が積もっている。";
		else if (strcmp(targetName, "古い時計") == 0) currentMessage = "時計の針は止まっている";
	}
	else if (commandIndex == 2) // 話す
	{
		currentMessage = "彼女は静かにこちらを見つめている。";
	}
	else if (commandIndex == 3) // 移動
	{
		currentMessage = "その場所へ移動した。";
	}
	else if (commandIndex == 4) // 持ち物
	{
		currentMessage = "それを手に取って眺めた。";
	}
	else if (commandIndex == 5) // 考える
	{
		currentMessage = "ここで何が起きたのだろう...";
	}

	// 該当する文章がなかった場合
	if (currentMessage == "")
	{
		currentMessage = "何も起こらなかった。";
	}


}

// 更新
void MessageSystem::Update()
{
	if (finished)return;

	bool enterKeyNow = CheckHitKey(KEY_INPUT_RETURN);

	if (enterKeyNow && !enterKeyPrev)
	{
		finished = true;
	}
	enterKeyPrev = enterKeyNow;
}

// 描画
void MessageSystem::Draw()
{
	if (finished)return;

	// メッセージウィンドウ
	DrawBox(0, 400, 960, 640, GetColor(20, 30, 42), true);

	// メッセージ表示
	DrawString(30, 440, currentMessage, GetColor(255, 255, 255));

	// 説明
	DrawString(820, 590, "Enter: 進む", GetColor(180, 180, 180));
}

// メッセージ終了確認
bool MessageSystem::IsFinished()
{
	return finished;
}