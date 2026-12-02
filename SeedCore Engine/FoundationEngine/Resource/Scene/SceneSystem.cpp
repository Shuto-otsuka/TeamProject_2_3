#include <FoundationEngine/Resource/Scene/SceneSystem.h>
#include <FoundationEngine/Log/Error.h>
#include <FoundationEngine/Resource/Config/EditorConfig.h>
#include <FoundationEngine/Resource/Config/GameConfig.h>
#include <FoundationEngine/Resource/ResourceCache.h>
#include <FoundationEngine/Resource/Scene/Scene.h>
#include <FoundationEngine/Resource/Scene/ScenePool.h>
#include <FoundationEngine/Time/TimerView.h>
#include <FoundationEngine/World/Actor/Actor.h>
#include <FoundationEngine/World/World.h>
#include <FoundationEngine/World/WorldAccessor.h>

namespace SeedCore
{
	/**
	* [JP]
	* 空の SceneSystem を作る。使う前に Initialize を呼ぶ。
	*
	* @brief 作る
	*
	* [EN]
	* Creates an empty SceneSystem. Call Initialize before using it.
	*
	* @brief Creates it
	*/
	SceneSystem::SceneSystem()
	{
		/// No Code
	}

	/**
	* [JP]
	* 裏の読み込みが終わるのを待ってから片付ける。
	*
	* @brief 片付ける
	*
	* [EN]
	* Waits for background loading to finish, then cleans up.
	*
	* @brief Cleans up
	*/
	SceneSystem::~SceneSystem()
	{
		transitionSystem_.Reset();

		if (Scene::system_ == this)
		{
			Scene::system_ = nullptr;
		}
	}

	/**
	* [JP]
	* ゲーム用に準備し、起動シーンを開く。
	*
	* @brief ゲーム用に準備する
	* @param world         シーンを置くワールド
	* @param resourceCache アセットの検索と生成に使う
	* @param jobExecutor   裏の読み込みを走らせる
	* @param gameConfig    起動シーンのパスを持つ設定
	* @return 準備できたら true
	* @note  起動シーンが開けなくてもエラーを出して true を返す
	*
	* [EN]
	* Sets up for the game and opens the startup scene.
	*
	* @brief Sets up for the game
	* @param world         The world scenes are placed in
	* @param resourceCache Used to look up and create assets
	* @param jobExecutor   Runs background loading
	* @param gameConfig    Settings holding the startup scene path
	* @return True once set up
	* @note  Logs an error and still returns true when the startup scene cannot be opened
	*/
	Bool SceneSystem::Initialize(World& world, ResourceCache& resourceCache, JobExecutor& jobExecutor, const GameConfig& gameConfig)
	{
		world_ = &world;
		resourceCache_ = &resourceCache;
		jobExecutor_ = &jobExecutor;

		Scene::system_ = this;

		/// [JP] 起動シーンが無いのは設定ミスなので知らせる
		/// [EN] A missing startup scene is a setup mistake, so report it
		if (gameConfig.initialScenePath_.view().empty())
		{
			SC_LOG_ERROR("起動シーンが設定されていません。GameConfig の初回シーンを設定してください");
		}
		else if (!Load(std::filesystem::path(gameConfig.initialScenePath_.str())))
		{
			SC_LOG_ERROR("起動シーンの読み込みに失敗しました: {}", gameConfig.initialScenePath_.str());
		}
		return true;
	}

	/**
	* [JP]
	* エディター用に準備し、前回開いていたシーンを開く。
	*
	* @brief エディター用に準備する
	* @param world         シーンを置くワールド
	* @param resourceCache アセットの検索と生成に使う
	* @param jobExecutor   裏の読み込みを走らせる
	* @param editorConfig  前回のシーンのパスを持つ設定
	* @return 準備できたら true
	* @note  前回のシーンが開けなくてもエラーを出して true を返す
	*
	* [EN]
	* Sets up for the editor and opens the scene that was open last time.
	*
	* @brief Sets up for the editor
	* @param world         The world scenes are placed in
	* @param resourceCache Used to look up and create assets
	* @param jobExecutor   Runs background loading
	* @param editorConfig  Settings holding the last scene path
	* @return True once set up
	* @note  Logs an error and still returns true when the last scene cannot be opened
	*/
	Bool SceneSystem::Initialize(World& world, ResourceCache& resourceCache, JobExecutor& jobExecutor, const EditorConfig& editorConfig)
	{
		world_ = &world;
		resourceCache_ = &resourceCache;
		jobExecutor_ = &jobExecutor;

		Scene::system_ = this;

		/// [JP] 前回のシーンが無いときは、空のワールドのまま始める
		/// [EN] With no last scene, start with an empty world
		if (!editorConfig.lastScenePath_.view().empty() && !Load(std::filesystem::path(editorConfig.lastScenePath_.str())))
		{
			SC_LOG_ERROR("前回のシーンの読み込みに失敗しました: {}", editorConfig.lastScenePath_.str());
		}
		return true;
	}

