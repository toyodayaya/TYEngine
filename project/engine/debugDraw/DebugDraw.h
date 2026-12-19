#pragma once
#include "MathManager.h"
#include <wrl.h>
#include <d3d12.h>
#include <string>
#include "Camera.h"
#define _USE_MATH_DEFINES
#include <math.h>
#include "SrvManager.h"
#include "GameObject.h"



namespace TYEngine
{
	class DebugDrawCommon;
	class DirectXBasis;
	class Object3d;

	class DebugDraw
	{
	private:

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

		struct VertexData
		{
			MathManager::Vector4 position;
			MathManager::Vector2 texcoord;
			MathManager::Vector3 normal;
		};

		struct MaterialData
		{
			std::string textureFilePath;
			uint32_t textureIndex = 0;
		};

		struct ModelData
		{
			std::vector<VertexData> vertices;
			MaterialData material;
		};

	public:

		enum DrawState
		{
			kSphere,
			kLine,
			kBox
		};


		// 初期化
		void Initialize(const std::string& textureFilePath, DrawState state);

		// 座標変換行列データ作成
		void CreateTransformMatrixData3d();
		// カメラデータの作成
		void CreateCameraResource();
		// 頂点データ作成
		void CreateVertexData();
		// 線の頂点データ作成
		void CreateVertexDataLine();
		// 箱の頂点データ作成
		void CreateVertexDataBox();

		// 更新
		void Update();
		void UpdateLine();
		void UpdateBox();

		// 描画
		void Draw();
		void DrawLine();
		void DrawBox();

		// 線を追加する関数
		void AddLine(const MathManager::Vector3& start, const MathManager::Vector3& end);
		// 線を削除する関数
		void ClearLine();

		// setter
		void SetModel(const std::string& filePath);
		void SetAnimationModel(const std::string& directoryPath, const std::string& filename);
		void SetScale(const MathManager::Vector3& scale) { this->transform.scale = scale; }
		void SetRotate(const MathManager::Quaternion& rotate) { this->transform.rotate = rotate; }
		void SetTranslate(const MathManager::Vector3& translate) { this->transform.translate = translate; }
		void SetLineScale(const MathManager::Vector3& scale) { this->transformLine.scale = scale; }
		void SetLineRotate(const MathManager::Quaternion& rotate) { this->transformLine.rotate = rotate; }
		void SetLineTranslate(const MathManager::Vector3& translate) { this->transformLine.translate = translate; }
		void SetBoxScale(const MathManager::Vector3& scale) { this->transformBox.scale = scale; }
		void SetBoxRotate(const MathManager::Quaternion& rotate) { this->transformBox.rotate = rotate; }
		void SetBoxTranslate(const MathManager::Vector3& translate) { this->transformBox.translate = translate; }
		void SetCamera(Camera* camera) { this->camera = camera; }
		void SetMatrix(const MathManager::Matrix4x4& matrix) { transformationData->World = matrix; }
		void SetParent(GameObject* parent) { this->parent = parent; }
		void SetIsRailCamera(bool isRailCamera) { this->isRailCamera_ = isRailCamera; }
		void SetWorldMatrix(const MathManager::Matrix4x4& worldMatrix) { this->worldMatrix = worldMatrix; }

		// getter
		const MathManager::Vector3& GetScale() const { return transform.scale; }
		const MathManager::Quaternion& GetRotate() const { return transform.rotate; }
		const MathManager::Vector3& GetTranslate() const { return transform.translate; }
		GameObject* GetParent() { return parent; }


	private:
		// ポインタ
		DebugDrawCommon* debugDraw_;
		DirectXBasis* dxBasis_;
		Camera* camera = nullptr;

		// WVP用のリソースを作る
		Microsoft::WRL::ComPtr <ID3D12Resource> transformationResource;
		Microsoft::WRL::ComPtr <ID3D12Resource> transformationResourceLine;
		Microsoft::WRL::ComPtr <ID3D12Resource> transformationResourceBox;
		// データを書き込む
		TransformationMatrix* transformationData = nullptr;
		TransformationMatrix* transformationDataLine = nullptr;
		TransformationMatrix* transformationDataBox = nullptr;

		// カメラデータ
		Microsoft::WRL::ComPtr<ID3D12Resource> cameraResource;
		CameraForGPU* cameraData_ = nullptr;

		// 頂点リソース
		Microsoft::WRL::ComPtr <ID3D12Resource> vertexResource;
		Microsoft::WRL::ComPtr <ID3D12Resource> vertexResourceLine;
		Microsoft::WRL::ComPtr <ID3D12Resource> vertexResourceBox;

		// Index用の頂点リソース
		Microsoft::WRL::ComPtr <ID3D12Resource> indexResource;

		// 頂点データ
		VertexData* vertexData = nullptr;
		VertexData* vertexDataLine = nullptr;
		VertexData* vertexDataBox = nullptr;
		uint32_t* indexData = nullptr;

		// バッファビュー
		D3D12_VERTEX_BUFFER_VIEW vertexBufferView;
		D3D12_VERTEX_BUFFER_VIEW vertexBufferViewLine;
		D3D12_VERTEX_BUFFER_VIEW vertexBufferViewBox;
		D3D12_INDEX_BUFFER_VIEW indexBufferView;

		// モデルデータ
		ModelData modelData;
		ModelData modelDataLine;
		ModelData modelDataBox;

		// 分割数
		const uint32_t kSubdivision = 16;
		// 経度分割1つ分の角度
		const float kLonEvery = (2.0f * float(M_PI)) / float(kSubdivision);
		// 緯度分割1つ分の角度
		const float kLatEvery = float(M_PI) / float(kSubdivision);

		// 線の最大描画本数
		static const uint32_t kMaxLineCount = 1000;
		// 線の最大頂点数
		static const uint32_t kMaxVertexLine = kMaxLineCount * 2;
		// 線の現在の本数
		uint32_t lineCount_ = 0;

		// テクスチャ番号
		uint32_t textureIndex = 0;

		// ファイルパス
		std::string filePath;

		// トランスフォーム
		MathManager::EulerTransform cameraTransform;
		MathManager::QuaternionTransform transform;
		MathManager::QuaternionTransform transformLine;
		MathManager::QuaternionTransform transformBox;

		// 親オブジェクト
		GameObject* parent;
		// レールカメラかどうか判定するフラグ
		bool isRailCamera_;

		// ワールド行列
		MathManager::Matrix4x4 worldMatrix;
		MathManager::Matrix4x4 worldViewProjectionMatrix;
	};

}