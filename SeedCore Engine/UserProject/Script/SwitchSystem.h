#pragma once
#include <SeedCore/ScScript.h>
#include <SeedCore/ScMath.h>
#include<SeedCore/ScComponent.h>

class SwitchSystem :public SeedCore::SeedScript
{
public:
	enum class Mode
	{
		Momentary,
		Toggle,
		Latch,
	};

	enum class Shape
	{
		Sphere,
		Box,
	};

public:
	SC_REFLECTION_FIELD_EX("動作")
	Mode mode_ = Mode::Momentary;

	SC_REFLECTION_FIELD_EX("判定の形")
	Shape shape_ = Shape::Sphere;

	SC_REFLECTION_FIELD_EX("判定サイズ")
	SeedCore::Vector3 detectSize_ = SeedCore::Vector3::One;

	SC_REFLECTION_FIELD_EX("判定オフセット")
	SeedCore::Vector3 detectOffset_ = SeedCore::Vector3::Zero;

	SC_REFLECTION_FIELD_EX("対象タグ")
	SeedCore::DynamicArray<SeedCore::String> targetTags_;

	SC_REFLECTION_CLAMPED_EX("クールタイム", 0.0f, 10000.0f)
	float cooltime_ = 1.0f;

	SC_REFLECTION_FIELD_EX("オンになるための最低押下時間")
	float minPushTime_ = 0.0f;

	SC_REFLECTION_FIELD_EX("判定範囲を描画するか")
	bool isDebugAreaDraw_ = true;

public:
	void OnStart();

	void OnTick(float elapsedTime);

	void OnEditorTick(float elapsedTime); 

public:
	bool IsOn()const;

private:
	void WaitGaugeSetActive(bool active);

	bool isOn_ = false;

	bool wasInside_ = false;

	float cooltimer_ = 0.0f;

	float pushTimer_ = 0.0f;

	float waitGaugeSizeXMax_ = 142.0f;

	SeedCore::Actor waitGauge_;
	SeedCore::Actor player_;

	SeedCore::Uint32 offMaterialID_ = 0;

	SeedCore::Uint32 onMaterialID_ = 0;

	SeedCore::AudioSource* pushAudio_ = nullptr;
	SeedCore::AudioSource* releaseAudio_ = nullptr;
};
REGISTER_COMPONENT(SwitchSystem);