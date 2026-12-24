#include "game/leaf/leaf_ez/leaf_api_ez.hpp"
// Leaf group ez: table lookups, pointer lists and object-list visitors. Original
// names are unknown for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"

namespace leaf_ez {
namespace {

// ---- 0x140371b20 -----------------------------------------------------------
// Original name unknown. Returns a std::string through its hidden buffer (rdx,
// also returned in rax). When the owner's count at +0x19e0 is zero it prints a
// warning naming the string at +0xf8 (Debug_Printf is empty in retail) and
// returns an empty string. Otherwise it copy-constructs element min(index,
// count - 1) of the 0x20-byte string array at +0x19d8.

// The game's std::string (MSVC layout): inline characters or a heap pointer at
// +0, size at +0x10, capacity at +0x18 (inline when the capacity is below 16).
struct GameStringRaw {
    void* Data_00;
    std::uint8_t Unknown08[8];
    std::uint64_t Size_10;
    std::uint64_t Capacity_18;
};
static_assert(sizeof(GameStringRaw) == 0x20);

const char* C_Str_Of(const GameStringRaw* text) {
    if (text->Capacity_18 < 0x10) {
        return reinterpret_cast<const char*>(text);
    }
    return static_cast<const char*>(text->Data_00);
}

struct SpawnTextOwner {
    std::uint8_t Unknown00[0xf8];
    GameStringRaw Name_F8;
    std::uint8_t Unknown118[0x19d8 - 0x118];
    GameStringRaw* Texts_19D8;
    std::int32_t Count_19E0;
};
static_assert(offsetof(SpawnTextOwner, Name_F8) == 0xf8);
static_assert(offsetof(SpawnTextOwner, Texts_19D8) == 0x19d8);
static_assert(offsetof(SpawnTextOwner, Count_19E0) == 0x19e0);

void* Friendly_Spawn_Text_Copy(void* owner_void, void* out_void, std::int32_t index) {
    auto* owner = static_cast<SpawnTextOwner*>(owner_void);
    auto* out = static_cast<GameStringRaw*>(out_void);
    if (owner->Count_19E0 == 0) {
        leaf::Debug_Printf_RZ("WARNING!  %s does not have friendly spawn text defined! (This may be intentional)\012", C_Str_Of(&owner->Name_F8));
        out->Data_00 = nullptr;
        out->Size_10 = 0;
        out->Capacity_18 = 0xf;
        return out_void;
    }
    // Index at or past the count is clamped to the last element; a negative
    // index is not checked and is copied from as is, as the original does.
    std::int32_t element = index;
    if (owner->Count_19E0 <= index) {
        element = owner->Count_19E0 - 1;
    }
    leaf::Copy_String_Construct(out_void, &owner->Texts_19D8[element]);
    return out_void;
}

// ---- 0x1403722f0 -----------------------------------------------------------
// Original name unknown. Returns the second qword of entry `index` of the
// 16-byte pair table at +0x2100 (count at +0x2108), or 0 when the index is out
// of range.
struct PairEntry16 {
    std::uint64_t First_00;
    std::uint64_t Second_08;
};
static_assert(sizeof(PairEntry16) == 0x10);

struct PairTableOwner {
    std::uint8_t Unknown00[0x2100];
    PairEntry16* Entries_2100;
    std::int32_t Count_2108;
};
static_assert(offsetof(PairTableOwner, Entries_2100) == 0x2100);
static_assert(offsetof(PairTableOwner, Count_2108) == 0x2108);

std::uint64_t Get_Pair_Second_Or_Zero(void* owner_void, std::int32_t index) {
    auto* owner = static_cast<PairTableOwner*>(owner_void);
    if (index < 0 || index >= owner->Count_2108) {
        return 0;
    }
    return owner->Entries_2100[index].Second_08;
}

// ---- 0x1403726f0 -----------------------------------------------------------
// Original name unknown. Sums two int32 values of the owner (+0x928 and
// +0x92c). When the object argument has a sub-object at +0xb8, its two int32
// fields (+0x230 and +0x234) are summed instead. Returned in eax (int32).
struct SubObjectTotals {
    std::uint8_t Unknown00[0x230];
    std::int32_t Part_230;
    std::int32_t Part_234;
};
static_assert(offsetof(SubObjectTotals, Part_234) == 0x234);

struct ObjectWithSub {
    std::uint8_t Unknown00[0xb8];
    SubObjectTotals* Sub_B8;
};
static_assert(offsetof(ObjectWithSub, Sub_B8) == 0xb8);

struct TotalsOwner {
    std::uint8_t Unknown00[0x928];
    std::int32_t Base_928;
    std::int32_t Base_92c;
};
static_assert(offsetof(TotalsOwner, Base_92c) == 0x92c);

std::int32_t Add_Int32(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}

std::int32_t Sum_Owner_Or_Sub_Object_Totals(void* owner_void, void* object_void) {
    auto* owner = static_cast<TotalsOwner*>(owner_void);
    if (object_void != nullptr) {
        SubObjectTotals* sub = static_cast<ObjectWithSub*>(object_void)->Sub_B8;
        if (sub != nullptr) {
            return Add_Int32(sub->Part_230, sub->Part_234);
        }
    }
    return Add_Int32(owner->Base_92c, owner->Base_928);
}

// ---- 0x140373610 -----------------------------------------------------------
// Original name unknown. Returns the dword at `index` of the table at +0x1a10
// (count at +0x1a18), or 0 when the index is out of range.
struct DwordTableOwner {
    std::uint8_t Unknown00[0x1a10];
    std::uint32_t* Values_1A10;
    std::int32_t Count_1A18;
};
static_assert(offsetof(DwordTableOwner, Values_1A10) == 0x1a10);
static_assert(offsetof(DwordTableOwner, Count_1A18) == 0x1a18);

std::uint32_t Get_Dword_Or_Zero(void* owner_void, std::int32_t index) {
    auto* owner = static_cast<DwordTableOwner*>(owner_void);
    if (index < 0 || index >= owner->Count_1A18) {
        return 0;
    }
    return owner->Values_1A10[index];
}

// ---- 0x140373aa0 -----------------------------------------------------------
// Original name unknown. For an unsigned index up to 12 returns the first qword
// of the 16-byte slot at +0x1150 + index * 16; 0 for larger indices.
struct SlotPair16 {
    std::uint64_t First_00;
    std::uint64_t Unknown08;
};
static_assert(sizeof(SlotPair16) == 0x10);

struct SlotTableOwner {
    std::uint8_t Unknown00[0x1150];
    SlotPair16 Slots_1150[13];
};
static_assert(offsetof(SlotTableOwner, Slots_1150) == 0x1150);

std::uint64_t Get_Slot_First_Or_Zero(void* owner_void, std::uint32_t index) {
    auto* owner = static_cast<SlotTableOwner*>(owner_void);
    if (index > 12) {
        return 0;
    }
    return owner->Slots_1150[index].First_00;
}

// ---- 0x14037a6c0 -----------------------------------------------------------
// Original name unknown. Returns 1 when the pointer argument is one of the
// `count` pointers at +0x20 (the array pointer) and +0x28 (the int32 count),
// else 0.
struct PointerListOwner {
    std::uint8_t Unknown00[0x20];
    void** Items_20;
    std::int32_t Count_28;
};
static_assert(offsetof(PointerListOwner, Items_20) == 0x20);
static_assert(offsetof(PointerListOwner, Count_28) == 0x28);

std::uint32_t Contains_Pointer(void* owner_void, void* needle) {
    auto* owner = static_cast<PointerListOwner*>(owner_void);
    void** items = owner->Items_20;
    if (items == nullptr) {
        return 0;
    }
    for (std::int32_t i = 0; i < owner->Count_28; ++i) {
        if (items[i] == needle) {
            return 1;
        }
    }
    return 0;
}

// ---- 0x140374d20 / 0x140375120 ---------------------------------------------
// Original names unknown. Walk the object pointer list at +0x1a98 (begin) and
// +0x1aa0 (end) and return true as soon as an element's virtual slot (0x40 or
// 0x48 bytes into the vtable) returns true for the argument. The end pointer is
// read again on every step, as in the original.
struct ObjectListOwner {
    std::uint8_t Unknown00[0x1a98];
    void** Begin_1A98;
    void** End_1AA0;
};
static_assert(offsetof(ObjectListOwner, Begin_1A98) == 0x1a98);
static_assert(offsetof(ObjectListOwner, End_1AA0) == 0x1aa0);

template <std::size_t Slot>
bool Any_Listed_Object_Accepts(void* owner_void, std::uintptr_t argument) {
    auto* owner = static_cast<ObjectListOwner*>(owner_void);
    void** it = owner->Begin_1A98;
    if (it == owner->End_1AA0) {
        return false;
    }
    do {
        void* object = *it;
        void** vtable = *static_cast<void***>(object);
        if (reinterpret_cast<bool (*)(void*, std::uintptr_t)>(vtable[Slot])(object, argument)) {
            return true;
        }
        ++it;
    } while (it != owner->End_1AA0);
    return false;
}

bool Any_Listed_Object_Accepts_Slot8(void* owner, std::uintptr_t argument) {
    return Any_Listed_Object_Accepts<8>(owner, argument);
}

bool Any_Listed_Object_Accepts_Slot9(void* owner, std::uintptr_t argument) {
    return Any_Listed_Object_Accepts<9>(owner, argument);
}

// ---- 0x14037ca30 / 0x14037d1f0 ---------------------------------------------
// Original names unknown. The owner keeps a value at +0x10 and a pointer to an
// object list holder at +0x18. For every non-null listed object for which
// 0x14037be10(owner, object) returns exactly 1, a virtual slot of that object
// is called (slot 22 with (object, value) in 0x14037ca30, slot 23 with
// (object, value, arg2, arg3) in 0x14037d1f0).
struct ListUserOwner {
    std::uint8_t Unknown00[0x10];
    void* Value_10;
    ObjectListOwner* Holder_18;
};
static_assert(offsetof(ListUserOwner, Value_10) == 0x10);
static_assert(offsetof(ListUserOwner, Holder_18) == 0x18);

void Visit_Listed_Objects_Slot22(void* owner_void) {
    auto* owner = static_cast<ListUserOwner*>(owner_void);
    ObjectListOwner* holder = owner->Holder_18;
    void** it = holder->Begin_1A98;
    if (it == holder->End_1AA0) {
        return;
    }
    do {
        void* object = *it;
        if (object != nullptr && static_cast<std::int32_t>(leaf::Query_Event_State_UB(owner_void, object)) == 1) {
            void** vtable = *static_cast<void***>(object);
            reinterpret_cast<void (*)(void*, void*)>(vtable[22])(object, owner->Value_10);
        }
        ++it;
    } while (it != holder->End_1AA0);
}

void Visit_Listed_Objects_Slot23(void* owner_void, std::uintptr_t argument2, std::uintptr_t argument3) {
    auto* owner = static_cast<ListUserOwner*>(owner_void);
    ObjectListOwner* holder = owner->Holder_18;
    void** it = holder->Begin_1A98;
    if (it == holder->End_1AA0) {
        return;
    }
    do {
        void* object = *it;
        if (object != nullptr && static_cast<std::int32_t>(leaf::Query_Event_State_UB(owner_void, object)) == 1) {
            void** vtable = *static_cast<void***>(object);
            reinterpret_cast<void (*)(void*, void*, std::uintptr_t, std::uintptr_t)>(vtable[23])(
                object, owner->Value_10, argument2, argument3);
        }
        ++it;
    } while (it != holder->End_1AA0);
}

// ---- 0x14037c030 -----------------------------------------------------------
// Original name unknown. Returns whether 0x14037bf50 (this, key, extra) gives a
// positive result. The three arguments are passed through untouched.
bool Helper_Result_Is_Positive(void* self, std::int32_t key, void* extra) {
    return static_cast<std::int32_t>(leaf::Count_Matching_Events_UP(self, key, extra)) > 0;
}

// ---- 0x14037a040 ----------------------------------------------------------
// Original name unknown. Removes the third argument (passed by the address of
// its home slot; the second argument is not used) from the pointer vector at
// +0x18 (0x1400474a0, Remove_First_Vector_Pointer_BV) and returns its bool:
// rax is left as the callee set it.
struct SubObject18Owner {
    std::uint8_t Unknown00[0x18];
    std::uint8_t Sub_18;
};
static_assert(offsetof(SubObject18Owner, Sub_18) == 0x18);

bool Remove_Pointer_From_Vector_18(void* owner_void, void*, std::uintptr_t value) {
    auto* owner = static_cast<SubObject18Owner*>(owner_void);
    std::uintptr_t local = value;
    return leaf::Remove_First_Vector_Pointer_BV(&owner->Sub_18, &local);
}

}  // namespace
}  // namespace leaf_ez

