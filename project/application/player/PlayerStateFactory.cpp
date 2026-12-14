#include "PlayerStateFactory.h"
#include "NormalPlayer.h"
#include "StandByPlayer.h"
#include "StartSequencePlayer.h"
#include "DeadPlayer.h"
#include "SelectScenePlayer.h"
#include "SelectStartPlayer.h"
#include "ClearStartPlayer.h"
#include "ClearPlayer.h"
#include "ClearSequencePlayer.h"
#include "TutorialPlayer.h"

std::unique_ptr<BasePlayerState> PlayerStateFactory::CreatePlayerState(const std::string& playerState)
{
    // 次のプレイヤーの状態を生成
	std::unique_ptr<BasePlayerState> nextPlayerState;

	if(playerState == "NormalPlayer")
	{
		nextPlayerState = std::make_unique<NormalPlayer>();
	}
	else if (playerState == "StandByPlayer")
	{
		nextPlayerState = std::make_unique<StandByPlayer>();
	}
	else if (playerState == "StartSequencePlayer")
	{
		nextPlayerState = std::make_unique<StartSequencePlayer>();
	}
	else if (playerState == "DeadPlayer")
	{
		nextPlayerState = std::make_unique<DeadPlayer>();
	}
	else if (playerState == "SelectScenePlayer")
	{
		nextPlayerState = std::make_unique<SelectScenePlayer>();
	}
	else if (playerState == "SelectStartPlayer")
	{
		nextPlayerState = std::make_unique<SelectStartPlayer>();
	}
	else if (playerState == "ClearStartPlayer")
	{
		nextPlayerState = std::make_unique<ClearStartPlayer>();
	}
	else if (playerState == "ClearPlayer")
	{
		nextPlayerState = std::make_unique<ClearPlayer>();
	}
	else if (playerState == "ClearSequencePlayer")
	{
		nextPlayerState = std::make_unique<ClearSequencePlayer>();
	}
	else if (playerState == "TutorialPlayer")
	{
		nextPlayerState = std::make_unique<TutorialPlayer>();
	}

	return nextPlayerState;
}
