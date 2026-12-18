#include "CardBase.h"
#include "DxLib.h"
#include "Publics.h"
#include "DW_InGame.h"
#include "CardManager.h"

/******************************************************************************
* @fn CardBase::CardBase
* @brief すべてのカードに共通する初期化処理
* @return　なし
* @detail 蒸発の画像の読み込み、すべてのカードで同じ動きをする変数の初期化
******************************************************************************/
CardBase::CardBase()
{
	watervaporHandle[0] = LoadGraph(ASSETS"WaterVapor_1.png");
	watervaporHandle[1] = LoadGraph(ASSETS"WaterVapor_2.png");
	watervaporHandle[2] = LoadGraph(ASSETS"WaterVapor_3.png");

	isfixedpositioning = false;
	selected = false;
	clicked = false;
	choice = false;

	cardHandle = 0;
	text_1 = "";
	text_2 = "";
	h = 0;
	w = 0;
	x = 0;
	y = 0;
	mx = my = 0;
	fixedposition_x = 0;

	evaporationAnimCount = 0;	
	dead = false;
}

/******************************************************************************
* @fn CardBase::~CardBase
* @brief カードの破棄処理
* @return　なし
* @detail カードと蒸発アニメーションの画像ハンドルを破棄する
******************************************************************************/
CardBase::~CardBase()
{
	// カード画像の破棄
	DeleteGraph(cardHandle);
	// 蒸発アニメーションの破棄
	for (int i = 0; i < (sizeof(watervaporHandle) / sizeof(watervaporHandle[0])); i++)
	{
		DeleteGraph(watervaporHandle[i]);
	}
}

/******************************************************************************
* @fn CardBase::Init
* @brief カードの初期位置設定
* @param Pos_x : カードの描画されるべき位置の左上のｘ
* @param Pos_y : カードの描画されるべき位置の左上のｙ
* @return　なし
* @detail 引数とマクロ定義をもとにカードの位置とサイズを変数に保存する
******************************************************************************/
void CardBase::Init(int Pos_x, int Pos_y)
{
	x = -CARDWIDTH;
	y = Pos_y;
	w = CARDWIDTH;
	h = CARDHEIGHT;
	fixedposition_x = Pos_x;
}

/******************************************************************************
* @fn CardBase::Update
* @brief 毎フレームカードの監視をする
* @return 
* @detail マウスの位置を取得し、重なっているか、クリックされているかをチェックする
******************************************************************************/
void CardBase::Update()
{
	// マウスの位置を取得する
	GetMousePoint(&mx, &my);

	// マウスがカードに重なってたら
	if (mx > x && mx < x + w && my > y && my < y + h)
	{
		// 選択中にする
		selected = true;

		// 前フレームに左クリックがなくて、今回フレームに左クリックがあったら
		if ((nowInput & MOUSE_INPUT_LEFT) && !(currentInput & MOUSE_INPUT_LEFT))
		{
			// クリックされたフラグを立てる
			clicked = true;
		}

		// 前フレームに左クリックがあり、今回フレームに左クリックがなくなって、クリックされたフラグが立っていたら
		if (!(nowInput & MOUSE_INPUT_LEFT) && (currentInput & MOUSE_INPUT_LEFT) && clicked)
		{
			// クリックされたフラグを下ろす
			clicked = false;

			// カードの効果を発動する
			Selected();

			// 消えるときのアニメーションのカウントを０にする
			evaporationAnimCount = 0;
		}
	}
	// 重なっていなかったら選択されていないにする
	else selected = false;

	// 今回フレームに左クリックがなかったら  クリックされたフラグを下ろす
	if (!(nowInput & MOUSE_INPUT_LEFT)) clicked = false;
}

