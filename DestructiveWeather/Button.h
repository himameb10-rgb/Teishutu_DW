#pragma once
#include "ButtonBase.h"

#pragma region タイトルとリザルトのボタンのdefine
#define TITLERESULT_BUTTONWIDTH 160	// タイトルとリザルトのボタンの横幅
#define TITLERESULT_BUTTONHEIGHT 32	// タイトルとリザルトのボタンの縦幅
#define TITLERESULT_BUTTONPOS_X (SCREENSIZE_X / 2) - (TITLERESULT_BUTTONWIDTH / 2)	// タイトルとリザルトのボタンのｘの位置(画面中央)
#define TITLERESULT_BUTTONSPACING 32	// タイトルとリザルトのボタン同士の間隔
#pragma endregion

#pragma region 設定画面のdefien
#define SETTING_BUTTONWIDTH 144	// 設定画面のボタンの幅
#define SETTING_BUTTONHEIGHT 32 // 設定画面のボタンの高さ
#pragma endregion

#pragma region リロールボタンのdefine
#define REROLLBUTTONPOS_X 500
#define REROLLBUTTONPOS_Y 100
#define REROLLBUTTONWIDTH 100
#define REROLLBUTTONHEIGHT 64
#pragma endregion

#pragma region 歯車ボタンのdefine
#define GOSETTINGBUTTON_POS_X 16	// 歯車ボタンのpositionのx
#define GOSETTINGBUTTON_POS_Y 16	// 歯車ボタンのpositionのy
#define GOSETTINGBUTTON_WIDTH 32	// 歯車ボタンの幅
#define GOSETTINGBUTTON_HEIGHT 32	// 歯車ボタンの高さ
#pragma endregion


#pragma region 絵が切り替わるタイプのシーンを変更するボタン
// ボタンの親クラスになるクラス
class ChangeScene_Change_Button : public ButtonBase
{
public:
	// ボタンの初期化
	ChangeScene_Change_Button(int Pos_x, int Pos_y, int width, int height, std::string text,int handle,int selectedhandle, Scene retur);
	// 毎フレームボタンの監視をする
	void Update() override;	

	void Draw();
	//ボタンのクリック処理
	void Clicked();

	Scene GetNowReturnScene() override;
protected:
	Scene Retur;	// クリック時の移動先のシーン
	Scene NowReturnScene;	// 今回返すシーン
};
#pragma endregion

#pragma region 絵が加わるタイプのシーンを変更するボタン
class ChangeScene_Add_Button : public ButtonBase
{
public:
	// ボタンの初期化
	ChangeScene_Add_Button(int Pos_x, int Pos_y, int width, int height, std::string text, int handle, int selectedhandle, Scene retur);
	// 毎フレームボタンの監視をする
	void Update() override;

	void Draw();
	//ボタンのクリック処理
	void Clicked();

	Scene GetNowReturnScene() override;
protected:
	Scene Retur;	// クリック時の移動先のシーン
	Scene NowReturnScene;	// 今回返すシーン
};
#pragma endregion

#pragma region 絵が加わるタイプのisSettingを切り替えるボタン
class ChangeSetting_Add_Button : public ButtonBase
{
public:
	ChangeSetting_Add_Button(int Pos_x, int Pos_y, int width, int height, std::string text, int handle, int selectedhandle);
	void Draw();
	void Clicked();
};
#pragma endregion

#pragma region 絵が切り替わるタイプのisSettingを切り替えるボタン
class ChangeSetting_Change_Button : public ButtonBase
{
public:
	ChangeSetting_Change_Button(int Pos_x, int Pos_y, int width, int height, std::string text, int handle, int selectedhandle);
	void Draw();
	void Clicked();
};
#pragma endregion

#pragma region リロールのボタン
class RerollButton : public ButtonBase
{
public:
	RerollButton(int Pos_x, int Pos_y, int width, int height, std::string text, int handle, int selectedhandle);
	void Draw();
	void Clicked();
private:
};
#pragma endregion

#pragma region 遊び方を開くボタン
class OpenHowPlayButton : public ButtonBase
{
public:
	OpenHowPlayButton(int Pos_x, int Pos_y, int width, int height, std::string text, int handle, int selectedhandle);
	void Draw();
	void Clicked();
private:
};
#pragma endregion

#pragma region 遊び方を閉じるボタン
class CloseHowPlayButton : public ButtonBase
{
public:
	CloseHowPlayButton(int Pos_x, int Pos_y, int width, int height, std::string text, int handle, int selectedhandle);
	void Draw();
	void Clicked();
private:
};
#pragma endregion

#pragma region 遊び方のスライドを進めるボタン
class AddHowPlayCountButton : public ButtonBase
{
public:
	AddHowPlayCountButton(int Pos_x, int Pos_y, int width, int height, std::string text, int handle, int selectedhandle);
	void Draw();
	void Clicked();
private:
};
#pragma endregion