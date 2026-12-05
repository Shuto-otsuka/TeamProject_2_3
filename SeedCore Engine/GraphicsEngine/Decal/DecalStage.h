#pragma once
#include <GraphicsEngine/Decal/DecalFeature.h>
#include <GraphicsEngine/Model/Material/MaterialFeature.h>
#include <GraphicsEngine/Model/Opaque/GeometryFeature.h>

namespace SeedCore
{
	struct DecalFeature::ResolveStage :RenderStage
	{
		SC_CONSTEX RenderQueue queue_ = RenderQueue::Illumination;

		SC_CONSTEX RenderAccess accesses_[] =
		{
			RenderAccess::Read(List),
			RenderAccess::Constant(Constants),
			RenderAccess::Read(GeometryFeature::Depth),
			RenderAccess::Read(GeometryFeature::VisibilityID),
			RenderAccess::Read(GeometryFeature::Instances),
			RenderAccess::Modify(MaterialFeature::BaseColor),
			RenderAccess::Modify(MaterialFeature::NormalRoughness),
			RenderAccess::Modify(MaterialFeature::Tangent)
		};

		static void Execute(DecalFeature& feature, RenderPass& pass);
	};
}