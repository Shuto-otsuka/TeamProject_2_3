#include "UserProject/Script/TitleChapterChangeSystem.h"
#include "Button.h"
#include<SeedCore/ScInput.h>
#include <FoundationEngine/Time/GameTimer.h>

void TitleChapterChangeSystem::OnStart()
{
    buttonsY_ = GetActor().WorldMatrix().Translation().y;
    rightButtonActor = GetWorld().GetActor("Right");
    leftButtonActor = GetWorld().GetActor("Left");

    SeedCore::Input::UnlockCursor();
    SeedCore::Input::RevealCursor();

    GetWorld().GetService<SeedCore::GameTimer>()->TimeScale(1.0f);

    SeedCore::Actor onCursorAudioActor = GetWorld().GetActor("AudioTitleHover");
    if (onCursorAudioActor)onCursorAudio = onCursorAudioActor.GetComponent<SeedCore::AudioSource>();

    SeedCore::Actor clickAudioActor = GetWorld().GetActor("AudioTitleButton");
    if (clickAudioActor)clickAudio = clickAudioActor.GetComponent<SeedCore::AudioSource>();
}

void TitleChapterChangeSystem::OnTick(float elapsedTime)
{
    if (!rightButtonActor || !leftButtonActor)return;

    SeedCore::Image* rightButtonImage = rightButtonActor.GetComponent<SeedCore::Image>();
    SeedCore::Image* leftButtonImage = leftButtonActor.GetComponent<SeedCore::Image>();
    SeedCore::Scale* rightButtonScale = rightButtonActor.GetComponent<SeedCore::Scale>();
    SeedCore::Scale* leftButtonScale = leftButtonActor.GetComponent<SeedCore::Scale>();
    Button* rightButton = rightButtonActor.GetComponent<Button>();
    Button* leftButton = leftButtonActor.GetComponent<Button>();

    if (rightButton->IsBecomeOnCursor())
    {
        if (onCursorAudio)onCursorAudio->Play();
    }

    if (leftButton->IsBecomeOnCursor())
    {
        if (onCursorAudio)onCursorAudio->Play();
    }

    //現在表示しているチャプターから左右のボタンを押せるかどうか判定する
    if (chapterNum > 0)
    {
        leftButtonImage->texturePosition_.x = 0.0f;
        if (leftButton->IsOnCursor())
            leftButtonTargetSize = maxButtonSize;
        else
            leftButtonTargetSize = minButtonSize;

        if (leftButton->IsClick())
        {
            if (clickAudio)clickAudio->Play();
            chapterNum--;
        }
    }
    else
    {
        leftButtonImage->texturePosition_.x = 83.0f;
        leftButtonTargetSize = minButtonSize;
    }

    if (chapterNum < maxChapterNum)
    {
        rightButtonImage->texturePosition_.x = 0.0f;
        if (rightButton->IsOnCursor())
            rightButtonTargetSize = maxButtonSize;
        else
            rightButtonTargetSize = minButtonSize;

        if (rightButton->IsClick())
        {
            if (clickAudio)clickAudio->Play();
            chapterNum++;
        }
    }
    else
    {
        rightButtonImage->texturePosition_.x = 83.0f;
        rightButtonTargetSize = minButtonSize;
    }

    //表示チャプターの位置にLerp
    //SeedCore::Vector2 buttonsTargetPosition = SeedCore::Vector2(-1920.0f * chapterNum, 0.0f);
    SeedCore::Vector2 buttonsTargetPosition = SeedCore::Vector2(-1920.0f * chapterNum, buttonsY_);
    SeedCore::Vector2 buttonsNowPosition = GetActor().WorldMatrix().Translation().xy;
    SeedCore::Vector2 buttonsPos = SeedCore::Vector2::Lerp(buttonsNowPosition, buttonsTargetPosition, chapterScrollSpeed * elapsedTime);
    SeedCore::Position* buttonsPosition = GetActor().GetComponent<SeedCore::Position>();
    buttonsPosition->x_ = buttonsPos.x;
    buttonsPosition->y_ = buttonsPos.y;

    //目標サイズにLerp
    float size = rightButtonScale->x_;
    size = SeedCore::Lerp(size, rightButtonTargetSize, sizeChangeSpeed * elapsedTime);
    rightButtonScale->x_ = size;
    rightButtonScale->y_ = size;

    size = leftButtonScale->x_;
    size = SeedCore::Lerp(size, leftButtonTargetSize, sizeChangeSpeed * elapsedTime);
    leftButtonScale->x_ = size;
    leftButtonScale->y_ = size;
}
