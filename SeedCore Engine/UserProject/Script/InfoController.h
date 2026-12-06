#pragma once
#include <FoundationEngine/Prelude.h>
#include <FoundationEngine/SeedScript.h>
#include <SeedCore/ScComponent.h>

class InfoController :public SeedCore::SeedScript
{
public:
	void OnStart();
	void OnTick(float elapsedTime);

	SC_PAYLOAD_FIELD_EX("一枚絵", Texture)
		SeedCore::Uint32 picture;
	SC_REFLECTION_FIELD_EX("枚数")
		int pictureCount = 0;
	SC_REFLECTION_FIELD_EX("左右ボタンの動く速さ")
		float buttonMoveSpeed = 5.0f;
	SC_REFLECTION_FIELD_EX("左右ボタンの動く振れ幅")
		float buttonMoveLength = 5.0f;
	SC_REFLECTION_FIELD_EX("左右ボタンのホバー時サイズ")
		float rightLeftButtonHoverSize = 1.2f;
	SC_REFLECTION_FIELD_EX("左右ボタンのデフォルトサイズ")
		float rightLeftButtonDefaultSize = 1.0f;
	SC_REFLECTION_FIELD_EX("左右ボタンのサイズ変更スピード")
		float rightLeftButtonSizeChangeSpeed = 5.0f;
	SC_REFLECTION_FIELD_EX("スタートボタンホバー時のサイズ")
		float startButtonHoverSize = 1.2f;
	SC_REFLECTION_FIELD_EX("スタートボタンサイズ変更スピード")
		float startButtonSizeChangeSpeed;

private:
	int currentPictureNum = 0;

	float rightButtonPivotX;
	float leftButtonPivotX;
	float leftButtonMoveRadian = 0.0f;
	float rightButtonMoveRadian = 0.0f;
	float startButtonDefaultSize;
	float startButtonTargetSize;
	float rightButtonTargetSize;
	float leftButtonTargetSize;

	bool isGameStart = false;

	SeedCore::Actor crossHairActor;
	SeedCore::Actor pictureActor;
	SeedCore::Actor rightButtonActor;
	SeedCore::Actor leftButtonActor;
	SeedCore::Actor startButtonActor;
	SeedCore::Actor backActor;
	SeedCore::Actor onCursorAudioActor;
	SeedCore::Actor clickAudioActor;
	SeedCore::Actor bgmActor;
};
REGISTER_COMPONENT(InfoController);
