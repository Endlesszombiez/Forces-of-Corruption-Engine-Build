#include "game/gameobject/behavior_queries.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/foundation/memory.hpp"
#include "game/modes/startup_bridges.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/ui/input_suspension.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/modes/manager.hpp"
// Leaf group eo: small object routines. Original names are unknown for all of
// them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/leaf/leaf_es/leaf_api_es.hpp"

#include <cstddef>
#include <cstdint>

#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"

namespace leaf_eo {
namespace {

// Three dwords copied as raw bits (their type is not visible in these routines).
struct DwordVec3 {
    std::uint32_t Value[3];
};
static_assert(sizeof(DwordVec3) == 0xc);

// ---- 0x140431c20 -----------------------------------------------------------
// Original name unknown. Asks the object's slot 2 (vtable +0x10) for a container
// with argument 3, then calls 0x1403f6d90 (container, index) for indices 1 and 2
// and returns the first index whose call returns zero; returns 0 when neither
// does. The first two parameters are not read by the original.
std::int32_t Find_First_Failing_Index(void*, void*, void* object) {
    void** vtable = *static_cast<void***>(object);
    auto get_container = reinterpret_cast<void* (*)(void*, std::int32_t)>(vtable[2]);
    void* container = get_container(object, 3);
    for (std::int32_t index = 1; index <= 2; ++index) {
        if (leaf::Count_Entries_With_Child_Id(container, index) == 0) {
            return index;
        }
    }
    return 0;
}

// ---- 0x140432760 -----------------------------------------------------------
// Original name unknown. Returns the dword at +0x90 of the object held at +0xc0
// of the second parameter. The first parameter is unused. Returns 0xfffffffe when
// the object or the +0xc0 pointer is null. The sign of the dword is not visible
// in the original, so it is returned as 32 unsigned bits.
struct C0Child {
    std::uint8_t Unknown00[0x90];
    std::uint32_t Value_90;
};
static_assert(offsetof(C0Child, Value_90) == 0x90);

struct C0Owner {
    std::uint8_t Unknown00[0xc0];
    C0Child* Child_C0;
};
static_assert(offsetof(C0Owner, Child_C0) == 0xc0);

std::uint32_t Get_Child_Value_90(void*, void* owner_void) {
    auto* owner = static_cast<C0Owner*>(owner_void);
    if (owner == nullptr || owner->Child_C0 == nullptr) {
        return 0xfffffffeu;
    }
    return owner->Child_C0->Value_90;
}

// ---- 0x1404329c0 -----------------------------------------------------------
// Original name unknown. Given an object whose +0xa8 points at an id table, looks
// up the object whose id is the table entry at index (+0x80 + 1, as a 32-bit
// unsigned index with no bounds check). The table is an array of dwords from
// +0xb8 to +0xc0; when it is empty the result is null. The id is searched in the
// object registry of the global object at 0x140b153e0 (its child id 0, found by
// leaf::Find_Child_By_Id, holds the registry at +0x18).
struct EntryTable {
    std::uint8_t Unknown00[0x80];
    std::int32_t Index_80;
    std::uint8_t Unknown84[0xb8 - 0x84];
    std::uint32_t* Ids_B8;
    std::uint32_t* Ids_End_C0;
};
static_assert(offsetof(EntryTable, Index_80) == 0x80);
static_assert(offsetof(EntryTable, Ids_B8) == 0xb8);
static_assert(offsetof(EntryTable, Ids_End_C0) == 0xc0);

struct EntryHolder {
    std::uint8_t Unknown00[0xa8];
    EntryTable* Table_A8;
};
static_assert(offsetof(EntryHolder, Table_A8) == 0xa8);

struct RegistryOwner {
    std::uint8_t Unknown00[0x18];
    void* Registry_18;
};
static_assert(offsetof(RegistryOwner, Registry_18) == 0x18);

void* Get_Entry_Object(void*, void* holder_void) {
    auto* holder = static_cast<EntryHolder*>(holder_void);
    if (holder == nullptr || holder->Table_A8 == nullptr) {
        return nullptr;
    }
    EntryTable* table = holder->Table_A8;
    // Empty table: the original compares the byte distance (sar 2) with zero.
    if (table->Ids_End_C0 - table->Ids_B8 == 0) {
        return nullptr;
    }
    // The index is computed in 32 bits (inc eax) and zero-extended.
    const std::uint32_t index = static_cast<std::uint32_t>(table->Index_80) + 1u;
    const std::uint32_t id = table->Ids_B8[index];
    auto* child = static_cast<RegistryOwner*>(leaf::Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0));
    return collision::Find_Object_By_Id(child->Registry_18, id);
}

// ---- 0x140436860 -----------------------------------------------------------
// Original name unknown. Copies a source record into a position record: the
// dword at +0xf0 of the source, then the two 3-dword vectors and the index. Does
// nothing when the source is null or the index is -1.
struct SourceF0 {
    std::uint8_t Unknown00[0xf0];
    std::uint32_t Value_F0;
};
static_assert(offsetof(SourceF0, Value_F0) == 0xf0);

struct PositionRecord {
    std::uint8_t Unknown00[0x48];
    std::uint32_t Value_48;
    DwordVec3 First_4c;
    DwordVec3 Second_58;
    std::int32_t Index_64;
};
static_assert(offsetof(PositionRecord, Value_48) == 0x48);
static_assert(offsetof(PositionRecord, First_4c) == 0x4c);
static_assert(offsetof(PositionRecord, Second_58) == 0x58);
static_assert(offsetof(PositionRecord, Index_64) == 0x64);

void Store_Entry_Position_Record(void* self_void, void* source_void, const DwordVec3* first,
                                 const DwordVec3* second, std::int32_t index) {
    if (source_void == nullptr || index == -1) {
        return;
    }
    auto* self = static_cast<PositionRecord*>(self_void);
    const auto* source = static_cast<const SourceF0*>(source_void);
    self->Value_48 = source->Value_F0;
    self->First_4c = *first;
    self->Second_58 = *second;
    self->Index_64 = index;
}

// ---- 0x14043ec10 -----------------------------------------------------------
// Original name unknown. Initializes a game string at the second parameter. For
// a size up to 0x4c the global object at 0x140b310c0 is asked (vtable slot 5,
// +0x28) to initialize it with (string, size); otherwise the string is left
// empty with capacity 15 (the small-string state). Returns the string. The slot
// is read from the vtable directly because the object's class is not recovered
// (the same pattern as Find_Child_By_Id in leaf_b). The first parameter is unused.
statics::GameString* Init_String_Via_Global_Slot5(void*, statics::GameString* text, std::uint32_t size) {
    if (size <= 0x4cu) {
        void* object = *(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Unit_Ability));
        void** vtable = *static_cast<void***>(object);
        auto init = reinterpret_cast<void (*)(void*, void*, std::uint32_t)>(vtable[5]);
        init(object, text, size);
        return text;
    }
    text->Capacity = 0xf;
    text->Pointer = nullptr;
    text->Size = 0;
    return text;
}

