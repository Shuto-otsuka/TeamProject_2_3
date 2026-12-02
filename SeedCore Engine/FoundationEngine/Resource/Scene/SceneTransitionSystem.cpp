#include <FoundationEngine/Resource/Scene/SceneTransitionSystem.h>
#include <FoundationEngine/JobSystem/JobExecutor.h>
#include <FoundationEngine/Math/Algorithm.h>
#include <FoundationEngine/Resource/ResourceCache.h>
#include <FoundationEngine/Time/TimerView.h>
#include <FoundationEngine/World/World.h>
#include <FoundationEngine/World/WorldAccessor.h>

namespace SeedCore
{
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
	const SceneBlueprint* SceneTransitionSystem::LoadScene(World& world, ResourceCache& resourceCache, const std::filesystem::path& targetScene)
	{
		if (!pendingScene_.Read(targetScene))
		{
			return nullptr;
		}

		WorldAccessor::Clear(world);
		pendingScene_.Instantiate(world, resourceCache);

		return &pendingScene_;
	}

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
	void SceneTransitionSystem::LoadScene(World& world, ResourceCache& resourceCache, JobExecutor& jobExecutor, const std::filesystem::path& targetScene, const std::filesystem::path& loadingScene)
	{
		/// [JP] ロード用のシーンが読めたときだけ、ワールドを入れ替える
		/// [EN] Replace the world only when the loading scene could be read
		SceneBlueprint loadingBlueprint;
		if (loadingBlueprint.Read(loadingScene))
		{
			WorldAccessor::Clear(world);
			loadingBlueprint.Instantiate(world, resourceCache);
		}

		/// [JP] 次のシーンを裏のスレッドで読み始める
		/// [EN] Start reading the next scene on a background thread
		pendingLoadSucceeded_ = false;
		pendingFlow_.Clear();
		pendingFlow_.emplace([this, targetScene]()
			{
				pendingLoadSucceeded_ = pendingScene_.Read(targetScene);
			});
		pendingLoad_ = jobExecutor.Run(pendingFlow_);

		state_ = State::WaitingBackground;
	}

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
	void SceneTransitionSystem::LoadScene(World& world, ResourceCache& resourceCache, JobExecutor& jobExecutor, const std::filesystem::path& targetScene, Float hideDuration, Float showDuration)
	{
		hideDuration_ = hideDuration;
		showDuration_ = showDuration;
		timer_ = 0.0f;

		/// [JP] 次のシーンを裏のスレッドで読み始める
		/// [EN] Start reading the next scene on a background thread
		pendingLoadSucceeded_ = false;
		pendingFlow_.Clear();
		pendingFlow_.emplace([this, targetScene]()
			{
				pendingLoadSucceeded_ = pendingScene_.Read(targetScene);
			});
		pendingLoad_ = jobExecutor.Run(pendingFlow_);

		state_ = State::FadingOut;
	}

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
	void SceneTransitionSystem::LoadScene(World& world, ResourceCache& resourceCache, JobExecutor& jobExecutor, const std::filesystem::path& targetScene, const std::filesystem::path& loadingScene, Float hideDuration, Float showDuration)
	{
		hideDuration_ = hideDuration;
		showDuration_ = showDuration;
		timer_ = 0.0f;

		/// [JP] ロード用のシーンを、今のシーンに重ねて置く
		/// [EN] Place the loading scene on top of the current one
		SceneBlueprint loadingBlueprint;
		loadingSceneActors_.clear();
		if (loadingBlueprint.Read(loadingScene))
		{
			loadingSceneActors_ = loadingBlueprint.Instantiate(world, resourceCache);
		}

		/// [JP] 次のシーンを裏のスレッドで読み始める
		/// [EN] Start reading the next scene on a background thread
		pendingLoadSucceeded_ = false;
		pendingFlow_.Clear();
		pendingFlow_.emplace([this, targetScene]()
			{
				pendingLoadSucceeded_ = pendingScene_.Read(targetScene);
			});
		pendingLoad_ = jobExecutor.Run(pendingFlow_);

		state_ = State::CoveringLoad;
	}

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
	const SceneBlueprint* SceneTransitionSystem::Update(World& world, TimerView timer, ResourceCache& resourceCache)
	{
		if (state_ == State::Idle)
		{
			return nullptr;
		}

		/// [JP] ゴール画面などで TimeScale が 0 でも止まらないよう、実時間で進める
		/// [EN] Advance in real time so it keeps going even when TimeScale is 0, such as on a goal screen
		timer_ += timer.Frame().unscaled_;

		/// [JP] 読めていれば、ワールドを次のシーンに入れ替える
		/// [EN] If it was read, replace the world with the next scene
		const SceneBlueprint* placed = nullptr;
		auto swap = [&]()
			{
				if (!pendingLoadSucceeded_)
				{
					return;
				}

				WorldAccessor::Clear(world);
				pendingScene_.Instantiate(world, resourceCache);
				placed = &pendingScene_;
			};

		switch (state_)
		{
		case State::WaitingBackground:
			if (pendingLoad_.valid() && pendingLoad_.wait_for(std::chrono::seconds(0)) == std::future_status::ready)
			{
				swap();
				state_ = State::Idle;
			}
			break;
		case State::FadingOut:
			/// [JP] 真っ暗になり、読み終わってもいたら入れ替えて明るくし始める
			/// [EN] Once fully dark and done reading, swap and start fading back in
			if (FadeAlpha() >= 1.0f && pendingLoad_.valid() && pendingLoad_.wait_for(std::chrono::seconds(0)) == std::future_status::ready)
			{
				swap();
				timer_ = 0.0f;
				state_ = State::FadingIn;
			}
			break;
		case State::FadingIn:
			if (timer_ >= showDuration_)
			{
				state_ = State::Idle;
			}
			break;
		case State::CoveringLoad:
			if (timer_ >= hideDuration_)
			{
				/// [JP] 覆い終わったら、ロード用のシーン以外の一番上のアクターを子ごと消す
				/// [EN] Once covered, destroy every top-level actor outside the loading scene, children included
				ActorRegistry& actors = WorldAccessor::Actors(world);
				EntityID current = actors.Root();
				while (current != EntityID{})
				{
					const ActorRecord* record = actors.Record(current);
					EntityID next = record ? record->nextSibling_ : EntityID{};

					Actor actor = WorldAccessor::Make(world, current);
					if (std::find(loadingSceneActors_.begin(), loadingSceneActors_.end(), actor) == loadingSceneActors_.end())
					{
						world.DestroyActor(actor);

						/// [JP] 消したときの処理で次のアクターも消えていたら、先頭から見直す
						/// [EN] If destroying it also removed the next actor, look again from the top
						if (next != EntityID{} && !actors.Record(next))
						{
							next = actors.Root();
						}
					}
					current = next;
				}

				state_ = State::WaitingLoading;
			}
			break;
		case State::WaitingLoading:
			/// [JP] 読み終わったら、覆いの下に次のシーンを置く
			/// [EN] Once read, place the next scene under the cover
			if (pendingLoad_.valid() && pendingLoad_.wait_for(std::chrono::seconds(0)) == std::future_status::ready)
			{
				if (pendingLoadSucceeded_)
				{
					pendingScene_.Instantiate(world, resourceCache);
					placed = &pendingScene_;
				}

				timer_ = 0.0f;
				state_ = State::Revealing;
			}
			break;
		case State::Revealing:
			/// [JP] 覆いを外し終わったら、ロード用のシーンのアクターを消す
			/// [EN] Once uncovered, destroy the loading scene's actors
			if (timer_ >= showDuration_)
			{
				for (Actor actor : loadingSceneActors_)
				{
					world.DestroyActor(actor);
				}
				loadingSceneActors_.clear();

				state_ = State::Idle;
			}
			break;
		default:
			break;
		}

		return placed;
	}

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
	void SceneTransitionSystem::Reset()
	{
		/// [JP] 裏のスレッドが pendingScene_ を書き終わるまで待つ
		/// [EN] Wait until the background thread has finished writing pendingScene_
		if (pendingLoad_.valid())
		{
			pendingLoad_.wait();
		}
		pendingFlow_.Clear();
		pendingLoadSucceeded_ = false;

		loadingSceneActors_.clear();
		timer_ = 0.0f;

		state_ = State::Idle;
	}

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
	Bool SceneTransitionSystem::Transitioning()const
	{
		return state_ != State::Idle;
	}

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
	Float SceneTransitionSystem::FadeAlpha()const
	{
		switch (state_)
		{
		case State::FadingOut:
			return hideDuration_ > 0.0f ? Clamp(timer_ / hideDuration_, 0.0f, 1.0f) : 1.0f;
		case State::FadingIn:
			return showDuration_ > 0.0f ? 1.0f - Clamp(timer_ / showDuration_, 0.0f, 1.0f) : 0.0f;
		default:
			return 0.0f;
		}
	}
}
