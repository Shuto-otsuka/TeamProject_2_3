#pragma once
#include <FoundationEngine/Prelude.h>
#include <FoundationEngine/SeedScript.h>
#include <SeedCore/ScComponent.h>

class SynchroMarkerController : public SeedCore::SeedScript
{
public:
	void OnStart();
	void OnTick(float elapsedTime);

	SC_PAYLOAD_FIELD_EX("追従アクター",Actor)
		SeedCore::Uint32 followActorID;
	SC_REFLECTION_FIELD_EX("回転を追従させるかどうか")
		bool rotateFollow = false;

private:
	SeedCore::Actor followActor;
	SeedCore::Vector3 localPosition;
};
REGISTER_COMPONENT(SynchroMarkerController);
