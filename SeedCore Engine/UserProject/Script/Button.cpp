#include "UserProject/Script/Button.h"

#include<SeedCore/ScInput.h>

void Button::OnStart()
{
    myImage = GetActor().GetComponent<SeedCore::Image>();
    scale = GetActor().GetComponent<SeedCore::Scale>();
}

void Button::OnTick(float elapsedTime)
{
    myImage = GetActor().GetComponent<SeedCore::Image>();
    scale = GetActor().GetComponent<SeedCore::Scale>();

    //ポジション、スケール、イメージテクスチャからボタンの当たり判定の範囲を取得
    SeedCore::Vector2 position = GetActor().WorldMatrix().Translation().xy;
    minOffset = SeedCore::Vector2(position.x - myImage->pivot_.x, position.y - myImage->pivot_.y);
    maxOffset = SeedCore::Vector2(minOffset.x + myImage->textureSize_.x * scale->x_, minOffset.y + myImage->textureSize_.y * scale->y_);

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
}

void Button::OnInspectorGUI()
{
    ImGui::Checkbox("isOnCursor", &isOnCursor);
    ImGui::Checkbox("isClick", &isClick);
}
