#pragma once
#include <string>
#include <vector>
#include <wrl.h>
#include <d3d12.h>
#include "DirectXBasis.h"
#include "MathManager.h"
#include "Model.h"
#include "Camera.h"
#include <memory>

namespace TYEngine
{

	class Object3dCommon;

	struct TransformationMatrix
	{
		MathManager::Matrix4x4 WVP;
		MathManager::Matrix4x4 World;
		MathManager::Matrix4x4 WorldInverseTranspose;
	};

	struct DirectionalLight
	{
		MathManager::Vector4 color;
		MathManager::Vector3 direction;
		float intensity;
	};

	struct PointLight
	{
		MathManager::Vector4 color;
		MathManager::Vector3 position;
		float intensity;
		float radius;
		float decay;
		float padding[2];
	};

	struct SpotLight
	{
		MathManager::Vector4 color;
		MathManager::Vector3 position;
		float intensity;
		MathManager::Vector3 direction;
		float distance;
		float decay;
		float cosAngle;
		float cosFalloffStart;
		float padding[2];
	};

	struct CameraForGPU
	{
		MathManager::Vector3 worldPosition;
	};

	struct ToyTexture
	{
		float rimLightPower;
		float rimLightIntensity;
		float saturation;
		float contrast;
		float ambientStrength;
	};

	struct  Material
	{
		MathManager::Vector4 color;
		int32_t enableLighting;
		float padding[3];
		MathManager::Matrix4x4 uvTransform;
		float shininess;
		float environmentCoefficient;
		int32_t useEnvironmentMap;
	};

	class Object3d
	{
	public:
		// 初期化
		void Initialize();
		// 更新
		void Update();
		// 描画
		void Draw();

		// 座標変換行列データ作成
		void CreateTransformMatrixData3d();
		// 平行光源データ作成
		void CreateDirectionalLight();
		// 点光源データ作成
		void CreatePointLight();
		// スポットライトデータ作成
		void CreateSpotLight();
		// カメラデータの作成
		void CreateCameraResource();
		// おもちゃ風質感データ作成
		void CreateToyTexture();
		// マテリアルデータを作成
		void CreateMaterialData3d();

		// setter
		void SetModel(const std::string& filePath);
		void SetScale(const MathManager::Vector3& scale) { this->transform.scale = scale; }
		void SetRotate(const MathManager::Quaternion& rotate) { this->transform.rotate = rotate; }
		void SetTranslate(const MathManager::Vector3& translate) { this->transform.translate = translate; }
		void SetTransform(const MathManager::QuaternionTransform& transform) { this->transform = transform; }
		void SetCamera(Camera* camera) { this->camera = camera; }
		void SetEnvironmentMapTextureFilePath(const std::string& filePath) { environmentMapTextureFilePath = filePath; }
		void SetParent(Object3d* parent) { this->parent = parent; }
		void SetIsRailCamera(bool isRailCamera) { this->isRailCamera_ = isRailCamera; }
		void SetWorldMatrix(const MathManager::Matrix4x4& worldMatrix) { this->worldMatrix = worldMatrix; }
		void SetAlpha(float alpha) { materialData_->color.w = alpha; }
		void SetColor(const MathManager::Vector4& color) { materialData_->color = color; }

		// getter
		const MathManager::Vector3& GetScale() const { return transform.scale; }
		const MathManager::Quaternion& GetRotate() const { return transform.rotate; }
		const MathManager::Vector3& GetTranslate() const { return transform.translate; }
		const MathManager::QuaternionTransform& GetTransform() const { return transform; }
		Model* GetModel() const { return model; }
		Camera* GetCamera() const { return camera; }
		const MathManager::Matrix4x4& GetWorldViewProjection() const { return worldViewProjectionMatrix; }
		const MathManager::Matrix4x4& GetViewProjection() const { return viewProjectionMatrix; }
		MathManager::Vector3 GetWorldTranslate() {
			return {
worldMatrix.m[3][0],
worldMatrix.m[3][1],
worldMatrix.m[3][2]
			};
		}
		const MathManager::Matrix4x4& GetViewMatrix() const { return camera->GetViewMatrix(); }
		const bool& IsRailCamera() const { return isRailCamera_; }

	private:
		// ポインタ
		Object3dCommon* object3dManager = nullptr;
		DirectXBasis* dxBasis_;
		Model* model = nullptr;
		Camera* camera = nullptr;

		// WVP用のリソースを作る
		Microsoft::WRL::ComPtr <ID3D12Resource> transformationResource;
		// データを書き込む
		TransformationMatrix* transformationData = nullptr;
		// 平行光源リソース
		Microsoft::WRL::ComPtr <ID3D12Resource> directionalLightResource;
		// データを書き込む
		DirectionalLight* directionalLightData = nullptr;
		// 点光源リソース
		Microsoft::WRL::ComPtr <ID3D12Resource> pointLightResource;
		PointLight* pointLightData = nullptr;
		// スポットライトリソース
		Microsoft::WRL::ComPtr <ID3D12Resource> spotLightResource;
		SpotLight* spotLightData = nullptr;

		// カメラデータ
		Microsoft::WRL::ComPtr<ID3D12Resource> cameraResource;
		CameraForGPU* cameraData_ = nullptr;

		// おもちゃ風質感リソース
		Microsoft::WRL::ComPtr <ID3D12Resource> toyTextureResource;
		ToyTexture* toyTextureData = nullptr;

		// マテリアルリソース
		Microsoft::WRL::ComPtr <ID3D12Resource> materialResource_;
		Material* materialData_ = nullptr;

		MathManager::EulerTransform cameraTransform;
		MathManager::QuaternionTransform transform;

		// 親オブジェクト
		Object3d* parent;

		// 環境マップ用のテクスチャパス
		std::string environmentMapTextureFilePath;

		// 当たり判定用のAABB
		MathManager::AABB aabb_;

		// レールカメラかどうか判定するフラグ
		bool isRailCamera_;

		MathManager::Matrix4x4 worldViewProjectionMatrix;
		MathManager::Matrix4x4 viewProjectionMatrix;
		MathManager::Matrix4x4 worldMatrix;
	};

}