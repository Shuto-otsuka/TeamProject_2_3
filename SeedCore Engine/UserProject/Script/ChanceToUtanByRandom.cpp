#include "ChanceToUtanByRandom.h"

#include <SeedCore/ScComponent.h>
#include <SeedCore/ScScene.h>

using namespace SeedCore;

void ChanceToUtanByRandom::OnStart()
{
	std::random_device device;
	std::mt19937 gen(device());
	std::uniform_int_distribution<int> dist(1, denominator_);

	if (dist(gen) == 1)
	{
		World& world = GetWorld();
		Actor environment = GetWorld().GetActor("Environment");
		SkyLight* skyLight = environment.GetComponent<SkyLight>();
		if (skyLight)
		{
			Uint32 utanID = Scene::AssetID("skymap_06.skymap");
			skyLight->skymapID_ = utanID;
		}
	}
}