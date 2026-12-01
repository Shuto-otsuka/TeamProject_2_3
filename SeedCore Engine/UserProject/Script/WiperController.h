#pragma once
#include <SeedCore/ScScript.h>
#include <SeedCore/ScComponent.h>
#include <SeedCore/ScCoroutine.h>

class WiperController :public SeedCore::SeedScript
{
public:
	void OnStart();

private:
	SeedCore::Coroutine Play();
};
REGISTER_COMPONENT(WiperController);