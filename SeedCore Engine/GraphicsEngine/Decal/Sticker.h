#pragma once
#include <FoundationEngine/SeedScript.h>

namespace SeedCore
{
	struct Sticker
	{
		enum class Mapping
		{
			Stretch,
			Tile,
			TriplanarObject,
			TriplanarWorld,
		};

		SC_PAYLOAD_FIELD_EX("テクスチャID", Texture)
		Uint32 textureID_ = 0;

		SC_PAYLOAD_FIELD_EX("法線テクスチャID", Texture)
		Uint32 normalTextureID_ = 0;

		SC_REFLECTION_FIELD_EX("色")
		Color color_ = Color::White;

		SC_REFLECTION_CLAMPED_EX("不透明度", 0.0f, 1.0f)
		Float opacity_ = 1.0f;

		SC_REFLECTION_FIELD_EX("マッピング")
		Mapping mapping_ = Mapping::Stretch;

		SC_REFLECTION_FIELD_CONDITION(mapping_ != Mapping::Stretch)
		SC_REFLECTION_CLAMPED_EX("タイリング", 0.01f, 16.0f)
		Float tiling_ = 1.0f;

		SC_REFLECTION_FIELD_CONDITION(mapping_ == Mapping::TriplanarObject || mapping_ == Mapping::TriplanarWorld)
		SC_REFLECTION_CLAMPED_EX("ブレンドの鋭さ", 1.0f, 16.0f)
		Float sharpness_ = 4.0f;

		SC_REFLECTION_CLAMPED_EX("角度フェード", 0.0f, 180.0f)
		Float fade_ = 0.0f;

		SC_REFLECTION_CLAMPED_EX("奥行き", 0.01f, 1000.0f)
		Float depth_ = 10.0f;

		SC_REFLECTION_FIELD_EX("描画順")
		Int order_ = 0;
	};
	REGISTER_COMPONENT(Sticker, "Texture", ComponentStorage::Archetype);
}