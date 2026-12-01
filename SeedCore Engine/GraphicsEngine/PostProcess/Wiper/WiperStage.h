#pragma once
#include <GraphicsEngine/PostProcess/Wiper/WiperFeature.h>

namespace SeedCore
{
	struct WiperFeature::ResolveStage :RenderStage
	{
		SC_CONSTEX RenderQueue queue_ = RenderQueue::PostProcess;

		SC_CONSTEX RenderViewMask viewMask_ = RenderViewMask::Game;

		SC_CONSTEX Bool WiperFeature::* enableCondition_ = &WiperFeature::enabled_;

		SC_CONSTEX Uint64 showFlags_ = static_cast<Uint64>(RenderShowFlag::Wiper);

		SC_CONSTEX RenderAccess accesses_[] =
		{
			RenderAccess::Constant(Constants),
			RenderAccess::Write(Cover)
		};

		static void Execute(WiperFeature& wiperFeature, RenderPass& renderPass);
	};
}