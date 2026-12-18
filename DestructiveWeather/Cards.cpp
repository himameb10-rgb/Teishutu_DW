#include "Cards.h"
#include "DxLib.h"
#include "Publics.h"
#include "Player.h"
#include "DW_InGame.h"

/******************************************************************************
* @fn CreateCard
* @brief 選択肢ようにカードの実体を作る
* @return カードの実体
* @detail 受け取ったレア度、番号から対応したカードの実態を返す。新しいカードを作るたびここに追加する。
******************************************************************************/
CardBase* CreateCard(CardRarity rarity, int number)
{
	// コモンカード
	if (rarity == CardRarity::Common)
	{
		switch (number)
		{
		case Common_Amount: return new common_amount();
		case Common_Power: return new common_power();
		case Common_ThunderRate: return new common_thunderrate();
		case Common_ThunderDamage: return new common_thunderdamage();
		case Common_Acidic: return new common_acidic();
			break;
		}
	}
	// アンコモンカード
	else if (rarity == CardRarity::UnCommon)
	{
		switch (number)
		{
		case Uncommon_Amount: return new uncommon_amount();
		case Uncommon_Power: return new uncommon_power();
		case Uncommon_ThunderRate: return new uncommon_thunderrate();
		case Uncommon_ThunderDamage: return new uncommon_thunderdamage();
		case Uncommon_Acidic: return new uncommon_acidic();
		case Uncommon_AmountUp_PowerDown: return new uncommon_amountUp_powerDown();
		case Uncommon_AmountUp_ThunderDamageDown: return new uncommon_amountUp_thunderdamageDown();
		case Uncommon_PowerUp_AcidicDown: return new uncommon_powerUp_acidicDown();
		case Uncommon_PowerUp_ThunderDamageDown: return new uncommon_powerUp_thunderrateDown();
		case Uncommon_ThunderRateUp_AcidicDown: return new uncommon_thunderrateUp_acidicDown();
		case Uncommon_ThunderRateUp_AmountDown: return new  uncommon_thunderrateUp_amountDown();
		case Uncommon_ThunderDamageUp_AmountDown: return new uncommon_thunderdamageUp_amountDown();
		case Uncommon_ThunderDamageUp_ThunderRateDown: return new uncommon_thunderdamageUp_thunderrateDown();
		case Uncommon_AcidicUp_AmountDown: return new uncommon_acidicUp_amountDown();
		case Uncommon_AcidicUp_PowerDown: return new uncommon_acidicUp_powerDown();
			break;
		}
	}
	// レアカード
	else if (rarity == CardRarity::Rare)
	{
		switch (number)
		{
		case Rare_Amount: return new rare_amount();
		case Rare_Power: return new rare_power();
		case Rare_ThunderRate: return new rare_thunderrate();
		case Rare_ThunderDamage: return new rare_thunderdamage();
		case Rare_Acidic: return new rare_acidic();
			break;
		}
	}
	// 基礎値アップのコモンカード
	else if (rarity == CardRarity::BasicAdd_Common)
	{
		switch (number)
		{
		case BasicAdd_Common_Amount: return new basicadd_Common_amount();
			break;
		}
	}
	// 基礎値アップのアンコモンカード
	else if (rarity == CardRarity::BasicAdd_UnCommon)
	{
		switch (number)
		{
		case BasicAdd_UnCommon_Amount: return new basicadd_UnCommon_amount();
			break;
		}
	}
	// 基礎値アップのレアカード
	else if (rarity == CardRarity::BasicAdd_Rare)
	{
		switch (number)
		{
		case BasicAdd_Rare_Amount: return new basicadd_Rare_amount();
			break;
		}
	}

	return nullptr;
}

