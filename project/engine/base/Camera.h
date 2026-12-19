#pragma once
#include "MathManager.h"
namespace TYEngine
{

	class Camera
	{
	public:
		// 更新
		void Update();

		// setter
		void SetRotate(const MathManager::Quaternion& rotate) { transform.rotate = rotate; }
		void SetTranslate(const MathManager::Vector3& translate) { transform.translate = translate; }
		void SetTransform(const MathManager::QuaternionTransform& transform) { this->transform = transform; }
		void SetFovY(float fovY) { this->fovY = fovY; }
		void SetAspectRatio(float aspectRatio) { this->aspectRatio = aspectRatio; }
		void SetNearClip(float nearClip) { this->nearClip = nearClip; }
		void SetFarClip(float farClip) { this->farClip = farClip; }
		void SetViewMatrix(const MathManager::Matrix4x4& viewMatrix) { this->viewMatrix = viewMatrix; }

		// getter
		const MathManager::Matrix4x4& GetWorldMatrix() const { return worldMatrix; }
		const MathManager::Matrix4x4& GetViewMatrix() const { return viewMatrix; }
		const MathManager::Matrix4x4& GetProjectionMatrix() const { return projectionMatrix; }
		const MathManager::Matrix4x4& GetViewProjectionMatrix() const { return viewProjectionMatrix; }
		const MathManager::Quaternion& GetRotate() const { return transform.rotate; }
		const MathManager::Vector3& GetTranslate() const { return transform.translate; }
		const MathManager::Vector3& GetScale() const { return transform.scale; }
		const MathManager::QuaternionTransform& GetTransform() const { return transform; }

		// デフォルトコンストラクタ
		Camera();

	private:
		MathManager::QuaternionTransform transform;
		MathManager::Matrix4x4 worldMatrix;
		MathManager::Matrix4x4 viewMatrix;

		// プロジェクション行列の関連データ
		MathManager::Matrix4x4 projectionMatrix;
		float fovY;
		float aspectRatio;
		float nearClip;
		float farClip;

		// 合成行列
		MathManager::Matrix4x4 viewProjectionMatrix;
	};

}