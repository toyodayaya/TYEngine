#pragma once
#include <memory>
#include "MathManager.h"

class Object3d;

class GameObject
{
public:
	// getter
	MathManager::QuaternionTransform GetTransform() { return transform_; }
	bool IsDead() { return isDead_; }
	bool IsHit() { return isHit_; }
	MathManager::Vector3 GetWorldTranslate() { return { worldMatrix.m[3][0], worldMatrix.m[3][1], worldMatrix.m[3][2]}; }
	MathManager::AABB GetAABB() { return aabb_; }
	
	// setter
	void SetAABB(const MathManager::AABB& aabb) { aabb_ = aabb; }

	// 更新
	virtual void Update() = 0;
	// 描画
	virtual void Draw() = 0;
	// 終了
	virtual void Finalize() = 0;

	// オブジェクトの衝突応答
	virtual void OnCollision(const std::string& hitObjectType) = 0;

	// 仮想デストラクタ
	virtual ~GameObject() = default;

protected:
	MathManager::QuaternionTransform transform_;
	// デスフラグ
	bool isDead_ = false;
	// 当たり判定フラグ
	bool isHit_;
	// ヒットタイマー
	float hitTimer_ = 0.0f;
	// ワールド行列
	MathManager::Matrix4x4 worldMatrix;
	// 当たり判定用のAABB
	MathManager::AABB aabb_;

};

