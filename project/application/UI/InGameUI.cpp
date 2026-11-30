#include "InGameUI.h"
#include "Player.h"
#include "Input.h"
#include "TextureManager.h"
#include "MathManager.h"
using namespace MathManager;

void InGameUI::Initialize(Player* player)
{
	// 引数で受け取ってメンバ変数に記録
	player_ = player;
	object3d_ = player_->GetObject3d();
	maxHp_ = player_->GetMaxHP();
	hp_ = player_->GetHP();

	// テクスチャデータを読み込む
	TextureManager::GetInstance()->LoadTexture("resources/UI/move.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/hp.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/hpbar.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/beamBar.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/enter.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/nakami.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/aButton.png");

	// UIスプライトの初期化
	moveSprite_ = std::make_unique<Sprite>();
	moveSprite_->Initialize("resources/UI/move.png");
	moveSprite_->SetPosition(Vector2{ 30.0f,520.0f });

	for (size_t i = 0; i < 3; i++)
	{
		auto hpSprite = std::make_unique<Sprite>();
		hpSprite_.push_back(std::move(hpSprite));

		auto beamSprite = std::make_unique<Sprite>();
		TextureManager::GetInstance()->LoadTexture("resources/UI/" + std::to_string(i) + ".png");
		beamSprite->Initialize("resources/UI/" + std::to_string(i) + ".png");
		beamSprite->SetPosition(Vector2{ 0.0f,0.0f });
		beamSprite_.push_back(std::move(beamSprite));
	}

	hpSprite_[0]->Initialize("resources/UI/hp.png");
	hpSprite_[0]->SetPosition(Vector2{ 920.0f,580.0f });
	hpSprite_[1]->Initialize("resources/UI/hpbar.png");
	hpSprite_[1]->SetPosition(Vector2{ 920.0f,630.0f });
	hpSprite_[2]->Initialize("resources/UI/nakami.png");
	hpSprite_[2]->SetPosition(Vector2{ 930.0f,630.0f });
	hpSprite_[2]->SetAnchorPoint(Vector2{ 0.0f,0.0f });
	size = hpSprite_[2]->GetSize();

	// ビーム用スプライトを初期化
	beamKey_ = std::make_unique<Sprite>();
	beamKey_->Initialize("resources/UI/enter.png");
	beamBar_ = std::make_unique<Sprite>();
	beamBar_->Initialize("resources/UI/beamBar.png");
	beamPad_ = std::make_unique<Sprite>();
	beamPad_->Initialize("resources/UI/aButton.png");
}

void InGameUI::Update()
{
	// 操作UIの更新
	moveSprite_->Update();

	// HPUIの更新
	for (const auto& hpSprite : hpSprite_)
	{
		hpSprite->Update();
	}


	// ポイントが貯まっていたら
	if (currentBeamPoint_ >= canFireBeamPoint)
	{
		// ビームのUIを更新する
		BeamUI();
	}
}

void InGameUI::BeamUI()
{
	// プレイヤーの位置を算出
	Vector3 playerpos = Project(Vector3{ 0.0f,0.0f,0.0f }, 0.0f, 0.0f, 1280.0f, 720.0f, object3d_->GetWorldViewProjection());
	Vector2 pos = Vector2{ playerpos.x,playerpos.y };
	pos.x += 50.0f;
	pos.y -= 50.0f;
	beamKey_->SetPosition(pos);
	beamPad_->SetPosition(pos);
	beamBar_->SetPosition(pos);
	beamSprite_[(currentBeamPoint_ / 5) - 1]->SetPosition(pos);

	// スプライト点滅用のタイマーを更新
	flashTimer_--;

	if (flashTimer_ <= 0)
	{
		flashTimer_ = 60;
	}

	// スプライトを点滅させる
	if (flashTimer_ / 30 == 0)
	{
		beamKey_->SetColor(Vector4{ 0.0f,0.0f,1.0f,1.0f });
		beamPad_->SetColor(Vector4{ 0.0f,0.0f,1.0f,1.0f });
	}
	else
	{
		beamKey_->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
		beamPad_->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
	}


	beamPad_->Update();
	beamKey_->Update();
	beamBar_->Update();

	// ビームポイントのスプライトをランダムに色変え
	std::uniform_real_distribution<float> distColor(0.0f, 1.0f);
	beamSprite_[(currentBeamPoint_ / 5) - 1]->SetColor(Vector4{ distColor(randomEngine),distColor(randomEngine) ,distColor(randomEngine) ,1.0f });
	beamSprite_[(currentBeamPoint_ / 5) - 1]->Update();
}



void InGameUI::Draw()
{
	// 操作UIの描画
	moveSprite_->Draw();

	// HPUIの描画
	for (const auto& hpSprite : hpSprite_)
	{
		hpSprite->Draw();
	}

	// ポイントが貯まっていたら
	if (currentBeamPoint_ >= canFireBeamPoint)
	{
		if (Input::GetInstance()->GetConnectController())
		{
			beamPad_->Draw();
		}
		else
		{
			beamKey_->Draw();
		}

		beamBar_->Draw();
		beamSprite_[(currentBeamPoint_ / 5) - 1]->Draw();
	}
}

void InGameUI::SetHpSize(float hp)
{
	// HP上限に対する現在のHPの割合を算出
	float ratio = hp / maxHp_;

	// HPバーに対する中身の比率を変更
	size.x *= ratio;
	hpSprite_[2]->SetSize(size);
}