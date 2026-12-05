#include <GraphicsEngine/Decal/DecalStage.h>
#include <GraphicsEngine/RenderGraph/RenderPass.h>

namespace SeedCore
{
	void DecalFeature::ResolveStage::Execute(DecalFeature& feature, RenderPass& pass)
	{
		if (feature.decals_.empty())
		{
			return;
		}

		feature.resolvePipeline_.Dispatch(pass, pass.Width(), pass.Height(), 1);
	}
}