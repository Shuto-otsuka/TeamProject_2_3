#pragma once
#include <GraphicsEngine/RenderGraph/RenderFeature.h>
#include <GraphicsEngine/RenderGraph/RenderFallback.h>
#include <GraphicsEngine/PostProcess/Wiper/WiperShader.h>

namespace SeedCore
{
	class WiperFeature : public RenderFeature<WiperFeature>
	{
	public:
		SC_RENDER_RESOURCES
		(
			SC_RENDER_CONTRACT(Cover, RenderResourceDesc::ScaledTexture(RenderFormat::RGBA16Float, RenderResourceScale::Display), RenderResourceScope::View, RenderResourceLifetime::Transient, &RenderFallback::Zero),
			SC_RENDER_INTERNAL(Constants, RenderResourceDesc::Constant(sizeof(WiperConstantBuffer)), RenderResourceScope::Frame, RenderResourceLifetime::Upload)
		);

	public:
		struct ResolveStage;

	public:
		void Create(RenderDevice& renderDevice);

		void Gather(const RenderScene& renderScene, RenderFrame& renderFrame);

		void Prepare(const RenderFrame& renderFrame, RenderUpload& renderUpload);

	private:
		ComputePipeline<WiperResolveDescription> resolvePipeline_;

		WiperConstantBuffer constants_;

		Uint64 frame_ = 0;

		Bool enabled_ = false;
	};
}