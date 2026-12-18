#pragma once
#include "EnemyBase.h"

// 敵のリスト
enum Enemies
{
	Rock,
	BigRock,
	BronzeStatue,
	BigBronzeStatue,
	House,
	Building,
	Tower,
	Enemies_Max
};

#define ROCK_MAXHP 100	// 岩の最大HP 
#define BIG_ROCK_MAXHP 200 // 大きい岩の最大HP
#define BRONZESTATUE_MAXHP 300	// 銅像の最大HP
#define BIG_BRONZESTATUE_MAXHP 400	// 大きい銅像の最大HP
#define HOUSE_MAXHP 500	// 家の最大HP
#define BUILDING_MAXHP 600	// ビルの最大HP
#define TOWER_MAXHP 700	// タワーの最大HP

// 敵をまとめた配列の宣言（宣言のみ）
extern EnemyBase* enemies[Enemies_Max];

// 敵の配列の初期化
void Enemies_Init();

void Enemies_Reset();

// 岩の敵のクラス
class Enemy_Rock : public EnemyBase
{
public:
	Enemy_Rock();
	void Enemy_Reset() override;
};
// 大きい岩の敵のクラス
class Enemy_BigRock : public EnemyBase
{
public:
	Enemy_BigRock();
	void Enemy_Reset() override;
};
// 銅像の敵のクラス
class Enemy_BronzeStatue : public EnemyBase
{
public:
	Enemy_BronzeStatue();
	void Enemy_Reset() override;
};
// 大きい銅像の敵のクラス
class Enemy_BigBronzeStatue : public EnemyBase
{
public:
	Enemy_BigBronzeStatue();
	void Enemy_Reset() override;
};
// 家の敵のクラス
class Enemy_House : public EnemyBase
{
public:
	Enemy_House();
	void Enemy_Reset() override;
};
// ビルの敵のクラス
class Enemy_Building : public EnemyBase
{
public:
	Enemy_Building();
	void Enemy_Reset() override;
};
// タワーの敵のクラス
class Enemy_Tower : public EnemyBase
{
public:
	Enemy_Tower();
	void Enemy_Reset() override;
};