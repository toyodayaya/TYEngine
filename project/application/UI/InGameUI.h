#pragma once
#include <memory>
#include "Sprite.h"
#include "Object3d.h"

class Player;

class InGameUI
{
public:
	// 初期化
	void Initialize(Player* player);

	// 更新
	void Update();

	// キーボード用のUIの更新処理
	void KeyboardUIUpdate(const AABB& aabb);
	// ゲームパッド用のUIの更新処理
	void GamepadUIUpdate(const AABB& aabb);

	// ビームUIの処理
	void BeamUIUpdate(Vector2& pos);
	// HPUIの処理
	void HPUIUpdate(const AABB& aabb);

	// キーボード用の操作UIの反応処理
	void OperationKeyboard();
	// ゲームパッド用の操作UIの反応処理
	void OperationGamepad();

	// キーボード用のUI透過処理
	void OverlapKeyboardUI(const AABB& aabb);
	// ゲームパッド用のUI透過処理
	void OverlapGamepadUI(const AABB& aabb);

	// 描画
	void Draw();
	void MoveUIDraw();
	void RollingUIDraw();
	void ShotUIDraw();
	void BeamUIDraw();
	// キーボード用のUIの描画処理
	void KeyboardUIDraw();
	// ゲームパッド用のUIの描画処理
	void GamepadUIDraw();

	// setter
	void SetCanFireBeamPoint(int point) { canFireBeamPoint = point; }
	void SetMaxBeamPoint(int maxPoint) { maxBeamPoint = maxPoint; }
	void SetCurrentBeamPoint(int beamPoint) { currentBeamPoint_ = beamPoint; }
	void SetHpSize(float hp);
	void SetMoveSpritePos(const Vector2& pos);
	void SetRollingSpritePos(const Vector2& pos);
	void SetShotSpritePos(const Vector2& pos);

private:
	// UI
	std::vector<std::unique_ptr<Sprite>> moveSprite_;
	std::vector<std::unique_ptr<Sprite>> rollingSprite_;
	std::vector<std::unique_ptr<Sprite>> shotSprite_;
	std::vector<std::unique_ptr<Sprite>> movePadSprite_;
	std::vector<std::unique_ptr<Sprite>> rollingPadSprite_;
	std::vector<std::unique_ptr<Sprite>> shotPadSprite_;
	std::vector<std::unique_ptr<Sprite>> hpSprite_;
	std::unique_ptr<Sprite> beamKey_;
	std::unique_ptr<Sprite> beamPad_;
	std::unique_ptr<Sprite> beamBar_;
	std::vector<std::unique_ptr<Sprite>> beamSprite_;
	std::unique_ptr<Sprite> poseKey_;
	std::unique_ptr<Sprite> posePad_;

	// ビーム発射可能ポイント
	int canFireBeamPoint = 0;
	int maxBeamPoint = 0;
	int currentBeamPoint_ = 0;
	float maxHp_ = 0;
	float hp_ = 0;

	// 3dオブジェクト
	Object3d* object3d_;

	// プレイヤーのポインタ
	Player* player_;

	// スプライトサイズ
	Vector2 size;

	// スプライトを点滅させるタイマー
	int flashTimer_ = 60;

	// スプライトの初期座標
	Vector2 initPos_ = { 0.0f,500.0f };
};

