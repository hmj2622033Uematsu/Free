#pragma once

class MessageSystem
{
private:
	// メッセージを保存する配列
	static const int MAX_LINES = 146;
	const char* messageLines[MAX_LINES];

	int lineCount;
	int currentPage;

	bool enterKeyPrev;
	bool finished;

	bool eventTrigger = false;

	bool chapterEnd = false;

	bool openingMode = false;

	int openingBackgroundState = 0;

	bool endingMode = false;


	// メッセージを設定する補助関数
	void SetLines(const char* lines[], int count);
public:
	MessageSystem();

	// メッセージを設定
	void SetMessage(int place, int comandIndex, const char* targetName);

	bool IsEventTrigger();
	bool IsChapterEnd();

	// 更新
	void Update();
	// 描画
	void Draw();
	// ゲーム開始時の初期化
	void Reset();

	// メッセージ終了確認
	bool IsFinished();

	// オープニング
	void StartOpening();
	bool IsOpening();
	int GetOpeningBackgroundState();

	// エンディングメッセージ
	void StartEnding();
	bool IsEnding();
};