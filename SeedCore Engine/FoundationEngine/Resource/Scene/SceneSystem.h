#pragma once
#include <FoundationEngine/Resource/Scene/SceneTransitionSystem.h>

namespace SeedCore
{
	struct EditorConfig;
	struct GameConfig;

	class JobExecutor;
	class ResourceCache;
	class SceneBlueprint;
	class TimerView;
	class World;

	/**
	* [JP]
	* シーンの保存・読み込みと、切り替えの受け付けをする。
	* 切り替えのリクエストは 1 フレームためておき、次の Update で SceneTransitionSystem に渡す。
	*
	* @brief シーンの管理
	* @note  Initialize の前は何もしない
	*
	* [EN]
	* Saves and loads scenes, and takes switch requests.
	* A switch request is held for one frame and handed to the SceneTransitionSystem in the next Update.
	*
	* @brief Scene management
	* @note  Does nothing before Initialize
	*/
	class SceneSystem :public NonTransferable
	{
	public:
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
		SEEDCORE_API SceneSystem();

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
		SEEDCORE_API ~SceneSystem();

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
		NODISCARD SEEDCORE_API Bool Initialize(World& world, ResourceCache& resourceCache, JobExecutor& jobExecutor, const GameConfig& gameConfig);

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
		NODISCARD SEEDCORE_API Bool Initialize(World& world, ResourceCache& resourceCache, JobExecutor& jobExecutor, const EditorConfig& editorConfig);

	public:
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
		NODISCARD SEEDCORE_API Bool Save(const std::filesystem::path& path);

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
		NODISCARD SEEDCORE_API Bool Load(const std::filesystem::path& path);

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
		NODISCARD SEEDCORE_API Bool Load(Uint32 assetID);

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
		SEEDCORE_API void Capture(SceneBlueprint& blueprint);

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
		SEEDCORE_API void Restore(const SceneBlueprint& blueprint);

	public:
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
		SEEDCORE_API void Update(TimerView timer);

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
		SEEDCORE_API void Reset();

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
		SEEDCORE_API void Change(const std::filesystem::path& targetScene);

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
		SEEDCORE_API void Change(Uint32 targetScene);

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
		SEEDCORE_API void Change(const std::filesystem::path& targetScene, const std::filesystem::path& loadingScene);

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
		SEEDCORE_API void Change(Uint32 targetScene, Uint32 loadingScene);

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
		SEEDCORE_API void Change(const std::filesystem::path& targetScene, Float fadeOutDuration, Float fadeInDuration);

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
		SEEDCORE_API void Change(Uint32 targetScene, Float fadeOutDuration, Float fadeInDuration);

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
		SEEDCORE_API void Change(const std::filesystem::path& targetScene, const std::filesystem::path& loadingScene, Float coverDuration, Float revealDuration);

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
		SEEDCORE_API void Change(Uint32 targetScene, Uint32 loadingScene, Float coverDuration, Float revealDuration);

	public:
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
		NODISCARD SEEDCORE_API DelegateHandle BindLoaded(std::function<void(const String& name)> callback);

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
		SEEDCORE_API void UnbindLoaded(DelegateHandle handle);

	public:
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
		NODISCARD SEEDCORE_API Float FadeAlpha()const;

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
		NODISCARD SEEDCORE_API Uint32 AssetID(const String& path)const;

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
		NODISCARD SEEDCORE_API const String& CurrentName()const;

	private:
		/**
		* [JP]
		* ためておく切り替えの種類。
		*
		* @brief 切り替えの種類
		*
		* [EN]
		* The kind of switch being held.
		*
		* @brief Switch kind
		*/
		enum class ChangeKind :Uint8
		{
			/// [JP] リクエストなし
			/// [EN] No request
			None,

			/// [JP] すぐに切り替える
			/// [EN] Switch immediately
			Immediate,

			/// [JP] ロード画面つき
			/// [EN] With a loading screen
			Loading,

			/// [JP] フェードつき
			/// [EN] With a fade
			Fade,

			/// [JP] 覆う演出つき
			/// [EN] With a cover effect
			Cover,
		};

		/**
		* [JP]
		* 次の Update まで、切り替えのリクエストをためておく。
		* パスはアセットの実際の場所に直してから入れる。
		*
		* @brief 切り替えのリクエスト
		*
		* [EN]
		* Holds a switch request until the next Update.
		* Paths are stored already turned into the asset's real location.
		*
		* @brief Switch request
		*/
		struct ChangeRequest
		{
			/// [JP] 切り替えの種類
			/// [EN] The kind of switch
			ChangeKind kind_ = ChangeKind::None;

			/// [JP] 切り替え先のシーンのパス
			/// [EN] Path of the scene to switch to
			std::filesystem::path targetScene_;

			/// [JP] 読み込み中に出すシーンのパス
			/// [EN] Path of the scene shown while loading
			std::filesystem::path loadingScene_;

			/// [JP] 画面を隠し終わるまでの秒数。フェードでは暗くなるまで、覆う演出では覆い終わるまで
			/// [EN] Seconds until the screen is hidden; until dark for a fade, until covered for a cover
			Float hideDuration_ = 0.0f;

			/// [JP] 画面を見せ終わるまでの秒数。フェードでは明るくなるまで、覆う演出では外し終わるまで
			/// [EN] Seconds until the screen is shown; until bright for a fade, until uncovered for a cover
			Float showDuration_ = 0.0f;
		};

	private:
		/// [JP] シーンを置くワールド
		/// [EN] The world scenes are placed in
		World* world_ = nullptr;

		/// [JP] アセットの検索と生成に使う
		/// [EN] Used to look up and create assets
		ResourceCache* resourceCache_ = nullptr;

		/// [JP] 裏の読み込みを走らせる
		/// [EN] Runs background loading
		JobExecutor* jobExecutor_ = nullptr;

		/// [JP] 切り替えの途中を進める
		/// [EN] Moves a switch in progress forward
		SceneTransitionSystem transitionSystem_;

		/// [JP] 次の Update で始める切り替えのリクエスト
		/// [EN] The switch request started in the next Update
		ChangeRequest request_;

		/// [JP] シーンが読み込まれたときの通知先
		/// [EN] Who to notify when a scene is loaded
		MulticastDelegate<const String&> onLoaded_;

		/// [JP] いま開いているシーンの名前
		/// [EN] The name of the scene that is open now
		String currentName_;
	};
}
