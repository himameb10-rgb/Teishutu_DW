#include "ButtonBase.h"

/******************************************************************************
* @fn ButtonBase::ButtonBase
* @brief ボタンの実体が作られたときに自動で実行される
* @return なし
* @detail 引数で受け取った情報を変数に保存する
******************************************************************************/
ButtonBase::ButtonBase(int Pos_x, int Pos_y, int width, int height, std::string text, int handle, int selectedhandle)
{
	ButtonHandle = handle;
	ButtonSelectedHandle = selectedhandle;

	x = Pos_x;
	y = Pos_y;
	w = width;
	h = height;
	txt = text;

	selected = false;
	clicked = false;
	mx = 0;
	my = 0;
}

/******************************************************************************
* @fn Button::Update
* @brief 毎フレームボタンの監視をする
* @return ボタンのクリックがあればそのボタンの移動先。何もなければ現在シーン
* @detail マウスの位置を取得し、重なっているか、クリックされているかをチェックする
******************************************************************************/
void ButtonBase::Update()
{
	// マウスの位置を取得する
	GetMousePoint(&mx, &my);

	// マウスがボタンと重なってたら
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

			// ボタンの効果を発動する
			Clicked();
		}
	}
	// 重なっていなかったら選択されていないにする
	else selected = false;

	// 今回フレームに左クリックがなかったら  クリックされたフラグを下ろす
	if (!(nowInput & MOUSE_INPUT_LEFT)) clicked = false;
}

Scene ButtonBase::GetNowReturnScene()
{
	return NowScene;
}

void ButtonBase::ChangeDraw()
{
	// 選択されていなければ未選択の画像を描画
	if (selected == false) DrawExtendGraph(x, y, x + w, y + h, ButtonHandle, TRUE);
	// 選択されていれば選択時の画像を描画
	else DrawExtendGraph(x, y, x + w, y + h, ButtonSelectedHandle, TRUE);
}

void ButtonBase::AddDraw()
{
	DrawExtendGraph(x, y, x + w, y + h, ButtonHandle, TRUE);

	if (selected)
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 40);
		DrawBox(x, y, x + w, y + h, GetColor(0, 0, 0), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

		DrawExtendGraph(x, y + h, x + w, y + h + 32, ButtonSelectedHandle, TRUE);
	}

}

void ButtonBase::StringDraw()
{
	// ボタンの真ん中に文字列を描画
	DrawString((x + (w / 2)) - (((txt.length() / 2) * DEFAULTFONTSIZE) / 2), (y + (h / 2)) - (DEFAULTFONTSIZE / 2), txt.c_str(), GetColor(0, 0, 0));
}