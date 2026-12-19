#pragma once
#include "Object3d.h"
#include "BaseEnemyState.h"
#include "Enemy.h"
#include "BaseEnemy.h"
#include "ParticleEmitter.h"
#include "ParticleManager.h"
#include <string>

class StandByEnemy : public BaseEnemyState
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

	// アルファ値加算処理
	void AddAlphaValue();

	// パーティクル発生処理
	void EmitParticle();

	// getter
	MathManager::Vector3 GetWorldTranslate() { return { worldMatrix.m[3][0], worldMatrix.m[3][1], worldMatrix.m[3][2] }; }
	
private:
	// 敵のポインタ
	BaseEnemy* enemy_ = nullptr;
	// ワールドトランスフォーム
	MathManager::QuaternionTransform transform_;
	// ワールド行列
	MathManager::Matrix4x4 worldMatrix;

	// アルファ値加算タイマー
	float alphaTimer_ = 0.0f;

	
	// 3dオブジェクト
	TYEngine::Object3d* object3d_;

	// パーティクルエミッターのポインタ
	std::unique_ptr <TYEngine::ParticleEmitter> emitter;
	// エミッター初期値
	TYEngine::ParticleManager::EmitterSphere emitterSphere;
	// パーティクルid
	uint32_t particleId_;
	std::string emitterName;
	// パーティクル発生フラグ
	bool isEmit_ = false;

	
};