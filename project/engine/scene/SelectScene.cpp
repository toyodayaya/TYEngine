#include "SelectScene.h"
#include "SceneManager.h"
#include "Input.h"
#include "ImguiManager.h"
#include "RenderTexture.h"
#include "TextureManager.h"
#include "StageManager.h"
#include "ModelManager.h"
#include "SoundManager.h"

using namespace MathManager;
using namespace TYEngine;

namespace TYEngine
{
	void SelectScene::Initialize()
	{
		// ポストエフェクトを指定
		RenderTexture::GetInstance()->SetPostEffect(RenderTexture::PostEffect::kDoubleVignetting);
		RenderTexture::GetInstance()->SetMaxRadius(kMaxRadius_);
		RenderTexture::GetInstance()->SetIsFadeIn(true);

		// objファイルからモデルを読み込む
		ModelManager::GetInstance()->LoadModel("resources/player", "player.obj", Model::AnimationType::kNone);
		ModelManager::GetInstance()->LoadModel("resources/cube", "cube.obj", Model::AnimationType::kNone);

		// テクスチャデータを読み込む
		TextureManager::GetInstance()->LoadTexture("resources/sprite/select/rightCursor.png");
		TextureManager::GetInstance()->LoadTexture("resources/sprite/select/leftCursor.png");
		TextureManager::GetInstance()->LoadTexture("resources/sprite/select/rightPadCursor.png");
		TextureManager::GetInstance()->LoadTexture("resources/sprite/select/leftPadCursor.png");

		// カーソル画像を初期化
		rightCursor_ = std::make_unique<Sprite>();
		rightCursor_->Initialize("resources/sprite/select/rightCursor.png");
		rightCursor_->SetPosition(Vector2{ 1000.0f,300.0f });
		leftCursor_ = std::make_unique<Sprite>();
		leftCursor_->Initialize("resources/sprite/select/leftCursor.png");
		leftCursor_->SetPosition(Vector2{ 200.0f,280.0f });

		rightPadCursor_ = std::make_unique<Sprite>();
		rightPadCursor_->Initialize("resources/sprite/select/rightPadCursor.png");
		rightPadCursor_->SetPosition(Vector2{ 1000.0f,300.0f });
		leftPadCursor_ = std::make_unique<Sprite>();
		leftPadCursor_->Initialize("resources/sprite/select/leftPadCursor.png");
		leftPadCursor_->SetPosition(Vector2{ 200.0f,280.0f });

		// ステージを読み込む
		StageManager::GetInstance()->LoadJsonData("resources/stages/json", "select.json");
		// ステージを設定する
		stageData_ = StageManager::GetInstance()->FindJsonData("select.json");
		// ステージを作成する
		stageData_->CreateStage("select.json");

		// 音声再生
		SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kSelectBgm, true);
	}

	void SelectScene::Finalize()
	{
		// BGMを停止する
		SoundManager::GetInstance()->SoundStop(SoundManager::SoundID::kSelectBgm);

		// ステージデータをリセット
		stageData_->ClearStage();
		stageData_ = nullptr;

	}

	void SelectScene::Update()
	{
#ifdef USE_IMGUI

		// 開発用UIの処理
		ImGui::Begin("SelectScene");
		ImGui::End();

#endif // USE_IMGUI

		// ステージを更新
		stageData_->Update();

		// 全ての当たり判定を走査
		stageData_->CheckAllCollision();

		// UIを更新する
		if (Input::GetInstance()->GetConnectController())
		{
			GamepadUpdate();
		}
		else
		{
			KeyboardUpdate();
		}


		// フェードイン演出
		RenderTexture::GetInstance()->SceneChangeEffect();
	}

	void SelectScene::KeyboardUpdate()
	{
		// キーが離されたらリセット
		if (Input::GetInstance()->ReleaseKey(DIK_A))
		{
			leftCursor_->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
		}
		else if (Input::GetInstance()->ReleaseKey(DIK_D))
		{
			rightCursor_->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
		}

		// キー入力があった方向のスプライトの色を変える
		if (Input::GetInstance()->TriggerKey(DIK_A))
		{
			leftCursor_->SetColor(Vector4{ 1.0f,0.0f,0.0f,1.0f });
			// 音声再生
			SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kSelect, false);
		}
		else if (Input::GetInstance()->TriggerKey(DIK_D))
		{
			rightCursor_->SetColor(Vector4{ 1.0f,0.0f,0.0f,1.0f });
			// 音声再生
			SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kSelect, false);
		}

		// スプライトを更新する
		rightCursor_->Update();
		leftCursor_->Update();
	}

	void SelectScene::GamepadUpdate()
	{

		// キーが離されたらリセット
		if (Input::GetInstance()->GetLStickValue().x == 0.0f || Input::GetInstance()->GetRStickValue().x == 0.0f ||
			Input::GetInstance()->ReleaseGamePadButton(XINPUT_GAMEPAD_DPAD_LEFT))
		{
			leftPadCursor_->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
		}

		// 入力がなかったらリセット
		if (Input::GetInstance()->GetLStickValue().x == 0.0f || Input::GetInstance()->GetRStickValue().x == 0.0f ||
			Input::GetInstance()->ReleaseGamePadButton(XINPUT_GAMEPAD_DPAD_RIGHT))
		{
			rightPadCursor_->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
		}

		// キー入力があった方向のスプライトの色を変える
		if (Input::GetInstance()->GetStickLeft() || Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_DPAD_LEFT))
		{
			leftPadCursor_->SetColor(Vector4{ 1.0f,0.0f,0.0f,1.0f });
		}
		else if (Input::GetInstance()->GetStickRight() || Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_DPAD_RIGHT))
		{
			rightPadCursor_->SetColor(Vector4{ 1.0f,0.0f,0.0f,1.0f });
		}

		if (Input::GetInstance()->TriggerGamePadButton(XINPUT_GAMEPAD_DPAD_LEFT) || Input::GetInstance()->TriggerGamePadButton(XINPUT_GAMEPAD_DPAD_RIGHT))
		{
			// 音声再生
			SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kSelect, false);
		}

		// スプライトを更新する
		rightPadCursor_->Update();
		leftPadCursor_->Update();
	}

	void SelectScene::Draw()
	{
		// ステージを描画
		stageData_->Draw();

		// スプライトを描画する
		if (Input::GetInstance()->GetConnectController())
		{
			rightPadCursor_->Draw();
			leftPadCursor_->Draw();
		}
		else
		{
			rightCursor_->Draw();
			leftCursor_->Draw();
		}

	}

}