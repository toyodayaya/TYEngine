#pragma once
#include "Object3d.h"
#include <memory>
#include "GameObject.h"
#include "Bullet.h"
#include "LockOn.h"
#include "Camera.h"
#include "BasePlayerState.h"
#include "InGameUI.h"
#include "Audio.h"
#ifdef _DEBUG
#include "DebugDraw.h"
#include "DebugDrawCommon.h"
#endif // _DEBUG


class Player : public GameObject
{
public:
	// 初期化
	void Initialize(const QuaternionTransform& transform, const std::string& filePath, Camera* camera);
	// 更新
	void Update() override;
	// 描画
	void Draw() override;
	// 終了
	void Finalize() override;

	// 衝突応答
	void OnCollision(const std::string& hitObjectType) override;

	// プレイヤーステートを変更する
	void ChangePlayerState(std::unique_ptr<BasePlayerState> nextState);

	// トランスフォーム初期化処理
	void InitTransform(QuaternionTransform& transform, Vector3& startPos, Quaternion& startAngle);
	// 線形補間処理
	void LinearInterpolation(QuaternionTransform& transform, Vector3& startPos, Quaternion& startAngle,
		Vector3& targetPos, Quaternion& targetAngle, const std::string& stateName,float& t);

	// setter
	void SetCamera(Camera* camera) { this->camera_ = camera; }
	void SetWorldMatrix(const Matrix4x4& matrix) { worldMatrix = matrix; }
	void SetHP(float hp);
	void SetIsHit(bool isHit) { isHit_ = isHit; }

	// getter
	Object3d* GetObject3d() { return object3d_.get(); }
	Object3d* GetReticle() { return reticle_.get(); }
	Camera* GetCamera() { return camera_; }
	BasePlayerState* GetPlayerState() { return state_.get(); }
	InGameUI* GetInGameUI() { return inGameUI_.get(); }
	LockOn* GetLockOn() { return lockOn_.get(); }
	const float GetMaxHP() const { return kMaxHp; }
	float GetHP() { return hp_; }
	const Audio::SoundData& GetBulletSE() const { return bulletSE_; }
	const Audio::SoundData& GetBeamSE() const { return beamSE_; }
	const Audio::SoundData& GetRollingSE() const { return rollingSE_; }
	const Audio::SoundData& GetBeamPointSE() const { return beamPointSE_; }


private:

	// ファイル名
	std::string filePath_ = "cube.obj";

	// HP
	const float kMaxHp = 10.0f;
	float hp_ = 10.0f;

	// カメラ
	Camera* camera_ = nullptr;

	// 3dオブジェクト
	std::unique_ptr<Object3d> object3d_;

	// プレイヤーの状態
	std::unique_ptr<BasePlayerState> state_;

	// UI
	std::unique_ptr<InGameUI> inGameUI_;

	// 3Dレティクルオブジェクト
	std::unique_ptr<Object3d> reticle_;
	// 3Dレティクルのワールドトランスフォーム
	QuaternionTransform reticleTransform_;
	// 自機から3Dレティクルへのオフセット
	Vector3 reticleOffset_ = { 0.0f,0.0f,10.0f };

	// ロックオンのポインタ
	std::unique_ptr<LockOn> lockOn_;

	// サウンドデータ
	Audio::SoundData bulletSE_;
	Audio::SoundData beamSE_;
	Audio::SoundData hitSE_;
	Audio::SoundData deadSE_;
	Audio::SoundData rollingSE_;
	Audio::SoundData beamPointSE_;

	
#ifdef _DEBUG
	std::unique_ptr<DebugDraw> debugDraw;
#endif // _DEBUG

};
