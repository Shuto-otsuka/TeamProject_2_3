#pragma once
#include <FoundationEngine/SeedScript.h>

namespace SeedCore
{
	enum class WiperRule
	{
		Linear,
		Radial,
		Angle,
		Noise,
		Texture,
	};

	enum class WiperPattern
	{
		None,
		Circle,
		Diamond,
		Square,
		Texture,
	};

	struct Wiper
	{
		SC_REFLECTION_CLAMPED_EX("進行度", 0.0f, 1.0f)
		Float progress_ = 0.0f;

		SC_REFLECTION_CLAMPED_EX("ぼかし幅", 0.01f, 1.0f)
		Float softness_ = 0.3f;

		SC_REFLECTION_FIELD_EX("反転")
		Bool invert_ = false;

		SC_REFLECTION_FIELD_EX("方式")
		WiperRule rule_ = WiperRule::Linear;

		SC_REFLECTION_FIELD_CONDITION(rule_ == WiperRule::Linear)
		SC_REFLECTION_CLAMPED_EX("角度", -180.0f, 180.0f)
		Float angle_ = 45.0f;

		SC_REFLECTION_FIELD_CONDITION(rule_ == WiperRule::Radial || rule_ == WiperRule::Angle)
		SC_REFLECTION_FIELD_EX("中心")
		Vector2 center_ = Vector2(0.5f, 0.5f);

		SC_REFLECTION_FIELD_CONDITION(rule_ == WiperRule::Texture)
		SC_PAYLOAD_FIELD_EX("ルールテクスチャ", Texture)
		Uint32 ruleTextureID_ = 0;

		SC_REFLECTION_CLAMPED_EX("セルサイズ", 0.0f, 512.0f)
		Float cell_ = 0.0f;

		SC_REFLECTION_FIELD_CONDITION(cell_ > 0.0f)
		SC_REFLECTION_FIELD_EX("セル形状")
		WiperPattern pattern_ = WiperPattern::Circle;

		SC_REFLECTION_FIELD_CONDITION(cell_ > 0.0f && pattern_ == WiperPattern::Texture)
		SC_PAYLOAD_FIELD_EX("形状テクスチャ", Texture)
		Uint32 patternTextureID_ = 0;

		SC_REFLECTION_FIELD_EX("色")
		Color color_ = Color::Black;

		SC_PAYLOAD_FIELD_EX("カバーテクスチャ", Texture)
		Uint32 coverTextureID_ = 0;
	};
	REGISTER_COMPONENT(Wiper, "PostProcess", ComponentStorage::SparseSet);
}