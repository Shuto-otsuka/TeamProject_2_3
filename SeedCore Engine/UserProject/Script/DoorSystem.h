#pragma once
#include <SeedCore/ScScript.h>
#include <SeedCore/ScMath.h>
#include <SeedCore/ScComponent.h>

class DoorSystem :public SeedCore::SeedScript
{
public:
	SC_PAYLOAD_FIELD_EX("起動元回路", Actor)
	SeedCore::Uint32 circuitActorID_ = 0;

	SC_REFLECTION_CLAMPED_EX("沈む距離", 0.0f, 10000.0f)
	float sinkDistance_ = 1.0f;

	SC_REFLECTION_CLAMPED_EX("開くまでの時間", 0.0f, 10000.0f)
	float openTime_ = 1.0f;

	SC_REFLECTION_CLAMPED_EX("閉まるまでの時間", 0.0f, 10000.0f)
	float closeTime_ = 0.3f;

	SC_REFLECTION_FIELD_EX("開いたときアナウンスするかどうか")
		bool openAnnounce = false;

public:
	void OnStart();
	void OnTick(float elapsedTime);

	void OnFixedTick(float elapsedTime);

	void OnEditorTick(float elapsedTime);

private:
	SeedCore::Actor circuitActor_;
	SeedCore::Actor announceActor_;
	SeedCore::Actor switchCountTextActor_;
	SeedCore::Actor player_;
	SeedCore::Actor thirdPersonCameraActor_;
	SeedCore::Actor firstPersonCameraActor_;

	SeedCore::Vector3 cachePosition_ = SeedCore::Vector3::Zero;

	SeedCore::Quaternion cacheRotation_ = SeedCore::Quaternion::Identity;

	float progress_ = 0.0f;
	float clearTimer = 0.0f;
	float textDeleteClearTime = 5.0f;

	bool wasPowerd = false;
	bool textDisplay = true;

	SeedCore::AudioSource* openAudio;
	SeedCore::AudioSource* closeAudio;
};
REGISTER_COMPONENT(DoorSystem);