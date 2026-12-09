#pragma once

class MessageSystem
{
private:
	// メッセージを保存する配列
	static const int MAX_LINES = 100;
	const char* messageLines[MAX_LINES];

	int lineCount;
	int currentPage;

	bool enterKeyPrev;
	bool finished;

	bool eventTrigger = false;

	// メッセージを設定する補助関数
	void SetLines(const char* lines[], int count);
public:
	MessageSystem();

	// メッセージを設定
	void SetMessage(int place, int comandIndex, const char* targetName);

	bool IsEventTrigger();

	// 更新
	void Update();
	// 描画
	void Draw();

	// メッセージ終了確認
	bool IsFinished();
};