	/**
	* [JP]
	* いまのワールドをシーンファイルに書き出す。
	*
	* @brief 保存する
	* @param path 書き出し先のパス
	* @return 書けたら true
	*
	* [EN]
	* Writes the current world to a scene file.
	*
	* @brief Saves
	* @param path Path to write to
	* @return True if written
	*/
	Bool SceneSystem::Save(const std::filesystem::path& path)
	{
		if (!world_ || !resourceCache_)
		{
			return false;
		}

		SceneBlueprint& scene = resourceCache_->Scenes().GetScratch();
		scene.Capture(*world_);

		/// [JP] 書き出し先のフォルダが無ければ作ってから書く
		/// [EN] Create the destination folder first if it does not exist
		if (path.has_parent_path())
		{
			std::filesystem::create_directories(path.parent_path());
		}

		if (!scene.Write(path))
		{
			return false;
		}

		currentName_ = String(path.stem().string());

		return true;
	}

	/**
	* [JP]
	* ワールドを空にして、シーンファイルを読み込む。
	*
	* @brief 読み込む
	* @param path シーンのパス。アセットとして登録された名前でもよい
	* @return 読めたら true
	* @note  読めたときは読み込み通知が飛ぶ
	*
	* [EN]
	* Empties the world and loads a scene file.
	*
	* @brief Loads
	* @param path Path of the scene; a registered asset name also works
	* @return True if loaded
	* @note  Sends the load notification on success
	*/
	Bool SceneSystem::Load(const std::filesystem::path& path)
	{
		if (!world_ || !resourceCache_)
		{
			return false;
		}

		/// [JP] アセットとして登録されていれば、その実際の場所から読む
		/// [EN] If it is a registered asset, read it from its real location
		Uint32 assetID = resourceCache_->Find(String(path.string()));
		AssetRecord* asset = assetID != 0 ? resourceCache_->Record(assetID) : nullptr;

		SceneBlueprint& scene = resourceCache_->Scenes().GetScratch();
		if (!scene.Read(asset ? std::filesystem::path(asset->fullpath_.c_str()) : path))
		{
			return false;
		}

		/// [JP] 今のシーンを消してから置き、読み込みを知らせる
		/// [EN] Remove the current scene, place the new one and send the notification
		WorldAccessor::Clear(*world_);

		scene.Instantiate(*world_, *resourceCache_);
		currentName_ = scene.Name();
		onLoaded_.Broadcast(currentName_);

		return true;
	}

	/**
	* [JP]
	* ワールドを空にして、シーンを読み込む。
	*
	* @brief 読み込む
	* @param assetID シーンのアセット ID
	* @return 読めたら true
	* @note  読めたときは読み込み通知が飛ぶ
	*
	* [EN]
	* Empties the world and loads a scene.
	*
	* @brief Loads
	* @param assetID Asset ID of the scene
	* @return True if loaded
	* @note  Sends the load notification on success
	*/
	Bool SceneSystem::Load(Uint32 assetID)
	{
		if (!world_ || !resourceCache_)
		{
			return false;
		}

		AssetRecord* asset = resourceCache_->Record(assetID);
		if (!asset)
		{
			return false;
		}

		SceneBlueprint& scene = resourceCache_->Scenes().GetScratch();
		if (!scene.Read(std::filesystem::path(asset->fullpath_.c_str())))
		{
			return false;
		}

		/// [JP] 今のシーンを消してから置き、読み込みを知らせる
		/// [EN] Remove the current scene, place the new one and send the notification
		WorldAccessor::Clear(*world_);

		scene.Instantiate(*world_, *resourceCache_);
		currentName_ = scene.Name();
		onLoaded_.Broadcast(currentName_);

		return true;
	}

	/**
	* [JP]
	* いまのワールドを、シーン名ごと写し取る。
	*
	* @brief 写し取る
	* @param blueprint 写し先
	*
	* [EN]
	* Copies the current world, along with the scene name.
	*
	* @brief Captures
	* @param blueprint Where to copy to
	*/
	void SceneSystem::Capture(SceneBlueprint& blueprint)
	{
		if (!world_)
		{
			return;
		}

		blueprint.Capture(*world_);
		blueprint.name_ = currentName_;
	}

