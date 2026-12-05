#pragma once
#include <SeedCore/ScScript.h>
#include <SeedCore/ScCoroutine.h>

class TitleControlSystem :public SeedCore::SeedScript
{
public:
	enum class PlayerPhase
	{
		Tilt,
		Hold,
		Return,
		Wait,
		Jump,
		Takeoff,
		Land,
		Drop,
		Select,
		Finish,
	};

public:
	void OnStart();

	void OnTick(float elapsedTime);

public:
	SeedCore::Coroutine Advance();

	SeedCore::Coroutine Reveal();

private:
	PlayerPhase playerPhase_ = PlayerPhase::Tilt;

	float playerDegree_ = 0.0f;

	float phaseTimer_ = 0.0f;

	float logoY_ = 0.0f;

	float startExitY_ = 0.0f;

	inline static bool introPlayed_ = false;

	inline static SeedCore::Vector3 landPosition_ = SeedCore::Vector3::Zero;
};
REGISTER_COMPONENT(TitleControlSystem);
