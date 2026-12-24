#include "game/ai/budget_category.hpp"
#include "game/ai/perception_lifetime.hpp"
// Leaf group leaf_at: small original routines called from many places. Each
// struct below declares only the fields the disassembly touches, at the
// offsets the original uses. Original names are unknown unless noted.
#include <cstddef>
#include <cstdint>
#include <new>

#include "core/hook.hpp"
#include "game/events/event.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"

namespace leaf {

// Recovered at 0x1406887c0 in leaf_au.cpp; called directly.

namespace {

// ---- helpers ----------------------------------------------------------------

// Element count of an 8-byte-element vector: (end - begin) >> 3, arithmetic.
std::int64_t Qword_Count(std::uintptr_t begin, std::uintptr_t end) {
    return static_cast<std::int64_t>(end - begin) >> 3;
}

// Calls virtual slot `slot` of object with only `this`; the original discards
// the result. The vtable is read from the object at run time.
void Call_Virtual_Void(void* object, std::size_t slot) {
    void** vtable = *static_cast<void***>(object);
    reinterpret_cast<void (*)(void*)>(vtable[slot])(object);
}

// Base constructor 0x140512c50 (ScheduledEventClass, recovered).
void Construct_Scheduled_Base(void* self) {
    new (self) ScheduledEventClass();
}

// Releases an owned object: if non-null, calls its virtual slot 1, then
// clears the pointer.
void Release_Owned_Slot1(void** slot) {
    if (*slot != nullptr) {
        Call_Virtual_Void(*slot, 1);
        *slot = nullptr;
    }
}

// ---- layouts ----------------------------------------------------------------

// Vector of doubles: begin at +0, end at +8.
struct DoubleVectorRaw {
    std::uintptr_t Begin_0;
    std::uintptr_t End_8;
};
static_assert(offsetof(DoubleVectorRaw, End_8) == 0x8);

// Event object of TacticalSuperWeaponEventClass / TacticalBuildEventClass.
struct SuperWeaponEventRaw {
    std::uint8_t Pad0[0x20];
    std::int32_t Type_20;
    std::uint8_t Pad24[0x24];
    std::uint64_t Mask_48;
};
static_assert(offsetof(SuperWeaponEventRaw, Type_20) == 0x20);
static_assert(offsetof(SuperWeaponEventRaw, Mask_48) == 0x48);

// The build event stores an 8-byte -1 at +0x4c, which is not 8-aligned, so it
// is written as two dwords.
struct BuildEventRaw {
    std::uint8_t Pad0[0x20];
    std::int32_t Type_20;
    std::uint8_t Pad24[0x24];
    std::int32_t Mask_48;
    std::int32_t Value_4c;
    std::int32_t Value_50;
};
static_assert(offsetof(BuildEventRaw, Type_20) == 0x20);
static_assert(offsetof(BuildEventRaw, Mask_48) == 0x48);
static_assert(offsetof(BuildEventRaw, Value_4c) == 0x4c);
static_assert(offsetof(BuildEventRaw, Value_50) == 0x50);

// Pointer vector with an enable byte at +0x30 and an index dword at +0x18.
struct IndexedListRaw {
    std::uintptr_t Begin_0;
    std::uintptr_t End_8;
    std::uint8_t Pad10[0x8];
    std::uint32_t Index_18;
    std::uint8_t Pad1c[0x14];
    std::uint8_t Enabled_30;
};
static_assert(offsetof(IndexedListRaw, Index_18) == 0x18);
static_assert(offsetof(IndexedListRaw, Enabled_30) == 0x30);

// 8-byte vector at +0x48 (begin) and +0x50 (end).
struct QwordRangeRaw {
    std::uint8_t Pad0[0x48];
    std::uintptr_t Begin_48;
    std::uintptr_t End_50;
};
static_assert(offsetof(QwordRangeRaw, Begin_48) == 0x48);
static_assert(offsetof(QwordRangeRaw, End_50) == 0x50);

// Owner with a flag byte at +0xe6 and an object at +0xa8; a byte at +0xe9.
struct FlagOwnerRaw {
    std::uint8_t Pad0[0xa8];
    void* Object_a8;
    std::uint8_t Pad_b0[0x36];
    std::uint8_t Mode_e6;
    std::uint8_t Pad_e7[0x2];
    std::uint8_t Flag_e9;
};
static_assert(offsetof(FlagOwnerRaw, Object_a8) == 0xa8);
static_assert(offsetof(FlagOwnerRaw, Mode_e6) == 0xe6);
static_assert(offsetof(FlagOwnerRaw, Flag_e9) == 0xe9);

// Object with a pointer vector: begin at +0x68, end at +0x70.
struct ObjectVectorRaw {
    std::uint8_t Pad0[0x68];
    std::uintptr_t Begin_68;
    std::uintptr_t End_70;
};
static_assert(offsetof(ObjectVectorRaw, Begin_68) == 0x68);
static_assert(offsetof(ObjectVectorRaw, End_70) == 0x70);

// Constructed TacticalAIManagerClass (vtable 0x1408a8948).
struct TacticalAIManagerRaw {
    std::uint8_t Pad0[0x28];
    std::uint64_t Field_28;
    std::uint64_t Field_30;
    std::uint64_t Field_38;
    std::uint64_t Field_40;
    std::uint64_t Field_48;
    std::uint64_t Field_50;
    std::uint64_t Field_58;
    std::uint64_t Field_60;
    std::uint16_t Field_68;
};
static_assert(offsetof(TacticalAIManagerRaw, Field_28) == 0x28);
static_assert(offsetof(TacticalAIManagerRaw, Field_30) == 0x30);
static_assert(offsetof(TacticalAIManagerRaw, Field_60) == 0x60);
static_assert(offsetof(TacticalAIManagerRaw, Field_68) == 0x68);

// Constructed DebugTreeItem (vtable 0x1408a8a08). Fields at +0x10..+0x38 are
// zeroed, the +0x40 qword is not written, +0x48 is zeroed and +0x50 is 0xf.
struct DebugTreeItemRaw {
    std::uint8_t Pad0[0x8];
    std::uint32_t Field_8;
    std::uint64_t Field_10;
    std::uint64_t Field_18;
    std::uint64_t Field_20;
    std::uint64_t Field_28;
    std::uint64_t Field_30;
    std::uint64_t Field_38;
    std::uint8_t Pad40[0x8];
    std::uint64_t Field_48;
    std::uint64_t Field_50;
};
static_assert(offsetof(DebugTreeItemRaw, Field_10) == 0x10);
static_assert(offsetof(DebugTreeItemRaw, Field_38) == 0x38);
static_assert(offsetof(DebugTreeItemRaw, Field_48) == 0x48);
static_assert(offsetof(DebugTreeItemRaw, Field_50) == 0x50);

// Owner whose sub object at +0xf0 holds the tables, with an int at +0xf8.
struct KeyedLookupOwnerRaw {
    std::uint8_t Pad0[0xf0];
    void* Sub_f0;
    std::int32_t Index_f8;
};
static_assert(offsetof(KeyedLookupOwnerRaw, Sub_f0) == 0xf0);
static_assert(offsetof(KeyedLookupOwnerRaw, Index_f8) == 0xf8);

struct KeyedLookupSubRaw {
    std::uint8_t Pad0[0x90];
    void* Table_90;
};
static_assert(offsetof(KeyedLookupSubRaw, Table_90) == 0x90);

struct KeyedLookupTableRaw {
    std::uint8_t Pad0[0xd8];
    void* Object_d8;
};
static_assert(offsetof(KeyedLookupTableRaw, Object_d8) == 0xd8);

// Key passed by pointer to 0x1402220f0: the qword value and a dword 1.
struct KeyedCountKey {
    std::uint64_t Value_0;
    std::uint32_t Kind_8;
};
static_assert(sizeof(KeyedCountKey) == 0x10);

// Out value of 0x1402220f0: a node pointer and a bool at +8. The original
// increments the node's int at +0x18 when the bool is 0 (the key already
// existed), so the bool is named by that use.
struct KeyedCountResult {
    std::uintptr_t Node_0;
    std::uint8_t Flag_8;
};
static_assert(sizeof(KeyedCountResult) == 0x10);

struct KeyedCountNode {
    std::uint8_t Pad0[0x18];
    std::int32_t Count_18;
};
static_assert(offsetof(KeyedCountNode, Count_18) == 0x18);

// Owner of a handle table: dword -1 at 0, zero at +4 (qword), bytes at +0x18
// and +0x28, owned objects at +0x10, +0x20, +0x78 and +0x80.
struct HandleOwnerRaw {
    std::int32_t Id_0;
    std::uint32_t Zero_4;
    std::uint32_t Zero_8;
    std::uint8_t Pad_c[0x4];
    void* Object_10;
    std::uint8_t Flag_18;
    std::uint8_t Pad_19[0x7];
    void* Object_20;
    std::uint8_t Flag_28;
    std::uint8_t Pad_29[0x4f];
    void* Object_78;
    void* Object_80;
};
static_assert(offsetof(HandleOwnerRaw, Object_10) == 0x10);
static_assert(offsetof(HandleOwnerRaw, Flag_18) == 0x18);
static_assert(offsetof(HandleOwnerRaw, Object_20) == 0x20);
static_assert(offsetof(HandleOwnerRaw, Flag_28) == 0x28);
static_assert(offsetof(HandleOwnerRaw, Object_78) == 0x78);
static_assert(offsetof(HandleOwnerRaw, Object_80) == 0x80);

// Constructed AIBudgetClass::BudgetedCategoryStruct (vtable 0x1408ac3a8).
struct BudgetedCategoryRaw {
    std::uint8_t Pad0[0x28];
    std::int32_t Field_28;
    std::uint8_t Pad2c[0x4];
    std::uint64_t Field_30;
    std::uint64_t Field_38;
    std::uint64_t Field_40;
    std::uint64_t Field_48;
    std::uint64_t Field_50;
    std::uint64_t Field_58;
    std::int32_t Field_60;
    std::uint8_t Pad64[0x4];
    std::uint64_t Field_68;
    std::uint64_t Field_70;
    std::uint64_t Field_78;
};
static_assert(offsetof(BudgetedCategoryRaw, Field_28) == 0x28);
static_assert(offsetof(BudgetedCategoryRaw, Field_30) == 0x30);
static_assert(offsetof(BudgetedCategoryRaw, Field_60) == 0x60);
static_assert(offsetof(BudgetedCategoryRaw, Field_78) == 0x78);

// Holder whose object at +0x2c is a float.
struct Float2cRaw {
    std::uint8_t Pad0[0x2c];
    float Value_2c;
};
static_assert(offsetof(Float2cRaw, Value_2c) == 0x2c);

struct TypeOwnerRaw {
    std::uint8_t Pad0[0x28];
    void* Object_28;
};
static_assert(offsetof(TypeOwnerRaw, Object_28) == 0x28);

struct KeyListOwnerRaw {
    std::uint8_t Pad0[0x28];
    void* Subsystem_28;
};
static_assert(offsetof(KeyListOwnerRaw, Subsystem_28) == 0x28);

struct KeyListSubRaw {
    std::uint8_t Pad0[0xc8];
    void* List_c8;
};
static_assert(offsetof(KeyListSubRaw, List_c8) == 0xc8);

struct KeyListRaw {
    std::uint8_t Pad0[0x50];
    std::int32_t Mode_50;
    std::uint8_t Pad54[0x54];
    std::uint64_t* Keys_a8;
    std::int32_t Count_b0;
};
static_assert(offsetof(KeyListRaw, Mode_50) == 0x50);
static_assert(offsetof(KeyListRaw, Keys_a8) == 0xa8);
static_assert(offsetof(KeyListRaw, Count_b0) == 0xb0);

}  // namespace

// ---- 0x1405c5d90 ------------------------------------------------------------
void Store_Double_At_Checked(void* self, std::uint32_t index, const double* value) {
    auto* vec = static_cast<DoubleVectorRaw*>(self);
    // The index is zero-extended and compared unsigned with the count.
    if (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(Qword_Count(vec->Begin_0, vec->End_8))) {
        reinterpret_cast<double*>(vec->Begin_0)[index] = *value;
    }
}
REIMPL_REPLACE(0x1405c5d90, Store_Double_At_Checked);

// ---- 0x1405d6ba0 ------------------------------------------------------------
void* Construct_Tactical_Super_Weapon_Event(void* self) {
    Construct_Scheduled_Base(self);
    reimpl::use_original_vtable(self, 0x1408a65f8);
    auto* obj = static_cast<SuperWeaponEventRaw*>(self);
    obj->Type_20 = 0x26;
    obj->Mask_48 = 0x3fffff;
    return self;
}
REIMPL_REPLACE(0x1405d6ba0, Construct_Tactical_Super_Weapon_Event);

// ---- 0x1405d7740 ------------------------------------------------------------
void* Construct_Tactical_Build_Event(void* self) {
    Construct_Scheduled_Base(self);
    reimpl::use_original_vtable(self, 0x1408a67b8);
    auto* obj = static_cast<BuildEventRaw*>(self);
    obj->Type_20 = 0x21;
    obj->Mask_48 = 0x3fffff;
    obj->Value_4c = -1;
    obj->Value_50 = -1;
    return self;
}
REIMPL_REPLACE(0x1405d7740, Construct_Tactical_Build_Event);

// ---- 0x1405d7ae0 ------------------------------------------------------------
// r8/r9 pass through untouched to the tail-called 0x1406b2fb0 (round 102 fix).
std::uint64_t Dispatch_Indexed_Entry(void* self, std::uint64_t arg, std::uint32_t excluded, std::uint32_t other_excluded) {
    auto* list = static_cast<IndexedListRaw*>(self);
    if (list->Enabled_30 == 0) {
        return 0;
    }
    const std::uint64_t count = static_cast<std::uint64_t>(Qword_Count(list->Begin_0, list->End_8));
    if (count == 0) {
        return 0;
    }
    // The stored index is used when it is below the count, else the last entry.
    std::uint64_t index = list->Index_18;
    if (count <= index) {
        index = count - 1;
    }
    const std::uint64_t entry = reinterpret_cast<std::uint64_t*>(list->Begin_0)[index];
    return static_cast<std::uint64_t>(leaf::Query_Spatial_Mask_UO(reinterpret_cast<void*>(entry), reinterpret_cast<const void*>(arg), excluded, other_excluded));
}
REIMPL_REPLACE(0x1405d7ae0, Dispatch_Indexed_Entry);

// ---- 0x1405dd060 ------------------------------------------------------------
std::uint64_t Get_Qword_At_Or_Zero(void* self, std::int32_t index) {
    auto* range = static_cast<QwordRangeRaw*>(self);
    // The count is truncated to 32 bits before the signed comparison.
    const auto count = static_cast<std::int32_t>(Qword_Count(range->Begin_48, range->End_50));
    if (index < count && index >= 0) {
        return reinterpret_cast<std::uint64_t*>(range->Begin_48)[index];
    }
    return 0;
}
REIMPL_REPLACE(0x1405dd060, Get_Qword_At_Or_Zero);

// ---- 0x1405e9ed0 ------------------------------------------------------------
// Returns al on every path (caller 0x1405e9ce0 tests it).
std::uint8_t Update_Flag_E9(void* self) {
    auto* owner = static_cast<FlagOwnerRaw*>(self);
    if (owner->Mode_e6 == 1) {
        // Recovered at 0x14039ae20 (go_c_accessors.cpp); returns the zero-extended byte.
        const std::uint32_t result = gameobject::Get_Locomotor_Byte_28D(
            reinterpret_cast<GameObjectClass*>(owner->Object_a8));
        if (result == 1) {
            owner->Flag_e9 = static_cast<std::uint8_t>(result);
            return 1;
        }
    }
    alignas(8) std::uint8_t out[16];
    if (static_cast<std::uint8_t>(leaf::Find_Candidate_Point_KT(self, reinterpret_cast<float*>(out))) == 0) {
        return 0;
    }
    return static_cast<std::uint8_t>(leaf::Issue_Move_Command_ZV(self, reinterpret_cast<const float*>(out)));
}
REIMPL_REPLACE(0x1405e9ed0, Update_Flag_E9);

// ---- 0x1405ec050 ------------------------------------------------------------
// Walks 18 entries of 0x108 bytes backwards from this+0x1290. The first call
// receives this+0x1188 and the last this-0xd8.
void Reset_Slot_Array(void* self) {
    constexpr std::uintptr_t kArrayEnd = 0x1290;
    constexpr std::uintptr_t kStride = 0x108;
    std::uintptr_t cursor = reinterpret_cast<std::uintptr_t>(self) + kArrayEnd;
    for (int remaining = 0x12; remaining != 0; --remaining) {
        cursor -= kStride;
        leaf::Destroy_Seven_Strings_LA(reinterpret_cast<void*>(cursor));
    }
}
REIMPL_REPLACE(0x1405ec050, Reset_Slot_Array);

// ---- 0x1405f4be0 ------------------------------------------------------------
void* Construct_Tactical_AI_Manager(void* self) {
    // Base constructor 0x1405f6520 (recovered as Construct_AIDiagnostics_Object21).
    leaf::Construct_AIDiagnostics_Object21(self);
    engine::ai::Install_Tactical_Manager_Table(self);
    auto* obj = static_cast<TacticalAIManagerRaw*>(self);
    obj->Field_28 = 0;
    obj->Field_30 = static_cast<std::uint64_t>(-1);
    obj->Field_38 = 0;
    obj->Field_40 = 0;
    obj->Field_48 = 0;
    obj->Field_50 = 0;
    obj->Field_58 = 0;
    obj->Field_60 = 0;
    obj->Field_68 = 0;
    return self;
}
REIMPL_REPLACE(0x1405f4be0, Construct_Tactical_AI_Manager);

// ---- 0x1405f5e70 ------------------------------------------------------------
void* Construct_Debug_Tree_Item(void* self) {
    reimpl::use_original_vtable(self, 0x1408a8a08);
    auto* obj = static_cast<DebugTreeItemRaw*>(self);
    obj->Field_8 = 0;
    obj->Field_10 = 0;
    obj->Field_18 = 0;
    obj->Field_20 = 0;
    obj->Field_28 = 0;
    obj->Field_30 = 0;
    obj->Field_38 = 0;
    obj->Field_48 = 0;
    obj->Field_50 = 0xf;
    return self;
}
REIMPL_REPLACE(0x1405f5e70, Construct_Debug_Tree_Item);

// ---- 0x1405f6c60 ------------------------------------------------------------
// Calls 0x1406006b0 for each pointer of the vector, re-reading the vector each
// time. The fourth argument is the literal 0.
void Call_Each_Entry(void* self, std::int32_t a, std::uint64_t b) {
    auto* owner = static_cast<ObjectVectorRaw*>(self);
    if (static_cast<std::int32_t>(Qword_Count(owner->Begin_68, owner->End_70)) > 0) {
        std::int32_t i = 0;
        do {
            void* element = reinterpret_cast<void**>(owner->Begin_68)[i];
            leaf::Invoke_GUI_Command_YV(element, a, reinterpret_cast<void*>(b), std::uint8_t{0});
            ++i;
        } while (i < static_cast<std::int32_t>(Qword_Count(owner->Begin_68, owner->End_70)));
    }
}
REIMPL_REPLACE(0x1405f6c60, Call_Each_Entry);

// ---- 0x1405f7040 ------------------------------------------------------------
void** Get_Entry_Or_Null_Call_Slot0(void* self, void** out, std::uint32_t index) {
    auto* owner = static_cast<ObjectVectorRaw*>(self);
    // The count is truncated to 32 bits and the index compared unsigned.
    const auto count = static_cast<std::uint32_t>(Qword_Count(owner->Begin_68, owner->End_70));
    if (index < count) {
        void* element = reinterpret_cast<void**>(owner->Begin_68)[index];
        *out = element;
        if (element != nullptr) {
            // Virtual slot 0 of the element, called with only `this`.
            Call_Virtual_Void(element, 0);
        }
    } else {
        *out = nullptr;
    }
    return out;
}
REIMPL_REPLACE(0x1405f7040, Get_Entry_Or_Null_Call_Slot0);

// ---- 0x1405f9f90 ------------------------------------------------------------
void Increment_Keyed_Entry(void* self, std::uint64_t key) {
    // The container is the object at self+0xa8 (its address is passed).
    constexpr std::uintptr_t kContainerOffset = 0xa8;
    KeyedCountKey lookup{key, 1};
    KeyedCountResult result{};
    leaf::Insert_Identity_Dword_QJ(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(self) + kContainerOffset), &result, &lookup);
    if (result.Flag_8 == 0) {
        reinterpret_cast<KeyedCountNode*>(result.Node_0)->Count_18 += 1;
    }
}
REIMPL_REPLACE(0x1405f9f90, Increment_Keyed_Entry);

