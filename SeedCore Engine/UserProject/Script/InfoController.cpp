#include "UserProject/Script/InfoController.h"
#include "Button.h"
#include <FoundationEngine/Time/GameTimer.h>
#include <SeedCore/ScInput.h>
#include <SeedCore/ScLog.h>

void InfoController::OnStart()
{
    crossHairActor = GetWorld().GetActor("CrossHair");
    pictureActor = GetActor().Children().at(0);
    startButtonActor = GetActor().Children().at(1);
    rightButtonActor = GetActor().Children().at(2);
    leftButtonActor = GetActor().Children().at(3);
    backActor = GetActor().Children().at(4);

    //一枚絵表示中はゲーム時間を止める
    GetWorld().GetService<SeedCore::GameTimer>()->TimeScale(0.0f);

    //一枚絵をセット
    SeedCore::Image* pictureImage = pictureActor.GetComponent<SeedCore::Image>();
    pictureImage->textureID_ = picture;

    rightButtonPivotX = rightButtonActor.WorldMatrix().Translation().x;
    leftButtonPivotX = leftButtonActor.WorldMatrix().Translation().x;

    startButtonDefaultSize = startButtonActor.WorldMatrix().Scale().x;
    startButtonTargetSize = startButtonDefaultSize;
}

void InfoController::OnTick(float elapsedTime)
{
    float unscaledElapsedTime = GetWorld().GetService<SeedCore::GameTimer>()->Frame().unscaled_;

    if (isGameStart)return;

    SeedCore::Image* pictureImage = pictureActor.GetComponent<SeedCore::Image>();
    SeedCore::Image* rightButtonImage = rightButtonActor.GetComponent<SeedCore::Image>();
    SeedCore::Image* leftButtonImage = leftButtonActor.GetComponent<SeedCore::Image>();
    SeedCore::Image* startButtonImage = startButtonActor.GetComponent<SeedCore::Image>();
    SeedCore::Position* rightButtonPosition = rightButtonActor.GetComponent<SeedCore::Position>();
    SeedCore::Position* leftButtonPosition = leftButtonActor.GetComponent<SeedCore::Position>();
    SeedCore::Scale* startButtonScale = startButtonActor.GetComponent<SeedCore::Scale>();
    Button* rightButton = rightButtonActor.GetComponent<Button>();
    Button* leftButton = leftButtonActor.GetComponent<Button>();
    Button* startButton = startButtonActor.GetComponent<Button>();

    if (currentPictureNum < pictureCount - 1)
    {
        rightButtonMoveRadian += buttonMoveSpeed * unscaledElapsedTime;
        if (rightButtonMoveRadian > SeedCore::Pi<SeedCore::Float>::Two)
            rightButtonMoveRadian = 0.0f;

        rightButtonImage->texturePosition_.x = 0.0f;

        if (rightButton->IsClick())
        {
            //次のページ
            currentPictureNum++;
        }

        if (rightButton->IsOnCursor())
        {
            rightButtonImage->color_ = SeedCore::Color(1.0f, 1.0f, 0.0f, 1.0f);
        }
        else
        {
            rightButtonImage->color_ = SeedCore::Color(1.0f, 1.0f, 1.0f, 1.0f);
        }
    }
    else
    {
        rightButtonImage->texturePosition_.x = 83.0f;
    }

    if (currentPictureNum > 0)
    {
        leftButtonMoveRadian += buttonMoveSpeed * unscaledElapsedTime;
        if (leftButtonMoveRadian > SeedCore::Pi<SeedCore::Float>::Two)
            leftButtonMoveRadian = 0.0f;

        leftButtonImage->texturePosition_.x = 0.0f;

        if (leftButton->IsClick())
        {
            //前のページ
            currentPictureNum--;
        }

        if (leftButton->IsOnCursor())
        {
            leftButtonImage->color_ = SeedCore::Color(1.0f, 1.0f, 0.0f, 1.0f);
        }
        else
        {
            leftButtonImage->color_ = SeedCore::Color(1.0f, 1.0f, 1.0f, 1.0f);
        }
    }
    else
    {
        leftButtonImage->texturePosition_.x = 83.0f;
    }

    float rightButtonX = rightButtonPivotX + (sinf(rightButtonMoveRadian) * buttonMoveLength);
    float leftButtonX = leftButtonPivotX - (sinf(leftButtonMoveRadian) * buttonMoveLength);

    rightButtonPosition->x_ = rightButtonX;
    leftButtonPosition->x_ = leftButtonX;

    //テクスチャ位置で現在の一枚絵を指定
    pictureImage->texturePosition_.x = currentPictureNum * 1200;

    if (startButton->IsOnCursor())
    {
        startButtonTargetSize = startButtonHoverSize;
    }
    else
    {
        startButtonTargetSize = startButtonDefaultSize;
    }

    float startButtonSize = startButtonScale->x_;
    startButtonSize = SeedCore::Lerp(startButtonSize, startButtonTargetSize, startButtonSizeChangeSpeed * unscaledElapsedTime);
    startButtonScale->x_ = startButtonSize;
    startButtonScale->y_ = startButtonSize;

    if (startButton->IsClick())
    {
        //ゲームスタート
        pictureActor.Active(false);
        startButtonActor.Active(false);
        rightButtonActor.Active(false);
        leftButtonActor.Active(false);
        backActor.Active(false);
        crossHairActor.Active(true);
        SeedCore::Input::HideCursor();
        isGameStart = true;
        GetWorld().GetService<SeedCore::GameTimer>()->TimeScale(1.0f);
    }
}
