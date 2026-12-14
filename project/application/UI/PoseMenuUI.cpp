#include "PoseMenuUI.h"
#include "TextureManager.h"
#include "RenderTexture.h"
#include "SceneManager.h"
#include "StageManager.h"
#include "Input.h"
#include "SoundManager.h"

std::unique_ptr<PoseMenuUI> PoseMenuUI::instance = nullptr;

PoseMenuUI* PoseMenuUI::GetInstance()
{
	if (instance == nullptr)
	{
		instance = std::make_unique<PoseMenuUI>(ConstructorKey());
	}

	return instance.get();
}

void PoseMenuUI::Initialize()
{
	// テクスチャデータを読み込む
	TextureManager::GetInstance()->LoadTexture("resources/UI/pose/close.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/pose/restart.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/pose/backGround.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/pose/poseMenu.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/pose/poseKey.png");

	// 各ステージボタンを初期化
	for (size_t i = 0; i < 4; i++)
	{
		auto sprite = std::make_unique<Sprite>();
		nextScene_.push_back(std::move(sprite));
	}

	nextScene_[0]->Initialize("resources/UI/pose/close.png");
	nextScene_[0]->SetPosition(Vector2{ 450.0f,150.0f });
	nextScene_[1]->Initialize("resources/UI/select/titleScene.png");
	nextScene_[1]->SetPosition(Vector2{ 450.0f,250.0f });
	nextScene_[2]->Initialize("resources/UI/select/selectScene.png");
	nextScene_[2]->SetPosition(Vector2{ 450.0f,350.0f });
	nextScene_[3]->Initialize("resources/UI/pose/restart.png");
	nextScene_[3]->SetPosition(Vector2{ 450.0f,450.0f });


	// カーソル画像を初期化
	cursor_ = std::make_unique<Sprite>();
	cursor_->Initialize("resources/UI/select/cursor.png");
	cursor_->SetPosition(Vector2{ 650.0f,300.0f });

	// 背景画像を初期化
	backGround_ = std::make_unique<Sprite>();
	backGround_->Initialize("resources/UI/pose/backGround.png");
	backGround_->SetAlpha(0.8f);

	pose_ = std::make_unique<Sprite>();
	pose_->Initialize("resources/UI/pose/poseMenu.png");
	pose_->SetPosition(Vector2{ 350.0f,0.0f });

}

void PoseMenuUI::Finalize()
{
	instance.reset();
}

void PoseMenuUI::Update()
{
	// スプライトを更新する
	pose_->Update();
	backGround_->Update();
	cursor_->Update();
	for (int i = 0; i < nextScene_.size(); i++)
	{
		nextScene_[i]->Update();
	}

	// カーソルを動かす処理
	MoveCursor();

	// シーン変更に関する処理
	SceneChange();
}

void PoseMenuUI::Draw()
{
	// スプライトを描画する
	backGround_->Draw();
	pose_->Draw();
	cursor_->Draw();
	for (int i = 0; i < nextScene_.size(); i++)
	{
		nextScene_[i]->Draw();
	}

}

void PoseMenuUI::MoveCursor()
{
	if (Input::GetInstance()->TriggerKey(DIK_W) || Input::GetInstance()->TriggerKey(DIK_UPARROW) ||
		Input::GetInstance()->TriggerGamePadButton(XINPUT_GAMEPAD_DPAD_UP))
	{
		cursorNum_--;

		if (cursorNum_ < 0)
		{
			cursorNum_ = 3;
		}

		// 音声再生
		SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kSelect, false);
	}
	else if (Input::GetInstance()->TriggerKey(DIK_S) || Input::GetInstance()->TriggerKey(DIK_DOWNARROW) ||
		Input::GetInstance()->TriggerGamePadButton(XINPUT_GAMEPAD_DPAD_DOWN))
	{
		cursorNum_++;

		if (cursorNum_ > 3)
		{
			cursorNum_ = 0;
		}

		// 音声再生
		SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kSelect, false);
	}

	Vector2 pos = nextScene_[cursorNum_]->GetPosition();
	pos.x -= 150.0f;
	cursor_->SetPosition(pos);
}

void PoseMenuUI::SceneChange()
{
	// フェードイン演出
	RenderTexture::GetInstance()->SceneChangeEffect();

	if (Input::GetInstance()->TriggerKey(DIK_ESCAPE))
	{
		// ポーズメニューを閉じる
		isOpenPoseMenu_ = false;
		// 音声再生
		SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kEnter, false);
		return;
	}

	if (RenderTexture::GetInstance()->GetRadiusData() <= 0.0f)
	{
		// シーンを切り替える
		if (cursorNum_ == 0)
		{
			// ポーズメニューを閉じる
			isOpenPoseMenu_ = false;
			return;
		}
		else if (cursorNum_ == 1)
		{
			// タイトルへ戻る
			SceneManager::GetInstance()->ChangeScene("TitleScene");
			isOpenPoseMenu_ = false;
			return;
		}
		else if (cursorNum_ == 2)
		{
			// セレクトシーンへ戻る
			SceneManager::GetInstance()->ChangeScene("SelectScene");
			isOpenPoseMenu_ = false;
			return;
		}
		else if (cursorNum_ == 3)
		{
			// ステージ名を設定
			nowStageNum_ = std::stoi(StageManager::GetInstance()->GetStageName());
			nowStageName_ = std::to_string(nowStageNum_);
			StageManager::GetInstance()->SetStageName(nowStageName_);
			nowStageName_ += ".json";
			// 現在のステージをリロード
			StageManager::GetInstance()->LoadJsonData("resources/stages/json", nowStageName_);

			SceneManager::GetInstance()->ChangeScene("GamePlayScene");
			isOpenPoseMenu_ = false;
			return;
		}
	}

	if (Input::GetInstance()->TriggerKey(DIK_SPACE) || Input::GetInstance()->TriggerGamePadButton(XINPUT_GAMEPAD_B))
	{
		// ポーズメニューを閉じようとしていたら
		if (cursorNum_ == 0)
		{
			// ポーズメニューを閉じる
			isOpenPoseMenu_ = false;
			// 音声再生
			SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kEnter, false);
			return;
		}
		else
		{
			// フェードアウトフラグを立てる
			RenderTexture::GetInstance()->SetIsFadeIn(false);
			// 音声再生
			SoundManager::GetInstance()->SoundPlay(SoundManager::SoundID::kEnter, false);
		}
	}
}