	/**
	* [JP]
	* Capture で写し取ったものをワールドに戻す。
	*
	* @brief 戻す
	* @param blueprint Capture で写し取ったもの
	* @note  ワールドは空にしないので、先に空にしておく
	*
	* [EN]
	* Puts what Capture copied back into the world.
	*
	* @brief Restores
	* @param blueprint What Capture copied
	* @note  Does not empty the world; empty it first
	*/
	void SceneSystem::Restore(const SceneBlueprint& blueprint)
	{
		if (!world_ || !resourceCache_)
		{
			return;
		}

		blueprint.Instantiate(*world_, *resourceCache_);
		currentName_ = blueprint.Name();
	}

	/**
	* [JP]
	* ためておいた切り替えを始め、切り替えを 1 フレーム進める。
	*
	* @brief 毎フレームの更新
	* @param timer フレームの時間
	*
	* [EN]
	* Starts any held switch request and moves the switch forward by one frame.
	*
	* @brief Per-frame update
	* @param timer Frame time
	*/
	void SceneSystem::Update(TimerView timer)
	{
		Scene::system_ = this;

		if (!world_ || !resourceCache_ || !jobExecutor_)
		{
			return;
		}

		/// [JP] リクエストがあるフレームだけ、種類に合った切り替えを始める
		/// [EN] Only on frames with a request, start the matching kind of switch
		const SceneBlueprint* placed = nullptr;
		if (request_.kind_ != ChangeKind::None)
		{
			switch (request_.kind_)
			{
			case ChangeKind::Immediate:
				placed = transitionSystem_.LoadScene(*world_, *resourceCache_, request_.targetScene_);
				if (!placed)
				{
					SC_LOG_ERROR("シーンの切り替えに失敗しました: {}", request_.targetScene_.string());
				}
				break;
			case ChangeKind::Loading:
				transitionSystem_.LoadScene(*world_, *resourceCache_, *jobExecutor_, request_.targetScene_, request_.loadingScene_);
				break;
			case ChangeKind::Fade:
				transitionSystem_.LoadScene(*world_, *resourceCache_, *jobExecutor_, request_.targetScene_, request_.hideDuration_, request_.showDuration_);
				break;
			case ChangeKind::Cover:
				transitionSystem_.LoadScene(*world_, *resourceCache_, *jobExecutor_, request_.targetScene_, request_.loadingScene_, request_.hideDuration_, request_.showDuration_);
				break;
			default:
				break;
			}
			request_ = ChangeRequest();
		}

		/// [JP] すぐに切り替えたか、途中の切り替えで新しいシーンが置かれたら、名前を変えて読み込みを知らせる
		/// [EN] When switched immediately or a switch in progress placed the new scene, update the name and send the notification
		if (const SceneBlueprint* switched = transitionSystem_.Update(*world_, timer, *resourceCache_))
		{
			placed = switched;
		}

		if (placed)
		{
			currentName_ = placed->Name();
			onLoaded_.Broadcast(currentName_);
		}
	}

	/**
	* [JP]
	* ためているリクエストと、途中の切り替えを捨てる。
	*
	* @brief 切り替えを捨てる
	*
	* [EN]
	* Throws away the held request and any switch in progress.
	*
	* @brief Drops switches
	*/
	void SceneSystem::Reset()
	{
		request_ = ChangeRequest();
		transitionSystem_.Reset();
	}

	/**
	* [JP]
	* 次のフレームで、すぐにシーンを切り替える。
	*
	* @brief すぐに切り替える
	* @param targetScene 切り替え先のシーンのパス
	* @note  切り替え中や、すでにリクエストがあるときは無視する
	*
	* [EN]
	* Switches the scene right away on the next frame.
	*
	* @brief Switches immediately
	* @param targetScene Path of the scene to switch to
	* @note  Ignored while switching or when a request is already held
	*/
	void SceneSystem::Change(const std::filesystem::path& targetScene)
	{
		if (!resourceCache_ || request_.kind_ != ChangeKind::None || transitionSystem_.Transitioning())
		{
			return;
		}

		/// [JP] アセットとして登録されていれば、その実際の場所に直してためる
		/// [EN] If it is a registered asset, store its real location instead
		Uint32 targetID = resourceCache_->Find(String(targetScene.string()));
		AssetRecord* targetAsset = targetID != 0 ? resourceCache_->Record(targetID) : nullptr;

		request_.kind_ = ChangeKind::Immediate;
		request_.targetScene_ = targetAsset ? std::filesystem::path(targetAsset->fullpath_.c_str()) : targetScene;
	}

