#include "UserProject/Script/TitleLogoController.h"

#include<SeedCore/ScInput.h>

void TitleLogoController::OnStart()
{
    position = GetActor().GetComponent<SeedCore::Position>();
}

void TitleLogoController::OnTick(float elapsedTime)
{
    // 落ちたので念のため
    position = GetActor().GetComponent<SeedCore::Position>();
    if (!position)
    {
        return;
    }

    //上下にsin波で移動
    rad += (elapsedTime * SeedCore::Pi<SeedCore::Float>::Two) / moveTime;
    float rate = sinf(rad);
    rate = (rate + 1) / 2;

    float posY = SeedCore::Lerp(minPosY, maxPosY, rate);

    position->y_ = posY;
}
