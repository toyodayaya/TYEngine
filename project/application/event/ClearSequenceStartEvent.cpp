#include "ClearSequenceStartEvent.h"
#include "SceneManager.h"
#include "PlayerManager.h"
#include "ModelManager.h"
#include "RenderTexture.h"
#ifdef _DEBUG
#include "DebugDrawCommon.h"
#endif // _DEBUG

#include "MathManager.h"

using namespace TYEngine;
using namespace MathManager;

void ClearSequenceStartEvent::Initialize(const QuaternionTransform& transform)
{
	transform_ = transform;
	worldMatrix = MakeAffineMatrixQuat(transform_.scale, transform_.rotate, transform_.translate);

	// ステージのミニオブジェクトを読み込む
	ModelManager::GetInstance()->LoadModel("resources/goal", objectFilePath_, Model::AnimationType::kNone);
	// ステージのミニオブジェクトを初期化
	object3d_ = std::make_unique<TYEngine::Object3d>();
	object3d_->Initialize();
	object3d_->SetTransform(transform_);
	object3d_->SetModel(objectFilePath_);

#ifdef _DEBUG
	debugDraw = std::make_unique<DebugDraw>();
	debugDraw->Initialize("resources/human/white.png", DebugDraw::DrawState::kBox);
	debugDraw->SetBoxScale(transform.scale);
	debugDraw->SetBoxRotate(transform.rotate);
	debugDraw->SetBoxTranslate(transform.translate);
#endif // _DEBUG
}

void ClearSequenceStartEvent::Finalize()
{
#ifdef _DEBUG
	debugDraw.reset();
#endif // _DEBUG
}

void ClearSequenceStartEvent::Update()
{
	// 3Dオブジェクトの更新
	object3d_->Update();
	
#ifdef _DEBUG
	// デバッグ描画の更新処理
	debugDraw->UpdateBox();
#endif // _DEBUG
}

void ClearSequenceStartEvent::Draw()
{
	// モデルを描画
	object3d_->Draw();

#ifdef _DEBUG
	debugDraw->DrawBox();
#endif // _DEBUG
}

void ClearSequenceStartEvent::OnCollision(const std::string& hitObjectType)
{
	// 既に当たっていたらスキップ
	if (isHit_)
	{
		return;
	}

	// 当たったオブジェクトのタイプで分岐
	if (hitObjectType == "PlayerSpawn")
	{
		// プレイヤーが接触したら状態遷移
		PlayerManager::GetInstance()->ChangePlayerStateRequest("ClearSequencePlayer");
	}
}