// ---- 0x140444500 -----------------------------------------------------------
// Original name unknown. Returns the result of 0x1404445a0 (self, item) as a
// bool. Both parameters are passed through untouched by the original.
bool Item_Check_Passes(void* self, void* item) {
    return static_cast<bool>(leaf::Garrison_Exit_Is_Unblocked_WL(self, item));
}

// ---- 0x140444520 -----------------------------------------------------------
// Original name unknown. The object's +0x28 pointer leads to a holder whose +0xf8
// is an item list (0x18 bytes in, so a list at -0x18 counts as absent). Returns
// true when every non-null item of the list (pointer array at +0x20, count at
// +0x28) passes 0x1404445a0 (self, item); false otherwise, including when the list
// is absent.
struct ItemList {
    std::uint8_t Unknown00[0x20];
    void** Items_20;
    std::int32_t Count_28;
};
static_assert(offsetof(ItemList, Items_20) == 0x20);
static_assert(offsetof(ItemList, Count_28) == 0x28);

struct ItemHolder {
    std::uint8_t Unknown00[0xf8];
    ItemList* List_F8;
};
static_assert(offsetof(ItemHolder, List_F8) == 0xf8);

struct ItemOwner {
    std::uint8_t Unknown00[0x28];
    ItemHolder* Holder_28;
};
static_assert(offsetof(ItemOwner, Holder_28) == 0x28);

