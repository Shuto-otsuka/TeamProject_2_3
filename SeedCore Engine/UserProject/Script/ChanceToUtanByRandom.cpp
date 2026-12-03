#include "ChanceToUtanByRandom.h"

#include <SeedCore/ScComponent.h>
#include <SeedCore/ScScene.h>
#include <SeedCore/ScLog.h>

using namespace SeedCore;

void ChanceToUtanByRandom::OnStart()
{
	std::random_device device1;
	std::mt19937 gen1(device1());
	std::uniform_int_distribution<int> dist1(1, denominatorSky_);
	if (dist1(gen1) == 1)
	{
		SC_LOG_NOTICE("うーたん！！！！");
		World& world = GetWorld();
		Actor environment = GetWorld().GetActor("Environment");
		SkyLight* skyLight = environment.GetComponent<SkyLight>();
		if (skyLight)
		{
			Uint32 utanID = Scene::AssetID("skymap_06.skymap");
			skyLight->skymapID_ = utanID;
		}
	}

	std::random_device device2;
	std::mt19937 gen2(device2());
	std::uniform_int_distribution<int> dist2(1, denominatorPlayer_);
	if (dist1(gen1) == 1)
	{
		SC_LOG_NOTICE("うーたんPlayer！！！！");
		World& world = GetWorld();
		Actor player = GetWorld().GetActor("Player");
		Material* material = player.GetComponent<Material>();
		if (material)
		{
			Uint32 utanID = Scene::AssetID("player_M_U.material");
			material->Set(utanID, "player_M");
		}
	}
}