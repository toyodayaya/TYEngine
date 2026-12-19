#include "Player.h"
#include "Model.h"
#include "BasePlayerState.h"
#include "Object3d.h"
#include "PlayerManager.h"
#include "SoundManager.h"
#include "Input.h"
#include "BulletManager.h"
#include "ImGuiManager.h"

#ifdef _DEBUG
#include "DebugDraw.h"
#include "DebugDrawCommon.h"

#endif // _DEBUG

using namespace TYEngine;
using namespace MathManager;

void Player::Initialize(const QuaternionTransform& transform, const std::string& filePath, Camera* camera)
{
	// オブジェクトの初期化
	object3d_ = std::make_unique<TYEngine::Object3d>();
	object3d_->Initialize();
	object3d_->SetModel(filePath);
	object3d_->SetEnvironmentMapTextureFilePath("resources/human/white.png");
	object3d_->SetTransform(transform);
	transform_ = transform;
	isHit_ = false;

	// 3Dレティクルオブジェクトの初期化
	reticle_ = std::make_unique<TYEngine::Object3d>();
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
	inGameUI_->SetCanFireBeamPoint(kCanFireBeamPoint);
	inGameUI_->SetMaxBeamPoint(kMaxBeamPoint);
	inGameUI_->SetCurrentBeamPoint(currentBeamPoint_);

	// パーティクルの初期化
	ParticleInitialize();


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

void Player::ParticleInitialize()
{
	// パーティクル初期値を初期化
	emitterSphere.velocity = { 0.0f,0.0f,0.0f };
	emitterSphere.type = ParticleManager::MoveType::kFollow;
	emitterSphere.scale = { 1.0f,1.0f,1.0f };
	emitterSphere.lifeTime = 3.0f;
	emitterSphere.frequency = 0.0f;
	emitterSphere.frequencyTime = 0.0f;
	emitterSphere.currentTime = 0;
	emitterSphere.count = 1;
	emitterSphere.color = { 1.0f,1.0f,1.0f,1.0f };
	emitter = std::make_unique <ParticleEmitter>("Bullet", emitterSphere);
	beamEmitter = std::make_unique <ParticleEmitter>("Beam", emitterSphere);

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
	traceEmitter = std::make_unique <ParticleEmitter>("Trace", traceEmitterSphere);

	flashEmitterSphere.translate = GetWorldTranslate();
	flashEmitterSphere.id = 0;
	flashEmitterSphere.velocity = { 0.0f,0.0f,0.0f };
	flashEmitterSphere.type = ParticleManager::MoveType::kDiffusion;
	flashEmitterSphere.scale = { 0.8f,0.8f,0.8f };
	flashEmitterSphere.lifeTime = 0.5f;
	flashEmitterSphere.frequency = 0.2f;
	flashEmitterSphere.frequencyTime = 0.0f;
	flashEmitterSphere.currentTime = 0;
	flashEmitterSphere.count = 8;
	flashEmitterSphere.color = { 1.0f,1.0f,1.0f,1.0f };
	flashEmitter = std::make_unique <ParticleEmitter>("Flash", flashEmitterSphere);

	pointEmitterSphere.velocity = { 0.0f,0.0f,0.0f };
	pointEmitterSphere.type = ParticleManager::MoveType::kZoomInOut;
	pointEmitterSphere.scale = { 1.0f,1.0f,1.0f };
	pointEmitterSphere.lifeTime = 2.0f;
	pointEmitterSphere.frequency = 0.0f;
	pointEmitterSphere.frequencyTime = 0.0f;
	pointEmitterSphere.currentTime = 0;
	pointEmitterSphere.count = 8;
	pointEmitterSphere.color = { 1.0f,1.0f,1.0f,1.0f };
	pointEmitterSphere.radius = 10.0f;
	pointEmitter = std::make_unique <ParticleEmitter>("BeamPoint", pointEmitterSphere);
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

void Player::TranslateUpdate()
{
	// 座標を更新
	object3d_->SetTransform(transform_);

	// プレイヤーのローカル行列を作成
	worldMatrix = MakeAffineMatrixQuat(transform_.scale, transform_.rotate, transform_.translate);
	// カメラのワールド行列を乗算
	worldMatrix = Multiply(worldMatrix, camera_->GetWorldMatrix());
	// プレイヤーのワールド座標をセット
	object3d_->SetWorldMatrix(worldMatrix);

	// 3Dオブジェクトを更新
	object3d_->Update();
}

void Player::EmitterUpdate()
{
	// エミッターの更新
	traceEmitter->SetTranslate(GetWorldTranslate());
	traceEmitter->Update();

	if (currentBeamPoint_ >= kCanFireBeamPoint)
	{
		// 発射可能エフェクトを更新
		flashEmitter->SetTranslate(GetWorldTranslate());
		flashEmitter->Update();
		// ポイントエフェクトを更新
		ParticleManager::GetInstance()->SetBulletTranslate(GetWorldTranslate(), id_, "BeamPoint");
	}
}

void Player::Draw()
{
	// プレイヤーを描画
	state_->Draw();

#ifdef _DEBUG
	debugDraw->DrawBox();

#endif // _DEBUG
}

void Player::BattleDraw()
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
	Vector3& targetPos, Quaternion& targetAngle, const std::string& stateName, float& t)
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


void Player::CreateBullet()
{
	// 弾を生成
	CreateAttack(kBulletSpeed_, Vector3{ 1.0f,1.0f,1.0f }, "Bullet", emitter.get());
	// 音声再生
	SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kPlayerBullet, false);
	// 発射間隔タイマーをリセット
	bulletIntervalTimer_ = 10;

}

