#include "game/behaviors/simple_d/telekinesis_target_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"

TelekinesisTargetBehaviorClass::TelekinesisTargetBehaviorClass() = default;

TelekinesisTargetBehaviorClass::~TelekinesisTargetBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14063eb40, TelekinesisTargetBehaviorClass);

void* TelekinesisTargetBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14063ef90, TelekinesisTargetBehaviorClass, Get_Behavior_Interface);

std::uint32_t TelekinesisTargetBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Not recovered yet: forwards to the original 0x14063f210. Not registered.
    return static_cast<std::uint32_t>(leaf::Update_Orbit_Entry_AAJ(this, object, frame));
}

void TelekinesisTargetBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // Tail call in the original: forwards a non-null object to 0x140391150.
    if (object != nullptr) gameobject::Create_Telekinesis_Target_Data(object);
}
REIMPL_METHOD(0x14063ee20, TelekinesisTargetBehaviorClass, Initialize_Object);

const char* TelekinesisTargetBehaviorClass::Get_Name() {
    return "TelekinesisTargetBehaviorClass";
}
REIMPL_METHOD(0x14063ef80, TelekinesisTargetBehaviorClass, Get_Name);

void TelekinesisTargetBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Folded thunk (0x140401da0); registered once in shared_slots.cpp.
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_Telekinesis_Target_Behavior() {
    return new TelekinesisTargetBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14063ee30, behaviors::Create_Telekinesis_Target_Behavior);
