#include "DxLib.h"
#include <cstring>
#include "CommandSystem.h"
#include "TargetSystem.h"
#include "MessageSystem.h"
#include "TitleSystem.h"
#include "TransitionSystem.h"

const int WIDTH = 960, HEIGHT = 640; // ウィンドウの幅と高さのピクセル数


int APIENTRY WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nCmdShow)
{
	SetWindowText("PANDORA"); // ウィンドウタイトル
	SetGraphMode(WIDTH, HEIGHT, 32); // ウィンドウの大きさとカラービット数の設定
	ChangeWindowMode(true); // ウィンドウモードで起動
	if (DxLib_Init() == -1) return -1; // ライブラリの初期化 エラーが起きたら終了
	SetBackgroundColor(0, 0, 0); // 背景色の指定
	SetDrawScreen(DX_SCREEN_BACK); // 描画面を裏画面にする

	// UI画像
	int frame = LoadGraph("image/UIFrame.png");

	// 背景画像
	int station = LoadGraph("image/Station.png");
	int waitingRoom = LoadGraph("image/WaitingRoom.png");
	int outside = LoadGraph("image/Outside.png");
	int shelter = LoadGraph("image/Shelter.png");
	int live = LoadGraph("image/LivingArea.png");
	int opHome = LoadGraph("image/opHome.png");
	int opYukino = LoadGraph("image/opYukino.png");
	int opShelter = LoadGraph("image/opShelter.png");
	int opStreet = LoadGraph("image/opStreet.png");
	int end1 = LoadGraph("image/end1.png");

	// キャラ
	int yukino = LoadGraph("image/Yukino.png");

	bool yukiFinished  = false; // 会話が終了したか
	bool yukiTalking = false; // 雪乃と会話中か


	// 最初の背景
	int backGroundHandle = outside;

	// インスタンス
	CommandSystem command;
	TargetSystem target;
	MessageSystem message;
	TitleSystem title;
	TransitionSystem transition;

	// 画面状態
	bool targetMode = false;
	bool messageMode = false;

	bool titleMode = true;
	bool toTitle = false; // タイトル画面へ戻る演出中か


	// 最後に決定した対象
	const char* selectedTargetName = nullptr;

	while (1) // メインループ
	{

		ClearDrawScreen(); // 画面をクリアする
		//オープニング中の背景切り替え
		if (message.IsOpening())
		{
			int stage = message.GetOpeningBackgroundState();

			if (stage == 0)backGroundHandle = opHome;
			else if (stage == 1)backGroundHandle = opYukino;
			else if (stage == 2)backGroundHandle = opShelter;
			else if (stage == 3)backGroundHandle = opStreet;
			else if (stage == 4)backGroundHandle = outside;
		}
		DrawExtendGraph(35, 30, 683, 438, backGroundHandle, true); // 背景を描画
		// 足跡確認後、待合室にいる場合のみ表示
		if (target.GetCurrentPlace() == PLACE_WAITINGROOM && message.IsEventTrigger() && !yukiFinished)
		{
			DrawExtendGraph(420, 150, 660, 450, yukino, true);
		}
		DrawGraph(0, 0, frame, true); // UIフレームを描画

		// タイトル画面
		if (titleMode)
		{
			title.Update();
			title.Draw();

			// 第一章
			if (title.IsStartSelected())
			{
				titleMode = false; // タイトル画面を終了

				// 現在地、選択状態を初期化
				target.StartNewGame();

				// コマンド選択を初期化
				command.StartNewGame();
				
				// メッセージを初期化
				message.Reset();

				// オープニング開始
				message.StartOpening();

				// 画面状態を初期化
				targetMode = false;
				messageMode = true;

				// 画面遷移状態
				transition.Reset();

				// 背景を初期位置に戻す
				backGroundHandle = outside;

				// 選択中の対象を解除
				selectedTargetName = nullptr;

				// 雪乃会話状態を初期化
				yukiTalking = false;
				yukiFinished = false;
			}

			// 終了
			if (title.IsExitSelected())
			{
				break;
			}

			ScreenFlip();
			WaitTimer(16);
			continue;
		}

		// メッセージ画面
		if (messageMode)
		{
			// メッセージ更新
			message.Update();

			// メッセージ描画
			message.Draw();

			// メッセージ終了
			if (message.IsFinished())
			{
				// 管理端末のイベントが終了した場合
				if (message.IsChapterEnd())
				{
					// 画面遷移を開始
					transition.Start(1500);
				}
				// エンディング文章が終了した場合
				else if (message.IsEnding())
				{
					messageMode = false;

					// タイトルへ戻る際暗転
					transition.Start(500);
					toTitle = true;

					command.ResetKeyState();
				}
				// オープニングが終了した場合
				else if (message.IsOpening())
				{
					messageMode = false;
					targetMode = false;

					// コマンドのキー状態をリセット
					command.ResetKeyState();
				}
				// 通常のメッセージが終了した場合
				else
				{
					messageMode = false;

					if (yukiTalking) // 雪乃会話したら
					{
						yukiTalking = false;
						yukiFinished = true;
					}
				}
			
				// コマンドシステムのキー状態をリセット
				command.ResetKeyState();
			}
		}
		else if (transition.IsActive()) // 暗転中は何も表示しない
		{
			// 何も表示しない
		}
		// コマンド画面
		else if (!targetMode)
		{
			// コマンド更新
			command.Update();

			// Enterで決定
			if (command.IsDecided())
			{
				// 選択したコマンドに対応する対象を設定
				target.SetTargets(command.GetSelectCommand(), message.IsEventTrigger(), yukiFinished);

				// 対象選択画面へ切り替え
				targetMode = true;

				// 前回の結果を消す
				selectedTargetName = nullptr;
			}

			// コマンド描画
			command.Draw();

			//// 前回決定した対象を表示
			//if (selectedTargetName != nullptr)
			//{
			//	DrawString(750, 300, selectedTargetName, GetColor(255, 255, 255));
			//}
		}
		// 対象選択画面
		else
		{
			// 対象更新
			target.Update();

			// Escでコマンド画面に戻る
			if (target.IsCanceled())
			{
				targetMode = false;

				// 対象システムの状態をリセット
				target.Reset();

				// コマンドシステムのキー状態をリセット
				command.ResetKeyState();
			}

			// Enterで対象決定
			if (target.IsDecided())
			{
				//選択した対象名を取得
				selectedTargetName = target.GetSelectedTargetName();

				// 移動の場合背景を変更
				if (command.GetSelectCommand() == 3)
				{
					if (strcmp(selectedTargetName, "駅のホーム") == 0)
					{
						backGroundHandle = station;
						target.SetPlace(PLACE_STATION);
					}
					else if (strcmp(selectedTargetName, "待合室") == 0)
					{
						backGroundHandle = waitingRoom;
						target.SetPlace(PLACE_WAITINGROOM);
					}
					else if (strcmp(selectedTargetName, "駅の外") == 0)
					{
						backGroundHandle = outside;
						target.SetPlace(PLACE_OUTSIDE);
					}
					else if (strcmp(selectedTargetName, "地下居住区") == 0)
					{
						backGroundHandle = shelter;
						target.SetPlace(PLACE_SHELTER);
					}
				}

				// 雪乃と会話
				if (strcmp(selectedTargetName, "白瀬雪乃") == 0)
				{
					yukiTalking = true;
				}


				// メッセージを設定
				message.SetMessage(target.GetCurrentPlace(), command.GetSelectCommand(), selectedTargetName);
			
				// メッセージ画面へ切り替え
				messageMode = true;
				targetMode = false;

				// 各システムの状態をリセット
				target.Reset();
				command.ResetKeyState();
			}
			target.Draw();

		}

		// 画面遷移の更新
		if (transition.IsActive())
		{
			if (transition.Update())
			{
				// 暗転後の待機が終わったらエンディング開始
				if (message.IsChapterEnd())
				{
					backGroundHandle = end1; // エンディング用の背景に変更

					message.StartEnding();
					command.ResetKeyState();
				}

				// タイトルへ行く際暗転
				if (toTitle)
				{
					titleMode = true;
					title.ResetKeyState();

					toTitle = false;
				}
			}
		}

		// 画面遷移の描画
		transition.Draw();

		ScreenFlip(); // 裏画面の内容を表画面に反映させる
		WaitTimer(16);
		if (ProcessMessage() == -1) break; // Windowsから情報を受け取りエラーが起きたら終了
		//if (CheckHitKey(KEY_INPUT_ESCAPE) == 1) break; // ESCキーが押されたら終了
	}
	DeleteGraph(frame); // 解放（リリース）解放してやったぜ恐怖からな
	DxLib_End(); // DXライブラリ使用の終了処理
	return 0; // ソフトの終了
}