#include "DW_Title.h"
#include "Publics.h"
#include "Scene.h"

// 雨のアニメーションの切り替えを管理する変数
int rainAnimCount = 0;

/******************************************************************************
* @fn DW_Title :: DW_Title
* @brief Title の実体が作られたときに自動で実行される
* @return なし
* @detail Titleの実体が作られたタイミングで 画像を読み込む
******************************************************************************/
DW_Title::DW_Title()
{
	BackGroundHandle = LoadGraph(ASSETS"Title_BackGround.png");
	TitleHandle = LoadGraph(ASSETS"Title.png");

	RainHandles[Anim_1] = LoadGraph(ASSETS"TitleRainAnim_1.png");
	RainHandles[Anim_2] = LoadGraph(ASSETS"TitleRainAnim_2.png");
	RainHandles[Anim_3] = LoadGraph(ASSETS"TitleRainAnim_3.png");
	RainHandles[Anim_4] = LoadGraph(ASSETS"TitleRainAnim_4.png");

	titlebuttons[TitleButton_end] = new ChangeScene_Change_Button(TITLERESULT_BUTTONPOS_X, SCREENSIZE_Y - (TITLERESULT_BUTTONSPACING + TITLERESULT_BUTTONHEIGHT), TITLERESULT_BUTTONWIDTH, TITLERESULT_BUTTONHEIGHT,
																	"終了", LoadGraph(ASSETS"ButtonCloun.png"), LoadGraph(ASSETS"ButtonSelectedCloun.png"), Scene::End);
	titlebuttons[TitleButton_setting] = new ChangeSetting_Change_Button(TITLERESULT_BUTTONPOS_X, SCREENSIZE_Y - (2 * (TITLERESULT_BUTTONSPACING + TITLERESULT_BUTTONHEIGHT)), TITLERESULT_BUTTONWIDTH, TITLERESULT_BUTTONHEIGHT,
																	"設定", LoadGraph(ASSETS"ButtonCloun.png"), LoadGraph(ASSETS"ButtonSelectedCloun.png"));
	titlebuttons[TitleButton_ingame] = new ChangeScene_Change_Button(TITLERESULT_BUTTONPOS_X, SCREENSIZE_Y - (3 * (TITLERESULT_BUTTONSPACING + TITLERESULT_BUTTONHEIGHT)), TITLERESULT_BUTTONWIDTH, TITLERESULT_BUTTONHEIGHT,
																	"スタート", LoadGraph(ASSETS"ButtonCloun.png"), LoadGraph(ASSETS"ButtonSelectedCloun.png"), Scene::InGame);

	mx = 0;
	my = 0;
}

/******************************************************************************
* @fn DW_Title::~DW_Title
* @brief Title の実体が破棄された時に自動で実行される
* @return なし
* @detail Titleの破棄されたタイミングで画像を入れていた変数を空にする
******************************************************************************/
DW_Title::~DW_Title()
{
	DeleteGraph(BackGroundHandle);

	for (int i = 0; i < Anim_Max; i++)
	{
		DeleteGraph(RainHandles[i]);
	}
}

/******************************************************************************
* @fn DW_Title::Update
* @brief タイトル画面の間毎フレーム実行される処理
* @return 何もなければ現在のシーン。シーン移動があれば移動先のシーン
* @detail ボタンの処理結果を受け取り、シーン移動があるかを管理する
******************************************************************************/
Scene DW_Title::Update()
{
	// ボタンの数分判定を繰り返す
	for (int i = 0; i < (sizeof(titlebuttons) / sizeof(titlebuttons[0])); i++)
	{
		titlebuttons[i]->Update();

		// ボタンの処理の結果を変数に記録する
		Scene buttonreturn = titlebuttons[i]->GetNowReturnScene();

		// 現在シーンとボタンから帰ってきたシーンが違ったら
		if (buttonreturn != NowScene)
		{
			// ボタンから帰ってきたシーンを返す
			return buttonreturn;
		}
	}

	// 現在シーンを返す
	return NowScene;
}

/******************************************************************************
* @fn DW_Title::Draw
* @brief タイトル画面の描画
* @return なし
* @detail 動かない背景、雨のアニメーション、ボタン の順に描画する
******************************************************************************/
void DW_Title::Draw()
{
	// 動かない背景の描画
	DrawExtendGraph(0, 0, SCREENSIZE_X, SCREENSIZE_Y, BackGroundHandle, FALSE);

	// 10フレームごとにアニメーションが切り替わる
	int index = (rainAnimCount / 5) % Anim_Max;
	// 雨のアニメーションの描画
	DrawExtendGraph(0, 0, SCREENSIZE_X, SCREENSIZE_Y, RainHandles[index], TRUE);

	// 毎フレームカウントを加算
	rainAnimCount++;
	// 数が大きくなりすぎてエラーを起こすのを防ぐため、一定の数になったらリセットする。（アニメーションに影響なし）
	if (rainAnimCount == 40) rainAnimCount = 0;

	// タイトルの画像を表示
	DrawExtendGraph(100, 50, 490, 200, TitleHandle, TRUE);

	// ボタンの数分判定を繰り返す
	for (int i = 0; i < (sizeof(titlebuttons) / sizeof(titlebuttons[0])); i++)
	{
		titlebuttons[i]->Draw();
	}
}
