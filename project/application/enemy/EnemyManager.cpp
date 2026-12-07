#include "EnemyManager.h"
#include "CollisionManager.h"
#include <cassert>

std::unique_ptr<EnemyManager> EnemyManager::instance = nullptr;


EnemyManager* EnemyManager::GetInstance()
{
	if (instance == nullptr)
	{
		instance = std::make_unique<EnemyManager>(ConstructorKey());
	}
	return instance.get();
}

void EnemyManager::InitializeSE()
{
	
}

void EnemyManager::Update()
{
	// デスフラグが立った敵を削除
	enemies_.erase(std::remove_if(enemies_.begin(), enemies_.end(), []
	(const std::unique_ptr<BaseEnemy>& enemy)
		{
			if (enemy->IsDead())
			{
				CollisionManager::GetInstance()->RemoveCollider(enemy.get());
 				enemy->Finalize();
				return true;
			}

			return false;
		}
	),
		enemies_.end()
	);

	// 登録された敵を更新
	for (const std::unique_ptr<BaseEnemy>& enemy : enemies_)
	{
		// プレイヤーの離脱フラグが立ったら状態を変更
		if (enemy->IsDropout())
		{
			enemy->ChangeEnemyStateRequest("StandByEnemy");
			// 1度変更したらフラグを切る
			enemy->SetIsDropout(false);
		}

		enemy->Update();
	}
}

void EnemyManager::Draw()
{
	// 登録された敵を描画
	for (const std::unique_ptr<BaseEnemy>& enemy : enemies_)
	{
		enemy->Draw();
	}
}

void EnemyManager::Finalize()
{
	// 登録された敵を終了
	for (const std::unique_ptr<BaseEnemy>& enemy : enemies_)
	{
		enemy->Finalize();
	}
	enemies_.clear();


	// インスタンスを解放
	instance.reset();
}

uint32_t EnemyManager::AllocateID()
{
	particleId_++;

	if (particleId_ > kMaxId)
	{
		particleId_ = 0;
	}

	return particleId_;
}