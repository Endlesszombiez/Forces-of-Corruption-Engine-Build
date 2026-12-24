#include "game/foundation/byte_calculation.hpp"
#include "game/render/radar_database.hpp"
#include "game/modes/manager.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/behaviors/simple_g/gravity_control_field_behavior.hpp"

#include <windows.h>

#include <string>

#include "game/core/debug.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"

namespace {
// The member-list release shared by Initialize_Object and Clear_Field_Members
// (record+0x38 buffer, count at +0x40, flags at +0x44 whose top bit says the
// buffer came from GetProcessHeap rather than operator new).
void Free_Member_List(std::uint8_t* record) {
    void* buffer = *reinterpret_cast<void**>(record + 0x38);
    if (buffer == nullptr) return;
    auto* flags = reinterpret_cast<std::uint32_t*>(record + 0x44);
    if ((*flags & 0x80000000u) == 0) {
        reimpl::call<void>(0x140769c94, buffer);  // operator delete
    } else {
        HeapFree(GetProcessHeap(), 0, buffer);
    }
    *flags &= 0x80000000u;
    *reinterpret_cast<void**>(record + 0x38) = nullptr;
    *reinterpret_cast<std::uint32_t*>(record + 0x40) = 0;
}
}  // namespace

GravityControlFieldBehaviorClass::GravityControlFieldBehaviorClass() = default;

GravityControlFieldBehaviorClass::~GravityControlFieldBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14061bcf0, GravityControlFieldBehaviorClass);

void* GravityControlFieldBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14061beb0, GravityControlFieldBehaviorClass, Get_Behavior_Interface);

void GravityControlFieldBehaviorClass::Initialize_Object(GameObjectClass* object) {
    gameobject::Create_Special_Weapon_Data(object);
    // The record at object+0x158 holds a buffer at +0x38 with its count at
    // +0x40. The flags word at +0x44 keeps only its top bit, which says the
    // buffer came from GetProcessHeap rather than operator new.
    auto* record = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(object) + 0x158);
    Free_Member_List(record);
}
REIMPL_METHOD(0x14061bd50, GravityControlFieldBehaviorClass, Initialize_Object);

const char* GravityControlFieldBehaviorClass::Get_Name() {
    return "GravityControlFieldBehaviorClass";
}
REIMPL_METHOD(0x14061bea0, GravityControlFieldBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_GravityControlField_Behavior() {
    return new GravityControlFieldBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14061bdc0, behaviors::Create_GravityControlField_Behavior);

// 0x14061be10. The owner's gravity field record (+0x158) holds a list of
// members (elements at +0x38, count at +0x40). When `sender` is in the list,
// it is logged (the message is a no-op in retail) and removed from the
// DynamicVector at +0x30 by 0x1400474a0 (not recovered). A miss does nothing.
void GravityControlFieldBehaviorClass::On_Signal_40(GameObjectClass* owner, void* sender) {
    auto* record = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(owner) + 0x158);
    const std::int32_t count = *reinterpret_cast<std::int32_t*>(record + 0x40);
    if (count <= 0) return;
    auto** elements = *reinterpret_cast<void***>(record + 0x38);
    if (elements == nullptr) return;
    bool found = false;
    for (std::int32_t i = 0; i < count; ++i) {
        if (elements[i] == sender) {
            found = true;
            break;
        }
    }
    if (!found) return;
    // The sender's name: the std::string at sender->+0x298 record +0xf8.
    auto* sender_data = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(sender) + 0x298);
    auto* name = reinterpret_cast<std::string*>(sender_data + 0xf8);
    Debug_Printf("GravityControlFieldBehaviorClass: Removing destroyed %s from the gravity control field list.\n",
                 name->c_str());
    void* removed = sender;
    leaf::Remove_First_Vector_Pointer_BV(record + 0x30, &removed);
}
REIMPL_METHOD(0x14061be10, GravityControlFieldBehaviorClass, On_Signal_40);

