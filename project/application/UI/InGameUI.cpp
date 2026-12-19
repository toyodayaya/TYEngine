#include "InGameUI.h"
#include "Player.h"
#include "Input.h"
#include "TextureManager.h"
#include "CollisionManager.h"
#include "MathManager.h"
using namespace TYEngine;
using namespace MathManager;
void InGameUI::Initialize(Player* player)
{
	// 引数で受け取ってメンバ変数に記録
	player_ = player;
	object3d_ = player_->GetObject3d();
	maxHp_ = player_->GetMaxHP();
	hp_ = player_->GetHP();

	// テクスチャデータを読み込む
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/move.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/w.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/a.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/s.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/d.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/ring.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/stick.png");

	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/q.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/e.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/lb.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/rb.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/rolling.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/space.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/b.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/shot.png");

	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/hp.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/hpbar.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/beamBar.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/enter.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/nakami.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/aButton.png");

	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/poseKey.png");
	TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/posePad.png");

	// UIスプライトの初期化
	for (size_t i = 0; i < 5; i++)
	{
		auto moveSprite = std::make_unique<Sprite>();
		moveSprite->SetPosition(Vector2{ -30.0f,470.0f });
		moveSprite_.push_back(std::move(moveSprite));
	}

	moveSprite_[0]->Initialize("resources/UI/inGame/w.png");
	moveSprite_[1]->Initialize("resources/UI/inGame/a.png");
	moveSprite_[2]->Initialize("resources/UI/inGame/s.png");
	moveSprite_[3]->Initialize("resources/UI/inGame/d.png");
	moveSprite_[4]->Initialize("resources/UI/inGame/move.png");

	for (size_t i = 0; i < 2; i++)
	{
		auto movePadSprite = std::make_unique<Sprite>();
		movePadSprite->SetPosition(initPos_);
		movePadSprite_.push_back(std::move(movePadSprite));
	}

	movePadSprite_[0]->Initialize("resources/UI/inGame/ring.png");
	movePadSprite_[1]->Initialize("resources/UI/inGame/stick.png");

	for (size_t i = 0; i < 3; i++)
	{
		auto rollingSprite = std::make_unique<Sprite>();
		rollingSprite->SetPosition(Vector2{ 250.0f,620.0f });
		rollingSprite_.push_back(std::move(rollingSprite));

		auto rollingPadSprite = std::make_unique<Sprite>();
		rollingPadSprite->SetPosition(Vector2{ 250.0f,620.0f });
		rollingPadSprite_.push_back(std::move(rollingPadSprite));
	}

	rollingSprite_[0]->Initialize("resources/UI/inGame/q.png");
	rollingSprite_[1]->Initialize("resources/UI/inGame/e.png");
	rollingSprite_[2]->Initialize("resources/UI/inGame/rolling.png");

	rollingPadSprite_[0]->Initialize("resources/UI/inGame/lb.png");
	rollingPadSprite_[1]->Initialize("resources/UI/inGame/rb.png");
	rollingPadSprite_[2]->Initialize("resources/UI/inGame/rolling.png");

	for (size_t i = 0; i < 2; i++)
	{
		auto shotSprite = std::make_unique<Sprite>();
		shotSprite->SetPosition(Vector2{ 250.0f,620.0f });
		shotSprite_.push_back(std::move(shotSprite));

		auto shotPadSprite = std::make_unique<Sprite>();
		shotPadSprite->SetPosition(Vector2{ 250.0f,620.0f });
		shotPadSprite_.push_back(std::move(shotPadSprite));
	}

	shotSprite_[0]->Initialize("resources/UI/inGame/space.png");
	shotSprite_[1]->Initialize("resources/UI/inGame/shot.png");
	shotPadSprite_[0]->Initialize("resources/UI/inGame/b.png");
	shotSprite_[1]->Initialize("resources/UI/inGame/shot.png");

	for (size_t i = 0; i < 3; i++)
	{
		auto hpSprite = std::make_unique<Sprite>();
		hpSprite_.push_back(std::move(hpSprite));

		auto beamSprite = std::make_unique<Sprite>();
		TextureManager::GetInstance()->LoadTexture("resources/UI/inGame/" + std::to_string(i) + ".png");
		beamSprite->Initialize("resources/UI/inGame/" + std::to_string(i) + ".png");
		beamSprite->SetPosition(Vector2{ 0.0f,0.0f });
		beamSprite_.push_back(std::move(beamSprite));
	}

	hpSprite_[0]->Initialize("resources/UI/inGame/hp.png");
	hpSprite_[0]->SetPosition(Vector2{ 950.0f,580.0f });
	hpSprite_[1]->Initialize("resources/UI/inGame/hpbar.png");
	hpSprite_[1]->SetPosition(Vector2{ 950.0f,630.0f });
	hpSprite_[2]->Initialize("resources/UI/inGame/nakami.png");
	hpSprite_[2]->SetPosition(Vector2{ 960.0f,630.0f });
	hpSprite_[2]->SetAnchorPoint(Vector2{ 0.0f,0.0f });
	size = hpSprite_[2]->GetSize();

	// ビーム用スプライトを初期化
	beamKey_ = std::make_unique<Sprite>();
	beamKey_->Initialize("resources/UI/inGame/enter.png");
	beamBar_ = std::make_unique<Sprite>();
	beamBar_->Initialize("resources/UI/inGame/beamBar.png");
	beamPad_ = std::make_unique<Sprite>();
	beamPad_->Initialize("resources/UI/inGame/aButton.png");

	// ポーズメニューのUIを初期化
	poseKey_ = std::make_unique<Sprite>();
	poseKey_->Initialize("resources/UI/inGame/poseKey.png");
	posePad_ = std::make_unique<Sprite>();
	posePad_->Initialize("resources/UI/inGame/posePad.png");
}

