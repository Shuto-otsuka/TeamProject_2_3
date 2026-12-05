#pragma once
#include <FoundationEngine/Log/Assert.h>

namespace SeedCore
{
	enum class LightType :Uint32
	{
		Point,
		Spot,
		Rect,
	};

	struct LightStructuredBuffer
	{
		Vector3 position_ = Vector3::Zero;
		Float range_ = 0.0f;

		Vector3 color_ = Vector3::Zero;
		Float intensity_ = 0.0f;

		Vector3 direction_ = Vector3::Zero;
		LightType type_ = LightType::Point;

		Vector3 right_ = Vector3::Zero;
		Float halfWidth_ = 0.0f;

		Vector3 up_ = Vector3::Zero;
		Float halfHeight_ = 0.0f;

		Float cosHalfAngle_ = 0.0f;
		Float softness_ = 0.0f;
		Uint shadowIndex_ = SC_INVALID;
		Uint lightStructuredBufferPadding0_ = 0;
	};
	SC_STATIC_ASSERT(LightStructuredBuffer, 96, "Light/Light.hlsli");

	struct LightConstantBuffer
	{
		Vector3 sunDirection_ = Vector3::Down;
		Float sunIntensity_ = 0.0f;

		Vector3 sunColor_ = Vector3::Zero;
		Float sunAngularRadius_ = 0.02f;

		Vector3 moonColor_ = Vector3::Zero;
		Float moonIntensity_ = 0.0f;

		Float moonAngularRadius_ = 0.02f;
		Float moonPhase_ = 0.0f;
		Float nightFactor_ = 0.0f;
		Uint lightCount_ = 0;

		Float skyIntensity_ = 0.0f;
		Uint lightConstantPadding0_[3] = { 0, 0, 0 };
	};
	SC_STATIC_ASSERT(LightConstantBuffer, 80, "Light/Light.hlsli");
}
