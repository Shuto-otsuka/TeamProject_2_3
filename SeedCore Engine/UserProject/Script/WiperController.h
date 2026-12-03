#pragma once
#include <SeedCore/ScScript.h>
#include <SeedCore/ScComponent.h>
#include <SeedCore/ScCoroutine.h>

class WiperController :public SeedCore::SeedScript
{
public:
	void OnStart();

	void OnDestroy();

private:
	SeedCore::Coroutine Play();

	SeedCore::DelegateHandle handle_;

	bool loaded_ = false;
};
REGISTER_COMPONENT(WiperController);