void Player::CreateBeam()
{
	// ビーム弾数をカウント
	currentBeamBulletNum++;

	// ビームを生成
	CreateAttack(kBeamSpeed_, Vector3{ 1.5f,1.5f,1.5f }, "Beam", beamEmitter.get());


	// 弾数上限に達したら
	if (currentBeamBulletNum >= kBeamBulletNum)
	{
		// ビーム発射フラグを外す
		canFireBeam_ = false;
		// 弾数カウントをリセット
		currentBeamBulletNum = 0;
	}
}

void Player::CreateAttack(float speed, const Vector3& scale, const std::string& particleName, ParticleEmitter* emitter)
{
	if (lockOn_->GetTarget())
	{
		targetPosition = lockOn_->GetTarget()->GetWorldTranslate();
	}
	else
	{
		targetPosition = GetReticleWorldTranslate();
	}

	// 攻撃の初期座標を設定
	QuaternionTransform bulletTransform = transform_;
	bulletTransform.translate = GetWorldTranslate();

	// 速度を算出
	velocity = Vector3Subtract(targetPosition, bulletTransform.translate);
	velocity = Normalize(velocity);
	velocity = FloatMultiply(velocity, speed);

	// 生成と初期化
	std::unique_ptr<Bullet> bullet = std::make_unique<Bullet>();
	bullet->Initialize(this, bulletTransform, velocity, false, "PlayerBulletSpawn");
	bullet->SetID(ParticleManager::GetInstance()->AllocateID());

	// エフェクトを追加
	emitterSphere.translate = bulletTransform.translate;
	emitterSphere.scale = scale;
	emitterSphere.id = bullet->GetID();
	emitter->SetEmitterSphere(emitterSphere);
	// エフェクトを発生させる
	emitter->Update();
	// 対応するエフェクトに生存フラグを通知
	ParticleManager::GetInstance()->SetBulletIsAlive(true, bullet->GetID(), particleName);
	// パーティクルグループの名前を記録
	bullet->SetParticleName(particleName);

	// BulletManagerに追加
	BulletManager::GetInstance()->SetBullets(std::move(bullet));
}

