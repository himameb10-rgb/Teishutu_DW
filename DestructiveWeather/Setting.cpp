#include "Setting.h"
#include "DxLib.h"
#include "Sound.h"

int howplaymovies[howplayMovie_Max];
std::string howplaytext[howplayMovie_Max];

int settingbordHandle;

int soundSettingBar_BarHandle;
int soundSettingBar_FrameHandle;
int soundSettingBar_ButtonHandle;
int soundSetting_Sign;

int soundSettingBar_Button_x;

int barGraphWidth;
int barGraphHeight;

int settingbord_x = (SCREENSIZE_X / 2) - (SETTINGBORD_WIDTH / 2);
int settingbord_y = SCREENSIZE_Y - SETTINGBORD_HEIGHT;

bool isOpenHowPlay;
int howplayCount;
AddHowPlayCountButton* addhowplaycountbutton;
CloseHowPlayButton* closehowplaybutton;

ButtonBase* SettingButtons[SettingButton_Max];

void Setting_Init()
{
	howplaymovies[howplayMovie_1] = LoadGraph(ASSETS"settingMovie_1.png");
	howplaymovies[howplayMovie_2] = LoadGraph(ASSETS"settingMovie_2.mp4");
	howplaymovies[howplayMovie_3] = LoadGraph(ASSETS"settingMovie_3.mp4");
	
	howplaytext[howplayMovie_1] =	"赤:プレイヤー\n"
									"青:破壊目標 下のバーは破壊目標の体力\n"
									"緑:プレイヤー強化の選択肢\n"
									"黄色:攻撃までの残り時間が0になると\n"
									"　　 プレイヤーが攻撃する。\n"
									"　　 カレンダーの日数が0になったときに\n"
									"　　 破壊目標のHPが残っていたら失敗になる。\n";
	howplaytext[howplayMovie_2] =	"プレイヤーにカーソルを合わせると\n"
									"プレイヤーのステータスが表示される。\n"
									"各要素にカーソルを合わせると\n"
									"その要素の説明が表示される。";
	howplaytext[howplayMovie_3] =	"カードにカーソルを合わせて左クリックすると\n"
									"そのカードに書かれた強化を獲得できる。\n"
									"各選択ごとに一度カードのリロールができる。";

	settingbordHandle = LoadGraph(ASSETS"Setting_Bord.png");

	soundSettingBar_BarHandle = LoadGraph(ASSETS"SoundSettingBar_Bar.png");
	soundSettingBar_FrameHandle = LoadGraph(ASSETS"SoundSettingBar_Frame.png");
	soundSettingBar_ButtonHandle = LoadGraph(ASSETS"SoundSettingBar_Button.png");
	soundSetting_Sign = LoadGraph(ASSETS"SettingButton.png");

	soundSettingBar_Button_x = (SOUNDSETTINGBAR_FRAME_X + SOUNDSETTINGBAR_FRAME_WIDTH) - (SOUNDSETTINGBAR_BUTTON_WIDTH / 2);

	GetGraphSize(soundSettingBar_BarHandle, &barGraphWidth, &barGraphHeight);

	SettingButtons[SettingButton_Return] = new ChangeSetting_Add_Button((SCREENSIZE_X / 2) - (SETTING_BUTTONWIDTH / 2), SCREENSIZE_Y - (104 + SETTING_BUTTONHEIGHT), SETTING_BUTTONWIDTH, SETTING_BUTTONHEIGHT,
																		"戻る",	LoadGraph(ASSETS"SettingButton.png"), LoadGraph(ASSETS"SettingButton_Drop.png"));

	SettingButtons[SettingButton_GoTitle] = new ChangeScene_Add_Button((SCREENSIZE_X / 2) - (SETTING_BUTTONWIDTH / 2), SCREENSIZE_Y - (40 + SETTING_BUTTONHEIGHT), SETTING_BUTTONWIDTH, SETTING_BUTTONHEIGHT,
																		"タイトルに戻る", LoadGraph(ASSETS"SettingButton.png"), LoadGraph(ASSETS"SettingButton_Drop.png"), Scene::Title);

	SettingButtons[SettingButton_HowPlay] = new OpenHowPlayButton((SCREENSIZE_X / 2) - (SETTING_BUTTONWIDTH / 2), SCREENSIZE_Y - (208 + SETTING_BUTTONHEIGHT), SETTING_BUTTONWIDTH, SETTING_BUTTONHEIGHT,
																		"遊び方", LoadGraph(ASSETS"SettingButton.png"), LoadGraph(ASSETS"SettingButton_Drop.png"));

	isOpenHowPlay = false;
	howplayCount = 0;
	addhowplaycountbutton = new AddHowPlayCountButton(482, 336, 62, 154, "", LoadGraph(ASSETS"AddHowPlayCount.png"), LoadGraph(ASSETS"AddHowPlayCountSelected.png"));
	closehowplaybutton = new CloseHowPlayButton(96 + 448, 0, 32, 32, "", LoadGraph(ASSETS"CloseHowPlay.png"), LoadGraph(ASSETS"CloseHowPlaySelected.png"));
}

