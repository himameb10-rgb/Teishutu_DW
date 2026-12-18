#include "DxLib.h"
#include "Publics.h"
#include "Player.h"
#include "Enemy.h"
#include "DW_InGame.h"
#include "CardManager.h"

Player* player;	// プレイヤーの実体

int Player_rainAnimCount = 0;	// プレイヤーの雨のアニメーションを動かす

/******************************************************************************
* @fn Player::Player
* @brief プレイヤーの実体がつくられたときに実行される
* @return なし
* @detail 画像ハンドルとその他変数の初期化
******************************************************************************/
Player::Player()
{
	clounHandle = LoadGraph(ASSETS"Player_Cloun.png");
	rainHandle[Player_Anim_1] = LoadGraph(ASSETS"Player_rain_1.png");
	rainHandle[Player_Anim_2] = LoadGraph(ASSETS"Player_rain_2.png");
	rainHandle[Player_Anim_3] = LoadGraph(ASSETS"Player_rain_3.png");

	Amount = 0;
	Power = 0;
	ThunderRate = 0;
	ThunderDamage = 0;
	Acidic = 0;

	addAmount = 0;
	addPower = 0;
	addThunderRate = 0;
	addThunderDamage = 0;
	addAcidic = 0;

	isStatusOpen = false;

	isDrawAmount = false;
	isDrawPower = false;
	isDrawThunderRate = false;
	isDrawThunderDamage = false;
	isDrawAcidic = false;

	letattack = false;
	attackCount = 0;

	movetoattackPosCount = MOVETOATTACKPOSFLAME;
}

/******************************************************************************
* @fn Player::~Player
* @brief プレイヤーの実体が破棄されたときに実行される
* @return なし
* @detail 画像ハンドルの破棄
******************************************************************************/
Player::~Player()
{
	DeleteGraph(clounHandle);
	for (int i = 0; i < Player_Anim_Max; i++)
		DeleteGraph(rainHandle[i]);
}

/******************************************************************************
* @fn Player_Reset
* @brief Playerのパラメーターのリセット
* @return なし
* @detail Playerの各パラメーターを初期値に戻す
******************************************************************************/
void Player::Player_Reset()
{
	Amount = DEFAULT_AMOUNT + addAmount;
	Power = DEFAULT_POWER + addPower;
	ThunderRate = DEFAULT_THUNDERRATE + addThunderRate;
	ThunderDamage = DEFAULT_THUNDERDAMAGE + addThunderDamage;
	Acidic = DEFAULT_ACIDIC + addAcidic;
}

void Player::Player_addStatusReset()
{
	addAmount = 0;
	addPower = 0;
	addThunderRate = 0;
	addThunderDamage = 0;
	addAcidic = 0;
}

/******************************************************************************
* @fn Player_Draw
* @brief 通常時のプレイヤーの描画
* @param DrawPos_x : 描画位置のX（左上）
* @param DrawPos_y : 描画位置のY（左上）
* @return なし
* @detail 受け取った X, Y を左上として、プレイヤー画像を描画する。
		　その下に雨のアニメーション。フラグが立っていたらステータスを表示する。
******************************************************************************/
void Player::Player_Draw(int DrawPos_x, int DrawPos_y)
{
	Player_ClounDraw(DrawPos_x, DrawPos_y);
	
	Player_RainDraw();

	if (isStatusOpen) Player_StatusDraw();
}

/******************************************************************************
* @fn Player::Player_ClounDraw
* @brief プレイヤーの雲の描画
* @param DrawPos_x : 描画位置のX（左上）
* @param DrawPos_y : 描画位置のY（左上）
* @return なし
* @detail 受け取った X, Y を左上として、プレイヤーの雲の画像を描画。
******************************************************************************/
void Player::Player_ClounDraw(int Pos_x, int Pos_y)
{
	DrawExtendGraph(Pos_x, Pos_y,
		Pos_x + PLAYER_CLOUNWIDTH, Pos_y + PLAYER_CLOUNHEIGHT,
		clounHandle, TRUE);
}

