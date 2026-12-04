#pragma once

namespace SeedCore
{
	enum class ColliderKind :Uint32
	{
		Box = 0,
		Sphere = 1,
		Capsule = 2,
		Cylinder = 3,
		Rect = 7,
		Circle = 8,
	};

	struct ColliderDesc
	{
		ColliderKind kind_ = ColliderKind::Box;

		Vector3 position_ = Vector3::Zero;

		Quaternion rotation_ = Quaternion::Identity;

		Vector3 dimensions_ = Vector3::Zero;

		Color color_ = Color::White;
	};
}
