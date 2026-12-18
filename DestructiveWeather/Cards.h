#pragma once
#include "CardBase.h"

#define CARDS "Cards/"
#define COMMON_CARDS "common_Cards/"
#define UNCOMMON_CARDS "uncommon_Cards/"
#define RARE_CARDS "rare_Cards/"


// カードのレアリティ
enum CardRarity
{
	Common,
	UnCommon,
	Rare,
	BasicAdd_Common,
	BasicAdd_UnCommon,
	BasicAdd_Rare,
	CardRarity_Max
};


// レア度ごとにカードの種類がまとめられてる(enum)
#pragma region レア度ごとのカードの種類
// コモンカードの種類
enum CommonCards
{
	Common_Amount,
	Common_Power,
	Common_ThunderRate,
	Common_ThunderDamage,
	Common_Acidic,
	CommonCard_Max
};

// アンコモンカードの種類
enum UnCommonCards
{
	Uncommon_Amount,
	Uncommon_Power,
	Uncommon_ThunderRate,
	Uncommon_ThunderDamage,
	Uncommon_Acidic,
	Uncommon_AmountUp_PowerDown,
	Uncommon_AmountUp_ThunderDamageDown,
	Uncommon_PowerUp_AcidicDown,
	Uncommon_PowerUp_ThunderDamageDown,
	Uncommon_ThunderRateUp_AcidicDown,
	Uncommon_ThunderRateUp_AmountDown,
	Uncommon_ThunderDamageUp_AmountDown,
	Uncommon_ThunderDamageUp_ThunderRateDown,
	Uncommon_AcidicUp_AmountDown,
	Uncommon_AcidicUp_PowerDown,
	UnCommonCard_Max
};

// レアカードの種類
enum RareCards
{
	Rare_Amount,
	Rare_Power,
	Rare_ThunderRate,
	Rare_ThunderDamage,
	Rare_Acidic,
	RareCard_Max
};
#pragma endregion


// レア度ごとに基礎地アップのカードの種類がまとめられてる(enum)
#pragma region レア度ごとの基礎値アップのカードの種類
// 基礎値アップのコモンカードの種類
enum BasicAdd_CommonCards
{
	BasicAdd_Common_Amount,
	BasicAdd_Common_Max,
};

// 基礎値アップのアンコモンカードの種類
enum BasicAdd_UnCommonCards
{
	BasicAdd_UnCommon_Amount,
	BasicAdd_UnCommon_Max
};

// 基礎値アップのレアカードの種類
enum BasicAdd_RareCards
{
	BasicAdd_Rare_Amount,
	BasicAdd_Rare_Max
};
#pragma endregion


// 選択肢ようにカードの実体を作る
CardBase* CreateCard(CardRarity rarity, int number);


// コモンカードのクラスの宣言がまとめられてる
#pragma region commonのカードのクラスの宣言
// コモンの降雨量のカードのクラス
class  common_amount : public CardBase
{
public:
	common_amount();
	void Selected() override;
private:
	int add_amount;
};

// コモンの重さ（攻撃力）のカードのクラス
class  common_power : public CardBase
{
public:
	common_power();
	void Selected() override;
private:
	int add_power;
};

// コモンの雷化率（クリティカル率）のカードのクラス
class  common_thunderrate : public CardBase
{
public:
	common_thunderrate();
	void Selected() override;
private:
	int add_thunderrate;
};

// コモンの雷化ダメージ（クリティカルダメージ）のカードのクラス
class  common_thunderdamage : public CardBase
{
public:
	common_thunderdamage();
	void Selected() override;
private:
	int add_thunderdamage;
};

// コモンの酸性力のカードのクラス
class  common_acidic : public CardBase
{
public:
	common_acidic();
	void Selected() override;
private:
	int add_acidic;
};
#pragma endregion

// アンコモンカードのクラスの宣言がまとめられてる
#pragma region uncommonのカードのクラスの宣言
// アンコモンの降雨量のカードのクラス
class  uncommon_amount : public CardBase
{
public:
	uncommon_amount();
	void Selected() override;
private:
	int add_amount;
};

// アンコモンの重さ（攻撃力）のカードのクラス
class  uncommon_power : public CardBase
{
public:
	uncommon_power();
	void Selected() override;
private:
	int add_power;
};

// アンコモンの雷化率（クリティカル率）のカードのクラス
class  uncommon_thunderrate : public CardBase
{
public:
	uncommon_thunderrate();
	void Selected() override;
private:
	int add_thunderrate;
};

// アンコモンの雷化ダメージ（クリティカルダメージ）のカードのクラス
class  uncommon_thunderdamage : public CardBase
{
public:
	uncommon_thunderdamage();
	void Selected() override;
private:
	int add_thunderdamage;
};

