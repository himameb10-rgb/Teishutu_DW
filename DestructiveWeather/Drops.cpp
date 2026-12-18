#include "Drops.h"
#include "DxLib.h"
#include "Publics.h"
#include "Enemy.h"

#pragma region Base‚Ìˆ—
/******************************************************************************
* @fn DropsBase::DropsBase
* @brief UŒ‚—p‚Ì‰J—±‚Æ—‹‚Ìˆ—‚ÌŠî–{ƒNƒ‰ƒX‚Ì‰Šú‰»ˆ—
* @return ‚È‚µ
* @detail ƒGƒ‰[‚ð–h‚®‚½‚ß‚Ì‰¼‚Ì‰Šú‰»
******************************************************************************/
DropsBase::DropsBase()
{
	Pos_x = 0;
	Pos_y = 0;
	Width = 0;
	Height = 0;
	Power = 0;
	animCount = 0;
	isDelete = 0;
	isAttacked = 0;
}

/******************************************************************************
* @fn DropsBase::Drops_GetDelete
* @brief UŒ‚—p‚Ì‰J—±‚Æ—‹‚Ì”jŠüƒtƒ‰ƒO‚ðŽæ“¾‚·‚é
* @return ”jŠüƒtƒ‰ƒO‚Ì’l
* @detail 
******************************************************************************/
bool DropsBase::Drops_GetDelete()
{
	return isDelete;
}
#pragma endregion

#pragma region ‰J‚Ìˆ—
/******************************************************************************
* @fn@ADropOfRain::ADropOfRain
* @brief UŒ‚—p‚Ì‰J—±‚ÌƒNƒ‰ƒX‚Ì‰Šú‰»ˆ—
* @param pos_x : •`‰æ‚³‚ê‚éposition‚Ìx
* @param pos_y : ‚Ñ‚å‚ªŠJŽnŽž‚Ìposition‚Ìy
* @param power : UŒ‚ˆ—‚ÉŽg‚¤UŒ‚—Í(ƒvƒŒƒCƒ„[‚ÌUŒ‚—Í)
* @param acidic : UŒ‚ˆ—‚ÉŽg‚¤Ž_«—Í(ƒvƒŒƒCƒ„[‚ÌŽ_«—Í)
* @return ‚È‚µ
* @detail 
******************************************************************************/
ADropOfRain::ADropOfRain(int pos_x, int pos_y, int power, int acidic)
{
	handle = LoadGraph(ASSETS"ADropOfRain.png");
	Pos_x = pos_x;
	Pos_y = pos_y;
	Width = ADROPOFRAIN_WIDTH;
	Height = ADROPOFRAIN_HEIGHT;
	Power = power;
	Acidic = acidic;
	animCount = 0;
	isDelete = false;
}

/******************************************************************************
* @fn ADropOfRain::~ADropOfRain
* @brief ‰æ‘œƒnƒ“ƒhƒ‹‚Ì”jŠü
* @return 
* @detail
******************************************************************************/
ADropOfRain::~ADropOfRain()
{
	DeleteGraph(handle);
}

/******************************************************************************
* @fn ADropOfRain::Draw
* @brief UŒ‚—p‚Ì‰J—±‚Ì•`‰æ
* @return
* @detail 
******************************************************************************/
void ADropOfRain::Draw()
{
	DrawExtendGraph(Pos_x, Pos_y, Pos_x + Width, Pos_y + Height, handle, TRUE);
}

/******************************************************************************
* @fn ADropOfRain::Update
* @brief UŒ‚—p‚Ì‰J—±‚Ìˆ—
* @return
* @detail
******************************************************************************/
void ADropOfRain::Update()
{
	// ‰J—±‚Í1ƒtƒŒ[ƒ€‚²‚Æ‚É‚TƒsƒNƒZƒ‹•ª‰º‚ÉˆÚ“®‚·‚é
	Pos_y += animCount * 5;

	// “G‚Ì^‚ñ’†‚ ‚½‚è‚ð’Ê‰ß‚µ‚ÄUŒ‚Ï‚Ý‚Å‚È‚©‚Á‚½‚ç
	if (Pos_y > ENEMY_STANDARD_Y - 50 && !isAttacked)
	{
		// UŒ‚—Í•ª‚Ìƒ_ƒ[ƒW‚ð—^‚¦‚é
		enemies[StageCount]->Enemy_DecreaseHP(Power);

		// “G‚ÌŽ¼’l‚ðã‚°‚é
		enemies[StageCount]->Enemy_AddMoist(1);

		// Ž_«—Í•ª‚ÌŽ_‚ð—^‚¦‚é
		enemies[StageCount]->Enemy_AddAccumulationAcidic(Acidic);

		// UŒ‚Ï‚Ý‚É‚·‚é
		isAttacked = true;
	}

	// “G‚Ì‰ºŒÀ‚ð’Ê‚è‰ß‚¬‚½‚ç
	if (Pos_y > ENEMY_STANDARD_Y)
	{
		// Á–Å‚Ìƒtƒ‰ƒO‚ð—§‚Ä‚é
		isDelete = true;
	}

	// –ˆƒtƒŒ[ƒ€ƒJƒEƒ“ƒg‚ð‚Pi‚ß‚é
	animCount++;
}
#pragma endregion

