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

	// ビームUIの処理
	void BeamUI();
	// 操作UIの処理
	void OperationUI();
	// 重なっているUIを透過する処理
	void OverlapUITransparent();

	// 描画
	void Draw();

	// setter
	void SetCanFireBeamPoint(int point) { canFireBeamPoint = point; }
	void SetMaxBeamPoint(int maxPoint) { maxBeamPoint = maxPoint; }
	void SetCurrentBeamPoint(int beamPoint) { currentBeamPoint_ = beamPoint; }
	void SetHpSize(float hp);

private:
	// UI
	std::vector<std::unique_ptr<Sprite>> moveSprite_;
	std::vector<std::unique_ptr<Sprite>> rollingSprite_;
	std::vector<std::unique_ptr<Sprite>> hpSprite_;
	std::unique_ptr<Sprite> beamKey_;
	std::unique_ptr<Sprite> beamPad_;
	std::unique_ptr<Sprite> beamBar_;
	std::vector<std::unique_ptr<Sprite>> beamSprite_;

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
};

