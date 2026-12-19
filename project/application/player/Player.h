#pragma once
#include "Object3d.h"
#include <memory>
#include "GameObject.h"
#include "Bullet.h"
#include "LockOn.h"
#include "Camera.h"
#include "BasePlayerState.h"
#include "InGameUI.h"
#include "Audio.h"
#ifdef _DEBUG
#include "DebugDraw.h"
#include "DebugDrawCommon.h"
#endif // _DEBUG


class Player : public GameObject
{
public:
	// 初期化
	void Initialize(const MathManager::QuaternionTransform& transform, const std::string& filePath, TYEngine::Camera* camera);
	// パーティクルの初期化
	void ParticleInitialize();
	// 更新
	void Update() override;
	void TranslateUpdate();
	// エミッターの更新
	void EmitterUpdate();
	// 描画
	void Draw() override;
	// 戦闘中の描画処理
	void BattleDraw();
	// 終了
	void Finalize() override;

	// 衝突応答
	void OnCollision(const std::string& hitObjectType) override;

	// プレイヤーステートを変更する
	void ChangePlayerState(std::unique_ptr<BasePlayerState> nextState);

	// トランスフォーム初期化処理
	void InitTransform(MathManager::QuaternionTransform& transform, MathManager::Vector3& startPos, MathManager::Quaternion& startAngle);
	// 線形補間処理
	void LinearInterpolation(MathManager::QuaternionTransform& transform, MathManager::Vector3& startPos, MathManager::Quaternion& startAngle,
		MathManager::Vector3& targetPos, MathManager::Quaternion& targetAngle, const std::string& stateName,float& t);

	// 弾の生成処理
	void CreateBullet();
	// ビームの生成処理
	void CreateBeam();
	// 攻撃の生成処理
	void CreateAttack(float speed, const MathManager::Vector3& scale, const std::string& particleName, TYEngine::ParticleEmitter* emitter);

	// 3Dレティクルの更新処理
	void UpdateReticle();

	// 操作処理
	void Action();

	// プレイヤーの移動処理
	void Move();

	// プレイヤーの攻撃処理
	void Attack();
	void Shot();

	// プレイヤーの回避処理
	void Avoid();
	void Rolling();

	// ヒットタイマー更新処理
	void HitTimerUpdate();

	// ビームポイントエフェクトを発生させる処理
	void EmitPointParticle(const MathManager::Vector3& pos);

	// setter
	void SetCamera(TYEngine::Camera* camera) { this->camera_ = camera; }
	void SetWorldMatrix(const MathManager::Matrix4x4& matrix) { worldMatrix = matrix; }
	void SetHP(float hp);
	void SetIsHit(bool isHit) { isHit_ = isHit; }
	void SetBeamPoint(int point);
	void SetHitDamage(float damage) { hp_ -= damage; }
	void SetTransform(const MathManager::QuaternionTransform& transform) { transform_ = transform; }

	// getter
	TYEngine::Object3d* GetObject3d() { return object3d_.get(); }
	TYEngine::Object3d* GetReticle() { return reticle_.get(); }
	TYEngine::Camera* GetCamera() { return camera_; }
	BasePlayerState* GetPlayerState() { return state_.get(); }
	InGameUI* GetInGameUI() { return inGameUI_.get(); }
	LockOn* GetLockOn() { return lockOn_.get(); }
	const float GetMaxHP() const { return kMaxHp; }
	float GetHP() { return hp_; }
	MathManager::Vector3 GetReticleWorldTranslate() { return { reticleWorldMatrix.m[3][0], reticleWorldMatrix.m[3][1], reticleWorldMatrix.m[3][2] }; }
	bool IsAvoid() { return isAvoid_; }
	bool IsHit() { return isHit_; }
	bool CanFireBeam() { if (currentBeamPoint_ >= kCanFireBeamPoint) { return true; } return false; }

private:

	// ファイル名
	std::string filePath_ = "cube.obj";

	// HP
	const float kMaxHp = 10.0f;
	float hp_ = 10.0f;

	// カメラ
	TYEngine::Camera* camera_ = nullptr;

	// 3dオブジェクト
	std::unique_ptr<TYEngine::Object3d> object3d_;

	// プレイヤーの状態
	std::unique_ptr<BasePlayerState> state_;

	// UI
	std::unique_ptr<InGameUI> inGameUI_;

	// 3Dレティクルオブジェクト
	std::unique_ptr<TYEngine::Object3d> reticle_;
	// 3Dレティクルのワールドトランスフォーム
	MathManager::QuaternionTransform reticleTransform_;
	// 自機から3Dレティクルへのオフセット
	MathManager::Vector3 reticleOffset_ = { 0.0f,0.0f,10.0f };

	// ロックオンのポインタ
	std::unique_ptr<LockOn> lockOn_;

	// 当たり判定フラグ
	bool isHit_ = false;
	// ヒットタイマー
	int hitTimer_ = 60;
	// 弾の発射間隔タイマー
	int bulletIntervalTimer_ = 10;
	// ファイル名
	std::string spriteFilePath_ = "resources/sprite/circle.png";
	// 弾の速度
	const float kBulletSpeed_ = 1.0f;
	const float kBeamSpeed_ = 2.0f;
	// 移動限界
	const float kMoveLimitX_ = 7.0f;
	const float kMoveLimitY_ = 4.0f;
	// 3Dレティクルのワールドトランスフォーム
	MathManager::Matrix4x4 reticleWorldMatrix;
	// 自機から3Dレティクルまでの距離
	const float kDistance_ = 5.0f;
	// 自機の傾き
	MathManager::Quaternion rotate_ = { 0.0f,0.0f,0.0f,1.0f };
	MathManager::Quaternion initRotate_ = { 0.0f,0.0f,0.0f,1.0f };
	float rotateT_ = 0.0f;
	// 回転角
	float rollingZ = 0.0f;

	// ビームの弾数
	const int kBeamBulletNum = 10;
	int currentBeamBulletNum = 0;
	// ビーム発射間隔
	int beamFireInterval_ = 3;
	// ビーム
	std::vector<std::unique_ptr<Bullet>> beamBullet_;
	// ビーム発射可能ポイント
	const int kCanFireBeamPoint = 5;
	const int kMaxBeamPoint = 15;
	int currentBeamPoint_ = 0;

	MathManager::Vector3 velocity;
	MathManager::Vector3 targetPosition;

	// ビーム発射フラグ
	bool canFireBeam_ = false;

	// 回避中フラグ
	bool isAvoid_ = false;
	// 回避タイマー
	float avoidTimer_ = 0.5f;
	// 回避速度
	float avoidSpeed_ = 0.2f;

	// パーティクルエミッターのポインタ
	std::unique_ptr <TYEngine::ParticleEmitter> emitter;
	std::unique_ptr <TYEngine::ParticleEmitter> beamEmitter;
	std::unique_ptr <TYEngine::ParticleEmitter> traceEmitter;
	std::unique_ptr <TYEngine::ParticleEmitter> flashEmitter;
	std::unique_ptr <TYEngine::ParticleEmitter> pointEmitter;
	// エミッター初期値
	TYEngine::ParticleManager::EmitterSphere emitterSphere;
	TYEngine::ParticleManager::EmitterSphere traceEmitterSphere;
	TYEngine::ParticleManager::EmitterSphere flashEmitterSphere;
	TYEngine::ParticleManager::EmitterSphere pointEmitterSphere;

	// パーティクル識別ID
	uint32_t id_;
	
#ifdef _DEBUG
	std::unique_ptr<TYEngine::DebugDraw> debugDraw;
#endif // _DEBUG

};