// コモンの戦闘中強化カードの関数がまとめられてる
#pragma region commonのカードの関数
#pragma region	 common_amountの関数
/******************************************************************************
* @fn common_amount::common_amount
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
common_amount::common_amount()
{
	cardHandle = LoadGraph(ASSETS CARDS COMMON_CARDS "common_amount.png");
	text_1 = "降雨量 +1";
	add_amount = 1;
}

/******************************************************************************
* @fn common_amount::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void common_amount::Selected()
{
	player->Add_Amount(add_amount);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region common_powerの関数
/******************************************************************************
* @fn common_power::common_power
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
common_power::common_power()
{
	cardHandle = LoadGraph(ASSETS CARDS COMMON_CARDS "common_power.png");
	text_1 = "重さ +1";
	add_power = 1;
}

/******************************************************************************
* @fn common_power::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void common_power::Selected()
{
	player->Add_Power(add_power);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region common_thunderrateの関数
/******************************************************************************
* @fn common_thunderrate::common_thunderrate
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
common_thunderrate::common_thunderrate()
{
	cardHandle = LoadGraph(ASSETS CARDS COMMON_CARDS "common_thunderrate.png");
	text_1 = "雷化率 +1";
	add_thunderrate = 1;
}

/******************************************************************************
* @fn common_thunderrate::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void common_thunderrate::Selected()
{
	player->Add_ThunderRate(add_thunderrate);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region common_thunderdamageの関数
/******************************************************************************
* @fn common_thunderdamage::common_thunderdamage
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
common_thunderdamage::common_thunderdamage()
{
	cardHandle = LoadGraph(ASSETS CARDS COMMON_CARDS "common_thunderdamage.png");
	text_1 = "雷ダメージ +1";
	add_thunderdamage = 1;
}

/******************************************************************************
* @fn common_thunderdamage::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void common_thunderdamage::Selected()
{
	player->Add_ThunderDamage(add_thunderdamage);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region common_acidicの関数
/******************************************************************************
* @fn common_acidic::common_acidic
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
common_acidic::common_acidic()
{
	cardHandle = LoadGraph(ASSETS CARDS COMMON_CARDS "common_acidic.png");
	text_1 = "酸性力 +1";
	add_acidic = 1;
}

/******************************************************************************
* @fn common_acidic::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void common_acidic::Selected()
{
	player->Add_Acidic(add_acidic);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion
#pragma endregion


// アンコモンの戦闘中強化カードの関数がまとめられてる
#pragma region uncommonのカードの関数
#pragma region	uncommon_amountの関数
/******************************************************************************
* @fn uncommon_amount::uncommon_amount
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
uncommon_amount::uncommon_amount()
{
	cardHandle = LoadGraph(ASSETS CARDS UNCOMMON_CARDS "uncommon_amount.png");
	text_1 = "降雨量 +5";
	add_amount = 5;
}

/******************************************************************************
* @fn uncommon_amount::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void uncommon_amount::Selected()
{
	player->Add_Amount(add_amount);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region	uncommon_powerの関数
/******************************************************************************
* @fn uncommon_power::umcommon_power
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
uncommon_power::uncommon_power()
{
	cardHandle = LoadGraph(ASSETS CARDS UNCOMMON_CARDS "uncommon_power.png");
	text_1 = "重さ +5";
	add_power = 5;
}

/******************************************************************************
* @fn uncommon_power::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void uncommon_power::Selected()
{
	player->Add_Power(add_power);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region	uncommon_thunderrateの関数
/******************************************************************************
* @fn uncommon_thunderrate::umcommon_thunderrate
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
uncommon_thunderrate::uncommon_thunderrate()
{
	cardHandle = LoadGraph(ASSETS CARDS UNCOMMON_CARDS "uncommon_thunderrate.png");
	text_1 = "雷化率 +5";
	add_thunderrate = 5;
}

/******************************************************************************
* @fn uncommon_thunderrate::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void uncommon_thunderrate::Selected()
{
	player->Add_ThunderRate(add_thunderrate);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region	uncommon_thunderdamageの関数
/******************************************************************************
* @fn uncommon_thunderdamage::umcommon_thunderdamage
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
uncommon_thunderdamage::uncommon_thunderdamage()
{
	cardHandle = LoadGraph(ASSETS CARDS UNCOMMON_CARDS "uncommon_thunderdamage.png");
	text_1 = "雷ダメージ +5";
	add_thunderdamage = 5;
}

/******************************************************************************
* @fn uncommon_thunderdamage::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void uncommon_thunderdamage::Selected()
{
	player->Add_ThunderDamage(add_thunderdamage);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region	uncommon_acidicの関数
/******************************************************************************
* @fn uncommon_acidic::umcommon_acidic
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
uncommon_acidic::uncommon_acidic()
{
	cardHandle = LoadGraph(ASSETS CARDS UNCOMMON_CARDS "uncommon_acidic.png");
	text_1 = "酸性力 +5";
	add_acidic = 5;
}

/******************************************************************************
* @fn uncommon_acidic::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void uncommon_acidic::Selected()
{
	player->Add_Acidic(add_acidic);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region	uncommon_amountUp_powerDownの関数
/******************************************************************************
* @fn uncommon_amountUp_powerDown::uncommon_amountUp_powerDown
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
uncommon_amountUp_powerDown::uncommon_amountUp_powerDown()
{
	cardHandle = LoadGraph(ASSETS CARDS UNCOMMON_CARDS "uncommon_amountUp_powerDown.png");
	text_1 = "降雨量 +8";
	text_2 = "重さ -3";
	add_amount = 8;
	decrease_power = -3;
}

/******************************************************************************
* @fn uncommon_amountUp_powerDown::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void uncommon_amountUp_powerDown::Selected()
{
	player->Add_Amount(add_amount);
	player->Add_Power(decrease_power);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region uncommon_amountUp_thunderdamageDownの関数
/******************************************************************************
* @fn uncommon_amountUp_thunderdamageDown::uncommon_amountUp_thunderdamageDown
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
uncommon_amountUp_thunderdamageDown::uncommon_amountUp_thunderdamageDown()
{
	cardHandle = LoadGraph(ASSETS CARDS UNCOMMON_CARDS "uncommon_amountUp_thunderdamageDown.png");
	text_1 = "降雨量 +8";
	text_2 = "雷ダメージ -3";
	add_amount = 8;
	decrease_thunderdamage = -3;
}

/******************************************************************************
* @fn uncommon_amountUp_thunderdamageDown::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void uncommon_amountUp_thunderdamageDown::Selected()
{
	player->Add_Amount(add_amount);
	player->Add_ThunderDamage(decrease_thunderdamage);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region uncommon_powerUp_acidicDownの関数
/******************************************************************************
* @fn uncommon_powerUp_acidicDown::uncommon_powerUp_acidicDown
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
uncommon_powerUp_acidicDown::uncommon_powerUp_acidicDown()
{
	cardHandle = LoadGraph(ASSETS CARDS UNCOMMON_CARDS "uncommon_powerUp_acidicDown.png");
	text_1 = "重さ +8";
	text_2 = "酸性力 -3";
	add_power = 8;
	decrease_acidic = -3;
}

/******************************************************************************
* @fn uncommon_powerUp_acidicDown::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void uncommon_powerUp_acidicDown::Selected()
{
	player->Add_Power(add_power);
	player->Add_Acidic(decrease_acidic);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region uncommon_powerUp_thunderrateDownの関数
/******************************************************************************
* @fn uncommon_powerUp_thunderrateDown::uncommon_powerUp_thunderrateDown
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
uncommon_powerUp_thunderrateDown::uncommon_powerUp_thunderrateDown()
{
	cardHandle = LoadGraph(ASSETS CARDS UNCOMMON_CARDS "uncommon_powerUp_thunderrateDown.png");
	text_1 = "重さ +8";
	text_2 = "雷化率 -3";
	add_power = 8;
	decrease_thunderrate = -3;
}

/******************************************************************************
* @fn uncommon_powerUp_thunderrateDown::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void uncommon_powerUp_thunderrateDown::Selected()
{
	player->Add_Power(add_power);
	player->Add_ThunderRate(decrease_thunderrate);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region uncommon_thunderrateUp_acidicDownの関数
/******************************************************************************
* @fn uncommon_thunderrateUp_acidicDown::uncommon_thunderrateUp_acidicDown
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
uncommon_thunderrateUp_acidicDown::uncommon_thunderrateUp_acidicDown()
{
	cardHandle = LoadGraph(ASSETS CARDS UNCOMMON_CARDS "uncommon_thunderrateUp_acidicDown.png");
	text_1 = "雷化率 +8";
	text_2 = "酸性力 -3";
	add_thunderrate = 8;
	decrease_acidic = -3;
}

/******************************************************************************
* @fn uncommon_thunderrateUp_acidicDown::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void uncommon_thunderrateUp_acidicDown::Selected()
{
	player->Add_ThunderRate(add_thunderrate);
	player->Add_Acidic(decrease_acidic);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region uncommon_thunderrateUp_amountDownの関数
/******************************************************************************
* @fn uncommon_thunderrateUp_amountDown::uncommon_thunderrateUp_amountDown
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
uncommon_thunderrateUp_amountDown::uncommon_thunderrateUp_amountDown()
{
	cardHandle = LoadGraph(ASSETS CARDS UNCOMMON_CARDS "uncommon_thunderrateUp_amountDown.png");
	text_1 = "雷化率 +8";
	text_2 = "降雨量 -3";
	add_thunderrate = 8;
	decrease_amount = -3;
}

/******************************************************************************
* @fn uncommon_thunderrateUp_amountDown::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void uncommon_thunderrateUp_amountDown::Selected()
{
	player->Add_ThunderRate(add_thunderrate);
	player->Add_Amount(decrease_amount);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region uncommon_thunderdamageUp_amountDownの関数
/******************************************************************************
* @fn uncommon_thunderdamageUp_amountDown::uncommon_thunderdamageUp_amountDown
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
uncommon_thunderdamageUp_amountDown::uncommon_thunderdamageUp_amountDown()
{
	cardHandle = LoadGraph(ASSETS CARDS UNCOMMON_CARDS "uncommon_thunderdamageUp_amountDown.png");
	text_1 = "雷ダメージ +8";
	text_2 = "降雨量 -3";
	add_thunderdamage = 8;
	decrease_amount = -3;
}

/******************************************************************************
* @fn uncommon_thunderdamageUp_amountDown::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void uncommon_thunderdamageUp_amountDown::Selected()
{
	player->Add_ThunderDamage(add_thunderdamage);
	player->Add_Amount(decrease_amount);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region uncommon_thunderdamageUp_thunderrateDownの関数
/******************************************************************************
* @fn uncommon_thunderdamageUp_thunderrateDown::uncommon_thunderdamageUp_thunderrateDown
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
uncommon_thunderdamageUp_thunderrateDown::uncommon_thunderdamageUp_thunderrateDown()
{
	cardHandle = LoadGraph(ASSETS CARDS UNCOMMON_CARDS "uncommon_thunderdamageUp_thunderrateDown.png");
	text_1 = "雷ダメージ +8";
	text_2 = "雷化率 -3";
	add_thunderdamage = 8;
	decrease_thunderrate = -3;
}

/******************************************************************************
* @fn uncommon_thunderdamageUp_thunderrateDown::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void uncommon_thunderdamageUp_thunderrateDown::Selected()
{
	player->Add_ThunderDamage(add_thunderdamage);
	player->Add_ThunderRate(decrease_thunderrate);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region uncommon_acidicUp_amountDownの関数
/******************************************************************************
* @fn uncommon_acidicUp_amountDown::uncommon_acidicUp_amountDown
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
uncommon_acidicUp_amountDown::uncommon_acidicUp_amountDown()
{
	cardHandle = LoadGraph(ASSETS CARDS UNCOMMON_CARDS "uncommon_acidicUp_amountDown.png");
	text_1 = "酸性力 +8";
	text_2 = "降雨量 -3";
	add_acidic = 8;
	decrease_amount = -3;
}

/******************************************************************************
* @fn uncommon_acidicUp_amountDown::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void uncommon_acidicUp_amountDown::Selected()
{
	player->Add_Acidic(add_acidic);
	player->Add_Amount(decrease_amount);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region uncommon_acidicUp_powerDownの関数
/******************************************************************************
* @fn uncommon_acidicUp_powerDown::uncommon_acidicUp_powerDown
* @brief カードごとの初期化
* @return なし
* @detail 画像ハンドルとステータスアップの数値を初期化
******************************************************************************/
uncommon_acidicUp_powerDown::uncommon_acidicUp_powerDown()
{
	cardHandle = LoadGraph(ASSETS CARDS UNCOMMON_CARDS "uncommon_acidicUp_powerDown.png");
	text_1 = "酸性力 +8";
	text_2 = "重さ -3";
	add_acidic = 8;
	decrease_power = -3;
}

