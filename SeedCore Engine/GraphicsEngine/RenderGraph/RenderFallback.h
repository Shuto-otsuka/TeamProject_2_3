#pragma once
#include <GraphicsEngine/RenderGraph/RenderResource.h>

namespace SeedCore
{
	class RenderFallback
	{
	public:
		SC_CONSTEX RenderResource Zero = RenderResource("RenderFallback", "RenderFallback.Zero", RenderResourceKind::Fallback, RenderResourceDesc{}, RenderResourceScope::Frame, RenderResourceLifetime::Imported);

		SC_CONSTEX RenderResource One = RenderResource("RenderFallback", "RenderFallback.One", RenderResourceKind::Fallback, RenderResourceDesc{}, RenderResourceScope::Frame, RenderResourceLifetime::Imported);

		SC_CONSTEX RenderResource Alpha = RenderResource("RenderFallback", "RenderFallback.Alpha", RenderResourceKind::Fallback, RenderResourceDesc{}, RenderResourceScope::Frame, RenderResourceLifetime::Imported);
	};
}