bool All_Items_Pass(void* self_void) {
    auto* self = static_cast<ItemOwner*>(self_void);
    ItemList* list = self->Holder_28->List_F8;
    // The original tests the address of the list's +0x18 sub-object for null.
    if (list == nullptr || reinterpret_cast<std::uintptr_t>(list) + 0x18 == 0) {
        return false;
    }
    for (std::int32_t index = 0; index < list->Count_28; ++index) {
        void* item = list->Items_20[index];
        if (item != nullptr && !static_cast<bool>(leaf::Garrison_Exit_Is_Unblocked_WL(self_void, item))) {
            return false;
        }
    }
    return true;
}

// ---- 0x140444d90 -----------------------------------------------------------
// Original name unknown. Returns false when the owner (self+0x28) has no +0xf8
// pointer. Otherwise stores 3 at +8 of the sub-object at +0x210 of the second
// parameter, calls vtable slot 29 (+0xe8) of self with no arguments, and returns
// true. The class of self is not recovered, so the slot is read from its vtable
// (no arguments; the return value is ignored by the original).
struct ActionSub {
    std::uint8_t Unknown00[0x8];
    std::int32_t Value_8;
};
static_assert(offsetof(ActionSub, Value_8) == 0x8);

struct ActionOther {
    std::uint8_t Unknown00[0x210];
    ActionSub* Sub_210;
};
static_assert(offsetof(ActionOther, Sub_210) == 0x210);

struct ActionOwnerF8 {
    std::uint8_t Unknown00[0xf8];
    void* Pointer_F8;
};
static_assert(offsetof(ActionOwnerF8, Pointer_F8) == 0xf8);

struct ActionOwner {
    std::uint8_t Unknown00[0x28];
    ActionOwnerF8* Owner_28;
};
static_assert(offsetof(ActionOwner, Owner_28) == 0x28);

bool Begin_Owner_Action(void* self_void, void* other_void) {
    auto* self = static_cast<ActionOwner*>(self_void);
    if (self->Owner_28->Pointer_F8 == nullptr) {
        return false;
    }
    static_cast<ActionOther*>(other_void)->Sub_210->Value_8 = 3;
    void** vtable = *static_cast<void***>(self_void);
    reinterpret_cast<void (*)(void*)>(vtable[29])(self_void);
    return true;
}

// ---- 0x140447190 -----------------------------------------------------------
// Original name unknown. Stores the three qword arguments (+0, +8 and +0x78) and
// sets the flag at +0x40; returns true.
struct TripleRecord {
    std::uint64_t Qword_00;
    std::uint64_t Qword_08;
    std::uint8_t Unknown10[0x40 - 0x10];
    std::uint8_t Flag_40;
    std::uint8_t Unknown41[0x78 - 0x41];
    std::uint64_t Qword_78;
};
static_assert(offsetof(TripleRecord, Flag_40) == 0x40);
static_assert(offsetof(TripleRecord, Qword_78) == 0x78);

bool Set_Three_Qwords_And_Flag(void* self_void, std::uint64_t first, std::uint64_t second, std::uint64_t third) {
    auto* self = static_cast<TripleRecord*>(self_void);
    self->Qword_00 = first;
    self->Qword_08 = second;
    self->Qword_78 = third;
    self->Flag_40 = 1;
    return true;
}

