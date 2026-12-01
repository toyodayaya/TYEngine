#include "InGameUI.h"
#include "Player.h"
#include "Input.h"
#include "TextureManager.h"
#include "CollisionManager.h"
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
	TextureManager::GetInstance()->LoadTexture("resources/UI/w.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/a.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/s.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/d.png");

	TextureManager::GetInstance()->LoadTexture("resources/UI/q.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/e.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/rolling.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/space.png");

	TextureManager::GetInstance()->LoadTexture("resources/UI/hp.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/hpbar.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/beamBar.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/enter.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/nakami.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/aButton.png");

	// UIスプライトの初期化
	for (size_t i = 0; i < 5; i++)
	{
		auto moveSprite = std::make_unique<Sprite>();
		moveSprite->SetPosition(Vector2{ -30.0f,470.0f });
		moveSprite_.push_back(std::move(moveSprite));
	}

	moveSprite_[0]->Initialize("resources/UI/w.png");
	moveSprite_[1]->Initialize("resources/UI/a.png");
	moveSprite_[2]->Initialize("resources/UI/s.png");
	moveSprite_[3]->Initialize("resources/UI/d.png");
	moveSprite_[4]->Initialize("resources/UI/move.png");

	for (size_t i = 0; i < 4; i++)
	{
		auto rollingSprite = std::make_unique<Sprite>();
		rollingSprite->SetPosition(Vector2{ 250.0f,620.0f });
		rollingSprite_.push_back(std::move(rollingSprite));
	}

	rollingSprite_[0]->Initialize("resources/UI/q.png");
	rollingSprite_[1]->Initialize("resources/UI/e.png");
	rollingSprite_[2]->Initialize("resources/UI/rolling.png");
	rollingSprite_[3]->Initialize("resources/UI/space.png");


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
	hpSprite_[0]->SetPosition(Vector2{ 950.0f,580.0f });
	hpSprite_[1]->Initialize("resources/UI/hpbar.png");
	hpSprite_[1]->SetPosition(Vector2{ 950.0f,630.0f });
	hpSprite_[2]->Initialize("resources/UI/nakami.png");
	hpSprite_[2]->SetPosition(Vector2{ 960.0f,630.0f });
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
	OperationUI();

	// 重なっているUIの不透明度を下げる
	OverlapUITransparent();

	for (const auto& moveSprite : moveSprite_)
	{
		moveSprite->Update();
	}

	for (const auto& rollingSprite : rollingSprite_)
	{
		rollingSprite->Update();
	}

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

void InGameUI::OperationUI()
{
	// キーが離されたらリセット
	if (Input::GetInstance()->ReleaseKey(DIK_W))
	{
		moveSprite_[0]->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
	}
	
	if (Input::GetInstance()->ReleaseKey(DIK_S))
	{
		moveSprite_[2]->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
	}

	if (Input::GetInstance()->ReleaseKey(DIK_A))
	{
		moveSprite_[1]->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
	}
	
	if (Input::GetInstance()->ReleaseKey(DIK_D))
	{
		moveSprite_[3]->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
	}

	if (Input::GetInstance()->ReleaseKey(DIK_Q))
	{
		rollingSprite_[0]->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
	}

	if (Input::GetInstance()->ReleaseKey(DIK_E))
	{
		rollingSprite_[1]->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
	}

	if (Input::GetInstance()->ReleaseKey(DIK_SPACE))
	{
		rollingSprite_[3]->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
	}

	// キー入力があったスプライトの色を変更
	if (Input::GetInstance()->TriggerKey(DIK_W))
	{
		moveSprite_[0]->SetColor(Vector4{ 0.0f,0.0f,1.0f,1.0f });
	}
	else if (Input::GetInstance()->TriggerKey(DIK_S))
	{
		moveSprite_[2]->SetColor(Vector4{ 0.0f,0.0f,1.0f,1.0f });
	}

	if (Input::GetInstance()->TriggerKey(DIK_A))
	{
		moveSprite_[1]->SetColor(Vector4{ 0.0f,0.0f,1.0f,1.0f });
	}
	else if (Input::GetInstance()->TriggerKey(DIK_D))
	{
		moveSprite_[3]->SetColor(Vector4{ 0.0f,0.0f,1.0f,1.0f });
	}

	if (Input::GetInstance()->TriggerKey(DIK_Q))
	{
		rollingSprite_[0]->SetColor(Vector4{ 0.0f,0.0f,1.0f,1.0f });
	}
	else if (Input::GetInstance()->TriggerKey(DIK_E))
	{
		rollingSprite_[1]->SetColor(Vector4{ 0.0f,0.0f,1.0f,1.0f });
	}

	if (Input::GetInstance()->TriggerKey(DIK_SPACE))
	{
		rollingSprite_[3]->SetColor(Vector4{ 0.0f,0.0f,1.0f,1.0f });
	}
}

void InGameUI::OverlapUITransparent()
{
	// プレイヤーの位置を算出
	Vector3 playerpos = Project(Vector3{ 0.0f,0.0f,0.0f }, 0.0f, 0.0f, 1280.0f, 720.0f, object3d_->GetWorldViewProjection());
	Vector2 pos = { playerpos.x,playerpos.y };
	Vector2 playerSize = { player_->GetTransform().scale.x,player_->GetTransform().scale.y };
	AABB playerAABB = CollisionManager::GetInstance()->MakeAABB2D(pos, playerSize);

	// UIとの当たり判定を取得
	for (const auto& moveSprite : moveSprite_)
	{
		AABB spriteAABB = CollisionManager::GetInstance()->MakeAABB2D(moveSprite->GetPosition(), moveSprite->GetSize());

		// プレイヤーとUIが重なっていたら
		if (CollisionManager::GetInstance()->IsCollision2D(playerAABB, spriteAABB))
		{
			// UIの不透明度を下げる
			moveSprite->SetAlpha(0.2f);
		}
		else
		{
			// 不透明度を戻す
			moveSprite->SetAlpha(1.0f);
		}
	}

	for (const auto& rollingSprite : rollingSprite_)
	{
		AABB spriteAABB = CollisionManager::GetInstance()->MakeAABB2D(rollingSprite->GetPosition(), rollingSprite->GetSize());

		// プレイヤーとUIが重なっていたら
		if (CollisionManager::GetInstance()->IsCollision2D(playerAABB, spriteAABB))
		{
			// UIの不透明度を下げる
			rollingSprite->SetAlpha(0.2f);
		}
		else
		{
			// 不透明度を戻す
			rollingSprite->SetAlpha(1.0f);
		}
	}

	// HPUIの更新
	for (const auto& hpSprite : hpSprite_)
	{
		AABB spriteAABB = CollisionManager::GetInstance()->MakeAABB2D(hpSprite->GetPosition(), hpSprite->GetSize());

		// プレイヤーとUIが重なっていたら
		if (CollisionManager::GetInstance()->IsCollision2D(playerAABB, spriteAABB))
		{
			// UIの不透明度を下げる
			hpSprite->SetAlpha(0.2f);
		}
		else
		{
			// 不透明度を戻す
			hpSprite->SetAlpha(1.0f);
		}
	}
}



void InGameUI::Draw()
{
	// 操作UIの描画
	for (const auto& moveSprite : moveSprite_)
	{
		moveSprite->Draw();
	}

	for (const auto& rollingSprite : rollingSprite_)
	{
		rollingSprite->Draw();
	}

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