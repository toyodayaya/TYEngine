#pragma once
#include <memory>
#include <unordered_map>
#include "Audio.h"

class SoundManager
{
public:
	// コンストラクタに渡すための鍵
	class ConstructorKey
	{
	private:
		ConstructorKey() = default;
		friend class SoundManager;
	};

	// PassKeyを受け取るコンストラクタ
	explicit SoundManager(ConstructorKey) {}

	// シングルトンインスタンスの取得
	static SoundManager* GetInstance();

	// 初期化
	void Initialize();
	// 終了
	void Finalize();

	// サウンドデータを指定するID
	enum SoundID
	{
		kEnter,
		kSelect,
		kPlayerHit,
		kPlayerDead,
		kPlayerBullet,
		kBeam,
		kBeamPoint,
		kRolling,
		kSequence,
		kExplosion,
		kEnemyBullet,
		kEnemyHit,
		kEnemyDead,
		kRush,
		kLaser,
		kGas,
		kSpawn,
		kTitleBgm,
		kSelectBgm,
		kGameBgm,
		kGameoverBgm,
		kResultBgm,
		kOk
	};

	// サウンドを再生する関数
	void SoundPlay(SoundID soundId,bool isLoop);
	// サウンドを停止する関数
	void SoundStop(SoundID soundId);


private:
	// デストラクタ
	~SoundManager() = default;
	// コピーコンストラクタとコピー代入演算子を削除
	SoundManager(const SoundManager&) = delete;
	SoundManager& operator=(const SoundManager&) = delete;
	// インスタンス
	friend std::default_delete<SoundManager>;
	static std::unique_ptr<SoundManager> instance;

	// SEのサウンドデータ
	std::unordered_map<SoundID, TYEngine::Audio::SoundData> sounds_;
	
};

