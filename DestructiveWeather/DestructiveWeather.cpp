#include "DxLib.h"
#include "Publics.h"
#include "SceneManager.h"
#include "Player.h"
#include "Enemy.h"
#include "Button.h"
#include "Cards.h"
#include "CardManager.h"
#include "Setting.h"
#include "Sound.h"


// プログラムは WinMain から始まります
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	if (DxLib_Init() == -1)		// ＤＸライブラリ初期化処理
	{
		return -1;			// エラーが起きたら直ちに終了
	}

	ChangeWindowMode(FALSE);             // ウィンドウモードで起動

	SetGraphMode(SCREENSIZE_X, SCREENSIZE_Y, COLORBITDEPTH);         // 画面サイズ指定

	// 描画先を裏画面に設定
	SetDrawScreen(DX_SCREEN_BACK);

	SetMouseDispFlag(TRUE);	// マウスの有効化

	Sounds_Init();
	Player_Init();
	Enemies_Init();
	Setting_Init();
	CardManager_Init();

	SceneManager sceneManager;

	while (ProcessMessage() == 0)
	{
		int start = GetNowCount();

		ClearDrawScreen();

		if (!sceneManager.Run()) break;	// Scene::End 終了

		ScreenFlip();

		// 実行環境で処理フレームに差を出さないための処理
		{
			// 経過時間を測る
			int elapsed = GetNowCount() - start;
			// 16ms に満たないなら待つ
			if (elapsed < FRAME_TIME)
			{
				WaitTimer(FRAME_TIME - elapsed);
			}
		}
	}

	::DxLib_End();				// ＤＸライブラリ使用の終了処理
	return 0;	// ソフトの終了 
}