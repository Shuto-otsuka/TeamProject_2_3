#include <FoundationEngine/Resource/Scene/Scene.h>
#include <FoundationEngine/Resource/Scene/SceneSystem.h>

namespace SeedCore
{
	SceneSystem* Scene::system_ = nullptr;

	const String Scene::emptyName_;

	/**
	* [JP]
	* 次のフレームで、すぐにシーンを切り替える。
	*
	* @brief すぐに切り替える
	* @param targetScene 切り替え先のシーンのパス
	*
	* [EN]
	* Switches the scene right away on the next frame.
	*
	* @brief Switches immediately
	* @param targetScene Path of the scene to switch to
	*/
	void Scene::Change(const std::filesystem::path& targetScene)
	{
		if (!system_)
		{
			return;
		}

		system_->Change(targetScene);
	}

	/**
	* [JP]
	* 次のフレームで、すぐにシーンを切り替える。
	*
	* @brief すぐに切り替える
	* @param targetScene 切り替え先のシーンのアセット ID
	*
	* [EN]
	* Switches the scene right away on the next frame.
	*
	* @brief Switches immediately
	* @param targetScene Asset ID of the scene to switch to
	*/
	void Scene::Change(Uint32 targetScene)
	{
		if (!system_)
		{
			return;
		}

		system_->Change(targetScene);
	}

	/**
	* [JP]
	* ロード用のシーンを出しておき、裏で読み終わったら切り替える。
	*
	* @brief ロード画面つきで切り替える
	* @param targetScene  切り替え先のシーンのパス
	* @param loadingScene 読み込み中に出すシーンのパス
	*
	* [EN]
	* Shows the loading scene, then switches once loading finishes in the background.
	*
	* @brief Switches with a loading screen
	* @param targetScene  Path of the scene to switch to
	* @param loadingScene Path of the scene shown while loading
	*/
	void Scene::Change(const std::filesystem::path& targetScene, const std::filesystem::path& loadingScene)
	{
		if (!system_)
		{
			return;
		}

		system_->Change(targetScene, loadingScene);
	}

	/**
	* [JP]
	* ロード用のシーンを出しておき、裏で読み終わったら切り替える。
	*
	* @brief ロード画面つきで切り替える
	* @param targetScene  切り替え先のシーンのアセット ID
	* @param loadingScene 読み込み中に出すシーンのアセット ID
	*
	* [EN]
	* Shows the loading scene, then switches once loading finishes in the background.
	*
	* @brief Switches with a loading screen
	* @param targetScene  Asset ID of the scene to switch to
	* @param loadingScene Asset ID of the scene shown while loading
	*/
	void Scene::Change(Uint32 targetScene, Uint32 loadingScene)
	{
		if (!system_)
		{
			return;
		}

		system_->Change(targetScene, loadingScene);
	}

	/**
	* [JP]
	* 画面を暗くしてから切り替え、また明るくする。
	*
	* @brief フェードで切り替える
	* @param targetScene     切り替え先のシーンのパス
	* @param fadeOutDuration 暗くなるまでの秒数
	* @param fadeInDuration  明るくなるまでの秒数
	*
	* [EN]
	* Fades the screen out, switches, then fades back in.
	*
	* @brief Switches with a fade
	* @param targetScene     Path of the scene to switch to
	* @param fadeOutDuration Seconds until the screen is dark
	* @param fadeInDuration  Seconds until the screen is bright again
	*/
	void Scene::Change(const std::filesystem::path& targetScene, Float fadeOutDuration, Float fadeInDuration)
	{
		if (!system_)
		{
			return;
		}

		system_->Change(targetScene, fadeOutDuration, fadeInDuration);
	}