void Player::UpdateReticle()
{
	reticleOffset_ = { 0.0f, 0.0f, 10.0f };
	// 自機のワールド行列の回転を適用
	Matrix4x4 world = MakeAffineMatrixQuat(transform_.scale, transform_.rotate, transform_.translate);
	reticleOffset_ = TransformNormal(reticleOffset_, world);
	// ベクトルの長さを整える
	reticleOffset_ = FloatMultiply(Normalize(reticleOffset_), kDistance_);
	// 3Dレティクルの位置を決定
	reticleTransform_.translate = Vector3Add(transform_.translate, reticleOffset_);
	reticle_->SetTransform(reticleTransform_);

	// 3Dオブジェクトの更新
	reticleWorldMatrix = MakeAffineMatrixQuat(reticleTransform_.scale, reticleTransform_.rotate, reticleTransform_.translate);
	reticleWorldMatrix = Multiply(reticleWorldMatrix, camera_->GetWorldMatrix());
	reticle_->SetWorldMatrix(reticleWorldMatrix);
	reticle_->Update();

	// スプライトのレティクルに座標設定
	lockOn_->LockOnTarget(reticle_.get());

#ifdef USE_IMGUI
	ImGui::Begin("Reticle");
	ImGui::DragFloat3("pos", &reticleTransform_.translate.x);

	ImGui::End();

#endif // USE_IMGUI


}

void Player::Action()
{
	if (isAvoid_)
	{
		// プレイヤーの回避処理
		Avoid();
	}
	else
	{
		// プレイヤーの回避入力
		Rolling();

		// プレイヤーの通常移動処理
		Move();

		// プレイヤーの攻撃処理
		Attack();
	}

	// 座標を更新
	TranslateUpdate();
}

void Player::Move()
{
	// tを加算
	rotateT_ += 0.1f;

	if (rotateT_ >= 1.0f)
	{
		rotateT_ = 0.0f;
		initRotate_ = transform_.rotate;
	}

	// プレイヤー傾きをリセット
	rotate_ = { 0.0f,0.0f,0.0f,1.0f };

	// キー入力でプレイヤーを移動させる
	if (Input::GetInstance()->PushKey(DIK_A) ||
		Input::GetInstance()->GetStickLeft() || Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_DPAD_LEFT))
	{
		// 左に移動
		transform_.translate.x -= 0.1f;
		// 左に傾ける
		rotate_.z = 0.2f;

	}
	else if (Input::GetInstance()->PushKey(DIK_D) ||
		Input::GetInstance()->GetStickRight() || Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_DPAD_RIGHT))
	{
		// 右に移動
		transform_.translate.x += 0.1f;
		// 右に傾ける
		rotate_.z = -0.2f;
	}

	if (Input::GetInstance()->PushKey(DIK_S) ||
		Input::GetInstance()->GetStickDown() || Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_DPAD_DOWN))
	{
		// 下に移動
		transform_.translate.y -= 0.1f;
		// 下に傾ける
		rotate_.x = 0.2f;
	}
	else if (Input::GetInstance()->PushKey(DIK_W) ||
		Input::GetInstance()->GetStickUp() || Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_DPAD_UP))
	{
		// 上に移動
		transform_.translate.y += 0.1f;
		// 上に傾ける
		rotate_.x = -0.2f;
	}

	// 範囲を超えない処理
	transform_.translate.x = max(transform_.translate.x, -kMoveLimitX_);
	transform_.translate.x = std::min(transform_.translate.x, +kMoveLimitX_);
	transform_.translate.y = max(transform_.translate.y, -kMoveLimitY_);
	transform_.translate.y = std::min(transform_.translate.y, +kMoveLimitY_);

	// 傾きをセット
	Quaternion rotateX = { sinf(rotate_.x / 2.0f),0.0f,0.0f,cosf(rotate_.x / 2.0f) };
	Quaternion rotateZ = { 0.0f,0.0f,sinf(rotate_.z / 2.0f),cosf(rotate_.z / 2.0f) };
	Quaternion targetRotate = QuaternionMultiply(rotateX, rotateZ);
	transform_.rotate = Slerp(initRotate_, targetRotate, rotateT_);
}

void Player::Attack()
{
	// ビーム発射フラグが立っていたら
	if (canFireBeam_)
	{
		// ビーム発射間隔が経過したら
		if (beamFireInterval_ <= 0)
		{
			// 弾数分ビームを生成する
			CreateBeam();
			// 間隔をリセット
			beamFireInterval_ = 3;
		}
		else
		{
			beamFireInterval_--;
		}


	}
	else
	{
		// キー入力で弾を生成
		Shot();
	}

}

