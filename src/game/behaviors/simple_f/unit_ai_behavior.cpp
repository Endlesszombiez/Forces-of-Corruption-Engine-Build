#include "game/behaviors/simple_f/unit_ai_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"

UnitAIBehaviorClass::UnitAIBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

UnitAIBehaviorClass::~UnitAIBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1404f47c0, UnitAIBehaviorClass);

std::uint32_t UnitAIBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Reuse the native AAF implementation, which owns the registered target.
    return static_cast<std::uint32_t>(leaf::Update_Perception_Grid_AAF(this, object, frame));
}

void UnitAIBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // The original tail-jumps to 0x140390140 when the object is not null.
    if (object == nullptr) return;
    gameobject::Create_Unit_AI_Data(object);
}
REIMPL_METHOD(0x1404f52f0, UnitAIBehaviorClass, Initialize_Object);

void* UnitAIBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404f5940, UnitAIBehaviorClass, Get_Behavior_Interface);

const char* UnitAIBehaviorClass::Get_Name() {
    return "UnitAIBehaviorClass";
}
REIMPL_METHOD(0x1404f57c0, UnitAIBehaviorClass, Get_Name);

void UnitAIBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Folded jmp to BehaviorClass::Attach_To_Object (0x1404c2f90); not registered.
    BehaviorClass::Attach_To_Object(object);
}

void UnitAIBehaviorClass::On_Signal_40(GameObjectClass* owner, void* sender) {
    // owner->+0x108 is a record whose +0x38 byte is cleared when the owner
    // lookup of this behavior (0x140397a40 with a zero second argument) returns
    // the sender. The record is tested for null first, as in the original.
    auto* owner_bytes = reinterpret_cast<std::uint8_t*>(owner);
    auto* record = *reinterpret_cast<std::uint8_t**>(owner_bytes + 0x108);
    if (record == nullptr) return;
    void* found = static_cast<void*>(leaf::Find_Attached_Target_BQ(Owner, nullptr));
    if (found == sender) record[0x38] = 0;
}
REIMPL_METHOD(0x1404f5350, UnitAIBehaviorClass, On_Signal_40);

namespace behaviors {
BehaviorClass* Create_UnitAI_Behavior() {
    return new UnitAIBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404f5300, behaviors::Create_UnitAI_Behavior);
