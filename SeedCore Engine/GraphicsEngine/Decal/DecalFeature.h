#pragma once
#include <GraphicsEngine/RenderGraph/RenderFeature.h>
#include <GraphicsEngine/Decal/DecalShader.h>

namespace SeedCore
{
	class DecalFeature :public RenderFeature<DecalFeature>
	{
	public:
		SC_RENDER_RESOURCES
		(
			SC_RENDER_CONTRACT(List, RenderResourceDesc::FixedBuffer(sizeof(DecalStructuredBuffer), 1), RenderResourceScope::Frame, RenderResourceLifetime::Upload),
			SC_RENDER_CONTRACT(Constants, RenderResourceDesc::Constant(sizeof(DecalConstantBuffer)), RenderResourceScope::Frame, RenderResourceLifetime::Upload)
		);

	public:
		struct ResolveStage;

	public:
		void Create(RenderDevice& device);

		void Gather(const RenderScene& scene, RenderFrame& frame);

		void Prepare(const RenderFrame& frame, RenderUpload& upload);

	private:
		ComputePipeline<DecalResolveDescription> resolvePipeline_;

		DynamicArray<DecalStructuredBuffer> decals_;

		DecalConstantBuffer constants_;

		Uint64 frame_ = 0;
	};
}