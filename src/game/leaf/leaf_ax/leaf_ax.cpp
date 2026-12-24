#include "game/modes/mode_vectors.hpp"
#include "game/modes/mode_dispatch.hpp"
#include "game/ai/player_lifetime.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/foundation/string_case.hpp"
// Leaf group ax: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include "game/foundation/byte_memory.hpp"
#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ax/leaf_api_ax.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_ae/leaf_api_ae.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"

namespace {

// Global frame object pointer at 0x140b15418; its int32 at +0x10 is the base
// value, and 0 is used while the pointer is null.
struct FrameObject {
    std::uint8_t Pad0[0x10];
    std::int32_t Base_10;
};
static_assert(offsetof(FrameObject, Base_10) == 0x10);

std::int32_t Frame_Base_Value() {
    FrameObject* frame = *engine::modes::Manager_Field<FrameObject*,0x38>();
    return frame == nullptr ? 0 : frame->Base_10;
}

// ---- 0x14048f550 -----------------------------------------------------------
// Original name unknown. Pointer list with a count at +0x10 and an item array
// at +0x8; each item has an int32 key at +0xb8. Returns the first item whose
// key matches, or null.
struct PointerListOwner {
    std::uint8_t Pad0[0x8];
    void** Items_8;
    std::int32_t Count_10;
};
static_assert(offsetof(PointerListOwner, Items_8) == 0x8);
static_assert(offsetof(PointerListOwner, Count_10) == 0x10);

struct KeyedItemB8 {
    std::uint8_t Pad0[0xb8];
    std::int32_t Key_b8;
};
static_assert(offsetof(KeyedItemB8, Key_b8) == 0xb8);

void* Find_Entry_By_Key_B8(void* self, std::int32_t key) {
    auto* list = static_cast<PointerListOwner*>(self);
    for (std::int32_t i = 0; i < list->Count_10; ++i) {
        void* item = list->Items_8[i];
        if (static_cast<KeyedItemB8*>(item)->Key_b8 == key) {
            return item;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x14048f550, Find_Entry_By_Key_B8);

// ---- 0x14048fc50 -----------------------------------------------------------
// Original name unknown. Stores the int32 at +0x48 of a record, then copies a
// wide string into the string at +0x50 unless the source is the string itself.
// The string copy is the original tail call 0x1400228a0 (assign of ptr, len);
// the source is read as a std::wstring object: inline buffer when the capacity
// at +0x18 is below 8, heap pointer at +0 otherwise, length at +0x10.
struct WStringObject {
    void* Data_0;
    std::uint8_t Pad8[8];
    std::uint64_t Size_10;
    std::uint64_t Capacity_18;
};
static_assert(offsetof(WStringObject, Size_10) == 0x10);
static_assert(offsetof(WStringObject, Capacity_18) == 0x18);

struct NameRecord50 {
    std::uint8_t Pad0[0x48];
    std::int32_t Value_48;
    std::uint8_t Pad4c[0x4];
    std::uint8_t Name_50[0x20];
};
static_assert(offsetof(NameRecord50, Value_48) == 0x48);
static_assert(offsetof(NameRecord50, Name_50) == 0x50);

std::uint64_t Set_Value48_And_Assign_Name50(void* self, std::int32_t value, void* source) {
    auto* record = static_cast<NameRecord50*>(self);
    record->Value_48 = value;
    void* destination = record->Name_50;
    if (destination == source) {
        return 0;  // rax is not set on this path
    }
    auto* src = static_cast<WStringObject*>(source);
    const void* chars = src->Capacity_18 > 7 ? src->Data_0 : static_cast<void*>(src);
    return reinterpret_cast<std::uint64_t>(leaf::Assign_Wide_Text_TC(destination, reinterpret_cast<const wchar_t *>(chars), src->Size_10));  // tail call
}
REIMPL_REPLACE(0x14048fc50, Set_Value48_And_Assign_Name50);

// ---- 0x140490780 -----------------------------------------------------------
// Original name unknown. Searches a list of 12-byte records (array at +0x18,
// count at +0x48) for the first record whose int32 at +0 equals the key.
// Returns the record's address, or null.
struct Record12 {
    std::int32_t Key_0;
    std::uint8_t Pad4[8];
};
static_assert(sizeof(Record12) == 12);

struct Record12List {
    std::uint8_t Pad0[0x18];
    Record12* Records_18;
    std::uint8_t Pad20[0x28];
    std::int32_t Count_48;
};
static_assert(offsetof(Record12List, Records_18) == 0x18);
static_assert(offsetof(Record12List, Count_48) == 0x48);

std::int32_t* Find_Record12_By_Key(void* self, std::int32_t key) {
    auto* list = static_cast<Record12List*>(self);
    for (std::int32_t i = 0; i < list->Count_48; ++i) {
        Record12* record = list->Records_18 + i;
        if (record->Key_0 == key) {
            return &record->Key_0;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x140490780, Find_Record12_By_Key);

// ---- 0x140491f30 -----------------------------------------------------------
// Original name unknown. Returns 0.0 when the object or its pointer at +0x158
// is null; otherwise tail-calls 0x1404914e0 (a clamped ratio over the frame
// counter) with that pointer. The first argument is unused by the original.
struct ObjectWithTarget158 {
    std::uint8_t Pad0[0x158];
    void* Target_158;
};
static_assert(offsetof(ObjectWithTarget158, Target_158) == 0x158);

float Ratio_Of_Object_Target_158([[maybe_unused]] void* ignored, void* object) {
    if (object == nullptr) {
        return 0.0f;
    }
    void* target = static_cast<ObjectWithTarget158*>(object)->Target_158;
    if (target == nullptr) {
        return 0.0f;
    }
    return static_cast<float>(leaf::Range_Fraction_Of_Global_Clamped(target));
}
REIMPL_REPLACE(0x140491f30, Ratio_Of_Object_Target_158);

// ---- 0x1404922d0 -----------------------------------------------------------
// Per-player land-mode records. The embedded vector owns an array of records.
struct VectorSubobject {
    void* VTable_0;
    void* Vector_8;
    std::int32_t ActiveCount_10;
    std::uint32_t Bits_14;  // VectorMax:31 (low bits) and IsAllocated:1 (bit 31)
};
static_assert(sizeof(VectorSubobject) == 0x18);

struct BombingRunVectorOwner {
    std::uint8_t Flag_0;
    std::uint8_t Pad1[7];
    std::uint64_t Field_8;
    std::int32_t Index_10;
    std::int32_t Field_14;
    VectorSubobject Vector_18;
};
static_assert(offsetof(BombingRunVectorOwner, Field_8) == 0x8);
static_assert(offsetof(BombingRunVectorOwner, Index_10) == 0x10);
static_assert(offsetof(BombingRunVectorOwner, Vector_18) == 0x18);

void* Init_Bombing_Run_Vector_Owner(void* self) {
    auto* owner = static_cast<BombingRunVectorOwner*>(self);
    owner->Vector_18 = {};
    engine::modes::Install_Vector_Table(&owner->Vector_18,engine::modes::Vector_Kind::Player_Runs);
    owner->Field_8 = 0;
    owner->Flag_0 = 0;
    owner->Field_14 = 0;
    owner->Index_10 = -1;
    return self;
}
REIMPL_REPLACE(0x1404922d0, Init_Bombing_Run_Vector_Owner);

// ---- 0x140497540 -----------------------------------------------------------
// Original name unknown. Entries of 24 bytes (begin and end pointers of a
// pointer array) selected by index 2 or 3. Returns 0.0 when the index is out
// of range or the array is empty (the byte count with the low 3 bits masked
// is zero); otherwise tail-calls 0x140498fd0 with the first element.
struct RangeEntry {
    void** Begin_0;
    void** End_8;
    std::uint8_t Pad10[8];
};
static_assert(sizeof(RangeEntry) == 0x18);

float Ratio_Of_Range_Entry_First(void* self, std::int32_t index) {
    if (static_cast<std::uint32_t>(index) - 2u > 1u) {
        return 0.0f;
    }
    auto* entries = static_cast<RangeEntry*>(self);
    const RangeEntry& entry = entries[index - 2];
    const std::uintptr_t bytes = reinterpret_cast<std::uintptr_t>(entry.End_8) -
                                 reinterpret_cast<std::uintptr_t>(entry.Begin_0);
    if ((bytes & ~std::uintptr_t{7}) == 0) {
        return 0.0f;
    }
    return static_cast<float>(leaf::Remaining_Ratio_Clamped(*entry.Begin_0));
}
REIMPL_REPLACE(0x140497540, Ratio_Of_Range_Entry_First);

// ---- 0x1404975b0 -----------------------------------------------------------
// Original name unknown. Counts the entries of the range selected by the
// owner's int32 at +0xa30 (index 2 or 3, else 0) whose back pointer at +8
// equals the owner.
struct OwnedEntry {
    std::uint8_t Pad0[8];
    void* Owner_8;
};
static_assert(offsetof(OwnedEntry, Owner_8) == 0x8);

struct RangeOwnerA30 {
    std::uint8_t Pad0[0xa30];
    std::int32_t Index_a30;
};
static_assert(offsetof(RangeOwnerA30, Index_a30) == 0xa30);

std::int32_t Count_Range_Entries_Owned_By(void* self, void* owner) {
    const std::int32_t index = static_cast<RangeOwnerA30*>(owner)->Index_a30;
    if (static_cast<std::uint32_t>(index) - 2u > 1u) {
        return 0;
    }
    auto* entries = static_cast<RangeEntry*>(self);
    const RangeEntry& entry = entries[index - 2];
    const std::ptrdiff_t count = entry.End_8 - entry.Begin_0;
    std::int32_t matches = 0;
    for (std::ptrdiff_t i = 0; i < count; ++i) {
        auto* item = static_cast<OwnedEntry*>(entry.Begin_0[i]);
        if (item->Owner_8 == owner) {
            ++matches;
        }
    }
    return matches;
}
REIMPL_REPLACE(0x1404975b0, Count_Range_Entries_Owned_By);

// ---- 0x140498ec0 -----------------------------------------------------------
// Original name unknown. Looks up the owner by the id at +0x20 in the global
// manager at 0x140a16fd0. When the owner exists and passes the 0x140289050
// flag test, returns (value at +0x1c minus the pair span at +0x14) / +0x10 *
// +0x28. Returns 0.0 on any early exit, including a zero or NaN difference.
struct RatioObject {
    std::uint8_t Pad0[0x10];
    float Divisor_10;
    leaf_h::IntSpan Span_14;
    float Value_1c;
    std::int32_t Id_20;
    std::uint8_t Pad24[0x4];
    float Scale_28;
};
static_assert(offsetof(RatioObject, Divisor_10) == 0x10);
static_assert(offsetof(RatioObject, Span_14) == 0x14);
static_assert(offsetof(RatioObject, Value_1c) == 0x1c);
static_assert(offsetof(RatioObject, Id_20) == 0x20);
static_assert(offsetof(RatioObject, Scale_28) == 0x28);

float Scaled_Ratio_Of_Object(void* self) {
    auto* obj = static_cast<RatioObject*>(self);
    void* owner = collision::Find_Owner_By_Index(collision::Owner_Manager(), obj->Id_20);
    if (owner == nullptr) {
        return 0.0f;
    }
    if ((leaf::Flag62_Zero_Or_Global_Byte(owner) & 0xffu) == 0) {
        return 0.0f;
    }
    const float span = static_cast<float>(leaf::Pair_Span_Over_Global_Divisor(&obj->Span_14));
    const float difference = obj->Value_1c - span;
    // ucomiss/jp: a NaN difference takes the divide path; only an ordered zero exits.
    if (difference == 0.0f) {
        return 0.0f;
    }
    return difference / obj->Divisor_10 * obj->Scale_28;
}
REIMPL_REPLACE(0x140498ec0, Scaled_Ratio_Of_Object);

// ---- 0x140498f70 -----------------------------------------------------------
// Original name unknown. Same owner lookup as Scaled_Ratio_Of_Object. Returns
// false when there is no owner. Returns true when the owner's flag test passes
// and the value at +0x1c is exactly zero; otherwise returns the result of
// 0x1404ad350 on the pair at +0x14.
bool Owner_Value_Zero_Or_Pair_Test(void* self) {
    auto* obj = static_cast<RatioObject*>(self);
    void* owner = collision::Find_Owner_By_Index(collision::Owner_Manager(), obj->Id_20);
    if (owner == nullptr) {
        return false;
    }
    if ((leaf::Flag62_Zero_Or_Global_Byte(owner) & 0xffu) != 0) {
        if (obj->Value_1c == 0.0f) {
            return true;
        }
    }
    return leaf_h::Span_Sum_Within_Global_Limit(&obj->Span_14);
}
REIMPL_REPLACE(0x140498f70, Owner_Value_Zero_Or_Pair_Test);

// ---- 0x140499070 -----------------------------------------------------------
// Original name unknown. Stores the span of the pair at +0x14 (0x1404ad310)
// into the float at +0x1c.
void Store_Pair_Span_At_1c(void* self) {
    auto* obj = static_cast<RatioObject*>(self);
    obj->Value_1c = static_cast<float>(leaf::Pair_Span_Over_Global_Divisor(&obj->Span_14));
}
REIMPL_REPLACE(0x140499070, Store_Pair_Span_At_1c);

// ---- 0x1404ab900 -----------------------------------------------------------
// Original name unknown. Applies a 3x4 affine transform (three rows of
// c0, c1, c2 and translation) to a point and stores the result. The stores are
// done in order, as the original does, so an output that aliases the input
// point is seen the same way.
struct Affine3x4 {
    float M00_0;
    float M01_4;
    float M02_8;
    float T03_c;
    float M10_10;
    float M11_14;
    float M12_18;
    float T13_1c;
    float M20_20;
    float M21_24;
    float M22_28;
    float T23_2c;
};
static_assert(sizeof(Affine3x4) == 0x30);

struct Vec3f {
    float X_0;
    float Y_4;
    float Z_8;
};
static_assert(sizeof(Vec3f) == 12);

void Transform_Point_Affine3x4(void* matrix, void* point, void* out) {
    const auto* m = static_cast<Affine3x4*>(matrix);
    const auto* p = static_cast<Vec3f*>(point);
    auto* o = static_cast<Vec3f*>(out);
    o->X_0 = m->M01_4 * p->Y_4 + m->M00_0 * p->X_0 + m->M02_8 * p->Z_8 + m->T03_c;
    o->Y_4 = m->M11_14 * p->Y_4 + m->M10_10 * p->X_0 + m->M12_18 * p->Z_8 + m->T13_1c;
    o->Z_8 = m->M21_24 * p->Y_4 + m->M20_20 * p->X_0 + m->M22_28 * p->Z_8 + m->T23_2c;
}
REIMPL_REPLACE(0x1404ab900, Transform_Point_Affine3x4);

// ---- 0x1404aceb0 -----------------------------------------------------------
// Original name unknown. Kinds 1 and 3 return true; kinds 2 and 4 return true
// when the int32 table at 0x140875d70 has a value other than 0x14 at the index;
// every other kind returns false.
bool Kind_Table_Check(std::int32_t index, std::uint32_t kind) {
    switch (kind) {
    case 1:
    case 3:
        return true;
    case 2:
    case 4:
        return reimpl::at<std::int32_t>(0x140875d70)[index] != 0x14;
    default:
        return false;
    }
}
REIMPL_REPLACE(0x1404aceb0, Kind_Table_Check);

// ---- 0x1404ad2a0 -----------------------------------------------------------
// Original name unknown. Returns 1.0 when the second int32 is zero. Otherwise
// returns (frame base minus the first int32) divided by the second int32.
struct Int32Pair {
    std::int32_t First_0;
    std::int32_t Second_4;
};
static_assert(offsetof(Int32Pair, Second_4) == 0x4);

float Pair_Ratio_Against_Frame_Base(void* self) {
    auto* pair = static_cast<Int32Pair*>(self);
    if (pair->Second_4 == 0) {
        return 1.0f;
    }
    const std::uint32_t difference = static_cast<std::uint32_t>(Frame_Base_Value()) -
                                     static_cast<std::uint32_t>(pair->First_0);
    return static_cast<float>(static_cast<std::int32_t>(difference)) /
           static_cast<float>(pair->Second_4);
}
REIMPL_REPLACE(0x1404ad2a0, Pair_Ratio_Against_Frame_Base);

// ---- 0x1404ad2e0 -----------------------------------------------------------
// Original name unknown. Returns (second - frame base + first) clamped to
// zero from below; the sum wraps as 32-bit arithmetic does.
std::int32_t Pair_Span_Against_Frame_Base_Clamped(void* self) {
    auto* pair = static_cast<Int32Pair*>(self);
    const std::uint32_t sum = static_cast<std::uint32_t>(pair->Second_4) -
                              static_cast<std::uint32_t>(Frame_Base_Value()) +
                              static_cast<std::uint32_t>(pair->First_0);
    const auto value = static_cast<std::int32_t>(sum);
    return value < 0 ? 0 : value;
}
REIMPL_REPLACE(0x1404ad2e0, Pair_Span_Against_Frame_Base_Clamped);

// ---- 0x1404ad4f0 -----------------------------------------------------------
// Original name unknown. Writes the flag dword 0x3fffff at +0, the two qword
// arguments at +8 and +0x10, and the dword argument at +0x18; returns self.
struct FlagsPointerRecord {
    std::uint32_t Flags_0;
    std::uint8_t Pad4[4];
    std::uint64_t A_8;
    std::uint64_t B_10;
    std::uint32_t C_18;
};
static_assert(offsetof(FlagsPointerRecord, A_8) == 0x8);
static_assert(offsetof(FlagsPointerRecord, B_10) == 0x10);
static_assert(offsetof(FlagsPointerRecord, C_18) == 0x18);

void* Init_Flags_Pointer_Record(void* self, std::uint64_t a, std::uint64_t b, std::uint32_t c) {
    auto* record = static_cast<FlagsPointerRecord*>(self);
    record->Flags_0 = 0x3fffff;
    record->A_8 = a;
    record->B_10 = b;
    record->C_18 = c;
    return self;
}
REIMPL_REPLACE(0x1404ad4f0, Init_Flags_Pointer_Record);

// ---- name tables (0x1404af240, 0x1404af2d0, 0x1404af380, 0x1404af410) ------
// Each owner holds an array of named entries (std::string at +0) with a count
// after it. The name is compared with _stricmp (0x140775fec); the first entry
// that compares equal is the match. The four routines differ only in the owner
// offsets, entry stride and the value they return.
template <class Entry>
std::int32_t Find_Name_Index(const Entry* entries, std::int32_t count, const std::string* key) {
    for (std::int32_t i = 0; i < count; ++i) {
        if (foundation::Compare_Case_Insensitive(entries[i].Name_0.c_str(), key->c_str()) == 0) {
            return i;
        }
    }
    return -1;
}

struct NameEntry30 {
    std::string Name_0;
    std::uint8_t Pad20[8];
    std::uint64_t Value_28;
};
static_assert(sizeof(NameEntry30) == 0x30);
static_assert(offsetof(NameEntry30, Value_28) == 0x28);

struct NameEntry28 {
    std::string Name_0;
    std::int32_t Value_20;
    std::uint8_t Pad24[4];
};
static_assert(sizeof(NameEntry28) == 0x28);
static_assert(offsetof(NameEntry28, Value_20) == 0x20);

struct NameTable1c0Owner {
    std::uint8_t Pad0[0x1c0];
    NameEntry30* Entries_1c0;
    std::int32_t Count_1c8;
};
static_assert(offsetof(NameTable1c0Owner, Entries_1c0) == 0x1c0);
static_assert(offsetof(NameTable1c0Owner, Count_1c8) == 0x1c8);

struct NameTable110Owner {
    std::uint8_t Pad0[0x110];
    NameEntry28* Entries_110;
    std::int32_t Count_118;
};
static_assert(offsetof(NameTable110Owner, Entries_110) == 0x110);
static_assert(offsetof(NameTable110Owner, Count_118) == 0x118);

struct NameTableE0Owner {
    std::uint8_t Pad0[0xe0];
    NameEntry28* Entries_e0;
    std::int32_t Count_e8;
};
static_assert(offsetof(NameTableE0Owner, Entries_e0) == 0xe0);
static_assert(offsetof(NameTableE0Owner, Count_e8) == 0xe8);

struct NameTableF8Owner {
    std::uint8_t Pad0[0xf8];
    NameEntry28* Entries_f8;
    std::int32_t Count_100;
};
static_assert(offsetof(NameTableF8Owner, Entries_f8) == 0xf8);
static_assert(offsetof(NameTableF8Owner, Count_100) == 0x100);

// Original name unknown. Returns the qword at +0x28 of the matching entry, or 0.
std::uint64_t Find_Name_Value_Qword_1c0(void* self, const std::string* key) {
    auto* owner = static_cast<NameTable1c0Owner*>(self);
    const std::int32_t index = Find_Name_Index(owner->Entries_1c0, owner->Count_1c8, key);
    if (index < 0) {
        return 0;
    }
    return owner->Entries_1c0[index].Value_28;
}
REIMPL_REPLACE(0x1404af240, Find_Name_Value_Qword_1c0);

// Original name unknown. Returns the int32 at +0x20 of the matching entry, or 5
// when no entry matches.
std::int32_t Find_Name_Value_Or_5_110(void* self, const std::string* key) {
    auto* owner = static_cast<NameTable110Owner*>(self);
    for (std::int32_t i = 0; i < owner->Count_118; ++i) {
        const char* search = key->c_str();
        const auto* entry = owner->Entries_110 + i;
        if (foundation::Compare_Case_Insensitive(entry->Name_0.c_str(), search) == 0) {
            return owner->Entries_110[i].Value_20;
        }
    }
    return 5;
}
REIMPL_REPLACE(0x1404af2d0, Find_Name_Value_Or_5_110);

// Original name unknown. Returns the int32 at +0x20 of the matching entry, or 0.
std::int32_t Find_Name_Value_Or_0_e0(void* self, const std::string* key) {
    auto* owner = static_cast<NameTableE0Owner*>(self);
    // The original checks the signed count before reading the table or key,
    // and resolves the search key before the current entry on every iteration.
    for (std::int32_t i = 0; i < owner->Count_e8; ++i) {
        const char* search = key->c_str();
        const auto* entry = owner->Entries_e0 + i;
        if (foundation::Compare_Case_Insensitive(entry->Name_0.c_str(), search) == 0) {
            return owner->Entries_e0[i].Value_20;
        }
    }
    return 0;
}
REIMPL_REPLACE(0x1404af380, Find_Name_Value_Or_0_e0);

// Original name unknown. Same as the 0xe0 table, with the owner's table at +0xf8.
std::int32_t Find_Name_Value_Or_0_f8(void* self, const std::string* key) {
    auto* owner = static_cast<NameTableF8Owner*>(self);
    for (std::int32_t i = 0; i < owner->Count_100; ++i) {
        const char* search = key->c_str();
        const auto* entry = owner->Entries_f8 + i;
        if (foundation::Compare_Case_Insensitive(entry->Name_0.c_str(), search) == 0) {
            return owner->Entries_f8[i].Value_20;
        }
    }
    return 0;
}
REIMPL_REPLACE(0x1404af410, Find_Name_Value_Or_0_f8);

// ---- 0x1404af810 -----------------------------------------------------------
// Original name unknown (AIPlayer-style object: the vtable at 0x1408761f8 is
// AIPlayerClass). Runs the base constructor 0x1405f6520, then stores the two
// 64-bit arguments at +0x28 and +0x30, clears four qwords at +0x38..+0x50 and
// sets the int32 at +0x58 to -1.
struct AIPlayerTail {
    void* VTable_0;
    std::uint8_t Pad8[0x20];
    std::uint64_t Arg_28;
    std::uint64_t Arg_30;
    std::uint64_t Zero_38;
    std::uint64_t Zero_40;
    std::uint64_t Zero_48;
    std::uint64_t Zero_50;
    std::int32_t Index_58;
};
static_assert(offsetof(AIPlayerTail, Arg_28) == 0x28);
static_assert(offsetof(AIPlayerTail, Arg_30) == 0x30);
static_assert(offsetof(AIPlayerTail, Zero_50) == 0x50);
static_assert(offsetof(AIPlayerTail, Index_58) == 0x58);

void* Construct_AIPlayer_Tail(void* self, std::uint64_t arg2, std::uint64_t arg3) {
    leaf::Construct_AIDiagnostics_Object21(self);
    auto* object = static_cast<AIPlayerTail*>(self);
    engine::ai::Install_AIPlayer_Table(self);
    object->Arg_28 = arg2;
    object->Arg_30 = arg3;
    object->Zero_38 = 0;
    object->Zero_40 = 0;
    object->Zero_48 = 0;
    object->Zero_50 = 0;
    object->Index_58 = -1;
    return self;
}
REIMPL_REPLACE(0x1404af810, Construct_AIPlayer_Tail);

// ---- 0x1404b1270 -----------------------------------------------------------
// Original name unknown (constructor of the class with vtable 0x1408762c0,
// GalacticModeClass). Runs the base constructor 0x14035a5e0, then sets the
// vtable and clears the fields listed below. The string-like field at +0x348 is
// an empty std::string (capacity 0xf at +0x360).
struct GalacticModeFields {
    std::uint8_t Pad0[0x320];
    std::uint64_t Zero_320;
    std::uint64_t Zero_328;
    std::uint64_t Zero_330;
    std::uint64_t Zero_338;
    std::uint8_t Flag_340;
    std::uint8_t Pad341[7];
    std::uint64_t Buffer_348;
    std::uint8_t Pad350[8];
    std::uint64_t Size_358;
    std::uint64_t Capacity_360;
    std::uint64_t Zero_368;
    std::int32_t One_370;
    std::uint32_t Mask_374;
};
static_assert(offsetof(GalacticModeFields, Zero_320) == 0x320);
static_assert(offsetof(GalacticModeFields, Flag_340) == 0x340);
static_assert(offsetof(GalacticModeFields, Buffer_348) == 0x348);
static_assert(offsetof(GalacticModeFields, Size_358) == 0x358);
static_assert(offsetof(GalacticModeFields, Capacity_360) == 0x360);
static_assert(offsetof(GalacticModeFields, Zero_368) == 0x368);
static_assert(offsetof(GalacticModeFields, One_370) == 0x370);
static_assert(offsetof(GalacticModeFields, Mask_374) == 0x374);

void* Construct_Galactic_Mode_Fields(void* self) {
    const auto* table=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data();
    leaf::Construct_Game_Mode_SR(self);
    auto* object = static_cast<GalacticModeFields*>(self);
    *static_cast<const void**>(self)=table;
    object->Zero_320 = 0;
    object->Zero_328 = 0;
    object->Zero_330 = 0;
    object->Zero_338 = 0;
    object->Buffer_348 = 0;
    object->Size_358 = 0;
    object->Zero_368 = 0;
    object->Flag_340 = 1;
    object->Capacity_360 = 0xf;
    object->One_370 = 1;
    object->Mask_374 = 0x3fffff;
    return self;
}
REIMPL_REPLACE(0x1404b1270, Construct_Galactic_Mode_Fields);

// ---- 0x1404b39e0 -----------------------------------------------------------
// Original name unknown (constructor of the class with vtable 0x140876658,
// EventQueueClass). Allocates a buffer of N int32 slots (N from the global at
// 0x140a16fb0, the byte count overflow-clamped to all ones) and zeroes it.
struct EventQueueFields {
    void* VTable_0;
    std::uint64_t Zero_8;
    std::uint64_t Zero_10;
    std::int32_t Zero_18;
    std::uint8_t Pad1c[4];
    void* Buffer_20;
};
static_assert(sizeof(EventQueueFields) == 0x28);
static_assert(offsetof(EventQueueFields, Buffer_20) == 0x20);

void* Construct_Event_Queue(void* self) {
    return events::Construct_Queue(self);
}
// Registration lives in events/queue.cpp.

// ---- 0x1404b3a50 -----------------------------------------------------------
// Original name unknown (destructor body of the class with vtable 0x140876658,
// EventQueueClass). Sets the vtable, frees the buffer at +0x20 and clears it.
void Destroy_Event_Queue_Body(void* self) {
    events::Destroy_Queue(self);
}
// Registration lives in events/queue.cpp.

}  // namespace

namespace leaf { void* Construct_AIPlayer_Tail(void* self, std::uint64_t arg2, std::uint64_t arg3) { return ::Construct_AIPlayer_Tail(self, arg2, arg3); } }  // 0x1404af810

namespace leaf { void* Construct_Event_Queue(void* self) { return ::Construct_Event_Queue(self); } }  // 0x1404b39e0
namespace leaf { float Ratio_Of_Object_Target_158_Entry(void* ignored, void* object) { return ::Ratio_Of_Object_Target_158(ignored, object); } }  // 0x140491f30
namespace leaf { void Destroy_Event_Queue_KQ_Entry(void* self) { Destroy_Event_Queue_Body(self); } }  // 0x1404b3a50

namespace leaf {void Transform_Point_Affine3x4_Entry(void* matrix,void* point,void* output){return ::Transform_Point_Affine3x4(matrix,point,output);}}

namespace leaf {void* Find_Entry_By_Key_B8_AX(void* self,std::int32_t key){return ::Find_Entry_By_Key_B8(self,key);}}
namespace leaf {std::int32_t Pair_Span_Against_Frame_Base_Clamped_AX(void* pair){return ::Pair_Span_Against_Frame_Base_Clamped(pair);}}

namespace leaf {float Production_Group_Progress_AX(void* self,std::int32_t group){return ::Ratio_Of_Range_Entry_First(self,group);}}

namespace engine::modes {void* Construct_Galactic_Mode(void* self){return ::Construct_Galactic_Mode_Fields(self);}}

namespace leaf {std::uint64_t Campaign_Start_Planet(void* config,const void* faction_name){return ::Find_Name_Value_Qword_1c0(config,static_cast<const std::string*>(faction_name));}}
namespace leaf {std::int32_t Income_Name_Value_AX(void* owner,const void* key){return ::Find_Name_Value_Or_0_e0(owner,static_cast<const std::string*>(key));}}
namespace leaf {std::int32_t Technology_Name_Value_AX(void* owner,const void* key){return ::Find_Name_Value_Or_0_f8(owner,static_cast<const std::string*>(key));}}
namespace leaf {std::int32_t Technology_Limit_Name_Value_AX(void* owner,const void* key){return ::Find_Name_Value_Or_5_110(owner,static_cast<const std::string*>(key));}}
