#include "TutorialPlayer.h"
#include "Input.h"
#include "RenderTexture.h"
#include "SceneManager.h"
#include "TextureManager.h"
#include "SoundManager.h"


using namespace MathManager;
using namespace TYEngine;

void TutorialPlayer::Initialize(Player* player)
{
	// 引数で受け取ってメンバ変数として記録
	player_ = player;
	lockOn_ = player_->GetLockOn();
	inGameUI_ = player_->GetInGameUI();

	// オブジェクトの初期化
	object3d_ = player_->GetObject3d();
	object3d_->SetIsRailCamera(true);
	transform_ = object3d_->GetTransform();
	transform_.translate = object3d_->GetWorldTranslate();
	transform_.rotate = { 0.0f,0.0f,0.0f,1.0f };
	transform_.translate = Vector3Add(transform_.translate, playerOffset_);
	player_->SetTransform(transform_);

	// テクスチャデータを読み込む
	TextureManager::GetInstance()->LoadTexture("resources/UI/tutorial/gage.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/tutorial/ok.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/tutorial/return.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/tutorial/returnPad.png");

	// ゲージUIを初期化
	gage_ = std::make_unique<Sprite>();
	gage_->Initialize("resources/UI/tutorial/gage.png");
	gage_->SetPosition(Vector2{ 500.0f,450.0f });
	size_ = gage_->GetSize();

	// ガイドUIを初期化
	for (size_t i = 0; i < 6; i++)
	{
		std::string filePath = "resources/UI/tutorial/guide" + std::to_string(i) + ".png";
		TextureManager::GetInstance()->LoadTexture(filePath);
		auto guideSprite = std::make_unique<Sprite>();
		guideSprite->Initialize(filePath);
		guide_.push_back(std::move(guideSprite));
	}

	// OKUIを初期化
	ok_ = std::make_unique<Sprite>();
	ok_->Initialize("resources/UI/tutorial/ok.png");
	ok_->SetPosition(Vector2{ 550.0f,300.0f });
	ok_->SetAlpha(alpha_);

	// チュートリアル終了UIを初期化
	return_ = std::make_unique<Sprite>();
	return_->Initialize("resources/UI/tutorial/return.png");
	return_->SetPosition(Vector2{ 60.0f,320.0f });
	returnPad_ = std::make_unique<Sprite>();
	returnPad_->Initialize("resources/UI/tutorial/returnPad.png");
	returnPad_->SetPosition(Vector2{ 60.0f,320.0f });

	// UIの位置を設定
	inGameUI_->SetMoveSpritePos(Vector2{ 500.0f,450.0f });
	inGameUI_->SetRollingSpritePos(Vector2{ 500.0f,500.0f });
	inGameUI_->SetShotSpritePos(Vector2{ 100.0f,500.0f });
}

void TutorialPlayer::Update()
{
	// チュートリアルの進行状況によって操作を制限する
	OperateLimit();

	// 3Dレティクルを更新
	player_->UpdateReticle();

	// ロックオンマークを更新
	lockOn_->Update();

	// アルファ値の更新
	if (alpha_ >= 0.0f)
	{
		alpha_ -= 0.02f;
	}

	// スプライトの更新
	inGameUI_->Update();
	gage_->Update();
	ok_->SetAlpha(alpha_);
	ok_->Update();
	return_->SetAlpha(alpha_);
	returnPad_->SetAlpha(alpha_);
	return_->Update();
	returnPad_->Update();

	if (state_ != kFadeout)
	{
		guide_[state_]->Update();
	}

	// エミッターの更新
	player_->EmitterUpdate();
}

void TutorialPlayer::Draw()
{
	// プレイヤーの描画
	player_->BattleDraw();

	// ロックオンマークの描画
	lockOn_->Draw();

	if (alpha_ > 0.0f)
	{
		if (state_ != kFree)
		{
			ok_->Draw();
		}
		else
		{
			if (Input::GetInstance()->GetConnectController())
			{
				returnPad_->Draw();
			}
			else
			{
				return_->Draw();
			}
		}
	}

	if (state_ != kFree)
	{
		guide_[state_]->Draw();
	}

	// UIの描画
	switch (state_)
	{
	case kMove:
		inGameUI_->MoveUIDraw();
		gage_->Draw();
		break;

	case kRolling:
		inGameUI_->RollingUIDraw();
		gage_->Draw();
		break;

	case kShot:
		inGameUI_->ShotUIDraw();
		gage_->Draw();
		break;

	case kBeamPoint:
		inGameUI_->ShotUIDraw();
		inGameUI_->BeamUIDraw();
		break;

	case kBeam:
		inGameUI_->ShotUIDraw();
		inGameUI_->BeamUIDraw();
		break;

	case kFree:
		inGameUI_->Draw();
		break;
	}

}

void TutorialPlayer::Finalize()
{

}

void TutorialPlayer::OnCollision(const std::string& hitObjectType)
{

}