	/**
	* [JP]
	* 次のフレームで、すぐにシーンを切り替える。
	*
	* @brief すぐに切り替える
	* @param targetScene 切り替え先のシーンのアセット ID
	* @note  切り替え中や、すでにリクエストがあるときは無視する
	*
	* [EN]
	* Switches the scene right away on the next frame.
	*
	* @brief Switches immediately
	* @param targetScene Asset ID of the scene to switch to
	* @note  Ignored while switching or when a request is already held
	*/
	void SceneSystem::Change(Uint32 targetScene)
	{
		if (!resourceCache_ || request_.kind_ != ChangeKind::None || transitionSystem_.Transitioning())
		{
			return;
		}

		AssetRecord* targetAsset = resourceCache_->Record(targetScene);
		if (!targetAsset)
		{
			return;
		}

		request_.kind_ = ChangeKind::Immediate;
		request_.targetScene_ = std::filesystem::path(targetAsset->fullpath_.c_str());
	}

	/**
	* [JP]
	* ロード用のシーンを出しておき、裏で読み終わったら切り替える。
	*
	* @brief ロード画面つきで切り替える
	* @param targetScene  切り替え先のシーンのパス
	* @param loadingScene 読み込み中に出すシーンのパス
	* @note  切り替え中や、すでにリクエストがあるときは無視する
	*
	* [EN]
	* Shows the loading scene, then switches once loading finishes in the background.
	*
	* @brief Switches with a loading screen
	* @param targetScene  Path of the scene to switch to
	* @param loadingScene Path of the scene shown while loading
	* @note  Ignored while switching or when a request is already held
	*/
	void SceneSystem::Change(const std::filesystem::path& targetScene, const std::filesystem::path& loadingScene)
	{
		if (!resourceCache_ || request_.kind_ != ChangeKind::None || transitionSystem_.Transitioning())
		{
			return;
		}

		/// [JP] アセットとして登録されていれば、その実際の場所に直す
		/// [EN] If it is a registered asset, turn it into its real location
		auto resolve = [this](const std::filesystem::path& path) -> std::filesystem::path
			{
				Uint32 assetID = resourceCache_->Find(String(path.string()));
				AssetRecord* asset = assetID != 0 ? resourceCache_->Record(assetID) : nullptr;
				return asset ? std::filesystem::path(asset->fullpath_.c_str()) : path;
			};

		request_.kind_ = ChangeKind::Loading;
		request_.targetScene_ = resolve(targetScene);
		request_.loadingScene_ = resolve(loadingScene);
	}

	/**
	* [JP]
	* ロード用のシーンを出しておき、裏で読み終わったら切り替える。
	*
	* @brief ロード画面つきで切り替える
	* @param targetScene  切り替え先のシーンのアセット ID
	* @param loadingScene 読み込み中に出すシーンのアセット ID
	* @note  切り替え中や、すでにリクエストがあるときは無視する
	*
	* [EN]
	* Shows the loading scene, then switches once loading finishes in the background.
	*
	* @brief Switches with a loading screen
	* @param targetScene  Asset ID of the scene to switch to
	* @param loadingScene Asset ID of the scene shown while loading
	* @note  Ignored while switching or when a request is already held
	*/
	void SceneSystem::Change(Uint32 targetScene, Uint32 loadingScene)
	{
		if (!resourceCache_ || request_.kind_ != ChangeKind::None || transitionSystem_.Transitioning())
		{
			return;
		}

		AssetRecord* targetAsset = resourceCache_->Record(targetScene);
		AssetRecord* loadingAsset = resourceCache_->Record(loadingScene);
		if (!targetAsset || !loadingAsset)
		{
			return;
		}

		request_.kind_ = ChangeKind::Loading;
		request_.targetScene_ = std::filesystem::path(targetAsset->fullpath_.c_str());
		request_.loadingScene_ = std::filesystem::path(loadingAsset->fullpath_.c_str());
	}

