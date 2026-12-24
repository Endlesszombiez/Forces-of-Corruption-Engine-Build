#include "game/input/cursor_manager.hpp"
#include "game/render/direction_samples.hpp"
// Leaf group aq: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <limits>

#include "core/hook.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"

namespace {

// ---- layouts ----------------------------------------------------------------

// Two qwords: a Win32 handle followed by a second word that is cleared with it.
struct HandlePair {
    void* Handle_0;
    std::uint64_t Second_8;
};
static_assert(offsetof(HandlePair, Handle_0) == 0x0);
static_assert(offsetof(HandlePair, Second_8) == 0x8);

// Singly linked list node; the link is at +0x10.
struct ListNode {
    std::uint8_t Pad0[0x10];
    ListNode* Next_10;
};
static_assert(offsetof(ListNode, Next_10) == 0x10);

// Owner of a singly linked list whose head is at +0x8.
struct ListOwner {
    std::uint8_t Pad0[0x8];
    ListNode* Head_8;
};
static_assert(offsetof(ListOwner, Head_8) == 0x8);

// 0x40-byte records. The first qword is a key; the 0x30 bytes at +0x10 are
// the payload that callers address.
struct Record64 {
    std::uint64_t Key_0;
    std::uint8_t Pad8[0x8];
    std::uint8_t Payload_10[0x30];
};
static_assert(sizeof(Record64) == 0x40);
static_assert(offsetof(Record64, Payload_10) == 0x10);

// Vector of Record64 with begin/end at +0x40/+0x48, a key at +0x58 and an
// int32 result index at +0x60.
struct Record64Vector {
    std::uint8_t Pad0[0x40];
    Record64* Begin_40;
    Record64* End_48;
    std::uint8_t Pad50[0x8];
    std::uint64_t Last_58;
    std::int32_t Index_60;
};
static_assert(offsetof(Record64Vector, Begin_40) == 0x40);
static_assert(offsetof(Record64Vector, End_48) == 0x48);
static_assert(offsetof(Record64Vector, Last_58) == 0x58);
static_assert(offsetof(Record64Vector, Index_60) == 0x60);

// Object at +0x48 of its owner with a bit byte at +0x31 and flag dword at +0x34.
struct Sub48Object {
    std::uint8_t Pad0[0x31];
    std::uint8_t Bits_31;
    std::uint8_t Pad32[0x2];
    std::uint32_t Flags_34;
};
static_assert(offsetof(Sub48Object, Bits_31) == 0x31);
static_assert(offsetof(Sub48Object, Flags_34) == 0x34);

struct Owner48 {
    std::uint8_t Pad0[0x48];
    Sub48Object* Sub_48;
};
static_assert(offsetof(Owner48, Sub_48) == 0x48);

// Record of three qwords (pointer, size, capacity) followed by the fields the
// init routine sets.
struct EmptyRecord {
    std::uint64_t Ptr_0;
    std::uint64_t Size_8;
    std::uint64_t Cap_10;
    std::int32_t Index_18;
    std::uint16_t Flag_1c;
    std::uint8_t Flag_1e;
};
static_assert(offsetof(EmptyRecord, Size_8) == 0x8);
static_assert(offsetof(EmptyRecord, Cap_10) == 0x10);
static_assert(offsetof(EmptyRecord, Index_18) == 0x18);
static_assert(offsetof(EmptyRecord, Flag_1c) == 0x1c);
static_assert(offsetof(EmptyRecord, Flag_1e) == 0x1e);

// Owner with an int32 array of eight entries at +0x458.
struct Owner458 {
    std::uint8_t Pad0[0x458];
    std::int32_t Table_458[8];
};
static_assert(offsetof(Owner458, Table_458) == 0x458);

// 24-byte table entries inline at +0xb38; the first qword points at int32 values.
struct Entry24 {
    std::int32_t* Values_0;
    std::uint8_t Pad8[0x10];
};
static_assert(sizeof(Entry24) == 0x18);

// The inline table length is not known here; the declared length only serves
// indexing and the table lies inside the owner.
struct OwnerEntries_b38 {
    std::uint8_t Pad0[0xb38];
    Entry24 Entries_b38[0x100];
};
static_assert(offsetof(OwnerEntries_b38, Entries_b38) == 0xb38);

// Object whose byte flag at +0x20a8 gates a forwarded call.
struct Flagged20a8 {
    std::uint8_t Pad0[0x20a8];
    std::uint8_t Flag_20a8;
};
static_assert(offsetof(Flagged20a8, Flag_20a8) == 0x20a8);

// Owner with a pointer to Flagged20a8 at +0x68 and an inline region at +0x2a8.
struct OwnerForward {
    std::uint8_t Pad0[0x68];
    Flagged20a8* Sub_68;
    std::uint8_t Pad70[0x238];
    std::uint8_t Tail_2a8[1];
};
static_assert(offsetof(OwnerForward, Sub_68) == 0x68);
static_assert(offsetof(OwnerForward, Tail_2a8) == 0x2a8);

// Count of 0x40-byte records between begin and end. The original subtracts the
// two pointers as 64-bit values and shifts arithmetically by 6.
std::int32_t Record64_Count(const Record64Vector* vector) {
    const auto begin = reinterpret_cast<std::uintptr_t>(vector->Begin_40);
    const auto end = reinterpret_cast<std::uintptr_t>(vector->End_48);
    const auto bytes = static_cast<std::int64_t>(end - begin);
    return static_cast<std::int32_t>(bytes >> 6);
}

}  // namespace