void InGameUI::Update()
{
	// プレイヤーの位置を算出
	Vector3 playerpos = Project(Vector3{ 0.0f,0.0f,0.0f }, 0.0f, 0.0f, 1280.0f, 720.0f, object3d_->GetWorldViewProjection());
	Vector2 pos = Vector2{ playerpos.x,playerpos.y };
	Vector2 playerSize = { player_->GetTransform().scale.x,player_->GetTransform().scale.y };
	AABB playerAABB = CollisionManager::GetInstance()->MakeAABB2D(pos, playerSize);

	// ゲームパッドが接続されていたら
	if (Input::GetInstance()->GetConnectController())
	{
		// ゲームパッド用のUIを更新する
		GamepadUIUpdate(playerAABB);
	}
	else
	{
		// 接続されていなかったらキーボード用のUIを更新する
		KeyboardUIUpdate(playerAABB);
	}

	// HPUIの更新
	HPUIUpdate(playerAABB);

	// ポイントが貯まっていたら
	if (currentBeamPoint_ >= canFireBeamPoint)
	{
		// ビームのUIを更新する
		BeamUIUpdate(pos);
	}
}

void InGameUI::KeyboardUIUpdate(const AABB& aabb)
{
	// キーボード用の操作UIの反応処理
	OperationKeyboard();

	// キーボード用の操作UIの透過処理
	OverlapKeyboardUI(aabb);

	for (const auto& moveSprite : moveSprite_)
	{
		moveSprite->Update();
	}

	for (const auto& rollingSprite : rollingSprite_)
	{
		rollingSprite->Update();
	}

	for (const auto& shotSprite : shotSprite_)
	{
		shotSprite->Update();
	}

	poseKey_->Update();
}

void InGameUI::GamepadUIUpdate(const AABB& aabb)
{
	// キーボード用の操作UIの反応処理
	OperationGamepad();

	// キーボード用の操作UIの透過処理
	OverlapGamepadUI(aabb);

	for (const auto& moveSprite : movePadSprite_)
	{
		moveSprite->Update();
	}

	for (const auto& rollingSprite : rollingPadSprite_)
	{
		rollingSprite->Update();
	}

	for (const auto& shotSprite : shotPadSprite_)
	{
		shotSprite->Update();
	}

	posePad_->Update();
}

