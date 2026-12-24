#include "game/foundation/memory.hpp"
#include <new>
#include "game/render/model_hierarchy.hpp"
#include "game/behaviors/simple_g/turret_behavior.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_c/go_c.hpp"

#include <string>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"

TurretBehaviorClass::TurretBehaviorClass() {
    // Keep compiler-owned complete primary/reference/listener tables.
}

TurretBehaviorClass::~TurretBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1406311b0, TurretBehaviorClass);

void* TurretBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140631e90, TurretBehaviorClass, Get_Behavior_Interface);

const char* TurretBehaviorClass::Get_Name() {
    return "TurretBehaviorClass";
}
REIMPL_METHOD(0x140631e80, TurretBehaviorClass, Get_Name);

void TurretBehaviorClass::operator delete(void* p) noexcept {foundation::Deallocate(p);}

namespace behaviors {
BehaviorClass* Create_Turret_Behavior() {
    void* memory=foundation::Allocate(sizeof(TurretBehaviorClass));
    try{return ::new(memory)TurretBehaviorClass;}catch(...){foundation::Deallocate(memory);throw;}
}
}  // namespace behaviors
REIMPL_REPLACE(0x140631d90, behaviors::Create_Turret_Behavior);

namespace {
// Calls the object's Get_Interface (primary vtable slot 2, 0x10 bytes in).
// GameObjectClass is not declared yet, so the virtual call goes through the
// vtable pointer as the original does.
void* Object_Get_Interface(GameObjectClass* object, std::int32_t id) {
    void** vtable = *reinterpret_cast<void***>(object);
    return reinterpret_cast<void* (*)(void*, std::int32_t)>(vtable[2])(object, id);
}
}  // namespace

// 0x140631d00. Runs native tactical combat-data initialization (0x140390fc0) on the object, then fills the
// object's +0xf0 record: +0x88 gets this behavior when empty, +0x78 and +0x80
// get the object's interfaces 9 and 10 when empty.
void TurretBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object == nullptr) return;
    gameobject::Create_Tactical_Combatant_Data(reinterpret_cast<GameObjectClass*>(object));
    auto* record = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(object) + 0xf0);
    if (*reinterpret_cast<void**>(record + 0x88) == nullptr) {
        *reinterpret_cast<void**>(record + 0x88) = this;
    }
    if (*reinterpret_cast<void**>(record + 0x78) == nullptr) {
        *reinterpret_cast<void**>(record + 0x78) = Object_Get_Interface(object, 9);
    }
    if (*reinterpret_cast<void**>(record + 0x80) == nullptr) {
        *reinterpret_cast<void**>(record + 0x80) = Object_Get_Interface(object, 10);
    }
}
REIMPL_METHOD(0x140631d00, TurretBehaviorClass, Initialize_Object);

namespace {
// Shared tail of the turret's Attach and Reattach (0x140631ea0 / 0x140632120).
// `behavior_owner` is the behavior's owner. Its +0x2a0 link must have a world
// (0x1402648b0). Two names are looked up in that world with 0x14012d2a0: the
// data strings at +0x560 and +0x540 of the owner's +0x298 record (std::string
// objects). The second id (+0x540) is stored at the object's +0xf0 record +0x40
// and registered with 0x14012d430 (not recovered); the first id, when not
// negative, goes to +0x44 and is registered the same way. Nothing happens for
// a negative second id or a missing record.
void Register_Turret_Entries(GameObjectClass* behavior_owner, GameObjectClass* object) {
    auto* owner = reinterpret_cast<std::uint8_t*>(behavior_owner);
    auto* link = *reinterpret_cast<std::uint8_t**>(owner + 0x2a0);
    if (link == nullptr || game::Get_Hierarchy_Model( link) == nullptr) return;

    auto* data = *reinterpret_cast<std::uint8_t**>(owner + 0x298);
    const char* first_name = reinterpret_cast<std::string*>(data + 0x560)->c_str();
    const std::int32_t first_id = static_cast<std::int32_t>(leaf::Find_Owner_String_Index_RW(game::Get_Hierarchy_Model( link), first_name));

    const char* second_name = reinterpret_cast<std::string*>(data + 0x540)->c_str();
    const std::int32_t second_id = static_cast<std::int32_t>(leaf::Find_Owner_String_Index_RW(game::Get_Hierarchy_Model( link), second_name));
    if (second_id < 0) return;
    auto* record = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(object) + 0xf0);
    if (record == nullptr) return;

    *reinterpret_cast<std::int32_t*>(record + 0x40) = second_id;
    leaf::Set_Bit1_Of_Byte_At(game::Get_Hierarchy_Model( link), second_id, true);
    if (first_id >= 0) {
        *reinterpret_cast<std::int32_t*>(record + 0x44) = first_id;
        leaf::Set_Bit1_Of_Byte_At(game::Get_Hierarchy_Model( link), first_id, true);
    }
}
}  // namespace

// 0x140631ea0.
void TurretBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    Register_Turret_Entries(Owner, object);
}
REIMPL_METHOD(0x140631ea0, TurretBehaviorClass, Attach_To_Object);

// 0x140632120. Stores this behavior at the object's +0xf0 record +0x88 first
// (no null check, as in the original), then the same registration as Attach.
void TurretBehaviorClass::Reattach_To_Object(GameObjectClass* object) {
    BehaviorClass::Reattach_To_Object(object);
    *reinterpret_cast<void**>(
        *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(object) + 0xf0) + 0x88) = this;
    Register_Turret_Entries(Owner, object);
}
REIMPL_METHOD(0x140632120, TurretBehaviorClass, Reattach_To_Object);