namespace leaf {

// ---- 0x14023b640 ------------------------------------------------------------
// Original name unknown. Assigns the 7-character literal "Stack:\n" to the
// string at the object (string::assign(ptr, len)) and returns 0.
std::uint64_t Set_Stack_Label(void* self) {
    leaf::Assign_String_TA(self, "Stack:\012", std::uint64_t{7});
    return 0;
}

// ---- 0x14023c2a0 ------------------------------------------------------------
// Original name unknown. Clears both fields, creates an unnamed mutex
// (CreateMutexA(NULL, FALSE, NULL)) and stores the handle when creation
// succeeded. Returns the object.


// ---- 0x14023c2e0 ------------------------------------------------------------
// Original name unknown. Closes the handle at +0 when it is set; both fields
// are cleared only in that case.


// ---- 0x14023e0a0 ------------------------------------------------------------
// Original name unknown. Removes the node equal to `node` from the singly
// linked list whose head is at +0x8 of self. Returns false when the node is not
// found. A null node is never matched because the walk stops at a null link.
bool Unlink_Node_From_List(void* self, void* node) {
    auto* owner = static_cast<ListOwner*>(self);
    ListNode* previous = nullptr;
    ListNode* current = owner->Head_8;
    for (;;) {
        if (current == nullptr) {
            return false;
        }
        if (static_cast<void*>(current) == node) {
            break;
        }
        previous = current;
        current = current->Next_10;
    }
    ListNode* next = current->Next_10;
    if (previous == nullptr) {
        owner->Head_8 = next;
    } else {
        previous->Next_10 = next;
    }
    return true;
}

// ---- 0x1402457b0 ------------------------------------------------------------
// Original name unknown. Returns the payload (+0x10) of record `index` of the
// Record64 vector, or null when the index is outside [0, count) using the
// signed 32-bit comparison of the original.
void* Get_Record64_Payload(void* self, std::int32_t index) {
    auto* vector = static_cast<Record64Vector*>(self);
    if (index < Record64_Count(vector) && index >= 0) {
        return vector->Begin_40[index].Payload_10;
    }
    return nullptr;
}

// ---- 0x1402488a0 ------------------------------------------------------------
// Original name unknown. Sets the index at +0x60 to -1, then, unless the key
// equals the value at +0x58, stores the index of the first record whose key
// equals `key`. The index is left at -1 when none matches.
void Find_Record_Index_By_Key(void* self, std::uint64_t key) {
    auto* vector = static_cast<Record64Vector*>(self);
    vector->Index_60 = -1;
    if (key == vector->Last_58) {
        return;
    }
    const std::int32_t count = Record64_Count(vector);
    for (std::int32_t i = 0; i < count; ++i) {
        if (vector->Begin_40[i].Key_0 == key) {
            vector->Index_60 = i;
            return;
        }
    }
}

// ---- 0x1402632a0 ------------------------------------------------------------
// Original name unknown. Shows or hides the cursor through ShowCursor, retrying
// up to 102 times until ShowCursor reports the expected state, then applies
// the same visibility to the native D3D device. The first argument is unused.
std::uint64_t Show_Cursor_Retry(std::uint64_t,std::uint8_t show) {
 return engine::input::Show_Cursor_Visibility(show!=0);
}

// ---- 0x1402646f0 ------------------------------------------------------------
// Original name unknown. Sets (non-zero argument) or clears bit 0x2 of the
// flag dword at +0x34 of the object at +0x48. Does nothing when that object is
// null.
void Set_Flag_0x2_In_Sub48(void* self, std::uint8_t on) {
    auto* owner = static_cast<Owner48*>(self);
    Sub48Object* sub = owner->Sub_48;
    if (sub == nullptr) {
        return;
    }
    if (on != 0) {
        sub->Flags_34 = sub->Flags_34 | 0x2u;
    } else {
        sub->Flags_34 = sub->Flags_34 & 0xfffffffdu;
    }
}

// ---- 0x140264720 -----------------------------------------------------------
// Original name unknown. Sets (non-zero argument) or clears bit 0x4 of the flag
// dword at +0x34 of the object at +0x48. Does nothing when that object is null.
void Set_Flag_0x4_In_Sub48(void* self, std::uint8_t on) {
    auto* owner = static_cast<Owner48*>(self);
    Sub48Object* sub = owner->Sub_48;
    if (sub == nullptr) {
        return;
    }
    if (on != 0) {
        sub->Flags_34 = sub->Flags_34 | 0x4u;
    } else {
        sub->Flags_34 = sub->Flags_34 & 0xfffffffbu;
    }
}

// ---- 0x140264750 -----------------------------------------------------------
// Original name unknown. Replaces bit 0 of the byte at +0x31 of the object at
// +0x48 with the low bit of the argument (the original clears bit 0 and ORs the
// whole argument byte). Does nothing when that object is null.
void Set_Bits_0x31_In_Sub48(void* self, std::uint8_t bit) {
    auto* owner = static_cast<Owner48*>(self);
    Sub48Object* sub = owner->Sub_48;
    if (sub == nullptr) {
        return;
    }
    sub->Bits_31 = static_cast<std::uint8_t>((sub->Bits_31 & 0xfeu) | bit);
}

// ---- 0x140271330 -----------------------------------------------------------
// Original name unknown. Zeroes three qwords, sets the int32 at +0x18 to -1, the
// word at +0x1c to 1 and the byte at +0x1e to 1. Returns the object.
void* Init_Empty_Record(void* self) {
    auto* record = static_cast<EmptyRecord*>(self);
    record->Ptr_0 = 0;
    record->Size_8 = 0;
    record->Cap_10 = 0;
    record->Index_18 = -1;
    record->Flag_1c = 1;
    record->Flag_1e = 1;
    return self;
}

// ---- 0x140281740 (leaf::) --------------------------------------------------
// Original name unknown. Returns the int32 at +0x458 + index*4 for index 0..7
// (unsigned comparison), otherwise 0.
std::int32_t Get_Dword_Entry_Or_Zero(void* self, std::int32_t index) {
    auto* owner = static_cast<Owner458*>(self);
    if (static_cast<std::uint32_t>(index) <= 7u) {
        return owner->Table_458[index];
    }
    return 0;
}

// ---- 0x140288810 -----------------------------------------------------------
// Original name unknown. When the byte at +0x20a8 of the object at +0x68 is
// zero, returns that object pointer. Otherwise tail-calls 0x140046b30 with
// (self+0x2a8, object + offset, mode, 0x2900), offset = 0x2918 when mode is 1,
// else 0x2900; the call result is returned. The fourth argument is the r9
// value the original leaves set on that path.
std::uint64_t Forward_Flagged_Sub_Call(void* self, std::uint8_t mode) {
    auto* owner = static_cast<OwnerForward*>(self);
    Flagged20a8* sub = owner->Sub_68;
    if (sub->Flag_20a8 == 0) {
        return static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(sub));
    }
    const std::uint64_t offset = (mode == 1) ? std::uint64_t{0x2918} : std::uint64_t{0x2900};
    const std::uintptr_t target = reinterpret_cast<std::uintptr_t>(sub) + static_cast<std::uintptr_t>(offset);
    return reinterpret_cast<std::uintptr_t>(leaf::Assign_Pointer_Vector_BP(
        static_cast<void*>(owner->Tail_2a8), reinterpret_cast<void*>(target)));
}

