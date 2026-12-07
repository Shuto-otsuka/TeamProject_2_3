#include "UserProject/Script/TitleStageController.h"
#include "TitleChapterChangeSystem.h"

#include<SeedCore/ScMath.h>

void TitleStageController::OnStart()
{
    titleChapterSystemActor = GetWorld().GetActor("Buttons");
}

void TitleStageController::OnTick(float elapsedTime)
{
    TitleChapterChangeSystem* titleChapterChangeSystem = titleChapterSystemActor.GetComponent<TitleChapterChangeSystem>();
    SeedCore::Scale* scale = GetActor().GetComponent<SeedCore::Scale>();
    SeedCore::Rotation* rotation = GetActor().GetComponent<SeedCore::Rotation>();
    int nowChapter = titleChapterChangeSystem->GetChapterNum();
    if (titleChapterSystemActor.Active() && nowChapter == chapter)
    {
        sizeRate += elapsedTime * scaleChangeSpeed;
        if (sizeRate > 1.0f)sizeRate = 1.0f;
    }
    else
    {
        sizeRate -= elapsedTime * scaleChangeSpeed;
        if (sizeRate < 0.0f)sizeRate = 0.0f;
    }
    SeedCore::Vector3 sca = SeedCore::Easing::InCubic(minScale, maxScale, sizeRate);
    SeedCore::Transform::Vector(*scale, sca);

    SeedCore::Quaternion nowQuat;
    nowQuat.x = rotation->x_;
    nowQuat.y = rotation->y_;
    nowQuat.z = rotation->z_;
    nowQuat.w = rotation->w_;
    SeedCore::Quaternion rotateQuat = SeedCore::Quaternion::CreateFromAxisAngle(SeedCore::Vector3(0.0f, 1.0f, 0.0f), rotateSpeed * elapsedTime);
    SeedCore::Quaternion resultQuat = nowQuat * rotateQuat;
    SeedCore::Transform::Quat(*rotation, resultQuat);

    bool active = sizeRate != 0.0f;
    for (SeedCore::Actor child : GetActor().Children())
    {
        child.Active(active);
    }

    //rotation->y_ += rotateSpeed * elapsedTime;
}
