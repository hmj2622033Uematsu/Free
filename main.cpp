#include "DxLib.h"
#include <cstring>
#include "CommandSystem.h"
#include "TargetSystem.h"
#include "MessageSystem.h"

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

	// 画面状態
	bool targetMode = false;
	bool messageMode = false;

	// 最後に決定した対象
	const char* selectedTargetName = nullptr;

	while (1) // メインループ
	{

		ClearDrawScreen(); // 画面をクリアする
		DrawExtendGraph(35, 30, 683, 438, backGroundHandle, true); // 背景を描画
		// 足跡確認後、待合室にいる場合のみ表示
		if (target.GetCurrentPlace() == PLACE_WAITINGROOM && message.IsEventTrigger() && !yukiFinished)
		{
			DrawExtendGraph(420, 150, 660, 450, yukino, true);
		}
		DrawGraph(0, 0, frame, true); // UIフレームを描画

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
				messageMode = false;
				
				if (yukiTalking)
				{
					yukiTalking = false;
					yukiFinished = true;
				}

				// コマンドシステムのキー状態をリセット
				command.ResetKeyState();
			}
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
			//	DrawString(30, 410, selectedTargetName, GetColor(255, 255, 255));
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

				// 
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

		ScreenFlip(); // 裏画面の内容を表画面に反映させる
		WaitTimer(16);
		if (ProcessMessage() == -1) break; // Windowsから情報を受け取りエラーが起きたら終了
		//if (CheckHitKey(KEY_INPUT_ESCAPE) == 1) break; // ESCキーが押されたら終了
	}
	DeleteGraph(frame); // 解放（リリース）解放してやったぜ恐怖からな
	DxLib_End(); // DXライブラリ使用の終了処理
	return 0; // ソフトの終了
}