// ---- 0x14027b4b0 -----------------------------------------------------------
// Original name unknown. Returns the int32 at index `sub` of the int32 array
// that the 24-byte entry `index` of the table at +0xb38 points to.


// ---- 0x14027b590 -----------------------------------------------------------
// Original name unknown. Returns true when value is in [0x4f, 0x56]. The
// original is a jump table whose eight targets all return true; the default
// returns false.
bool Is_Value_In_Range_4f_56(std::int32_t value) {
    return static_cast<std::uint32_t>(value - 0x4f) <= 7u;
}

// ---- 0x140231de0 -----------------------------------------------------------
// Original name unknown. Argmax over 256 vec3 entries at `table`: the dot
// product with vec (x*e0 + y*e1 + z*e2, evaluated left to right) is compared
// with the running maximum, which starts at -FLT_MAX. An entry replaces the best
// index only when its dot is strictly greater; NaN never replaces it. Returns
// the index as a byte.
std::uint32_t Argmax_Dot_Vec3_Table256(const float* vec, const float* table) {return engine::graphics::Argmax_Direction(vec,table);}

}  // namespace leaf

REIMPL_REPLACE(0x14023b640, leaf::Set_Stack_Label);
REIMPL_REPLACE(0x14023e0a0, leaf::Unlink_Node_From_List);
REIMPL_REPLACE(0x1402457b0, leaf::Get_Record64_Payload);
REIMPL_REPLACE(0x1402488a0, leaf::Find_Record_Index_By_Key);
REIMPL_REPLACE(0x1402632a0, leaf::Show_Cursor_Retry);
REIMPL_REPLACE(0x1402646f0, leaf::Set_Flag_0x2_In_Sub48);
REIMPL_REPLACE(0x140264720, leaf::Set_Flag_0x4_In_Sub48);
REIMPL_REPLACE(0x140264750, leaf::Set_Bits_0x31_In_Sub48);
REIMPL_REPLACE(0x140271330, leaf::Init_Empty_Record);
REIMPL_REPLACE(0x140281740, leaf::Get_Dword_Entry_Or_Zero);
REIMPL_REPLACE(0x140288810, leaf::Forward_Flagged_Sub_Call);

REIMPL_REPLACE(0x14027b590, leaf::Is_Value_In_Range_4f_56);
