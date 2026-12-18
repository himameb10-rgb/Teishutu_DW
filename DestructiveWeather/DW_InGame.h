#pragma once
#include "Scene.h"
#include "Publics.h"
#include "Button.h"

#define NUMBEROFSELECTIONS 5	// 一回の攻撃ごとに強化を選択できる回数

class DW_InGame : public SceneBase
{
public:
	// InGame の実体が作られたときに自動で実行される
	DW_InGame();
	// InGame の実体が破棄された時に自動で実行される
	~DW_InGame();
	// InGame 中の毎フレームの処理
	Scene Update() override;
	// InGame 中の毎フレームの描画
	void Draw() override;
	// 選択回数のカウントアップ
	void Decrease_SelectCount();
	// attackingを変更する
	void ChangeAttacking(bool change);
	// waitforattackを変更する
	void ChangeWaitForAttack(bool cahnge);
	// 外部から waitforattack の内容を取得するための関数
	bool GetWaitForAttack();

	void Change_canSelectCount();

	void Change_StageChanging(bool change);
private:
	// 関数から帰ってきたScene
	Scene returnScene;

	int ingameBackGround;	// InGameの背景画像ハンドル
	int Gekiha_String_handle;	// 撃破の画像ハンドル

	int canSelectCount;	// 今まで強化を選択した回数
	bool waitforattack;	// 攻撃移行待機中のフラグ
	bool isAttacking;	// 攻撃中のフラグ

	bool stagechanging;	// ステージ変更中のフラグ

	RerollButton* rerollbutton;
	ChangeSetting_Change_Button* gosettingbutton;
};

extern DW_InGame* ingame;	// インゲームの実体の宣言（宣言のみ）
