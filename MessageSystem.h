#pragma once

class MessageSystem
{
private:
	const char* currentMessage;

	bool enterKeyPrev;
	bool finished;

public:
	MessageSystem();

	// メッセージを設定
	void SetMessage(int comandIndex, const char* targetName);

	// 更新
	void Update();
	// 描画
	void Draw();

	// メッセージ終了確認
	bool IsFinished();
};