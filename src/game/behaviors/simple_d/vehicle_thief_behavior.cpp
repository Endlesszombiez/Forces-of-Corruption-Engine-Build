#include "game/behaviors/simple_d/vehicle_thief_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"

#include <cstdint>

VehicleThiefBehaviorClass::VehicleThiefBehaviorClass() = default;

VehicleThiefBehaviorClass::~VehicleThiefBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14063fa80, VehicleThiefBehaviorClass);

void* VehicleThiefBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14063fd90, VehicleThiefBehaviorClass, Get_Behavior_Interface);

std::uint32_t VehicleThiefBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    // Returns 0x80650001 (bit 31 set) while the owner's pointer at +0x180 is
    // null, else the usual 0x650000.
    if (*reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x180) == nullptr) {
        return 0x80650001;
    }
    return kUpdateResult;
}
REIMPL_METHOD(0x14063fda0, VehicleThiefBehaviorClass, Update);

void VehicleThiefBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // Tail call in the original: forwards a non-null object to 0x1403911f0.
    if (object != nullptr) gameobject::Create_Vehicle_Thief_Data(object);
}
REIMPL_METHOD(0x14063fd20, VehicleThiefBehaviorClass, Initialize_Object);

const char* VehicleThiefBehaviorClass::Get_Name() {
    return "VehicleThiefBehaviorClass";
}
REIMPL_METHOD(0x14063fd80, VehicleThiefBehaviorClass, Get_Name);

void VehicleThiefBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Folded thunk (0x140401da0); registered once in shared_slots.cpp.
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_Vehicle_Thief_Behavior() {
    return new VehicleThiefBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14063fd30, behaviors::Create_Vehicle_Thief_Behavior);
