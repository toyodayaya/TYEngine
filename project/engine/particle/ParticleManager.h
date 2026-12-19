#pragma once
#include <d3d12.h>
#include <externals/DirectXTex/DirectXTex.h>
#include"externals/DirectXTex/d3dx12.h"
#include <wrl.h>
#include "DirectXBasis.h"
#include "SrvManager.h"
#include "MathManager.h"
#include <numbers>
#include "Camera.h"
#include <random>
namespace TYEngine
{

	class ParticleManager
	{
	public:
		enum MoveType
		{
			// 動きなし
			kNone,
			// 拡散
			kDiffusion,
			// 追従
			kFollow,
			// 拡縮
			kZoomInOut,
		};


	private:

		struct VertexData
		{
			MathManager::Vector4 position;
			MathManager::Vector2 texcoord;
			MathManager::Vector3 normal;
		};


		struct  Material
		{
			MathManager::Vector4 color;
			int32_t enableLighting;
			float padding[3];
			MathManager::Matrix4x4 uvTransform;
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

		struct Particle
		{
			MathManager::EulerTransform transform;
			MathManager::Vector3 velocity;
			MathManager::Vector4 color;
			float lifeTime;
			float currentTime;
			uint32_t id;
			MathManager::Vector3 targetPos;
		};

		struct ParticleForGPU
		{
			MathManager::Matrix4x4 WVP;
			MathManager::Matrix4x4 World;
			MathManager::Vector4 Color;
		};

	public:
		enum ShapeType
		{
			// 通常
			kNormal,
			// 斬撃
			kHitEffect,
			// 円
			kRing,
			// 円柱
			kCylinder,
		};

		struct EmitterSphere
		{
			MathManager::Vector3 translate;
			float pad0;
			MathManager::Vector3 scale;
			float pad1;
			MathManager::Vector3 velocity;
			float pad2;
			MathManager::Vector4 color;
			float lifeTime;
			float currentTime;
			uint32_t count;
			float frequency;
			float frequencyTime;
			MoveType type;
			uint32_t id;
			float radius;
		};


	private:

		struct ParticleCS
		{
			MathManager::Vector3 translate;
			MathManager::Vector3 scale;
			float lifeTime;
			MathManager::Vector3 velocity;
			float currentTime;
			MathManager::Vector4 color;
			uint32_t type;
			uint32_t id;
			MathManager::Vector3 targetPos;
		};

		struct BulletData
		{
			MathManager::Vector3 translate;
			uint32_t isAlive;
		};

		struct ParticleGroup
		{
			MaterialData materialData;
			Microsoft::WRL::ComPtr <ID3D12Resource> freeListIndexResource;
			uint32_t freeListIndexUavIndex;
			std::pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE> freeListIndexUavHandle;
			Microsoft::WRL::ComPtr <ID3D12Resource> freeListResource;
			uint32_t freeListUavIndex;
			std::pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE> freeListUavHandle;
			Microsoft::WRL::ComPtr <ID3D12Resource> particleResource;
			uint32_t particleUavIndex;
			std::pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE> particleUavHandle;
			std::pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE> particleSrvHandle;
			uint32_t particleSrvIndex;
			D3D12_VERTEX_BUFFER_VIEW vertexBufferView;
			ModelData modelData;
			Microsoft::WRL::ComPtr<ID3D12Resource> emitterResource;
			EmitterSphere* emitterSphere = nullptr;
			Microsoft::WRL::ComPtr <ID3D12Resource> bulletDataResource;
			Microsoft::WRL::ComPtr <ID3D12Resource> bulletDataUploadResource;
			uint32_t bulletDataUavIndex;
			std::pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE> bulletDataUavHandle;
			std::vector<BulletData> bulletData;
		};

		struct AccelerationField
		{
			MathManager::Vector3 acceleration;
			MathManager::AABB area;
		};

		struct PerView
		{
			MathManager::Matrix4x4 viewProjection;
			MathManager::Matrix4x4 billboardMatrix;
		};

