#include "game/foundation/memory.hpp"
#include <new>
#include "game/behaviors/simple_d/invulnerable_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"

#include <string>

#include "game/core/debug.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"

InvulnerableBehaviorClass::InvulnerableBehaviorClass() {
    // Keep compiler-owned primary, reference and listener tables.
}

InvulnerableBehaviorClass::~InvulnerableBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140630d00, InvulnerableBehaviorClass);

void* InvulnerableBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140630e20, InvulnerableBehaviorClass, Get_Behavior_Interface);

std::uint32_t InvulnerableBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    auto* object_bytes = reinterpret_cast<std::uint8_t*>(object);
    // The owner's timer record at +0x1f8; the remaining count is the int at +8.
    auto* timer = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x1f8);
    auto* remaining = reinterpret_cast<std::int32_t*>(timer + 0x8);
    if (*remaining <= 0) return kUpdateResult;
    // The count drops by the update period and is clamped at zero. Expiry runs
    // both when the count reaches zero exactly and when it is clamped.
    const std::int32_t left = *remaining - Get_Update_Period();
    if (left < 0) {
        *remaining = 0;
    } else {
        *remaining = left;
        if (left != 0) return kUpdateResult;
    }
    // Expired. The message uses the owner's name string at +0x298 -> +0xf8;
    // Debug_Printf is empty in retail, so only the call is kept.
    auto* owner_bytes = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x298);
    const auto* name = reinterpret_cast<const std::string*>(owner_bytes + 0xf8);
    Debug_Printf("%s: No longer invulnerable - removing behavior \n", name->c_str());
    leaf::Remove_Object_Attachment_TC(object, this);
    return kUpdateResult;
}
REIMPL_METHOD(0x140630e30, InvulnerableBehaviorClass, Update);

void InvulnerableBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // Tail call in the original: forwards a non-null object to 0x1403909d0.
    if (object != nullptr) gameobject::Create_Invulnerable_Data(object);
}
REIMPL_METHOD(0x140630db0, InvulnerableBehaviorClass, Initialize_Object);

const char* InvulnerableBehaviorClass::Get_Name() {
    return "InvulnerableBehaviorClass";
}
REIMPL_METHOD(0x140630e10, InvulnerableBehaviorClass, Get_Name);

void InvulnerableBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Folded thunk (0x140401da0); registered once in shared_slots.cpp.
    BehaviorClass::Attach_To_Object(object);
}

void InvulnerableBehaviorClass::operator delete(void* p) noexcept {foundation::Deallocate(p);}

namespace behaviors {
BehaviorClass* Create_Invulnerable_Behavior() {
    void* memory=foundation::Allocate(sizeof(InvulnerableBehaviorClass));
    try{return ::new(memory)InvulnerableBehaviorClass;}catch(...){foundation::Deallocate(memory);throw;}
}
}  // namespace behaviors
REIMPL_REPLACE(0x140630dc0, behaviors::Create_Invulnerable_Behavior);
