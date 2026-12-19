#pragma once
#include "Object3d.h"
#include "Sprite.h"
#include <memory>
#include "BasePlayerState.h"
#include "LockOn.h"
#include "Player.h"
#include "InGameUI.h"

class TutorialPlayer : public BasePlayerState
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

	// 操作制限
	void OperateLimit();

	// getter
	MathManager::Vector3 GetWorldTranslate() { return { worldMatrix.m[3][0], worldMatrix.m[3][1], worldMatrix.m[3][2] }; }
	// setter
	void SetInputGageSize(float gage);
	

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

	// チュートリアルの進行状況を管理する列挙型
	enum TutorialState
	{
		kMove,
		kRolling,
		kShot,
		kBeamPoint,
		kBeam,
		kFree,
		kFadeout
	};

	// 現在のチュートリアル進行状況
	TutorialState state_ = kMove;

	// 必要なキー入力回数の上限値
	float kMaxInputGage = 10.0f;
	// キー入力の回数
	float inputNum_ = 10.0f;

	// キー入力回数を表示するスプライト
	std::unique_ptr<TYEngine::Sprite> gage_;
	std::vector<std::unique_ptr<TYEngine::Sprite>> guide_;
	std::unique_ptr<TYEngine::Sprite> ok_;
	std::unique_ptr<TYEngine::Sprite> return_;
	std::unique_ptr<TYEngine::Sprite> returnPad_;

	// 画像サイズの初期値
	MathManager::Vector2 size_;

	// スプライトのアルファ値
	float alpha_ = 0.0f;
};