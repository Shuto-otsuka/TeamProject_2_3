#pragma once
#include <FoundationEngine/SeedScript.h>
#include<SeedCore/ScComponent.h>

class Button :public SeedCore::SeedScript
{
public:
	void OnStart();
	void OnTick(float elapsedTime);
	void OnInspectorGUI();

	bool IsClick() const { return isClick; }
	bool IsOnCursor() const { return isOnCursor; }
	bool IsBecomeOnCursor() const { return isBecomeOnCursor; }

	SC_REFLECTION_FIELD_EX("ボタン判定の大きさの倍率")
		float buttonScale = 1.0f;
	SC_REFLECTION_FIELD_EX("クリック時アニメーションするか")
		bool clickAnim = false;

	SC_REFLECTION_FIELD_EX("押されているときの大きさの倍率")
		float pushButtonScale = 1.0f;

private:
	SeedCore::Position* position;
	SeedCore::Image* myImage;
	SeedCore::Scale* scale;

	SeedCore::Vector2 minOffset;
	SeedCore::Vector2 maxOffset;

	bool isClick = false;
	bool isOnCursor = false;
	bool isBecomeOnCursor = false;

	float defaultSize = 1.0f;
};
REGISTER_COMPONENT(Button);
