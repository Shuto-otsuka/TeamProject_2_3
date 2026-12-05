#pragma once
#include <SeedCore/ScScript.h>
#include <SeedCore/ScComponent.h>

class StopController;

class FloorMoveSystem :public SeedCore::SeedScript
{
public:
	enum class MoveType
	{
		PingPong,
		Repeat,
		Circuit,
	};

public:
	SC_REFLECTION_FIELD_EX("動き方")
	MoveType moveType_ = MoveType::PingPong;

	SC_REFLECTION_FIELD_EX("床からのProbeの相対位置")
	SeedCore::DynamicArray<SeedCore::Vector3> localPositions_;

	SC_REFLECTION_CLAMPED_EX("速度", 0.0f, 10000.0f)
	float scalarSpeed_ = 1.0f;

	SC_REFLECTION_FIELD_EX("端での待ち時間")
	float waitTime_ = 0.5f;

	SC_REFLECTION_FIELD_EX("電力を用いるか")
	bool isCanCircuit_ = false;

	SC_REFLECTION_FIELD_CONDITION(isCanCircuit_)
	SC_PAYLOAD_FIELD_EX("起動元回路", Actor)
	SeedCore::Uint32 circuitActorID_ = 0;

	SC_REFLECTION_FIELD_EX("デバッグアローを描画するか")
	bool isDebugArrowDraw_ = true;

	SC_REFLECTION_FIELD_EX("点線を描画するか")
	bool isDotDraw_ = true;

	SC_REFLECTION_CLAMPED_EX("点線の間隔", 0.01f, 10000.0f)
	float dotSpacing_ = 0.5f;

public:
	void OnStart();

	void OnFixedTick(float elapsedTime);

	void OnEditorTick(float elapsedTime);

private:
	StopController* stopController_ = nullptr;

	SeedCore::Vector3 currentTarget_ = SeedCore::Vector3::Zero;

	SeedCore::Vector3 cachePosition_ = SeedCore::Vector3::Zero;

	SeedCore::Quaternion cacheRotation_ = SeedCore::Quaternion::Identity;

	int startIndex_ = 0;

	int pingPongDirection_ = 1;

	float progress_ = 0.0f;

	float waitTimer_ = 0.0f;

	float nextStartProgress_ = 0.0f;

	bool isMoveLock_ = false;

	SeedCore::Actor circuitActor_;

	SeedCore::Uint32 defaultMaterial_;
	SeedCore::Uint32 stopMaterial_;
};
REGISTER_COMPONENT(FloorMoveSystem);