#include "Publics.h"
#include "DxLib.h"

// NowScene の実体の宣言
Scene NowScene;

bool currentClicked;

int StageCount = 0;

int currentInput = 0;
int nowInput = 0;

bool isSetting = false;

bool isCleared = false;

bool isRerolled = false;

void Publics_Reset()
{
	isCleared = false;
	StageCount = 0;
}

/******************************************************************************
* @fn Input_Update
* @brief 毎フレームの入力を取得
* @return なし
* @detail 前フレームの入力を前回フレームの入力に移し、新しい入力を取得する
******************************************************************************/
void Input_Update()
{
	// 前フレームの「今回フレームの入力」を前フレームの入力に入れる
	currentInput = nowInput;
	// マウスの入力を取得する
	nowInput = GetMouseInput();
}