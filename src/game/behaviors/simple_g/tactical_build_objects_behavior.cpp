#include <array>
#include <algorithm>
#include <new>
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "game/behaviors/simple_g/tactical_build_objects_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"

namespace {
void Install_Tactical_Build_Primary(TacticalBuildObjectsBehaviorClass* self){
    // Slots13/20 consume RDX, unlike the base's no-argument placeholders.
    // Preserve all other derived entries and compiler-owned secondary tables.
    static const std::array<void*,26> table=[self]{
        std::array<void*,26> slots{};
        std::copy_n(*reinterpret_cast<void***>(self),slots.size(),slots.data());
        slots[13]=reinterpret_cast<void*>(&leaf::Update_Persisted_Object_AAE);
        slots[20]=reinterpret_cast<void*>(&leaf::TacticalBuildObjectsBehaviorClass_Can_Build);
        return slots;
    }();
    *reinterpret_cast<void***>(self)=const_cast<void**>(table.data());
}
}
TacticalBuildObjectsBehaviorClass::TacticalBuildObjectsBehaviorClass() {
    Install_Tactical_Build_Primary(this);
}

TacticalBuildObjectsBehaviorClass::~TacticalBuildObjectsBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14042d850, TacticalBuildObjectsBehaviorClass);

void* TacticalBuildObjectsBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14042e3f0, TacticalBuildObjectsBehaviorClass, Get_Behavior_Interface);

void TacticalBuildObjectsBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object == nullptr) return;
    gameobject::Create_Tactical_Build_Objects_Data(object);
    // The owner's +0x150 record: the pointers at +0x08 and +0x10 are cleared
    // when the record exists.
    auto* record = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(object) + 0x150);
    if (record != nullptr) {
        *reinterpret_cast<void**>(record + 0x08) = nullptr;
        *reinterpret_cast<void**>(record + 0x10) = nullptr;
    }
}
REIMPL_METHOD(0x14042db20, TacticalBuildObjectsBehaviorClass, Initialize_Object);

void TacticalBuildObjectsBehaviorClass::On_Signal_40(GameObjectClass* owner, void* sender) {
    // Clears the owner's +0x150 record pointers that equal `sender`. No null
    // check on the record, as in the original.
    auto* record = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(owner) + 0x150);
    if (*reinterpret_cast<void**>(record + 0x08) == sender) {
        *reinterpret_cast<void**>(record + 0x08) = nullptr;
    }
    if (*reinterpret_cast<void**>(record + 0x10) == sender) {
        *reinterpret_cast<void**>(record + 0x10) = nullptr;
    }
}
REIMPL_METHOD(0x14042dbb0, TacticalBuildObjectsBehaviorClass, On_Signal_40);

const char* TacticalBuildObjectsBehaviorClass::Get_Name() {
    return "TacticalBuildObjectsBehaviorClass";
}
REIMPL_METHOD(0x14042e200, TacticalBuildObjectsBehaviorClass, Get_Name);

void TacticalBuildObjectsBehaviorClass::operator delete(void* p) noexcept {foundation::Deallocate(p);}

namespace behaviors {
BehaviorClass* Create_TacticalBuildObjects_Behavior() {
    void* memory=foundation::Allocate(sizeof(TacticalBuildObjectsBehaviorClass));
    try{return ::new(memory)TacticalBuildObjectsBehaviorClass;}catch(...){foundation::Deallocate(memory);throw;}
}
}  // namespace behaviors
REIMPL_REPLACE(0x14042db60, behaviors::Create_TacticalBuildObjects_Behavior);
