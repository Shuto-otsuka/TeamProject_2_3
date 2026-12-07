#include "UserProject/Script/StageSelectButtonController.h"
#include"UserProject/Script/Button.h"

#include<SeedCore/ScScene.h>

void StageSelectButtonController::OnStart()
{
    myButton = GetActor().GetComponent<Button>();
    myImage = GetActor().GetComponent<SeedCore::Image>();
    scale = GetActor().GetComponent<SeedCore::Scale>();
    audioSource = GetActor().GetComponent<SeedCore::AudioSource>();

    defaultColor = myImage->color_;
    targetColor = defaultColor;

    defaultSize = scale->x_;
    targetSize = defaultSize;

    SeedCore::Actor onCursorAudioActor = GetWorld().GetActor("AudioTitleHover");
    if (onCursorAudioActor)onCursorAudio = onCursorAudioActor.GetComponent<SeedCore::AudioSource>();
}

void StageSelectButtonController::OnTick(float elapsedTime)
{
    if (myButton->IsBecomeOnCursor())
    {
        if (onCursorAudio)onCursorAudio->Play();
    }

    if (isClicked)
    {
        //クリックされたときターゲットの色を変える
        targetColor = clickedColor;
        //クリックされたときターゲットのサイズを変える
        targetSize = clickedSize;

        sceneChangeWaitTime -= elapsedTime;
        if (sceneChangeWaitTime <= 0.0f)
        {
            //クリックされてから一定時間で指定のステージに遷移

            //ステージを文字列に変換
            //3とかの場合03にする
            std::string stageNumStr = std::to_string(stageNumber);
            if (stageNumStr.length() <= 1)stageNumStr = "0" + stageNumStr;
            std::string stageName = "Stage" + stageNumStr + ".scene";

            //シーン遷移
            SeedCore::Scene::Change(stageName,"Loading.scene",0.6f,0.6f);
        }

    }
    else if (myButton->IsOnCursor())
    {
        //カーソルが乗ってるときターゲットの色を変える
        targetColor = onCursorColor;
        //カーソルが乗ってるときターゲットのサイズを変える
        targetSize = onCursorSize;
    }
    else
    {
        targetColor = defaultColor;
        targetSize = defaultSize;
    }

    //色とサイズをターゲットに向けてLerp
    float alpha = myImage->color_.a;
    myImage->color_ = SeedCore::Color::Lerp(myImage->color_, targetColor, colorChangeSpeed * elapsedTime);
    // さかちゃんへ追加したよん: アルファを守る
    myImage->color_.a = alpha;
    scale->x_ = SeedCore::Lerp(scale->x_, targetSize, sizeChangeSpeed * elapsedTime);
    scale->y_ = SeedCore::Lerp(scale->y_, targetSize, sizeChangeSpeed * elapsedTime);
    
    if (myButton->IsClick() && !isClicked)
    {
        //遷移待ちフラグをオンにする
        isClicked = true;

        //ターゲットに向かうスピードを2倍にする
        colorChangeSpeed *= 2.0f;
        sizeChangeSpeed *= 2.0f;

        //音再生
        if(audioSource)
            audioSource->Play();
    }
}
