#include "UserProject/Script/SynchroMarkerController.h"

void SynchroMarkerController::OnStart()
{
    followActor = GetWorld().GetActor(followActorID);

    if (!followActor)return;

    SeedCore::Vector3 followActorWorldPosition = followActor.WorldMatrix().Translation();
    SeedCore::Vector3 myWorldPosition = GetActor().WorldMatrix().Translation();
    localPosition = myWorldPosition - followActorWorldPosition;
}

void SynchroMarkerController::OnTick(float elapsedTime)
{
    if (!followActor)return;

    SeedCore::Vector3 worldPosition;
    SeedCore::Position* position = GetActor().GetComponent<SeedCore::Position>();

    //追従オブジェクトに追従
    if (rotateFollow)
    {
        worldPosition = SeedCore::Vector3::Transform(localPosition, followActor.WorldMatrix().Rotation());
        SeedCore::Vector3 followActorWorldPosition = followActor.WorldMatrix().Translation();
        worldPosition = followActorWorldPosition - worldPosition;
    }
    else
    {
        SeedCore::Vector3 followActorWorldPosition = followActor.WorldMatrix().Translation();
        worldPosition = followActorWorldPosition + localPosition;
    }
    position->x_ = worldPosition.x;
    position->y_ = worldPosition.y;
    position->z_ = worldPosition.z;
}
