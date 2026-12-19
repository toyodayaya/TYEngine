#include "SceneFactory.h"
#include "TitleScene.h"
#include "GamePlayScene.h"
#include "ResultScene.h"
#include "GameOverScene.h"
#include "SelectScene.h"

namespace TYEngine
{

	std::unique_ptr<BaseScene> SceneFactory::CreateScene(const std::string& sceneName)
	{
		// 次のシーンを生成
		std::unique_ptr<BaseScene> nextScene;

		if (sceneName == "TitleScene")
		{
			nextScene = std::make_unique<TitleScene>();
		}
		else if (sceneName == "GamePlayScene")
		{
			nextScene = std::make_unique<GamePlayScene>();
		}
		else if (sceneName == "ResultScene")
		{
			nextScene = std::make_unique<ResultScene>();
		}
		else if (sceneName == "GameOverScene")
		{
			nextScene = std::make_unique<GameOverScene>();
		}
		else if (sceneName == "SelectScene")
		{
			nextScene = std::make_unique<SelectScene>();
		}

		return nextScene;
	}

}