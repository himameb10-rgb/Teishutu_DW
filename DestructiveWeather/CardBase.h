#pragma once
#include <string>

#define CARDWIDTH	96	// カードの幅
#define CARDHEIGHT	144	// カードの高さ
#define TEXTPOS_X 15
#define TEXTPOS_Y 90
#define WATERVAPORWIDTH	84	// 水蒸気のアニメーションの幅
#define WATERVAPORHEIGHT 144	// 水蒸気のアニメーションの高さ

// すべてのカードの親となるクラス
class  CardBase
{
public:
	CardBase();	// すべてのカードに共通する初期化処理
	~CardBase();	// カードの破棄処理
	virtual void Init(int Pos_x, int Pos_y);	// カードの初期位置設定
	virtual void Update();	// 毎フレームカードの監視をする
	virtual void Draw();	// カードを描画する
	virtual void Evaporation();	// カード選択後の蒸発アニメーションの処理
	virtual void Selected();	// カード選択時の共通処理
	virtual void Reroll_Draw(int Pos_x);	
	virtual bool isChoice();	// 外部から choice の内容を取得するための関数
	virtual bool isDead();	// 外部から dead の内容を取得するための関数
protected:
	int cardHandle;	// カードの画像ハンドル
	std::string text_1;
	std::string text_2;
	int watervaporHandle[3];	// 水蒸気の画像ハンドル
	int mx, my;	// マウスの位置を取得する変数
	int x, y;	// カードの左上の x, y
	int w, h;	// カードの幅と高さ
	int fixedposition_x;	// 選択待ちの時のカードのｘ

	bool isfixedpositioning;	// 選択待ちの位置についたか
	bool selected;	// 選択されているかのフラグ
	bool clicked;	// クリックされたかのフラグ
	bool choice;	// カードの効果を発動したかのフラグ

	int evaporationAnimCount;	// カードが消えるときのアニメーションカウント
	bool dead;	// カードを廃棄するフラグ
};