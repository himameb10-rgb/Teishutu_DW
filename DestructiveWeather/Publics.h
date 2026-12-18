#pragma once
#include "Scene.h"
#include "Sound.h"

#define SCREENSIZE_X	640	// 解像度
#define SCREENSIZE_Y	480 // 解像度
#define COLORBITDEPTH 32	// SetGraphMode 色調
#define FRAME_TIME 16			// 処理フレーム(16ms ≒ 60fps)

#define ASSETS "Assets/"		// 画像や音源の保管場所。これに追加で名前を入れて指定する

#define PLAYER_CLOUNWIDTH 144	// 雲の画像の幅
#define PLAYER_CLOUNHEIGHT 72	// 雲の画像の高さ
#define PLAYER_RAINWIDTH 144	// 雨の画像の幅
#define PLAYER_RAINHEIGHT 127	// 雨の画像の高さ
#define INGAME_PLAYERPOS_X 32	// InGame 中のプレイヤーのposition_x
#define INGAME_PLAYERPOS_Y 200	// InGame 中のプレイヤーのposition_y

#define ENEMY_STANDARD_X SCREENSIZE_X - (INGAME_PLAYERPOS_X + (PLAYER_CLOUNWIDTH / 2))	// 敵のPos_xの基準
#define ENEMY_STANDARD_Y INGAME_PLAYERPOS_Y + PLAYER_CLOUNHEIGHT + PLAYER_RAINHEIGHT	// 敵のPos_yの基準

#define DEFAULTFONTSIZE 16	// デフォルトの文字の大きさ

extern Scene NowScene; // extern をつける（ここでは実体を作らない）

extern int StageCount;	// 現在が何ステージ目かのカウント

extern int currentInput;	// 前フレームのマウスの入力情報
extern int nowInput;		// 今回フレームのマウスの入力情報

extern bool isSetting;

extern bool isCleared;

extern bool isRerolled;

// 毎フレームの入力を取得
void Input_Update();

void Publics_Reset();