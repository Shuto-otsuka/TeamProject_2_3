#pragma once
#include <FoundationEngine/JobSystem/JobTaskflow.h>
#include <FoundationEngine/Resource/Scene/SceneBlueprint.h>

namespace SeedCore
{
	class Actor;
	class JobExecutor;
	class ResourceCache;
	class TimerView;
	class World;

	/**
	* [JP]
	* シーンの切り替えを、フレームをまたいで進める。
	* 次のシーンは裏のスレッドで読み、読み終わってから置く。
	*
	* @brief シーン切り替えの進行役
	* @note  時間は TimeScale の影響を受けない
	*
	* [EN]
	* Moves a scene switch forward across frames.
	* The next scene is read on a background thread and placed once reading finishes.
	*
	* @brief Drives scene switches
	* @note  Time here ignores TimeScale
	*/
	class SceneTransitionSystem
	{
	public:
		/**
		* [JP]
		* その場でシーンを読み、ワールドを入れ替える。
		*
		* @brief すぐに切り替える
		* @param world         シーンを置くワールド
		* @param resourceCache アセットの生成に使う
		* @param targetScene   切り替え先のシーンファイルの実際のパス
		* @return 置いたシーン。読めなかったときは nullptr
		*
		* [EN]
		* Reads the scene on the spot and replaces the world.
		*
		* @brief Switches immediately
		* @param world         The world scenes are placed in
		* @param resourceCache Used to create assets
		* @param targetScene   Real path of the scene file to switch to
		* @return The placed scene, or nullptr when it could not be read
		*/
		NODISCARD const SceneBlueprint* LoadScene(World& world, ResourceCache& resourceCache, const std::filesystem::path& targetScene);

		/**
		* [JP]
		* ワールドをロード用のシーンに入れ替え、裏で次のシーンを読み始める。
		*
		* @brief ロード画面つきで切り替え始める
		* @param world         シーンを置くワールド
		* @param resourceCache アセットの生成に使う
		* @param jobExecutor   裏の読み込みを走らせる
		* @param targetScene   切り替え先のシーンファイルの実際のパス
		* @param loadingScene  読み込み中に出すシーンファイルの実際のパス
		*
		* [EN]
		* Replaces the world with the loading scene and starts reading the next scene in the background.
		*
		* @brief Starts a switch with a loading screen
		* @param world         The world scenes are placed in
		* @param resourceCache Used to create assets
		* @param jobExecutor   Runs background loading
		* @param targetScene   Real path of the scene file to switch to
		* @param loadingScene  Real path of the scene file shown while loading
		*/
		void LoadScene(World& world, ResourceCache& resourceCache, JobExecutor& jobExecutor, const std::filesystem::path& targetScene, const std::filesystem::path& loadingScene);

		/**
		* [JP]
		* 画面を暗くし始め、裏で次のシーンを読み始める。
		*
		* @brief フェードで切り替え始める
		* @param world         シーンを置くワールド
		* @param resourceCache アセットの生成に使う
		* @param jobExecutor   裏の読み込みを走らせる
		* @param targetScene   切り替え先のシーンファイルの実際のパス
		* @param hideDuration  暗くなるまでの秒数
		* @param showDuration  明るくなるまでの秒数
		*
		* [EN]
		* Starts fading the screen out and starts reading the next scene in the background.
		*
		* @brief Starts a switch with a fade
		* @param world         The world scenes are placed in
		* @param resourceCache Used to create assets
		* @param jobExecutor   Runs background loading
		* @param targetScene   Real path of the scene file to switch to
		* @param hideDuration  Seconds until the screen is dark
		* @param showDuration  Seconds until the screen is bright again
		*/
		void LoadScene(World& world, ResourceCache& resourceCache, JobExecutor& jobExecutor, const std::filesystem::path& targetScene, Float hideDuration, Float showDuration);

		/**
		* [JP]
		* 今のシーンの上にロード用のシーンを重ね、裏で次のシーンを読み始める。
		*
		* @brief 覆う演出つきで切り替え始める
		* @param world         シーンを置くワールド
		* @param resourceCache アセットの生成に使う
		* @param jobExecutor   裏の読み込みを走らせる
		* @param targetScene   切り替え先のシーンファイルの実際のパス
		* @param loadingScene  画面を覆うシーンファイルの実際のパス
		* @param hideDuration  覆い終わるまでの秒数
		* @param showDuration  覆いを外し終わるまでの秒数
		*
		* [EN]
		* Lays the loading scene over the current one and starts reading the next scene in the background.
		*
		* @brief Starts a switch with a cover effect
		* @param world         The world scenes are placed in
		* @param resourceCache Used to create assets
		* @param jobExecutor   Runs background loading
		* @param targetScene   Real path of the scene file to switch to
		* @param loadingScene  Real path of the scene file that covers the screen
		* @param hideDuration  Seconds until the screen is covered
		* @param showDuration  Seconds until the screen is uncovered
		*/
		void LoadScene(World& world, ResourceCache& resourceCache, JobExecutor& jobExecutor, const std::filesystem::path& targetScene, const std::filesystem::path& loadingScene, Float hideDuration, Float showDuration);

