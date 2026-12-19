#pragma once
#include "BaseEvent.h"
#include "EventManager.h"

#ifdef _DEBUG
#include "DebugDraw.h"
#endif // _DEBUG

class ChangePostEffectEvent : public BaseEvent
{
public:
	// 初期化
	void Initialize(const MathManager::QuaternionTransform& transform) override;
	// 終了
	void Finalize() override;
	// 更新
	void Update() override;
	// 描画
	void Draw() override;
	// 衝突応答
	void OnCollision(const std::string& hitObjectType) override;

private:
#ifdef _DEBUG
	std::unique_ptr<TYEngine::DebugDraw> debugDraw;
#endif // _DEBUG
};

