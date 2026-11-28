#pragma once
#include <FoundationEngine/World/Actor/Actor.h>
#include <FoundationEngine/World/World.h>

namespace SeedCore
{
	struct EditorContext;

	class CompoundCommand;

	class ActorEditing
	{
	public:
		static void DeleteActor(EditorContext& context, Actor actor, World::DestroyFlag flag, CompoundCommand* group = nullptr);

		static void DeleteSelection(EditorContext& context, World::DestroyFlag flag);

		static void DuplicationSelection(EditorContext& context);
	};
}