		struct PerFrame
		{
			float time;
			float deltaTime;
		};


		enum BlendMode
		{
			// ブレンドなし
			kBlendModeNone,
			// 通常ブレンド
			kBlendModeNormal,
			// 加算
			kBlendModeAdd,
			// 減算
			kBlendModeSubstract,
			// 乗算
			kBlendModeMultiply,
			// スクリーン
			kBlendModeScreen,
			// 利用禁止
			kCountOfBlendMode
		};


	private:



		// ポインタ
		DirectXBasis* dxBasis_ = nullptr;
		SrvManager* srvManager_ = nullptr;
		Camera* camera = nullptr;

		// パーティクル
		Particle particle;

		// 座標
		MathManager::Vector3 randomTranslate;

		// モデルデータ
		ModelData modelData;
		ModelData modelDataRing;
		ModelData modelDataCylinder;

		// ルートシグネチャー
		Microsoft::WRL::ComPtr <ID3D12RootSignature> rootSignature;
		D3D12_ROOT_SIGNATURE_DESC descriptionRootSignature{};
		Microsoft::WRL::ComPtr <ID3D12RootSignature> computeRootSignature;
		// ComputePipelineState
		Microsoft::WRL::ComPtr<ID3D12PipelineState> computePipelineState;
		Microsoft::WRL::ComPtr<ID3D12PipelineState> computePipelineStateEmit;
		Microsoft::WRL::ComPtr<ID3D12PipelineState> computePipelineStateUpdate;
		// グラフィックスパイプラインステート
		Microsoft::WRL::ComPtr <ID3D12PipelineState> graphicPipelineState;
		D3D12_GRAPHICS_PIPELINE_STATE_DESC graphicPipelineStateDesc{};
		D3D12_BLEND_DESC blendDesc{};
		// RasterizerStateの設定
		D3D12_RASTERIZER_DESC rasterizerDesc{};
		// shader
		Microsoft::WRL::ComPtr <IDxcBlob> vertexShaderBlob;
		Microsoft::WRL::ComPtr <IDxcBlob> pixelShaderBlob;
		Microsoft::WRL::ComPtr <IDxcBlob> computeShaderBlob;
		// DepthStencilStateの設定
		D3D12_DEPTH_STENCIL_DESC depthStencilDesc{};


		// 頂点リソース
		Microsoft::WRL::ComPtr <ID3D12Resource> vertexResource;
		Microsoft::WRL::ComPtr <ID3D12Resource> vertexResourceRing;
		Microsoft::WRL::ComPtr <ID3D12Resource> vertexResourceCylinder;

		// バッファリソース内のデータを指すポインタ
		VertexData* vertexData = nullptr;
		VertexData* vertexDataRing = nullptr;
		VertexData* vertexDataCylinder = nullptr;

		// バッファビュー
		D3D12_VERTEX_BUFFER_VIEW vertexBufferView;
		D3D12_VERTEX_BUFFER_VIEW vertexBufferViewRing;
		D3D12_VERTEX_BUFFER_VIEW vertexBufferViewCylinder;

		// パーティクルグループコンテナ
		std::unordered_map<std::string, ParticleGroup> particleGroups;

		// SRV
		D3D12_SHADER_RESOURCE_VIEW_DESC instancingSrvDesc{};

		// 効果範囲
		AccelerationField accelerationField;

		// パーティクル最大数
		const uint32_t kMaxInstanceCount = 1024;

		// ビルボードのフラグ
		bool isBillboard = true;
		// ブレンドモード
		BlendMode blendMode_ = kBlendModeNormal;

		// perView
		Microsoft::WRL::ComPtr<ID3D12Resource> perViewResource;
		PerView* perView = nullptr;

		// PerFrame
		Microsoft::WRL::ComPtr<ID3D12Resource> perFrameResource;
		PerFrame* perFrame = nullptr;

