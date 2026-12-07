#include <FoundationEngine/Prelude.h>
#include <FoundationEngine/Reflection/ReflectionRegistry.h>
#include <UserProject/Script/AnnounceController.h>
#include <UserProject/Script/BallController.h>
#include <UserProject/Script/BallReseterController.h>
#include <UserProject/Script/BlueAreaController.h>
#include <UserProject/Script/BombController.h>
#include <UserProject/Script/BombExplosionController.h>
#include <UserProject/Script/BulletController.h>
#include <UserProject/Script/BulletNaviController.h>
#include <UserProject/Script/Button.h>
#include <UserProject/Script/CameraController.h>
#include <UserProject/Script/ChanceToUtanByRandom.h>
#include <UserProject/Script/ChargeGaugeController.h>
#include <UserProject/Script/CheckPointAreaController.h>
#include <UserProject/Script/CircuitSystem.h>
#include <UserProject/Script/CostGaugeController.h>
#include <UserProject/Script/DoorSystem.h>
#include <UserProject/Script/FirstPersonCameraController.h>
#include <UserProject/Script/FloorMoveSystem.h>
#include <UserProject/Script/GoalSystem.h>
#include <UserProject/Script/HintSystem.h>
#include <UserProject/Script/InfoController.h>
#include <UserProject/Script/LaserController.h>
#include <UserProject/Script/LightSwitchSystem.h>
#include <UserProject/Script/OrangeAreaController.h>
#include <UserProject/Script/PendulumController.h>
#include <UserProject/Script/PlayerController.h>
#include <UserProject/Script/StageSelectButtonController.h>
#include <UserProject/Script/StopController.h>
#include <UserProject/Script/SwitchSystem.h>
#include <UserProject/Script/SynchroMarkerController.h>
#include <UserProject/Script/TitleChapterChangeSystem.h>
#include <UserProject/Script/TitleLogoController.h>
#include <UserProject/Script/TitleStageController.h>

extern "C" int _force_reflection_AnnounceController = 0;
extern "C" int _force_reflection_BallController = 0;
extern "C" int _force_reflection_BallReseterController = 0;
extern "C" int _force_reflection_BlueAreaController = 0;
extern "C" int _force_reflection_BombController = 0;
extern "C" int _force_reflection_BombExplosionController = 0;
extern "C" int _force_reflection_BulletController = 0;
extern "C" int _force_reflection_BulletNaviController = 0;
extern "C" int _force_reflection_Button = 0;
extern "C" int _force_reflection_CameraController = 0;
extern "C" int _force_reflection_ChanceToUtanByRandom = 0;
extern "C" int _force_reflection_ChargeGaugeController = 0;
extern "C" int _force_reflection_CheckPointAreaController = 0;
extern "C" int _force_reflection_CircuitSystem = 0;
extern "C" int _force_reflection_CostGaugeController = 0;
extern "C" int _force_reflection_DoorSystem = 0;
extern "C" int _force_reflection_FirstPersonCameraController = 0;
extern "C" int _force_reflection_FloorMoveSystem = 0;
extern "C" int _force_reflection_GoalSystem = 0;
extern "C" int _force_reflection_HintSystem = 0;
extern "C" int _force_reflection_InfoController = 0;
extern "C" int _force_reflection_LaserController = 0;
extern "C" int _force_reflection_LightSwitchSystem = 0;
extern "C" int _force_reflection_OrangeAreaController = 0;
extern "C" int _force_reflection_PendulumController = 0;
extern "C" int _force_reflection_PlayerController = 0;
extern "C" int _force_reflection_StageSelectButtonController = 0;
extern "C" int _force_reflection_StopController = 0;
extern "C" int _force_reflection_SwitchSystem = 0;
extern "C" int _force_reflection_SynchroMarkerController = 0;
extern "C" int _force_reflection_TitleChapterChangeSystem = 0;
extern "C" int _force_reflection_TitleLogoController = 0;
extern "C" int _force_reflection_TitleStageController = 0;