// ---- 0x14044aef0 -----------------------------------------------------------
// Original name unknown. When the object has an enabled flag at +0 and a target
// at +0x30, clears the flag at +0x68 and stores the dword at +0x50 of the second
// parameter into the target's +0x1f8 (or -1 when the parameter is null). Does
// nothing when the target is null or the flag is clear.
struct IndexTarget {
    std::uint8_t Unknown00[0x1f8];
    std::int32_t Index_1f8;
};
static_assert(offsetof(IndexTarget, Index_1f8) == 0x1f8);

struct IndexSource {
    std::uint8_t Unknown00[0x50];
    std::int32_t Value_50;
};
static_assert(offsetof(IndexSource, Value_50) == 0x50);

struct IndexHolder {
    std::uint8_t Enabled_00;
    std::uint8_t Unknown01[0x30 - 0x01];
    IndexTarget* Target_30;
    std::uint8_t Unknown38[0x68 - 0x38];
    std::uint8_t Flag_68;
};
static_assert(offsetof(IndexHolder, Target_30) == 0x30);
static_assert(offsetof(IndexHolder, Flag_68) == 0x68);

void Store_Target_Index_Field(void* self_void, void* source_void) {
    auto* self = static_cast<IndexHolder*>(self_void);
    IndexTarget* target = self->Target_30;
    if (target == nullptr || self->Enabled_00 == 0) {
        return;
    }
    self->Flag_68 = 0;
    if (source_void == nullptr) {
        target->Index_1f8 = -1;
        return;
    }
    target->Index_1f8 = static_cast<IndexSource*>(source_void)->Value_50;
}

// ---- 0x14044b420 -----------------------------------------------------------
// Original name unknown. When the object (second parameter) has a sub-object at
// +0x2a0, sets the flag bit through leaf::Set_Flag_Pair (0x140264c80) and replaces
// the low bit of the byte at +0x3a2 with the flag. The first parameter is unused.
struct FlagOwner {
    std::uint8_t Unknown00[0x2a0];
    void* Sub_2a0;
    std::uint8_t Unknown2a8[0x3a2 - 0x2a8];
    std::uint8_t Flags_3a2;
};
static_assert(offsetof(FlagOwner, Sub_2a0) == 0x2a0);
static_assert(offsetof(FlagOwner, Flags_3a2) == 0x3a2);

void Set_Subobject_Flag(void*, void* self_void, std::uint8_t flag) {
    auto* self = static_cast<FlagOwner*>(self_void);
    if (self == nullptr || self->Sub_2a0 == nullptr) {
        return;
    }
    leaf::Set_Flag_Pair(self->Sub_2a0, flag);
    self->Flags_3a2 = static_cast<std::uint8_t>((self->Flags_3a2 & 0xfe) | flag);
}

// ---- 0x14044b470 -----------------------------------------------------------
// Original name unknown. For the object at +0x2a0 of the second parameter: looks
// up the named resource index in its hierarchy model (game::Get_Hierarchy_Model,
// then leaf::Find_Resource_Name_Index_BS), and when that index yields a record
// (leaf::Pair16_Value_At) sets its flag bit at +0x30; the object's byte at +0x3a2
// is set the same way. Nothing changes when any step returns null or -1.
struct PairValueFlags {
    std::uint8_t Unknown00[0x30];
    std::uint8_t Flags_30;
};
static_assert(offsetof(PairValueFlags, Flags_30) == 0x30);

void Set_Named_Resource_Flag(void*, void* self_void, std::uint8_t flag, const char* name) {
    auto* self = static_cast<FlagOwner*>(self_void);
    if (self == nullptr || self->Sub_2a0 == nullptr) {
        return;
    }
    void* hierarchy = game::Get_Hierarchy_Model(self->Sub_2a0);
    if (hierarchy == nullptr) {
        return;
    }
    const std::uint32_t index = leaf::Find_Resource_Name_Index_BS(hierarchy, name);
    if (index == 0xffffffffu) {
        return;
    }
    auto* value = static_cast<PairValueFlags*>(leaf::Pair16_Value_At(hierarchy, static_cast<std::int32_t>(index)));
    if (value == nullptr) {
        return;
    }
    value->Flags_30 = static_cast<std::uint8_t>((value->Flags_30 & 0xfe) | flag);
    self->Flags_3a2 = static_cast<std::uint8_t>((self->Flags_3a2 & 0xfe) | flag);
}

