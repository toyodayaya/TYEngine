#include "Game.h"
#include "BaseScene.h"
#include "SceneFactory.h"

namespace TYEngine
{
	void Game::Initialize()
	{
		// 汎用部の初期化処理
		Framework::Initialize();

		camera->SetRotate(Quaternion{ 0.0f,0.0f,0.0f,1.0f });
		camera->SetTranslate({ 0.0f,1.0f,-8.0f });

		// Imguiマネージャーの初期化
		imguiManager = std::make_unique <ImguiManager>();
		imguiManager->Initialize(winAPIManager.get(), dxBasis.get(), srvManager);

		// サウンドデータの初期化
		SoundManager::GetInstance()->Initialize();

		// ステージ選択用のUIを初期化
		SelectSceneUI::GetInstance()->Initialize();

		// ポーズメニュー用のUIを初期化
		PoseMenuUI::GetInstance()->Initialize();

		// スコアUIを初期化
		ScoreManager::GetInstance()->Initialize();

		// テクスチャの読み込み
		TextureManager::GetInstance()->LoadTexture("resources/human/white.png");
		TextureManager::GetInstance()->LoadTexture("resources/sprite/particle/trace.png");
		TextureManager::GetInstance()->LoadTexture("resources/sprite/particle/flash.png");
		TextureManager::GetInstance()->LoadTexture("resources/sprite/particle/bullet.png");
		TextureManager::GetInstance()->LoadTexture("resources/sprite/particle/beam.png");
		TextureManager::GetInstance()->LoadTexture("resources/sprite/particle/deadEnemy.png");
		TextureManager::GetInstance()->LoadTexture("resources/sprite/particle/beamPoint.png");
		TextureManager::GetInstance()->LoadTexture("resources/sprite/particle/appear.png");
		TextureManager::GetInstance()->LoadTexture("resources/sprite/particle/traceEnemy.png");
		TextureManager::GetInstance()->LoadTexture("resources/sprite/particle/bulletEnemy.png");
		TextureManager::GetInstance()->LoadTexture("resources/sprite/particle/explosion.png");
		TextureManager::GetInstance()->LoadTexture("resources/sprite/particle/gas.png");
		TextureManager::GetInstance()->LoadTexture("resources/sprite/particle/laser.png");
		// objファイルからモデルを読み込む
		ModelManager::GetInstance()->LoadModel("resources/enemy", "enemy.obj", Model::AnimationType::kNone);
		ModelManager::GetInstance()->LoadModel("resources/cube", "cube.obj", Model::AnimationType::kNone);
		ModelManager::GetInstance()->LoadModel("resources/skydome", "skydome.obj", Model::AnimationType::kNone);

		// パーティクルグループの作成
		ParticleManager::GetInstance()->CreateParticleGroup("Bullet", "resources/sprite/particle/bullet.png", ParticleManager::ShapeType::kNormal);
		ParticleManager::GetInstance()->CreateParticleGroup("Beam", "resources/sprite/particle/beam.png", ParticleManager::ShapeType::kNormal);
		ParticleManager::GetInstance()->CreateParticleGroup("Trace", "resources/sprite/particle/trace.png", ParticleManager::ShapeType::kNormal);
		ParticleManager::GetInstance()->CreateParticleGroup("Flash", "resources/sprite/particle/flash.png", ParticleManager::ShapeType::kNormal);
		ParticleManager::GetInstance()->CreateParticleGroup("DeadEnemy", "resources/sprite/particle/deadEnemy.png", ParticleManager::ShapeType::kNormal);
		ParticleManager::GetInstance()->CreateParticleGroup("BeamPoint", "resources/sprite/particle/beamPoint.png", ParticleManager::ShapeType::kNormal);

		// シーンファクトリーの生成とセット
		sceneFactory = std::make_unique <SceneFactory>();
		SceneManager::GetInstance()->SetSceneFactory(std::move(sceneFactory));
		// シーンマネージャーに最初のシーンをセット
		SceneManager::GetInstance()->ChangeScene("TitleScene");
	}

	void Game::Update()
	{
#ifdef USE_IMGUI

		// 開発用UIの処理
		imguiManager->Begin();

#endif // USE_IMGUI

		// 汎用部の更新処理
		Framework::Update();

		// シーンの更新
		SceneManager::GetInstance()->Update();

#ifdef USE_IMGUI

		// ImGuiの受け付け終了
		imguiManager->End();

#endif // USE_IMGUI
	}

	void Game::Draw()
	{

		// 描画前処理
		dxBasis->RenderTexturePreDraw(RenderTexture::GetInstance()->GetTexture());
		srvManager->PreDraw();

		// シーンの描画
		SceneManager::GetInstance()->Draw();

		// SwapChainの描画前処理
		dxBasis->PreDraw(RenderTexture::GetInstance()->GetTexture());

		RenderTexture::GetInstance()->DrawSettingCommon();


#ifdef USE_IMGUI

		// ImGuiの描画
		imguiManager->Draw();

#endif // USE_IMGUI

		// 描画後処理
		dxBasis->PostDraw();

		TextureManager::GetInstance()->ReleaseIntermediateResources();
	}

	void Game::Finalize()
	{
		// ポーズメニューUIの終了処理
		PoseMenuUI::GetInstance()->Finalize();

		// シーン選択UIの終了処理
		SelectSceneUI::GetInstance()->Finalize();

		// スコアUIの終了処理
		ScoreManager::GetInstance()->Finalize();

		// シーンマネージャーの終了処理
		SceneManager::GetInstance()->Finalize();

		// シーンファクトリーの終了処理
		sceneFactory.reset();

		// サウンドマネージャーの終了処理
		SoundManager::GetInstance()->Finalize();

		// 汎用部の終了処理
		Framework::Finalize();

		// ImGuiマネージャーの終了
		imguiManager->Finalize();

	}

}