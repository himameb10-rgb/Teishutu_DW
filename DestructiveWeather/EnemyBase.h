#pragma once

#define HPBOXGAP 16	// 敵の画像の底辺からHPバーまでの間の広さ
#define HPBOXHEIGHT 32	// HPバーの高さ

#define DEFAULTREMAININGDAYS 3	// 失敗になるまでの基本の日数

#define CALENDARPOS_X 500
#define CARENDARPOS_Y 8
#define CARENDAR_WIDTH 32
#define CARENDAR_HEIGHT 40

enum
{
	Calendar_0,
	Calendar_1,
	Calendar_2,
	Calendar_3,
	Calendar_Max
};

class EnemyBase
{
public:
	EnemyBase();
	~EnemyBase();
	// 敵を描画するpositionを設定する
	void Enemy_SetPosition();
	// 敵の状態のリセット
	virtual void Enemy_Reset();
	// 敵の描画
	virtual void Enemy_Draw();
	// 敵のHPを減らす
	virtual void Enemy_DecreaseHP(int power);
	// 敵に蓄積した酸を増やす
	virtual void Enemy_AddAccumulationAcidic(int acidic);
	// 敵の湿潤値を上げる
	virtual void Enemy_AddMoist(int value);

	virtual void Enemy_DecreaseRemainingDays();
	//  敵のdeadを変更する
	virtual void Enemy_ChangeDead(bool change);
	// 敵のHPを取得する
	virtual int Enemy_GetHp();
	// 敵のサイズを取得する
	virtual int Enemy_GetSize();
	// 敵の湿潤値を取得する
	virtual int Enemy_GetMoist();

	virtual int Enemy_GetRemainingDays();
	// 敵の死亡フラグを取得する
	virtual bool Enemy_GetDead();
protected:
	int Handle;	// 画像ハンドル
	int CalendarHandle[Calendar_Max];	// カレンダーの画像ハンドル
	int Size;	// 画像描画時のサイズ
	int Pos_x;	// 描画時の左上のｘ
	int Pos_y;	// 描画時の左上のｙ
	int Hp;		// 現在HP
	int MaxHP;	// 最大HP
	int AccumulationAcidic;	// 蓄積した酸の量
	int Moist;	// 湿潤値

	int RemainingDays;	 // 失敗になるまでの残りの日数

	bool dead;	// 死亡フラグ
};