	/**
	* [JP]
	* 画面を暗くしてから切り替え、また明るくする。
	*
	* @brief フェードで切り替える
	* @param targetScene     切り替え先のシーンのパス
	* @param fadeOutDuration 暗くなるまでの秒数
	* @param fadeInDuration  明るくなるまでの秒数
	* @note  切り替え中や、すでにリクエストがあるときは無視する
	*
	* [EN]
	* Fades the screen out, switches, then fades back in.
	*
	* @brief Switches with a fade
	* @param targetScene     Path of the scene to switch to
	* @param fadeOutDuration Seconds until the screen is dark
	* @param fadeInDuration  Seconds until the screen is bright again
	* @note  Ignored while switching or when a request is already held
	*/
	void SceneSystem::Change(const std::filesystem::path& targetScene, Float fadeOutDuration, Float fadeInDuration)
	{
		if (!resourceCache_ || request_.kind_ != ChangeKind::None || transitionSystem_.Transitioning())
		{
			return;
		}

		/// [JP] アセットとして登録されていれば、その実際の場所に直してためる
		/// [EN] If it is a registered asset, store its real location instead
		Uint32 targetID = resourceCache_->Find(String(targetScene.string()));
		AssetRecord* targetAsset = targetID != 0 ? resourceCache_->Record(targetID) : nullptr;

		request_.kind_ = ChangeKind::Fade;
		request_.targetScene_ = targetAsset ? std::filesystem::path(targetAsset->fullpath_.c_str()) : targetScene;
		request_.hideDuration_ = fadeOutDuration;
		request_.showDuration_ = fadeInDuration;
	}

	/**
	* [JP]
	* 画面を暗くしてから切り替え、また明るくする。
	*
	* @brief フェードで切り替える
	* @param targetScene     切り替え先のシーンのアセット ID
	* @param fadeOutDuration 暗くなるまでの秒数
	* @param fadeInDuration  明るくなるまでの秒数
	* @note  切り替え中や、すでにリクエストがあるときは無視する
	*
	* [EN]
	* Fades the screen out, switches, then fades back in.
	*
	* @brief Switches with a fade
	* @param targetScene     Asset ID of the scene to switch to
	* @param fadeOutDuration Seconds until the screen is dark
	* @param fadeInDuration  Seconds until the screen is bright again
	* @note  Ignored while switching or when a request is already held
	*/
	void SceneSystem::Change(Uint32 targetScene, Float fadeOutDuration, Float fadeInDuration)
	{
		if (!resourceCache_ || request_.kind_ != ChangeKind::None || transitionSystem_.Transitioning())
		{
			return;
		}

		AssetRecord* targetAsset = resourceCache_->Record(targetScene);
		if (!targetAsset)
		{
			return;
		}

		request_.kind_ = ChangeKind::Fade;
		request_.targetScene_ = std::filesystem::path(targetAsset->fullpath_.c_str());
		request_.hideDuration_ = fadeOutDuration;
		request_.showDuration_ = fadeInDuration;
	}

	/**
	* [JP]
	* ロード用のシーンを今のシーンに重ねて画面を覆い、裏で読み終わったら覆いを外す。
	*
	* @brief 覆う演出つきで切り替える
	* @param targetScene    切り替え先のシーンのパス
	* @param loadingScene   画面を覆うシーンのパス
	* @param coverDuration  覆い終わるまでの秒数
	* @param revealDuration 覆いを外し終わるまでの秒数
	* @note  切り替え中や、すでにリクエストがあるときは無視する
	*
	* [EN]
	* Lays the loading scene over the current one to cover the screen, then uncovers it once loading finishes.
	*
	* @brief Switches with a cover effect
	* @param targetScene    Path of the scene to switch to
	* @param loadingScene   Path of the scene that covers the screen
	* @param coverDuration  Seconds until the screen is covered
	* @param revealDuration Seconds until the screen is uncovered
	* @note  Ignored while switching or when a request is already held
	*/
	void SceneSystem::Change(const std::filesystem::path& targetScene, const std::filesystem::path& loadingScene, Float coverDuration, Float revealDuration)
	{
		if (!resourceCache_ || request_.kind_ != ChangeKind::None || transitionSystem_.Transitioning())
		{
			return;
		}

		/// [JP] アセットとして登録されていれば、その実際の場所に直す
		/// [EN] If it is a registered asset, turn it into its real location
		auto resolve = [this](const std::filesystem::path& path) -> std::filesystem::path
			{
				Uint32 assetID = resourceCache_->Find(String(path.string()));
				AssetRecord* asset = assetID != 0 ? resourceCache_->Record(assetID) : nullptr;
				return asset ? std::filesystem::path(asset->fullpath_.c_str()) : path;
			};

		request_.kind_ = ChangeKind::Cover;
		request_.targetScene_ = resolve(targetScene);
		request_.loadingScene_ = resolve(loadingScene);
		request_.hideDuration_ = coverDuration;
		request_.showDuration_ = revealDuration;
	}

