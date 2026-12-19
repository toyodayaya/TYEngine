#pragma once
#include "BaseEvent.h"
#include "EventManager.h"
#include "Object3d.h"
#include <string>
#include <memory>

#ifdef _DEBUG
#include "DebugDraw.h"
#endif // _DEBUG

class ClearSequenceStartEvent : public BaseEvent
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

	// setter
	void SetObjectFilePath(const std::string& filePath) { objectFilePath_ = filePath; }
	void SetCamera(TYEngine::Camera* camera) { this->camera_ = camera; }


private:
	// ステージのミニオブジェクト
	std::unique_ptr<TYEngine::Object3d> object3d_;
	// ミニオブジェクトのファイルパス
	std::string objectFilePath_;

	// カメラ
	TYEngine::Camera* camera_ = nullptr;


#ifdef _DEBUG
	std::unique_ptr<TYEngine::DebugDraw> debugDraw;
#endif // _DEBUG

};

