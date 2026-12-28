#include "game/lua/script/invasion_status.hpp"
#include "game/lua/script/formation_status.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/lua/script/thread_value.hpp"
// Leaf group if: small original routines with no direct callers (callback
// round, see CALLBACK_ROUND.txt). Original names are unknown for all of them;
// the names describe what each routine does. Routines whose callee contracts
// or vtable targets could not be confirmed are listed in REPORT.txt, not here.

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/behaviors/planet_query.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/behaviors/simple_e/hide_when_fogged_behavior.hpp"
#include "game/behaviors/reveal_runtime.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_if/leaf_api_if.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <new>
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"

namespace {

// ---- 0x140256cd0 ------------------------------------------------------------
// Original name unknown. Clears a vector of 0x40-byte records: each record is
// destroyed with 0x140249cc0 (the hash-map record destructor, looped by
// statics::Destroy_Range), then the end pointer is set back to the begin
// pointer. Returns int 0 (xor eax, eax on both paths).
struct Record40_Vector {
    std::uint8_t Pad_00[0x28];
    std::uint8_t* Begin_28;
    std::uint8_t* End_30;
};
static_assert(offsetof(Record40_Vector, Begin_28) == 0x28);
static_assert(offsetof(Record40_Vector, End_30) == 0x30);

std::uint32_t Clear_Record40_Vector(void* self) {return engine::lua::Reset_Thread_Value(self);}
REIMPL_REPLACE(0x140256cd0, Clear_Record40_Vector);

// ---- 0x1403ffdf0 ------------------------------------------------------------
// Original name unknown. Returns false for a null object or when byte +0x335
// is 0xff. Otherwise the record from 0x1403956c0 (Get_Owner_Record) must hold
// the global id (int32 at 0x140a288fc) at +4 and at +0xc; then, if the object's
// pointer at +0xb8 is set, returns 0x1404b82c0 (Has_Two_Lists_Containing_Key)
// on that pointer with the qword key at 0x140b2ef88.
struct Id_Check_Object {
    std::uint8_t Pad_000[0xb8];
    void* Lookup_B8;
    std::uint8_t Pad_0c0[0x335 - 0xc0];
    std::uint8_t Flag_335;
};
static_assert(offsetof(Id_Check_Object, Lookup_B8) == 0xb8);
static_assert(offsetof(Id_Check_Object, Flag_335) == 0x335);

struct Owner_Record {
    std::uint8_t Pad_00[4];
    std::int32_t Id_4;
    std::uint8_t Pad_08[4];
    std::int32_t Id_c;
};
static_assert(offsetof(Owner_Record, Id_4) == 0x4);
static_assert(offsetof(Owner_Record, Id_c) == 0xc);

bool Id_Matched_Lookup(void* object) {
    if (object == nullptr) {
        return false;
    }
    auto* self = static_cast<Id_Check_Object*>(object);
    if (self->Flag_335 == 0xff) {
        return false;
    }
    const auto* first = static_cast<const Owner_Record*>(static_cast<const void*>(leaf::Get_Cached_Owner_Value_KR(object)));
    if (first->Id_4 != engine::planets::Current_Filter.Owner) {
        return false;
    }
    const auto* second = static_cast<const Owner_Record*>(static_cast<const void*>(leaf::Get_Cached_Owner_Value_KR(object)));
    if (second->Id_c != engine::planets::Current_Filter.Owner || self->Lookup_B8 == nullptr) {
        return false;
    }
    return leaf::Has_Two_Lists_Containing_Key_Entry(self->Lookup_B8, reinterpret_cast<std::uintptr_t>(engine::planets::Current_Filter.Prerequisite));
}
REIMPL_REPLACE(0x1403ffdf0, Id_Matched_Lookup);

// ---- 0x1403478d0 ------------------------------------------------------------
// Original name unknown. Takes two root-slot nodes. Reads the root of the first
// (index 0), its entry 1, and the root of the second (index 0). When the first
// root equals the second root, calls 0x1403cf3c0 with the global at 0x140b27f60,
// the first root and the first entry 1. Returns the second root in every case
// that does not call it (rax still holds the third lookup on that path).
std::uint64_t Compare_Root_Slots_Notify(void* first, void* second) {
    auto* first_node = static_cast<leaf_c::ParentSlotNode*>(first);
    const std::uint64_t root_a = leaf_c::Root_Slot(first_node, 0);
    const std::uint64_t entry_b = leaf_c::Root_Slot(first_node, 1);
    const std::uint64_t root_c = leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(second), 0);
    if (root_a == root_c) {
        return static_cast<std::uint64_t>(leaf::Queue_Special_Ability_SZ(engine::ui::Command_Bar_At<void,0x140b27f60>(), reinterpret_cast<void *>(root_a), reinterpret_cast<void *>(entry_b)));
    }
    return root_c;
}
REIMPL_REPLACE(0x1403478d0, Compare_Root_Slots_Notify);
extern "C" void* Owned_Named_Method_1403478d0() noexcept {return reinterpret_cast<void*>(&Compare_Root_Slots_Notify);}

