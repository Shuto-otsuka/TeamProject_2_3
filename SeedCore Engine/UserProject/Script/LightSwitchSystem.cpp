#include "UserProject/Script/LightSwitchSystem.h"
#include "AnnounceController.h"

#include <SeedCore/ScPhysics.h>
#include <SeedCore/ScScene.h>
#include <SeedCore/ScPrefab.h>

using namespace SeedCore;

void LightSwitchSystem::OnStart()
{
	isOn_ = false;

	offMaterialID_ = Scene::AssetID("switch_cube_M.material");
	onMaterialID_ = Scene::AssetID("switch_cube_M_E.material");

	switchOnAudioActor_ = GetWorld().GetActor("AudioSwitchOn");
	announceActor_ = GetWorld().GetActor("Announce");
}

void LightSwitchSystem::OnTick(float elapsedTime)
{
	World& world = GetWorld();
	Actor actor = GetActor();

	Rotation* rotation = actor.GetComponent<Rotation>();
	Vector3 upAxis = Vector3::Up;
	Quaternion targetQuaternion = Quaternion::CreateFromAxisAngle(upAxis, rotateSpeed_ * elapsedTime);
	Transform::Quat(*rotation, Transform::Quat(*rotation) * targetQuaternion);

	if (keepResult_ && isOn_)
	{
		return;
	}

	Vector3 position, scale;
	Quaternion quaternion;
	Matrix worldMatrix = actor.WorldMatrix();
	worldMatrix.Decompose(position, quaternion, scale);
	Physics& physics = *actor.GetService<Physics>();
	DynamicArray<EntityID> entityIDs = physics.Overlap(OverlapShapeKind::Sphere, Vector3(detectDistance_, 0.0f, 0.0f), position, Quaternion::Identity);

	bool inside = false;
	for (EntityID entityID : entityIDs)
	{
		Actor other = world.GetActor(entityID);
		if (other && other.HasTag("Player"))
		{
			if (switchOnAudioActor_)
			{
				SeedCore::AudioSource* switchOnAudio = switchOnAudioActor_.GetComponent<AudioSource>();
				if(switchOnAudio)switchOnAudio->Play();
			}
			inside = true;
			if (!isOn_ && announceActor_)
			{
				//アナウンス
				AnnounceController* announceController = announceActor_.GetComponent<AnnounceController>();
				announceController->StartAnnounce(AnnounceController::Type::SWITCH_ON);
				//エフェクト
				SeedCore::Actor effectActor = SeedCore::Prefab::Spawn("SwitchEffect.prefab");
				SeedCore::Position* effectPosition = effectActor.GetComponent<SeedCore::Position>();
				SeedCore::Transform::Vector(*effectPosition, position);
			}
			    
			break;
		}
	}

	isOn_ = inside;

	Material* material = actor.GetComponent<Material>();
	if (material && onMaterialID_ != 0 && offMaterialID_ != 0)
	{
		material->Set(isOn_ ? onMaterialID_ : offMaterialID_, "switch_cube_M");
	}
}

bool LightSwitchSystem::IsOn()const
{
	return isOn_;
}