// ---- 0x1405fd250 ------------------------------------------------------------
std::uint64_t Forward_Keyed_Lookup(void* self, std::int32_t arg) {
    auto* owner = static_cast<KeyedLookupOwnerRaw*>(self);
    auto* sub = static_cast<KeyedLookupSubRaw*>(owner->Sub_f0);
    const auto found = reinterpret_cast<std::uintptr_t>(Get_Indexed_Entry(sub->Table_90, self, arg));
    if (found == 0) {
        return 0;
    }
    auto* table = static_cast<KeyedLookupTableRaw*>(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(owner->Sub_f0)));
    return static_cast<std::uint64_t>(leaf::Indexed_List_Has_Related_Object_CK(table->Object_d8, reinterpret_cast<void*>(found), owner->Index_f8));
}
REIMPL_REPLACE(0x1405fd250, Forward_Keyed_Lookup);

// ---- 0x140607ae0 ------------------------------------------------------------
// SWAR population count, exactly as the original computes it.
std::int32_t Popcount64_Swar(std::uint64_t value) {
    std::uint64_t v = ((value >> 1) & 0x5555555555555555ull) + (value & 0x5555555555555555ull);
    v = ((v >> 2) & 0x3333333333333333ull) + (v & 0x3333333333333333ull);
    v = ((v >> 4) & 0x0f0f0f0f0f0f0f0full) + (v & 0x0f0f0f0f0f0f0f0full);
    v = ((v >> 8) & 0x00ff00ff00ff00ffull) + (v & 0x00ff00ff00ff00ffull);
    v = ((v >> 16) & 0x0000ffff0000ffffull) + (v & 0x0000ffff0000ffffull);
    const auto high = static_cast<std::uint32_t>(v >> 32);
    const auto low = static_cast<std::uint32_t>(v);
    return static_cast<std::int32_t>(high + low);
}
REIMPL_REPLACE(0x140607ae0, Popcount64_Swar);

