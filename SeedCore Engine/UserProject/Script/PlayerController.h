#pragma once
#include <FoundationEngine/SeedScript.h>
#include<SeedCore/ScComponent.h>

class BulletStartController;
class CameraController;
class AnnounceController;

class PlayerController :public SeedCore::SeedScript
{
public:
	void OnStart(); // 開始時に呼ばれる初期化処理

	void OnTick(float elapsedTime); // 更新処理
	void OnInspectorGUI();
	void OnTriggerEnter(SeedCore::Actor other);
	void OnTriggerExit(SeedCore::Actor other);

	void SubCostGauge(int costGauge);

	int GetCostGaugeUsed() const { return costGauge; }
	int GetCostGaugeAdd() const { return costGaugeAdd; }
	int GetCostGaugeMax() const { return maxCostGauge; }
	int GetTotalUseCost() const { return totalUseCost; }
	int GetDeathCount() const { return deathCount; }
	float GetChargeRate() const { return shotChargeRate; }
	float GetBulletRemoveDistance() const { return bulletRemoveDistance; }
	float GetClearTimer() const { return clearTimer; }
	bool IsFirstPerson() const { return isFirstPerson; }
	bool HasGun() const { return hasGun; }
	bool IsGoal() const { return isGoal; }
	bool IsGravityArea() const { return isGravityArea; }
	bool IsNoScaffoldArea() const { return isNoScaffoldArea; }
	bool IsCharge() const { return shotReady; }
	const SeedCore::Vector3& GetBulletPosition() const { return bulletPosition; }
	const SeedCore::Vector3& GetBulletTargetPosition() const { return bulletTargetPosition; }
	void Reset();
	void Goal();

	SC_REFLECTION_FIELD()
		float acceleration;
	SC_REFLECTION_FIELD()
		float airAcceleration;
	SC_REFLECTION_FIELD()
	    float turnSpeed;
	SC_REFLECTION_FIELD()
		float jumpEnableTime;
	SC_REFLECTION_FIELD()
		float jumpInputBufferTime;
	SC_REFLECTION_FIELD()
		float maxJumpInputTime = 0.2f;
	SC_REFLECTION_FIELD()
		float jumpGravityScaler = 2.3f;
	SC_REFLECTION_FIELD()
		float coyoteTime;
	SC_REFLECTION_FIELD()
		float maxShotChargeTime;
	SC_REFLECTION_FIELD()
		float bulletOffsetY = 130.0f;
	SC_REFLECTION_FIELD()
		float minBulletOffsetZ = 10.0f;
	SC_REFLECTION_FIELD()
		float maxBulletOffsetZ = 80.0f;
	SC_REFLECTION_FIELD()
		float bulletRemoveDistance;
	SC_REFLECTION_FIELD()
		float deadPosY = -15.0f;
	SC_REFLECTION_FIELD()
		float firstPersonSensitivity;
	SC_REFLECTION_FIELD()
		float firstPersonMinPitch;
	SC_REFLECTION_FIELD()
		float firstPersonMaxPitch;
	SC_REFLECTION_FIELD()
		float resetInputTime;
	SC_REFLECTION_FIELD()
		float bulletMinSize;
	SC_REFLECTION_FIELD()
		float bulletMaxSize;
	SC_REFLECTION_FIELD()
		float thirdPersonFov;
	SC_REFLECTION_FIELD()
		float firstPersonFov;
	SC_REFLECTION_FIELD()
		int maxCostGauge = 100;
	SC_REFLECTION_FIELD()
		int minAddCostGauge = 10;
	SC_REFLECTION_FIELD()
		int maxAddCostGauge = 55;

private:
	void UpdateUsually(float elapsedTime);
	void UpdateHorizontalAcceleration(float elapsedTime);
	void UpdateInputJump(float elapsedTime);
	void Jump();
	void UpdateCoyoteTime(float elapsedTime);
	void UpdateTurn(float elapsedTime);
	void TurnFromDirection(float elapsedTime,const SeedCore::Vector3& direction);
	void UpdateInputShot(float elapsedTime);
	void Shot();
	void UpdateFallJudge(float elapsedTime);
	void UpdateAllBulletRemove(float elapsedTime);
	void UpdateInputReset(float elapsedTime);
	void UpdateLand();
	void FinishGun(float gunFinishTime);
	void UpdateClearTimer(float elapsedTime);
	void UpdateInputPause();

