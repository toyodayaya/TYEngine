#pragma once
#include "Object3d.h"
#include "BaseEnemyState.h"
#include "BaseEnemy.h"
#include "ParticleEmitter.h"
#include "Gas.h"
#include "Audio.h"

class GasEnemy : public BaseEnemyState
{
public:
	// 初期化
	void Initialize(BaseEnemy* enemy) override;
	// 更新
	void Update() override;
	// 描画
	void Draw() override;
	// 終了
	void Finalize() override;

	// 衝突応答
	void OnCollision(const std::string& hitObjectType) override;

	// ガス準備処理
	void CreateGas();
	
	// getter
	MathManager::Vector3 GetWorldTranslate() { return { worldMatrix.m[3][0], worldMatrix.m[3][1], worldMatrix.m[3][2] }; }
	TYEngine::Object3d* GetObject3d() { return object3d_; }
	// setter
	void SetIsDead(bool isDead) { enemy_->SetIsDead(isDead); }

private:

	// 敵のポインタ
	BaseEnemy* enemy_ = nullptr;
	// ワールドトランスフォーム
	MathManager::QuaternionTransform transform_;
	// ワールド行列
	MathManager::Matrix4x4 worldMatrix;

	// 3dオブジェクト
	TYEngine::Object3d* object3d_;

	// 待機時間
	float waitTime_ = 0.8f;

	// 移動速度
	MathManager::Vector3 velocity_ = { 0.0f,0.0f,0.0f };
	const float kBulletSpeed_ = 0.5f;

	// パーティクルエミッターのポインタ
	std::unique_ptr <TYEngine::ParticleEmitter> emitter;
	// エミッター初期値
	TYEngine::ParticleManager::EmitterSphere emitterSphere;

	// パーティクルid
	uint32_t particleId_;
	std::string emitterName;
	
	// 爆発
	std::unique_ptr<Gas> gas;

};