/******************************************************************************
* @fn uncommon_acidicUp_powerDown::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void uncommon_acidicUp_powerDown::Selected()
{
	player->Add_Acidic(add_acidic);
	player->Add_Power(decrease_power);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion
#pragma endregion


// レアの戦闘中強化カードの関数がまとめられてる
#pragma region rareのカードの関数
#pragma region rare_amountの関数
/******************************************************************************
* @fn rare_amount::rare_amount
* @brief カードごとの初期化
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
rare_amount::rare_amount()
{
	cardHandle = LoadGraph(ASSETS CARDS RARE_CARDS "rare_amount.png");
	text_1 = "降雨量 +15";
	add_amount = 15;
}

/******************************************************************************
* @fn rare_amount::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void rare_amount::Selected()
{
	player->Add_Amount(add_amount);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region rare_powerの関数
/******************************************************************************
* @fn rare_power::rare_power
* @brief カードごとの初期化
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
rare_power::rare_power()
{
	cardHandle = LoadGraph(ASSETS CARDS RARE_CARDS "rare_power.png");
	text_1 = "重さ +15";
	add_power = 15;
}

/******************************************************************************
* @fn rare_power::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void rare_power::Selected()
{
	player->Add_Power(add_power);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region rare_thunderrateの関数
/******************************************************************************
* @fn rare_thunderrate::rare_thunderrate
* @brief カードごとの初期化
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
rare_thunderrate::rare_thunderrate()
{
	cardHandle = LoadGraph(ASSETS CARDS RARE_CARDS "rare_thunderrate.png");
	text_1 = "雷化率 +15";
	add_thunderrate = 15;
}

/******************************************************************************
* @fn rare_thunderrate::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void rare_thunderrate::Selected()
{
	player->Add_ThunderRate(add_thunderrate);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region rare_thunderdamageの関数
/******************************************************************************
* @fn rare_thunderdamage::rare_thunderdamage
* @brief カードごとの初期化
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
rare_thunderdamage::rare_thunderdamage()
{
	cardHandle = LoadGraph(ASSETS CARDS RARE_CARDS "rare_thunderdamage.png");
	text_1 = "雷ダメージ +15";
	add_thunderdamage = 15;
}

/******************************************************************************
* @fn rare_thunderdamage::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void rare_thunderdamage::Selected()
{
	player->Add_ThunderDamage(add_thunderdamage);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion

#pragma region rare_acidicの関数
/******************************************************************************
* @fn rare_acidic::rare_acidic
* @brief カードごとの初期化
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
rare_acidic::rare_acidic()
{
	cardHandle = LoadGraph(ASSETS CARDS RARE_CARDS "rare_acidic.png");
	text_1 = "酸性力 +15";
	add_acidic = 15;
}

/******************************************************************************
* @fn rare_acidic::Selected
* @brief カードごとの使用時の処理
* @return なし
* @detail 降雨量（攻撃回数）を増やす
******************************************************************************/
void rare_acidic::Selected()
{
	player->Add_Acidic(add_acidic);

	// 選択回数のカウントアップ
	ingame->Decrease_SelectCount();

	CardBase::Selected();
}
#pragma endregion
#pragma endregion




