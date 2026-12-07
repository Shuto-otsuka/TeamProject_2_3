#pragma once
#include <FoundationEngine/Prelude.h>
#include <FoundationEngine/SeedScript.h>
#include <SeedCore/ScComponent.h>

class TitleStageController :public SeedCore::SeedScript
{
public:
	void OnStart();
	void OnTick(float elapsedTime);

	SC_REFLECTION_FIELD_EX("表示チャプター")
		int chapter = 0;
	SC_REFLECTION_FIELD_EX("スケール変更速度")
		float scaleChangeSpeed = 3.0f;
	SC_REFLECTION_FIELD_EX("回転速度")
		float rotateSpeed = 0.3f;

private:
	SeedCore::Actor titleChapterSystemActor;

	float sizeRate = 0.0f;
	SeedCore::Vector3 minScale = SeedCore::Vector3(0.0f, 0.0f, 0.0f);
	SeedCore::Vector3 maxScale = SeedCore::Vector3(1.0f, 1.0f, 1.0f);
};
REGISTER_COMPONENT(TitleStageController);
