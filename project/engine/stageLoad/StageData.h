#pragma once
#include "MathManager.h"
#include "DirectXBasis.h"
#include "Object3d.h"
#include "PlayerStateFactory.h"
#include "Enemy.h"
#include "StandByEnemy.h"
#include "EnemyStateFactory.h"
#include "Bullet.h"
#include "ChangePostEffectEvent.h"
#include "ClearSequenceStartEvent.h"
#include "TitleCameraEvent.h"
#include "SelectSceneEvent.h"
#include "NotifyApproachEvent.h"
#include "RailCameraController.h"
#include <string>
#include <vector>
#include <externals/nlohmannJson/Json.hpp>
#include "GameObject.h"
#include "MathManager.h"

namespace TYEngine
{

	class StageManager;


	class StageData
	{
	public:

		// コライダーの生成データ
		struct ColliderSpawnData
		{
			MathManager::Vector3 center;
			MathManager::Vector3 size;
			int32_t hasCollier;
			std::string objectType;
			GameObject* parent;
		};

		// オブジェクトの生成データ
		struct ObjectData
		{
			MathManager::QuaternionTransform transform;
			std::string filePath;
			std::vector<ObjectData> children;
			ColliderSpawnData collider;
		};

		// プレイヤーの生成データ
		struct PlayerSpawnData
		{
			MathManager::QuaternionTransform transform;
			std::string filePath;
			std::string stateName;
			ColliderSpawnData collider;
			bool hasBullet;
		};

		// 敵の生成データ
		struct EnemySpawnData
		{
			MathManager::QuaternionTransform transform;
			std::string filePath;
			std::string stateName;
			ColliderSpawnData collider;
		};


		// イベントの生成データ
		struct EventSpawnData
		{
			MathManager::QuaternionTransform transform;
			std::string filePath;
			std::string eventName;
			std::string stageName;
			ColliderSpawnData collider;
		};

		// カメラデータ
		struct CameraData
		{
			MathManager::QuaternionTransform transform;
		};

		// 制御点データ
		struct RailPointData
		{
			MathManager::Vector3 translate;
		};

		// レベルデータ
		struct LevelData
		{
			std::vector<ObjectData> objects;
			std::vector<PlayerSpawnData> players;
			std::vector<EnemySpawnData> enemies;
			std::vector<EventSpawnData> events;
			std::vector<ColliderSpawnData> colliders;
			std::vector<RailPointData> railPoints;
			CameraData cameraData;
		};


	public:

		// 初期化
		void Initialize(const std::string& directoryPath, const std::string& filePath);

		// 更新
		void Update();

		// 描画
		void Draw();

		// 全ての当たり判定を走査
		void CheckAllCollision();

		// 終了
		void Finalize();

		// ステージをクリア
		void ClearStage();

		// Jsonファイル読み込み
		LevelData LoadJsonFile(const std::string& directoryPath, const std::string& fileName);

		// Jsonファイルからオブジェクトを配置する関数
		void CreateStage(const std::string& fileName);

		// トランスフォームデータ読み込むの関数
		MathManager::QuaternionTransform LoadTransform(nlohmann::json& transform);

		// オブジェクト読み込みの再帰関数
		ObjectData LoadObject(nlohmann::json& object);
		// オブジェクト生成の再帰関数
		void CreateObject(const ObjectData& objectData, Object3d* parent);
		// プレイヤー読み込みの関数
		PlayerSpawnData LoadPlayer(nlohmann::json& player);
		// プレイヤー生成の関数
		void CreatePlayer(const PlayerSpawnData& playerData);
		// 敵読み込みの関数
		EnemySpawnData LoadEnemy(nlohmann::json& enemy);
		// 敵生成の関数
		void CreateEnemy(const EnemySpawnData& enemyData);
		// コライダー読み込みの関数
		ColliderSpawnData LoadCollider(nlohmann::json& collider);
		// コライダー生成の関数
		void CreateCollider(const ColliderSpawnData& colliderData, GameObject* parent);
		// イベントデータ読み込みの関数
		EventSpawnData LoadEvent(nlohmann::json& event);
		// イベント生成の関数
		void CreateEvents(const EventSpawnData& eventData);
		// カメラデータ読み込みの関数
		CameraData LoadCameraData(nlohmann::json& camera);
		// カメラデータセットの関数
		void SetCameraData(CameraData& cameraData);
		// 制御点データ読み込みの関数
		RailPointData LoadRailPoint(nlohmann::json& railPoint);
		// 制御点データセットの関数
		void SetRailPoint(const std::vector<RailPointData>& railPointData);

	private:
		// jsonファイルのデータ
		LevelData levelData_;
		// オブジェクトデータ
		std::vector<std::unique_ptr<Object3d>> object3ds;
		// プレイヤーステートファクトリー
		std::unique_ptr <PlayerStateFactory> playerStateFactory;
		// プレイヤー実在フラグ
		bool isPlayerReality_;
		// 敵ステートファクトリー
		std::unique_ptr<EnemyStateFactory> enemyStateFactory;
		// コライダーデータ
		// 制御点データ
		std::vector<MathManager::Vector3> railPoints_;
		std::unique_ptr<RailCameraController> railCamera_;
		bool isLoop_ = false;
		// デフォルトカメラ
		Camera* camera_ = nullptr;
		// ポインタ
		StageManager* stageManager_ = nullptr;
	};

}