/******************************************************************************
* @fn Player::Player_RainDraw
* @brief プレイヤーの雨のアニメーションの描画
* @return なし
* @detail 
******************************************************************************/
void Player::Player_RainDraw()
{
	// 5フレームごとにアニメーションが切り替わる
	int index = (Player_rainAnimCount / 5) % Player_Anim_Max;
	// 雨のアニメーションの描画
	DrawExtendGraph(INGAME_PLAYERPOS_X, INGAME_PLAYERPOS_Y + PLAYER_CLOUNHEIGHT,
		INGAME_PLAYERPOS_X + PLAYER_RAINWIDTH, (INGAME_PLAYERPOS_Y + PLAYER_CLOUNHEIGHT) + PLAYER_RAINHEIGHT,
		rainHandle[index], TRUE);

	// 毎フレームカウントを加算
	Player_rainAnimCount++;
	// 数が大きくなりすぎてエラーを起こすのを防ぐため、一定の数になったらリセットする。（アニメーションに影響なし）
	if (Player_rainAnimCount == 40) Player_rainAnimCount = 0;
}

/******************************************************************************
* @fn Player::Player_Update
* @brief プレイヤーの通常時実行する処理
* @return なし
* @detail
******************************************************************************/
void Player::Player_Update()
{
	Player_StatusCheck();
}

/******************************************************************************
* @fn Player_StatusCheck
* @brief Playerのステータスを開く
* @return なし
* @detail マウスがプレイヤーと重なってたらステータスオープンのフラグを立てる
******************************************************************************/
void Player::Player_StatusCheck()
{
	int mx, my;	// マウスPos の X, Y
	GetMousePoint(&mx, &my);	// マウスの位置を取得

	// プレイヤーの画像の上だったら
	if (mx > INGAME_PLAYERPOS_X &&
		mx < INGAME_PLAYERPOS_X + PLAYER_CLOUNWIDTH &&
		my > INGAME_PLAYERPOS_Y &&
		my < INGAME_PLAYERPOS_Y + PLAYER_CLOUNHEIGHT + PLAYER_RAINHEIGHT)
	{
		// ステータスオープンのフラグを立てる
		isStatusOpen = true;

		if (mx > STATUS_X && mx < STATUS_X + STATUS_WIDTH && my > STATUS_Y + 5 + (DEFAULTFONTSIZE * 0) + (8 * 0) && my < STATUS_Y + 5 + (DEFAULTFONTSIZE * 0) + (8 * 0) + DEFAULTFONTSIZE)
		{
			isDrawAmount = true;

			isDrawPower = false;
			isDrawThunderRate = false;
			isDrawThunderDamage = false;
			isDrawAcidic = false;
		}
		else if (mx > STATUS_X && mx < STATUS_X + STATUS_WIDTH && my > STATUS_Y + 5 + (DEFAULTFONTSIZE * 1) + (8 * 1) && my < STATUS_Y + 5 + (DEFAULTFONTSIZE * 1) + (8 * 1) + DEFAULTFONTSIZE)
		{
			isDrawPower = true;

			isDrawAmount = false;
			isDrawThunderRate = false;
			isDrawThunderDamage = false;
			isDrawAcidic = false;
		}
		else if (mx > STATUS_X && mx < STATUS_X + STATUS_WIDTH && my > STATUS_Y + 5 + (DEFAULTFONTSIZE * 2) + (8 * 2) && my < STATUS_Y + 5 + (DEFAULTFONTSIZE * 2) + (8 * 2) + DEFAULTFONTSIZE)
		{
			isDrawThunderRate = true;

			isDrawAmount = false;
			isDrawPower = false;
			isDrawThunderDamage = false;
			isDrawAcidic = false;
		}
		else if (mx > STATUS_X && mx < STATUS_X + STATUS_WIDTH && my > STATUS_Y + 5 + (DEFAULTFONTSIZE * 3) + (8 * 3) && my < STATUS_Y + 5 + (DEFAULTFONTSIZE * 3) + (8 * 3) + DEFAULTFONTSIZE)
		{
			isDrawThunderDamage = true;

			isDrawAmount = false;
			isDrawPower = false;
			isDrawThunderRate = false;			
			isDrawAcidic = false;
		}
		else if (mx > STATUS_X && mx < STATUS_X + STATUS_WIDTH && my > STATUS_Y + 5 + (DEFAULTFONTSIZE * 4) + (8 * 4) && my < STATUS_Y + 5 + (DEFAULTFONTSIZE * 4) + (8 * 4) + DEFAULTFONTSIZE)
		{
			isDrawAcidic = true;

			isDrawAmount = false;
			isDrawPower = false;
			isDrawThunderRate = false;
			isDrawThunderDamage = false;
		}
		else
		{
			isDrawAmount = false;
			isDrawPower = false;
			isDrawThunderRate = false;
			isDrawThunderDamage = false;
			isDrawAcidic = false;
		}
	}
	// プレイヤーの画像から離れてたら　ステータスオープンのフラグを下ろす
	else isStatusOpen = false;
}

