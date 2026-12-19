#pragma once
#include "Object3d.h"
#include <memory>
#include "BasePlayerState.h"
#include "LockOn.h"
#include "Player.h"
#include "InGameUI.h"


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


	// getter
	MathManager::Vector3 GetWorldTranslate() { return { worldMatrix.m[3][0], worldMatrix.m[3][1], worldMatrix.m[3][2] }; }
	

private:
	// ポインタ
	Player* player_ = nullptr;
	LockOn* lockOn_ = nullptr;
	InGameUI* inGameUI_ = nullptr;
	TYEngine::Object3d* object3d_ = nullptr;
	// ワールドトランスフォーム
	MathManager::QuaternionTransform transform_;
	// ワールド行列
	MathManager::Matrix4x4 worldMatrix;

	// カメラから自機へのオフセット
	MathManager::Vector3 playerOffset_ = { 0.0f,0.0f,10.0f };

};