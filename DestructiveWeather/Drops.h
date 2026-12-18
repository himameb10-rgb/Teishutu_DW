#pragma once

#define ADROPOFRAIN_WIDTH 2
#define ADROPOFRAIN_HEIGHT 18

// 攻撃用の雨粒と雷の処理の基本クラス
class DropsBase
{
public:
	// 攻撃用の雨粒と雷の処理の基本クラスの初期化処理
	DropsBase();
	// 攻撃用の雨粒と雷の破棄フラグを取得する
	virtual bool Drops_GetDelete();
	// 描画処理（必ず子オブジェクトに含む）
	virtual void Draw() = 0;
	// 毎フレームの処理（必ず子オブジェクトに含む）
	virtual void Update() = 0;
protected:
	int Pos_x; // 描画するpositionのx
	int Pos_y; // 描画するpositionのy
	int Width; // 幅
	int Height; // 高さ
	int Power; // 攻撃力（プレイヤーの攻撃力を保存する）
	int animCount; // 生成されてからのカウント
	bool isDelete; // 消滅フラグ
	bool isAttacked; // 攻撃済みかを取得するためのフラグ
};

// 攻撃用の雨粒のクラス
class ADropOfRain : public DropsBase
{
public:
	// 攻撃用の雨粒のクラスの初期化処理
	ADropOfRain(int pos_x, int pos_y, int power, int Acidic);
	// 画像ハンドルの破棄
	~ADropOfRain();
	// 攻撃用の雨粒の描画
	void Draw();
	// 攻撃用の雨粒の処理
	void Update();
private:
	int handle;	// 画像ハンドル
	int Acidic;	// 酸性力（プレイヤーの酸性力を保存する）
};

enum
{
	ThunderAnim_1,
	ThunderAnim_2,
	ThunderAnim_3,
	ThunderAnim_4,
	ThunderAnim_Max
};

// 攻撃用の雷のクラス
class ADropOfThunder : public DropsBase
{
public:
	// 攻撃用の雷のクラスの初期化処理
	ADropOfThunder(int pos_x, int pos_y, int power, int thunderdamage);
	// 画像ハンドルの破棄
	~ADropOfThunder();
	// 攻撃用の雷の描画
	void Draw();
	// 攻撃用の雷の処理
	void Update();
private:
	int handle[4];	// アニメーション画像ハンドル
	int ThunderDamage;	// 雷化ダメージ倍率（プレイヤーの雷化ダメージ倍率を保存する）
};