/******************************************************************************
* @fn Player_StatusDraw
* @brief Playerのステータスを描画する
* @return なし
* @detail 
******************************************************************************/
void Player::Player_StatusDraw()
{
	// 1. 描画モードを「半透明（アルファブレンド）」にして、不透明度を 128 に設定
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);

	// ステータス表示の枠を表示
	DrawBox(STATUS_X, STATUS_Y, STATUS_X + STATUS_WIDTH, STATUS_Y + STATUS_HEIGHT, GetColor(255, 255, 255), TRUE);

	// 3. 描画が終わったら、必ず「不透明（ノーブレンド）」に戻す！
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	SetFontSize(14);

	// 降雨量を表示
	DrawFormatString(STATUS_X + 5, STATUS_Y + 5 + (DEFAULTFONTSIZE * 0) + (8 * 0), GetColor(0, 0, 0), "降雨量　　　　　%d", Amount);
	// 重さを表示
	DrawFormatString(STATUS_X + 5, STATUS_Y + 5 + (DEFAULTFONTSIZE * 1) + (8 * 1), GetColor(0, 0, 0), "重さ　　　　　　%d", Power);
	// 雷化率を表示
	DrawFormatString(STATUS_X + 5, STATUS_Y + 5 + (DEFAULTFONTSIZE * 2) + (8 * 2), GetColor(0, 0, 0), "雷化率　　　　　%d%%", ThunderRate);
	// 雷ダメージ倍率を表示
	DrawFormatString(STATUS_X + 5, STATUS_Y + 5 + (DEFAULTFONTSIZE * 3) + (8 * 3), GetColor(0, 0, 0), "雷ダメージ倍率　%d%%", ThunderDamage);
	// 酸性力を表示
	DrawFormatString(STATUS_X + 5, STATUS_Y + 5 + (DEFAULTFONTSIZE * 4) + (8 * 4), GetColor(0, 0, 0), "酸性力　　　　　%d", Acidic);

	if (isDrawAmount)
	{
		DrawString(STATUS_X + 5, STATUS_Y + 5 + (DEFAULTFONTSIZE * 5) + (8 * 5) + 10,
			"降雨量(攻撃回数)\n"
			"一度の攻撃で\n"
			"降雨量の数値分の\n"
			"雨粒or雷を落とす。\n"
			"雨粒が敵にあたるたびに\n"
			"敵に湿潤値が1蓄積する。"
			, GetColor(0, 0, 0));
	}
	else if (isDrawPower)
	{
		DrawString(STATUS_X + 5, STATUS_Y + 5 + (DEFAULTFONTSIZE * 5) + (8 * 5) + 10,
			"重さ(攻撃力)\n"
			"雨粒一粒が\n"
			"敵に与えるダメージの量。"
			, GetColor(0, 0, 0));
	}
	else if (isDrawThunderRate)
	{
		DrawString(STATUS_X + 5, STATUS_Y + 5 + (DEFAULTFONTSIZE * 5) + (8 * 5) + 10,
			"雷化率\n"
			"雨粒は雷化率の確率で\n"
			"雷に変化する。\n"
			"雷が敵にあたるたびに\n"
			"敵の湿潤値は0に戻る。"
			, GetColor(0, 0, 0));
	}
	else if (isDrawThunderDamage)
	{
		DrawString(STATUS_X + 5, STATUS_Y + 5 + (DEFAULTFONTSIZE * 5) + (8 * 5) + 10,
			"雷ダメージ倍率\n"
			"雷は\n"
			"重さの雷ダメージ倍率%の\n"
			"ダメージを与える。\n"
			"雷ダメージは\n"
			"敵の湿潤値分軽減される。"
			, GetColor(0, 0, 0));
	}
	else if (isDrawAcidic)
	{
		DrawString(STATUS_X + 5, STATUS_Y + 5 + (DEFAULTFONTSIZE * 5) + (8 * 5) + 10,
			"酸性力\n"
			"雨粒一粒が\n"
			"敵に与える酸値の量。\n"
			"酸値が敵のHPを超えると\n"
			"即座に敵のHPを0にする。\n"
			"蓄積した酸値は\n"
			"HPバーに紫で表示される。"
			, GetColor(0, 0, 0));
	}
}