REIMPL_REPLACE(0x140371b20, leaf_ez::Friendly_Spawn_Text_Copy);
REIMPL_REPLACE(0x1403722f0, leaf_ez::Get_Pair_Second_Or_Zero);
REIMPL_REPLACE(0x1403726f0, leaf_ez::Sum_Owner_Or_Sub_Object_Totals);
REIMPL_REPLACE(0x140373610, leaf_ez::Get_Dword_Or_Zero);
REIMPL_REPLACE(0x140373aa0, leaf_ez::Get_Slot_First_Or_Zero);
REIMPL_REPLACE(0x14037a6c0, leaf_ez::Contains_Pointer);
REIMPL_REPLACE(0x140374d20, leaf_ez::Any_Listed_Object_Accepts_Slot8);
REIMPL_REPLACE(0x140375120, leaf_ez::Any_Listed_Object_Accepts_Slot9);
REIMPL_REPLACE(0x14037ca30, leaf_ez::Visit_Listed_Objects_Slot22);
REIMPL_REPLACE(0x14037d1f0, leaf_ez::Visit_Listed_Objects_Slot23);
REIMPL_REPLACE(0x14037c030, leaf_ez::Helper_Result_Is_Positive);
REIMPL_REPLACE(0x14037a040, leaf_ez::Remove_Pointer_From_Vector_18);

