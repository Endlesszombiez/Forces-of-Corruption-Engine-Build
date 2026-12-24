#include "game/leaf/leaf_gt/leaf_api_gt.hpp"
// Leaf group gt: vector routines. Original names are unknown for all of them;
// the names describe what each routine does.

#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"

#include <windows.h>

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"

namespace leaf {
namespace {

// ---- 0x14053bda0 -----------------------------------------------------------
// Original name unknown. Sums Slot2_Child_Or_Scaled_890(entry target, owner
// context) over the enabled entries of a 0x18-byte entry vector (target at +0,
// disabled byte at +0x10). Afterwards the vector is truncated right after the
// last entry that was summed (through 0x14053d530, the resize routine), and
// the sum is returned. With no entries the result is 0.
struct Weighted_Entry {
    void* Target_0;
    std::uint8_t Pad_8[8];
    std::uint8_t Disabled_10;
    std::uint8_t Pad_11[7];
};
static_assert(sizeof(Weighted_Entry) == 0x18);
static_assert(offsetof(Weighted_Entry, Disabled_10) == 0x10);

struct Weighted_Entry_Owner {
    std::uint8_t Pad_0[0x28];
    void* Context_28;
    std::uint8_t Pad_30[8];
    Weighted_Entry* Begin_38;
    Weighted_Entry* End_40;
    Weighted_Entry* Capacity_48;
};
static_assert(offsetof(Weighted_Entry_Owner, Context_28) == 0x28);
static_assert(offsetof(Weighted_Entry_Owner, Begin_38) == 0x38);
static_assert(offsetof(Weighted_Entry_Owner, End_40) == 0x40);
static_assert(offsetof(Weighted_Entry_Owner, Capacity_48) == 0x48);

float Sum_Enabled_Entries_And_Truncate(void* self) {
    auto* owner = static_cast<Weighted_Entry_Owner*>(self);
    float total = 0.0f;
    std::int32_t last_summed = -1;
    std::int32_t count = static_cast<std::int32_t>(owner->End_40 - owner->Begin_38);
    if (count > 0) {
        std::int32_t index = 0;
        do {
            Weighted_Entry* entry = owner->Begin_38 + index;
            if (entry->Target_0 != nullptr && entry->Disabled_10 == 0) {
                total += Slot2_Child_Or_Scaled_890(entry->Target_0, owner->Context_28);
                last_summed = index;
            }
            ++index;
            count = static_cast<std::int32_t>(owner->End_40 - owner->Begin_38);
        } while (index < count);
        if (last_summed != -1) {
            const std::int32_t next = last_summed + 1;
            if (next < count) {
                leaf::Resize_Zero_Records24_UC(static_cast<void*>(&owner->Begin_38),
                                   static_cast<std::uint64_t>(next));
            }
        }
    }
    return total;
}

// ---- 0x140549e80 -----------------------------------------------------------
// Original name unknown. Appends one int32 to a small vector: data pointer at
// +0, two inline dwords at +8, and signed byte count (+0x10) and capacity
// (+0x11). Growth doubles the capacity through the process heap. A doubled
// capacity of zero (capacity 0, or 128 wrapped to a signed byte) returns the
// vector to its inline buffer with capacity 2 and count 0, and the value goes
// to index 0. The element is read after any growth, so a value stored in the
// vector's own buffer is seen as it is after the move. Returns true.
struct Small_Int_Vector {
    std::int32_t* Data_0;
    std::int32_t Inline_8[2];
    std::int8_t Count_10;
    std::int8_t Capacity_11;
};
static_assert(offsetof(Small_Int_Vector, Inline_8) == 0x08);
static_assert(offsetof(Small_Int_Vector, Count_10) == 0x10);
static_assert(offsetof(Small_Int_Vector, Capacity_11) == 0x11);

using Get_Heap_Fn = HANDLE(WINAPI*)();
using Heap_Alloc_Fn = void*(WINAPI*)(HANDLE, DWORD, SIZE_T);
using Heap_ReAlloc_Fn = void*(WINAPI*)(HANDLE, DWORD, void*, SIZE_T);
using Heap_Free_Fn = BOOL(WINAPI*)(HANDLE, DWORD, void*);

}  // namespace

bool Append_Int_To_Small_Vector(void* self, const std::int32_t* value) {
    auto* vec = static_cast<Small_Int_Vector*>(self);
    std::int8_t index = vec->Count_10;
    if (vec->Capacity_11 <= vec->Count_10) {
        const auto doubled = static_cast<std::int8_t>(vec->Capacity_11 * 2);
        if (doubled == 0) {
            if (vec->Data_0 != nullptr) {
                if (vec->Data_0 != vec->Inline_8) {
                    (*reimpl::at<Heap_Free_Fn>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<Get_Heap_Fn>(reimpl::Import::KERNEL32_GetProcessHeap))(), 0,
                                                             vec->Data_0);
                    vec->Data_0 = vec->Inline_8;
                }
                vec->Count_10 = 0;
                vec->Capacity_11 = 2;
                index = 0;
            }
        } else {
            const HANDLE heap = (*reimpl::at<Get_Heap_Fn>(reimpl::Import::KERNEL32_GetProcessHeap))();
            const auto bytes = static_cast<SIZE_T>(static_cast<std::int64_t>(doubled) * 4);
            if (vec->Data_0 == vec->Inline_8) {
                auto* data = static_cast<std::int32_t*>((*reimpl::at<Heap_Alloc_Fn>(reimpl::Import::KERNEL32_HeapAlloc))(heap, 0, bytes));
                vec->Data_0 = data;
                foundation::Move_Bytes( data, vec->Inline_8,
                                   static_cast<std::int64_t>(vec->Count_10) * 4);
            } else {
                auto* data = static_cast<std::int32_t*>(
                    (*reimpl::at<Heap_ReAlloc_Fn>(reimpl::Import::KERNEL32_HeapReAlloc))(heap, 0, vec->Data_0, bytes));
                vec->Data_0 = data;
                // The original keeps the smaller of count and the new capacity.
                index = vec->Count_10 < doubled ? vec->Count_10 : doubled;
                vec->Count_10 = index;
            }
            vec->Capacity_11 = doubled;
        }
    }
    const std::int32_t element = *value;
    vec->Data_0[index] = element;
    vec->Count_10 = static_cast<std::int8_t>(vec->Count_10 + 1);
    return true;
}

