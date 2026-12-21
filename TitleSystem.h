#pragma once

class TitleSystem
{
private:
	int titleSelect;

	bool titleUpPrev = false;
	bool titleDownPrev = false;
	bool titleEnterPrev = false;

	bool startSelected;
	bool exitSelected;

public:
	TitleSystem();

	// 更新
	void Update();

	// 描画
	void Draw();

	// 選択結果
	bool IsStartSelected();
	bool IsExitSelected();

	// キー状態のリセット
	void ResetKeyState();
};