// ---- 0x14060c950 ------------------------------------------------------------
void Reset_Owner_Handles(void* self) {
    auto* owner = static_cast<HandleOwnerRaw*>(self);
    owner->Id_0 = -1;
    owner->Zero_4 = 0;
    owner->Zero_8 = 0;
    owner->Flag_18 = 0;
    owner->Flag_28 = 0;
    leaf::Clear_AutoResolve_References_PS(self);
    Release_Owned_Slot1(&owner->Object_20);
    Release_Owned_Slot1(&owner->Object_78);
    Release_Owned_Slot1(&owner->Object_10);
    Release_Owned_Slot1(&owner->Object_80);
}
REIMPL_REPLACE(0x14060c950, Reset_Owner_Handles);

// ---- 0x140610a70 ------------------------------------------------------------
void* Construct_Budgeted_Category(void* self, std::uint64_t arg) {
    // Base constructor 0x1405f6520 (recovered as Construct_AIDiagnostics_Object21).
    leaf::Construct_AIDiagnostics_Object21(self);
    auto* obj = static_cast<BudgetedCategoryRaw*>(self);
    obj->Field_30 = arg;
    engine::ai::Install_Budget_Category_Table(self);
    obj->Field_28 = -1;
    obj->Field_38 = 0;
    obj->Field_40 = 1;
    obj->Field_48 = 0;
    obj->Field_50 = 0;
    obj->Field_58 = 0;
    obj->Field_60 = 1;
    obj->Field_68 = 0;
    obj->Field_70 = 0;
    obj->Field_78 = 0;
    return self;
}
REIMPL_REPLACE(0x140610a70, Construct_Budgeted_Category);

