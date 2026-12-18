#include "DxLib.h"
#include "SceneManager.h"
#include "Publics.h"
#include "DW_InGame.h"
#include "DW_Title.h"
#include "Cards.h"
#include "Enemy.h"
#include "Player.h"
#include "DW_Result.h"
#include "Setting.h"
#include "CardManager.h"

/******************************************************************************
* @fn SceneManager::SceneManager
* @brief SceneManagerの実体がつくられたときに呼ばれる
* @return なし
* @detail ゲーム開始時、SceneManagerの実体が作られたタイミングで Scene を Start にする
******************************************************************************/
SceneManager::SceneManager()
{
	currentID = Scene::Title;
	currentScene = nullptr;	// コンパイルエラー起こさないための nullptr
	ChangeScene(Scene::Title);
}

/******************************************************************************
* @fn SceneManager::~SceneManager
* @brief SceneManagerの実体が破棄されたときに呼ばれる
* @return なし
* @detail ゲーム終了時、SceneManagerの実体が破棄されるタイミングで確保していたメモリを開放する
******************************************************************************/
SceneManager::~SceneManager()
{
	delete currentScene;	// メモリ開放
	currentScene = nullptr;
}

/******************************************************************************
* @fn SceneManager::Run
* @brief 現在のシーンの処理、描画をwinMainに伝える
* @return true or false  (trueの場合ゲームの実行が終了する)
* @detail 現在シーンの処理、描画とシーンの切り替えがまとめられてる。winMainのループ内にはこれだけ書いとけばすべての処理が実行される
******************************************************************************/
bool SceneManager::Run()
{
	// 現在シーンを取得する
	NowScene = GetNowScene();

	// マウスからの入力を取得
	Input_Update();

	Scene next;

	// 1. Updateを呼んで戻り値を受け取る
	if (isSetting) next = Setting_Update();
	else next = currentScene->Update();

	if (next == Scene::End) return false;
	// 2. シーンが変わっていたら切り替える
	if (next != currentID) ChangeScene(next);

	// 3. Drawを呼ぶ
	currentScene->Draw();

	if (isSetting) Setting_Draw();
	
	return true;
}

/******************************************************************************
* @fn SceneManager::ChangeScene
* @brief シーンの切り替え処理
* @return なし
* @detail シーンの切り替えに必要な、メモリの開放、取得を行う
******************************************************************************/
void SceneManager::ChangeScene(Scene next)
{
	// 1. 古いシーンを解放する
	delete currentScene;
	// 2. currentIDを更新する
	currentID = next;
	NowScene = GetNowScene();
	// 3. nextに応じて新しいシーンをnewで生成する（後で）
	switch (next)
	{
	case Scene::Title:
		SetMouseDispFlag(TRUE);
		currentScene = new DW_Title();
		Stop_AllSound();
		Play_BGM(Sounds::TitleBGM, 75.0f);
		Play_BGM(Sounds::RainSoundBGM, 50.0f);
		break;
	case Scene::InGame:
		SetMouseDispFlag(TRUE);
		for (int i = 0; i < Enemies_Max; i++) enemies[i]->Enemy_Reset();		
		player->Player_Reset();
		Publics_Reset();
		Enemies_Reset();
		Stop_AllSound();
		Play_BGM(Sounds::InGameBGM, 25.0f);
		Candidate_Select();
		currentScene = new DW_InGame();
		break;
	case Scene::Result:
		SetMouseDispFlag(TRUE);
		Stop_AllSound();
		if (isCleared)
		{
			Play_BGM(Sounds::RainSoundBGM, 50.0f);
			Play_BGM(Sounds::Wind_Sound, 30.0f);
			Play_BGM(Sounds::Result_WinBGM, 75.0f);
		}
		else
		{
			Play_BGM(Sounds::Result_LoseBGM, 75.0f);
		}
		currentScene = new DW_Result();
		break;
	case Scene::End:
		break;
	}
}

/******************************************************************************
* @fn SceneManager::GetNowScene
* @brief 現在シーンの取得
* @return 現在シーン
* @detail 
******************************************************************************/
Scene SceneManager::GetNowScene()
{
	return currentID;
}