// ---- 0x14044b500 -----------------------------------------------------------
// Original name unknown. When the second parameter is non-null and differs from
// the target at +0x30, stores it there. If the byte at +1 is set, clears the
// dword at +0x58; otherwise stores four flags at +0x58..+0x5b from globals:
// byte 0x140b2a5f9, (dword 0x140b2c198 != 0), (byte 0x140b28d63 == 0) and
// (byte 0x140b28d60 == 0). The globals are read at run time.
struct RefreshOwner {
    std::uint8_t Unknown00[0x1];
    std::uint8_t Suppressed_01;
    std::uint8_t Unknown02[0x30 - 0x02];
    void* Target_30;
    std::uint8_t Unknown38[0x58 - 0x38];
    std::uint8_t Flags_58[4];
};
static_assert(offsetof(RefreshOwner, Suppressed_01) == 0x1);
static_assert(offsetof(RefreshOwner, Target_30) == 0x30);
static_assert(offsetof(RefreshOwner, Flags_58) == 0x58);

void Set_Target_And_Refresh_Flags(void* self_void, void* target) {
    auto* self = static_cast<RefreshOwner*>(self_void);
    if (target == nullptr || self->Target_30 == target) {
        return;
    }
    self->Target_30 = target;
    if (self->Suppressed_01 != 0) {
        // The original stores a zero dword over the four flags.
        for (std::uint8_t& flag : self->Flags_58) {
            flag = 0;
        }
        return;
    }
    self->Flags_58[0] = *engine::ui::Command_Bar_Field<std::uint8_t,0x2699>();
    self->Flags_58[1] = *engine::ui::Input_Disable_Count_Field<std::uint32_t>() != 0 ? 1 : 0;
    self->Flags_58[2] = *engine::ui::Command_Bar_Field<std::uint8_t,0xe03>() == 0 ? 1 : 0;
    self->Flags_58[3] = *engine::ui::Command_Bar_Field<std::uint8_t,0xe00>() == 0 ? 1 : 0;
}

// ---- 0x14044bfc0 -----------------------------------------------------------
// Original name unknown. When enabled (byte at +0) and the target at +0x30 is
// non-null, calls vtable slot 61 (+0x1e8) of the target, which returns an object
// whose dword at +0x14 is read. Stores the two float arguments at +0x70 and +0x78,
// that dword at +0x74, zero at +0x7c and 1 at +0x80. The class of the target is
// not recovered; the slot is read from its vtable. The floats are the second and
// third parameters (xmm1 and xmm2).
struct ReportedValue {
    std::uint8_t Unknown00[0x14];
    std::uint32_t Dword_14;
};
static_assert(offsetof(ReportedValue, Dword_14) == 0x14);

struct FloatRecordOwner {
    std::uint8_t Enabled_00;
    std::uint8_t Unknown01[0x30 - 0x01];
    void* Target_30;
    std::uint8_t Unknown38[0x70 - 0x38];
    float Float_70;
    std::uint32_t Dword_74;
    float Float_78;
    std::uint32_t Dword_7c;
    std::uint8_t Flag_80;
};
static_assert(offsetof(FloatRecordOwner, Target_30) == 0x30);
static_assert(offsetof(FloatRecordOwner, Float_70) == 0x70);
static_assert(offsetof(FloatRecordOwner, Flag_80) == 0x80);

void Store_Float_Pair_With_Target_Field(void* self_void, float first, float second) {
    auto* self = static_cast<FloatRecordOwner*>(self_void);
    void* target = self->Target_30;
    if (target == nullptr || self->Enabled_00 == 0) {
        return;
    }
    void** vtable = *static_cast<void***>(target);
    auto get_value = reinterpret_cast<void* (*)(void*)>(vtable[61]);
    auto* value = static_cast<ReportedValue*>(get_value(target));
    self->Float_70 = first;
    self->Float_78 = second;
    self->Dword_74 = value->Dword_14;
    self->Dword_7c = 0;
    self->Flag_80 = 1;
}