	bool OnGroundOrCoyote();

	const SeedCore::Vector3 RayToPlaneHitPosition(const SeedCore::Vector3& rayOrigin,
		const SeedCore::Vector3& rayDirection,
	    const SeedCore::Vector3& planeNormal,
		float planeDistance
	);

	enum class State
	{
	    USUALLY,
	};

	State state = State::USUALLY;

	bool jumpInputEnable = true;
	bool jumpInputBuffer = false;
	bool isJumpKeyReleaseWait = false;
	bool beforeIsGround = true;
	bool isCoyote = false;
	bool shotReady = false;
	bool isGravityArea = false;
	bool isFirstPerson = false;
	bool hasGun = false;
	bool isGunFinishWait = false;
	bool isGoal = false;
	bool isNoScaffoldArea = false;
	bool isPause = false;
	bool isPauseFadeIn = false;

	float defaultGravity = 0.0f;
	float jumpInputBufferTimer = 0.0f;
	float jumpInputEnableTimer = 0.0f;
	float jumpInputTimer = 0.0f;
	float coyoteTimer = 0.0f;
	float shotInputTimer = 0.0f;
	float resetInputTimer = 0.0f;
	float shotChargeRate = 0.0f;
	float shotCoolTimer = 0.0f;
	float gunFinishTime = 0.0f;
	float gunFinishTimer = 0.0f;
	float clearTimer = 0.0f;
	float pauseSelectFadeRadian = 0.0f;
	float pauseSelectFadeTime = 2.0f;
	float pauseFadeInRate = 0.0f;

	int costGauge = 0;
	int costGaugeAdd = 0;
	int beforeCheckPointStep = -1;
	int totalUseCost = 0;
	int deathCount = 0;

	SeedCore::Uint32 normalMaterial;
	SeedCore::Uint32 transparentMaterial;

	SeedCore::Vector3 lookDirection = SeedCore::Vector3::Forward;
	SeedCore::Vector3 shotDirection = SeedCore::Vector3::Forward;
	SeedCore::Vector3 bulletPosition;
	SeedCore::Vector3 bulletTargetPosition;
	SeedCore::Vector3 checkPointPosition;
	SeedCore::Vector2 cursorMove;

	SeedCore::Actor cameraActor;
	SeedCore::Actor cameraBrain;
	SeedCore::Actor firstPersonCameraBrain;
	SeedCore::Actor bulletNaviStart;
	SeedCore::Actor announceActor;
	SeedCore::Actor crossHair;
	SeedCore::Actor chargeEffectActor;
	SeedCore::Actor shotEffectActor;
	SeedCore::Actor bgmActor;
	SeedCore::Actor pauseUIActor;
	SeedCore::Actor continueButtonActor;
	SeedCore::Actor retryButtonActor;
	SeedCore::Actor backTitleButtonActor;
	SeedCore::Actor pauseSelectActor;
	SeedCore::Actor pauseBackActor;
	SeedCore::Actor clickAudioActor;
	SeedCore::Actor openAudioActor;
	SeedCore::Actor closeAudioActor;
	SeedCore::Actor hoverAudioActor;
	SeedCore::Position* position = nullptr;
	SeedCore::Rotation* rotation = nullptr;
	SeedCore::Rotation* firstPersonCameraBrainRotate;
	SeedCore::Scale* scale = nullptr;
	SeedCore::CharacterController* myCharacterController = nullptr;
	SeedCore::LinearVelocity* velocity = nullptr;
	SeedCore::CameraBrain* firstPersonCameraBrainComp;
	SeedCore::AudioSource* jumpAudio;
	SeedCore::AudioSource* landAudio;
	SeedCore::AudioSource* chargeAudio;
	SeedCore::AudioSource* shotAudio;
	SeedCore::AudioSource* checkPointAudio;
	SeedCore::Animator* myAnimator;
	BulletStartController* bulletStartController = nullptr;
	CameraController* cameraController = nullptr;
	AnnounceController* announceController = nullptr;
};
REGISTER_COMPONENT(PlayerController);
