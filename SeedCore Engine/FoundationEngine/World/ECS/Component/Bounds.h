#pragma once
#include <FoundationEngine/SeedScript.h>

namespace SeedCore
{
	struct Bounds
	{
		Vector3 center_ = Vector3::Zero;
		Vector3 extent_ = Vector3(0.5f, 0.5f, 0.5f);
	};
	REGISTER_COMPONENT(Bounds, "Geometry", ComponentStorage::Archetype);
}
