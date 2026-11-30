#pragma once
#include <FoundationEngine/Prelude.h>
#include <FoundationEngine/SeedScript.h>
#include <SeedCore/ScComponent.h>

class AreaUIController :public SeedCore::SeedScript
{
public:
	void OnStart();
	void OnTick(float elapsedTime);

private:
	SeedCore::Actor areaText1;
	SeedCore::Actor areaText2;
	SeedCore::Actor areaText3;
	SeedCore::Actor areaBorder1;
	SeedCore::Actor areaBorder2;
	SeedCore::Actor areaBorder3;
	SeedCore::Actor player;

	SeedCore::Vector2 textPosition1;
	SeedCore::Vector2 textPosition2;
};
REGISTER_COMPONENT(AreaUIController);
