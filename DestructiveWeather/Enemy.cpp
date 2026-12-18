#include "DxLib.h"
#include "Enemy.h"
#include "Publics.h"
#include <string>

EnemyBase* enemies[Enemies_Max]; // 敵をまとめた配列

/******************************************************************************
* @fn Enemies_Init
* @brief 敵の配列の初期化
* @return なし
* @detail 配列のそれぞれの場所に各敵の実体を作る
******************************************************************************/
void Enemies_Init()
{
	enemies[Rock] = new Enemy_Rock();
	enemies[BigRock] = new Enemy_BigRock();
	enemies[BronzeStatue] = new Enemy_BronzeStatue();
	enemies[BigBronzeStatue] = new Enemy_BigBronzeStatue();
	enemies[House] = new Enemy_House();
	enemies[Building] = new Enemy_Building();
	enemies[Tower] = new Enemy_Tower();
} 

void Enemies_Reset()
{
	for (int i = 0; i < Enemies_Max; i++)
	{
		enemies[i]->Enemy_Reset();
	}
}

#pragma region 岩の関数
/******************************************************************************
* @fn Enemy_Rock::Enemy_Rock
* @brief 岩の初期化
* @return なし
* @detail 画像ハンドルとサイズを初期化する
******************************************************************************/
Enemy_Rock::Enemy_Rock()
{
	Size = 96;
	Handle = LoadGraph(ASSETS"Rock.png");

	EnemyBase::Enemy_SetPosition();
}

/******************************************************************************
* @fn Enemy_Rock::Enemy_Reset
* @brief 岩のステータスのリセット
* @return なし
* @detail 
******************************************************************************/
void Enemy_Rock::Enemy_Reset()
{
	// HPの初期化
	Hp = ROCK_MAXHP;
	MaxHP = ROCK_MAXHP;

	EnemyBase::Enemy_Reset();
}
#pragma endregion

#pragma region 大きい岩の関数
/******************************************************************************
* @fn Enemy_BigRock::Enemy_BigRock
* @brief 大きい岩の初期化
* @return なし
* @detail 画像ハンドルとサイズを初期化する
******************************************************************************/
Enemy_BigRock::Enemy_BigRock()
{
	Size = 120;
	Handle = LoadGraph(ASSETS"Rock.png");

	EnemyBase::Enemy_SetPosition();
}

/******************************************************************************
* @fn Enemy_BigRock::Enemy_Reset
* @brief 大きい岩のステータスのリセット
* @return なし
* @detail
******************************************************************************/
void Enemy_BigRock::Enemy_Reset()
{
	// HPの初期化
	Hp = BIG_ROCK_MAXHP;
	MaxHP = BIG_ROCK_MAXHP;

	EnemyBase::Enemy_Reset();
}
#pragma endregion

#pragma region 銅像の関数
/******************************************************************************
* @fn Enemy_BronzeStatue::Enemy_BronzeStatue
* @brief 銅像の初期化
* @return なし
* @detail 画像ハンドルとサイズを初期化する
******************************************************************************/
Enemy_BronzeStatue::Enemy_BronzeStatue()
{
	Size = 120;
	Handle = LoadGraph(ASSETS"BronzeStatue.png");

	EnemyBase::Enemy_SetPosition();
}

/******************************************************************************
* @fn Enemy_BronzeStatue::Enemy_Reset
* @brief 銅像のステータスのリセット
* @return なし
* @detail
******************************************************************************/
void Enemy_BronzeStatue::Enemy_Reset()
{
	// HPの初期化
	Hp = BRONZESTATUE_MAXHP;
	MaxHP = BRONZESTATUE_MAXHP;

	EnemyBase::Enemy_Reset();
}
#pragma endregion

#pragma region 大きい銅像の関数
/******************************************************************************
* @fn Enemy_BigBronzeStatue::Enemy_BigBronzeStatue
* @brief 大きい銅像の初期化
* @return なし
* @detail 画像ハンドルとサイズを初期化する
******************************************************************************/
Enemy_BigBronzeStatue::Enemy_BigBronzeStatue()
{
	Size = 144;
	Handle = LoadGraph(ASSETS"BronzeStatue.png");

	EnemyBase::Enemy_SetPosition();
}

/******************************************************************************
* @fn Enemy_BigBronzeStatue::Enemy_Reset
* @brief 大きい銅像のステータスのリセット
* @return なし
* @detail
******************************************************************************/
void Enemy_BigBronzeStatue::Enemy_Reset()
{
	// HPの初期化
	Hp = BIG_BRONZESTATUE_MAXHP;
	MaxHP = BIG_BRONZESTATUE_MAXHP;

	EnemyBase::Enemy_Reset();
}
#pragma endregion

#pragma region 家の関数
/******************************************************************************
* @fn Enemy_House::Enemy_House
* @brief 家の初期化
* @return なし
* @detail 画像ハンドルとサイズを初期化する
******************************************************************************/
Enemy_House::Enemy_House()
{
	Size = 144;
	Handle = LoadGraph(ASSETS"House.png");

	EnemyBase::Enemy_SetPosition();
}

/******************************************************************************
* @fn Enemy_House::Enemy_Reset
* @brief 家のステータスのリセット
* @return なし
* @detail
******************************************************************************/
void Enemy_House::Enemy_Reset()
{
	// HPの初期化
	Hp = HOUSE_MAXHP;
	MaxHP = HOUSE_MAXHP;

	EnemyBase::Enemy_Reset();
}
#pragma endregion

#pragma region ビルの関数
/******************************************************************************
* @fn Enemy_Building::Enemy_Building
* @brief 家の初期化
* @return なし
* @detail 画像ハンドルとサイズを初期化する
******************************************************************************/
Enemy_Building::Enemy_Building()
{
	Size = 156;
	Handle = LoadGraph(ASSETS"Building.png");

	EnemyBase::Enemy_SetPosition();
}

/******************************************************************************
* @fn Enemy_Building::Enemy_Reset
* @brief 家のステータスのリセット
* @return なし
* @detail
******************************************************************************/
void Enemy_Building::Enemy_Reset()
{
	// HPの初期化
	Hp = BUILDING_MAXHP;
	MaxHP = BUILDING_MAXHP;

	EnemyBase::Enemy_Reset();
}
#pragma endregion

#pragma region タワーの関数
/******************************************************************************
* @fn Enemy_Tower::Enemy_Tower
* @brief 家の初期化
* @return なし
* @detail 画像ハンドルとサイズを初期化する
******************************************************************************/
Enemy_Tower::Enemy_Tower()
{
	Size = 180;
	Handle = LoadGraph(ASSETS"Tower.png");

	EnemyBase::Enemy_SetPosition();
}

/******************************************************************************
* @fn Enemy_Tower::Enemy_Reset
* @brief 家のステータスのリセット
* @return なし
* @detail
******************************************************************************/
void Enemy_Tower::Enemy_Reset()
{
	// HPの初期化
	Hp = TOWER_MAXHP;
	MaxHP = TOWER_MAXHP; 

	EnemyBase::Enemy_Reset();
}
#pragma endregion