// ---- 0x140612f90 ------------------------------------------------------------
// The original passes its own rcx entry value through to 0x140612bd0 (no
// argument is set), so `self` is that pass-through `this`.
// rdx is untouched and 0x140612bd0 reads it (its key object at +0x48).
float Get_Float_2c_From_Helper(void* self, void* key) {
    auto* holder = static_cast<Float2cRaw*>(static_cast<void*>(leaf::Find_Entry_For_Object_KM(self, key)));
    return holder->Value_2c;
}
REIMPL_REPLACE(0x140612f90, Get_Float_2c_From_Helper);

// ---- 0x14061d810 ------------------------------------------------------------
std::uint64_t Type_Code_Or_Minus_One(void* self) {
    const auto kind = gameobject::Get_Unknown2A0_Int_Or_Minus_One(
        reinterpret_cast<GameObjectClass*>(static_cast<TypeOwnerRaw*>(self)->Object_28));
    switch (kind) {
        case 3:
        case 0xc:
        case 0xd:
        case 0x15:
        case 0x16:
            return 0xd;
        case 4:
        case 0xe:
        case 0xf:
        case 0x17:
        case 0x18:
            return 0xf;
        default:
            return 0xffffffffu;
    }
}
REIMPL_REPLACE(0x14061d810, Type_Code_Or_Minus_One);

