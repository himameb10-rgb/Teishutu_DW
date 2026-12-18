#pragma once
#include "CardBase.h"

#define NUMBEROFCANDIDATE 3	// 表示される選択肢の数
#define CARDSTARTPOS_X 155	// 一番左のカードの位置のｘ
#define CARDSTARTPOS_Y 25	// カードの左上のｙ

extern bool isRerolling;

extern bool isTrashing;

extern int RerollWindPos_x;

#define WINDPOS_X RerollWindPos_x - 100
#define WINDPOS_Y 25
#define WIND_WIDTH 300
#define WIND_HEIGHT 200

enum
{
	WindAnim_1,
	WindAnim_2,
	WindAnim_3,
	WindAnim_4,
	WindAnim_Max
};

extern int windHandles[WindAnim_Max];

extern int windAnimCout;

void CardManager_Init();

// 表示されるカードの抽選
void Candidate_Select();

// カードの描画を管理する
void Candidate_Draw();

// カードごとの Update を管理する
void Candidate_Update();

// 使用されたカードがあるかの判定
bool IsAnyChosen();

void BasicAdd_Candidate_Select();

void BasicAdd_Candidate_Draw();

void BasicAdd_Candidate_Update();

bool BasicAdd_IsAnyChosen();