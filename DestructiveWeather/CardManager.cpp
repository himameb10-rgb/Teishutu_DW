#include "CardManager.h"
#include "Cards.h"
#include "CardBase.h"
#include "DxLib.h"
#include "DW_InGame.h"
#include "Player.h"

CardBase* Candidate[NUMBEROFCANDIDATE];	// 選択肢として表示されるカードの配列

CardBase* BasicAdd_Candidate[NUMBEROFCANDIDATE];	// 基礎値強化の選択肢として表示されるカードの配列

bool isRerolling;	// カード配置中フラグ

bool isTrashing;	// カードを捨て中のフラグ

int RerollWindPos_x;

int windHandles[WindAnim_Max];

int windAnimCout;

void CardManager_Init()
{
	windHandles[WindAnim_1] = LoadGraph(ASSETS"WindAnim_1.png");
	windHandles[WindAnim_2] = LoadGraph(ASSETS"WindAnim_2.png");
	windHandles[WindAnim_3] = LoadGraph(ASSETS"WindAnim_3.png");
	windHandles[WindAnim_4] = LoadGraph(ASSETS"WindAnim_4.png");

	isRerolling = false;

	isTrashing = false;

	RerollWindPos_x = 0;

	windAnimCout = 0;
}

/******************************************************************************
* @fn Candidate_Select
* @brief 表示されるカードの抽選
* @return なし
* @detail レア度を確率で決め、各レア度の中からランダムな一枚を選出するのを３回繰り返す
******************************************************************************/
void Candidate_Select()
{	
	// もし前回のカードのポインタが残っていたら、メモリリークを防ぐために全て削除する
	for (int i = 0; i < NUMBEROFCANDIDATE; i++)
	{
		if (Candidate[i] != nullptr)
		{
			delete Candidate[i];
			Candidate[i] = nullptr;
		}
	}

	// ３回（表示される枚数）分繰り返す
	for (int i = 0; i < NUMBEROFCANDIDATE; i++)
	{
		CardRarity rarity;	// レア度
		int number;	// レア度の中のカードの番号

		int tmp = GetRand(9);	// 0～9のランダムな数字を得る
		if (tmp <= 5) rarity = CardRarity::Common;	// 5以下ならコモン
		else if (tmp <= 8) rarity = CardRarity::UnCommon;	// 6以上8以下ならアンコモン
		else rarity = CardRarity::Rare;	// 9ならレア

		// コモンなら
		if (rarity == CardRarity::Common)
		{
			// コモンの中から1枚選ぶ
			number = GetRand(CommonCards::CommonCard_Max - 1);
		}
		// アンコモンなら
		else if (rarity == CardRarity::UnCommon)
		{
			// アンコモンの中から1枚選ぶ
			number = GetRand(UnCommonCards::UnCommonCard_Max - 1);
		}
		// レアなら
		else if (rarity == CardRarity::Rare)
		{
			// レアの中から1枚選ぶ
			number = GetRand(RareCards::RareCard_Max - 1);
		}

		// 選ばれたカードを選択肢の配列に加える
		Candidate[i] = CreateCard(rarity, number);

		// ここでInit()を呼ぶ（座標を確定させる）
		int Pos_x = CARDSTARTPOS_X + i * (CARDWIDTH + 25);
		int Pos_y = CARDSTARTPOS_Y;
		Candidate[i]->Init(Pos_x, Pos_y);
	}	

	if (!isRerolling)
	{
		RerollWindPos_x = -CARDWIDTH;
		isRerolling = true;
		Play_Sound(Sounds::Wind_Sound, 50.0f);
	}
}

/******************************************************************************
* @fn Candidate_Draw
* @brief カードの描画を管理する
* @return なし
* @detail 通常は通常の描画、使用されたら蒸発のアニメーションを描画
******************************************************************************/
void Candidate_Draw()
{
	// カードの枚数文繰り返す
	for (int i = 0; i < NUMBEROFCANDIDATE; i++)
	{
		// カードがdeleteされていなかったら
		if (Candidate[i] != nullptr)
		{
			if (isTrashing || isRerolling)
			{
				Candidate[i]->Reroll_Draw(RerollWindPos_x);				
			}
			else
			{
				// カードが使用されていたら			// 蒸発アニメーション
				if (Candidate[i]->isChoice()) Candidate[i]->Evaporation();
				// されていなければ通常描画
				else Candidate[i]->Draw();
			}
		}	

		if (isTrashing || isRerolling)
		{
			int WindAnimindex = windAnimCout / 10;
			DrawExtendGraph(WINDPOS_X, WINDPOS_Y, WINDPOS_X + WIND_WIDTH, WINDPOS_Y + WIND_HEIGHT, windHandles[WindAnimindex], TRUE);

			windAnimCout++;
			if (windAnimCout == 40) windAnimCout = 0;

			RerollWindPos_x += 5;
		}
	}
}