	public:
		/**
		* [JP]
		* 途中の切り替えを 1 フレーム進める。
		*
		* @brief 毎フレームの更新
		* @param world         シーンを置くワールド
		* @param timer         フレームの時間
		* @param resourceCache アセットの生成に使う
		* @return このフレームで置いたシーン。置かなかったときは nullptr
		*
		* [EN]
		* Moves the switch in progress forward by one frame.
		*
		* @brief Per-frame update
		* @param world         The world scenes are placed in
		* @param timer         Frame time
		* @param resourceCache Used to create assets
		* @return The scene placed this frame, or nullptr when none was placed
		*/
		NODISCARD const SceneBlueprint* Update(World& world, TimerView timer, ResourceCache& resourceCache);

		/**
		* [JP]
		* 裏の読み込みが終わるのを待ち、途中の切り替えを捨てる。
		*
		* @brief 切り替えを捨てる
		* @note  置いてあるアクターは消さない
		*
		* [EN]
		* Waits for background loading to finish and throws away the switch in progress.
		*
		* @brief Drops the switch
		* @note  Does not destroy actors already placed
		*/
		void Reset();

		/**
		* [JP]
		* 切り替えの途中かどうか。
		*
		* @brief 切り替え中か
		* @return 切り替えの途中なら true
		*
		* [EN]
		* Whether a switch is in progress.
		*
		* @brief Whether switching
		* @return True while a switch is in progress
		*/
		NODISCARD Bool Transitioning()const;

		/**
		* [JP]
		* フェード切り替えでの画面の暗さ。今の段階と経過時間から求める。
		*
		* @brief フェードの暗さ
		* @return 0 で明るい、1 で真っ暗
		*
		* [EN]
		* How dark the screen is during a fade switch, worked out from the current step and the time passed.
		*
		* @brief Fade darkness
		* @return 0 is bright, 1 is fully dark
		*/
		NODISCARD Float FadeAlpha()const;

	private:
		/**
		* [JP]
		* 切り替えのどの段階にいるか。
		*
		* @brief 切り替えの段階
		*
		* [EN]
		* Which step of the switch it is in.
		*
		* @brief Switch step
		*/
		enum class State :Uint8
		{
			/// [JP] 切り替えていない
			/// [EN] Not switching
			Idle,

			/// [JP] ロード画面を出して、読み終わるのを待っている
			/// [EN] Showing the loading screen and waiting for reading to finish
			WaitingBackground,

			/// [JP] 画面を暗くしている
			/// [EN] Fading the screen out
			FadingOut,

			/// [JP] 画面を明るくしている
			/// [EN] Fading the screen in
			FadingIn,

			/// [JP] ロード用のシーンで画面を覆っている
			/// [EN] Covering the screen with the loading scene
			CoveringLoad,

			/// [JP] 覆ったまま、読み終わるのを待っている
			/// [EN] Waiting, still covered, for reading to finish
			WaitingLoading,

			/// [JP] 覆いを外している
			/// [EN] Uncovering the screen
			Revealing,
		};

	private:
		/// [JP] 今の段階
		/// [EN] The current step
		State state_ = State::Idle;

		/// [JP] 裏で読む次のシーン
		/// [EN] The next scene, read in the background
		SceneBlueprint pendingScene_;

		/// [JP] 裏の読み込みの仕事
		/// [EN] The background loading work
		JobTaskflow pendingFlow_;

		/// [JP] 裏の読み込みが終わったかを見る
		/// [EN] Tells whether background loading has finished
		JobFuture<void> pendingLoad_;

		/// [JP] 裏の読み込みが成功したか
		/// [EN] Whether background loading succeeded
		Bool pendingLoadSucceeded_ = false;

		/// [JP] 覆いを外し終わったときに消す、ロード用のシーンのアクター
		/// [EN] The loading scene's actors, destroyed once the screen is uncovered
		DynamicArray<Actor> loadingSceneActors_;

		/// [JP] 今の段階に入ってからの秒数
		/// [EN] Seconds since the current step began
		Float timer_ = 0.0f;

		/// [JP] 画面を隠し終わるまでの秒数。フェードでは暗くなるまで、覆う演出では覆い終わるまで
		/// [EN] Seconds until the screen is hidden; until dark for a fade, until covered for a cover
		Float hideDuration_ = 0.3f;

		/// [JP] 画面を見せ終わるまでの秒数。フェードでは明るくなるまで、覆う演出では外し終わるまで
		/// [EN] Seconds until the screen is shown; until bright for a fade, until uncovered for a cover
		Float showDuration_ = 0.3f;
	};
}
