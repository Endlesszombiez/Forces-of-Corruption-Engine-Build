#include "game/ui/command_bar_runtime.hpp"
#include "game/leaf/leaf_gj/leaf_api_gj.hpp"
#include "game/foundation/string_case.hpp"
// Leaf group gj: lookups over small tables and one id collector. Original names
// are unknown for all of them; the names describe what each routine does.

#include "game/foundation/byte_compare.hpp"
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"

namespace leaf {
namespace {

// ---- Named entry table ------------------------------------------------------
// The table object keeps 0x50-byte entries at +0xc0 and their count (int32) at
// +0xc8. Each entry has its name as a game string at +0 and an int32 value at
// +0x40.
struct Named_Entry {
    statics::GameString Name_0;
    std::uint8_t Pad_20[0x40 - 0x20];
    std::int32_t Value_40;
    std::uint8_t Pad_44[0x50 - 0x44];
};
static_assert(sizeof(Named_Entry) == 0x50);
static_assert(offsetof(Named_Entry, Value_40) == 0x40);

struct Named_Entry_Table {
    std::uint8_t Pad_0[0xc0];
    Named_Entry* Entries_c0;
    std::int32_t Count_c8;
};
static_assert(offsetof(Named_Entry_Table, Entries_c0) == 0xc0);
static_assert(offsetof(Named_Entry_Table, Count_c8) == 0xc8);

// Index of the first entry whose name equals the key (same length, then memcmp
// through 0x14076c5d0), or -1. The count is read once, as the original does.
std::int32_t Find_Named_Entry_Index(Named_Entry_Table* table, const statics::GameString* key) {
    const std::int32_t count = table->Count_c8;
    for (std::int32_t index = 0; index < count; ++index) {
        const Named_Entry& entry = table->Entries_c0[index];
        if (entry.Name_0.Size != key->Size) continue;
        if (foundation::Compare_Byte_Spans( entry.Name_0.c_str(), key->c_str(),
                                       entry.Name_0.Size) == 0) {
            return index;
        }
    }
    return -1;
}

// ---- 0x14032a6f0 -----------------------------------------------------------
// Original name unknown. Returns the value of the first entry named like the
// key, or 3 when no entry matches.
std::int32_t Named_Entry_Value_Or_3(Named_Entry_Table* table, const statics::GameString* key) {
    const std::int32_t index = Find_Named_Entry_Index(table, key);
    if (index < 0) return 3;
    return table->Entries_c0[index].Value_40;
}

// ---- 0x14032a530 / 0x14032a610 ---------------------------------------------
// Original names unknown. Set the value of the first entry named like the key
// (1 for 0x14032a530, 2 for 0x14032a610), then call 0x1402fdef0 on the global at
// 0x140b27f60 with true. Nothing happens when no entry matches.
void Set_Named_Entry_Mode(Named_Entry_Table* table, const statics::GameString* key, std::int32_t mode) {
    const std::int32_t index = Find_Named_Entry_Index(table, key);
    if (index < 0) return;
    table->Entries_c0[index].Value_40 = mode;
    leaf::Rebuild_Objective_Panel_ZG(engine::ui::Command_Bar_At<void,0x140b27f60>(), true);
}

void Set_Named_Entry_Mode_1(Named_Entry_Table* table, const statics::GameString* key) {
    Set_Named_Entry_Mode(table, key, 1);
}

void Set_Named_Entry_Mode_2(Named_Entry_Table* table, const statics::GameString* key) {
    Set_Named_Entry_Mode(table, key, 2);
}

// ---- 0x140394d40 -----------------------------------------------------------
// Original name unknown. Walks the item list held in the owner's +0x2d0
// container (count at +0x10, item pointers at +0x8) and returns the first item
// whose name (the game string at item +0x20 +0xa0) matches the name case
// insensitively through _stricmp (0x140775fec, called as (name, item name)).
// Returns null for a null owner, null or empty name, or no match.
struct Item_Name_Holder {
    std::uint8_t Pad_0[0xa0];
    statics::GameString Name_a0;
};
static_assert(offsetof(Item_Name_Holder, Name_a0) == 0xa0);

struct Named_Item {
    std::uint8_t Pad_0[0x20];
    Item_Name_Holder* Holder_20;
};
static_assert(offsetof(Named_Item, Holder_20) == 0x20);

struct Named_Item_List {
    std::uint8_t Pad_0[8];
    Named_Item** Items_8;
    std::int32_t Count_10;
};
static_assert(offsetof(Named_Item_List, Items_8) == 0x8);
static_assert(offsetof(Named_Item_List, Count_10) == 0x10);

struct Named_Item_Owner {
    std::uint8_t Pad_0[0x2d0];
    Named_Item_List* List_2d0;
};
static_assert(offsetof(Named_Item_Owner, List_2d0) == 0x2d0);

void* Find_Item_By_Name(Named_Item_Owner* owner, const char* name) {
    if (owner->List_2d0 == nullptr || name == nullptr) return nullptr;
    if (name[0] == '\0') return nullptr;
    const std::int32_t count = owner->List_2d0->Count_10;
    for (std::int32_t index = 0; index < count; ++index) {
        Named_Item* item = owner->List_2d0->Items_8[index];
        if (item == nullptr || item->Holder_20 == nullptr) continue;
        const statics::GameString& item_name = item->Holder_20->Name_a0;
        if (foundation::Compare_Case_Insensitive(name, item_name.c_str()) == 0) {
            return item;
        }
    }
    return nullptr;
}

// ---- 0x1403af190 -----------------------------------------------------------
// Original name unknown. Stores the first argument at +0x48 of the target. A
// null source sets the id count (+0x248) to 0. Otherwise it copies the distinct
// int32 ids (item +0x50) of the source list into the target's id array at +0x4c,
// in list order, capped at 0x7f source entries, and sets the count to the
// number of distinct ids stored.
struct Unique_Id_Target {
    std::uint8_t Pad_0[0x48];
    std::int32_t Field_48;
    std::int32_t Ids_4c[0x7f];
    std::int32_t Count_248;
};
static_assert(offsetof(Unique_Id_Target, Field_48) == 0x48);
static_assert(offsetof(Unique_Id_Target, Ids_4c) == 0x4c);
static_assert(offsetof(Unique_Id_Target, Count_248) == 0x248);

struct Id_Source_Item {
    std::uint8_t Pad_0[0x50];
    std::int32_t Id_50;
};
static_assert(offsetof(Id_Source_Item, Id_50) == 0x50);

struct Id_Source_List {
    std::uint8_t Pad_0[8];
    Id_Source_Item** Items_8;
    std::int32_t Count_10;
};
static_assert(offsetof(Id_Source_List, Items_8) == 0x8);
static_assert(offsetof(Id_Source_List, Count_10) == 0x10);

void Collect_Unique_Item_Ids(Unique_Id_Target* self, std::int32_t field, Id_Source_List* list) {
    self->Field_48 = field;
    if (list == nullptr) {
        self->Count_248 = 0;
        return;
    }
    // The source count is capped at 0x7f before the loop; the loop bound is
    // the stored count, as in the original.
    const std::int32_t source_count = list->Count_10;
    self->Count_248 = source_count < 0x7f ? source_count : 0x7f;
    std::int32_t stored = 0;
    for (std::int32_t index = 0; index < self->Count_248; ++index) {
        const std::int32_t id = list->Items_8[index]->Id_50;
        bool seen = false;
        for (std::int32_t probe = 0; probe < stored; ++probe) {
            if (self->Ids_4c[probe] == id) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            self->Ids_4c[stored] = id;
            ++stored;
        }
    }
    self->Count_248 = stored;
}

}  // namespace
void* Find_Item_By_Name_GJ(void* owner, const char* name) {
    return Find_Item_By_Name(static_cast<Named_Item_Owner*>(owner), name);
}
std::int32_t Objective_State_GJ(void* story,const void* key) {
    return Named_Entry_Value_Or_3(static_cast<Named_Entry_Table*>(story),static_cast<const statics::GameString*>(key));
}
void Complete_Objective_GJ(void* story,const void* key) {
    Set_Named_Entry_Mode_1(static_cast<Named_Entry_Table*>(story),static_cast<const statics::GameString*>(key));
}
void Fail_Objective_GJ(void* story,const void* key) {
    Set_Named_Entry_Mode_2(static_cast<Named_Entry_Table*>(story),static_cast<const statics::GameString*>(key));
}
}  // namespace leaf

REIMPL_REPLACE(0x14032a6f0, leaf::Named_Entry_Value_Or_3);
REIMPL_REPLACE(0x14032a530, leaf::Set_Named_Entry_Mode_1);
REIMPL_REPLACE(0x14032a610, leaf::Set_Named_Entry_Mode_2);
REIMPL_REPLACE(0x140394d40, leaf::Find_Item_By_Name);
REIMPL_REPLACE(0x1403af190, leaf::Collect_Unique_Item_Ids);
