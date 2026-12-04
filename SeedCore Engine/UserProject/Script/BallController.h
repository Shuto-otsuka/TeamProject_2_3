#pragma once
#include <FoundationEngine/Prelude.h>
#include <FoundationEngine/SeedScript.h>
#include<SeedCore/ScComponent.h>

class StopController;

class BallController :public SeedCore::SeedScript
{
public:
	void OnStart();
	void OnTick(float elapsedTime);

	void Respawn();

	SC_REFLECTION_FIELD()
		float respawnHeight = -10.0f;
	SC_REFLECTION_FIELD()
		float stopAirResistance = 10.0f;
	SC_REFLECTION_FIELD()
		float stopAngularResistance = 20.0f;

private:
	SeedCore::Rigidbody* myRigid;
	SeedCore::SphereCollider* myCollider;
	SeedCore::LinearVelocity* velocity;

	StopController* stopController;

	bool isRespawn = false;
	bool isStop = false;

	float respawnDuration = 0.2f;
	float respawnTimer = 0.0f;
	float noStopAirResistance;
	float noStopAngularResistance;

	SeedCore::Vector3 startPosition;

	SeedCore::Uint32 defaultMaterial_;
	SeedCore::Uint32 stopMaterial_;
};
REGISTER_COMPONENT(BallController);