	/**
	* [JP]
	* 画面を暗くしてから切り替え、また明るくする。
	*
	* @brief フェードで切り替える
	* @param targetScene     切り替え先のシーンのアセット ID
	* @param fadeOutDuration 暗くなるまでの秒数
	* @param fadeInDuration  明るくなるまでの秒数
	*
	* [EN]
	* Fades the screen out, switches, then fades back in.
	*
	* @brief Switches with a fade
	* @param targetScene     Asset ID of the scene to switch to
	* @param fadeOutDuration Seconds until the screen is dark
	* @param fadeInDuration  Seconds until the screen is bright again
	*/
	void Scene::Change(Uint32 targetScene, Float fadeOutDuration, Float fadeInDuration)
	{
		if (!system_)
		{
			return;
		}

		system_->Change(targetScene, fadeOutDuration, fadeInDuration);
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
	* @note  時間は TimeScale の影響を受けない
	*
	* [EN]
	* Lays the loading scene over the current one to cover the screen, then uncovers it once loading finishes.
	*
	* @brief Switches with a cover effect
	* @param targetScene    Path of the scene to switch to
	* @param loadingScene   Path of the scene that covers the screen
	* @param coverDuration  Seconds until the screen is covered
	* @param revealDuration Seconds until the screen is uncovered
	* @note  The durations ignore TimeScale
	*/
	void Scene::Change(const std::filesystem::path& targetScene, const std::filesystem::path& loadingScene, Float coverDuration, Float revealDuration)
	{
		if (!system_)
		{
			return;
		}

		system_->Change(targetScene, loadingScene, coverDuration, revealDuration);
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
	* @note  時間は TimeScale の影響を受けない
	*
	* [EN]
	* Lays the loading scene over the current one to cover the screen, then uncovers it once loading finishes.
	*
	* @brief Switches with a cover effect
	* @param targetScene    Asset ID of the scene to switch to
	* @param loadingScene   Asset ID of the scene that covers the screen
	* @param coverDuration  Seconds until the screen is covered
	* @param revealDuration Seconds until the screen is uncovered
	* @note  The durations ignore TimeScale
	*/
	void Scene::Change(Uint32 targetScene, Uint32 loadingScene, Float coverDuration, Float revealDuration)
	{
		if (!system_)
		{
			return;
		}

		system_->Change(targetScene, loadingScene, coverDuration, revealDuration);
	}

	/**
	* [JP]
	* シーンが読み込まれたときに呼ばれる関数を登録する。
	* 同じシーンへ切り替えたときも呼ばれる。
	*
	* @brief 読み込み通知を登録する
	* @param callback 読み込まれたシーンの名前を受け取る関数
	* @return 登録を外すときに使うハンドル
	* @note  登録した側が消える前に UnbindLoaded で外す
	*
	* [EN]
	* Registers a function called whenever a scene is loaded.
	* It is also called when switching to the same scene.
	*
	* @brief Registers a load notification
	* @param callback Function that receives the loaded scene's name
	* @return Handle used to remove the registration
	* @note  Remove it with UnbindLoaded before the owner goes away
	*/
	DelegateHandle Scene::BindLoaded(std::function<void(const String& name)> callback)
	{
		if (!system_)
		{
			return DelegateHandle();
		}

		return system_->BindLoaded(std::move(callback));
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
	void Scene::UnbindLoaded(DelegateHandle handle)
	{
		if (!system_)
		{
			return;
		}

		system_->UnbindLoaded(handle);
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
	Float Scene::FadeAlpha()
	{
		if (!system_)
		{
			return 0.0f;
		}

		return system_->FadeAlpha();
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
	Uint32 Scene::AssetID(const String& path)
	{
		if (!system_)
		{
			return 0;
		}

		return system_->AssetID(path);
	}

	/**
	* [JP]
	* いま開いているシーンの名前。
	*
	* @brief 今のシーン名
	* @return SceneSystem が無いときは空の文字列
	*
	* [EN]
	* The name of the scene that is open now.
	*
	* @brief Current scene name
	* @return An empty string when there is no SceneSystem
	*/
	const String& Scene::CurrentName()
	{
		if (!system_)
		{
			return emptyName_;
		}

		return system_->CurrentName();
	}
}
