#include "Player.h"
#include "Model.h"
#include "BasePlayerState.h"
#include "Object3d.h"
#include "PlayerManager.h"
#include "SoundManager.h"
#ifdef _DEBUG
#include "DebugDraw.h"
#include "DebugDrawCommon.h"

#endif // _DEBUG

void Player::Initialize(const QuaternionTransform& transform, const std::string& filePath, Camera* camera)
{
	// オブジェクトの初期化
	object3d_ = std::make_unique<Object3d>();
	object3d_->Initialize();
	object3d_->SetModel(filePath);
	object3d_->SetEnvironmentMapTextureFilePath("resources/human/white.png");
	object3d_->SetTransform(transform);
	transform_ = transform;
	isHit_ = false;

	// 3Dレティクルオブジェクトの初期化
	reticle_ = std::make_unique<Object3d>();
	reticle_->Initialize();
	reticle_->SetModel(filePath_);
	reticle_->SetEnvironmentMapTextureFilePath("resources/human/white.png");
	reticle_->SetTransform(transform_);
	reticle_->SetIsRailCamera(true);
	reticleTransform_ = transform_;
	reticleTransform_.translate = Vector3Add(reticleTransform_.translate, reticleOffset_);

	lockOn_ = std::make_unique<LockOn>();
	lockOn_->Initialize();

	// 引数で受け取ってメンバ変数に記録
	camera_ = camera;

	// UIを初期化
	inGameUI_ = std::make_unique<InGameUI>();
	inGameUI_->Initialize(this);

	

#ifdef _DEBUG
	// デバッグ描画用の箱を初期化、生成
	debugDraw = std::make_unique<DebugDraw>();
	debugDraw->Initialize("resources/human/white.png", DebugDraw::DrawState::kBox);
	debugDraw->SetBoxScale(transform.scale);
	debugDraw->SetBoxTranslate(transform.translate);
	debugDraw->SetRotate(transform.rotate);
	debugDraw->SetIsRailCamera(true);

#endif // _DEBUG
}

void Player::Update()
{
	// プレイヤーの状態を更新
	state_->Update();


#ifdef _DEBUG
	debugDraw->SetWorldMatrix(worldMatrix);
	debugDraw->UpdateBox();
#endif // _DEBUG
}

void Player::Draw()
{
	// プレイヤーを描画
	state_->Draw();

#ifdef _DEBUG
	debugDraw->DrawBox();

#endif // _DEBUG
}

void Player::Finalize()
{
	
}

void Player::OnCollision(const std::string& hitObjectType)
{
	// 衝突応答
	state_->OnCollision(hitObjectType);
}

void Player::ChangePlayerState(std::unique_ptr<BasePlayerState> nextState)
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

void Player::InitTransform(QuaternionTransform& transform, Vector3& startPos, Quaternion& startAngle)
{
	// オブジェクトの初期化
	transform = object3d_->GetTransform();
	startPos = transform.translate;
	startAngle = transform.rotate;
}

void Player::LinearInterpolation(QuaternionTransform& transform, Vector3& startPos, Quaternion& startAngle,
	Vector3& targetPos, Quaternion& targetAngle, const std::string& stateName,float& t)
{
	// 目標地点めがけてイージング
	if (t <= 1.0f)
	{
		t += 0.0075f;
		transform.translate = Lerp(startPos, targetPos, t);
		transform.rotate = Slerp(startAngle, targetAngle, t);
	}
	else
	{
		// スタート演出が終わったらステートを変更する
		PlayerManager::GetInstance()->ChangePlayerStateRequest(stateName);
	}
}

void Player::SetHP(float hp)
{
	// 死亡していたらスキップ
	if (isDead_ || isHit_)
	{
		return;
	}

	// HPとUIを変更
	hp_ = hp;

	// HPが0になったら
	if (hp_ <= 0.0f)
	{
		// ステートを変更する
		PlayerManager::GetInstance()->ChangePlayerStateRequest("DeadPlayer");
		hp_ = 0.0f;
		// 死亡フラグを立てる
		isDead_ = true;
		// 音声再生
		SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kPlayerDead, false);
	}

	// ヒットフラグを立てる
	isHit_ = true;
	// 音声再生
	SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kPlayerHit, false);


	inGameUI_->SetHpSize(hp_);
}
