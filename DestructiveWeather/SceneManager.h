#pragma once

#include "Scene.h"
#include "Publics.h"


class SceneManager
{
public:
	// SceneManagerの実体がつくられたときに呼ばれる
	SceneManager();
	// SceneManagerの実体が破棄されたときに呼ばれる
	~SceneManager();
	// 現在のシーンの処理、描画をwinMainに伝える
	bool Run();
	// 現在シーンの取得
	Scene GetNowScene();

private:
	Scene currentID;	// 現在のenum class Sceneの状態を保存
	SceneBase* currentScene;	// シーンの実体を格納する変数
	SceneBase* backgroundScene;	// 設定画面の背景を保存する変数（nullptrのときは背景なし）
	
	// シーンの切り替え処理
	void ChangeScene(Scene next);
};
