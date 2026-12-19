#pragma once
#include <string>
#include <vector>
#include <wrl.h>
#include <d3d12.h>
#include "DirectXBasis.h"
#include "MathManager.h"
#include "Model.h"
#include "Camera.h"
namespace TYEngine
{
	class SkyboxCommon;

	class Skybox
	{
	private:

		struct MaterialData
		{
			std::string textureFilePath;
			uint32_t textureIndex = 0;
		};

		struct VertexDataSkybox
		{
			MathManager::Vector4 position;
		};

		struct  Material
		{
			MathManager::Vector4 color;
			int32_t enableLighting;
			float padding[3];
			MathManager::Matrix4x4 uvTransform;
			float shininess;
			float paddings[3];
		};

		struct ModelData
		{
			std::vector<VertexDataSkybox> vertices;
			MaterialData material;
		};

		struct TransformationMatrix
		{
			MathManager::Matrix4x4 WVP;
			MathManager::Matrix4x4 World;
			MathManager::Matrix4x4 WorldInverseTranspose;
		};

		struct CameraForGPU
		{
			MathManager::Vector3 worldPosition;
		};

	public:
		// 初期化
		void Initialize(const std::string& textureFilePath);

		// 頂点データ作成
		void CreateVertexData();

		// マテリアルデータ作成
		void CreateMaterialData();

		// 座標変換行列データ作成
		void CreateTransformMatrixData();

		// カメラデータの作成
		void CreateCameraResource();

		// 更新
		void Update();

		// 描画
		void Draw();

		// getter
		const MathManager::Vector2& GetPosition() const { return pos; }
		float GetRotation() const { return rotation; }
		const MathManager::Vector4& GetColor() const { return materialData->color; }
		const MathManager::Vector2& GetSize() const { return size; }
		const MathManager::Vector2& GetAnchorPoint() const { return anchorPoint; }
		bool GetFlipX() const { return isFlipX_; }
		bool GetFlipY() const { return isFlipY_; }
		const MathManager::Vector2& GetTextureLeftTop() const { return textureLeftTop; }
		const MathManager::Vector2& GetTextureSize() const { return textureSize; }
		// setter
		void SetPosition(const MathManager::Vector2& position) { this->pos = position; }
		void SetRotation(float rotation) { this->rotation = rotation; }
		void SetColor(const MathManager::Vector4& color) { materialData->color = color; }
		void SetSize(const MathManager::Vector2& size) { this->size = size; }
		void SetAnchorPoint(const MathManager::Vector2& anchorPoint) { this->anchorPoint = anchorPoint; }
		void SetFlipX(bool isFlipX) { this->isFlipX_ = isFlipX; }
		void SetFlipY(bool isFlipY) { this->isFlipY_ = isFlipY; }
		void SetTextureLeftTop(const MathManager::Vector2& leftTop) { this->textureLeftTop = leftTop; }
		void SetTextureSize(const MathManager::Vector2& textureSize) { this->textureSize = textureSize; }

	private:
		// ポインタ
		SkyboxCommon* skyboxManager_;
		DirectXBasis* dxBasis_;
		Camera* camera = nullptr;

		// Index用の頂点リソース
		Microsoft::WRL::ComPtr <ID3D12Resource> indexResource;

		// Sprite用の頂点リソース
		Microsoft::WRL::ComPtr <ID3D12Resource> vertexResource;

		// バッファリソース内のデータを指すポインタ
		VertexDataSkybox* vertexDataSkybox = nullptr;

		uint32_t* indexData = nullptr;

		// バッファビュー
		D3D12_VERTEX_BUFFER_VIEW vertexBufferView;
		D3D12_INDEX_BUFFER_VIEW indexBufferView;

		// モデルデータ
		ModelData modelData;

		// マテリアル用のリソースを作る
		Microsoft::WRL::ComPtr <ID3D12Resource> materialResource;
		// マテリアルにデータを書き込む
		Material* materialData = nullptr;

		// WVP用のリソースを作る
		Microsoft::WRL::ComPtr <ID3D12Resource> transformationResource;
		// データを書き込む
		TransformationMatrix* transformationData = nullptr;

		// カメラデータ
		Microsoft::WRL::ComPtr<ID3D12Resource> cameraResource;
		CameraForGPU* cameraData_ = nullptr;

		// 座標
		MathManager::Vector2 pos = { 0.0f,0.0f };
		// 回転
		float rotation = 0.0f;
		// サイズ
		MathManager::Vector2 size = { 640.0f,360.0f };
		// アンカーポイント
		MathManager::Vector2 anchorPoint = { 0.0f,0.0f };
		// 左右フリップ
		bool isFlipX_ = false;
		// 上下フリップ
		bool isFlipY_ = false;
		// テクスチャ左上座標
		MathManager::Vector2 textureLeftTop = { 0.0f,0.0f };
		// テクスチャ切り出しサイズ
		MathManager::Vector2 textureSize = { 100.0f,100.0f };

		// テクスチャ番号
		uint32_t textureIndex = 0;

		std::string filePath;

	private:
		// テクスチャサイズをイメージに合わせる
		void AdjustTextureSize();

	};

}