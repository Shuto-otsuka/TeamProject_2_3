#pragma once
#include <SeedCore/ScScript.h>
#include <SeedCore/ScCoroutine.h>

class TitleControlSystem :public SeedCore::SeedScript
{
public:
	enum class PlayerPhase
	{
		Intro,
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
	void OnFixedTick(float elapsedTime);

public:
	SeedCore::Coroutine Advance();

	SeedCore::Coroutine Reveal();

	SeedCore::Coroutine Retreat();

private:
	void Fade(SeedCore::Actor actor, float alpha);

private:
	PlayerPhase playerPhase_ = PlayerPhase::Intro;

	float phaseTimer_ = 0.0f;

	float introTimer_ = 0.0f;

	float logoY_ = 0.0f;

	float startExitY_ = 0.0f;

	inline static bool introPlayed_ = false;
	//bool introPlayed_ = false; // Debug用

	inline static SeedCore::Vector3 landPosition_ = SeedCore::Vector3::Zero;

	float fade_ = 0.0f;

	float fadeTarget_ = 0.0f;

	SeedCore::Actor titleStartAudioActor1_;

	SeedCore::Actor titleStartAudioActor2_;

	int titleStartAudioState_ = 0;
};
REGISTER_COMPONENT(TitleControlSystem);
