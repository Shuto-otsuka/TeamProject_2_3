#include <FoundationEngine/World/World.h>
#include <FoundationEngine/World/WorldAccessor.h>
#include <FoundationEngine/World/Actor/ActorAccessor.h>
#include <FoundationEngine/World/ECS/Component/Name.h>
#include <FoundationEngine/World/ECS/Component/Position.h>
#include <FoundationEngine/World/ECS/Component/Rotation.h>
#include <FoundationEngine/World/ECS/Component/Scale.h>
#include <FoundationEngine/World/ECS/Component/WorldMatrix.h>
#include <FoundationEngine/World/ECS/Component/Active.h>
#include <FoundationEngine/World/ECS/Component/Bounds.h>
#include <FoundationEngine/World/ECS/Component/Transform.h>
#include <FoundationEngine/World/ECS/Archetype/ArchetypeRegistry.h>
#include <FoundationEngine/Coroutine/CoroutineSystem.h>

namespace SeedCore
{
	World::~World()
	{
		while (actors_.Root() != EntityID{})
		{
			DestroyActor(WorldAccessor::Make(*this, actors_.Root()));
		}
	}

	Actor World::CreateActor(String name, Uint32 persistentID)
	{
		Entity entity = entities_.Create();
		actors_.Add(entity.GetID(), persistentID);

		AddComponent(entity, Name{ name });
		AddComponent(entity, Position{ 0.0f,0.0f,0.0f });
		AddComponent(entity, Rotation{ 0.0f,0.0f,0.0f,1.0f });
		AddComponent(entity, Scale{ 1.0f,1.0f,1.0f });
		AddComponent(entity, WorldMatrix{});
		AddComponent(entity, Active{ true });
		AddComponent(entity, Bounds{});

		return ActorAccessor::Make(*this, entity);
	}

	Actor World::CreateActor(String name)
	{
		return CreateActor(name, 0);
	}

	void World::DestroyActor(Actor actor, DestroyFlag flag)
	{
		Uint32 bits = static_cast<Uint32>(flag);
		SC_ASSERT(!((bits & static_cast<Uint32>(DestroyFlag::Companion)) && (bits & static_cast<Uint32>(DestroyFlag::Loneliness))), "Companion と Loneliness は同時に指定できません。");

		EntityID entityID = ActorAccessor::GetEntity(actor).GetID();
		ActorRecord* record = actors_.Record(entityID);
		if (!record)
		{
			return;
		}

		auto destroy = [this](EntityID target)
			{
				DynamicArray<ComponentID> behaviours;
				for (const SparseSetLocation& location : entities_.Record(target)->sparseSet_)
				{
					if (location.id_->hooks_ && location.id_->hooks_->upcast_)
					{
						behaviours.push_back(location.id_);
					}
				}

				for (ComponentID id : behaviours)
				{
					if (void* data = sparseSets_.Data(target, id))
					{
						ComponentBehaviour* behaviour = id->hooks_->upcast_(data);
						behaviour->DispatchDestroy();
						behaviour->DispatchDetach();
					}
				}

				CoroutineSystem::Cancel(target);

				sparseSets_.Clear(target);
				archetypes_.Clear(target);
				actors_.Remove(target);
				entities_.Destroy(target);
			};

		if (flag == DestroyFlag::Loneliness)
		{
			Position* position = actor.GetComponent<Position>();
			Rotation* rotation = actor.GetComponent<Rotation>();
			Scale* scale = actor.GetComponent<Scale>();
			Matrix local = Matrix::Identity;
			if (position && rotation && scale)
			{
				local = Matrix::CreateTranslationRotationScale(Transform::Vector(*position), Transform::Quat(*rotation), Transform::Vector(*scale));
			}

			EntityID parentID = record->parent_;
			EntityID after = entityID;
			for (Actor child : actor.Children())
			{
				EntityID childID = ActorAccessor::GetEntity(child).GetID();

				Position* childPosition = child.GetComponent<Position>();
				Rotation* childRotation = child.GetComponent<Rotation>();
				Scale* childScale = child.GetComponent<Scale>();
				if (childPosition && childRotation && childScale)
				{
					Matrix childLocal = Matrix::CreateTranslationRotationScale(Transform::Vector(*childPosition), Transform::Quat(*childRotation), Transform::Vector(*childScale)) * local;
					Vector3 translation = Vector3::Zero;
					Quaternion quaternion = Quaternion::Identity;
					Vector3 size = Vector3::One;
					if (childLocal.Decompose(translation, quaternion, size))
					{
						Transform::Vector(*childPosition, translation);
						Transform::Quat(*childRotation, quaternion);
						Transform::Vector(*childScale, size);
					}
				}

				actors_.Attach(childID, parentID);
				actors_.Move(childID, after);
				after = childID;
			}

			destroy(entityID);
			return;
		}

		DynamicArray<EntityID> targets;
		targets.push_back(entityID);
		for (Size index = 0;index < targets.size();++index)
		{
			for (EntityID child = actors_.Record(targets[index])->child_;child != EntityID{};child = actors_.Record(child)->nextSibling_)
			{
				targets.push_back(child);
			}
		}

		for (Size index = targets.size();index > 0;--index)
		{
			destroy(targets[index - 1]);
		}
	}