// ---- 0x140347600 ------------------------------------------------------------
// Original name unknown. Looks at the current pointer returned by
// leaf::Current_Pointer for the global list at 0x140a16fd0. When that object's
// byte +0x3c0 is set, clears bit 0x10 of the byte at +0xc0 and the dwords at
// +0xb4 and +0xac, then tail-calls 0x14047e2c0 with rcx = rdx = 0 and the
// remaining registers unused. Otherwise the global byte at 0x140b2a078 becomes 1
// when it was 0. Recovered 140347600 has no result contract.
struct Gate_Object_347600 {
    std::uint8_t Pad_000[0xac];
    std::uint32_t Dword_ac;
    std::uint8_t Pad_b0[4];
    std::uint32_t Dword_b4;
    std::uint8_t Pad_b8[8];
    std::uint8_t Byte_c0;
};
static_assert(offsetof(Gate_Object_347600, Dword_ac) == 0xac);
static_assert(offsetof(Gate_Object_347600, Dword_b4) == 0xb4);
static_assert(offsetof(Gate_Object_347600, Byte_c0) == 0xc0);

struct Current_Gate_Object {
    std::uint8_t Pad_000[0x3c0];
    std::uint8_t Byte_3c0;
};
static_assert(offsetof(Current_Gate_Object, Byte_3c0) == 0x3c0);

// Only the widget pointer is read by the recovered function.
void Current_Gate_Or_Forward(void* self) {
    void* current = leaf::Current_Pointer(::players::Primary_Field<void>());
    auto* current_object = static_cast<Current_Gate_Object*>(current);
    if (current_object->Byte_3c0 != 0) {
        auto* object = static_cast<Gate_Object_347600*>(self);
        object->Byte_c0 = static_cast<std::uint8_t>(object->Byte_c0 & 0xef);
        object->Dword_b4 = 0;
        object->Dword_ac = 0;
        leaf::Dispatch_Story_Dialog_OY(nullptr,0u);
        return;
    }
    std::uint8_t* flag = engine::ui::Command_Bar_At<std::uint8_t,0x140b2a078>();
    *flag = static_cast<std::uint8_t>(*flag == 0 ? 1 : 0);
}
REIMPL_REPLACE(0x140347600, Current_Gate_Or_Forward);
extern "C" void* Owned_Named_Method_140347600() noexcept {return reinterpret_cast<void*>(&Current_Gate_Or_Forward);}

// ---- 0x140536fa0 ------------------------------------------------------------
// Factory of RevealBehaviorClass (RTTI). Allocates 0x70 bytes, runs the
// BehaviorClass constructor 0x1404c32d0, sets the primary vtable 0x140891538 at
// +0, the secondary vtables 0x140891618 at +8 and 0x140891640 at +0x18, and
// zeroes +0x40 (qword), +0x48 (dword), +0x50, +0x58, +0x60 (qwords) and +0x68
// (word). The allocation failure path returns null without writing anything.
void* Factory_RevealBehaviorClass() {
    behaviors::Prepare_Reveal_Dispatch();
    auto* object = game_stl::Game_New(0x70);
    if (!object) return nullptr;
    try { return behaviors::Construct_Reveal_Behavior(object); }
    catch (...) { game_stl::Game_Delete(object, 0x70); throw; }
}
REIMPL_REPLACE(0x140536fa0, Factory_RevealBehaviorClass);

// ---- 0x14053da00 ------------------------------------------------------------
// Factory of HideWhenFoggedBehaviorClass. The compiler-owned tables and
// existing deleting destructor share the global-new/global-delete lifetime.
void* Factory_HideWhenFoggedBehaviorClass() {
    return ::new HideWhenFoggedBehaviorClass;
}
REIMPL_REPLACE(0x14053da00, Factory_HideWhenFoggedBehaviorClass);

// ---- 0x140512010 ------------------------------------------------------------
// Factory of FormationBlockStatus (RTTI). Takes an int32 value. Allocates 0x60
// bytes, runs the BlockingStatus base constructor 0x1407d8d80, sets vtables
// 0x14087bc88 (+0) and 0x14087bd38 (+0x30), zeroes the qwords at +0x38, +0x40,
// +0x48, +0x50, +0x58 and stores the value at +0x20. When the allocation fails
// the original stores the value through the null result (address 0x20) and
// returns null; reproduced below.
struct Formation_Block_Layout {
    void* Vtable_00;
    std::uint8_t Pad_08[0x18];
    std::int32_t Int_20;
    std::uint8_t Pad_24[0x0c];
    void* Vtable_30;
    std::uint64_t Zero_38;
    std::uint64_t Zero_40;
    std::uint64_t Zero_48;
    std::uint64_t Zero_50;
    std::uint64_t Zero_58;
};
static_assert(offsetof(Formation_Block_Layout, Int_20) == 0x20);
static_assert(offsetof(Formation_Block_Layout, Vtable_30) == 0x30);
static_assert(offsetof(Formation_Block_Layout, Zero_38) == 0x38);
static_assert(offsetof(Formation_Block_Layout, Zero_58) == 0x58);
static_assert(sizeof(Formation_Block_Layout) == 0x60);

void* Factory_FormationBlockStatus(std::int32_t value) {
    auto* object = static_cast<Formation_Block_Layout*>(
        reimpl::call<void*>(0x140769c58, std::uintptr_t{0x60}));
    if (object != nullptr) {
        engine::lua::Construct_Formation_Status(object);
        object->Int_20 = value;
        return object;
    }
    // Allocation failed: the original executes `mov [rax+0x20], edi` with rax = 0.
    *reinterpret_cast<volatile std::int32_t*>(std::uintptr_t{0x20}) = value;
    return nullptr;
}
REIMPL_REPLACE(0x140512010, Factory_FormationBlockStatus);

// ---- 0x1405118d0 ------------------------------------------------------------
void* Factory_InvasionBlockStatus(std::int32_t value) { return engine::lua::New_Invasion_Status(value); }
REIMPL_REPLACE(0x1405118d0, Factory_InvasionBlockStatus);

}  // namespace
