#include <GraphicsEngine/PostProcess/Wiper/WiperStage.h>
#include <GraphicsEngine/RenderGraph/RenderPass.h>

namespace SeedCore
{
	void WiperFeature::ResolveStage::Execute(WiperFeature& wiperFeature, RenderPass& renderPass)
	{
		const RenderView* renderView = renderPass.View();
		if (!renderView)
		{
			return;
		}
		wiperFeature.resolvePipeline_.Dispatch(renderPass, renderView->displaySize_.x, renderView->displaySize_.y);
	}
}