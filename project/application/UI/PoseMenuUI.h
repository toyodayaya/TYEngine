#pragma once
#include <memory>
#include <vector>
#include <string>
#include "Sprite.h"
#include "Audio.h"

class PoseMenuUI
{
public:
	// コンストラクタに渡すための鍵
	class ConstructorKey
	{
	private:
		ConstructorKey() = default;
		friend class PoseMenuUI;
	};

	// PassKeyを受け取るコンストラクタ
	explicit PoseMenuUI(ConstructorKey) {}

	// シングルトンインスタンスの取得
	static PoseMenuUI* GetInstance();

	// 初期化
	void Initialize();
	// 終了
	void Finalize();
	// 更新
	void Update();
	// 描画
	void Draw();

	// カーソルを動かす処理
	void MoveCursor();
	// シーン切り替え処理
	void SceneChange();

	// setter
	void SetIsOpenPoseMenu(bool isOpen) { isOpenPoseMenu_ = isOpen; }
	// getter
	bool IsOpenPoseMenu() { return isOpenPoseMenu_; }

private:
	// デストラクタ
	~PoseMenuUI() = default;
	// コピーコンストラクタとコピー代入演算子を削除
	PoseMenuUI(const PoseMenuUI&) = delete;
	PoseMenuUI& operator=(const PoseMenuUI&) = delete;
	// インスタンス
	friend std::default_delete<PoseMenuUI>;
	static std::unique_ptr<PoseMenuUI> instance;

	// スプライト
	std::vector<std::unique_ptr<TYEngine::Sprite>> nextScene_;
	std::unique_ptr<TYEngine::Sprite> cursor_;
	int cursorNum_ = 0;
	std::unique_ptr<TYEngine::Sprite> backGround_;
	std::unique_ptr<TYEngine::Sprite> pose_;

	// ステージ番号
	int nowStageNum_;
	std::string nowStageName_;

	// ポーズメニューが開かれているかどうかのフラグ
	bool isOpenPoseMenu_ = false;
};