void Player::Shot()
{
	if (Input::GetInstance()->TriggerKey(DIK_SPACE) || Input::GetInstance()->TriggerGamePadButton(XINPUT_GAMEPAD_B))
	{
		CreateBullet();
	}
	else if (Input::GetInstance()->PushKey(DIK_SPACE) || Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_B))
	{
		if (bulletIntervalTimer_ <= 0)
		{
			// 弾の発射間隔タイマーが0になったら発射			
			CreateBullet();
		}
		else
		{
			// タイマーを減らす
			bulletIntervalTimer_--;
		}

	}
	else if (Input::GetInstance()->TriggerKey(DIK_RETURN) || Input::GetInstance()->TriggerGamePadButton(XINPUT_GAMEPAD_A))
	{
		// ポイントが貯まっていたら
		if (currentBeamPoint_ >= kCanFireBeamPoint)
		{
			// ビーム発射可能フラグを立てる
			canFireBeam_ = true;
			// ビームポイントを減らす
			currentBeamPoint_ -= 5;

			if (currentBeamPoint_ <= 0)
			{
				currentBeamPoint_ = 0;
			}

			inGameUI_->SetCurrentBeamPoint(currentBeamPoint_);

			// 音声再生
			SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kBeam, false);

		}
	}
}

void Player::Avoid()
{
	if (avoidTimer_ <= 0.0f)
	{
		// タイマーとフラグをリセット
		avoidTimer_ = 0.5f;
		rollingZ = 0.0f;
		isAvoid_ = false;
		// 回転角をリセット
		initRotate_ = transform_.rotate;
	}
	else
	{
		// 入力された方向に移動
		transform_.translate.x += avoidSpeed_;
		// プレイヤーを回転させる
		Quaternion rotation = { 0.0f,0.0f,sinf(rollingZ / 2.0f),cosf(rollingZ / 2.0f) };
		transform_.rotate = QuaternionMultiply(transform_.rotate, rotation);


		// 範囲を超えない処理
		transform_.translate.x = max(transform_.translate.x, -kMoveLimitX_);
		transform_.translate.x = std::min(transform_.translate.x, +kMoveLimitX_);

		// タイマーを減らす
		avoidTimer_ -= kDeltaTime;
	}
}

void Player::Rolling()
{
	// キー入力で回避
	if (Input::GetInstance()->PushKey(DIK_Q) || Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_LEFT_SHOULDER))
	{
		// 回避速度を設定
		avoidSpeed_ = -0.2f;
		// 回転角を設定
		rollingZ = 0.2f;
		// 回避フラグを設定
		isAvoid_ = true;
		// 音声再生
		SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kRolling, false);
		return;
	}
	else if (Input::GetInstance()->PushKey(DIK_E) || Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_RIGHT_SHOULDER))
	{
		// 回避速度を設定
		avoidSpeed_ = 0.2f;
		// 回転角を設定
		rollingZ = -0.2f;
		// 回避フラグを設定
		isAvoid_ = true;
		// 音声再生
		SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kRolling, false);
		return;
	}
}

void Player::HitTimerUpdate()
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

void Player::EmitPointParticle(const Vector3& pos)
{
	// ポイントエフェクトを発生させる
	pointEmitterSphere.translate = pos;
	id_ = ParticleManager::GetInstance()->AllocateID();
	pointEmitterSphere.id = id_;
	pointEmitter->SetEmitterSphere(pointEmitterSphere);
	pointEmitter->Update();
	// 音声再生
	SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kBeam, false);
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


void Player::SetBeamPoint(int point)
{
	// 引数で受け取ったポイントを加算
	currentBeamPoint_ += point;

	// ポイント上限を超えたらカンスト
	if (kMaxBeamPoint <= currentBeamPoint_)
	{
		currentBeamPoint_ = kMaxBeamPoint;
	}

	inGameUI_->SetCurrentBeamPoint(currentBeamPoint_);
}
