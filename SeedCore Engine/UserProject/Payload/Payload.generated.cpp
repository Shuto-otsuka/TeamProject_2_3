#include <FoundationEngine/Prelude.h>
#include <FoundationEngine/Payload/PayloadRegistry.h>
#include <UserProject/Script/AnnounceController.h>
#include <UserProject/Script/BallReseterController.h>
#include <UserProject/Script/CircuitSystem.h>
#include <UserProject/Script/CostGaugeController.h>
#include <UserProject/Script/DoorSystem.h>
#include <UserProject/Script/FloorMoveSystem.h>
#include <UserProject/Script/GoalSystem.h>
#include <UserProject/Script/InfoController.h>
#include <UserProject/Script/StopController.h>
#include <UserProject/Script/SynchroMarkerController.h>

extern "C" int _force_payload_AnnounceController = 0;
extern "C" int _force_payload_BallReseterController = 0;
extern "C" int _force_payload_CircuitSystem = 0;
extern "C" int _force_payload_CostGaugeController = 0;
extern "C" int _force_payload_DoorSystem = 0;
extern "C" int _force_payload_FloorMoveSystem = 0;
extern "C" int _force_payload_GoalSystem = 0;
extern "C" int _force_payload_InfoController = 0;
extern "C" int _force_payload_StopController = 0;
extern "C" int _force_payload_SynchroMarkerController = 0;

namespace SeedCore
{
	 namespace ScPayload
	 {
		// ---- UserProject/Script/AnnounceController.h ----
		struct Register_AnnounceController
		{
			Register_AnnounceController()
			{
				PayloadRegistry::Register(String("AnnounceController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					AnnounceController& obj = *static_cast<AnnounceController*>(ptr);
					outInfo.push_back({ String("firstPersonImage"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.firstPersonImage) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Texture });
					outInfo.push_back({ String("thirdPersonImage"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.thirdPersonImage) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Texture });
					outInfo.push_back({ String("costResetImage"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.costResetImage) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Texture });
					outInfo.push_back({ String("costOverImage"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.costOverImage) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Texture });
					outInfo.push_back({ String("ballResetImage"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.ballResetImage) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Texture });
					outInfo.push_back({ String("checkPointImage"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.checkPointImage) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Texture });
					outInfo.push_back({ String("deathImage"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.deathImage) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Texture });
					outInfo.push_back({ String("openGateImage"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.openGateImage) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Texture });
					outInfo.push_back({ String("breakeWallImage"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.breakeWallImage) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Texture });
					outInfo.push_back({ String("switchOnImage"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.switchOnImage) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Texture });
					outInfo.push_back({ String("noScaffoldImage"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.noScaffoldImage) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Texture });
					outInfo.push_back({ String("bulletDestroyImage"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.bulletDestroyImage) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Texture });
					outInfo.push_back({ String("saveImage"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.saveImage) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Texture });
				});
			}
		};
		static Register_AnnounceController global_AnnounceController_register;

		// ---- UserProject/Script/BallReseterController.h ----
		struct Register_BallReseterController
		{
			Register_BallReseterController()
			{
				PayloadRegistry::Register(String("BallReseterController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					BallReseterController& obj = *static_cast<BallReseterController*>(ptr);
					outInfo.push_back({ String("対象ボール"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.ballActorID) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Actor });
				});
			}
		};
		static Register_BallReseterController global_BallReseterController_register;

		// ---- UserProject/Script/CircuitSystem.h ----
		struct Register_CircuitSystem
		{
			Register_CircuitSystem()
			{
				PayloadRegistry::Register(String("CircuitSystem"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					CircuitSystem& obj = *static_cast<CircuitSystem*>(ptr);
					{
						auto& arr = obj.inputActorIDs_;
						FieldInfo header;
						header.name_ = String("入力アクター");
						header.offset_ = 0;
						header.type_ = AttributeType::Int;
						header.assetType_ = PayloadType::Actor;
						header.array_.size_ = arr.size();
						header.array_.add_ = [&obj]() { obj.inputActorIDs_.push_back({}); };
						header.array_.remove_ = [&obj](Size idx) { if (idx < obj.inputActorIDs_.size()) obj.inputActorIDs_.erase(obj.inputActorIDs_.begin() + idx); };
						header.array_.lastPtr_ = [&obj]() -> void* { return &obj.inputActorIDs_.back(); };
						outInfo.push_back(std::move(header));
						for (Size i = 0; i < arr.size(); ++i)
						{
							outInfo.push_back({ String("[" + std::to_string(i) + "]"), 0, AttributeType::Int, PayloadType::Actor, &arr[i] });
						}
					}
				});
			}
		};
		static Register_CircuitSystem global_CircuitSystem_register;

