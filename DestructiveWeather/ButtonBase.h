#pragma once
#include "Publics.h"
#include <string>

// ボタンの親クラスになるクラス
class ButtonBase
{
public:
	// ボタンの初期化
	ButtonBase(int Pos_x, int Pos_y, int width, int height, std::string text, int handle, int selectedhandle);
	// 毎フレームボタンの監視をする
	virtual void Update();
	// ボタンの描画
	virtual void Draw() = 0;

	virtual Scene GetNowReturnScene();
protected:
	//ボタンのクリック処理
	virtual void Clicked() = 0;
	void ChangeDraw();
	void AddDraw();
	void StringDraw();

	int ButtonHandle;	// 通常時のボタンの画像ハンドル
	int ButtonSelectedHandle;	// 選択されているときのボタンの画像ハンドル

	bool selected;	// このボタンが選択されているかのフラグ

	int x;	// ボタンの左上のx
	int y;	// ボタンの左上のy
	int w;	// ボタンの幅
	int h;	// ボタンの高さ
	std::string txt;	// ボタンのテキスト

	int mx, my;	// マウスの位置を保存する
	bool clicked;	// このボタンの上でクリックしたかのフラグ
};