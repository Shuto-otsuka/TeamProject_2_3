#pragma once
#include <FoundationEngine/SeedScript.h>

namespace SeedCore
{
	struct ParentConstraint :public SeedScript
	{
		SC_REFLECTION_FIELD_EX("有効")
		Bool enabled_ = true;

		SC_PAYLOAD_FIELD_EX("ターゲット", Actor)
		Uint32 target_ = 0;

		SC_REFLECTION_CLAMPED_EX("重み", 0.0f, 1.0f)
		Float weight_ = 1.0f;

		SC_REFLECTION_FIELD_EX("位置オフセット")
		Vector3 positionOffset_ = Vector3::Zero;

		SC_REFLECTION_FIELD_EX("回転オフセット(オイラー角)")
		Vector3 rotationOffset_ = Vector3::Zero;
	};
	REGISTER_COMPONENT(ParentConstraint, "Animation");
}