		// ---- UserProject/Script/CostGaugeController.h ----
		struct Register_CostGaugeController
		{
			Register_CostGaugeController()
			{
				PayloadRegistry::Register(String("CostGaugeController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					CostGaugeController& obj = *static_cast<CostGaugeController*>(ptr);
					outInfo.push_back({ String("costGaugeAddSprite"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.costGaugeAddSprite) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Texture });
					outInfo.push_back({ String("costGaugeOverSprite"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.costGaugeOverSprite) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Texture });
				});
			}
		};
		static Register_CostGaugeController global_CostGaugeController_register;

		// ---- UserProject/Script/DoorSystem.h ----
		struct Register_DoorSystem
		{
			Register_DoorSystem()
			{
				PayloadRegistry::Register(String("DoorSystem"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					DoorSystem& obj = *static_cast<DoorSystem*>(ptr);
					outInfo.push_back({ String("起動元回路"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.circuitActorID_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Actor });
				});
			}
		};
		static Register_DoorSystem global_DoorSystem_register;

		// ---- UserProject/Script/FloorMoveSystem.h ----
		struct Register_FloorMoveSystem
		{
			Register_FloorMoveSystem()
			{
				PayloadRegistry::Register(String("FloorMoveSystem"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					FloorMoveSystem& obj = *static_cast<FloorMoveSystem*>(ptr);
					{
						FieldInfo fi;
						fi.name_ = String("起動元回路");
						fi.offset_ = static_cast<Size>(reinterpret_cast<const Byte*>(&obj.circuitActorID_) - reinterpret_cast<const Byte*>(&obj));
						fi.type_ = AttributeType::Int;
						fi.assetType_ = PayloadType::Actor;
						fi.enableIf_ = [](void* p) -> Bool { auto& o = *static_cast<FloorMoveSystem*>(p); return o.isCanCircuit_; };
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
				PayloadRegistry::Register(String("GoalSystem"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					GoalSystem& obj = *static_cast<GoalSystem*>(ptr);
					outInfo.push_back({ String("遷移先シーン"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.nextSceneID_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Scene });
					outInfo.push_back({ String("タイトルシーン"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.titleSceneID_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Scene });
					outInfo.push_back({ String("リトライ先シーン"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.retrySceneID_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Scene });
					outInfo.push_back({ String("ローディングシーン"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.loadingSceneID_) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Scene });
				});
			}
		};
		static Register_GoalSystem global_GoalSystem_register;

		// ---- UserProject/Script/InfoController.h ----
		struct Register_InfoController
		{
			Register_InfoController()
			{
				PayloadRegistry::Register(String("InfoController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					InfoController& obj = *static_cast<InfoController*>(ptr);
					outInfo.push_back({ String("一枚絵"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.picture) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Texture });
				});
			}
		};
		static Register_InfoController global_InfoController_register;

		// ---- UserProject/Script/StopController.h ----
		struct Register_StopController
		{
			Register_StopController()
			{
				PayloadRegistry::Register(String("StopController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					StopController& obj = *static_cast<StopController*>(ptr);
					{
						auto& arr = obj.linkActorIDs_;
						FieldInfo header;
						header.name_ = String("連動アクター");
						header.offset_ = 0;
						header.type_ = AttributeType::Int;
						header.assetType_ = PayloadType::Actor;
						header.array_.size_ = arr.size();
						header.array_.add_ = [&obj]() { obj.linkActorIDs_.push_back({}); };
						header.array_.remove_ = [&obj](Size idx) { if (idx < obj.linkActorIDs_.size()) obj.linkActorIDs_.erase(obj.linkActorIDs_.begin() + idx); };
						header.array_.lastPtr_ = [&obj]() -> void* { return &obj.linkActorIDs_.back(); };
						outInfo.push_back(std::move(header));
						for (Size i = 0; i < arr.size(); ++i)
						{
							outInfo.push_back({ String("[" + std::to_string(i) + "]"), 0, AttributeType::Int, PayloadType::Actor, &arr[i] });
						}
					}
				});
			}
		};
		static Register_StopController global_StopController_register;

		// ---- UserProject/Script/SynchroMarkerController.h ----
		struct Register_SynchroMarkerController
		{
			Register_SynchroMarkerController()
			{
				PayloadRegistry::Register(String("SynchroMarkerController"), [](void* ptr, DynamicArray<FieldInfo>& outInfo) {
					SynchroMarkerController& obj = *static_cast<SynchroMarkerController*>(ptr);
					outInfo.push_back({ String("追従アクター"), static_cast<Size>(reinterpret_cast<const Byte*>(&obj.followActorID) - reinterpret_cast<const Byte*>(&obj)), AttributeType::Int, PayloadType::Actor });
				});
			}
		};
		static Register_SynchroMarkerController global_SynchroMarkerController_register;

	}
}