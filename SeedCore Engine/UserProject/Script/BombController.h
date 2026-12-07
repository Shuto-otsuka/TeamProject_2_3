#pragma once
#include <FoundationEngine/Prelude.h>
#include <FoundationEngine/SeedScript.h>
#include<SeedCore/ScComponent.h>

class StopController;

class BombController :public SeedCore::SeedScript
{
public:
	void OnStart();
	void OnTick(float elapsedTime);
	void OnFixedTick(float elapsedTime);
	void OnEditorTick(float elapsedTime);
	void OnInspectorGUI();
	void UpdateMoveTarget();

	SC_REFLECTION_FIELD()
		float moveX;
	SC_REFLECTION_FIELD()
		float moveZ;
	SC_REFLECTION_FIELD()
		float moveSpeed;
	SC_REFLECTION_FIELD()
		float turnSpeed;
	SC_REFLECTION_FIELD()
		float explosionInterval;
	SC_REFLECTION_FIELD()
		float explosionRadius;
	SC_REFLECTION_FIELD()
		bool startX = true;
	SC_REFLECTION_FIELD()
		SeedCore::Vector3 timerOffset = SeedCore::Vector3::Zero;

private:
	SeedCore::Vector3 targetPoints[4];
	int startNum = 0;
	int endNum = 1;

	float moveRate = 0.0f;
	float nextStartMoveRate = 0.0f;
	float explosionTimer = 0.0f;
	float bombCountAudioPlayTime = 2.7f;

	bool isBlocked = false;
	bool isBombCountAudioPlayed = false;

	SeedCore::String blockActorName;

	SeedCore::Actor bombTimer;
	SeedCore::Actor thirdPersonCameraActor;
	SeedCore::Actor firstPersonCameraActor;
	SeedCore::Actor player;
	SeedCore::Actor announce;
	SeedCore::Text* bombTimerText;
	SeedCore::Position* bombTimerPosition;
	SeedCore::Rigidbody* myRigid;
	SeedCore::Rotation* rotation;
	SeedCore::LinearVelocity* linearVelocity;
	SeedCore::AngularVelocity* angularVelocity;
	SeedCore::AudioSource* explosionAudio;
	SeedCore::AudioSource* bombCountAudio;
	StopController* stopController;

	SeedCore::Uint32 defaultMaterial_;
	SeedCore::Uint32 stopMaterial_;
};
REGISTER_COMPONENT(BombController);
