#include "SoundManager.h"
#include "Audio.h"

using namespace TYEngine;

std::unique_ptr<SoundManager> SoundManager::instance = nullptr;

SoundManager* SoundManager::GetInstance()
{
	if (instance == nullptr)
	{
		instance = std::make_unique<SoundManager>(ConstructorKey());
	}

	return instance.get();
}

void SoundManager::Initialize()
{
	// ゲーム内で使用するサウンドデータを読み込む
	sounds_[kSequence] = Audio::GetInstance()->SoundLoadFile("resources/sound/se/enemy/sequence.mp3");
	sounds_[kExplosion] = Audio::GetInstance()->SoundLoadFile("resources/sound/se/enemy/explosion.mp3");
	sounds_[kGas] = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/enemy/gas.mp3");
	sounds_[kLaser] = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/enemy/laser.mp3");
	sounds_[kEnemyHit] = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/enemy/hit.mp3");
	sounds_[kEnemyDead] = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/enemy/dead.mp3");
	sounds_[kRush] = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/enemy/rush.mp3");
	sounds_[kEnemyBullet] = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/enemy/bullet.mp3");
	sounds_[kSpawn] = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/enemy/spawn.mp3");
	sounds_[kPlayerBullet] = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/player/bullet.mp3");
	sounds_[kBeam] = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/player/beam.mp3");
	sounds_[kPlayerHit] = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/player/hit.mp3");
	sounds_[kPlayerDead] = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/player/dead.mp3");
	sounds_[kRolling] = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/player/rolling.mp3");
	sounds_[kBeamPoint] = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/player/beamPoint.mp3");

	sounds_[kEnter] = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/UI/enter.mp3");
	sounds_[kSelect] = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/UI/select.mp3");

	sounds_[kGameoverBgm] = Audio::GetInstance()->SoundLoadFile("resources/sound/BGM/gameover.mp3");
	sounds_[kGameBgm] = Audio::GetInstance()->SoundLoadFile("resources/sound/BGM/gameplay.mp3");
	sounds_[kResultBgm] = Audio::GetInstance()->SoundLoadFile("resources/sound/BGM/clear.mp3");
	sounds_[kSelectBgm] = Audio::GetInstance()->SoundLoadFile("resources/sound/BGM/select.mp3");
	sounds_[kTitleBgm] = Audio::GetInstance()->SoundLoadFile("resources/sound/BGM/title.mp3");

	sounds_[kOk] = Audio::GetInstance()->SoundLoadFile("resources/sound/SE/UI/ok.mp3");
}

void SoundManager::Finalize()
{
	// 再生中のすべてのボイスを停止
	Audio::GetInstance()->SoundStopAll();

	// 読み込んだサウンドデータを解放
	for (auto& [soundId, soundData] : sounds_)
	{
		Audio::GetInstance()->SoundUnload(&soundData);
	}
	sounds_.clear();

	// インスタンスを解放
	instance.release();
}

void SoundManager::SoundPlay(SoundID soundId, bool isLoop)
{
	// 指定のIDを持つサウンドデータを検索
	auto it = sounds_.find(soundId);

	// 見つからなければ中止
	if (it == sounds_.end())
	{
		return;
	}

	// 指定のサウンドデータを再生
	Audio::GetInstance()->SoundPlayWave(it->second, isLoop);
}

void SoundManager::SoundStop(SoundID soundId)
{
	// 指定のIDを持つサウンドデータを検索
	auto it = sounds_.find(soundId);

	// 見つからなければ中止
	if (it == sounds_.end())
	{
		return;
	}

	// 指定のサウンドデータを停止
	Audio::GetInstance()->SoundStopWave(it->second);

}
