#pragma once

class TargetSystem
{
private:

	// 場所の状態
	int currentPlace;

	// 選択できる対象
	const char** targets;
	// 対象の数
	int targetCount;

	// 選択中の対象
	int selectTarget;

	// 前回のキー状態
	bool upKeyPrev;
	bool downKeyPrev;
	bool enterKeyPrev;
	bool escKeyPrev;

	// 決定・キャンセル状態
	bool decision;
	bool cancel;

public:
	// 
	TargetSystem();

	// 場所の変更
	void SetPlace(int place);
	int GetCurrentPlace();

	// コマンドに応じた対象を設定
	void SetTargets(int commandIndex, bool eventTrigger, bool TalkFinished);

	// 対象の更新
	void Update();

	// 対象の描画
	void Draw();

	// 状態のリセット
	void Reset();

	// 決定したか確認
	bool IsDecided();

	// キャンセルしたか確認
	bool IsCanceled();

	// 開始時の初期化
	void StartNewGame();

	// 選択中の対象番号を取得
	int GetSelectedTarget();

	// 選択中の対象名を取得
	const char* GetSelectedTargetName();
};

// 場所番号
enum
{
	PLACE_STATION,
	PLACE_WAITINGROOM,
	PLACE_OUTSIDE,
	PLACE_SHELTER
};