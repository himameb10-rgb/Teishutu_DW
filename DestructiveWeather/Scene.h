#pragma once
#include "DxLib.h"

enum class Scene
{
	Title,
	InGame,
	Setting,
	Result,
	End,
	None
};

class SceneManager;		// AにはBがいる BにはAがいる　循環インクルードを防ぐためのクラス宣言

class SceneBase
{
public:
	virtual Scene Update() = 0;	// [純粋仮想関数], = 0 と書くことで必ず実装しなければならない
	virtual void Draw() = 0;
	virtual ~SceneBase() {}	// デスストラクタ
};