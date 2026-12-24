#include "game/foundation/movement_order_fallback.hpp"
#include "game/foundation/type_slot_cleanup.hpp"
#include "game/config/game_constants.hpp"
// Leaf group en: entry list, vector and pointer routines. Original names are
// unknown; the names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"

namespace leaf_en {
namespace {

// Entry in the list at +0x30: an id at +0x894 and a pointer at +0x1af8.
struct ListEntry {
    std::uint8_t Unknown00[0x894];
    std::int32_t Id894;
    std::uint8_t Unknown898[0x1af8 - 0x898];
    void* Slot1af8;
};
static_assert(offsetof(ListEntry, Id894) == 0x894);
static_assert(offsetof(ListEntry, Slot1af8) == 0x1af8);

// Owner of a pointer array at +0x30 with its count at +0x38.
struct EntryList {
    std::uint8_t Unknown00[0x30];
    ListEntry** Items30;
    std::int32_t Count38;
};
static_assert(offsetof(EntryList, Items30) == 0x30);
static_assert(offsetof(EntryList, Count38) == 0x38);

// 0x68-byte entry; the byte at +0x60 is a flag.
struct Entry68 {
    std::uint8_t Unknown00[0x60];
    std::uint8_t Flag60;
    std::uint8_t Unknown61[0x68 - 0x61];
};
static_assert(sizeof(Entry68) == 0x68);

// Vector of Entry68 with begin at +0xf8 and end at +0x100.
struct EntryVectorF8 {
    std::uint8_t Unknown00[0xf8];
    std::uint8_t* Begin_f8;
    std::uint8_t* End_100;
};
static_assert(offsetof(EntryVectorF8, Begin_f8) == 0xf8);
static_assert(offsetof(EntryVectorF8, End_100) == 0x100);

// Vector of Entry68 with begin at +0xe8 and end at +0xf0.
struct EntryVectorE8 {
    std::uint8_t Unknown00[0xe8];
    std::uint8_t* Begin_e8;
    std::uint8_t* End_f0;
};
static_assert(offsetof(EntryVectorE8, Begin_e8) == 0xe8);
static_assert(offsetof(EntryVectorE8, End_f0) == 0xf0);

// 12-byte record (three dwords).
struct Triple12 {
    std::int32_t X;
    std::int32_t Y;
    std::int32_t Z;
};
static_assert(sizeof(Triple12) == 12);

// Vector of Triple12 with begin at +0xa0 and end at +0xa8.
struct TripleVectorA0 {
    std::uint8_t Unknown00[0xa0];
    std::uint8_t* Begin_a0;
    std::uint8_t* End_a8;
};
static_assert(offsetof(TripleVectorA0, Begin_a0) == 0xa0);
static_assert(offsetof(TripleVectorA0, End_a8) == 0xa8);

// Vector of pointers with begin at +0 and end at +0x8.
struct PointerVector {
    std::uintptr_t* Begin_00;
    std::uintptr_t* End_08;
};
static_assert(offsetof(PointerVector, End_08) == 0x8);

// Vector of pointers with begin at +0x8 and end at +0x10.
struct PointerVectorAt8 {
    std::uint8_t Unknown00[0x8];
    void** Begin_08;
    void** End_10;
};
static_assert(offsetof(PointerVectorAt8, Begin_08) == 0x8);
static_assert(offsetof(PointerVectorAt8, End_10) == 0x10);

// Original name unknown. Searches the list for an entry whose id at +0x894 is
// id and for which leaf::List_Contains_Pointer(entry, key) is true. Returns
// the first such entry, or null. The count is re-read on every step.
void* Find_Entry_By_Id_And_Key(void* self, std::int32_t id, void* key) {
    auto* list = static_cast<EntryList*>(self);
    for (std::int32_t i = 0; i < list->Count38; ++i) {
        ListEntry* entry = list->Items30[i];
        if (entry->Id894 == id && leaf::List_Contains_Pointer(entry, key)) {
            return entry;
        }
    }
    return nullptr;
}

// Original name unknown. Returns the entry at index (0x68 bytes each) when the
// unsigned index is below the entry count (end - begin) / 0x68 (signed).
// Otherwise returns the address of the global object at 0x140a289c0.
void* Get_Entry68_Or_Dummy(void* self, std::uint32_t index) {
    auto* vector = static_cast<EntryVectorF8*>(self);
    const std::ptrdiff_t count = (vector->End_100 - vector->Begin_f8) / 0x68;
    if (static_cast<std::uint64_t>(index) >= static_cast<std::uint64_t>(count)) {
        return static_cast<std::uint8_t*>(foundation::Movement_Order_Fallback());
    }
    return vector->Begin_f8 + static_cast<std::uint64_t>(index) * 0x68;
}

// Original name unknown. Returns the float 0.0 unless the last Entry68 of the
// vector has its flag at +0x60 set. The count is (end - begin) / 0x68 (signed);
// when its low 32 bits are zero the result is 0.0. Otherwise the result is the
// float global at 0x140b16d54 (read at run time).
float Last_Entry68_Flag_Float(void* self) {
    auto* vector = static_cast<EntryVectorE8*>(self);
    const std::ptrdiff_t count = (vector->End_f0 - vector->Begin_e8) / 0x68;
    if (static_cast<std::int32_t>(count) == 0) {
        return 0.0f;
    }
    // The original addresses begin + count * 0x68 - 8, which is the +0x60 flag
    // of the last entry, so it is read from that entry.
    const auto* last = reinterpret_cast<const Entry68*>(vector->Begin_e8 + (count - 1) * 0x68);
    if (last->Flag60 == 0) {
        return 0.0f;
    }
    return *engine::config::Game_Constants_Field<float,0x1554>();
}

// Original name unknown. Returns the Triple12 at index (12 bytes each) when the
// unsigned index is below the count (end - begin) / 12 (signed). Otherwise
// returns the address of the global object at 0x140b2f120.
Triple12* Get_Triple12_Or_Dummy(void* self, std::uint32_t index) {
    auto* vector = static_cast<TripleVectorA0*>(self);
    const std::ptrdiff_t count = (vector->End_a8 - vector->Begin_a0) / 12;
    if (static_cast<std::uint64_t>(index) >= static_cast<std::uint64_t>(count)) {
        return reimpl::at<Triple12>(0x140b2f120);
    }
    return reinterpret_cast<Triple12*>(vector->Begin_a0 + static_cast<std::uint64_t>(index) * 12);
}

// Original name unknown. True when value appears among the pointers of the
// vector (a linear search from begin to end).
bool Pointer_Vector_Contains(void* self, std::uintptr_t value) {
    auto* vector = static_cast<PointerVector*>(self);
    std::uintptr_t* it = vector->Begin_00;
    while (it != vector->End_08) {
        if (*it == value) {
            break;
        }
        ++it;
    }
    return it != vector->End_08;
}

// Pointer count of the vector: (end - begin) / 8, arithmetic shift (signed).
std::int64_t Pointer_Count_At8(const PointerVectorAt8* vector) {
    return (reinterpret_cast<std::intptr_t>(vector->End_10) -
            reinterpret_cast<std::intptr_t>(vector->Begin_08)) >> 3;
}

// Original name unknown. Calls 0x1404f7b40(element, arg) for every pointer of
// the vector at +0x8..+0x10, in order. Nothing happens when the count is zero.
// The count is re-read after every call, and the element pointer is re-read
// from the vector every time, as the original does.
void Call_Each_Pointer_Element(void* self, void* arg) {
    auto* vector = static_cast<PointerVectorAt8*>(self);
    if (Pointer_Count_At8(vector) == 0) {
        return;
    }
    std::uint32_t i = 0;
    do {
        void* element = vector->Begin_08[i];
        leaf::Remove_Formation_UE(element, arg);
        ++i;
    } while (static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(Pointer_Count_At8(vector)));
}

// ---- 0x1404080d0 (added in review) ----------------------------------------
// Original name unknown. For each element of the pointer array at +0x30
// (count +0x38), releases the slot objects of the element's +0x1af8 object
// (0x140244000) when it is set.
struct SlotHolder1af8 {
    std::uint8_t Unknown00[0x1af8];
    void* Slots_1af8;
};
static_assert(offsetof(SlotHolder1af8, Slots_1af8) == 0x1af8);

struct SlotHolderArray {
    std::uint8_t Unknown00[0x30];
    SlotHolder1af8** Items_30;
    std::int32_t Count_38;
};
static_assert(offsetof(SlotHolderArray, Items_30) == 0x30);
static_assert(offsetof(SlotHolderArray, Count_38) == 0x38);

void Release_All_Slot_Objects(void* self) {
    auto* array = static_cast<SlotHolderArray*>(self);
    for (std::int32_t i = 0; i < array->Count_38; ++i) {
        void* slots = array->Items_30[i]->Slots_1af8;
        if (slots != nullptr) {
            leaf::Release_Slot_Objects(slots);
        }
    }
}

}  // namespace
}  // namespace leaf_en

REIMPL_REPLACE(0x140408040, leaf_en::Find_Entry_By_Id_And_Key);
REIMPL_REPLACE(0x14041aec0, leaf_en::Get_Entry68_Or_Dummy);
REIMPL_REPLACE(0x14041b200, leaf_en::Last_Entry68_Flag_Float);
REIMPL_REPLACE(0x14041b8f0, leaf_en::Get_Triple12_Or_Dummy);
REIMPL_REPLACE(0x14041c0a0, leaf_en::Pointer_Vector_Contains);
REIMPL_REPLACE(0x140426ce0, leaf_en::Call_Each_Pointer_Element);
REIMPL_REPLACE(0x1404080d0, leaf_en::Release_All_Slot_Objects);

namespace leaf { void* Get_Triple12_Or_Dummy_Entry(void* self, std::uint32_t index) { return leaf_en::Get_Triple12_Or_Dummy(self, index); } }  // 0x14041b8f0

namespace leaf {
void Release_All_Type_Slot_Objects(void* self) {
    leaf_en::Release_All_Slot_Objects(self);
}
}
