#include "game/behaviors/simple_c/barrage_area_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"

BarrageAreaBehaviorClass::BarrageAreaBehaviorClass() {
    // Retain compiler-owned primary/refcount/listener tables.
}

BarrageAreaBehaviorClass::~BarrageAreaBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140591ef0, BarrageAreaBehaviorClass);

void* BarrageAreaBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140591fd0, BarrageAreaBehaviorClass, Get_Behavior_Interface);

namespace {
// Byte-offset access to the owner, whose type is not recovered yet.
template <class T>
T& owner_field(GameObjectClass* owner, std::uintptr_t offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uint8_t*>(owner) + offset);
}

// Out-parameter of 0x14038a350: a zeroed pointer followed by an int.
struct ActivationTarget {
    std::uintptr_t Object;
    std::int32_t Value;
};
}  // namespace

std::uint32_t BarrageAreaBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Acts only when the counter is not positive (the original's 0x1404c36f0
    // is "Counter > 0") and the owner's field at +0xf0 is set.
    if (Counter <= 0 && owner_field<std::uintptr_t>(Owner, 0xf0) != 0) {
        BehaviorClass::Update(object, frame);
        if (static_cast<void*>(leaf::Scan_Records_From_Index_Entry(Owner, 5)) == nullptr) {
            // The owner has no barrage ability (unit ability 5): warning popup.
            leaf::Log_Warn_Message_Popup("Object is trying to activate BarrageArea behavior but does not have Barrage unit ability!");
        } else if (owner_field<std::uintptr_t>(Owner, 0x178) != 0) {
            if (reinterpret_cast<IRootClass*>(object)->Get_Interface(1) == nullptr) {
                ActivationTarget target{};
                leaf::Perform_Ability_ZH(Owner, 5, 0, &target, -1, 0x3fffff);
            }
        }
    }
    return kUpdateResult;
}
REIMPL_METHOD(0x140591fe0, BarrageAreaBehaviorClass, Update);

void BarrageAreaBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object != nullptr) gameobject::Create_Barrage_Area_Data(object);
}
REIMPL_METHOD(0x140591f50, BarrageAreaBehaviorClass, Initialize_Object);

const char* BarrageAreaBehaviorClass::Get_Name() {
    return "BarrageAreaBehaviorClass";
}
REIMPL_METHOD(0x140591fc0, BarrageAreaBehaviorClass, Get_Name);

void BarrageAreaBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Folded with two other behaviors at 0x14058f870 (not registered): the
    // base attach, then one BehaviorClass::Count_Up.
    BehaviorClass::Attach_To_Object(object);
    BehaviorClass::Count_Up();
}

namespace behaviors {
BehaviorClass* Create_BarrageArea_Behavior() {
    auto* behavior = new BarrageAreaBehaviorClass();
    // The original bumps the counter once (BehaviorClass::Count_Up) before returning.
    behavior->BehaviorClass::Count_Up();
    return behavior;
}
}  // namespace behaviors
REIMPL_REPLACE(0x140591f60, behaviors::Create_BarrageArea_Behavior);