// 0x14061c700. The base update runs first. Only while the global object's
// (0x140b15418) virtual slot 28 returns 1 does anything happen: the lookup
// from slot 68 for the object's +0x58 id must exist and the object needs a
// gravity record at +0x158. Its state comes from 0x140527520 (a functor test);
// when that is false and the record's count at +0x40 is positive,
// Clear_Field_Members (0x14061c590) runs, and when it is true 0x14061bec0 (not
// recovered) runs. A state change (against the record byte at +0x48) selects a
// sound from the table at 0x140294a40's +0x68 (+0x24b8 when active, else
// +0x24c8) and plays it through 0x1402d5290 (not recovered). When active,
// the message "Interdict_Activated" goes to 0x140355ca0 (not recovered) with
// the owner; when inactive and the owner's +0x200 record has a non-null +0x10,
// 0x140358630 (not recovered) runs. The new state is stored at +0x48.
std::uint32_t GravityControlFieldBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    void* global = *engine::modes::Manager_Field<void*,0x38>();
    void** global_vtable = *reinterpret_cast<void***>(global);
    const auto mode = reinterpret_cast<std::int32_t (*)(void*)>(global_vtable[28])(global);
    if (mode != 1) return kUpdateResult;

    auto* object_bytes = reinterpret_cast<std::uint8_t*>(object);
    void* lookup = reinterpret_cast<void* (*)(void*, std::int32_t)>(global_vtable[68])(
        global, *reinterpret_cast<std::int32_t*>(object_bytes + 0x58));
    auto* field = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x158);
    if (lookup == nullptr || field == nullptr) return kUpdateResult;

    const bool active = engine::calculation::Player_Eligibility(lookup);
    if (!active) {
        if (*reinterpret_cast<std::int32_t*>(field + 0x40) > 0) {
            Clear_Field_Members();
        }
    } else {
        leaf::Update_Special_Weapon_Aura_ZW(this);
    }

    if (*(field + 0x48) != static_cast<std::uint8_t>(active)) {
        auto* singleton = static_cast<std::uint8_t*>(leaf::Current_Pointer(::players::Primary_Field<void>()));
        auto* table = *reinterpret_cast<std::uint8_t**>(singleton + 0x68);
        void* sound = active ? *reinterpret_cast<void**>(table + 0x24b8)
                             : *reinterpret_cast<void**>(table + 0x24c8);
        if (sound != nullptr) {
            leaf::Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), sound, 0.0f,
                               std::uint64_t{0}, std::int32_t{0});
        }
        auto* owner_bytes = reinterpret_cast<std::uint8_t*>(Owner);
        if (active) {
            std::string message = "Interdict_Activated";
            leaf::Register_Named_Object_Effect_BT(engine::graphics::Radar_Field<void,0x0>(), &message, Owner);
        } else {
            auto* record = *reinterpret_cast<std::uint8_t**>(owner_bytes + 0x200);
            if (record != nullptr && *reinterpret_cast<void**>(record + 0x10) != nullptr) {
                leaf::Remove_Radar_Entry_OE(engine::graphics::Radar_Field<void,0x0>(),
                                            *reinterpret_cast<void**>(record + 0x10));
            }
        }
    }
    *(field + 0x48) = static_cast<std::uint8_t>(active);
    return kUpdateResult;
}
REIMPL_METHOD(0x14061c700, GravityControlFieldBehaviorClass, Update);

// 0x14061c590. Walks the member list at record+0x38 (count at +0x40, re-read on
// every pass). Per member: bit 0x40 of its byte at +0x3a1 is cleared; when its
// +0xf0 pointer is set, 0x1404ad4c0 fills a local object (not recovered; the
// 0x20 bytes of stack space are all the original gives it) that 0x1405efc90
// consumes together with the +0x138 target + 0xa0, then 0x1404ad530 releases
// it. The dword at +0x19c is then set to 0x3fffff, after 0x1402aca60 and
// 0x140391310 when it was different. The signal generator then unregisters
// this behavior's listener (this+0x18) from the member's +0x38. A count of
// zero returns before the list free; a negative count still frees it.
void GravityControlFieldBehaviorClass::Clear_Field_Members() {
    auto* record = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(Owner) + 0x158);
    const std::int32_t initial_count = *reinterpret_cast<std::int32_t*>(record + 0x40);
    if (initial_count == 0) return;
    if (initial_count > 0) {
        for (std::int32_t i = 0; i < *reinterpret_cast<std::int32_t*>(record + 0x40); ++i) {
            auto** elements = *reinterpret_cast<void***>(record + 0x38);
            auto* element = reinterpret_cast<std::uint8_t*>(elements[i]);
            if (element == nullptr) continue;
            element[0x3a1] &= 0xbf;
            auto* member = *reinterpret_cast<std::uint8_t**>(element + 0xf0);
            if (member == nullptr) continue;
            alignas(16) std::uint8_t local[0x20];
            void* result = static_cast<void*>(leaf::Key_Init_From_Source(local, Owner, reinterpret_cast<std::uint64_t>(this), 0));
            auto* target = *reinterpret_cast<std::uint8_t**>(member + 0x138) + 0xa0;
            leaf::Erase_Matching_Key_Records_TX(target, result);
            leaf::Clear_Object_Key_Record(local);
            if (*reinterpret_cast<std::uint32_t*>(member + 0x19c) != 0x3fffff) {
                // The lookup takes the member's id (edx in the original) and the
                // registry at game+0x18.
                auto* global = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
                void* found = collision::Find_Object_By_Id(
                    *reinterpret_cast<void**>(global + 0x18),
                    *reinterpret_cast<std::uint32_t*>(member + 0x19c));
                if (found != nullptr) {
                    leaf::Destroy_Object_ZI(found, true);
                }
                *reinterpret_cast<std::uint32_t*>(member + 0x19c) = 0x3fffff;
            }
            void* manager = statics::Signal_Generator();
            leaf::Find_Dword_Key_Or_Return_Self_JZ_Call(manager, element + 0x38,
                               reinterpret_cast<std::uint8_t*>(this) + 0x18, std::uint64_t{0x28});
        }
    }
    Free_Member_List(record);
}
REIMPL_METHOD(0x14061c590, GravityControlFieldBehaviorClass, Clear_Field_Members);