// ---- 0x14044c770 -----------------------------------------------------------
// Original name unknown. Stores the 3-dword vector at +0x5c, sets the flag at
// +0x69 and sets the index at +0x6c to -1, or to the dword at +0x50 of the third
// parameter when that is non-null.
struct VectorIndexRecord {
    std::uint8_t Unknown00[0x5c];
    DwordVec3 Vector_5c;
    std::uint8_t Unknown68;
    std::uint8_t Flag_69;
    std::uint8_t Unknown6a[0x6c - 0x6a];
    std::int32_t Index_6c;
};
static_assert(offsetof(VectorIndexRecord, Vector_5c) == 0x5c);
static_assert(offsetof(VectorIndexRecord, Flag_69) == 0x69);
static_assert(offsetof(VectorIndexRecord, Index_6c) == 0x6c);

void Init_Vector_Record_Index(void* self_void, const DwordVec3* vector, void* source_void) {
    auto* self = static_cast<VectorIndexRecord*>(self_void);
    self->Vector_5c = *vector;
    self->Index_6c = -1;
    self->Flag_69 = 1;
    if (source_void != nullptr) {
        self->Index_6c = static_cast<IndexSource*>(source_void)->Value_50;
    }
}

// ---- 0x140448e30 -----------------------------------------------------------
// Original name unknown. Resets an object that owns a buffer at +0x288. The
// buffer is freed with operator delete (0x140769c94) when bit 31 of the flags
// at +0x294 is clear, and with HeapFree on the process heap otherwise; the
// flags keep only bit 31. Also sets the byte at +0x29b to 1, clears the dwords
// at +0x290, +0x2b0, +0x2c8, +0x2e0, +0x2f8 and +0x310, and clears the two
// bytes at +0x29d.
using Get_Process_Heap_Fn = void* (*)();
using Heap_Free_Fn = std::int32_t (*)(void*, std::uint32_t, void*);

struct BufferObject {
    std::uint8_t Unknown00[0x288];
    void* Buffer_288;
    std::uint32_t Size_290;
    std::uint32_t Flags_294;
    std::uint8_t Unknown298[0x29b - 0x298];
    std::uint8_t Flag_29b;
    std::uint8_t Unknown29c;
    std::uint8_t Zero_29d[2];
    std::uint8_t Unknown29f[0x2b0 - 0x29f];
    std::uint32_t Dword_2b0;
    std::uint8_t Unknown2b4[0x2c8 - 0x2b4];
    std::uint32_t Dword_2c8;
    std::uint8_t Unknown2cc[0x2e0 - 0x2cc];
    std::uint32_t Dword_2e0;
    std::uint8_t Unknown2e4[0x2f8 - 0x2e4];
    std::uint32_t Dword_2f8;
    std::uint8_t Unknown2fc[0x310 - 0x2fc];
    std::uint32_t Dword_310;
};
static_assert(offsetof(BufferObject, Buffer_288) == 0x288);
static_assert(offsetof(BufferObject, Size_290) == 0x290);
static_assert(offsetof(BufferObject, Flags_294) == 0x294);
static_assert(offsetof(BufferObject, Flag_29b) == 0x29b);
static_assert(offsetof(BufferObject, Zero_29d) == 0x29d);
static_assert(offsetof(BufferObject, Dword_2b0) == 0x2b0);
static_assert(offsetof(BufferObject, Dword_2c8) == 0x2c8);
static_assert(offsetof(BufferObject, Dword_2e0) == 0x2e0);
static_assert(offsetof(BufferObject, Dword_2f8) == 0x2f8);
static_assert(offsetof(BufferObject, Dword_310) == 0x310);

