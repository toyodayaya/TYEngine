#include "BaseEnemy.h"
#include "PlayerManager.h"
#include "SoundManager.h"
#include <cassert>


using namespace TYEngine;
using namespace MathManager;

void BaseEnemy::ChangeEnemyStateRequest(const std::string& enemyState)
{
	assert(enemyStateFactory_);
	assert(nextEnemyState_ == nullptr);

	// 次のプレイヤーステートを生成
	nextEnemyState_ = enemyStateFactory_->CreateEnemyState(enemyState);
	// プレイヤーステート名を記録
	enemyStateName_ = enemyState;
}

void BaseEnemy::ChangeEnemyState(std::unique_ptr<BaseEnemyState> nextState)
{
	// 旧プレイヤーステートを終了する
	if (state_)
	{
		state_->Finalize();
		state_.reset();
	}

	// プレイヤーステートを切り替える
	state_ = std::move(nextState);

	// 次プレイヤーステートを初期化する
	state_->Initialize(this);
}

void BaseEnemy::DamageEffectDraw()
{
	// ヒットフラグが立っていたら
	if (isHit_)
	{
		// 点滅させる
		if (hitTimer_ % 2 == 0.0f)
		{
			object3d_->Draw();
		}
	}
	else
	{
		// オブジェクトを描画する
		object3d_->Draw();
	}
}

void BaseEnemy::Damage()
{
	// HPを減らす
 	hp_--;

	// ヒットフラグを立てる
	isHit_ = true;
	// 音声再生
	SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kEnemyHit, false);

	// HPが0になったら
	if (hp_ <= 0)
	{
		// ビームポイントを加算
		PlayerManager::GetInstance()->SetBeamPoint(5);

		// パーティクル初期値を初期化
		emitterSphere.velocity = { 0.0f,0.0f,0.0f };
		emitterSphere.type = ParticleManager::MoveType::kNone;
		emitterSphere.scale = { 2.0f,2.0f,2.0f };
		emitterSphere.lifeTime = 2.0f;
		emitterSphere.frequency = 0.0f;
		emitterSphere.frequencyTime = 0.0f;
		emitterSphere.currentTime = 0;
		emitterSphere.count = 1;
		emitterSphere.color = { 1.0f,1.0f,1.0f,1.0f };
		emitterSphere.translate = object3d_->GetWorldTranslate();
		emitterSphere.id = 0;
		emitter = std::make_unique <ParticleEmitter>("DeadEnemy", emitterSphere);

		// パーティクル発射
		emitter->Update();

		// ビームポイントパーティクルに発生を通知
		PlayerManager::GetInstance()->SetParticlePoint(object3d_->GetWorldTranslate());

		// 本体に死亡を通知
		isDead_ = true;

		// 音声再生
		SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kEnemyDead, false);
	}
}

void BaseEnemy::Rotate()
{
	// プレイヤーの方に向く
	Vector3 target = PlayerManager::GetInstance()->GetPlayerTranslate();
	Vector3 forward = Vector3Subtract(target, transform_.translate);
	forward = FloatMultiply(Normalize(forward), -1.0f);
	// Y軸周り角度
	float yaw = std::atan2(forward.x, forward.z);
	// Y軸周りの回転行列
	Matrix4x4 rotate = MakeRotateYMatrix(-yaw);
	Vector3 velocityZ = TransformNormal(forward, rotate);
	// X軸周り角度
	float pitch = std::atan2(-velocityZ.y, velocityZ.z);

	// YawのQuaternionを生成
	Quaternion yawQuaternion = MakeRotateAxisAngleQuaternion({ 0.0f, 1.0f, 0.0f }, yaw);

	// PitchのQuaternionを生成
	Quaternion pitchQuaternion = MakeRotateAxisAngleQuaternion({ 1.0f, 0.0f, 0.0f }, pitch);

	// Quaternionを合成
	transform_.rotate = QuaternionMultiply(yawQuaternion, pitchQuaternion);

	// オブジェクトに反映
	object3d_->SetTransform(transform_);
}

void BaseEnemy::HitTimerUpdate()
{
	// ヒットタイマーが0になったら
	if (hitTimer_ <= 0)
	{
		// フラグを元に戻す
		isHit_ = false;
		hitTimer_ = 60;
	}
	else
	{
		// ヒットタイマーを減らす
		hitTimer_--;
	}
}