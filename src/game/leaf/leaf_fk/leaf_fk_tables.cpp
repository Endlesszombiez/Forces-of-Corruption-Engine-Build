#include "game/render/task_sort.hpp"
#include "game/render/effect_bindings.hpp"
// Leaf group fk: record table, entry table and sort routines. Original names
// are unknown for all of them; the names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace leaf_fk {
namespace {

// ---- 0x1401a97f0 -----------------------------------------------------------
// Original name unknown. Writes default values into a 0x40-byte record and
// returns the record pointer (rax = rcx at entry): 0x280 and 0x1e0 (640 and
// 480) at +0x18 and +0x1c, count 5 at +0x20, 0x18 at +0x28, 1 at +0x2c and
// +0x30, and zero qwords at +0x08 and +0x38. Bytes +0x10..+0x17 and +0x34..+0x37
// are not written.
struct DefaultsRecord {
    std::uint8_t Unknown00[0x08];
    std::uint64_t Zero_08;
    std::uint8_t Unknown10[0x08];
    std::uint32_t Width_18;
    std::uint32_t Height_1C;
    std::uint64_t Count_20;
    std::uint32_t Size_28;
    std::uint32_t Flag_2C;
    std::uint32_t Flag_30;
    std::uint8_t Unknown34[0x04];
    std::uint64_t Zero_38;
};
static_assert(sizeof(DefaultsRecord) == 0x40);
static_assert(offsetof(DefaultsRecord, Zero_08) == 0x08);
static_assert(offsetof(DefaultsRecord, Width_18) == 0x18);
static_assert(offsetof(DefaultsRecord, Height_1C) == 0x1c);
static_assert(offsetof(DefaultsRecord, Count_20) == 0x20);
static_assert(offsetof(DefaultsRecord, Size_28) == 0x28);
static_assert(offsetof(DefaultsRecord, Flag_2C) == 0x2c);
static_assert(offsetof(DefaultsRecord, Flag_30) == 0x30);
static_assert(offsetof(DefaultsRecord, Zero_38) == 0x38);



// ---- 0x1401aff10 and 0x1401aff40 -------------------------------------------
// Original names unknown. Both index a table of 0x38-byte entries that hangs
// off the owner at +0x158 (count at +0x160). An index is valid when it is
// non-negative and below the count; the signed compares of the original
// (js / jge) are kept.
struct EntryRecord {
    std::uint8_t Unknown00[0x30];
    std::uint32_t Value_30;
    std::uint8_t Flags_34;
    std::uint8_t Unknown35[0x03];
};
static_assert(sizeof(EntryRecord) == 0x38);
static_assert(offsetof(EntryRecord, Value_30) == 0x30);
static_assert(offsetof(EntryRecord, Flags_34) == 0x34);

struct EntryTableOwner {
    std::uint8_t Unknown00[0x158];
    EntryRecord* Records_158;
    std::int32_t Count_160;
};
static_assert(offsetof(EntryTableOwner, Records_158) == 0x158);
static_assert(offsetof(EntryTableOwner, Count_160) == 0x160);

bool Entry_Index_Is_Valid(const EntryTableOwner* owner, std::int32_t index) {
    return index >= 0 && index < owner->Count_160;
}

// Returns the dword at +0x30 of entry index, or 0 when the index is invalid
// (the dword is returned as read, so its signedness is not known).
std::uint32_t Get_Entry_Dword_30(void* self, std::int32_t index) {
    const auto* owner = static_cast<const EntryTableOwner*>(self);
    if (!Entry_Index_Is_Valid(owner, index)) {
        return 0;
    }
    return owner->Records_158[index].Value_30;
}

// Returns bit 1 of the byte at +0x34 of entry index. An invalid index returns
// false (the original clears al only; the rest of rax is not meaningful).
bool Get_Entry_Flag_Bit1_34(void* self, std::int32_t index) {
    const auto* owner = static_cast<const EntryTableOwner*>(self);
    if (!Entry_Index_Is_Valid(owner, index)) {
        return false;
    }
    return ((owner->Records_158[index].Flags_34 >> 1) & 1) != 0;
}

// ---- 0x1401b01c0 -----------------------------------------------------------
// Original name unknown. Reads two fields of record index (no bounds check)
// from the 0x48-byte record array at +0x170: the qword at +0x40 goes to out_40
// and the dword at +0x38 goes to out_38.
struct StrideRecord {
    std::uint8_t Unknown00[0x38];
    std::uint32_t Dword_38;
    std::uint8_t Unknown3C[0x04];
    std::uint64_t Qword_40;
};
static_assert(sizeof(StrideRecord) == 0x48);
static_assert(offsetof(StrideRecord, Dword_38) == 0x38);
static_assert(offsetof(StrideRecord, Qword_40) == 0x40);

struct StrideRecordOwner {
    std::uint8_t Unknown00[0x170];
    StrideRecord* Records_170;
};
static_assert(offsetof(StrideRecordOwner, Records_170) == 0x170);

void Read_Stride_Record_Qword_40_Dword_38(void* self, std::int32_t index, std::uint64_t* out_40,
                                          std::uint32_t* out_38) {
    const auto* owner = static_cast<const StrideRecordOwner*>(self);
    const StrideRecord& record = owner->Records_170[index];
    *out_40 = record.Qword_40;
    *out_38 = record.Dword_38;
}

// ---- 0x1401acac0 -----------------------------------------------------------
// Original name unknown. The owner at +0x410 is a list of int32 indices (data
// pointer at +0x08, count at +0x10). For each index, the 0x30-byte record at
// index of the table at [owner+0x408]+0x40 is copied into a static buffer at
// 0x140a72760, one after another. The count is written to out_count (r8)
// unless out_count is null. Nothing happens when the list pointer is null.
// The second parameter (rdx) is overwritten before it is read.
struct RecordCopyTable {
    std::uint8_t Unknown00[0x40];
    std::uint8_t* Records_40;
};
static_assert(offsetof(RecordCopyTable, Records_40) == 0x40);

struct IndexList {
    std::uint8_t Unknown00[0x08];
    std::int32_t* Indices_08;
    std::int32_t Count_10;
};
static_assert(offsetof(IndexList, Indices_08) == 0x08);
static_assert(offsetof(IndexList, Count_10) == 0x10);

struct IndexedCopyOwner {
    std::uint8_t Unknown00[0x408];
    RecordCopyTable* Table_408;
    IndexList* List_410;
};
static_assert(offsetof(IndexedCopyOwner, Table_408) == 0x408);
static_assert(offsetof(IndexedCopyOwner, List_410) == 0x410);

// Returns the static buffer 0x140a72760: rax holds it on every path and the
// caller uses it (fixed in review; declared void, it crashed the skirmish in
// memmove).
std::uint8_t* Copy_Indexed_Records(void* self, std::uintptr_t, std::int32_t* out_count) {
    return engine::graphics::Copy_Indexed_Transforms(self,out_count);
}

// ---- 0x1401b0ba0 -----------------------------------------------------------
// Original name unknown. Orders three pointers so that their keys are
// non-decreasing (a three-element network, not a general sort). Each pointer
// is a SortItem whose holder at +0x18 has the unsigned key at +0x5c. The
// compares are unsigned (jae in the original); the swaps happen in the same
// order as the original code.
}  // namespace
}  // namespace leaf_fk

REIMPL_REPLACE(0x1401aff10, leaf_fk::Get_Entry_Dword_30);
REIMPL_REPLACE(0x1401aff40, leaf_fk::Get_Entry_Flag_Bit1_34);
REIMPL_REPLACE(0x1401b01c0, leaf_fk::Read_Stride_Record_Qword_40_Dword_38);
REIMPL_REPLACE(0x1401acac0, leaf_fk::Copy_Indexed_Records);
