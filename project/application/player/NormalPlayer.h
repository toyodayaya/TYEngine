#pragma once
#include "Object3d.h"
#include "Sprite.h"
#include <memory>
#include "BasePlayerState.h"
#include "Bullet.h"
#include "LockOn.h"
#include "Camera.h"
#include "Player.h"
#include "InGameUI.h"
#include "ParticleEmitter.h"
#include "Audio.h"

class NormalPlayer : public BasePlayerState
{
public:
	// 初期化
	void Initialize(Player* player) override;
	// 更新
	void Update() override;
	// 描画
	void Draw() override;
	// 終了
	void Finalize() override;

	// 衝突応答
	void OnCollision(const std::string& hitObjectType) override;

	// 弾の生成処理
	void CreateBullet();
	// ビームの生成処理
	void CreateBeam();
	// 攻撃の生成処理
	void CreateAttack(float speed, const Vector3& scale, const std::string& particleName,ParticleEmitter* emitter);

	// 3Dレティクルの更新処理
	void UpdateReticle();

	// 操作処理
	void Action();

	// プレイヤーの移動処理
	void Move();

	// プレイヤーの攻撃処理
	void Attack();

	// プレイヤーの回避処理
	void Avoid();

	// ヒットタイマー更新処理
	void HitTimerUpdate();

	// ビームポイントエフェクトを発生させる処理
	void EmitPointParticle(const Vector3& pos);
	
	// getter
	Vector3 GetWorldTranslate() { return { worldMatrix.m[3][0], worldMatrix.m[3][1], worldMatrix.m[3][2] }; }
	Vector3 GetReticleWorldTranslate() { return { reticleWorldMatrix.m[3][0], reticleWorldMatrix.m[3][1], reticleWorldMatrix.m[3][2] }; }
	const int GetCanFireBeamPoint() const { return kCanFireBeamPoint; }
	const int GetMaxBeamPoint() const { return kMaxBeamPoint; }
	int GetCurrentBeamPoint() { return currentBeamPoint_; }

	// setter
	void SetBeamPoint(int point);

private:
	// プレイヤーのポインタ
	Player* player_ = nullptr;
	// ワールドトランスフォーム
	QuaternionTransform transform_;
	// ワールド行列
	Matrix4x4 worldMatrix;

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
	// 3Dレティクルオブジェクト
	Object3d* reticle_;
	// 3Dレティクルのワールドトランスフォーム
	QuaternionTransform reticleTransform_;
	Matrix4x4 reticleWorldMatrix;
	// 自機から3Dレティクルまでの距離
	const float kDistance_ = 5.0f;
	// カメラから自機へのオフセット
	Vector3 playerOffset_ = { 0.0f,0.0f,10.0f };
	// 自機から3Dレティクルへのオフセット
	Vector3 reticleOffset_ = { 0.0f,0.0f,10.0f };
	// ロックオンのポインタ
	LockOn* lockOn_;
	// 自機の傾き
	Quaternion rotate_ = { 0.0f,0.0f,0.0f,1.0f };
	Quaternion initRotate_ = { 0.0f,0.0f,0.0f,1.0f };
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
	const int kMaxBeamPoint = 14;
	int currentBeamPoint_ = 0;

	Vector3 velocity;
	Vector3 targetPosition;

	// カメラ
	Camera* camera_ = nullptr;

	// HP
	float hp_ = 0.0f;

	// 3dオブジェクト
	Object3d* object3d_;

	// ビーム発射フラグ
	bool canFireBeam_ = false;

	// 回避中フラグ
	bool isAvoid_ = false;
	// 回避タイマー
	float avoidTimer_ = 0.5f;
	// 回避速度
	float avoidSpeed_ = 0.2f;

	// UIのポインタ
	InGameUI* inGameUI_ = nullptr;

	// パーティクルエミッターのポインタ
	std::unique_ptr <ParticleEmitter> emitter;
	std::unique_ptr <ParticleEmitter> beamEmitter;
	std::unique_ptr <ParticleEmitter> traceEmitter;
	std::unique_ptr <ParticleEmitter> flashEmitter;
	std::unique_ptr <ParticleEmitter> pointEmitter;
	// エミッター初期値
	ParticleManager::EmitterSphere emitterSphere;
	ParticleManager::EmitterSphere traceEmitterSphere;
	ParticleManager::EmitterSphere flashEmitterSphere;
	ParticleManager::EmitterSphere pointEmitterSphere;

	// パーティクル識別ID
	uint32_t id_;

	// サウンドデータ
	Audio::SoundData bulletSE_;
	Audio::SoundData beamSE_;
	Audio::SoundData rollingSE_;
	Audio::SoundData beamPointSE_;
};