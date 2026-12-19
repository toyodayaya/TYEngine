#pragma once
#include "Object3d.h"
#include "GameObject.h"
#include "BaseEnemyState.h"
#include "EnemyStateFactory.h"
#include "ParticleEmitter.h"
#include "ParticleManager.h"
#include "Audio.h"
#include "MathManager.h"

#ifdef _DEBUG
#include "DebugDraw.h"
#include "DebugDrawCommon.h"
#endif // _DEBUG

class BaseEnemy : public GameObject
{
public:
	// 初期化
	virtual void Initialize(const MathManager::QuaternionTransform& transform, const std::string& filePath) = 0;
	// 次状態予約
	void ChangeEnemyStateRequest(const std::string& enemyState);
	// 敵ステートを変更する
	void ChangeEnemyState(std::unique_ptr<BaseEnemyState> nextState);
	// 敵ステートファクトリーのセット
	void SetEnemyStateFactory(std::unique_ptr<AbstractEnemyStateFactory> enemyStateFactory) { enemyStateFactory_ = std::move(enemyStateFactory); }
	// getter
	TYEngine::Object3d* GetObject3d() { return object3d_.get(); }
	bool IsApproach() { return isPlayerApproach_; }
	bool IsDropout() { return isPlayerDropout_; }
	std::string GetNextStateName() { return nextStateName_; }
	std::string GetStateName() { return enemyStateName_; }
	// setter
	void SetIsHit(bool isHit) { isHit_ = isHit; }
	void SetIsDead(bool isDead) { isDead_ = isDead; }
	void SetIsApproach(bool isApproach) { isPlayerApproach_ = isApproach; }
	void SetIsDropout(bool isDropout) { isPlayerDropout_ = isDropout; }
	void SetNextStateName(const std::string& stateName) { nextStateName_ = stateName; }
	void SetWorldMatrix(const MathManager::Matrix4x4& matrix) { worldMatrix = matrix; }
	void SetMaxHP() { hp_ = kMaxHP; }

	// HP処理
	void Damage();
	// ダメージ演出
	void DamageEffectDraw();
	// 回転処理
	void Rotate();
	// ヒットタイマー更新処理
	void HitTimerUpdate();

protected:
	
	// HP
	int hp_ = 2;
	const int kMaxHP = 2;
	// ヒットタイマー
	int hitTimer_ = 60;
	// ヒットフラグ
	bool isHit_ = false;
	// プレイヤー接近フラグ
	bool isPlayerApproach_ = false;
	// プレイヤー離脱フラグ
	bool isPlayerDropout_ = false;

	// 3dオブジェクト
	std::unique_ptr<TYEngine::Object3d> object3d_;

	// 次敵ステート
	std::unique_ptr<BaseEnemyState> nextEnemyState_ = nullptr;
	// 敵ステートファクトリー
	std::unique_ptr<AbstractEnemyStateFactory> enemyStateFactory_ = nullptr;

	// 敵ステート名を記録
	std::string enemyStateName_;

	// 敵の状態
	std::unique_ptr<BaseEnemyState> state_;
	// 次のステート名
	std::string nextStateName_;

	// パーティクルエミッターのポインタ
	std::unique_ptr <TYEngine::ParticleEmitter> emitter;
	// エミッター初期値
	TYEngine::ParticleManager::EmitterSphere emitterSphere;


#ifdef _DEBUG
	std::unique_ptr<TYEngine::DebugDraw> debugDraw;
#endif // _DEBUG
};

