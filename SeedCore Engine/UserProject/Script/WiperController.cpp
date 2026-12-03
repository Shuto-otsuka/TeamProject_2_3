#include "WiperController.h"

#include <SeedCore/ScMath.h>
#include <SeedCore/ScScene.h>
#include <FoundationEngine/Time/GameTimer.h>

using namespace SeedCore;

void WiperController::OnStart()
{
	handle_ = Scene::BindLoaded([this](const String&) { loaded_ = true; });
	Play();
}

void WiperController::OnDestroy()
{
	Scene::UnbindLoaded(handle_);
}

Coroutine WiperController::Play()
{
	float progress = 0.0f;
	while (progress < 1.0f)
	{
		progress = Min(1.0f, progress + GetWorld().GetService<GameTimer>()->Frame().unscaled_ / 0.5f);
		if (Wiper* wiper = GetActor().GetComponent<Wiper>())
		{
			wiper->invert_ = false;
			wiper->progress_ = progress;
		}
		SC_COROUTINE(Coroutine::WaitForFrames(1));
	}

	while (!loaded_)
	{
		SC_COROUTINE(Coroutine::WaitForFrames(1));
	}

	progress = 0.0f;
	while (progress < 1.0f)
	{
		float deltaTime = Min(GetWorld().GetService<GameTimer>()->Frame().unscaled_, 1.0f / 30.0f);
		progress = Min(1.0f, progress + deltaTime / 0.5f);
		if (Wiper* wiper = GetActor().GetComponent<Wiper>())
		{
			wiper->invert_ = true;
			wiper->progress_ = progress;
		}
		SC_COROUTINE(Coroutine::WaitForFrames(1));
	}
}