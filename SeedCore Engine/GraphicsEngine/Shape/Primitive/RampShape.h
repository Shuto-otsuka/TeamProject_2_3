#pragma once
#include <FoundationEngine/SeedScript.h>

namespace SeedCore
{
	struct RampShape
	{
		SC_PAYLOAD_FIELD_EX("テクスチャID", Texture)
		Uint32 textureID_ = 0;

		SC_REFLECTION_FIELD_CONDITION(textureID_ != 0)
		SC_REFLECTION_FIELD_EX("UVの繰り返し")
		Vector2 uvScale_ = Vector2::One;

		SC_REFLECTION_FIELD_CONDITION(textureID_ != 0)
		SC_REFLECTION_FIELD_EX("UVのずらし")
		Vector2 uvOffset_ = Vector2::Zero;

		SC_REFLECTION_FIELD_EX("色")
		Color color_ = Color::White;

		SC_REFLECTION_CLAMPED_EX("サイズ", 0.001f, 10000.0f)
		Vector3 size_ = Vector3::One;
	};
	REGISTER_COMPONENT(RampShape, "Geometry/Shape", ComponentStorage::Archetype);
}