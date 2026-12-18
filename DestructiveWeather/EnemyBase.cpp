#include "EnemyBase.h"
#include "DxLib.h"
#include "Publics.h"
#include <string>

EnemyBase::EnemyBase()
{
	Handle = 0;
	CalendarHandle[Calendar_0] = LoadGraph(ASSETS"Calendar_0.png");
	CalendarHandle[Calendar_1] = LoadGraph(ASSETS"Calendar_1.png");
	CalendarHandle[Calendar_2] = LoadGraph(ASSETS"Calendar_2.png");
	CalendarHandle[Calendar_3] = LoadGraph(ASSETS"Calendar_3.png");
	Size = 0;
	Pos_x = 0;
	Pos_y = 0;
	Hp = 0;
	MaxHP = 0;
	AccumulationAcidic = 0;
	Moist = 0;

	RemainingDays = DEFAULTREMAININGDAYS;

	dead = false;
}

EnemyBase::~EnemyBase()
{
	DeleteGraph(Handle);
	for (int i = 0; i < Calendar_Max; i++)
	{
		DeleteGraph(CalendarHandle[i]);
	}
}

/******************************************************************************
* @fn EnemyBase::Enemy_SetPosition
* @brief 敵を描画するpositionを設定する
* @return なし
* @detail 各敵の中央がプレイヤーの中央と線対象になるように設定する
******************************************************************************/
void EnemyBase::Enemy_SetPosition()
{
	// 画面右端から自身のサイズと、左端からプレイヤーまでの距離と同じ距離を引いた位置
	Pos_x = ENEMY_STANDARD_X - (Size / 2);
	// プレイヤーの足元と同じ高さから自身のサイズを引いた位置
	Pos_y = ENEMY_STANDARD_Y - Size;
}

/******************************************************************************
* @fn Enemies_Reset
* @brief 敵の状態のリセット
* @return なし
* @detail 各敵の HP、酸化値、渇き値 デフォルトに戻すをする
******************************************************************************/
void EnemyBase::Enemy_Reset()
{
	// 酸化値と湿潤値の初期化
	AccumulationAcidic = 0;
	Moist = 0;
	RemainingDays = DEFAULTREMAININGDAYS;
	Hp = MaxHP;

	dead = false;
}

/******************************************************************************
* @fn Enemy_Draw
* @brief 敵の描画
* @return なし
* @detail 各敵のサイズ、Positionをもとに現在ステージカウントの敵を描画
******************************************************************************/
void EnemyBase::Enemy_Draw()
{
	// 現在のステージカウントの敵をそれぞれのサイズで描画
	DrawExtendGraph(Pos_x,
		Pos_y,
		Pos_x + Size,
		Pos_y + Size,
		Handle, TRUE);

	// 最大HPバーの表示
	DrawBox(Pos_x,
		Pos_y + Size + HPBOXGAP,
		Pos_x + Size,
		Pos_y + Size + HPBOXGAP + HPBOXHEIGHT,
		GetColor(255, 0, 0), TRUE);

	// HPバーの表示
	DrawBox(Pos_x,
		Pos_y + Size + HPBOXGAP,
		Pos_x + ((float)Size * ((float)Hp / (float)MaxHP)),
		Pos_y + Size + HPBOXGAP + HPBOXHEIGHT,
		GetColor(0, 255, 0), TRUE);

	// 蓄積した酸値の表示
	// 半透明にする
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
	DrawBox(Pos_x,
		Pos_y + Size + HPBOXGAP,
		Pos_x + ((float)Size * ((float)AccumulationAcidic / (float)MaxHP)),
		Pos_y + Size + HPBOXGAP + HPBOXHEIGHT,
		GetColor(255, 0, 255), TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	// HPバーの文字表示
	std::string maxhptxt = std::to_string(MaxHP);
	std::string hptxt = std::to_string(Hp);
	std::string hpboxtxt = hptxt + " / " + maxhptxt;
	int t = hpboxtxt.length();
	DrawString((Pos_x + (Size / 2)) - (((float)hpboxtxt.length() / 2) * (DEFAULTFONTSIZE / 2)),
		((Pos_y + Size + HPBOXGAP) + (HPBOXHEIGHT / 2)) - (DEFAULTFONTSIZE / 2),
		hpboxtxt.c_str(), GetColor(0, 0, 0));

	DrawExtendGraph(CALENDARPOS_X, CARENDARPOS_Y, CALENDARPOS_X + CARENDAR_WIDTH, CARENDARPOS_Y + CARENDAR_HEIGHT, CalendarHandle[RemainingDays], TRUE);
}

/******************************************************************************
* @fn Enemy_DecreaseHP
* @brief 敵のHPを減らす
* @param power : プレイヤーの攻撃力（減らすHPの量）
* @return なし
* @detail
******************************************************************************/
void EnemyBase::Enemy_DecreaseHP(int power)
{
	// ダメージはマイナスにはならない（回復はしない）
	if (power < 0) power = 0;

	// 現在の敵のHPをプレイヤーの攻撃力分減らす
	Hp -= power;

	// てきのHPは0で止める
	if (Hp < 0) Hp = 0;
}

/******************************************************************************
* @fn Add_AccumulationAcidic
* @brief 敵に蓄積した酸を増やす
* @param power : プレイヤーの酸性力（蓄積する酸の量）
* @return なし
* @detail
******************************************************************************/
void EnemyBase::Enemy_AddAccumulationAcidic(int acidic)
{
	// 現在の敵に蓄積した酸をプレイヤーの酸性力分増やす
	AccumulationAcidic += acidic;

	if (AccumulationAcidic > MaxHP)
	{
		AccumulationAcidic = MaxHP;
	}

	if (AccumulationAcidic >= Hp)
	{
		Hp = 0;
	}
}

/******************************************************************************
* @fn Enemy_AddMoist
* @brief 敵の湿潤値を上げる
* @param value : 上げる湿潤値の値
* @return なし
* @detail
******************************************************************************/
void EnemyBase::Enemy_AddMoist(int value)
{
	// 現在の敵の湿潤値を上げる
	Moist += value;
}

void EnemyBase::Enemy_DecreaseRemainingDays()
{
	RemainingDays--;
}

/******************************************************************************
* @fn EnemyBase::Enemy_ChangeDead
* @brief 敵のdeadを変更する
* @param change : deadの変更後の値
* @return なし
* @detail
******************************************************************************/
void EnemyBase::Enemy_ChangeDead(bool change)
{
	dead = change;
}

/******************************************************************************
* @fn EnemyBase::Enemy_GetHp
* @brief 敵のHPを取得する
* @return 敵のHP
* @detail
******************************************************************************/
int EnemyBase::Enemy_GetHp()
{
	return Hp;
}

/******************************************************************************
* @fn EnemyBase::Enemy_GetSize
* @brief 敵のサイズを取得する
* @return 敵のサイズ
* @detail
******************************************************************************/
int EnemyBase::Enemy_GetSize()
{
	return Size;
}

/******************************************************************************
* @fn EnemyBase::Enemy_GetMoist
* @brief 敵の湿潤値を取得する
* @return 敵の湿潤値
* @detail
******************************************************************************/
int EnemyBase::Enemy_GetMoist()
{
	return Moist;
}

int EnemyBase::Enemy_GetRemainingDays()
{
	return RemainingDays;
}

/******************************************************************************
* @fn EnemyBase::Enemy_GetDead
* @brief 敵の死亡フラグを取得する
* @return 敵の死亡フラグ
* @detail
******************************************************************************/
bool EnemyBase::Enemy_GetDead()
{
	return dead;
}