namespace {

// ---- 0x14058b730 -----------------------------------------------------------
// Original name unknown. Resizes a vector of 0x28-byte records to `count`.
// Shrinking destroys the dropped records through 0x140586210. Growing past the
// capacity goes through 0x140584b90 (reserve, which also takes the vector and
// the count). Growing within the capacity zero-fills the new records.
struct Record_28 {
    std::uint64_t Word_0;
    std::uint64_t Word_8;
    void* Items_10;
    void* Items_18;
    void* Items_20;
};
static_assert(sizeof(Record_28) == 0x28);

struct Record_28_Vector {
    Record_28* Begin_0;
    Record_28* End_8;
    Record_28* Capacity_10;
};
static_assert(sizeof(Record_28_Vector) == 0x18);

void Resize_Record_28_Vector(void* self, std::uint64_t count) {
    auto* vec = static_cast<Record_28_Vector*>(self);
    Record_28* end = vec->End_8;
    const auto current = static_cast<std::uint64_t>(end - vec->Begin_0);
    if (count < current) {
        Record_28* new_end = vec->Begin_0 + count;
        for (Record_28* record = new_end; record != end; ++record) {
            leaf::Destroy_Reference_Record_RB(static_cast<void*>(record));
        }
        vec->End_8 = new_end;
    } else if (current < count) {
        if (static_cast<std::uint64_t>(vec->Capacity_10 - vec->Begin_0) < count) {
            leaf::Grow_Reference_Records_SJ(static_cast<void*>(vec), count);
            return;
        }
        for (std::uint64_t remaining = count - current; remaining != 0; --remaining) {
            *end = Record_28{};
            ++end;
        }
        vec->End_8 = end;
    }
}

}  // namespace
}  // namespace leaf

REIMPL_REPLACE(0x14053bda0, leaf::Sum_Enabled_Entries_And_Truncate);
REIMPL_REPLACE(0x140549e80, leaf::Append_Int_To_Small_Vector);
REIMPL_REPLACE(0x14058b730, leaf::Resize_Record_28_Vector);