/******************************************************************************
* @fn CardBase::Draw
* @brief カードを描画する
* @return なし
* @detail　Initで保存された x, y, w, h をもとにカードを描画する
******************************************************************************/
void CardBase::Draw()
{
	// 選ばれてたら
	if (selected)
	{
		// 黄色い枠を追加する
		DrawBox(x - 10, y - 10, x + w + 10, y + h + 10, GetColor(255, 255, 0), TRUE);
		// 通常より10大きいサイズで表示する
		DrawExtendGraph(x - 5, y - 5, x + w + 5, y + h + 5, cardHandle, TRUE);

		if (text_2.length() > text_1.length()) SetFontSize(60 / (text_2.length() / 2));
		else SetFontSize(60 / (text_1.length() / 2));
		if (GetFontSize() > DEFAULTFONTSIZE) SetFontSize(DEFAULTFONTSIZE);
		DrawString((x - 5) + TEXTPOS_X, (y) + TEXTPOS_Y, text_1.c_str(), GetColor(0, 0, 0));
		if (text_2.length() != 0)
		{
			DrawString((x - 5) + TEXTPOS_X, (y) + TEXTPOS_Y + 5 + GetFontSize(), text_2.c_str(), GetColor(0, 0, 0));
		}
	}
	// 通常サイズで描画
	else 
	{
		DrawExtendGraph(x, y, x + w, y + h, cardHandle, TRUE);

		if (text_2.length() > text_1.length()) SetFontSize(55 / (text_2.length() / 2));
		else SetFontSize(55 / (text_1.length() / 2));
		if (GetFontSize() > DEFAULTFONTSIZE) SetFontSize(DEFAULTFONTSIZE);
		DrawString(x + TEXTPOS_X, y + TEXTPOS_Y, text_1.c_str(), GetColor(0, 0, 0));
		if (text_2.length() != 0)
		{
			DrawString(x + TEXTPOS_X, y + TEXTPOS_Y + 5 + GetFontSize(), text_2.c_str(), GetColor(0, 0, 0));
		}
	}

	SetFontSize(DEFAULTFONTSIZE);
}

/******************************************************************************
* @fn CardBase::Evaporation
* @brief カード選択後の蒸発アニメーションの処理
* @return なし
* @detail　蒸発アニメーションを再生後だんだん透明にする
******************************************************************************/
void CardBase::Evaporation()
{
	int index;	// 描画するハンドルの番号

	// カウントが５未満なら
	if (evaporationAnimCount < 5) index = 0;
	// カウントが５以上１０未満なら
	else if (evaporationAnimCount < 10) index = 1;
	// カウントが１０以上なら
	else index = 2;

	// 最後の画像の時
	if (index == 2)
	{
		// 時間経過でだんだん透明になっていく描画設定
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 255 - evaporationAnimCount * 8);
	}

	// カードの真ん中の位置に画像の描画
	DrawExtendGraph((x + (w / 2)) - (WATERVAPORWIDTH / 2),
		(y + (h / 2)) - (WATERVAPORHEIGHT / 2),
		(x + (w / 2)) - (WATERVAPORWIDTH / 2) + WATERVAPORWIDTH,
		(y + (h / 2)) - (WATERVAPORHEIGHT / 2) + WATERVAPORHEIGHT,
		watervaporHandle[index], TRUE);

	// 描画設定をデフォルトに戻しておく
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	// カウントアップ
	evaporationAnimCount++;

	// 透明度がほぼ０になったら
	if (evaporationAnimCount > 255 / 8)
	{
		// カードの消滅フラグを立てる
		dead = true;
	}
}

/******************************************************************************
* @fn CardBase::Selected
* @brief カード選択時の共通処理
* @return なし
* @detail　使用されたフラグを立て、選択回数をカウントアップする
******************************************************************************/
void CardBase::Selected()
{
	// 使用されたフラグを立てる
	choice = true;
	Play_Sound(Sounds::Evaporation_Sound, 50.0f);

	isRerolled = false;
}


void CardBase::Reroll_Draw(int Pos_x)
{
	if (isRerolling)
	{
		if (Pos_x > fixedposition_x)
		{
			x = fixedposition_x;
			isfixedpositioning = true;
		}
		else
		{
			x = Pos_x;
		}
	}

	if (isTrashing)
	{
		if (Pos_x > x)
		{
			x = Pos_x;
		}

		if (x > SCREENSIZE_X)
		{
			dead = true;
		}
	}

	CardBase::Draw();
}

/******************************************************************************
* @fn CardBase::isChoice
* @brief 外部から choice の内容を取得するための関数
* @return choice の内容（true or false）
* @detail　
******************************************************************************/
bool CardBase::isChoice()
{
	return choice;
}

/******************************************************************************
* @fn CardBase::isDead
* @brief 外部から dead の内容を取得するための関数
* @return dead の内容（true or false）
* @detail　
******************************************************************************/
bool CardBase::isDead()
{
	return dead;
}