namespace leaf {
void Visit_Listed_Objects_Slot22_EZ(void* owner) { ::leaf_ez::Visit_Listed_Objects_Slot22(owner); }
bool Remove_Pointer_From_Vector_18(void* owner, void* unused, std::uintptr_t value) { return leaf_ez::Remove_Pointer_From_Vector_18(owner, unused, value); }  // 0x14037a040
}  // namespace leaf

namespace leaf {
bool Any_Listed_Object_Accepts_Slot8_EZ(void* owner,std::uintptr_t argument){return ::leaf_ez::Any_Listed_Object_Accepts_Slot8(owner,argument);}
bool Any_Listed_Object_Accepts_Slot9_EZ(void* owner,std::uintptr_t argument){return ::leaf_ez::Any_Listed_Object_Accepts_Slot9(owner,argument);}
}

namespace leaf {
std::uint32_t Projectile_Timeout_Dword_EZ(void* owner,std::int32_t index){return ::leaf_ez::Get_Dword_Or_Zero(owner,index);}
}

namespace leaf {
void Visit_Listed_Objects_Slot23_EZ(void* owner,void* other,void* target){leaf_ez::Visit_Listed_Objects_Slot23(owner,reinterpret_cast<std::uintptr_t>(other),reinterpret_cast<std::uintptr_t>(target));}
}
