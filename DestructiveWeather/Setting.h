#pragma once
#include "Publics.h"
#include "Button.h"

#define SETTINGBORD_WIDTH 450
#define SETTINGBORD_HEIGHT 440

#define SOUNDSETTINGBAR_FRAME_X			240
#define SOUNDSETTINGBAR_FRAME_Y			170
#define SOUNDSETTINGBAR_FRAME_WIDTH		200
#define SOUNDSETTINGBAR_FRAME_HEIGHT	32
#define SOUNDSETTINGBAR_BAR_X			SOUNDSETTINGBAR_FRAME_X + 2
#define SOUNDSETTINGBAR_BAR_Y			SOUNDSETTINGBAR_FRAME_Y + (SOUNDSETTINGBAR_FRAME_HEIGHT / 4)
#define SOUNDSETTINGBAR_BAR_WIDTH		200
#define SOUNDSETTINGBAR_BAR_HEIGHT		16
#define SOUNDSETTINGBAR_BUTTON_Y		SOUNDSETTINGBAR_FRAME_Y - (SOUNDSETTINGBAR_BUTTON_HEIGHT - SOUNDSETTINGBAR_FRAME_HEIGHT)
#define SOUNDSETTINGBAR_BUTTON_WIDTH	36
#define SOUNDSETTINGBAR_BUTTON_HEIGHT	36

enum
{
	howplayMovie_1,
	howplayMovie_2,
	howplayMovie_3,
	howplayMovie_Max
};

extern int howplaymovies[howplayMovie_Max];
extern std::string howplaytext[howplayMovie_Max];

extern int settingbordHandle;

extern int soundSettingBar_BarHandle;
extern int soundSettingBar_FrameHandle;
extern int soundSettingBar_ButtonHandle;
extern int soundSetting_Sign;

extern int soundSettingBar_Button_x;

extern int settingbord_x;
extern int settingbord_y;

extern bool isOpenHowPlay;
extern int howplayCount;

extern AddHowPlayCountButton* addhowplaycountbutton;
extern CloseHowPlayButton* closehowplaybutton;

enum
{
	SettingButton_Return,
	SettingButton_GoTitle,
	SettingButton_HowPlay,
	SettingButton_Max
};

extern ButtonBase* SettingButtons[SettingButton_Max];

void Setting_Init();

Scene Setting_Update();

void Setting_Draw();

void Change_MasterVol(float Percent);