void InGameUI::BeamUIUpdate(Vector2& pos)
{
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

void InGameUI::HPUIUpdate(const AABB& aabb)
{
	// HPUIの透過処理
	for (const auto& hpSprite : hpSprite_)
	{
		AABB spriteAABB = CollisionManager::GetInstance()->MakeAABB2D(hpSprite->GetPosition(), hpSprite->GetSize());

		// プレイヤーとUIが重なっていたら
		if (CollisionManager::GetInstance()->IsCollision2D(aabb, spriteAABB))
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

	for (const auto& hpSprite : hpSprite_)
	{
		hpSprite->Update();
	}
}

void InGameUI::OperationKeyboard()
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
		shotSprite_[0]->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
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
		shotSprite_[0]->SetColor(Vector4{ 0.0f,0.0f,1.0f,1.0f });
	}
}

void InGameUI::OperationGamepad()
{
	// 入力がなかったらリセット
	if (Input::GetInstance()->GetLStickValue().x == 0.0f && Input::GetInstance()->GetLStickValue().y == 0.0f ||
		Input::GetInstance()->GetRStickValue().x == 0.0f && Input::GetInstance()->GetRStickValue().y == 0.0f ||
		Input::GetInstance()->ReleaseGamePadButton(XINPUT_GAMEPAD_DPAD_UP) || Input::GetInstance()->ReleaseGamePadButton(XINPUT_GAMEPAD_DPAD_DOWN) ||
		Input::GetInstance()->ReleaseGamePadButton(XINPUT_GAMEPAD_DPAD_LEFT) || Input::GetInstance()->ReleaseGamePadButton(XINPUT_GAMEPAD_DPAD_RIGHT))
	{
		movePadSprite_[1]->SetPosition(initPos_);
	}

	// ボタンが離されたらリセット
	if (Input::GetInstance()->ReleaseGamePadButton(XINPUT_GAMEPAD_LEFT_SHOULDER))
	{
		rollingPadSprite_[0]->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
	}

	if (Input::GetInstance()->ReleaseGamePadButton(XINPUT_GAMEPAD_RIGHT_SHOULDER))
	{
		rollingPadSprite_[1]->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
	}

	if (Input::GetInstance()->ReleaseGamePadButton(XINPUT_GAMEPAD_B))
	{
		shotPadSprite_[0]->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
	}

	Vector2 move = { 0.0f,0.0f };

	// スティックの入力方向に応じてスプライトを移動
	if (Input::GetInstance()->GetStickUp() || Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_DPAD_UP))
	{
		move.y = -20.0f;
	}
	else if (Input::GetInstance()->GetStickDown() || Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_DPAD_DOWN))
	{
		move.y = 20.0f;
	}

	if (Input::GetInstance()->GetStickLeft() || Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_DPAD_LEFT))
	{
		move.x = -20.0f;
	}
	else if (Input::GetInstance()->GetStickRight() || Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_DPAD_RIGHT))
	{
		move.x = 20.0f;
	}

	movePadSprite_[1]->SetPosition(Vector2{ initPos_.x + move.x,initPos_.y + move.y });

	// ボタンが入力されたらスプライトの色を変更
	if (Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_LEFT_SHOULDER))
	{
		rollingPadSprite_[0]->SetColor(Vector4{ 0.0f,0.0f,1.0f,1.0f });
	}
	else if (Input::GetInstance()->PushGamePadButton(XINPUT_GAMEPAD_RIGHT_SHOULDER))
	{
		rollingPadSprite_[1]->SetColor(Vector4{ 0.0f,0.0f,1.0f,1.0f });
	}

	if (Input::GetInstance()->TriggerGamePadButton(XINPUT_GAMEPAD_B))
	{
		shotPadSprite_[0]->SetColor(Vector4{ 0.0f,0.0f,1.0f,1.0f });
	}
}

