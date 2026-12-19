#pragma once
#include <memory>
#include "StageData.h"
#include "MathManager.h"

class CollisionManager
{
public:
	
	// コンストラクタに渡すための鍵
	class ConstructorKey
	{
	private:
		ConstructorKey() = default;
		friend class CollisionManager;
	};

	// PassKeyを受け取るコンストラクタ
	explicit CollisionManager(ConstructorKey) {}

	
	
private:
	// デストラクタ
	~CollisionManager() = default;
	// コピーコンストラクタとコピー代入演算子を削除
	CollisionManager(const CollisionManager&) = delete;
	CollisionManager& operator=(const CollisionManager&) = delete;
	// インスタンス
	friend std::default_delete<CollisionManager>;
	static std::unique_ptr<CollisionManager> instance;

	// 全てのコライダーを記録する変数
	std::vector<TYEngine::StageData::ColliderSpawnData> colliders_;

public:
	// 当たり判定の関数
	bool IsCollision(const MathManager::AABB& aabb, const MathManager::AABB& aabbHit);
	// 矩形の当たり判定の関数
	bool IsCollision2D(const MathManager::AABB& aabb, const MathManager::AABB& aabbHit);
	// getter
	MathManager::AABB MakeAABB(const MathManager::Vector3& translate,const MathManager::Vector3& size);
	MathManager::AABB MakeAABB2D(const MathManager::Vector2& translate, const MathManager::Vector2& size);
	const std::vector<TYEngine::StageData::ColliderSpawnData>& GetColliders() const { return colliders_; }
	// setter
	void SetColliders(const TYEngine::StageData::ColliderSpawnData& collider) { colliders_.push_back(collider); }
	// インスタンス
	static CollisionManager* GetInstance();
	// 終了
	void Finalize();
	// 削除処理
	void RemoveCollider(GameObject* parent);
};