	/**
	* [JP]
	* ロード用のシーンを今のシーンに重ねて画面を覆い、裏で読み終わったら覆いを外す。
	*
	* @brief 覆う演出つきで切り替える
	* @param targetScene    切り替え先のシーンのアセット ID
	* @param loadingScene   画面を覆うシーンのアセット ID
	* @param coverDuration  覆い終わるまでの秒数
	* @param revealDuration 覆いを外し終わるまでの秒数
	* @note  切り替え中や、すでにリクエストがあるときは無視する
	*
	* [EN]
	* Lays the loading scene over the current one to cover the screen, then uncovers it once loading finishes.
	*
	* @brief Switches with a cover effect
	* @param targetScene    Asset ID of the scene to switch to
	* @param loadingScene   Asset ID of the scene that covers the screen
	* @param coverDuration  Seconds until the screen is covered
	* @param revealDuration Seconds until the screen is uncovered
	* @note  Ignored while switching or when a request is already held
	*/
	void SceneSystem::Change(Uint32 targetScene, Uint32 loadingScene, Float coverDuration, Float revealDuration)
	{
		if (!resourceCache_ || request_.kind_ != ChangeKind::None || transitionSystem_.Transitioning())
		{
			return;
		}

		AssetRecord* targetAsset = resourceCache_->Record(targetScene);
		AssetRecord* loadingAsset = resourceCache_->Record(loadingScene);
		if (!targetAsset || !loadingAsset)
		{
			return;
		}

		request_.kind_ = ChangeKind::Cover;
		request_.targetScene_ = std::filesystem::path(targetAsset->fullpath_.c_str());
		request_.loadingScene_ = std::filesystem::path(loadingAsset->fullpath_.c_str());
		request_.hideDuration_ = coverDuration;
		request_.showDuration_ = revealDuration;
	}

	/**
	* [JP]
	* シーンが読み込まれたときに呼ばれる関数を登録する。
	*
	* @brief 読み込み通知を登録する
	* @param callback 読み込まれたシーンの名前を受け取る関数
	* @return 登録を外すときに使うハンドル
	*
	* [EN]
	* Registers a function called whenever a scene is loaded.
	*
	* @brief Registers a load notification
	* @param callback Function that receives the loaded scene's name
	* @return Handle used to remove the registration
	*/
	DelegateHandle SceneSystem::BindLoaded(std::function<void(const String& name)> callback)
	{
		return onLoaded_.Bind(std::move(callback));
	}

	/**
	* [JP]
	* BindLoaded で登録した関数を外す。
	*
	* @brief 読み込み通知を外す
	* @param handle BindLoaded が返したハンドル
	*
	* [EN]
	* Removes a function registered with BindLoaded.
	*
	* @brief Removes a load notification
	* @param handle Handle returned by BindLoaded
	*/
	void SceneSystem::UnbindLoaded(DelegateHandle handle)
	{
		onLoaded_.Unbind(handle);
	}

	/**
	* [JP]
	* フェード切り替えでの画面の暗さ。
	*
	* @brief フェードの暗さ
	* @return 0 で明るい、1 で真っ暗
	*
	* [EN]
	* How dark the screen is during a fade switch.
	*
	* @brief Fade darkness
	* @return 0 is bright, 1 is fully dark
	*/
	Float SceneSystem::FadeAlpha()const
	{
		return transitionSystem_.FadeAlpha();
	}

	/**
	* [JP]
	* パスからシーンのアセット ID を探す。
	*
	* @brief アセット ID を探す
	* @param path シーンのパス
	* @return 見つからないときは 0
	*
	* [EN]
	* Looks up a scene's asset ID from its path.
	*
	* @brief Finds the asset ID
	* @param path Path of the scene
	* @return 0 when not found
	*/
	Uint32 SceneSystem::AssetID(const String& path)const
	{
		if (!resourceCache_)
		{
			return 0;
		}

		return resourceCache_->Find(path);
	}

	/**
	* [JP]
	* いま開いているシーンの名前。
	*
	* @brief 今のシーン名
	* @return 今のシーン名
	*
	* [EN]
	* The name of the scene that is open now.
	*
	* @brief Current scene name
	* @return The current scene name
	*/
	const String& SceneSystem::CurrentName()const
	{
		return currentName_;
	}
}