void InGameUI::OverlapKeyboardUI(const AABB& aabb)
{
	// 移動UIとの当たり判定処理
	for (const auto& moveSprite : moveSprite_)
	{
		AABB spriteAABB = CollisionManager::GetInstance()->MakeAABB2D(moveSprite->GetPosition(), moveSprite->GetSize());

		// プレイヤーとUIが重なっていたら
		if (CollisionManager::GetInstance()->IsCollision2D(aabb, spriteAABB))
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

	// 回避UIとの当たり判定の処理
	for (const auto& rollingSprite : rollingSprite_)
	{
		AABB spriteAABB = CollisionManager::GetInstance()->MakeAABB2D(rollingSprite->GetPosition(), rollingSprite->GetSize());

		// プレイヤーとUIが重なっていたら
		if (CollisionManager::GetInstance()->IsCollision2D(aabb, spriteAABB))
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

	// ショットUIとの当たり判定の処理
	for (const auto& shotSprite : shotSprite_)
	{
		AABB spriteAABB = CollisionManager::GetInstance()->MakeAABB2D(shotSprite->GetPosition(), shotSprite->GetSize());

		// プレイヤーとUIが重なっていたら
		if (CollisionManager::GetInstance()->IsCollision2D(aabb, spriteAABB))
		{
			// UIの不透明度を下げる
			shotSprite->SetAlpha(0.2f);
		}
		else
		{
			// 不透明度を戻す
			shotSprite->SetAlpha(1.0f);
		}
	}

	// ポーズメニューUIとの当たり判定の処理
	AABB spriteAABB = CollisionManager::GetInstance()->MakeAABB2D(poseKey_->GetPosition(), poseKey_->GetSize());

	// プレイヤーとUIが重なっていたら
	if (CollisionManager::GetInstance()->IsCollision2D(aabb, spriteAABB))
	{
		// UIの不透明度を下げる
		poseKey_->SetAlpha(0.2f);
	}
	else
	{
		// 不透明度を戻す
		poseKey_->SetAlpha(1.0f);
	}
}

void InGameUI::OverlapGamepadUI(const AABB& aabb)
{
	// 移動UIとの当たり判定処理
	for (const auto& movePadSprite : movePadSprite_)
	{
		AABB spriteAABB = CollisionManager::GetInstance()->MakeAABB2D(movePadSprite->GetPosition(), movePadSprite->GetSize());

		// プレイヤーとUIが重なっていたら
		if (CollisionManager::GetInstance()->IsCollision2D(aabb, spriteAABB))
		{
			// UIの不透明度を下げる
			movePadSprite->SetAlpha(0.2f);
		}
		else
		{
			// 不透明度を戻す
			movePadSprite->SetAlpha(1.0f);
		}
	}

	// 回避UIとの当たり判定の処理
	for (const auto& rollingPadSprite : rollingPadSprite_)
	{
		AABB spriteAABB = CollisionManager::GetInstance()->MakeAABB2D(rollingPadSprite->GetPosition(), rollingPadSprite->GetSize());

		// プレイヤーとUIが重なっていたら
		if (CollisionManager::GetInstance()->IsCollision2D(aabb, spriteAABB))
		{
			// UIの不透明度を下げる
			rollingPadSprite->SetAlpha(0.2f);
		}
		else
		{
			// 不透明度を戻す
			rollingPadSprite->SetAlpha(1.0f);
		}
	}

	// ショットUIとの当たり判定の処理
	for (const auto& shotPadSprite : shotPadSprite_)
	{
		AABB spriteAABB = CollisionManager::GetInstance()->MakeAABB2D(shotPadSprite->GetPosition(), shotPadSprite->GetSize());

		// プレイヤーとUIが重なっていたら
		if (CollisionManager::GetInstance()->IsCollision2D(aabb, spriteAABB))
		{
			// UIの不透明度を下げる
			shotPadSprite->SetAlpha(0.2f);
		}
		else
		{
			// 不透明度を戻す
			shotPadSprite->SetAlpha(1.0f);
		}
	}

	// ポーズメニューUIとの当たり判定の処理
	AABB spriteAABB = CollisionManager::GetInstance()->MakeAABB2D(posePad_->GetPosition(), posePad_->GetSize());

	// プレイヤーとUIが重なっていたら
	if (CollisionManager::GetInstance()->IsCollision2D(aabb, spriteAABB))
	{
		// UIの不透明度を下げる
		posePad_->SetAlpha(0.2f);
	}
	else
	{
		// 不透明度を戻す
		posePad_->SetAlpha(1.0f);
	}
}



void InGameUI::Draw()
{
	// ゲームパッドが接続されていたら
	if (Input::GetInstance()->GetConnectController())
	{
		// ゲームパッド用のUIを描画する
		GamepadUIDraw();
	}
	else
	{
		// 接続されていなかったらキーボード用のUIを描画する
		KeyboardUIDraw();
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

void InGameUI::MoveUIDraw()
{
	// ゲームパッドが接続されていたら
	if (Input::GetInstance()->GetConnectController())
	{
		// ゲームパッド用のUIを描画する
		for (const auto& movePadSprite : movePadSprite_)
		{
			movePadSprite->Draw();
		}
	}
	else
	{
		// 接続されていなかったらキーボード用のUIを描画する
		for (const auto& moveSprite : moveSprite_)
		{
			moveSprite->Draw();
		}
	}
}

void InGameUI::RollingUIDraw()
{
	// ゲームパッドが接続されていたら
	if (Input::GetInstance()->GetConnectController())
	{
		for (size_t i = 0; i < 3; i++)
		{
			rollingPadSprite_[i]->Draw();
		}
	}
	else
	{
		for (size_t i = 0; i < 3; i++)
		{
			rollingSprite_[i]->Draw();
		}
	}
}

void InGameUI::ShotUIDraw()
{
	// ゲームパッドが接続されていたら
	if (Input::GetInstance()->GetConnectController())
	{
		for (size_t i = 0; i < 2; i++)
		{
			shotPadSprite_[i]->Draw();
		}
	}
	else
	{
		for (size_t i = 0; i < 2; i++)
		{
			shotSprite_[i]->Draw();
		}
	}
}

void InGameUI::BeamUIDraw()
{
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

void InGameUI::KeyboardUIDraw()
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

	for (const auto& shotSprite : shotSprite_)
	{
		shotSprite->Draw();
	}

	poseKey_->Draw();
}

void InGameUI::GamepadUIDraw()
{
	// 操作UIの描画
	for (const auto& movePadSprite : movePadSprite_)
	{
		movePadSprite->Draw();
	}

	for (const auto& rollingPadSprite : rollingPadSprite_)
	{
		rollingPadSprite->Draw();
	}

	for (const auto& shotSprite : shotPadSprite_)
	{
		shotSprite->Draw();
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

void InGameUI::SetMoveSpritePos(const Vector2& pos)
{
	for (const auto& movePadSprite : movePadSprite_)
	{
		movePadSprite->SetPosition(pos);
	}

	for (const auto& moveSprite : moveSprite_)
	{
		moveSprite->SetPosition(pos);
	}
}

void InGameUI::SetRollingSpritePos(const Vector2& pos)
{
	for (size_t i = 0; i < 3; i++)
	{
		rollingPadSprite_[i]->SetPosition(pos);
	}

	for (size_t i = 0; i < 3; i++)
	{
		rollingSprite_[i]->SetPosition(pos);
	}
}

void InGameUI::SetShotSpritePos(const Vector2& pos)
{
	for (size_t i = 0; i < 2; i++)
	{
		shotPadSprite_[i]->SetPosition(pos);
	}

	for (size_t i = 0; i < 2; i++)
	{
		shotSprite_[i]->SetPosition(pos);
	}
}
