// Leaf group er: table, slot and flag routines. Original names are unknown for
// all of them; the names describe what each routine does.

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_er/leaf_api_er.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"

namespace leaf_er {
namespace {

// One 0x188-byte element of the owner's table. Its first qword is an object pointer.
struct TableSlot {
    void* Object_00;
    std::uint8_t Unknown08[0x180];
};
static_assert(sizeof(TableSlot) == 0x188);

// Owner of the slot table at +0xde0 (count at +0xde8, index at +0xdf8), plus a
// record at +0x21a0 and a flag byte at +0x2a33.
struct TableOwner {
    std::uint8_t Unknown00[0xde0];
    TableSlot* Slots_DE0;
    std::int32_t Count_DE8;
    std::uint8_t Unknown_DEC[0xdf8 - 0xdec];
    std::int32_t Index_DF8;
    std::uint8_t Unknown_DFC[0x21a0 - 0xdfc];
    void* Record_21A0;
    std::uint8_t Unknown_21A8[0x2a33 - 0x21a8];
    std::uint8_t Flag_2A33;
};
static_assert(offsetof(TableOwner, Slots_DE0) == 0xde0);
static_assert(offsetof(TableOwner, Count_DE8) == 0xde8);
static_assert(offsetof(TableOwner, Index_DF8) == 0xdf8);
static_assert(offsetof(TableOwner, Record_21A0) == 0x21a0);
static_assert(offsetof(TableOwner, Flag_2A33) == 0x2a33);

// The record at +0x21a0 of the table owner; its kind is the int at +0xa8.
struct KindRecord {
    std::uint8_t Unknown00[0xa8];
    std::int32_t Kind_A8;
};
static_assert(offsetof(KindRecord, Kind_A8) == 0xa8);

// An object whose id is the dword at +0x4 (the id header of 0x1403956c0's result).
struct IdHeader {
    std::uint8_t Unknown00[4];
    std::int32_t Id_04;
};
static_assert(offsetof(IdHeader, Id_04) == 4);

// ---- 0x1403ca430 -----------------------------------------------------------
// Original name unknown. For ids 0x3f to 0x42 it takes the object from
// leaf_c::Global_Table72_Value and calls its slot 58 (vtable +0x1d0) with the
// flag 1. Then it clears the int at +0x21c4 of the owner.
struct CounterOwner {
    std::uint8_t Unknown00[0x21c4];
    std::int32_t Int_21C4;
};
static_assert(offsetof(CounterOwner, Int_21C4) == 0x21c4);

void Set_Flag_On_Objects_63_To_66(void* owner_void) {
    for (std::int32_t id = 0x3f; id < 0x43; ++id) {
        void* object = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
        void** vtable = *static_cast<void***>(object);
        reinterpret_cast<void (*)(void*, std::uint8_t)>(vtable[58])(object, std::uint8_t{1});
    }
    static_cast<CounterOwner*>(owner_void)->Int_21C4 = 0;
}

// ---- 0x1403ce7c0 -----------------------------------------------------------
// Original name unknown. Tests whether the point (second argument) lies inside
// the box centred at the third argument whose full size is the fourth argument
// scaled by the float on the stack. A zero width or height gives false. The
// comparisons are written as "not greater than" so that a NaN passes, as the
// original's unordered branches do. The first argument is unused.
bool Point_Inside_Scaled_Box(void*, const float* point, const float* center,
                             const float* size, float scale) {
    if (size[0] == 0.0f || size[1] == 0.0f) {
        return false;
    }
    const float half_width = (size[0] / 2.0f) * scale;
    const float half_height = (size[1] / 2.0f) * scale;
    const float low_x = center[0] - half_width;
    if (low_x > point[0]) {
        return false;
    }
    if (point[0] > half_width + center[0]) {
        return false;
    }
    const float low_y = center[1] - half_height;
    if (low_y > point[1]) {
        return false;
    }
    if (point[1] > half_height + center[1]) {
        return false;
    }
    return true;
}

// ---- 0x1403ce910 -----------------------------------------------------------
// Original name unknown. False when the table slot at the index at +0xdf8 has no
// object. Otherwise compares the int at +0x4 of 0x1403956c0's result for that
// object with leaf::Current_Pointer_Field_4C of the global list at 0x140a16fd0.
bool Slot_Object_Matches_Current_Field(void* owner_void) {
    auto* owner = static_cast<TableOwner*>(owner_void);
    void* object = owner->Slots_DE0[owner->Index_DF8].Object_00;
    if (object == nullptr) {
        return false;
    }
    const std::int32_t current = leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>());
    auto* header = static_cast<IdHeader*>(static_cast<void*>(leaf::Get_Cached_Owner_Value_KR(object)));
    return header->Id_04 == current;
}

// ---- 0x1403cecb0 -----------------------------------------------------------
// Original name unknown. Calls 0x1403dd680 with the owner, then if the pointer at
// +0x2248 + index * 8 is set, calls its slot 1 (vtable +0x8) with no arguments and
// clears that pointer. The original reads rdx after the call to 0x1403dd680, which
// this version does not reproduce; the slot 1 call takes only the object.
void Release_Slot_Pointer(void* owner_void, std::int32_t index) {
    leaf::Remove_Pending_Selection_OZ(owner_void);
    void** slots = reinterpret_cast<void**>(static_cast<std::uint8_t*>(owner_void) + 0x2248);
    void* object = slots[index];
    if (object != nullptr) {
        void** vtable = *static_cast<void***>(object);
        reinterpret_cast<void (*)(void*)>(vtable[1])(object);
        slots[index] = nullptr;
    }
}

// ---- 0x1403cecf0 -----------------------------------------------------------
// Original name unknown. Owns an object at +0xfa8 with a flag byte at +0xfa0 and a
// helper object at +0xfc8. When the object is set and the flag is set, the
// helper's slot 6 (vtable +0x30) is called, leaf::Set_Flag_Pair gets the object
// with flag 1, and the flag is cleared. Then, when the object is still set, its
// slot 1 (vtable +0x8) is called and the pointer is cleared.
struct PairOwner {
    std::uint8_t Unknown00[0xfa0];
    std::uint8_t Flag_FA0;
    std::uint8_t Unknown_FA1[0xfa8 - 0xfa1];
    void* Object_FA8;
    std::uint8_t Unknown_FB0[0xfc8 - 0xfb0];
    void* Helper_FC8;
};
static_assert(offsetof(PairOwner, Flag_FA0) == 0xfa0);
static_assert(offsetof(PairOwner, Object_FA8) == 0xfa8);
static_assert(offsetof(PairOwner, Helper_FC8) == 0xfc8);

void Release_Owned_Pair(void* owner_void) {
    auto* owner = static_cast<PairOwner*>(owner_void);
    void* object = owner->Object_FA8;
    if (object == nullptr) {
        return;
    }
    if (owner->Flag_FA0 != 0) {
        void* helper = owner->Helper_FC8;
        void** helper_vtable = *static_cast<void***>(helper);
        // 1403cec f6 loads RDX=model; no intervening write before call 1403ced1b.
        reinterpret_cast<void (*)(void*,void*)>(helper_vtable[6])(helper,object);
        leaf::Set_Flag_Pair(owner->Object_FA8, 1);
        object = owner->Object_FA8;
        owner->Flag_FA0 = 0;
    }
    if (object != nullptr) {
        void** vtable = *static_cast<void***>(object);
        reinterpret_cast<void (*)(void*)>(vtable[1])(object);
        owner->Object_FA8 = nullptr;
    }
}

// ---- 0x1403d1fd0 -----------------------------------------------------------
// Original name unknown. When the record at +0x21a0 is set and its kind (int at
// +0xa8) is 0x206, takes the index from leaf_c::Root_Slot of that record (index
// 0, sign-extended from 32 bits) and returns the object of that table slot.
// Otherwise returns null.
void* Get_Current_Element_Object(void* owner_void) {
    auto* owner = static_cast<TableOwner*>(owner_void);
    void* record = owner->Record_21A0;
    if (record == nullptr || static_cast<KindRecord*>(record)->Kind_A8 != 0x206) {
        return nullptr;
    }
    const auto index = static_cast<std::int32_t>(
        leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(record), 0));
    return owner->Slots_DE0[index].Object_00;
}

}  // namespace
void Release_Slot_Pointer_Entry(void* owner,std::int32_t index){Release_Slot_Pointer(owner,index);}
void Release_Owned_Pair_Entry(void* owner){Release_Owned_Pair(owner);}
}  // namespace leaf_er

