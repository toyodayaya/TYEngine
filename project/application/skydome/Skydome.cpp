#include "Skydome.h"
#include "ModelManager.h"
#include "Object3dCommon.h"

using namespace TYEngine;
using namespace MathManager;

void Skydome::Initialize(const QuaternionTransform& transform, const std::string& textureFilePath)
{
	// 3Dオブジェクトの生成と初期化
	object3d_ = std::make_unique<TYEngine::Object3d>();
	object3d_->Initialize();
	object3d_->SetModel(textureFilePath);
	object3d_->SetEnvironmentMapTextureFilePath("resources/human/white.png");
	object3d_->SetTransform(transform);
	transform_ = transform;
}

void Skydome::Update()
{
	// 更新処理
	object3d_->Update();
}

void Skydome::Draw()
{
	// 描画処理
	object3d_->Draw();
}