	Actor World::GetActor(const String& name)
	{
		ComponentID nameID = ComponentRegistry::GetComponentID<Name>();
		Size bit = ComponentRegistry::GetID(nameID);

		for (Archetype* archetype : ArchetypeRegistry::Archetypes())
		{
			const Bitset& signature = archetype->Signature();
			if (bit >= signature.size() || !signature.test(bit))
			{
				continue;
			}

			std::span<Chunk* const> chunks = archetypes_.Chunks(archetype);
			if (chunks.empty())
			{
				continue;
			}

			const DynamicArray<ComponentID>& layout = archetype->Layout();
			Size column = static_cast<Size>(std::ranges::find(layout, nameID) - layout.begin());

			for (Chunk* chunk : chunks)
			{
				const Name* names = reinterpret_cast<const Name*>(chunk->Data(column));
				Uint32 count = chunk->EntityCount();
				for (Uint32 row = 0;row < count;++row)
				{
					if (names[row].name_ == name)
					{
						EntityID entityID = chunk->EntityAt(row);
						return ActorAccessor::Make(*this, Entity(Handle<Entity>{entityID.index_, entityID.generation_}));
					}
				}
			}
		}

		return Actor();
	}

	Actor World::GetActor(EntityID entityID)
	{
		return WorldAccessor::Make(*this, entityID);
	}

	Actor World::GetActor(Uint32 persistentID)
	{
		return WorldAccessor::Find(*this, persistentID);
	}

	DynamicArray<Actor> World::Actors()
	{
		DynamicArray<Actor> actors;
		for (EntityID entityID = actors_.Root();entityID != EntityID{};entityID = actors_.Next(entityID))
		{
			actors.push_back(GetActor(entityID));
		}
		return actors;
	}

	void* World::AddComponent(Entity entity, ComponentID id)
	{
		if (!id || !id->metadata_)
		{
			return nullptr;
		}

		if (id->metadata_->storage_ == ComponentStorage::Archetype)
		{
			return archetypes_.Add(entity.GetID(), id);
		}
		return sparseSets_.Add(entity.GetID(), id);
	}

	void* World::GetComponent(Entity entity, ComponentID id)const
	{
		if (!id || !id->metadata_)
		{
			return nullptr;
		}

		if (id->metadata_->storage_ == ComponentStorage::Archetype)
		{
			return archetypes_.Data(entity.GetID(), id);
		}
		return sparseSets_.Data(entity.GetID(), id);
	}

	Bool World::HasComponent(Entity entity, ComponentID id)const
	{
		if (!id || !id->metadata_)
		{
			return false;
		}

		if (id->metadata_->storage_ == ComponentStorage::Archetype)
		{
			return archetypes_.Has(entity.GetID(), id);
		}
		return sparseSets_.Has(entity.GetID(), id);
	}

	void World::RemoveComponent(Entity entity, ComponentID id)
	{
		if (!id || !id->metadata_)
		{
			return;
		}

		if (id->metadata_->storage_ == ComponentStorage::Archetype)
		{
			archetypes_.Remove(entity.GetID(), id);
		}
		sparseSets_.Remove(entity.GetID(), id);
	}
}