#pragma region basicadd_Common_amountの関数

basicadd_Common_amount::basicadd_Common_amount()
{
	cardHandle = LoadGraph(ASSETS CARDS COMMON_CARDS "common_amount.png");
	text_1 = "戦闘開始時の";
	text_2 = "降雨量　+1";
	add_amount = 1;
}

void basicadd_Common_amount::Selected()
{
	player->Add_BasicAmount(add_amount);

	CardBase::Selected();
}
#pragma endregion

#pragma region basicadd_UnCommon_amountの関数

basicadd_UnCommon_amount::basicadd_UnCommon_amount()
{
	cardHandle = LoadGraph(ASSETS CARDS UNCOMMON_CARDS "uncommon_amount.png");
	text_1 = "戦闘開始時の";
	text_2 = "降雨量　+5";
	add_amount = 5;
}

void basicadd_UnCommon_amount::Selected()
{
	player->Add_BasicAmount(add_amount);

	CardBase::Selected();
}
#pragma endregion

#pragma region basicadd_Rare_amountの関数

basicadd_Rare_amount::basicadd_Rare_amount()
{
	cardHandle = LoadGraph(ASSETS CARDS RARE_CARDS "rare_amount.png");
	text_1 = "戦闘開始時の";
	text_2 = "降雨量　+15";
	add_amount = 15;
}

void basicadd_Rare_amount::Selected()
{
	player->Add_BasicAmount(add_amount);

	CardBase::Selected();
}
#pragma endregion