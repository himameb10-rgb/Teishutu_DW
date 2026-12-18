#include "DW_Result.h"
#include "Player.h"
#include "Enemy.h"
#include "CardManager.h"

int thunderrate;
int witchthunder;
int witchTorF;
int pos_x;

DW_Result::DW_Result()
{
	clear_backGroundHandle = LoadGraph(ASSETS"Result_BackGround.png");
	failed_backGroundHandle = LoadGraph(ASSETS"Failed_BackGround.png");

	victoryHandle = LoadGraph(ASSETS"Victory.png");
	failedHandle = LoadGraph(ASSETS"Failed.png");

	rainHandles[Result_RainAnim_1] = LoadGraph(ASSETS"TitleRainAnim_1.png");
	rainHandles[Result_RainAnim_2] = LoadGraph(ASSETS"TitleRainAnim_2.png");
	rainHandles[Result_RainAnim_3] = LoadGraph(ASSETS"TitleRainAnim_3.png");
	rainHandles[Result_RainAnim_4] = LoadGraph(ASSETS"TitleRainAnim_4.png");

	thunderHandles[Result_Thunder_1] = LoadGraph(ASSETS"Result_Thunder_1.png");
	thunderHandles[Result_Thunder_2] = LoadGraph(ASSETS"Result_Thunder_2.png");

	resultButtons[ResultButton_End] = new ChangeScene_Change_Button(TITLERESULT_BUTTONPOS_X, SCREENSIZE_Y - (TITLERESULT_BUTTONSPACING + TITLERESULT_BUTTONHEIGHT), TITLERESULT_BUTTONWIDTH, TITLERESULT_BUTTONHEIGHT,
																	"終了", LoadGraph(ASSETS"ButtonCloun.png"), LoadGraph(ASSETS"ButtonSelectedCloun.png"), Scene::End);
	resultButtons[ResultButton_Title] = new ChangeScene_Change_Button(TITLERESULT_BUTTONPOS_X, SCREENSIZE_Y - (2 * (TITLERESULT_BUTTONSPACING + TITLERESULT_BUTTONHEIGHT)), TITLERESULT_BUTTONWIDTH, TITLERESULT_BUTTONHEIGHT,
																	"タイトルへ", LoadGraph(ASSETS"ButtonCloun.png"), LoadGraph(ASSETS"ButtonSelectedCloun.png"), Scene::Title);

	rainAnimCount = 0;
}

Scene DW_Result::Update()
{
	for (int i = 0; i < ResultButton_Max; i++)
	{
		resultButtons[i]->Update();

		// ボタンの処理の結果を変数に記録する
		Scene buttonreturn = resultButtons[i]->GetNowReturnScene();

		// 現在シーンとボタンから帰ってきたシーンが違ったら
		if (buttonreturn != NowScene)
		{
			if (buttonreturn == Scene::Title)
			{
				player->Player_addStatusReset();
				StageCount = 0;

				for (int i = 0; i < Enemies_Max; i++)
				{
					enemies[i]->Enemy_Reset();
				}

				Candidate_Select();
			}

			// ボタンから帰ってきたシーンを返す
			return buttonreturn;
		}
	}

	return NowScene;
}

void DW_Result::Draw()
{
	if (isCleared)
	{
		DrawExtendGraph(0, 0, SCREENSIZE_X, SCREENSIZE_Y, clear_backGroundHandle, FALSE);

		// 10フレームごとにアニメーションが切り替わる
		int index = (rainAnimCount / 5) % Result_RainAnim_Max;
		// 雨のアニメーションの描画
		DrawExtendGraph(0, 0, SCREENSIZE_X, SCREENSIZE_Y, rainHandles[index], TRUE);

		// 毎フレームカウントを加算
		rainAnimCount++;
		// 数が大きくなりすぎてエラーを起こすのを防ぐため、一定の数になったらリセットする。（アニメーションに影響なし）
		if (rainAnimCount == 40) rainAnimCount = 0;

		if (rainAnimCount % 10 == 0)
		{
			thunderrate = GetRand(100);
			if (thunderrate > 90) Play_Sound(Sounds::Thunder_Sound, 50.0f);
			witchthunder = GetRand(Result_Thunder_Max);
			pos_x = GetRand(SCREENSIZE_X);
		}

		if (thunderrate > 90)
		{
			DrawExtendGraph(pos_x, 0, pos_x + THUNDER_WIDTH, THUNDER_HEIGHT, thunderHandles[witchthunder], TRUE);
		}

		DrawExtendGraph(ENDTEXT_X, ENDTEXT_Y, ENDTEXT_X + ENDTEXT_WIDTH, ENDTEXT_Y + ENDTEXT_HEIGHT, victoryHandle, TRUE);
	}
	else
	{
		DrawExtendGraph(0, 0, SCREENSIZE_X, SCREENSIZE_Y, failed_backGroundHandle, FALSE);

		DrawExtendGraph(ENDTEXT_X, ENDTEXT_Y, ENDTEXT_X + ENDTEXT_WIDTH, ENDTEXT_Y + ENDTEXT_HEIGHT, failedHandle, TRUE);
	}


	for (int i = 0; i < ResultButton_Max; i++)
	{
		resultButtons[i]->Draw();
	}
}