namespace leaf {

// ---- 0x1403cd460 -----------------------------------------------------------
// Original name unknown (leaf_er). Calls 0x1403de570 with the owner, the object of
// table slot `index` and the flag 0. Does nothing when the index is negative, not
// below the count at +0xde8, or when the byte at +0x2a33 is set. The original
// tail-jumps, so its result is the callee's rax. On the no-op path the original
// returns the rax it had on entry, which is not reproduced here: this returns 0.
// Called through reimpl::call from the statics forwarder at 0x140346980.
std::uint64_t Forward_Element_Object_Call(void* owner_void, std::int32_t index) {
    auto* owner = static_cast<leaf_er::TableOwner*>(owner_void);
    if (index < 0 || index >= owner->Count_DE8 || owner->Flag_2A33 != 0) {
        return 0;
    }
    void* object = owner->Slots_DE0[index].Object_00;
    return static_cast<std::uint64_t>(leaf::Select_Campaign_Planet_AAO(owner_void, object, std::uint32_t{0}));
}

}  // namespace leaf

REIMPL_REPLACE(0x1403ca430, leaf_er::Set_Flag_On_Objects_63_To_66);
REIMPL_REPLACE(0x1403ce7c0, leaf_er::Point_Inside_Scaled_Box);
REIMPL_REPLACE(0x1403ce910, leaf_er::Slot_Object_Matches_Current_Field);
REIMPL_REPLACE(0x1403cecb0, leaf_er::Release_Slot_Pointer);
REIMPL_REPLACE(0x1403cecf0, leaf_er::Release_Owned_Pair);
REIMPL_REPLACE(0x1403d1fd0, leaf_er::Get_Current_Element_Object);
REIMPL_REPLACE(0x1403cd460, leaf::Forward_Element_Object_Call);
