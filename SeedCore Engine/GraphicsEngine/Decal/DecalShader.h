#pragma once
#include <GraphicsEngine/RenderGraph/Pipeline/ComputePipeline.h>

namespace SeedCore
{
	struct DecalResolveDescription
	{
		SC_CONSTEX ShaderPath file_ = ShaderPath::Engine("GraphicsEngine/Decal/DecalResolveCS.hlsl");

		SC_CONSTEX const Char* entryPoint_ = "main";

		SC_CONSTEX Uint32 threadGroupSizeX_ = 8;

		SC_CONSTEX Uint32 threadGroupSizeY_ = 8;
	};

	struct DecalConstantBuffer
	{
		Uint32 count_ = 0;

		Vector3 decalConstantBufferPadding0_ = Vector3::Zero;
	};
	SC_STATIC_ASSERT(DecalConstantBuffer, 16, "Decal/Decal.hlsli");

	struct DecalStructuredBuffer
	{
		Matrix inverse_ = Matrix::Identity;

		Vector3 right_ = Vector3::Right;

		Vector3 up_ = Vector3::Up;

		Vector3 forward_ = Vector3::Forward;

		Float tiling_ = 1.0f;

		Float sharpness_ = 4.0f;

		Float cutoff_ = 0.0f;

		Float opacity_ = 1.0f;

		Vector3 scale_ = Vector3::One;

		Color color_ = Color::White;

		Uint32 mapping_ = 0;

		Uint32 texture_ = SC_INVALID;

		Uint32 normal_ = SC_INVALID;

		Int32 order_ = 0;

		Uint32 layers_ = 0xFFFFFFFFu;

		Vector3 decalStructuredBufferPadding0_ = Vector3::Zero;
	};
	SC_STATIC_ASSERT(DecalStructuredBuffer, 176, "Decal/Decal.hlsli");
}