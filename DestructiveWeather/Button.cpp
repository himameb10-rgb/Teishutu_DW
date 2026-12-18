#include "Button.h"
#include "DxLib.h"
#include "Publics.h"
#include "CardManager.h"
#include "Setting.h"

#pragma region 絵が切り替わるタイプのシーンを変更するボタンの関数
/******************************************************************************
* @fn ButtonBase::ButtonBase
* @brief ボタンの実体が作られたときに自動で実行される
* @return なし
* @detail 引数で受け取った情報を変数に保存する
******************************************************************************/
ChangeScene_Change_Button::ChangeScene_Change_Button(int Pos_x, int Pos_y, int width, int height, std::string text, int handle, int selectedhandle, Scene retur) : ButtonBase(Pos_x, Pos_y, width, height, text, handle, selectedhandle)
{
	Retur = retur;

	NowReturnScene = Scene::None;
}

/******************************************************************************
* @fn Button::Update
* @brief 毎フレームボタンの監視をする
* @return ボタンのクリックがあればそのボタンの移動先。何もなければ現在シーン
* @detail マウスの位置を取得し、重なっているか、クリックされているかをチェックする
******************************************************************************/
void ChangeScene_Change_Button::Update()
{
	NowReturnScene = NowScene;

	ButtonBase::Update();
}

void ChangeScene_Change_Button::Draw()
{
	ButtonBase::ChangeDraw();
	ButtonBase::StringDraw();
}

/******************************************************************************
* @fn Button::Clicked
* @brief ボタンのクリック処理
* @return ボタンごとに設定された移動先のシーン
* @detail ボタンごとに設定された移動先を返す
******************************************************************************/
void ChangeScene_Change_Button::Clicked()
{
	Play_Sound(Sounds::Clicked_Sound, 50.0f);

	if (Retur == Scene::Setting) isSetting = true;
	else NowReturnScene = Retur;
}

Scene ChangeScene_Change_Button::GetNowReturnScene()
{
	return NowReturnScene;
}
#pragma endregion

#pragma region 絵が加わるタイプのシーンを変更するボタンの関数

ChangeScene_Add_Button::ChangeScene_Add_Button(int Pos_x, int Pos_y, int width, int height, std::string text, int handle, int selectedhandle, Scene retur) : ButtonBase(Pos_x, Pos_y, width, height, text, handle, selectedhandle)
{
	Retur = retur;

	NowReturnScene = Scene::None;
}

void ChangeScene_Add_Button::Update()
{
	NowReturnScene = NowScene;

	ButtonBase::Update();
}

void ChangeScene_Add_Button::Draw()
{
	ButtonBase::AddDraw();
	ButtonBase::StringDraw();
}

void ChangeScene_Add_Button::Clicked()
{
	Play_Sound(Sounds::SettingClicked_Sound, 100.0f);

	if (Retur == Scene::Setting) isSetting = true;
	else NowReturnScene = Retur;
}

Scene ChangeScene_Add_Button::GetNowReturnScene()
{
	return NowReturnScene;
}
#pragma endregion

#pragma region 絵が加わるタイプのisSettingを切り替えるボタンの関数
ChangeSetting_Add_Button::ChangeSetting_Add_Button(int Pos_x, int Pos_y, int width, int height, std::string text, int handle, int selectedhandle) : ButtonBase(Pos_x, Pos_y, width, height, text, handle, selectedhandle)
{
}

void ChangeSetting_Add_Button::Draw()
{
	ButtonBase::AddDraw();
	ButtonBase::StringDraw();
}

void ChangeSetting_Add_Button::Clicked()
{
	Play_Sound(Sounds::SettingClicked_Sound, 100.0f);

	isSetting = !isSetting;
}
#pragma endregion

#pragma region 絵が切り替わるタイプのisSettingを切り替えるボタンの関数
ChangeSetting_Change_Button::ChangeSetting_Change_Button(int Pos_x, int Pos_y, int width, int height, std::string text, int handle, int selectedhandle) : ButtonBase(Pos_x, Pos_y, width, height, text, handle, selectedhandle)
{
}

void ChangeSetting_Change_Button::Draw()
{
	ButtonBase::ChangeDraw();
	ButtonBase::StringDraw();
}

void ChangeSetting_Change_Button::Clicked()
{
	Play_Sound(Sounds::Clicked_Sound, 50.0f);

	isSetting = !isSetting;
}
#pragma endregion

#pragma region リロールのボタンの関数
RerollButton::RerollButton(int Pos_x, int Pos_y, int width, int height, std::string text, int handle, int selectedhandle) : ButtonBase(Pos_x, Pos_y, width, height, text, handle, selectedhandle)
{
}

void RerollButton::Draw()
{
	ButtonBase::ChangeDraw();
	ButtonBase::StringDraw();
}

void RerollButton::Clicked()
{
	if (!isTrashing)
	{
		RerollWindPos_x = -CARDWIDTH;
		isTrashing = true;
		Play_Sound(Sounds::Wind_Sound, 50.0f);

		isRerolled = true;
	}
}
#pragma endregion

#pragma region 遊び方を開くボタンの関数
OpenHowPlayButton::OpenHowPlayButton(int Pos_x, int Pos_y, int width, int height, std::string text, int handle, int selectedhandle) : ButtonBase(Pos_x, Pos_y, width, height, text, handle, selectedhandle)
{
}

void OpenHowPlayButton::Draw()
{
	ButtonBase::AddDraw();
	ButtonBase::StringDraw();
}

void OpenHowPlayButton::Clicked()
{
	Play_Sound(Sounds::SettingClicked_Sound, 100.0f);

	isOpenHowPlay = true;
	howplayCount = 0;
}
#pragma endregion

#pragma region 遊び方を閉じるボタンの関数
CloseHowPlayButton::CloseHowPlayButton(int Pos_x, int Pos_y, int width, int height, std::string text, int handle, int selectedhandle) : ButtonBase(Pos_x, Pos_y, width, height, text, handle, selectedhandle)
{
}

void CloseHowPlayButton::Draw()
{
	ButtonBase::ChangeDraw();
	ButtonBase::StringDraw();
}

void CloseHowPlayButton::Clicked()
{
	Play_Sound(Sounds::Clicked_Sound, 50.0f);

	for (int i = 0; i < howplayMovie_Max; i++)
	{
		PauseMovieToGraph(howplaymovies[i]);
	}

	isOpenHowPlay = false;
}
#pragma endregion

#pragma region 遊び方のスライドを進めるボタンの関数
AddHowPlayCountButton::AddHowPlayCountButton(int Pos_x, int Pos_y, int width, int height, std::string text, int handle, int selectedhandle) : ButtonBase(Pos_x, Pos_y, width, height, text, handle, selectedhandle)
{
}

void AddHowPlayCountButton::Draw()
{
	ButtonBase::ChangeDraw();
	ButtonBase::StringDraw();
}

void AddHowPlayCountButton::Clicked()
{
	Play_Sound(Sounds::Clicked_Sound, 50.0f);

	howplayCount++;

	if (howplayCount == howplayMovie_Max) howplayCount = howplayMovie_1;

	for (int i = 0; i < howplayMovie_Max; i++)
	{
		PauseMovieToGraph(howplaymovies[i]);
	}

	PlayMovieToGraph(howplaymovies[howplayCount], DX_PLAYTYPE_LOOP);
}
#pragma endregion

