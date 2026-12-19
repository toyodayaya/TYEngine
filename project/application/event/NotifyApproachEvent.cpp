#include "NotifyApproachEvent.h"
#include "EnemyManager.h"
#include "CollisionManager.h"
#include "SoundManager.h"
#ifdef _DEBUG
#include "DebugDrawCommon.h"
#endif // _DEBUG

#include "MathManager.h"

using namespace TYEngine;
using namespace MathManager;

void NotifyApproachEvent::Initialize(const QuaternionTransform& transform)
{
	// ワールドトランスフォームを初期化
	transform_ = transform;
	worldMatrix = MakeAffineMatrixQuat(transform_.scale, transform_.rotate, transform_.translate);


#ifdef _DEBUG
	debugDraw = std::make_unique<DebugDraw>();
	debugDraw->Initialize("resources/human/white.png", DebugDraw::DrawState::kBox);
	debugDraw->SetBoxScale(transform.scale);
	debugDraw->SetBoxRotate(transform.rotate);
	debugDraw->SetBoxTranslate(transform.translate);
#endif // _DEBUG
}

void NotifyApproachEvent::Finalize()
{
	

#ifdef _DEBUG
	debugDraw.reset();
#endif // _DEBUG
}

void NotifyApproachEvent::Update()
{
	// プレイヤーの状態によって分岐
	switch (state_)
	{
	case kNone:
		// 接触していない場合は何もしない
		break;

	case kApproach: // 接触中の場合
		// プレイヤーがまだ範囲内にいたら
		if (isHit_)
		{
			// 一時的にフラグを切る
			isHit_ = false;
		}
		else
		{
			// プレイヤーが離れたら敵に通知
			for (auto& enemy : enemies_)
			{
				enemy->SetIsDropout(true);
				// 接近フラグをOFF
				enemy->SetIsApproach(false);
			}

			// ヒットフラグをON
			isHit_ = true;
			// ステートを変更
			state_ = kDropOut;
		}

		break;

	case kDropOut:

		break;

	}
#ifdef _DEBUG
	// デバッグ描画の更新処理
	debugDraw->UpdateBox();
#endif // _DEBUG
}

void NotifyApproachEvent::Draw()
{
	
#ifdef _DEBUG
	debugDraw->DrawBox();
#endif // _DEBUG
}

void NotifyApproachEvent::OnCollision(const std::string& hitObjectType)
{
	// 接触したのがプレイヤーだったら
	if (hitObjectType == "PlayerSpawn")
	{
		// プレイヤーの状態によって分岐
		switch (state_)
		{
		case kNone: // 初接触だった場合

			// 登録された敵に接近を通知
			for (auto& enemy : enemies_)
			{
				enemy->SetIsApproach(true);
				// 音声再生
				SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kSpawn, false);
			}

			// 状態を変更
			state_ = kApproach;
			// ヒットフラグをON
			isHit_ = true;

			break;

		case kApproach: // 接触済みだった場合
			// プレイヤーが範囲内にいたらヒットフラグをON
			isHit_ = true;

			break;
		}


	}

}

void NotifyApproachEvent::RegisterEnemy()
{
	// ステージ内の敵とイベントの当たり判定を走査
	for (auto& enemy : EnemyManager::GetInstance()->GetEnemies())
	{
		// 敵のAABBを取得
		AABB enemyAABB = enemy->GetAABB();

		// 判定
		if (CollisionManager::GetInstance()->IsCollision(aabb_, enemyAABB))
		{
			// 接触している敵をリスト登録
			enemies_.push_back(enemy.get());
		}
	}
}
