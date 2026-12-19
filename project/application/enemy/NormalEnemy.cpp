#include "NormalEnemy.h"
#include "Enemy.h"
#include "PlayerManager.h"
#ifdef _DEBUG
#include "DebugDraw.h"
#include "DebugDrawCommon.h"

#endif // _DEBUG

using namespace TYEngine;

void NormalEnemy::Initialize(BaseEnemy* enemy)
{
	// 引数で受け取ってメンバ変数に記録
	enemy_ = enemy;

	// オブジェクトの初期化
	object3d_ = enemy_->GetObject3d();
	transform_ = object3d_->GetTransform();
	transform_.translate = object3d_->GetWorldTranslate();
	transform_.rotate = { 0.0f,0.0f,0.0f,1.0f };
}

void NormalEnemy::Update()
{
	// オブジェクトを更新
	object3d_->Update();
}

void NormalEnemy::Draw()
{
	enemy_->DamageEffectDraw();
}

void NormalEnemy::Finalize()
{}

void NormalEnemy::OnCollision(const std::string& hitObjectType)
{
	// 既に当たっていたらスキップ
	if (enemy_->IsHit())
	{
		return;
	}

	// 当たったオブジェクトのタイプで分岐
	if (hitObjectType == "PlayerSpawn")
	{

	}
	else if (hitObjectType == "PlayerBulletSpawn")
	{
		enemy_->Damage();
		if (enemy_->IsDead())
		{
			// チュートリアル時は死亡フラグをOFF
			enemy_->SetIsDead(false);
			// 代わりにヒットフラグをセット
			enemy_->SetIsHit(true);
			// HPをリセット
			enemy_->SetMaxHP();
		}
	}

}