/******************************************************************************
* @fn Player::Player_AttackDraw
* @brief 攻撃時の雲の描画
* @param attackPos_x : 攻撃時のpositionのx
* @param attackPos_y : 攻撃時のpositionのy
* @return なし
* @detail 通常のpositionから敵頭上に移動して、攻撃が終わったら通常のpositionに帰ってくる
******************************************************************************/
void Player::Player_AttackDraw(int attackPos_x, int attackPos_y)
{
	// 攻撃許可が出ていなければ
	if (!letattack)
	{
		// カウントがプラスならそのまま使う
		if (movetoattackPosCount > 0)
		{
			// 敵の上まで１０フレームで移動する
			Player_ClounDraw(INGAME_PLAYERPOS_X + ((((attackPos_x - INGAME_PLAYERPOS_X) * ((float)(MOVETOATTACKPOSFLAME - movetoattackPosCount) / (float)MOVETOATTACKPOSFLAME)))),
				INGAME_PLAYERPOS_Y + ((((attackPos_y - INGAME_PLAYERPOS_Y) * ((float)(MOVETOATTACKPOSFLAME - movetoattackPosCount) / (float)MOVETOATTACKPOSFLAME)))));
		}
		// マイナスならマイナスをかけてプラスにして使う
		else if (movetoattackPosCount < 0)
		{
			// 元の位置まで１０フレームで移動する
			Player_ClounDraw(INGAME_PLAYERPOS_X + ((((attackPos_x - INGAME_PLAYERPOS_X) * ((float)(MOVETOATTACKPOSFLAME - -movetoattackPosCount) / (float)MOVETOATTACKPOSFLAME)))),
				INGAME_PLAYERPOS_Y + ((((attackPos_y - INGAME_PLAYERPOS_Y) * ((float)(MOVETOATTACKPOSFLAME - -movetoattackPosCount) / (float)MOVETOATTACKPOSFLAME)))));
		}

		// 10～-10までカウントダウンする
		movetoattackPosCount--;

		// カウントが-10になったら
		if (movetoattackPosCount == -MOVETOATTACKPOSFLAME)
		{
			// カウントを１０に戻す
			movetoattackPosCount = MOVETOATTACKPOSFLAME;
			// 攻撃ターンを終了する
			ingame->ChangeAttacking(false);
			Candidate_Select();
		}

		// カウントが０になったら（敵の真上に到着したら）
		if (movetoattackPosCount == 0)
		{
			// 攻撃許可を出す
			letattack = true;
		}
	}
	// 攻撃許可が出ていれば
	else
	{
		// 攻撃中の雲の描画
		Player_ClounDraw(attackPos_x, attackPos_y);

		for (auto drop : drops)
		{
			drop->Draw();
		}
	}
}

/******************************************************************************
* @fn Player::Player_AttackUpdate
* @brief 攻撃時、雨粒と雷を生成する
* @param attackPos_x : 攻撃時のpositionのx
* @param attackPos_y : 攻撃時のpositionのy
* @return なし
* @detail 雷化の確率を計算し、それぞれ雷か雨粒を生成する
******************************************************************************/
void Player::Player_AttackUpdate(int attackPos_x, int attackPos_y)
{
	if (letattack)
	{
		// 攻撃回数のカウントを増やす
		attackCount++;

		// 現在の攻撃回数が降雨量（攻撃回数）を超えていなければ
		if (attackCount <= Amount)
		{
			// 雷化（クリティカル）率の抽選
			int Probability = GetRand(99) + 1;	// 1～100
			// 抽選の結果が雷化（クリティカル）率の値より低ければ（クリティカルならば）
			if (Probability <= ThunderRate)
			{
				// 雲の幅の中でランダムなX座標を取得
				int pos_x = GetRand(PLAYER_CLOUNWIDTH) + attackPos_x;
				drops.push_back(new ADropOfThunder(pos_x, attackPos_y + PLAYER_CLOUNHEIGHT, Power, ThunderDamage));

				Play_Sound(Sounds::Thunder_Sound, 50.0f);
			}
			// 抽選の結果が雷化（クリティカル）率の値より高ければ（クリティカルでなければ）
			else
			{
				// 雲の幅の中でランダムなX座標を取得
				int pos_x = GetRand(PLAYER_CLOUNWIDTH) + attackPos_x;

				// 取得したｘ座標、雲の下限の高さに雨粒を生成し、管理するためのvectorに入れる
				drops.push_back(new ADropOfRain(pos_x, attackPos_y + PLAYER_CLOUNHEIGHT, Power, Acidic));

				if (CheckSoundMem(sounds[Rain_Sound].handle) != 1) Play_Sound(Sounds::Rain_Sound, 50.0f);
			}			
		}

		if (drops.empty())
		{
			Stop_Sound(Sounds::Rain_Sound);

			// 攻撃中のフラグを下ろす
			letattack = false;

			enemies[StageCount]->Enemy_DecreaseRemainingDays();

			// カウントを攻撃ごとの選択回数に戻す
			ingame->Change_canSelectCount();

			// てきのHPが０なら
			if (enemies[StageCount]->Enemy_GetHp() == 0) enemies[StageCount]->Enemy_ChangeDead(true);
		}
		else
		{
			for (auto drop = drops.begin(); drop != drops.end();)
			{
				(*drop)->Update();

				if ((*drop)->Drops_GetDelete())
				{
					delete* drop;
					drop = drops.erase(drop);
				}
				else
				{
					drop++;
				}
			}
		}
	}
}

