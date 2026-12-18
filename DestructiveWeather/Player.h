#pragma once
#include "Drops.h"
#include <vector>

#define DEFAULT_AMOUNT 1	// デフォルトの降雨量（攻撃回数）
#define DEFAULT_POWER 1	// デフォルトの攻撃力
#define DEFAULT_THUNDERRATE 0	// デフォルトの雷化する確率
#define DEFAULT_THUNDERDAMAGE 150	// デフォルトの雷の攻撃倍率（ % ）
#define DEFAULT_ACIDIC 0	// デフォルトの酸性力

#define STATUS_X 25		// ステータス表示の左上のX
#define STATUS_Y 200	// ステータス表示の左上のY
#define STATUS_WIDTH 176	// ステータス表示の幅
#define STATUS_HEIGHT 256	// ステータス表示の高さ

#define MOVETOATTACKPOSFLAME 50 // 攻撃位置に移動するのにかけるフレーム 

// プレイヤーの雨のアニメーション
enum AnimCount
{
	Player_Anim_1,
	Player_Anim_2,
	Player_Anim_3,
	Player_Anim_Max
};


class Player
{
public:
	Player();
	~Player();
	// Playerのパラメーターのリセット
	void Player_Reset();

	void Player_addStatusReset();
	// プレイヤーの描画
	void Player_Draw(int DrawPos_x, int DrawPos_y);
	// プレイヤーの雲の描画
	void Player_ClounDraw(int Pos_x, int Pos_y);
	// プレイヤーの雨のアニメーションの描画
	void Player_RainDraw();

	void Player_Update();
	// Playerのステータスを開く
	void Player_StatusCheck();
	// Playerのステータスを描画する
	void Player_StatusDraw();

	void Player_AttackDraw(int attackPos_x, int attackPos_y);

	void Player_AttackUpdate(int attackPos_x, int attackPos_y);
	// Playerの雨量（攻撃回数）を変更する
	void Add_Amount(int value);
	// Playerの攻撃力を変更する
	void Add_Power(int value);
	// Playerの雷化（クリティカル ）率を変更する
	void Add_ThunderRate(int value);
	// Playerの雷化（クリティカル ）ダメージ倍率を変更する
	void Add_ThunderDamage(int value);
	// Playerの酸性力（ 一回の攻撃で与える酸の値 ）を変更する
	void Add_Acidic(int value);
	// Playerの基礎雨量（攻撃回数）を変更する
	void Add_BasicAmount(int value);
	// Playerの基礎攻撃力を変更する
	void Add_BasicPower(int value);
	// Playerの基礎雷化（クリティカル ）率を変更する
	void Add_BasicThunderRate(int value);
	// Playerの基礎雷化（クリティカル ）ダメージ倍率を変更する
	void Add_BasicThunderDamage(int value);
	// Playerの基礎酸性力（ 一回の攻撃で与える酸の値 ）を変更する
	void Add_BasicAcidic(int value);
	// 現在の攻撃で攻撃した回数をリセットする
	void Reset_AttackCount();
private:
	int clounHandle;	// Playerの雲の画像ハンドル
	int rainHandle[Player_Anim_Max];	// Playerの雨のアニメーション用画像ハンドル
	int Amount;		// 降雨量（ 攻撃回数 ）
	int Power;		// 攻撃力
	int ThunderRate;	// 雷化（クリティカル ）率
	int ThunderDamage;// 雷化（クリティカル ）ダメージ倍率（ 攻撃力 × ダメージ倍率（ % ））	
	int Acidic;		// 酸性力（ 一回の攻撃で与える酸の値 ）

	int addAmount;
	int addPower;
	int addThunderRate;
	int addThunderDamage;
	int addAcidic;

	bool isStatusOpen;	// ステータスオープンのフラグ

	bool isDrawAmount;
	bool isDrawPower;
	bool isDrawThunderRate;
	bool isDrawThunderDamage;
	bool isDrawAcidic;
	
	bool letattack;	// 実際の攻撃開始のフラグ（攻撃中は立てておく）
	int attackCount;	// 今回の攻撃で攻撃した回数

	int movetoattackPosCount;	// 攻撃位置への移動のなんフレーム目かをカウントする

	std::vector<DropsBase*> drops;	// 攻撃の雨粒と雷を管理する配列
};

// プレイヤーの実体の宣言（宣言のみ）
extern Player* player;

// プレイヤーの初期化
void Player_Init();







