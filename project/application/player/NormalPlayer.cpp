#include "NormalPlayer.h"

using namespace TYEngine;
using namespace MathManager;

void NormalPlayer::Initialize(Player* player)
{
	// 引数で受け取ってメンバ変数として記録
	player_ = player;
	lockOn_ = player_->GetLockOn();
	inGameUI_ = player_->GetInGameUI();

	// オブジェクトの初期化
	object3d_ = player_->GetObject3d();
	object3d_->SetIsRailCamera(true);
  	transform_ = object3d_->GetTransform();
	transform_.translate = object3d_->GetWorldTranslate();
	transform_.rotate = { 0.0f,0.0f,0.0f,1.0f };
	transform_.translate = Vector3Add(transform_.translate, playerOffset_);
	player_->SetTransform(transform_);
}

void NormalPlayer::Update()
{
	// ヒットフラグが立っていたら
	if (player_->IsHit())
	{
		// ヒットタイマーを更新する
		player_->HitTimerUpdate();
	}


	// プレイヤーの行動処理
	player_->Action();

	// 3Dレティクルを更新
	player_->UpdateReticle();

	// ロックオンマークを更新
	lockOn_->Update();

	// スプライトの更新
	inGameUI_->Update();

	// エミッターの更新
	player_->EmitterUpdate();

}

void NormalPlayer::Draw()
{
	// プレイヤーの描画
	player_->BattleDraw();

	// ロックオンマークの描画
	lockOn_->Draw();

	// UIの描画
	inGameUI_->Draw();
}

void NormalPlayer::Finalize()
{

}

void NormalPlayer::OnCollision(const std::string& hitObjectType)
{
	if (player_->IsAvoid() || player_->IsHit())
	{
		// 既に当たっていたら処理しない
		return;
	}

	// 当たったオブジェクトのタイプで分岐
	if (hitObjectType == "PlayerBulletSpawn")
	{
		// 自弾だったらスキップ
		return;
	}
	else if (hitObjectType == "EnemySpawn")
	{
		// HPを減らす
		player_->SetHitDamage(1.0f);
	}
	else if (hitObjectType == "EnemyBulletSpawn")
	{

	}


}