/******************************************************************************
* @fn Candidate_Update
* @brief カードごとの Update を管理する
* @return なし
* @detail カードが使用されていたら抽選、蒸発アニメーション中なら何もしない、なにもされていなければそれぞれのUpdateを実行
******************************************************************************/
void Candidate_Update()
{
	if (isRerolling)
	{
		if (RerollWindPos_x > SCREENSIZE_X)
		{
			isRerolling = false;
			Stop_Sound(Sounds::Wind_Sound);

			RerollWindPos_x = -CARDWIDTH;
		}
	}
	else
	{
		// カードの枚数文繰り返す
		for (int i = 0; i < NUMBEROFCANDIDATE; i++)
		{
			// カードが一枚でも使用されて候補から消えていたら
			if (Candidate[i] == nullptr)
			{
				if (!isTrashing)
				{
					RerollWindPos_x = -CARDWIDTH;
					isTrashing = true;
					Play_Sound(Sounds::Wind_Sound, 50.0f);
				}
			}
		}

		if (!isTrashing)
		{
			// カードの枚数文繰り返す
			for (int i = 0; i < NUMBEROFCANDIDATE; i++)
			{
				// この候補が空なら次のカードの処理に移る
				if (Candidate[i] == nullptr) continue;

				// カード使用中（蒸発アニメーション中）でなければ Update を実行する
				if (!IsAnyChosen()) Candidate[i]->Update();
			}
		}		
	}	

	for (int i = 0; i < NUMBEROFCANDIDATE; i++)
	{
		// この候補が空なら次のカードの処理に移る
		if (Candidate[i] == nullptr) continue;

		// このカードの破棄フラグが立っていたら
		if (Candidate[i]->isDead())
		{
			// 削除する
			delete Candidate[i];

			// エラー防止のためnullポインタを入れる
			Candidate[i] = nullptr;
		}
	}

	if (isTrashing)
	{
		if (RerollWindPos_x > SCREENSIZE_X)
		{
			isTrashing = false;
			Stop_Sound(Sounds::Wind_Sound);

			RerollWindPos_x = -CARDWIDTH;

			if (ingame->GetWaitForAttack())
			{
				ingame->ChangeAttacking(true);
				ingame->ChangeWaitForAttack(false);
			}
			else Candidate_Select();
		}
	}
}

/******************************************************************************
* @fn IsAnyChosen
* @brief 使用されたカードがあるかの判定
* @return 使用されたカードがあればtrue、無ければfalse
* @detail 
******************************************************************************/
bool IsAnyChosen()
{
	for (int i = 0; i < NUMBEROFCANDIDATE; i++)
	{
		if (Candidate[i] != nullptr && Candidate[i]->isChoice())
			return true;
	}
	return false;
}

void BasicAdd_Candidate_Select()
{
	// もし前回のカードのポインタが残っていたら、メモリリークを防ぐために全て削除する
	for (int i = 0; i < NUMBEROFCANDIDATE; i++)
	{
		if (BasicAdd_Candidate[i] != nullptr)
		{
			delete BasicAdd_Candidate[i];
			BasicAdd_Candidate[i] = nullptr;
		}
	}

	// ３回（表示される枚数）分繰り返す
	for (int i = 0; i < NUMBEROFCANDIDATE; i++)
	{
		CardRarity rarity;	// レア度
		int number;	// レア度の中のカードの番号

		int tmp = GetRand(9);	// 0～9のランダムな数字を得る
		if (tmp <= 5) rarity = CardRarity::BasicAdd_Common;	// 5以下ならコモン
		else if (tmp <= 8) rarity = CardRarity::BasicAdd_UnCommon;	// 6以上8以下ならアンコモン
		else rarity = CardRarity::BasicAdd_Rare;	// 9ならレア

		// コモンなら
		if (rarity == CardRarity::BasicAdd_Common)
		{
			// コモンの中から1枚選ぶ
			number = GetRand(BasicAdd_CommonCards::BasicAdd_Common_Max - 1);
		}
		// アンコモンなら
		else if (rarity == CardRarity::BasicAdd_UnCommon)
		{
			// アンコモンの中から1枚選ぶ
			number = GetRand(BasicAdd_UnCommonCards::BasicAdd_UnCommon_Max - 1);
		}
		// レアなら
		else if (rarity == CardRarity::BasicAdd_Rare)
		{
			// レアの中から1枚選ぶ
			number = GetRand(BasicAdd_RareCards::BasicAdd_Rare_Max - 1);
		}

		// 選ばれたカードを選択肢の配列に加える
		BasicAdd_Candidate[i] = CreateCard(rarity, number);

		// ここでInit()を呼ぶ（座標を確定させる）
		int Pos_x = CARDSTARTPOS_X + i * (CARDWIDTH + 25);
		int Pos_y = CARDSTARTPOS_Y;
		BasicAdd_Candidate[i]->Init(Pos_x, Pos_y);
	}

	if (!isRerolling)
	{
		RerollWindPos_x = -CARDWIDTH;
		isRerolling = true;
		Play_Sound(Sounds::Wind_Sound, 50.0f);
	}
}