#pragma region Playerの戦闘中の強化の関数
/******************************************************************************
* @fn Add_Amount
* @brief Playerの雨量（攻撃回数）を変更する
* @param value : 降雨量（攻撃回数）の増加量
* @return なし
* @detail　引数は + でも - でも可
******************************************************************************/
void Player::Add_Amount(int value)
{
	Amount += value;

	if (Amount < 0) Amount = 0;
}

/******************************************************************************
* @fn Add_Power
* @brief Playerの攻撃力を変更する
* @param value : 攻撃力の増加量
* @return なし
* @detail　引数は + でも - でも可
******************************************************************************/
void Player::Add_Power(int value)
{
	Power += value;

	if (Power < 0) Power = 0;
}

/******************************************************************************
* @fn Add_ThunderRate
* @brief Playerの雷化（クリティカル ）率を変更する
* @param value : 雷化（クリティカル ）率の増加量
* @return なし
* @detail　引数は + でも - でも可
******************************************************************************/
void Player::Add_ThunderRate(int value)
{
	ThunderRate += value;

	if (ThunderRate < 0) ThunderRate = 0;
	if (ThunderRate > 100) ThunderRate = 100;
}

/******************************************************************************
* @fn Add_ThunderDamage
* @brief Playerの雷化（クリティカル ）ダメージ倍率を変更する
* @param value : 雷化（クリティカル ）ダメージ倍率の増加量
* @return なし
* @detail　引数は + でも - でも可
******************************************************************************/
void Player::Add_ThunderDamage(int value)
{
	ThunderDamage += value;

	if (ThunderDamage < 0) ThunderDamage = 0;
}

/******************************************************************************
* @fn Add_Acidi
* @brief Playerの酸性力（ 一回の攻撃で与える酸の値 ）を変更する
* @param value : 酸性力（ 一回の攻撃で与える酸の値 ）の増加量
* @return なし
* @detail　引数は + でも - でも可
******************************************************************************/
void Player::Add_Acidic(int value)
{
	Acidic += value;

	if (Acidic < 0) Acidic = 0;
}
#pragma endregion

#pragma region Playerの基礎値アップの関数
// Playerの基礎雨量（攻撃回数）を変更する
void Player::Add_BasicAmount(int value)
{
	addAmount += value;
}

// Playerの基礎攻撃力を変更する
void Player::Add_BasicPower(int value)
{
	addPower += value;
}

// Playerの基礎雷化（クリティカル ）率を変更する
void Player::Add_BasicThunderRate(int value)
{
	addThunderRate += value;
}

// Playerの基礎雷化（クリティカル ）ダメージ倍率を変更する
void Player::Add_BasicThunderDamage(int value)
{
	addThunderDamage += value;
}

// Playerの基礎酸性力（ 一回の攻撃で与える酸の値 ）を変更する
void Player::Add_BasicAcidic(int value)
{
	addAcidic += value;
}
#pragma endregion

/******************************************************************************
* @fn Player::Reset_AttackCount
* @brief 現在の攻撃で攻撃した回数をリセットする
* @return なし
* @detail　
******************************************************************************/
void Player::Reset_AttackCount()
{
	attackCount = 0;
}

/******************************************************************************
* @fn Player_Init
* @brief Playerの実体の作成
* @return なし
* @detail
******************************************************************************/
void Player_Init()
{
	player = new Player();
}
