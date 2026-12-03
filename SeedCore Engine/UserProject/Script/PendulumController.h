#pragma once
#include <FoundationEngine/SeedScript.h>
#include<SeedCore/ScComponent.h>

class StopController;

class PendulumController :public SeedCore::SeedScript
{
public:
	void OnStart();
	void OnFixedTick(float elapsedTime);
	void OnInspectorGUI();
    
	SC_REFLECTION_FIELD()
		float rotateSpeed;
	SC_REFLECTION_FIELD()
		float targetAngle = 90.0f;
private:

	StopController* myStopController;
	SeedCore::Rotation* rotation;
	SeedCore::Rigidbody* rigidbody;
	SeedCore::Position* position;
	SeedCore::AngularVelocity* angularVelocity;
	SeedCore::LinearVelocity* linearVelocity;

	bool isFowardRotate = true;

	float rotateRate = 0.0f;

	SeedCore::Vector3 startPosition;

	SeedCore::Quaternion startQuaternion;
	SeedCore::Quaternion endQuaternion;

	SeedCore::Uint32 defaultMaterial_;
	SeedCore::Uint32 stopMaterial_;
};
REGISTER_COMPONENT(PendulumController);