void BasicAdd_Candidate_Draw()
{
	// カードの枚数文繰り返す
	for (int i = 0; i < NUMBEROFCANDIDATE; i++)
	{
		// カードがdeleteされていなかったら
		if (BasicAdd_Candidate[i] != nullptr)
		{
			if (isTrashing || isRerolling)
			{
				BasicAdd_Candidate[i]->Reroll_Draw(RerollWindPos_x);
			}
			else
			{
				// カードが使用されていたら			// 蒸発アニメーション
				if (BasicAdd_Candidate[i]->isChoice()) BasicAdd_Candidate[i]->Evaporation();
				// されていなければ通常描画
				else BasicAdd_Candidate[i]->Draw();
			}
		}

		if (isTrashing || isRerolling)
		{
			int WindAnimindex = windAnimCout / 10;
			DrawExtendGraph(WINDPOS_X, WINDPOS_Y, WINDPOS_X + WIND_WIDTH, WINDPOS_Y + WIND_HEIGHT, windHandles[WindAnimindex], TRUE);

			windAnimCout++;
			if (windAnimCout == 40) windAnimCout = 0;

			RerollWindPos_x += 5;
		}
	}
}

void BasicAdd_Candidate_Update()
{
	if (isRerolling)
	{
		if (RerollWindPos_x > SCREENSIZE_X)
		{
			isRerolling = false;
			Stop_Sound(Sounds::Wind_Sound);

			RerollWindPos_x = -CARDWIDTH;
		}
	}
	else
	{
		// カードの枚数文繰り返す
		for (int i = 0; i < NUMBEROFCANDIDATE; i++)
		{
			// カードが一枚でも使用されて候補から消えていたら
			if (BasicAdd_Candidate[i] == nullptr)
			{
				if (!isTrashing)
				{
					RerollWindPos_x = -CARDWIDTH;
					isTrashing = true;
					Play_Sound(Sounds::Wind_Sound, 50.0f);
				}
			}
		}

		if (!isTrashing)
		{
			// カードの枚数文繰り返す
			for (int i = 0; i < NUMBEROFCANDIDATE; i++)
			{
				// この候補が空なら次のカードの処理に移る
				if (BasicAdd_Candidate[i] == nullptr) continue;

				// カード使用中（蒸発アニメーション中）でなければ Update を実行する
				if (!BasicAdd_IsAnyChosen()) BasicAdd_Candidate[i]->Update();
			}
		}
	}

	for (int i = 0; i < NUMBEROFCANDIDATE; i++)
	{
		// この候補が空なら次のカードの処理に移る
		if (BasicAdd_Candidate[i] == nullptr) continue;

		// このカードの破棄フラグが立っていたら
		if (BasicAdd_Candidate[i]->isDead())
		{
			// 削除する
			delete BasicAdd_Candidate[i];

			// エラー防止のためnullポインタを入れる
			BasicAdd_Candidate[i] = nullptr;
		}
	}

	if (isTrashing)
	{
		if (RerollWindPos_x > SCREENSIZE_X)
		{
			isTrashing = false;
			Stop_Sound(Sounds::Wind_Sound);

			RerollWindPos_x = -CARDWIDTH;

			ingame->Change_StageChanging(false);
			player->Player_Reset();
			Candidate_Select();
		}
	}
}

bool BasicAdd_IsAnyChosen()
{
	for (int i = 0; i < NUMBEROFCANDIDATE; i++)
	{
		if (BasicAdd_Candidate[i] != nullptr && BasicAdd_Candidate[i]->isChoice())
			return true;
	}
	return false;
}
