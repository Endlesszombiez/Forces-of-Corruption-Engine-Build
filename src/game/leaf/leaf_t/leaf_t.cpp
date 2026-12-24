#include "game/config/game_constants.hpp"
#include "game/ai/perception_lifetime.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include <new>
// Leaf group t: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <windows.h>

#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_xo/leaf_api_xo.hpp"

namespace {

// ---- 0x140539040 ----------------------------------------------------------
// Original name unknown. For each set bit of `mask`, lowest bit first, it
// looks for the first entry of the pointer vector at owner+0x50 whose id (+0x20)
// equals the current bit value, and sets that entry's flag byte (+0x24) to 1.
// The bit value starts at 1 and is rotated left by one per step.
struct MarkedEntry {
    std::uint8_t Pad0[0x20];
    std::uint32_t Id_20;
    std::uint8_t Flag_24;
};
static_assert(offsetof(MarkedEntry, Id_20) == 0x20);
static_assert(offsetof(MarkedEntry, Flag_24) == 0x24);

struct MarkedEntryOwner {
    std::uint8_t Pad0[0x50];
    MarkedEntry** Begin_50;
    MarkedEntry** End_58;
};
static_assert(offsetof(MarkedEntryOwner, Begin_50) == 0x50);
static_assert(offsetof(MarkedEntryOwner, End_58) == 0x58);

void Mark_First_Entry_For_Each_Bit(void* self, std::uint32_t mask) {
    auto* owner = static_cast<MarkedEntryOwner*>(self);
    std::uint32_t bit_value = 1;
    while (mask != 0) {
        if ((mask & 1) != 0) {
            const auto count = static_cast<std::uint64_t>(owner->End_58 - owner->Begin_50);
            for (std::uint64_t i = 0; i < count; ++i) {
                MarkedEntry* entry = owner->Begin_50[i];
                if (entry->Id_20 == bit_value) {
                    entry->Flag_24 = 1;
                    break;
                }
            }
        }
        // rol(bit_value, 1): the high bit wraps around to bit 0.
        bit_value = (bit_value << 1) | (static_cast<std::int32_t>(bit_value) < 0 ? 1u : 0u);
        mask >>= 1;
    }
}
REIMPL_REPLACE(0x140539040, Mark_First_Entry_For_Each_Bit);

// ---- 0x14053bd80 ----------------------------------------------------------
// Original name unknown. The owner is a list whose sentinel is the address
// owner+8. Returns the value at +0x18 of the node referenced by owner+0x10, or
// null when that node is the sentinel (empty list).
struct ListNode {
    std::uint8_t Pad0[0x18];
    void* Value_18;
};
static_assert(offsetof(ListNode, Value_18) == 0x18);

struct ListOwner {
    std::uint8_t Pad0[0x10];
    ListNode* Link_10;
};
static_assert(offsetof(ListOwner, Link_10) == 0x10);




// ---- 0x14054f570 ----------------------------------------------------------
// Original name unknown. The owner holds a vector of 0x34-byte elements (begin
// at +0, end at +8). Returns the address of field +0xc of the last element, or
// the address of the global at 0x140b39370 when the vector is empty.
struct Element52 {
    std::uint8_t Head_00[0xc];
    std::uint8_t Tail_0c[0x28];
};
static_assert(sizeof(Element52) == 0x34);
static_assert(offsetof(Element52, Tail_0c) == 0xc);

struct Element52Vector {
    Element52* Begin_0;
    Element52* End_8;
};
static_assert(offsetof(Element52Vector, End_8) == 0x8);

void* Vector52_Last_Tail_Or_Global(void* self) {
    auto* vec = static_cast<Element52Vector*>(self);
    const auto count = static_cast<std::intptr_t>(vec->End_8 - vec->Begin_0);
    if (count != 0) {
        return reinterpret_cast<std::uint8_t*>(&vec->Begin_0[count - 1]) + offsetof(Element52, Tail_0c);
    }
    return reimpl::at<void>(0x140b39370);
}
REIMPL_REPLACE(0x14054f570, Vector52_Last_Tail_Or_Global);

// ---- 0x1405566a0 and 0x140556710 -----------------------------------------
// Both work on a vector of 12-byte records at owner+0xf8 (begin) and +0x100
// (end); the original copies one record out through 0x140559350 (out, source).
struct Record12 {
    std::uint32_t A_0;
    std::uint32_t B_4;
    std::uint32_t C_8;
};
static_assert(sizeof(Record12) == 12);

struct Record12Table {
    std::uint8_t Pad0[0xf8];
    Record12* Begin_f8;
    Record12* End_100;
    std::uint8_t Pad108[0x8];
    std::uint32_t Index_110;
    Record12 Default_114;   // used when Index_110 is not below the count
};
static_assert(offsetof(Record12Table, Begin_f8) == 0xf8);
static_assert(offsetof(Record12Table, End_100) == 0x100);
static_assert(offsetof(Record12Table, Index_110) == 0x110);
static_assert(offsetof(Record12Table, Default_114) == 0x114);

// Original name unknown. Copies the record at index Index_110, or the embedded
// default record when the index is out of range, into `out`; returns `out`.
void* Record12_Copy_Current_Or_Default(void* self, void* out) {
    auto* table = static_cast<Record12Table*>(self);
    const auto count = static_cast<std::uint64_t>(table->End_100 - table->Begin_f8);
    const auto index = static_cast<std::uint64_t>(table->Index_110);
    const Record12* source = index < count ? &table->Begin_f8[index] : &table->Default_114;
    leaf::Rotate_Offset_By_Heading_BX(self, out, source);
    return out;
}
REIMPL_REPLACE(0x1405566a0, Record12_Copy_Current_Or_Default);

// Original name unknown. Copies record `index` into `out` through 0x140559350
// when index is below the count; otherwise zeroes `out` and returns it.
void* Record12_Copy_At_Index_Or_Zero(void* self, void* out, std::uint32_t index) {
    auto* table = static_cast<Record12Table*>(self);
    const auto count = static_cast<std::uint64_t>(table->End_100 - table->Begin_f8);
    if (static_cast<std::uint64_t>(index) < count) {
        leaf::Rotate_Offset_By_Heading_BX(self, out, &table->Begin_f8[index]);
        return out;
    }
    auto* record = static_cast<Record12*>(out);
    record->A_0 = 0;
    record->B_4 = 0;
    record->C_8 = 0;
    return out;
}
REIMPL_REPLACE(0x140556710, Record12_Copy_At_Index_Or_Zero);

// ---- 0x1405567e0 ----------------------------------------------------------
// Original name unknown. Searches the vector of 0x70-byte records at
// owner+0x138 (begin) and +0x140 (end) from the last record back to the first
// for one whose key (int32 at +0x48) equals `key`. Returns that record or null.
// (The neighbouring routine at 0x140556780 is the same search with the key at
// +0x4c; it is not in this group.)
struct KeyedRecord {
    std::uint8_t Pad0[0x48];
    std::int32_t Key_48;
    std::uint8_t Tail_4c[0x70 - 0x4c];
};
static_assert(sizeof(KeyedRecord) == 0x70);
static_assert(offsetof(KeyedRecord, Key_48) == 0x48);

struct KeyedRecordOwner {
    std::uint8_t Pad0[0x138];
    KeyedRecord* Begin_138;
    KeyedRecord* End_140;
};
static_assert(offsetof(KeyedRecordOwner, End_140) == 0x140);

void* Keyed_Record_Find_From_Back(void* self, std::int32_t key) {
    auto* owner = static_cast<KeyedRecordOwner*>(self);
    // The count is truncated to 32 bits, as in the original (uint).
    auto index = static_cast<std::uint32_t>(owner->End_140 - owner->Begin_138);
    while (index != 0) {
        index -= 1;
        if (owner->Begin_138[index].Key_48 == key) {
            return &owner->Begin_138[index];
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x1405567e0, Keyed_Record_Find_From_Back);

// ---- 0x14059efa0 ----------------------------------------------------------
// Original name unknown. The handle points at a table whose first field is an
// item-table object: pointer array at +0, signed byte count at +0x28. Returns
// true when `value` is one of the first `count` items.
struct ItemTable {
    void** Items_0;
    std::uint8_t Pad8[0x20];
    std::int8_t Count_28;
};
static_assert(offsetof(ItemTable, Count_28) == 0x28);

struct ItemTableHandle {
    ItemTable* Table_0;
};

bool Item_Table_Contains_Value(void* handle, void* value) {
    auto* holder = static_cast<ItemTableHandle*>(handle);
    if (value == nullptr) {
        return false;
    }
    ItemTable* table = holder->Table_0;
    if (table == nullptr) {
        return false;
    }
    void** items = table->Items_0;
    if (items == nullptr) {
        return false;
    }
    // The count is a signed char; non-positive counts give false.
    const std::int8_t count = table->Count_28;
    for (std::int8_t i = 0; i < count; ++i) {
        if (items[i] == value) {
            if (i != -1) {
                return true;
            }
            break;
        }
    }
    return false;
}
REIMPL_REPLACE(0x14059efa0, Item_Table_Contains_Value);

// ---- 0x1405c46a0 ----------------------------------------------------------
// Original name unknown; a constructor-like routine with no vtable store. It
// zeroes three pointers at +0, +8, +0x10, copy-constructs the 0x34-byte element
// vector at +0x18 from its second argument (0x14054e4e0), zeroes +0x60, +0x68
// and +0x6c, then shrinks the pointer vector at +0 to the element count of the
// copied vector through 0x1405c5ef0. Returns the object.
struct Ctor46Object {
    void* Ptr_0;
    void* Ptr_8;
    void* Ptr_10;
    Element52* Begin_18;
    Element52* End_20;
    void* Cap_28;
    std::uint8_t Pad30[0x30];
    void* Ptr_60;
    std::uint32_t Dword_68;
    std::uint16_t Word_6c;
};
static_assert(offsetof(Ctor46Object, Begin_18) == 0x18);
static_assert(offsetof(Ctor46Object, End_20) == 0x20);
static_assert(offsetof(Ctor46Object, Ptr_60) == 0x60);
static_assert(offsetof(Ctor46Object, Dword_68) == 0x68);
static_assert(offsetof(Ctor46Object, Word_6c) == 0x6c);

void* Ctor46_Copy_Vector52_And_Count(void* self, const void* source) {
    auto* object = static_cast<Ctor46Object*>(self);
    object->Ptr_0 = nullptr;
    object->Ptr_8 = nullptr;
    object->Ptr_10 = nullptr;
    new (&object->Begin_18) LocomotorSubObject(*static_cast<const LocomotorSubObject*>(source));
    object->Ptr_60 = nullptr;
    object->Dword_68 = 0;
    object->Word_6c = 0;
    // The original truncates the element count to 32 bits (mov edx, edx).
    const auto count = static_cast<std::uint32_t>(object->End_20 - object->Begin_18);
    leaf::Float2_Vector_Resize_Filled(self, static_cast<std::uint64_t>(count));
    return self;
}
REIMPL_REPLACE(0x1405c46a0, Ctor46_Copy_Vector52_And_Count);

// ---- 0x1405c89d0 ----------------------------------------------------------
// Original name unknown. Copy-assigns a 0x48-byte record (no vtable) and
// returns the destination.
struct Record48 {
    std::uint32_t Words_00[12];
    std::uint64_t Qword_30;
    std::uint32_t Dword_38;
    std::uint64_t Qword_40;
};
static_assert(sizeof(Record48) == 0x48);
static_assert(offsetof(Record48, Qword_30) == 0x30);
static_assert(offsetof(Record48, Dword_38) == 0x38);
static_assert(offsetof(Record48, Qword_40) == 0x40);

void* Record48_Copy(void* destination, const void* source) {
    auto* dst = static_cast<Record48*>(destination);
    const auto* src = static_cast<const Record48*>(source);
    for (int i = 0; i < 12; ++i) {
        dst->Words_00[i] = src->Words_00[i];
    }
    dst->Qword_30 = src->Qword_30;
    dst->Dword_38 = src->Dword_38;
    dst->Qword_40 = src->Qword_40;
    return destination;
}
REIMPL_REPLACE(0x1405c89d0, Record48_Copy);

// ---- 0x1405d1d30 ----------------------------------------------------------
// Original name unknown. Returns the radius of the object plus a term that
// converts a ratio of two helper values to degrees (360 / (2 * pi)) and scales
// it by the float constant at 0x140b16c44. Constants 0x140b16c30 and
// 0x140b16c44 live in .bss and are read at run time; pi and 2.0 and 360.0 are
// the .rdata doubles at 0x14086b828, 0x140854f38 and 0x1408a3568.
struct RadiusObject {
    std::uint8_t Pad0[0x298];
    void* Helper_298;
};
static_assert(offsetof(RadiusObject, Helper_298) == 0x298);

float Radius_Plus_Angle_Term(void* self) {
    auto* object = static_cast<RadiusObject*>(self);
    const float radius = collision::Collision_Object_Radius(self);
    const float scaled = radius * *engine::config::Game_Constants_Field<float,0x1430>();
    const float denominator = leaf::Scaled_Field_38C_By_Mode(object->Helper_298);
    const float numerator = collision::Collision_Type_Speed(object->Helper_298, self);
    const float ratio = numerator / denominator;
    constexpr double kPi = 3.141592653589793;
    constexpr double kDegrees = 360.0;
    constexpr double kTwo = 2.0;
    const double degrees_per_radian = kDegrees / (kPi * kTwo);
    const double term_d = degrees_per_radian * static_cast<double>(ratio) *
                          static_cast<double>(*engine::config::Game_Constants_Field<float,0x1444>());
    return scaled + static_cast<float>(term_d);
}
REIMPL_REPLACE(0x1405d1d30, Radius_Plus_Angle_Term);

// ---- 0x1405d7a00 ----------------------------------------------------------
// Original name unknown. When the owner's flag byte (+0x30) is set: clears the
// output pointer vector, then if the owner's pointer vector is not empty
// forwards its element at the stored index (clamped to the last element)
// through 0x1406b0e50 together with the second argument, the output vector
// and the index, returning that call's result.
struct IndexedPointerOwner {
    void** Begin_0;
    void** End_8;
    std::uint8_t Pad10[0x8];
    std::uint32_t Index_18;
    std::uint8_t Pad1c[0x14];
    std::uint8_t Flag_30;
};
static_assert(offsetof(IndexedPointerOwner, Index_18) == 0x18);
static_assert(offsetof(IndexedPointerOwner, Flag_30) == 0x30);

struct PointerVectorOut {
    void** Begin_0;
    void** End_8;
};

std::uint64_t Indexed_Pointer_Forward(void* self, std::uintptr_t argument, void* out) {
    auto* owner = static_cast<IndexedPointerOwner*>(self);
    if (owner->Flag_30 == 0) {
        return 0;
    }
    auto* output = static_cast<PointerVectorOut*>(out);
    if (output->End_8 != output->Begin_0) {
        output->End_8 = output->Begin_0;
    }
    const auto count = static_cast<std::uint64_t>(owner->End_8 - owner->Begin_0);
    if (count == 0) {
        return 0;
    }
    std::uint32_t index = owner->Index_18;
    if (count <= index) {
        index = static_cast<std::uint32_t>(count - 1);
    }
    // Tail jump with r8 = out and r9 = index still set (0x1406b0e50 forwards
    // them to 0x1406b0e60, which fills `out`).
    return statics::Forward_To_Field<0x18, 0x1406b0e60>(owner->Begin_0[index], argument,
                                                         reinterpret_cast<std::uintptr_t>(out), index);
}
REIMPL_REPLACE(0x1405d7a00, Indexed_Pointer_Forward);

// ---- 0x14060eba0 ----------------------------------------------------------
// Original name unknown. Allocates a 0x820-byte record through 0x14060ebd0,
// copies the three int32 values of its argument into the record at +0x28,
// +0x2c and +0x30, and returns the record (rax from the allocation is kept).
struct Triple12 {
    std::uint32_t X_0;
    std::uint32_t Y_4;
    std::uint32_t Z_8;
};
static_assert(sizeof(Triple12) == 12);

struct Record820 {
    std::uint8_t Pad0[0x28];
    std::uint32_t A_28;
    std::uint32_t B_2c;
    std::uint32_t C_30;
    std::uint8_t Rest_34[0x820 - 0x34];
};
static_assert(sizeof(Record820) == 0x820);
static_assert(offsetof(Record820, A_28) == 0x28);
static_assert(offsetof(Record820, C_30) == 0x30);

void* Create_Record820_From_Triple(const void* triple) {
    const auto* input = static_cast<const Triple12*>(triple);
    auto* record = static_cast<Record820*>(static_cast<void*>(leaf::New_Position_Wrapper_XO(std::uint32_t{0x820})));
    record->A_28 = input->X_0;
    record->B_2c = input->Y_4;
    record->C_30 = input->Z_8;
    return record;
}
REIMPL_REPLACE(0x14060eba0, Create_Record820_From_Triple);

// ---- 0x140647b90 ----------------------------------------------------------
// Original name unknown. Copies a 0x64-byte record (no vtable): the 16 bytes
// at +0x10, the dwords at +0x8, +0x20, +0x24, +0x28, then the sub-object at
// +0x30 through 0x14029b2c0 (the size 0x18 is inferred from the field at 0x48),
// then seven dwords at +0x48 to +0x60. Returns the destination.
struct Record100 {
    std::uint8_t Pad0[8];
    std::uint32_t Dword_08;
    std::uint8_t Pad0c[4];
    std::uint32_t Words_10[4];
    std::uint32_t Dword_20;
    std::uint32_t Dword_24;
    std::uint32_t Dword_28;
    std::uint8_t Pad2c[4];
    std::uint8_t Sub_30[0x18];
    std::uint32_t Dwords_48[7];
};
static_assert(offsetof(Record100, Dword_08) == 0x8);
static_assert(offsetof(Record100, Words_10) == 0x10);
static_assert(offsetof(Record100, Dword_28) == 0x28);
static_assert(offsetof(Record100, Sub_30) == 0x30);
static_assert(offsetof(Record100, Dwords_48) == 0x48);
static_assert(sizeof(Record100) == 0x64);

void* Record100_Copy(void* destination, const void* source) {
    auto* dst = static_cast<Record100*>(destination);
    const auto* src = static_cast<const Record100*>(source);
    for (int i = 0; i < 4; ++i) {
        dst->Words_10[i] = src->Words_10[i];
    }
    dst->Dword_08 = src->Dword_08;
    dst->Dword_20 = src->Dword_20;
    dst->Dword_24 = src->Dword_24;
    dst->Dword_28 = src->Dword_28;
    leaf::Assign_Dword_Vector_BT(static_cast<void*>(dst->Sub_30), static_cast<const void*>(src->Sub_30));
    for (int i = 0; i < 7; ++i) {
        dst->Dwords_48[i] = src->Dwords_48[i];
    }
    return destination;
}
REIMPL_REPLACE(0x140647b90, Record100_Copy);

// ---- 0x14064c250 ----------------------------------------------------------
// Original name unknown; the constructor of a class whose RTTI name is
// ServicedAISystemClass (vtable 0x1408b3f40, not declared in src yet). Runs the
// base constructor 0x1405f6520 first, then stores the argument at +0x28, the
// vtable pointer and zero at +0x30. Returns the object.
struct ServicedAIObject {
    void* Vptr_0;
    std::uint8_t Pad8[0x20];
    void* Arg_28;
    std::uint32_t Dword_30;
};
static_assert(offsetof(ServicedAIObject, Arg_28) == 0x28);
static_assert(offsetof(ServicedAIObject, Dword_30) == 0x30);

void* Construct_ServicedAI_Object(void* self, void* argument) {
    auto* object = static_cast<ServicedAIObject*>(self);
    leaf::Construct_AIDiagnostics_Object21(self);
    object->Arg_28 = argument;
    engine::ai::Install_Serviced_Table(self);
    object->Dword_30 = 0;
    return self;
}
REIMPL_REPLACE(0x14064c250, Construct_ServicedAI_Object);

// ---- 0x1406c00c0 ----------------------------------------------------------
// Original name unknown. Resolves the target of an object: null in gives null;
// if the list at +0x958 (count at +0x960) is not empty, returns the value at +8
// of its first entry; else if the list at +0x978 (count at +0x980) is not
// empty, the same from that list; otherwise the object itself.
struct TargetSlot {
    std::uint8_t Pad0[8];
    void* Value_8;
};
static_assert(offsetof(TargetSlot, Value_8) == 0x8);

struct TargetOwner {
    std::uint8_t Pad0[0x958];
    TargetSlot* First_958;
    std::int32_t Count_960;
    std::uint8_t Pad964[0x978 - 0x964];
    TargetSlot* First_978;
    std::int32_t Count_980;
};
static_assert(offsetof(TargetOwner, First_958) == 0x958);
static_assert(offsetof(TargetOwner, Count_960) == 0x960);
static_assert(offsetof(TargetOwner, First_978) == 0x978);
static_assert(offsetof(TargetOwner, Count_980) == 0x980);

void* Resolve_Target_Or_Self(void* self) {
    if (self == nullptr) {
        return nullptr;
    }
    auto* owner = static_cast<TargetOwner*>(self);
    if (owner->Count_960 > 0) {
        return owner->First_958->Value_8;
    }
    if (owner->Count_980 > 0) {
        return owner->First_978->Value_8;
    }
    return self;
}
REIMPL_REPLACE(0x1406c00c0, Resolve_Target_Or_Self);

}  // namespace

// Used by other groups through leaf_api_t.hpp.
// Original name unknown. Returns the byte at owner+0xe0+index (indices 0..0xc),
// or 1 for larger indices.
std::uint32_t leaf::Byte_Table_Lookup_Or_One(void* owner, std::uint32_t index) {
    struct FlagTable {
        std::uint8_t Pad0[0xe0];
        std::uint8_t Entries_e0[0xd];
    };
    static_assert(offsetof(FlagTable, Entries_e0) == 0xe0);
    if (index > 0xc) {
        return 1;
    }
    return static_cast<std::uint32_t>(static_cast<FlagTable*>(owner)->Entries_e0[index]);
}
REIMPL_REPLACE(0x140565970, leaf::Byte_Table_Lookup_Or_One);

// Untyped entry point for other groups (leaf_api.hpp).
void leaf::Mark_First_Entry_For_Each_Bit(void* self, std::uint32_t mask) {
    ::Mark_First_Entry_For_Each_Bit(self, mask);
}

namespace leaf {
void* Vector52_Last_Tail_Or_Global(void* self) { return ::Vector52_Last_Tail_Or_Global(self); }
}

namespace leaf {
void* Keyed_Record_Find_From_Back(void* self, std::int32_t key) { return ::Keyed_Record_Find_From_Back(self,key); }
}

namespace leaf {
void* Construct_ServicedAI_Object(void* self,void* argument) { return ::Construct_ServicedAI_Object(self,argument); }
}
namespace leaf { void* Record12_Copy_Current_Or_Default_Entry(void* self, void* out) { return Record12_Copy_Current_Or_Default(self, out); } }  // 0x1405566a0
namespace leaf {
void* Record12_Copy_At_Index_Or_Zero(void* self, void* out, std::uint32_t index) { return ::Record12_Copy_At_Index_Or_Zero(self, out, index); }
}  // 0x140556710
namespace leaf { void* Create_Record820_From_Triple_Entry(const void* triple) { return ::Create_Record820_From_Triple(triple); } }  // 0x14060eba0
namespace leaf { void* Resolve_Target_Or_Self_Entry(void* self) { return ::Resolve_Target_Or_Self(self); } }  // 0x1406c00c0
namespace leaf { void* Record100_Copy_Entry(void* destination, const void* source) { return ::Record100_Copy(destination, source); } }  // 0x140647b90
namespace leaf { float Radius_Plus_Angle_Term_KT_Entry(void* self) { return ::Radius_Plus_Angle_Term(self); } } // 0x1405d1d30

namespace leaf {
void* Copy_Ellipse_Query_Record_T(void* destination,const void* source) {
    return ::Record48_Copy(destination,source);
}
}

namespace leaf {
void* Construct_Path_Cursor_T(void* self,const void* source) {return ::Ctor46_Copy_Vector52_And_Count(self,source);}
}