void TutorialPlayer::OperateLimit()
{
	switch (state_)
	{
	case kMove:
		// 移動のみできるようにする
		player_->Move();
		player_->TranslateUpdate();

		// 入力に応じてゲージを減らす
		if (Input::GetInstance()->TriggerKey(DIK_A) ||
			Input::GetInstance()->GetStickLeft() || Input::GetInstance()->TriggerGamePadButton(XINPUT_GAMEPAD_DPAD_LEFT) ||
			Input::GetInstance()->TriggerKey(DIK_D) ||
			Input::GetInstance()->GetStickRight() || Input::GetInstance()->TriggerGamePadButton(XINPUT_GAMEPAD_DPAD_RIGHT) ||
			Input::GetInstance()->TriggerKey(DIK_S) ||
			Input::GetInstance()->GetStickDown() || Input::GetInstance()->TriggerGamePadButton(XINPUT_GAMEPAD_DPAD_DOWN) ||
			Input::GetInstance()->TriggerKey(DIK_W) ||
			Input::GetInstance()->GetStickUp() || Input::GetInstance()->TriggerGamePadButton(XINPUT_GAMEPAD_DPAD_UP))
		{
			inputNum_ -= 1.0f;
			SetInputGageSize(inputNum_);
		}

		// ゲージが0になったら状態を変更
		if (inputNum_ <= 0.0f)
		{
			inputNum_ = 6.0f;
			SetInputGageSize(inputNum_);
			alpha_ = 1.0f;
			state_ = kRolling;
			SoundManager::GetInstance()->SoundPlay(SoundManager::kOk, false);
		}

		break;

	case kRolling:
		// 回避のみできるようにする
		if (player_->IsAvoid())
		{
			player_->Avoid();
		}
		else
		{
			player_->Rolling();
			player_->Move();
		}

		player_->TranslateUpdate();

		// 入力に応じてゲージを減らす
		if (Input::GetInstance()->TriggerKey(DIK_Q) || Input::GetInstance()->TriggerGamePadButton(XINPUT_GAMEPAD_LEFT_SHOULDER) ||
			Input::GetInstance()->TriggerKey(DIK_E) || Input::GetInstance()->TriggerGamePadButton(XINPUT_GAMEPAD_RIGHT_SHOULDER))
		{
			inputNum_ -= 1.0f;
			SetInputGageSize(inputNum_);
		}

		// ゲージが0になったら状態を変更
		if (inputNum_ <= 0.0f)
		{
			inputNum_ = 10.0f;
			SetInputGageSize(inputNum_);
			alpha_ = 1.0f;
			state_ = kShot;
			SoundManager::GetInstance()->SoundPlay(SoundManager::kOk, false);
		}

		break;

	case kShot:
		// 弾の発射のみできるようにする
		player_->Shot();
		player_->Move();
		player_->TranslateUpdate();

		// 入力に応じてゲージを減らす
		if (Input::GetInstance()->TriggerKey(DIK_SPACE) || Input::GetInstance()->TriggerGamePadButton(XINPUT_GAMEPAD_B) ||
			Input::GetInstance()->PushKey(DIK_SPACE) || Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_B))
		{
			inputNum_ -= 1.0f;
			SetInputGageSize(inputNum_);
		}

		// ゲージが0になったら状態を変更
		if (inputNum_ <= 0.0f)
		{
			inputNum_ = 10.0f;
			SetInputGageSize(inputNum_);
			alpha_ = 1.0f;
			state_ = kBeamPoint;
			SoundManager::GetInstance()->SoundPlay(SoundManager::kOk, false);
		}

		break;

	case kBeamPoint:
		// ビームポイントが貯まるまで待機
		player_->Shot();
		player_->Move();
		player_->TranslateUpdate();

		// ビームポイントが貯まったら状態を変更
		if (player_->CanFireBeam())
		{
			alpha_ = 1.0f;
			state_ = kBeam;
			SoundManager::GetInstance()->SoundPlay(SoundManager::kOk, false);
		}

		break;

	case kBeam:
		// ビームと弾の発射のみできるようにする
		player_->Attack();
		player_->TranslateUpdate();

		// ビームが発射されたら
		if (!player_->CanFireBeam())
		{
			alpha_ = 1.0f;
			state_ = kFree;
			// UIの位置を設定
			inGameUI_->SetMoveSpritePos(Vector2{ -30.0f,470.0f });
			inGameUI_->SetRollingSpritePos(Vector2{ 250.0f,620.0f });
			inGameUI_->SetShotSpritePos(Vector2{ 250.0f,620.0f });
			SoundManager::GetInstance()->SoundPlay(SoundManager::kOk, false);
		}

		break;

	case kFree:
		// プレイヤーの行動処理
		player_->Action();

		// スプライトの点滅処理
		if (alpha_ <= 0.0f)
		{
			alpha_ = 1.0f;
		}

		// キー入力があったらシーンを変更
		if (Input::GetInstance()->TriggerKey(DIK_R) || Input::GetInstance()->TriggerGamePadButton(XINPUT_GAMEPAD_Y))
		{
			// フェードアウトフラグを立てる
			RenderTexture::GetInstance()->SetIsFadeIn(false);
			state_ = kFadeout;
			alpha_ = 0.0f;
		}

		break;

	case kFadeout:
		// プレイヤーの行動処理
		player_->Action();

		if (RenderTexture::GetInstance()->GetRadiusData() <= 0.0f)
		{
			// シーンを切り替える
			SceneManager::GetInstance()->ChangeScene("SelectScene");
			return;
		}

		break;
	}
}

void TutorialPlayer::SetInputGageSize(float gage)
{
	// 入力上限に対する現在の入力の割合を算出
	float ratio = gage / kMaxInputGage;

	// HPバーに対する中身の比率を変更
	float x = size_.x * ratio;
	Vector2 size = { x,size_.y };
	gage_->SetSize(size);
}

