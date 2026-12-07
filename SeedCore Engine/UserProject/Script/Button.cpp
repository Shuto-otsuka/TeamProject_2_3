#include "UserProject/Script/Button.h"

#include<SeedCore/ScInput.h>

void Button::OnStart()
{
    myImage = GetActor().GetComponent<SeedCore::Image>();
    scale = GetActor().GetComponent<SeedCore::Scale>();

    defaultSize = scale->x_;
}

void Button::OnTick(float elapsedTime)
{
    myImage = GetActor().GetComponent<SeedCore::Image>();
    scale = GetActor().GetComponent<SeedCore::Scale>();

    //ポジション、スケール、イメージテクスチャからボタンの当たり判定の範囲を取得
    SeedCore::Vector2 position = GetActor().WorldMatrix().Translation().xy;
    SeedCore::Vector2 noScaledMinOffset = SeedCore::Vector2(position.x - myImage->pivot_.x, position.y - myImage->pivot_.y);
    SeedCore::Vector2 noScaledMaxOffset = SeedCore::Vector2(minOffset.x + myImage->textureSize_.x, minOffset.y + myImage->textureSize_.y);
    float x = (noScaledMaxOffset.x - noScaledMinOffset.x) * buttonScale;
    float y = (noScaledMaxOffset.y - noScaledMinOffset.y) * buttonScale;
    minOffset = SeedCore::Vector2(noScaledMaxOffset.x - x, noScaledMaxOffset.y - y);
    maxOffset = SeedCore::Vector2(noScaledMinOffset.x + x, noScaledMinOffset.y + y);
    
    SeedCore::Vector2 cursorPosition = SeedCore::Input::MousePoint();
    if (cursorPosition.x < minOffset.x || cursorPosition.x > maxOffset.x || cursorPosition.y < minOffset.y || cursorPosition.y > maxOffset.y)
    {
        //カーソルがボタンの範囲外ならフラグオフにして終了
        isOnCursor = false;
        isClick = false;
        isBecomeOnCursor = false;
        return;
    }

    isBecomeOnCursor = !isOnCursor;

    //カーソルがボタンに乗ってる
    isOnCursor = true;

    //マウスが押された瞬間かどうかの判定
    isClick = SeedCore::Input::MouseState(SeedCore::Input::MouseButton::Left, SeedCore::Input::OnPressed);

    if (!clickAnim)return;

    if (SeedCore::Input::MouseState(SeedCore::Input::MouseButton::Left, SeedCore::Input::IsPressed))
    {
        scale->x_ = defaultSize * pushButtonScale;
        scale->y_ = defaultSize * pushButtonScale;
    }
    else
    {
        scale->x_ = defaultSize;
        scale->y_ = defaultSize;
    }
}

void Button::OnInspectorGUI()
{
    ImGui::Checkbox("isOnCursor", &isOnCursor);
    ImGui::Checkbox("isClick", &isClick);
}
