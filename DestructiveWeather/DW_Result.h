#pragma once
#include "Scene.h"
#include "Button.h"
#include "Publics.h"

enum
{
	Result_RainAnim_1,
	Result_RainAnim_2,
	Result_RainAnim_3,
	Result_RainAnim_4,
	Result_RainAnim_Max
};

enum
{
	Result_Thunder_1,
	Result_Thunder_2,
	Result_Thunder_Max
};

enum
{
	ResultButton_End,
	ResultButton_Title,	
	ResultButton_Max
};

#define THUNDER_WIDTH 176	// リザルト画面の雷の幅
#define THUNDER_HEIGHT 176	// リザルト画面の雷の高さ

#define ENDTEXT_WIDTH 432
#define ENDTEXT_HEIGHT 144
#define ENDTEXT_X (SCREENSIZE_X / 2) - (ENDTEXT_WIDTH / 2)
#define ENDTEXT_Y 96

class DW_Result : public SceneBase
{
public:
	DW_Result();
	Scene Update() override;
	void Draw() override;
private:
	int clear_backGroundHandle;
	int failed_backGroundHandle;
	int victoryHandle;
	int failedHandle;
	ChangeScene_Change_Button* resultButtons[ResultButton_Max];
	int rainHandles[Result_RainAnim_Max];
	int thunderHandles[Result_Thunder_Max];

	int rainAnimCount;
};