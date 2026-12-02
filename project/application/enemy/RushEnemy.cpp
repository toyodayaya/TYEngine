#include "RushEnemy.h"
#include "Enemy.h"
#include "PlayerManager.h"
#include "ParticleManager.h"
#include "EnemyManager.h"
#ifdef _DEBUG
#include "DebugDraw.h"

#endif // _DEBUG

void RushEnemy::Initialize(BaseEnemy* enemy)
{
	// 引数で受け取ってメンバ変数に記録
	enemy_ = dynamic_cast<Enemy*>(enemy);

	// オブジェクトの初期化
	object3d_ = enemy_->GetObject3d();
	transform_ = object3d_->GetTransform();
	transform_.translate = object3d_->GetWorldTranslate();
	transform_.rotate = { 0.0f,0.0f,0.0f,1.0f };

	traceEmitterSphere.translate = GetWorldTranslate();
	traceEmitterSphere.id = 0;
	traceEmitterSphere.velocity = { 0.0f,0.0f,0.0f };
	traceEmitterSphere.type = ParticleManager::MoveType::kNone;
	traceEmitterSphere.scale = { 0.5f,0.5f,0.5f };
	traceEmitterSphere.lifeTime = 1.0f;
	traceEmitterSphere.frequency = 0.1f;
	traceEmitterSphere.frequencyTime = 0.0f;
	traceEmitterSphere.currentTime = 0;
	traceEmitterSphere.count = 1;
	traceEmitterSphere.color = { 1.0f,1.0f,1.0f,1.0f };

	// グループ名登録用のIDを取得
	particleId_ = ParticleManager::GetInstance()->AllocateID();
	std::string emitterName = "EnemyTrace_" + std::to_string(particleId_);
	ParticleManager::GetInstance()->CreateParticleGroup(emitterName, "resources/sprite/particle/traceEnemy.png", ParticleManager::ShapeType::kNormal);
	traceEmitter = std::make_unique <ParticleEmitter>(emitterName, traceEmitterSphere);

	// サウンド読み込み
	rushSE_ = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/enemy/rush.mp3");
}

void RushEnemy::Update()
{
	// 状態によって分岐
	switch(phase_)
	{
	case kWait:

		// 待機状態の更新処理
		Wait();

		break;

	case kRush:
		
		// 突進時の更新処理
		Rush();

		break;
	}

	// プレイヤーのローカル行列を作成
	worldMatrix = MakeAffineMatrixQuat(transform_.scale, transform_.rotate, transform_.translate);
	// プレイヤーのワールド座標をセット
	object3d_->SetWorldMatrix(worldMatrix);
	enemy_->SetWorldMatrix(worldMatrix);

	// オブジェクトを更新
	object3d_->Update();
}

void RushEnemy::Draw()
{
	enemy_->DamageEffectDraw();
}

void RushEnemy::Finalize()
{
	Audio::GetInstance()->SoundStopWave(Audio::GetInstance()->GetXAudio2().Get(), rushSE_);
	Audio::GetInstance()->SoundUnload(&rushSE_);
}

void RushEnemy::OnCollision(const std::string& hitObjectType)
{
	// 既に当たっていたらスキップ
	if (enemy_->IsHit())
	{
		return;
	}

	// 当たったオブジェクトのタイプで分岐
	if (hitObjectType == "PlayerSpawn")
	{
		// プレイヤーのHPを減らす
		PlayerManager::GetInstance()->SetPlayerHP(1.0f);
		PlayerManager::GetInstance()->SetIsHit(true);
		// 親オブジェクトに死亡を通知する
		enemy_->SetIsDead(true);
	}
	else if (hitObjectType == "PlayerBulletSpawn")
	{
		enemy_->Damage();
	}
}

void RushEnemy::Wait()
{
	// タイマーを更新
	waitTime_ -= kDeltaTime;

	// タイマーが0になったら
	if (waitTime_ <= 0.0f)
	{
		// 速度を算出
		Vector3 target = PlayerManager::GetInstance()->GetPlayerTranslate();
		velocity_ = Vector3Subtract(target, transform_.translate);
		velocity_ = Normalize(velocity_);
		velocity_ = FloatMultiply(velocity_, kRushSpeed_);

		// 状態を変更
		phase_ = kRush;
		// 音声再生
		Audio::GetInstance()->SoundPlayWave(Audio::GetInstance()->GetXAudio2().Get(), rushSE_, false);

	}
	else
	{
		// プレイヤーの方を向く処理
		enemy_->Rotate();
	}
}

void RushEnemy::Rush()
{
	// 座標を更新
	transform_.translate = Vector3Add(transform_.translate, velocity_);
	object3d_->SetTranslate(transform_.translate);
	// オブジェクトのローカル行列を作成
	worldMatrix = MakeAffineMatrixQuat(transform_.scale, transform_.rotate, transform_.translate);
	// オブジェクトのワールド座標をセット
	object3d_->SetWorldMatrix(worldMatrix);

	// エミッターの更新
	traceEmitter->SetTranslate(GetWorldTranslate());
	traceEmitter->Update();
}