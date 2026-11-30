#include "UserProject/Script/AreaUIController.h"
#include "PlayerController.h"

void AreaUIController::OnStart()
{
    SeedCore::DynamicArray<SeedCore::Actor> children = GetActor().Children();

    areaText1 = children[0];
    areaText2 = children[1];
    areaText3 = children[2];
    
    areaBorder1 = children[3];
    areaBorder2 = children[4];
    areaBorder3 = children[5];

    textPosition1 = areaText2.WorldMatrix().Translation().xy;
    textPosition2 = areaText3.WorldMatrix().Translation().xy;

    player = GetWorld().GetActor("Player");
}

void AreaUIController::OnTick(float elapsedTime)
{
    PlayerController* playerController = player.GetComponent<PlayerController>();

    SeedCore::Position* areaText2Position = areaText2.GetComponent<SeedCore::Position>();
    SeedCore::Position* areaText3Position = areaText3.GetComponent<SeedCore::Position>();

    //プレイヤーのエリア状態によってテキストや枠線を表示
    if (playerController->IsNoScaffoldArea() && playerController->IsGravityArea())
    {
        areaText1.Active(true);
        areaText2.Active(true);
        areaText3.Active(true);

        areaText2Position->x_ = textPosition1.x;
        areaText2Position->y_ = textPosition1.y;
        areaText3Position->x_ = textPosition2.x;
        areaText3Position->y_ = textPosition2.y;

        areaBorder1.Active(false);
        areaBorder2.Active(false);
        areaBorder3.Active(true);
    }
    else if (playerController->IsNoScaffoldArea())
    {
        areaText1.Active(true);
        areaText2.Active(true);
        areaText3.Active(false);

        areaText2Position->x_ = textPosition1.x;
        areaText2Position->y_ = textPosition1.y;

        areaBorder1.Active(true);
        areaBorder2.Active(false);
        areaBorder3.Active(false);
    }
    else if (playerController->IsGravityArea())
    {
        areaText1.Active(true);
        areaText2.Active(false);
        areaText3.Active(true);

        areaText3Position->x_ = textPosition1.x;
        areaText3Position->y_ = textPosition1.y;

        areaBorder1.Active(false);
        areaBorder2.Active(true);
        areaBorder3.Active(false);
    }
    else
    {
        areaText1.Active(false);
        areaText2.Active(false);
        areaText3.Active(false);

        areaBorder1.Active(false);
        areaBorder2.Active(false);
        areaBorder3.Active(false);
    }
}
