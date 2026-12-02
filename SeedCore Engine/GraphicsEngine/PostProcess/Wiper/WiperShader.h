#pragma once
#include <GraphicsEngine/RenderGraph/Pipeline/ComputePipeline.h>

namespace SeedCore
{
	struct WiperConstantBuffer
	{
		Float progress_ = 0.0f;

		Float softness_ = 0.0f;

		Float angle_ = 0.0f;

		Float cell_ = 0.0f;

		Vector2 center_ = { 0.5f, 0.5f };

		Uint rule_ = 0;

		Uint pattern_ = 0;

		Uint invert_ = 0;

		Uint ruleTexture_ = SC_INVALID;

		Uint patternTexture_ = SC_INVALID;

		Uint coverTexture_ = SC_INVALID;

		StaticArray<Float, 4> color_ = { 0.0f, 0.0f, 0.0f, 0.0f };
	};
	SC_STATIC_ASSERT(WiperConstantBuffer, 64, "PostProcess/Wiper/WiperCS.hlsl");

	struct WiperResolveDescription
	{
		SC_CONSTEX ShaderPath file_ = ShaderPath::Engine("GraphicsEngine/PostProcess/Wiper/WiperCS.hlsl");

		SC_CONSTEX const Char* entryPoint_ = "main";

		SC_CONSTEX Uint32 threadGroupSizeX_ = 8;

		SC_CONSTEX Uint32 threadGroupSizeY_ = 8;
	};
}