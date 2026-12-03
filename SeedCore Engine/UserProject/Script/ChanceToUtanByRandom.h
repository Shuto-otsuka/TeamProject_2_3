#pragma once
#include <SeedCore/ScScript.h>

class ChanceToUtanByRandom :public SeedCore::SeedScript
{
public:
	void OnStart();

public:
	SC_REFLECTION_CLAMPED_EX("空の確率の分母", 2, 8192)
	int denominatorSky_ = 4096;

	SC_REFLECTION_CLAMPED_EX("プレイヤーの確率の分母", 2, 8192)
	int denominatorPlayer_ = 4096;
};
REGISTER_COMPONENT(ChanceToUtanByRandom, "Utan");