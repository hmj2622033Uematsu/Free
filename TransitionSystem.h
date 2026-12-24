#pragma once
#include "DxLib.h"

class TransitionSystem
{
private:
	// 演出の状態
	// 0 停止	1 暗転中	2 暗転して待機中	3 明転
	int transitionStep;

	// 暗転の濃さ
	int fadeAlpha;

	// 待機開始時刻
	int waitStart;

	// 待機時間(ミリ秒)
	int waitTime;

	// 暗転後の処理を実行したか
	bool actionTriggered;

public:
	TransitionSystem()
	{
		transitionStep = 0;
		fadeAlpha = 0;
		waitStart = 0;
		waitTime = 1500;
		actionTriggered = false;
	}

	// 画面遷移を開始
	void Start(int wait = 1500)
	{
		if (transitionStep != 0) return;

		transitionStep = 1;
		fadeAlpha = 0;
		waitTime = wait;
		actionTriggered = false;
	}

	// 演出を更新
	// 暗転後の待機が終わるとtrueを一度だけ返す
	bool Update()
	{
		// 暗転中
		if (transitionStep == 1)
		{
			fadeAlpha += 5;

			if (fadeAlpha >= 255)
			{
				fadeAlpha = 255;
				transitionStep = 2;
				waitStart = GetNowCount();
			}
		}
		// 暗転したまま待機
		else if (transitionStep == 2)
		{
			if (GetNowCount() - waitStart >= waitTime)
			{
				transitionStep = 3;

				if (!actionTriggered)
				{
					actionTriggered = true;
					return true;
				}
			}
		}
		// 明転中
		else if (transitionStep == 3)
		{
			fadeAlpha -= 5;

			if (fadeAlpha <= 0)
			{
				fadeAlpha = 0;
				transitionStep = 0;
			}
		}
		return false;
	}
	// 暗転画面を描画
	void Draw()
	{
		if (fadeAlpha <= 0) return;

		SetDrawBlendMode(DX_BLENDMODE_ALPHA, fadeAlpha);

		DrawBox(0, 0, 960, 640, GetColor(0, 0, 0), true);

		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}

	//演出中か確認
	bool IsActive()
	{
		return transitionStep != 0;
	}
	// 完全に暗転しているか確認
	bool IsBlack()
	{
		return fadeAlpha >= 255;
	}
	// 初期化
	void Reset()
	{
		transitionStep = 0;
		fadeAlpha = 0;
		waitStart = 0;
		waitTime = 1500;
		actionTriggered = false;
	}
};