Scene Setting_Update()
{
	int mx, my;
	GetMousePoint(&mx, &my);

	if (isOpenHowPlay)
	{
		addhowplaycountbutton->Update();
		closehowplaybutton->Update();
	}
	else
	{
		if (mx > SOUNDSETTINGBAR_FRAME_X - 5 && mx < SOUNDSETTINGBAR_FRAME_X + SOUNDSETTINGBAR_FRAME_WIDTH + 5 &&
			my > SOUNDSETTINGBAR_FRAME_Y && my < SOUNDSETTINGBAR_FRAME_Y + SOUNDSETTINGBAR_FRAME_HEIGHT &&
			nowInput == MOUSE_INPUT_LEFT)
		{
			soundSettingBar_Button_x = mx - SOUNDSETTINGBAR_BUTTON_WIDTH / 2;
			if (soundSettingBar_Button_x < SOUNDSETTINGBAR_FRAME_X - (SOUNDSETTINGBAR_BUTTON_WIDTH / 2))
			{
				soundSettingBar_Button_x = SOUNDSETTINGBAR_FRAME_X - (SOUNDSETTINGBAR_BUTTON_WIDTH / 2);
			}
			if (soundSettingBar_Button_x > SOUNDSETTINGBAR_FRAME_X + SOUNDSETTINGBAR_FRAME_WIDTH - (SOUNDSETTINGBAR_BUTTON_WIDTH / 2))
			{
				soundSettingBar_Button_x = SOUNDSETTINGBAR_FRAME_X + SOUNDSETTINGBAR_FRAME_WIDTH - (SOUNDSETTINGBAR_BUTTON_WIDTH / 2);
			}

			float Percent = (float)((soundSettingBar_Button_x + SOUNDSETTINGBAR_BUTTON_WIDTH / 2) - SOUNDSETTINGBAR_FRAME_X) / (float)SOUNDSETTINGBAR_FRAME_WIDTH;
			if (Percent < 0.0f) Percent = 0.0f;
			if (Percent > 1.0f) Percent = 1.0f;

			Change_MasterVol(Percent);
		}

		for (int i = 0; i < SettingButton_Max; i++)
		{
			SettingButtons[i]->Update();

			// ボタンの処理の結果を変数に記録する
			Scene buttonreturn = SettingButtons[i]->GetNowReturnScene();

			// 現在シーンとボタンから帰ってきたシーンが違ったら
			if (buttonreturn != NowScene)
			{
				isSetting = false;

				// ボタンから帰ってきたシーンを返す
				return buttonreturn;
			}
		}
	}

	return NowScene;
}

void Setting_Draw()
{
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);

	DrawBox(0, 0, SCREENSIZE_X, SCREENSIZE_Y, GetColor(0, 0, 0), TRUE);

	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	DrawExtendGraph(settingbord_x, settingbord_y, settingbord_x + SETTINGBORD_WIDTH, SCREENSIZE_Y, settingbordHandle, TRUE);

	for (int i = 0; i < SettingButton_Max; i++)
	{
		if (!(i == SettingButton_GoTitle && NowScene == Scene::Title))
		{
			SettingButtons[i]->Draw();
		}
	}

	// 音量設定の描画
	DrawRectExtendGraph(SOUNDSETTINGBAR_BAR_X, SOUNDSETTINGBAR_BAR_Y, soundSettingBar_Button_x + (SOUNDSETTINGBAR_BUTTON_WIDTH / 2), SOUNDSETTINGBAR_BAR_Y + SOUNDSETTINGBAR_BAR_HEIGHT,
						0, 0, barGraphWidth * ((float)(soundSettingBar_Button_x - SOUNDSETTINGBAR_BAR_X) / (float)SOUNDSETTINGBAR_BAR_WIDTH), barGraphHeight,
						soundSettingBar_BarHandle, TRUE);
	DrawExtendGraph(SOUNDSETTINGBAR_FRAME_X, SOUNDSETTINGBAR_FRAME_Y, SOUNDSETTINGBAR_FRAME_X + SOUNDSETTINGBAR_FRAME_WIDTH, SOUNDSETTINGBAR_FRAME_Y + SOUNDSETTINGBAR_FRAME_HEIGHT, soundSettingBar_FrameHandle, TRUE);
	DrawExtendGraph(soundSettingBar_Button_x, SOUNDSETTINGBAR_BUTTON_Y, soundSettingBar_Button_x + SOUNDSETTINGBAR_BUTTON_WIDTH, SOUNDSETTINGBAR_BUTTON_Y + SOUNDSETTINGBAR_BUTTON_HEIGHT, soundSettingBar_ButtonHandle, TRUE);
	DrawFormatString(soundSettingBar_Button_x + 5, SOUNDSETTINGBAR_BUTTON_Y + 10, GetColor(0, 0, 0), "%d%%", masterVol);
	DrawExtendGraph(SOUNDSETTINGBAR_FRAME_X, SOUNDSETTINGBAR_FRAME_Y - SETTING_BUTTONHEIGHT - 5, SOUNDSETTINGBAR_FRAME_X + SETTING_BUTTONWIDTH, SOUNDSETTINGBAR_FRAME_Y - SETTING_BUTTONHEIGHT - 5 + SETTING_BUTTONHEIGHT,
		soundSetting_Sign, TRUE);
	DrawString(SOUNDSETTINGBAR_FRAME_X + 35, SOUNDSETTINGBAR_FRAME_Y - SETTING_BUTTONHEIGHT + 3, "音量設定", GetColor(0, 0, 0));

	if (isOpenHowPlay)
	{
		DrawExtendGraph(96, 0, 96 + 448, 336, howplaymovies[howplayCount], FALSE);

		DrawBox(96, 336, 96 + 448, SCREENSIZE_Y, GetColor(255, 255, 255), TRUE);

		DrawString(96 + 10, 336 + 10, howplaytext[howplayCount].c_str(), GetColor(0, 0, 0));

		addhowplaycountbutton->Draw();
		closehowplaybutton->Draw();
	}
}