		// VS転送用の変数
		std::list<Particle> particles;
		uint32_t srvIndex;
		Microsoft::WRL::ComPtr<ID3D12Resource> instancingResource;
		ParticleCS* particleData = nullptr;

		// BulletData
		static const uint32_t kMaxBullets = 128;

		// 各弾に割り当てるID
		uint32_t nextId_ = 0;
		// IDの最大値
		const uint32_t kMaxId = 64;

	public:
		// シングルトンインスタンスの取得
		static ParticleManager* GetInstance();
		// 終了
		void Finalize();
		// 初期化
		void Initialize(DirectXBasis* dxBasis, SrvManager* srvManager, Camera* camera);
		// 更新
		void Update();
		// 描画
		void Draw();

		// ルートシグネチャーの作成
		void CreateRootSignature();
		// グラフィックスパイプラインの生成
		void GenerateGraphicsPipeline();
		// 頂点データ作成
		void CreateVertexData();
		// Ringの頂点データ作成
		void CreateVertexDataRing();
		// Cylinderの頂点データ作成
		void CreateVertexDataCylinder();
		// ブレンドモード設定
		void BlendModeSetting();
		// ComputeShader用のパイプラインステートの生成
		void GenerateCSPipelineState();
		// ComputeShader用のルートシグネチャーの作成
		void CreateCSRootSignature();
		// 共通描画設定
		void DrawSettingCompute();

		// Particle用のリソースの生成
		void CreateParticleResource(ParticleGroup& group);
		// freeListIndex用のUAVの生成
		void CreateFreeListIndexUav(ParticleGroup& group);
		// freeList用のUAVの生成
		void CreateFreeListUav(ParticleGroup& group);
		// EmitterResourceの生成
		void CreateEmitterResource(ParticleGroup& group);

		// BulletDataの転送処理
		void UploadBulletData(ParticleGroup& group);

		// vertexBufferViewとモデルデータを設定
		void SetupParticleData(ShapeType type, ParticleGroup& group);
		// PerViewResourceの生成
		void CreatePerViewResource();
		// PerFrameResourceの生成
		void CreatePerFrameResource();
		// BulletDataResourceの生成
		void CreateBulletDataResource(ParticleGroup& group);
		// EmitterCSを起動する
		void LaunchEmitterCS(ParticleGroup& group);
		// UpdateCSを起動する
		void LaunchUpdateCS(ParticleGroup& group);
		// InitializeParticleCSを起動する
		void LaunchInitializeParticleCS(ParticleGroup& group);

		// パーティクルグループの生成
		void CreateParticleGroup(const std::string& name, const std::string& textureFilePath, ShapeType type);

		// パーティクルの発生
		void Emit(const std::string& name, const EmitterSphere& emitterSphere);

		// 効果範囲の当たり判定
		bool IsCollision(const MathManager::AABB& aabb, const MathManager::Vector3& point);

		//各パーティクルにIDを発行する
		uint32_t AllocateID();

		// getter
		DirectXBasis* GetDxBasis() const { return dxBasis_; }
		SrvManager* GetSrvManager() const { return srvManager_; }

		// setter
		void SetBulletTranslate(const MathManager::Vector3& translate, uint32_t id, const std::string& groupName);
		void SetBulletIsAlive(uint32_t isAlive, uint32_t id, const std::string& groupName);

		// コンストラクタに渡すための鍵
		class ConstructorKey
		{
		private:
			ConstructorKey() = default;
			friend class ParticleManager;
		};

		// PassKeyを受け取るコンストラクタ
		explicit ParticleManager(ConstructorKey) {}

	private:
		// デストラクタ
		~ParticleManager() = default;
		// コピーコンストラクタとコピー代入演算子を削除
		ParticleManager(ParticleManager&) = delete;
		ParticleManager& operator=(ParticleManager&) = delete;
		// インスタンス
		friend std::default_delete<ParticleManager>;
		static std::unique_ptr<ParticleManager> instance;

	};

}