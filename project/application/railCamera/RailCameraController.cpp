#include "RailCameraController.h"
#include "PlayerManager.h"
#include "Input.h"
#include "Logger.h"
#ifdef _DEBUG
#include "DebugDrawCommon.h"
#endif // _DEBUG
#include "MathManager.h"
using namespace TYEngine;
using namespace MathManager;

void RailCameraController::Initialize(const QuaternionTransform& transform,bool isLoop)
{
	// 引数で受け取ってメンバ変数として記録
	transform_ = transform;
	t = 0.0f;
	nowPoint_ = transform_.translate;
	isLoop_ = isLoop;

	// ポイント数を記録
	currentRailPointNum_ = 0;

#ifdef _DEBUG
	// デバッグ描画を初期化
	debugLine_ = std::make_unique<DebugDraw>();
	debugLine_->Initialize("resources/human/white.png", DebugDraw::DrawState::kLine);

	// デバッグ描画の初期化
	for (uint32_t i = 0; i < railPoints_.size(); ++i)
	{
		std::unique_ptr<DebugDraw> debugDraw = std::make_unique<DebugDraw>();
		debugDraw->Initialize("resources/human/white.png", DebugDraw::DrawState::kSphere);
		debugDraw->SetScale(Vector3{ 0.01f,0.01f,0.01f });
		debugDraw->SetTranslate(railPoints_[i]);
		debugPoint_.push_back(std::move(debugDraw));
	}

	// 線分で描画する用の頂点リスト
	std::vector<Vector3> drawPoints;
	// 線分の数
	const size_t segmentCount = 100;
	// 線分の数+1の頂点座標を計算
	for (size_t i = 0; i < segmentCount + 1; i++)
	{
		float t = 1.0f / segmentCount * i;
		Vector3 pos = CatmullRomPosition(railPoints_, t,isLoop_);
		// 描画用の頂点リストに追加
		drawPoints.push_back(pos);
	}

	// 線を追加
	if (drawPoints.size() >= 2)
	{
		for (uint32_t i = 0; i < drawPoints.size() - 1; i++)
		{
			Vector3 start = { drawPoints[i].x,drawPoints[i].y,drawPoints[i].z };
			Vector3 end = { drawPoints[i + 1].x,drawPoints[i + 1].y,drawPoints[i + 1].z };
			debugLine_->AddLine(start, end);
		}
	}
#endif // _DEBUG
}

void RailCameraController::Update()
{
	if (PlayerManager::GetInstance()->GetPlayerState() == "NormalPlayer" || 
		PlayerManager::GetInstance()->GetPlayerState() == "TutorialPlayer")
	{
		// プレイヤーが移動中のみ処理する
		// カメラを自動で動かす
		AutoMove();
	}
	else if (PlayerManager::GetInstance()->GetPlayerState() == "SelectScenePlayer")
	{
		// 手動で動かす
		ManualMove();
	}

#ifdef _DEBUG
	// デバッグ描画の更新
	debugLine_->UpdateLine();

	for (auto& debugDraw : debugPoint_)
	{
		debugDraw->Update();
	}

#endif // _DEBUG
}

void RailCameraController::Draw()
{

#ifdef _DEBUG
	debugLine_->DrawLine();

	for (auto& debugDraw : debugPoint_)
	{
		debugDraw->Draw();
	}
#endif // _DEBUG
}

void RailCameraController::AutoMove()
{
	// カメラの座標を求める
	t += 0.0005f;

	// 1を超えたら
	if (t >= 1.0f)
	{
		// ループフラグがある場合のみリセット
		if (isLoop_)
		{
			t = 0.0f;
		}
	}

	Vector3 pos = CatmullRomPosition(railPoints_, t,isLoop_);
	transform_.translate = pos;

	// カメラの角度を求める
	float targetT = t + offset_;
	Vector3 target = CatmullRomPosition(railPoints_, targetT,isLoop_);
	Vector3 forward = Vector3Subtract(target, pos);
	forward = Normalize(forward);
	// Y軸周り角度
	float yaw = std::atan2(forward.x, forward.z);
	// Y軸周りの回転行列
	Matrix4x4 rotate = MakeRotateYMatrix(-yaw);
	Vector3 velocityZ = TransformNormal(forward, rotate);
	// X軸周り角度
	float pitch = std::atan2(-velocityZ.y, velocityZ.z);

	// YawのQuaternionを生成
	Quaternion yawQuaternion = MakeRotateAxisAngleQuaternion({ 0.0f, 1.0f, 0.0f }, yaw);

	// PitchのQuaternionを生成
	Quaternion pitchQuaternion = MakeRotateAxisAngleQuaternion({ 1.0f, 0.0f, 0.0f }, pitch);

	// Quaternionを合成
	transform_.rotate = QuaternionMultiply(yawQuaternion, pitchQuaternion);

	// カメラに反映
	camera_->SetTransform(transform_);
	camera_->Update();
}

void RailCameraController::ManualMove()
{
	// 移動フラグが立っていたら
	if (isMove_)
	{
		// カメラの座標を求める
		t += 0.01f;
		nowPoint_ = Lerp(prePoint_, nextPoint_, t);
		transform_.translate = nowPoint_;

		// 次の制御点に到達したら
		if (t >= 1.0f)
		{
			// 移動フラグを切る
			isMove_ = false;
			t = 0.0f;
		}

		// カメラに反映
		camera_->SetTranslate(transform_.translate);
		camera_->Update();
	}
	else
	{
		// キー入力があったら
		if (Input::GetInstance()->PushKey(DIK_D) || 
			Input::GetInstance()->GetStickRight() || Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_DPAD_RIGHT))
		{
			if (currentRailPointNum_ >= railPoints_.size() - 1)
			{
				// 番号が制御点の総数を超えたら無効
				return;
			}

			// 移動フラグを立てる
			isMove_ = true;

			// 次の制御点番号を加算
			currentRailPointNum_++;

			// 次の制御点を設定する
			prePoint_ = nowPoint_;
			nowPoint_ = transform_.translate;
			nextPoint_ = railPoints_[currentRailPointNum_];
		}
		else if (Input::GetInstance()->PushKey(DIK_A) || 
			Input::GetInstance()->GetStickLeft() || Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_DPAD_LEFT))
		{
			if (currentRailPointNum_ <= 0)
			{
				// 番号が制御点の総数を超えたら無効
				return;
			}

			// 移動フラグを立てる
			isMove_ = true;

			// 次の制御点番号を加算
			currentRailPointNum_--;

			// 次の制御点を設定する
			prePoint_ = nowPoint_;
			nowPoint_ = transform_.translate;
			nextPoint_ = railPoints_[currentRailPointNum_];
		}
	}
}