// ---- 0x140640b30 ------------------------------------------------------------
std::uint64_t Type_Code_Or_Zero(void* self) {
    const auto kind = gameobject::Get_Unknown2A0_Int_Or_Minus_One(
        reinterpret_cast<GameObjectClass*>(static_cast<TypeOwnerRaw*>(self)->Object_28));
    switch (kind) {
        case 3:
        case 0xc:
        case 0xd:
        case 0x15:
        case 0x16:
            return 0xd;
        case 4:
        case 0xe:
        case 0xf:
        case 0x17:
        case 0x18:
            return 0xf;
        default:
            return 0;
    }
}
REIMPL_REPLACE(0x140640b30, Type_Code_Or_Zero);

// ---- 0x140644280 ------------------------------------------------------------
// Returns false when the list has mode 3 or holds key; true otherwise, also
// when the list pointer is null (the original's "not found" result is true).
bool Key_Absent_From_Owner_List(void* self, std::uint64_t key) {
    auto* owner = static_cast<KeyListOwnerRaw*>(self);
    auto* sub = static_cast<KeyListSubRaw*>(owner->Subsystem_28);
    auto* list = static_cast<KeyListRaw*>(sub->List_c8);
    if (list == nullptr) {
        return true;
    }
    if (list->Mode_50 == 3) {
        return false;
    }
    for (std::int32_t i = 0; i < list->Count_b0; ++i) {
        if (list->Keys_a8[i] == key) {
            return false;
        }
    }
    return true;
}
REIMPL_REPLACE(0x140644280, Key_Absent_From_Owner_List);

}  // namespace leaf