#pragma region —‹‚Ìˆ—
/******************************************************************************
* @fn@ADropOfThunder::ADropOfThunder
* @brief UŒ‚—p‚Ì—‹‚ÌƒNƒ‰ƒX‚Ì‰Šú‰»ˆ—
* @param pos_x : •`‰æ‚³‚ê‚éposition‚Ìx
* @param pos_y : ‚Ñ‚å‚ªŠJŽnŽž‚Ìposition‚Ìy
* @param power : UŒ‚ˆ—‚ÉŽg‚¤UŒ‚—Í(ƒvƒŒƒCƒ„[‚ÌUŒ‚—Í)
* @param acidic : UŒ‚ˆ—‚ÉŽg‚¤ƒ_ƒ[ƒW”{—¦(ƒvƒŒƒCƒ„[‚Ì—‹‰»ƒ_ƒ[ƒW”{—¦)
* @return ‚È‚µ
* @detail
******************************************************************************/
ADropOfThunder::ADropOfThunder(int pos_x, int pos_y, int power, int thunderdamage)
{
	handle[ThunderAnim_1] = LoadGraph(ASSETS"DropKaminari_1.png");
	handle[ThunderAnim_2] = LoadGraph(ASSETS"DropKaminari_2.png");
	handle[ThunderAnim_3] = LoadGraph(ASSETS"DropKaminari_3.png");
	handle[ThunderAnim_4] = LoadGraph(ASSETS"DropKaminari_4.png");
	Pos_x = pos_x;
	Pos_y = pos_y;
	Height = enemies[StageCount]->Enemy_GetSize() + 32;
	Width = Height * ((float)5 / (float)32);
	Power = power;
	ThunderDamage = thunderdamage;
	animCount = 0;
	isDelete = false;
}

/******************************************************************************
* @fn ADropOfThunder::~ADropOfThunder
* @brief ‰æ‘œƒnƒ“ƒhƒ‹‚Ì”jŠü
* @return
* @detail
******************************************************************************/
ADropOfThunder::~ADropOfThunder()
{
	for (int i = 0; i < ThunderAnim_Max; i++)
	{
		DeleteGraph(handle[i]);
	}
}

/******************************************************************************
* @fn ADropOfThunder::Draw
* @brief UŒ‚—p‚Ì—‹‚Ì•`‰æ
* @return
* @detail
******************************************************************************/
void ADropOfThunder::Draw()
{
	// ‚SƒtƒŒ[ƒ€‚²‚Æ‚ÉƒAƒjƒ[ƒVƒ‡ƒ“‚ªi‚Þ
	int index = animCount / 4;

	// —‹‚ð•`‰æ
	DrawExtendGraph(Pos_x, Pos_y, Pos_x + Width, Pos_y + Height, handle[index], TRUE);
}

/******************************************************************************
* @fn ADropOfThunder::Update
* @brief UŒ‚—p‚Ì—‹‚Ìˆ—
* @return
* @detail
******************************************************************************/
void ADropOfThunder::Update()
{
	// ‚Q–‡–ÚˆÈ~‚ÌƒAƒjƒ[ƒVƒ‡ƒ“‚É“ü‚Á‚ÄUŒ‚Ï‚Ý‚Å‚È‚©‚Á‚½‚ç
	if (animCount > 4 && !isAttacked)
	{
		// UŒ‚—Í‚É—‹‰»ƒ_ƒ[ƒW”{—¦‚ðŠ|‚¯‚½’l‚©‚çAŽ¼’l‚ðˆø‚¢‚½ƒ_ƒ[ƒW‚ð—^‚¦‚é
		enemies[StageCount]->Enemy_DecreaseHP((Power * ((float)ThunderDamage / (float)100)) - enemies[StageCount]->Enemy_GetMoist());
	}

	// –ˆƒtƒŒ[ƒ€ƒJƒEƒ“ƒg‚ð‚Pi‚ß‚é
	animCount++;

	// ÅŒã‚ÌƒAƒjƒ[ƒVƒ‡ƒ“‚Ì•`‰æ‚ªI‚í‚Á‚½‚çÁ–Å‚Ìƒtƒ‰ƒO‚ð—§‚Ä‚é
	if (animCount > 20) isDelete = true;
}
#pragma endregion