#pragma once
#include <SeedCore/ScScript.h>

class ChanceToUtanByRandom :public SeedCore::SeedScript
{
public:
	void OnStart();

public:
	SC_REFLECTION_CLAMPED_EX("確率の分母", 2, 8192)
	int denominator_ = 4096;
};
REGISTER_COMPONENT(ChanceToUtanByRandom, "Utan");