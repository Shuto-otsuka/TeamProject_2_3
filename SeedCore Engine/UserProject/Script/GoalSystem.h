#pragma once
#include <SeedCore/ScScript.h>
#include <SeedCore/ScComponent.h>
#include <SeedCore/ScCoroutine.h>

class GoalSystem :public SeedCore::SeedScript
{
public:
	SC_PAYLOAD_FIELD_EX("遷移先シーン", Scene)
	SeedCore::Uint32 nextSceneID_ = 0;

	SC_PAYLOAD_FIELD_EX("タイトルシーン", Scene)
	SeedCore::Uint32 titleSceneID_ = 0;

	SC_PAYLOAD_FIELD_EX("リトライ先シーン", Scene)
	SeedCore::Uint32 retrySceneID_ = 0;

	SC_PAYLOAD_FIELD_EX("ローディングシーン", Scene)
	SeedCore::Uint32 loadingSceneID_ = 0;

	SC_REFLECTION_CLAMPED_EX("範囲", 0.0f, 10000.0f)
	float range_ = 1.0f;

public:
	void OnStart();

	void OnTick(float elapsedTime);

	void OnEditorTick(float elapsedTime);

private:
	void ApplyResult();

	SC_CONSTEX float directionTime_ = 1.0f;

	bool isGoal_ = false;

	bool isDecided_ = false;

	float resultTimer_ = 0.0f;
	float textSizeXRate = 0.33f;
	float resultScrollSpeed = 200.0f;

	SeedCore::Actor resultActor_;
	SeedCore::Actor toNextSceneActor_;
	SeedCore::Actor toTitleSceneActor_;
	SeedCore::Actor toRetrySceneActor_;
	SeedCore::Actor player_;
	SeedCore::Actor resultScrollActor_;
	SeedCore::Actor crossHairActor_;

	SeedCore::AudioSource* clearAudio;
	SeedCore::AudioSource* onCursorAudio;
	SeedCore::AudioSource* clickAudio;
};
REGISTER_COMPONENT(GoalSystem);