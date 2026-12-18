#include "DW_InGame.h"
#include "Publics.h"
#include "Player.h"
#include "Enemy.h"
#include "CardManager.h"
#include "Button.h"

DW_InGame* ingame;	// インゲームの実体の作成

/******************************************************************************
* @fn DW_InGame::DW_InGame
* @brief InGame の実体が作られたときに自動で実行される
* @return なし
* @detail	InGame中の背景画像を取得する
******************************************************************************/
DW_InGame::DW_InGame()
{
	ingameBackGround = LoadGraph(ASSETS"InGame_BackGround.png");
	Gekiha_String_handle = LoadGraph(ASSETS"Gekiha_String.png");

	returnScene = Scene::None;
	canSelectCount = NUMBEROFSELECTIONS;
	waitforattack = false;
	isAttacking = false;
	stagechanging = false;

	ingame = this;

	rerollbutton = new RerollButton(REROLLBUTTONPOS_X, REROLLBUTTONPOS_Y, REROLLBUTTONWIDTH, REROLLBUTTONHEIGHT,
									"リロール", LoadGraph(ASSETS"WindButton.png"), LoadGraph(ASSETS"SelectedWindButton.png"));

	gosettingbutton = new ChangeSetting_Change_Button(GOSETTINGBUTTON_POS_X, GOSETTINGBUTTON_POS_Y, GOSETTINGBUTTON_WIDTH, GOSETTINGBUTTON_HEIGHT,
														"設定", LoadGraph(ASSETS"Gear.png"), LoadGraph(ASSETS"Gear_Selected.png"));
}

/******************************************************************************
* @fn DW_InGame::~DW_InGame
* @brief InGame の実体が破棄されたときに自動で実行される
* @return なし
* @detail	InGame中の背景画像をを入れていた変数を空にする
******************************************************************************/
DW_InGame::~DW_InGame()
{
	DeleteGraph(ingameBackGround);
}

/******************************************************************************
* @fn DW_InGame::Update
* @brief InGame 中の毎フレームの処理
* @return 処理の結果、次に移るシーン。シーン遷移がなければ現在のシーンを返す
* @detail 
******************************************************************************/
Scene DW_InGame::Update()
{
	if (stagechanging)
	{
		player->Player_Update();

		BasicAdd_Candidate_Update();
	}
	else
	{
		if (!isAttacking)
		{
			if (enemies[StageCount]->Enemy_GetDead())
			{
				StageCount++;
				if (StageCount == Enemies_Max)
				{
					isCleared = true;

					return Scene::Result;
				}

				stagechanging = true;
				BasicAdd_Candidate_Select();
				player->Player_Reset();

				return NowScene;
			}

			if (enemies[StageCount]->Enemy_GetRemainingDays() == 0)
			{
				return Scene::Result;
			}

			player->Player_Update();

			Candidate_Update();

			if (!(isTrashing || isRerolling || IsAnyChosen() || isRerolled)) rerollbutton->Update();
		}
		else
		{
			player->Player_AttackUpdate(ENEMY_STANDARD_X - (PLAYER_CLOUNWIDTH / 2), ENEMY_STANDARD_Y - (enemies[StageCount]->Enemy_GetSize() + PLAYER_CLOUNHEIGHT + 32));
		}
	}

	gosettingbutton->Update();

	return NowScene;
}

/******************************************************************************
* @fn DW_InGame::Draw
* @brief InGame 中の毎フレームの描画
* @return なし
* @detail
******************************************************************************/
void DW_InGame::Draw()
{
	// InGame中の背景の描画
	DrawExtendGraph(0, 0, SCREENSIZE_X, SCREENSIZE_Y, ingameBackGround, FALSE);

	if (stagechanging)
	{
		player->Player_Draw(INGAME_PLAYERPOS_X, INGAME_PLAYERPOS_Y);

		BasicAdd_Candidate_Draw();

		DrawExtendGraph(160, 180, 480, 250, Gekiha_String_handle, TRUE);
	}
	else
	{
		enemies[StageCount]->Enemy_Draw();

		if (!isAttacking)
		{
			player->Player_Draw(INGAME_PLAYERPOS_X, INGAME_PLAYERPOS_Y);

			if (!(isTrashing || isRerolling || IsAnyChosen() || isRerolled)) rerollbutton->Draw();
		}
		else
		{
			player->Player_AttackDraw(ENEMY_STANDARD_X - (PLAYER_CLOUNWIDTH / 2), ENEMY_STANDARD_Y - (enemies[StageCount]->Enemy_GetSize() + PLAYER_CLOUNHEIGHT + 32));
		}

		Candidate_Draw();

		DrawFormatString(550, 16, GetColor(0, 0, 0), "攻撃まで\n残り%d時間", canSelectCount);
	}	

	gosettingbutton->Draw();
}

/******************************************************************************
* @fn DW_InGame::Add_SelectCount
* @brief 選択回数のカウントアップ
* @return なし
* @detail	カウントを１プラスする。カウントが攻撃ごとの選択回数に到達したら攻撃のフラグを立てる
******************************************************************************/
void DW_InGame::Decrease_SelectCount()
{
	// カウントを１減らす
	canSelectCount--;

	// カウントが0に到達していたら
	if (canSelectCount <= 0)
	{
		// 攻撃待機状態にする
		ingame->ChangeWaitForAttack(true);

		// 攻撃回数のリセット
		player->Reset_AttackCount();
	}
}

/******************************************************************************
* @fn DW_InGame::ChangeAttacking
* @brief attackingを変更する
* @param change : attackingの変更後の値
* @return なし
* @detail 
******************************************************************************/
void DW_InGame::ChangeAttacking(bool change)
{
	isAttacking = change;
}

/******************************************************************************
* @fn DW_InGame::ChangeWaiteForAttack
* @brief waitforattackを変更する
* @param change : waitforattackの変更後の値
* @return なし
* @detail
******************************************************************************/
void DW_InGame::ChangeWaitForAttack(bool change)
{
	waitforattack = change;
}

/******************************************************************************
* @fn DW_InGame::GetWaitForAttack
* @brief 外部から waitforattack の内容を取得するための関数
* @return waitforattack の値（true of false）
* @detail
******************************************************************************/
bool DW_InGame::GetWaitForAttack()
{
	return waitforattack;
}

void DW_InGame::Change_canSelectCount()
{
	// カウントを攻撃ごとの選択回数に戻す
	canSelectCount = NUMBEROFSELECTIONS;
}

void DW_InGame::Change_StageChanging(bool change)
{
	stagechanging = change;
}