namespace SeedCore
{
	 namespace ScReflection
	 {
		// ---- UserProject/Script/AnnounceController.h ----
		struct Register_AnnounceController
		{
			Register_AnnounceController()
			{
				ReflectionRegistry::Register(String("AnnounceController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					AnnounceController& obj = *static_cast<AnnounceController*>(ptr);
					outInfo.push_back({ String("announceTime"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.announceTime) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("fadeTime"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.fadeTime) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
				});
			}
		};
		static Register_AnnounceController global_AnnounceController_register;

		// ---- UserProject/Script/BallController.h ----
		struct Register_BallController
		{
			Register_BallController()
			{
				ReflectionRegistry::Register(String("BallController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					BallController& obj = *static_cast<BallController*>(ptr);
					outInfo.push_back({ String("respawnHeight"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.respawnHeight) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("stopAirResistance"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.stopAirResistance) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("stopAngularResistance"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.stopAngularResistance) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
				});
			}
		};
		static Register_BallController global_BallController_register;

		// ---- UserProject/Script/BallReseterController.h ----
		struct Register_BallReseterController
		{
			Register_BallReseterController()
			{
				ReflectionRegistry::Register(String("BallReseterController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					BallReseterController& obj = *static_cast<BallReseterController*>(ptr);
					outInfo.push_back({ String("turnSpeed"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.turnSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
				});
			}
		};
		static Register_BallReseterController global_BallReseterController_register;

		// ---- UserProject/Script/BlueAreaController.h ----
		struct Register_BlueAreaController
		{
			Register_BlueAreaController()
			{
				ReflectionRegistry::Register(String("BlueAreaController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					BlueAreaController& obj = *static_cast<BlueAreaController*>(ptr);
					{
						FieldInfo fi;
						fi.name_ = String("フェード時間");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.fadeTime_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Float;
						fi.clampMin_ = 0.0f;
						fi.clampMax_ = 10000.0f;
						outInfo.push_back(std::move(fi));
					}
					{
						FieldInfo fi;
						fi.name_ = String("切り替わり時間");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.switchTime_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Float;
						fi.clampMin_ = 0.0f;
						fi.clampMax_ = 10000.0f;
						outInfo.push_back(std::move(fi));
					}
				});
			}
		};
		static Register_BlueAreaController global_BlueAreaController_register;

		// ---- UserProject/Script/BombController.h ----
		struct Register_BombController
		{
			Register_BombController()
			{
				ReflectionRegistry::Register(String("BombController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					BombController& obj = *static_cast<BombController*>(ptr);
					outInfo.push_back({ String("moveX"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.moveX) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("moveZ"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.moveZ) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("moveSpeed"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.moveSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("turnSpeed"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.turnSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("explosionInterval"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.explosionInterval) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("explosionRadius"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.explosionRadius) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("startX"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.startX) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Bool });
					outInfo.push_back({ String("timerOffset"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.timerOffset) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Vector3 });
				});
			}
		};
		static Register_BombController global_BombController_register;

		// ---- UserProject/Script/BombExplosionController.h ----
		struct Register_BombExplosionController
		{
			Register_BombExplosionController()
			{
				ReflectionRegistry::Register(String("BombExplosionController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					BombExplosionController& obj = *static_cast<BombExplosionController*>(ptr);
					outInfo.push_back({ String("scaleUpTime"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.scaleUpTime) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("scaleDownTime"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.scaleDownTime) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("waitTime"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.waitTime) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
				});
			}
		};
		static Register_BombExplosionController global_BombExplosionController_register;

		// ---- UserProject/Script/BulletController.h ----
		struct Register_BulletController
		{
			Register_BulletController()
			{
				ReflectionRegistry::Register(String("BulletController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					BulletController& obj = *static_cast<BulletController*>(ptr);
					outInfo.push_back({ String("minSize"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.minSize) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("maxSize"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.maxSize) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("minSpeed"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.minSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("maxSpeed"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.maxSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("minAliveTime"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.minAliveTime) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("maxAliveTime"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.maxAliveTime) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("turnSpeed"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.turnSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("turnAxis"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.turnAxis) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Vector3 });
					outInfo.push_back({ String("stopTimerOffset"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.stopTimerOffset) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Vector3 });
				});
			}
		};
		static Register_BulletController global_BulletController_register;

		// ---- UserProject/Script/BulletNaviController.h ----
		struct Register_BulletNaviController
		{
			Register_BulletNaviController()
			{
				ReflectionRegistry::Register(String("BulletNaviController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					BulletNaviController& obj = *static_cast<BulletNaviController*>(ptr);
					outInfo.push_back({ String("interval"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.interval) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("scrollSpeed"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.scrollSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
				});
			}
		};
		static Register_BulletNaviController global_BulletNaviController_register;

		// ---- UserProject/Script/Button.h ----
		struct Register_Button
		{
			Register_Button()
			{
				ReflectionRegistry::Register(String("Button"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					Button& obj = *static_cast<Button*>(ptr);
					outInfo.push_back({ String("ボタン判定の大きさの倍率"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.buttonScale) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("クリック時アニメーションするか"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.clickAnim) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Bool });
					outInfo.push_back({ String("押されているときの大きさの倍率"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.pushButtonScale) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
				});
			}
		};
		static Register_Button global_Button_register;

		// ---- UserProject/Script/CameraController.h ----
		struct Register_CameraController
		{
			Register_CameraController()
			{
				ReflectionRegistry::Register(String("CameraController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					CameraController& obj = *static_cast<CameraController*>(ptr);
					outInfo.push_back({ String("smoothFocusSpeed"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.smoothFocusSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("lookPlayerHeight"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.lookPlayerHeight) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("distance"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.distance) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("minDistance"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.minDistance) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("maxDistance"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.maxDistance) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("zoomSpeed"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.zoomSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("horizontalSensitivity"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.horizontalSensitivity) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("verticalSensitivity"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.verticalSensitivity) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("pitchMin"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.pitchMin) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("pitchMax"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.pitchMax) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
				});
			}
		};
		static Register_CameraController global_CameraController_register;

		// ---- UserProject/Script/ChanceToUtanByRandom.h ----
		struct Register_ChanceToUtanByRandom
		{
			Register_ChanceToUtanByRandom()
			{
				ReflectionRegistry::Register(String("ChanceToUtanByRandom"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					ChanceToUtanByRandom& obj = *static_cast<ChanceToUtanByRandom*>(ptr);
					{
						FieldInfo fi;
						fi.name_ = String("空の確率の分母");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.denominatorSky_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Int;
						fi.clampMin_ = 2;
						fi.clampMax_ = 8192;
						outInfo.push_back(std::move(fi));
					}
					{
						FieldInfo fi;
						fi.name_ = String("プレイヤーの確率の分母");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.denominatorPlayer_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Int;
						fi.clampMin_ = 2;
						fi.clampMax_ = 8192;
						outInfo.push_back(std::move(fi));
					}
				});
			}
		};
		static Register_ChanceToUtanByRandom global_ChanceToUtanByRandom_register;

		// ---- UserProject/Script/ChargeGaugeController.h ----
		struct Register_ChargeGaugeController
		{
			Register_ChargeGaugeController()
			{
				ReflectionRegistry::Register(String("ChargeGaugeController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					ChargeGaugeController& obj = *static_cast<ChargeGaugeController*>(ptr);
					outInfo.push_back({ String("posXMin"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.posXMin) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("posXMax"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.posXMax) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("sizeXMin"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.sizeXMin) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("sizeXMax"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.sizeXMax) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
				});
			}
		};
		static Register_ChargeGaugeController global_ChargeGaugeController_register;

		// ---- UserProject/Script/CheckPointAreaController.h ----
		struct Register_CheckPointAreaController
		{
			Register_CheckPointAreaController()
			{
				ReflectionRegistry::Register(String("CheckPointAreaController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					CheckPointAreaController& obj = *static_cast<CheckPointAreaController*>(ptr);
					outInfo.push_back({ String("何個目のチェックポイントか"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.step) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int });
					outInfo.push_back({ String("firstPerson"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.firstPerson) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Bool });
				});
			}
		};
		static Register_CheckPointAreaController global_CheckPointAreaController_register;

		// ---- UserProject/Script/CircuitSystem.h ----
		struct Register_CircuitSystem
		{
			Register_CircuitSystem()
			{
				ReflectionRegistry::Register(String("CircuitSystem"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					CircuitSystem& obj = *static_cast<CircuitSystem*>(ptr);
					{
						FieldInfo fi;
						fi.name_ = String("論理");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.logic_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Enum;
						fi.enum_.typeName_ = String("CircuitSystem::Logic");
						outInfo.push_back(std::move(fi));
					}
					{
						FieldInfo fi;
						fi.name_ = String("起動最低数");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.guaranteeCount_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Int;
						fi.clampMin_ = 0;
						fi.clampMax_ = 100000;
						outInfo.push_back(std::move(fi));
					}
					outInfo.push_back({ String("結果を反転"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.flipResult_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Bool });
					outInfo.push_back({ String("結果を保持"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.keepResult_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Bool });
				});
			}
		};
		static Register_CircuitSystem global_CircuitSystem_register;

		// ---- UserProject/Script/CostGaugeController.h ----
		struct Register_CostGaugeController
		{
			Register_CostGaugeController()
			{
				ReflectionRegistry::Register(String("CostGaugeController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					CostGaugeController& obj = *static_cast<CostGaugeController*>(ptr);
					outInfo.push_back({ String("posXMin"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.posXMin) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("posXMax"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.posXMax) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("sizeXMin"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.sizeXMin) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("sizeXMax"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.sizeXMax) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("gaugeMoveSpeed"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.gaugeMoveSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
				});
			}
		};
		static Register_CostGaugeController global_CostGaugeController_register;

		// ---- UserProject/Script/DoorSystem.h ----
		struct Register_DoorSystem
		{
			Register_DoorSystem()
			{
				ReflectionRegistry::Register(String("DoorSystem"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					DoorSystem& obj = *static_cast<DoorSystem*>(ptr);
					{
						FieldInfo fi;
						fi.name_ = String("沈む距離");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.sinkDistance_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Float;
						fi.clampMin_ = 0.0f;
						fi.clampMax_ = 10000.0f;
						outInfo.push_back(std::move(fi));
					}
					{
						FieldInfo fi;
						fi.name_ = String("開くまでの時間");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.openTime_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Float;
						fi.clampMin_ = 0.0f;
						fi.clampMax_ = 10000.0f;
						outInfo.push_back(std::move(fi));
					}
					{
						FieldInfo fi;
						fi.name_ = String("閉まるまでの時間");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.closeTime_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Float;
						fi.clampMin_ = 0.0f;
						fi.clampMax_ = 10000.0f;
						outInfo.push_back(std::move(fi));
					}
					outInfo.push_back({ String("開いたときアナウンスするかどうか"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.openAnnounce) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Bool });
				});
			}
		};
		static Register_DoorSystem global_DoorSystem_register;

		// ---- UserProject/Script/FirstPersonCameraController.h ----
		struct Register_FirstPersonCameraController
		{
			Register_FirstPersonCameraController()
			{
				ReflectionRegistry::Register(String("FirstPersonCameraController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					FirstPersonCameraController& obj = *static_cast<FirstPersonCameraController*>(ptr);
					outInfo.push_back({ String("offset"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.offset) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Vector3 });
				});
			}
		};
		static Register_FirstPersonCameraController global_FirstPersonCameraController_register;

		// ---- UserProject/Script/FloorMoveSystem.h ----
		struct Register_FloorMoveSystem
		{
			Register_FloorMoveSystem()
			{
				ReflectionRegistry::Register(String("FloorMoveSystem"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					FloorMoveSystem& obj = *static_cast<FloorMoveSystem*>(ptr);
					{
						FieldInfo fi;
						fi.name_ = String("動き方");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.moveType_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Enum;
						fi.enum_.typeName_ = String("FloorMoveSystem::MoveType");
						outInfo.push_back(std::move(fi));
					}
					{
						auto& arr = obj.localPositions_;
						FieldInfo header;
						header.name_ = String("床からのProbeの相対位置");
						header.offset_ = 0;
						header.type_ = AttributeType::Vector3;
						header.array_.size_ = arr.size();
						header.array_.add_ = [&obj]() { obj.localPositions_.push_back({}); };
						header.array_.remove_ = [&obj](Size idx) { if (idx < obj.localPositions_.size()) obj.localPositions_.erase(obj.localPositions_.begin() + idx); };
						outInfo.push_back(std::move(header));
						for (Size i = 0; i < arr.size(); ++i)
						{
							outInfo.push_back({ String("[" + std::to_string(i) + "]"), 0, AttributeType::Vector3, PayloadType::None, &arr[i] });
						}
					}
					{
						FieldInfo fi;
						fi.name_ = String("速度");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.scalarSpeed_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Float;
						fi.clampMin_ = 0.0f;
						fi.clampMax_ = 10000.0f;
						outInfo.push_back(std::move(fi));
					}
					outInfo.push_back({ String("端での待ち時間"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.waitTime_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("電力を用いるか"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.isCanCircuit_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Bool });
					outInfo.push_back({ String("デバッグアローを描画するか"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.isDebugArrowDraw_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Bool });
					outInfo.push_back({ String("点線を描画するか"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.isDotDraw_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Bool });
					{
						FieldInfo fi;
						fi.name_ = String("点線の間隔");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.dotSpacing_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Float;
						fi.clampMin_ = 0.01f;
						fi.clampMax_ = 10000.0f;
						outInfo.push_back(std::move(fi));
					}
				});
			}
		};
		static Register_FloorMoveSystem global_FloorMoveSystem_register;

		// ---- UserProject/Script/GoalSystem.h ----
		struct Register_GoalSystem
		{
			Register_GoalSystem()
			{
				ReflectionRegistry::Register(String("GoalSystem"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					GoalSystem& obj = *static_cast<GoalSystem*>(ptr);
					{
						FieldInfo fi;
						fi.name_ = String("範囲");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.range_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Float;
						fi.clampMin_ = 0.0f;
						fi.clampMax_ = 10000.0f;
						outInfo.push_back(std::move(fi));
					}
				});
			}
		};
		static Register_GoalSystem global_GoalSystem_register;

		// ---- UserProject/Script/HintSystem.h ----
		struct Register_HintSystem
		{
			Register_HintSystem()
			{
				ReflectionRegistry::Register(String("HintSystem"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					HintSystem& obj = *static_cast<HintSystem*>(ptr);
					outInfo.push_back({ String("回転速度"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.rotateSpeed_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("表示維持時間"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.maintainTime_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("フェード時間"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.fadeTime_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
				});
			}
		};
		static Register_HintSystem global_HintSystem_register;

		// ---- UserProject/Script/InfoController.h ----
		struct Register_InfoController
		{
			Register_InfoController()
			{
				ReflectionRegistry::Register(String("InfoController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					InfoController& obj = *static_cast<InfoController*>(ptr);
					outInfo.push_back({ String("枚数"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.pictureCount) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int });
					outInfo.push_back({ String("左右ボタンの動く速さ"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.buttonMoveSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("左右ボタンの動く振れ幅"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.buttonMoveLength) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("左右ボタンのホバー時サイズ"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.rightLeftButtonHoverSize) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("左右ボタンのデフォルトサイズ"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.rightLeftButtonDefaultSize) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("左右ボタンのサイズ変更スピード"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.rightLeftButtonSizeChangeSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("スタートボタンホバー時のサイズ"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.startButtonHoverSize) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("スタートボタンサイズ変更スピード"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.startButtonSizeChangeSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
				});
			}
		};
		static Register_InfoController global_InfoController_register;

		// ---- UserProject/Script/LaserController.h ----
		struct Register_LaserController
		{
			Register_LaserController()
			{
				ReflectionRegistry::Register(String("LaserController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					LaserController& obj = *static_cast<LaserController*>(ptr);
					outInfo.push_back({ String("centerOffset"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.centerOffset) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Vector3 });
					outInfo.push_back({ String("deltaOffset"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.deltaOffset) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Vector3 });
					outInfo.push_back({ String("length"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.length) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("tickness"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.tickness) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
				});
			}
		};
		static Register_LaserController global_LaserController_register;

		// ---- UserProject/Script/LightSwitchSystem.h ----
		struct Register_LightSwitchSystem
		{
			Register_LightSwitchSystem()
			{
				ReflectionRegistry::Register(String("LightSwitchSystem"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					LightSwitchSystem& obj = *static_cast<LightSwitchSystem*>(ptr);
					outInfo.push_back({ String("回転速度"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.rotateSpeed_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("反応距離"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.detectDistance_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("点灯を保持"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.keepResult_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Bool });
				});
			}
		};
		static Register_LightSwitchSystem global_LightSwitchSystem_register;

		// ---- UserProject/Script/OrangeAreaController.h ----
		struct Register_OrangeAreaController
		{
			Register_OrangeAreaController()
			{
				ReflectionRegistry::Register(String("OrangeAreaController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					OrangeAreaController& obj = *static_cast<OrangeAreaController*>(ptr);
					{
						FieldInfo fi;
						fi.name_ = String("フェード時間");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.fadeTime_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Float;
						fi.clampMin_ = 0.0f;
						fi.clampMax_ = 10000.0f;
						outInfo.push_back(std::move(fi));
					}
					{
						FieldInfo fi;
						fi.name_ = String("切り替わり時間");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.switchTime_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Float;
						fi.clampMin_ = 0.0f;
						fi.clampMax_ = 10000.0f;
						outInfo.push_back(std::move(fi));
					}
				});
			}
		};
		static Register_OrangeAreaController global_OrangeAreaController_register;

		// ---- UserProject/Script/PendulumController.h ----
		struct Register_PendulumController
		{
			Register_PendulumController()
			{
				ReflectionRegistry::Register(String("PendulumController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					PendulumController& obj = *static_cast<PendulumController*>(ptr);
					outInfo.push_back({ String("rotateSpeed"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.rotateSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("targetAngle"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.targetAngle) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
				});
			}
		};
		static Register_PendulumController global_PendulumController_register;

		// ---- UserProject/Script/PlayerController.h ----
		struct Register_PlayerController
		{
			Register_PlayerController()
			{
				ReflectionRegistry::Register(String("PlayerController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					PlayerController& obj = *static_cast<PlayerController*>(ptr);
					outInfo.push_back({ String("acceleration"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.acceleration) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("airAcceleration"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.airAcceleration) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("turnSpeed"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.turnSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("jumpEnableTime"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.jumpEnableTime) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("jumpInputBufferTime"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.jumpInputBufferTime) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("maxJumpInputTime"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.maxJumpInputTime) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("jumpGravityScaler"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.jumpGravityScaler) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("coyoteTime"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.coyoteTime) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("maxShotChargeTime"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.maxShotChargeTime) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("bulletOffsetY"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.bulletOffsetY) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("minBulletOffsetZ"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.minBulletOffsetZ) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("maxBulletOffsetZ"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.maxBulletOffsetZ) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("bulletRemoveDistance"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.bulletRemoveDistance) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("deadPosY"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.deadPosY) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("firstPersonSensitivity"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.firstPersonSensitivity) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("firstPersonMinPitch"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.firstPersonMinPitch) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("firstPersonMaxPitch"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.firstPersonMaxPitch) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("resetInputTime"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.resetInputTime) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("bulletMinSize"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.bulletMinSize) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("bulletMaxSize"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.bulletMaxSize) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("thirdPersonFov"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.thirdPersonFov) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("firstPersonFov"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.firstPersonFov) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("maxCostGauge"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.maxCostGauge) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int });
					outInfo.push_back({ String("minAddCostGauge"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.minAddCostGauge) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int });
					outInfo.push_back({ String("maxAddCostGauge"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.maxAddCostGauge) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int });
				});
			}
		};
		static Register_PlayerController global_PlayerController_register;

		// ---- UserProject/Script/StageSelectButtonController.h ----
		struct Register_StageSelectButtonController
		{
			Register_StageSelectButtonController()
			{
				ReflectionRegistry::Register(String("StageSelectButtonController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					StageSelectButtonController& obj = *static_cast<StageSelectButtonController*>(ptr);
					outInfo.push_back({ String("stageNumber"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.stageNumber) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int });
					outInfo.push_back({ String("onCursorColor"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.onCursorColor) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Color });
					outInfo.push_back({ String("clickedColor"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.clickedColor) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Color });
					outInfo.push_back({ String("colorChangeSpeed"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.colorChangeSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("clickedSize"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.clickedSize) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("onCursorSize"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.onCursorSize) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("sizeChangeSpeed"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.sizeChangeSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("sceneChangeWaitTime"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.sceneChangeWaitTime) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
				});
			}
		};
		static Register_StageSelectButtonController global_StageSelectButtonController_register;

		// ---- UserProject/Script/StopController.h ----
		struct Register_StopController
		{
			Register_StopController()
			{
				ReflectionRegistry::Register(String("StopController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					StopController& obj = *static_cast<StopController*>(ptr);
					outInfo.push_back({ String("stopTimerOffset"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.stopTimerOffset) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Vector3 });
				});
			}
		};
		static Register_StopController global_StopController_register;

		// ---- UserProject/Script/SwitchSystem.h ----
		struct Register_SwitchSystem
		{
			Register_SwitchSystem()
			{
				ReflectionRegistry::Register(String("SwitchSystem"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					SwitchSystem& obj = *static_cast<SwitchSystem*>(ptr);
					{
						FieldInfo fi;
						fi.name_ = String("動作");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.mode_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Enum;
						fi.enum_.typeName_ = String("SwitchSystem::Mode");
						outInfo.push_back(std::move(fi));
					}
					{
						FieldInfo fi;
						fi.name_ = String("判定の形");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.shape_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Enum;
						fi.enum_.typeName_ = String("SwitchSystem::Shape");
						outInfo.push_back(std::move(fi));
					}
					outInfo.push_back({ String("判定サイズ"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.detectSize_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Vector3 });
					outInfo.push_back({ String("判定オフセット"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.detectOffset_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Vector3 });
					{
						auto& arr = obj.targetTags_;
						FieldInfo header;
						header.name_ = String("対象タグ");
						header.offset_ = 0;
						header.type_ = AttributeType::String;
						header.array_.size_ = arr.size();
						header.array_.add_ = [&obj]() { obj.targetTags_.push_back({}); };
						header.array_.remove_ = [&obj](Size idx) { if (idx < obj.targetTags_.size()) obj.targetTags_.erase(obj.targetTags_.begin() + idx); };
						outInfo.push_back(std::move(header));
						for (Size i = 0; i < arr.size(); ++i)
						{
							outInfo.push_back({ String("[" + std::to_string(i) + "]"), 0, AttributeType::String, PayloadType::None, &arr[i] });
						}
					}
					{
						FieldInfo fi;
						fi.name_ = String("クールタイム");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.cooltime_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Float;
						fi.clampMin_ = 0.0f;
						fi.clampMax_ = 10000.0f;
						outInfo.push_back(std::move(fi));
					}
					outInfo.push_back({ String("オンになるための最低押下時間"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.minPushTime_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("判定範囲を描画するか"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.isDebugAreaDraw_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Bool });
				});
			}
		};
		static Register_SwitchSystem global_SwitchSystem_register;

		// ---- UserProject/Script/SynchroMarkerController.h ----
		struct Register_SynchroMarkerController
		{
			Register_SynchroMarkerController()
			{
				ReflectionRegistry::Register(String("SynchroMarkerController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					SynchroMarkerController& obj = *static_cast<SynchroMarkerController*>(ptr);
					outInfo.push_back({ String("回転を追従させるかどうか"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.rotateFollow) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Bool });
				});
			}
		};
		static Register_SynchroMarkerController global_SynchroMarkerController_register;

		// ---- UserProject/Script/TitleChapterChangeSystem.h ----
		struct Register_TitleChapterChangeSystem
		{
			Register_TitleChapterChangeSystem()
			{
				ReflectionRegistry::Register(String("TitleChapterChangeSystem"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					TitleChapterChangeSystem& obj = *static_cast<TitleChapterChangeSystem*>(ptr);
					outInfo.push_back({ String("最大チャプター数"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.maxChapterNum) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int });
					outInfo.push_back({ String("チャプタースクロール速度"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.chapterScrollSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("左右ボタン最大サイズ"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.maxButtonSize) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("左右ボタン最小サイズ"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.minButtonSize) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("左右ボタンサイズ変更速度"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.sizeChangeSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
				});
			}
		};
		static Register_TitleChapterChangeSystem global_TitleChapterChangeSystem_register;

		// ---- UserProject/Script/TitleLogoController.h ----
		struct Register_TitleLogoController
		{
			Register_TitleLogoController()
			{
				ReflectionRegistry::Register(String("TitleLogoController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					TitleLogoController& obj = *static_cast<TitleLogoController*>(ptr);
					outInfo.push_back({ String("moveTime"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.moveTime) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("minPosY"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.minPosY) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("maxPosY"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.maxPosY) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
				});
			}
		};
		static Register_TitleLogoController global_TitleLogoController_register;

		// ---- UserProject/Script/TitleStageController.h ----
		struct Register_TitleStageController
		{
			Register_TitleStageController()
			{
				ReflectionRegistry::Register(String("TitleStageController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					TitleStageController& obj = *static_cast<TitleStageController*>(ptr);
					outInfo.push_back({ String("表示チャプター"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.chapter) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int });
					outInfo.push_back({ String("スケール変更速度"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.scaleChangeSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
					outInfo.push_back({ String("回転速度"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.rotateSpeed) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Float });
				});
			}
		};
		static Register_TitleStageController global_TitleStageController_register;

		struct RegisterEnum_CircuitSystem_Logic
		{
			RegisterEnum_CircuitSystem_Logic()
			{
				EnumRegistry::Register(String("CircuitSystem::Logic"), {
					{ static_cast<Int>(CircuitSystem::Logic::And), String("And") },
					{ static_cast<Int>(CircuitSystem::Logic::Or), String("Or") },
					{ static_cast<Int>(CircuitSystem::Logic::Count), String("Count") },
				});
			}
		};
		static RegisterEnum_CircuitSystem_Logic global_CircuitSystem_Logic_enum_register;

		struct RegisterEnum_FloorMoveSystem_MoveType
		{
			RegisterEnum_FloorMoveSystem_MoveType()
			{
				EnumRegistry::Register(String("FloorMoveSystem::MoveType"), {
					{ static_cast<Int>(FloorMoveSystem::MoveType::PingPong), String("PingPong") },
					{ static_cast<Int>(FloorMoveSystem::MoveType::Repeat), String("Repeat") },
					{ static_cast<Int>(FloorMoveSystem::MoveType::Circuit), String("Circuit") },
				});
			}
		};
		static RegisterEnum_FloorMoveSystem_MoveType global_FloorMoveSystem_MoveType_enum_register;

		struct RegisterEnum_SwitchSystem_Mode
		{
			RegisterEnum_SwitchSystem_Mode()
			{
				EnumRegistry::Register(String("SwitchSystem::Mode"), {
					{ static_cast<Int>(SwitchSystem::Mode::Momentary), String("Momentary") },
					{ static_cast<Int>(SwitchSystem::Mode::Toggle), String("Toggle") },
					{ static_cast<Int>(SwitchSystem::Mode::Latch), String("Latch") },
				});
			}
		};
		static RegisterEnum_SwitchSystem_Mode global_SwitchSystem_Mode_enum_register;

		struct RegisterEnum_SwitchSystem_Shape
		{
			RegisterEnum_SwitchSystem_Shape()
			{
				EnumRegistry::Register(String("SwitchSystem::Shape"), {
					{ static_cast<Int>(SwitchSystem::Shape::Sphere), String("Sphere") },
					{ static_cast<Int>(SwitchSystem::Shape::Box), String("Box") },
				});
			}
		};
		static RegisterEnum_SwitchSystem_Shape global_SwitchSystem_Shape_enum_register;

	}
}