#pragma once

#include "Scene.h"
#include "Button.h"
#include <string>

// タイトルのアニメーション
enum TitleAnim
{
	Anim_1,
	Anim_2,
	Anim_3,
	Anim_4,
	Anim_Max
};

// タイトルのボタン
enum TitleButtons
{
	TitleButton_end,
	TitleButton_setting,
	TitleButton_ingame,
	TitleButton_Max
};


// タイトルのクラス
class DW_Title : public SceneBase
{
public:
	// Title 中の毎フレームの処理
	Scene Update() override;

	// Title 中の描画処理
	void Draw() override;

	// Title の実体が作られたときに自動で実行される
	DW_Title();

	// Title の実体が破棄されたときに自動で実行される
	~DW_Title();
private:
	int BackGroundHandle;	// タイトルの背景画像を入れるハンドル
	int RainHandles[Anim_Max];	// タイトルの雨のアニメーションを入れるハンドル
	int TitleHandle;	// タイトルの画像を入れるハンドル
	int mx, my;	// マウスの位置

	// タイトルのボタンをまとめる配列
	ButtonBase* titlebuttons[TitleButton_Max];
};
