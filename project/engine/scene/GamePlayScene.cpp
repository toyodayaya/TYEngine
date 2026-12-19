#include "GamePlayScene.h"
#include "TextureManager.h"
#include "ModelManager.h"
#include "StageManager.h"
#include "StageData.h"
#include "ScoreManager.h"
#include "RenderTexture.h"
#include "ParticleManager.h"
#include "SoundManager.h"
#include "PoseMenuUI.h"
#include "Input.h"
#include "PlayerManager.h"

namespace TYEngine
{

	void GamePlayScene::Initialize()
	{
		// ポストエフェクトを指定
		RenderTexture::GetInstance()->SetMaxRadius(kMaxRadius_);
		RenderTexture::GetInstance()->SetIsFadeIn(true);

		// スコアをリセット
		ScoreManager::GetInstance()->ResetScore();

		// マネージャーからステージ名を取得
		stageName_ = StageManager::GetInstance()->GetStageName();
		// ステージを設定する
		stageData_ = StageManager::GetInstance()->FindJsonData(stageName_);
		// ステージを作成する
		stageData_->CreateStage(stageName_);

		// 音声再生
		SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kGameBgm, true);
	}

	void GamePlayScene::Finalize()
	{
		// BGMを停止する
		SoundManager::GetInstance()->SoundStop(SoundManager::SoundID::kGameBgm);

		// ステージデータをクリア
		stageData_->ClearStage();
		stageData_ = nullptr;


	}

	void GamePlayScene::Update()
	{
		// ポーズメニューが開かれていたら
		if (PoseMenuUI::GetInstance()->IsOpenPoseMenu())
		{
			// ポーズメニューのUIを更新する
			PoseMenuUI::GetInstance()->Update();
		}
		else
		{
			// プレイヤーがゲームプレイ中に限り
			if (PlayerManager::GetInstance()->GetPlayerState() == "NormalPlayer" ||
				PlayerManager::GetInstance()->GetPlayerState() == "TutorialPlayer")
			{
				// キー入力でポーズメニューを開く
				if (Input::GetInstance()->TriggerKey(DIK_ESCAPE))
				{
					PoseMenuUI::GetInstance()->SetIsOpenPoseMenu(true);
					// SE再生
					SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kEnter, false);
					// BGMを一時停止
					SoundManager::GetInstance()->SoundStop(SoundManager::SoundID::kGameBgm);
					return;
				}
			}

			// スコアUIを更新
			ScoreManager::GetInstance()->Update();

			// ステージを更新
			stageData_->Update();

			// 全ての当たり判定を走査
			stageData_->CheckAllCollision();

			// フェードイン演出
			RenderTexture::GetInstance()->SceneChangeEffect();

			// パーティクルの更新
			ParticleManager::GetInstance()->Update();
		}

	}

	void GamePlayScene::Draw()
	{
		// ステージを描画
		stageData_->Draw();

		// スコアUIを描画
		if (PlayerManager::GetInstance()->GetPlayerState() != "TutorialPlayer")
		{
			ScoreManager::GetInstance()->Draw();
		}

		// パーティクルの描画
		ParticleManager::GetInstance()->Draw();

		// ポーズメニューが開かれていたら
		if (PoseMenuUI::GetInstance()->IsOpenPoseMenu())
		{
			// ポーズメニューUIを描画
			PoseMenuUI::GetInstance()->Draw();
		}
	}

}