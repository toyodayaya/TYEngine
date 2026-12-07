#include "Enemy.h"
#include "PlayerManager.h"
#ifdef _DEBUG
#include "DebugDraw.h"
#include "DebugDrawCommon.h"

#endif // _DEBUG


void Enemy::Initialize(const QuaternionTransform& transform, const std::string& filePath)
{
	// 3Dオブジェクトを初期化
	object3d_ = std::make_unique<Object3d>();
	object3d_->Initialize();
	object3d_->SetModel(filePath);
	object3d_->SetEnvironmentMapTextureFilePath("resources/human/white.png");
	object3d_->SetTransform(transform);
	transform_ = transform;
	isDead_ = false;
	transform_ = transform;
	worldMatrix = MakeAffineMatrixQuat(transform_.scale, transform_.rotate, transform_.translate);

	// サウンド読み込み
	hitSE_ = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/enemy/hit.mp3");
	deadSE_ = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/enemy/dead.mp3");

#ifdef _DEBUG
	// デバッグ描画用の箱を初期化、生成
	debugDraw = std::make_unique<DebugDraw>();
	debugDraw->Initialize("resources/human/white.png", DebugDraw::DrawState::kBox);
	debugDraw->SetBoxScale(transform.scale);
	debugDraw->SetBoxTranslate(transform.translate);
	debugDraw->SetRotate(transform.rotate);

#endif // _DEBUG
}

void Enemy::Finalize()
{
	Audio::GetInstance()->SoundStopWave(Audio::GetInstance()->GetXAudio2().Get(), hitSE_);
	Audio::GetInstance()->SoundUnload(&hitSE_);
	Audio::GetInstance()->SoundStopWave(Audio::GetInstance()->GetXAudio2().Get(), deadSE_);
	Audio::GetInstance()->SoundUnload(&deadSE_);
}

void Enemy::Update()
{
	// 敵ステート切り替え

	// 次敵ステートの予約があったら
	if (nextEnemyState_)
	{
		// ステートを変更する
		ChangeEnemyState(std::move(nextEnemyState_));
	}

	// 敵を更新する
	if (isHit_)
	{
		HitTimerUpdate();
	}

	// ステートを更新する
	state_->Update();

#ifdef _DEBUG
	debugDraw->SetWorldMatrix(worldMatrix);
	debugDraw->UpdateBox();
#endif // _DEBUG

}

void Enemy::Draw()
{
	// ステートを描画する
	state_->Draw();
#ifdef _DEBUG
	debugDraw->DrawBox();

#endif // _DEBUG
}

void Enemy::OnCollision(const std::string& hitObjectType)
{
	// 衝突応答
	state_->OnCollision(hitObjectType);
}

void Enemy::HitTimerUpdate()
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