void Free_Buffer_And_Reset_Object(void* self_void) {
    auto* self = static_cast<BufferObject*>(self_void);
    self->Flag_29b = 1;
    self->Dword_2b0 = 0;
    self->Dword_2c8 = 0;
    self->Dword_2e0 = 0;
    self->Dword_2f8 = 0;
    void* buffer = self->Buffer_288;
    if (buffer != nullptr) {
        if ((self->Flags_294 & 0x80000000u) == 0) {
            foundation::Deallocate(buffer);
        } else {
            void* heap = (*reimpl::at<Get_Process_Heap_Fn>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<Heap_Free_Fn>(reimpl::Import::KERNEL32_HeapFree))(heap, 0u, buffer);
        }
        self->Flags_294 &= 0x80000000u;
        self->Buffer_288 = nullptr;
        self->Size_290 = 0;
    }
    self->Dword_310 = 0;
    self->Zero_29d[0] = 0;
    self->Zero_29d[1] = 0;
}

}  // namespace

}  // namespace leaf_eo

void engine::tutorial::Reset_Object_Buffer(void* self) {
    leaf_eo::Free_Buffer_And_Reset_Object(self);
}

REIMPL_REPLACE(0x140431c20, leaf_eo::Find_First_Failing_Index);
REIMPL_REPLACE(0x140432760, leaf_eo::Get_Child_Value_90);
REIMPL_REPLACE(0x1404329c0, leaf_eo::Get_Entry_Object);
REIMPL_REPLACE(0x140436860, leaf_eo::Store_Entry_Position_Record);
REIMPL_REPLACE(0x14043ec10, leaf_eo::Init_String_Via_Global_Slot5);
REIMPL_REPLACE(0x140444500, leaf_eo::Item_Check_Passes);
REIMPL_REPLACE(0x140444520, leaf_eo::All_Items_Pass);
REIMPL_REPLACE(0x140444d90, leaf_eo::Begin_Owner_Action);
// Tutorial initialization registration is owned by game/story/tutorial_state.cpp.
REIMPL_REPLACE(0x14044aef0, leaf_eo::Store_Target_Index_Field);
REIMPL_REPLACE(0x14044b420, leaf_eo::Set_Subobject_Flag);
REIMPL_REPLACE(0x14044b470, leaf_eo::Set_Named_Resource_Flag);
REIMPL_REPLACE(0x14044b500, leaf_eo::Set_Target_And_Refresh_Flags);
REIMPL_REPLACE(0x14044bfc0, leaf_eo::Store_Float_Pair_With_Target_Field);
REIMPL_REPLACE(0x14044c770, leaf_eo::Init_Vector_Record_Index);
REIMPL_REPLACE(0x140448e30, leaf_eo::Free_Buffer_And_Reset_Object);
namespace leaf { void Store_Target_Index_Field_Entry(void* self, void* source) { leaf_eo::Store_Target_Index_Field(self, source); } }  // 0x14044aef0
namespace leaf { void Set_Subobject_Flag_Entry(void* unused, void* self, std::uint8_t flag) { leaf_eo::Set_Subobject_Flag(unused, self, flag); } }  // 0x14044b420
namespace leaf { void Set_Named_Resource_Flag_Entry(void* unused, void* self, std::uint8_t flag, const char* name) { leaf_eo::Set_Named_Resource_Flag(unused, self, flag, name); } }  // 0x14044b470
namespace leaf { void Store_Float_Pair_With_Target_Field_Entry(void* self, float first, float second) { leaf_eo::Store_Float_Pair_With_Target_Field(self, first, second); } }  // 0x14044bfc0
namespace leaf { void Init_Vector_Record_Index_Entry(void* self, const void* vector, void* source) { leaf_eo::Init_Vector_Record_Index(self, static_cast<const leaf_eo::DwordVec3*>(vector), source); } }  // 0x14044c770
namespace leaf {void Set_Target_And_Refresh_Flags_Entry(void* self,void* target){leaf_eo::Set_Target_And_Refresh_Flags(self,target);}}

namespace gameobject {
void* Fleet_Next_Path_Object(void* receiver,void* object) {
    return leaf_eo::Get_Entry_Object(receiver,object);
}
}
