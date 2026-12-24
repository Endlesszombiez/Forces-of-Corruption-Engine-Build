#include "game/render/game_scene.hpp"
// Leaf group fd: record tables, id and pointer lists, the pointer table lookup
// and the entry broadcast. Original names are unknown for all of
// them; the names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"

namespace leaf_fd {
namespace {

// ---- 0x140276f40 -----------------------------------------------------------
// Original name unknown. Stores three dwords copied from *values into the table at
// +0x90 (12-byte elements) at element column + 11 + 34 * row. The constants 11 and
// 34 are the original's. A negative row selects the current row at +0xa0.
struct Triple_Element {
    std::int32_t A_00;
    std::int32_t B_04;
    std::int32_t C_08;
};
static_assert(sizeof(Triple_Element) == 12);

struct Triple_Table_Owner {
    std::uint8_t Unknown00[0x90];
    Triple_Element* Table_90;
    std::uint8_t Unknown98[0x8];
    std::int32_t Current_Row_A0;
};
static_assert(offsetof(Triple_Table_Owner, Table_90) == 0x90);
static_assert(offsetof(Triple_Table_Owner, Current_Row_A0) == 0xa0);

void Store_Triple_In_Grid(void* self_void, std::int32_t column, const std::int32_t* values, std::int32_t row) {
    auto* self = static_cast<Triple_Table_Owner*>(self_void);
    if (row < 0) {
        row = self->Current_Row_A0;
    }
    const std::int64_t index = static_cast<std::int64_t>(column) + 11 + static_cast<std::int64_t>(row) * 34;
    Triple_Element* element = &self->Table_90[index];
    element->A_00 = values[0];
    element->B_04 = values[1];
    element->C_08 = values[2];
}

// ---- 0x140280c10 -----------------------------------------------------------
// Original name unknown. Searches the pointer list at +0x2e0 (count at +0x2e8) for
// item. Returns true when it is found, false otherwise.
struct Pointer_List_Owner {
    std::uint8_t Unknown00[0x2e0];
    void** Items_2E0;
    std::int32_t Count_2E8;
};
static_assert(offsetof(Pointer_List_Owner, Items_2E0) == 0x2e0);
static_assert(offsetof(Pointer_List_Owner, Count_2E8) == 0x2e8);

bool Find_Pointer_In_List(void* self_void, void* item) {
    auto* self = static_cast<Pointer_List_Owner*>(self_void);
    std::int32_t found = -1;
    void** items = self->Items_2E0;
    if (items != nullptr) {
        const std::int64_t count = self->Count_2E8;
        for (std::int64_t i = 0; i < count; ++i) {
            if (items[i] == item) {
                found = static_cast<std::int32_t>(i);
                break;
            }
        }
    }
    return found != -1;
}

// ---- 0x1402811d0 -----------------------------------------------------------
// Original name unknown. Ten id lists of 24-byte slots starting at +0x98: the
// list pointer is at slot +0 and the count at slot +8 (the count is at +0xa0 for
// the first slot). Returns the index of the first slot whose list contains the id
// read from *id, or -1. The id 0x3fffff is never searched for and gives -1.
struct Id_List_Slot {
    std::int32_t* Items_00;
    std::int32_t Count_08;
    std::uint8_t Unknown0C[0xc];
};
static_assert(sizeof(Id_List_Slot) == 0x18);

struct Id_List_Owner {
    std::uint8_t Unknown00[0x98];
    Id_List_Slot Slots_98[10];
};
static_assert(offsetof(Id_List_Owner, Slots_98) == 0x98);

std::int32_t Find_Id_Slot(void* self_void, const std::int32_t* id) {
    auto* self = static_cast<Id_List_Owner*>(self_void);
    const std::int32_t key = *id;
    if (key == 0x3fffff) {
        return -1;
    }
    for (std::int32_t slot = 0; slot < 10; ++slot) {
        const Id_List_Slot& entry = self->Slots_98[slot];
        const std::int32_t* items = entry.Items_00;
        if (items != nullptr) {
            for (std::int32_t i = 0; i < entry.Count_08; ++i) {
                if (items[i] == key) {
                    return slot;
                }
            }
        }
    }
    return -1;
}

// ---- 0x140281760 -----------------------------------------------------------
// Original name unknown. The id list at +0x338 (count at +0x340) and the qword
// table at +0x350 are parallel. Returns the table entry at the index of the
// occurrence number occurrence (0-based) of id in the id list, or 0 when there
// are fewer occurrences.
struct Match_List_Owner {
    std::uint8_t Unknown00[0x338];
    std::int32_t* Ids_338;
    std::int32_t Count_340;
    std::uint8_t Unknown344[0x350 - 0x344];
    std::uint64_t* Payloads_350;
};
static_assert(offsetof(Match_List_Owner, Ids_338) == 0x338);
static_assert(offsetof(Match_List_Owner, Count_340) == 0x340);
static_assert(offsetof(Match_List_Owner, Payloads_350) == 0x350);

std::uint64_t Find_Nth_Matching_Payload(void* self_void, std::int32_t id, std::int32_t occurrence) {
    auto* self = static_cast<Match_List_Owner*>(self_void);
    std::int32_t matches = 0;
    const std::int32_t count = self->Count_340;
    for (std::int32_t index = 0; index < count; ++index) {
        if (self->Ids_338[index] == id) {
            if (matches == occurrence) {
                return self->Payloads_350[index];
            }
            ++matches;
        }
    }
    return 0;
}

// ---- 0x14028a9c0 -----------------------------------------------------------
// Original name unknown. For index 1 to 4 returns the pointer stored in the
// pointer table at 0x140a16df8 at that index (the table holds image pointers, read
// through reimpl::at so they are the relocated values). Any other index returns
// the address of the single pointer at 0x1407ff8a8.
void** Lookup_Pointer_Table_1_To_4(std::int32_t index) {
    if (static_cast<std::uint32_t>(index - 1) < 4u) {
        return reinterpret_cast<void**>(reimpl::at<void*>(0x140a16df8)[index]);
    }
    return reimpl::at<void*>(0x1407ff8a8);
}

// ---- 0x14028bb10 -----------------------------------------------------------
// Original name unknown. Calls 0x1402b3960 once per entry of the entry list at
// +0x48 (count at +0x50), passing each entry's target pointer at +0x18 as the
// first argument and the second argument unchanged. The count is re-read on every
// pass, as the original does.
struct Entry_Target {
    std::uint8_t Unknown00[0x18];
    void* Target_18;
};
static_assert(offsetof(Entry_Target, Target_18) == 0x18);

struct Entry_List_Owner {
    std::uint8_t Unknown00[0x48];
    Entry_Target** Entries_48;
    std::int32_t Count_50;
};
static_assert(offsetof(Entry_List_Owner, Entries_48) == 0x48);
static_assert(offsetof(Entry_List_Owner, Count_50) == 0x50);

void Broadcast_To_Entries(void* self_void, void* argument) {
    auto* self = static_cast<Entry_List_Owner*>(self_void);
    for (std::int32_t i = 0; i < self->Count_50; ++i) {
        const Entry_Target* entry = self->Entries_48[i];
        leaf::Release_Objects_Of_Type_AAI(entry->Target_18, argument);
    }
}

}  // namespace
}  // namespace leaf_fd

REIMPL_REPLACE(0x140276f40, leaf_fd::Store_Triple_In_Grid);
REIMPL_REPLACE(0x140280c10, leaf_fd::Find_Pointer_In_List);
REIMPL_REPLACE(0x1402811d0, leaf_fd::Find_Id_Slot);
REIMPL_REPLACE(0x140281760, leaf_fd::Find_Nth_Matching_Payload);
REIMPL_REPLACE(0x14028a9c0, leaf_fd::Lookup_Pointer_Table_1_To_4);
REIMPL_REPLACE(0x14028bb10, leaf_fd::Broadcast_To_Entries);

namespace engine::graphics {void Set_Game_Scene_Light_Color(void* scene,std::int32_t column,const void* words,std::int32_t row){leaf_fd::Store_Triple_In_Grid(scene,column,static_cast<const std::int32_t*>(words),row);}}