// アンコモンの酸性力のカードのクラス
class  uncommon_acidic : public CardBase
{
public:
	uncommon_acidic();
	void Selected() override;
private:
	int add_acidic;
};

// アンコモンの{降雨量アップ、重さダウン}のカードのクラス
class  uncommon_amountUp_powerDown : public CardBase
{
public:
	uncommon_amountUp_powerDown();
	void Selected() override;
private:
	int add_amount;
	int decrease_power;
};

// アンコモンの{降雨量アップ、雷化ダメージダウン}のカードのクラス
class  uncommon_amountUp_thunderdamageDown : public CardBase
{
public:
	uncommon_amountUp_thunderdamageDown();
	void Selected() override;
private:
	int add_amount;
	int decrease_thunderdamage;
};

// アンコモンの{重さアップ、酸性力ダウン}のカードのクラス
class  uncommon_powerUp_acidicDown : public CardBase
{
public:
	uncommon_powerUp_acidicDown();
	void Selected() override;
private:
	int add_power;
	int decrease_acidic;
};

// アンコモンの{重さアップ、雷化率ダウン}のカードのクラス
class  uncommon_powerUp_thunderrateDown : public CardBase
{
public:
	uncommon_powerUp_thunderrateDown();
	void Selected() override;
private:
	int add_power;
	int decrease_thunderrate;
};

// アンコモンの{雷化率アップ、酸性力ダウン}のカードのクラス
class  uncommon_thunderrateUp_acidicDown : public CardBase
{
public:
	uncommon_thunderrateUp_acidicDown();
	void Selected() override;
private:
	int add_thunderrate;
	int decrease_acidic;
};

// アンコモンの{雷化率アップ、降雨量ダウン}のカードのクラス
class  uncommon_thunderrateUp_amountDown : public CardBase
{
public:
	uncommon_thunderrateUp_amountDown();
	void Selected() override;
private:
	int add_thunderrate;
	int decrease_amount;
};

// アンコモンの{雷化ダメージアップ、降雨量ダウン}のカードのクラス
class  uncommon_thunderdamageUp_amountDown : public CardBase
{
public:
	uncommon_thunderdamageUp_amountDown();
	void Selected() override;
private:
	int add_thunderdamage;
	int decrease_amount;
};

// アンコモンの{雷化ダメージアップ、雷化率ダウン}のカードのクラス
class  uncommon_thunderdamageUp_thunderrateDown : public CardBase
{
public:
	uncommon_thunderdamageUp_thunderrateDown();
	void Selected() override;
private:
	int add_thunderdamage;
	int decrease_thunderrate;
};

// アンコモンの{酸性力アップ、降雨量ダウン}のカードのクラス
class  uncommon_acidicUp_amountDown : public CardBase
{
public:
	uncommon_acidicUp_amountDown();
	void Selected() override;
private:
	int add_acidic;
	int decrease_amount;
};

// アンコモンの{酸性力アップ、重さダウン}のカードのクラス
class  uncommon_acidicUp_powerDown : public CardBase
{
public:
	uncommon_acidicUp_powerDown();
	void Selected() override;
private:
	int add_acidic;
	int decrease_power;
};
#pragma endregion

// レアカードのクラスの宣言がまとめられている
#pragma region rareのカードのクラスの宣言
// レアの降雨量のカードのクラス
class  rare_amount : public CardBase
{
public:
	rare_amount();
	void Selected() override;
private:
	int add_amount;
};

// レアの重さ（攻撃力）のカードのクラス
class  rare_power : public CardBase
{
public:
	rare_power();
	void Selected() override;
private:
	int add_power;
};

// レアの雷化率（クリティカル率）のカードのクラス
class  rare_thunderrate : public CardBase
{
public:
	rare_thunderrate();
	void Selected() override;
private:
	int add_thunderrate;
};

// レアの雷化ダメージ（クリティカルダメージ）のカードのクラス
class  rare_thunderdamage : public CardBase
{
public:
	rare_thunderdamage();
	void Selected() override;
private:
	int add_thunderdamage;
};

// レアの酸性力のカードのクラス
class  rare_acidic : public CardBase
{
public:
	rare_acidic();
	void Selected() override;
private:
	int add_acidic;
};
#pragma endregion










// 基礎値アップのコモンの降雨量のクラス
class basicadd_Common_amount : public CardBase
{
public:
	basicadd_Common_amount();
	void Selected() override;
private:
	int add_amount;
};

// 基礎値アップのアンコモンの降雨量のクラス
class basicadd_UnCommon_amount : public CardBase
{
public:
	basicadd_UnCommon_amount();
	void Selected() override;
private:
	int add_amount;
};

// 基礎値アップのレアの降雨量のクラス
class basicadd_Rare_amount : public CardBase
{
public:
	basicadd_Rare_amount();
	void Selected() override;
private:
	int add_amount;
};
