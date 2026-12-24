#include "game/leaf/leaf_ff/leaf_api_ff.hpp"
#include "game/saves/path_storage.hpp"
#include "game/ui/gameplay_resources.hpp"
// Leaf group ff: small table lookups, a three-record sort, a string assign and
// a flag test. Original names are unknown for all of them; the names describe
// what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"

namespace leaf_ff {
namespace {

// ---- 0x1402c1250 -----------------------------------------------------------
// Original name unknown. True when the byte at +0xbe is set, the pointer at
// +0x28 is non-null and the int at that pointer's +0x28 is not greater than the
// int argument (signed compare, jg).
struct LevelEntry28 {
    std::uint8_t Unknown00[0x28];
    std::int32_t Level_28;
};
static_assert(offsetof(LevelEntry28, Level_28) == 0x28);

struct LevelOwner {
    std::uint8_t Unknown00[0x28];
    LevelEntry28* Entry_28;
    std::uint8_t Unknown30[0xbe - 0x30];
    std::uint8_t Enabled_BE;
};
static_assert(offsetof(LevelOwner, Entry_28) == 0x28);
static_assert(offsetof(LevelOwner, Enabled_BE) == 0xbe);

bool Entry_Level_At_Most(LevelOwner* self, std::int32_t limit) {
    if (self->Enabled_BE == 0) {
        return false;
    }
    LevelEntry28* entry = self->Entry_28;
    if (entry == nullptr) {
        return false;
    }
    return entry->Level_28 <= limit;
}

// ---- 0x1402c2bc0 -----------------------------------------------------------
// Original name unknown. Measures the NUL-terminated text it is given (the
// length is the index of the first zero byte) and assigns it to the global
// std::string at 0x140a170d0 through the game's string::assign(ptr, len)
// (0x140022730). That function returns the string object, and this routine
// tail-jumps to it, so the result is returned.
void* Assign_Global_String_From_Text(const char* text) {
    std::size_t length = 0;
    while (text[length] != '\0') {
        ++length;
    }
    return static_cast<void*>(leaf::Assign_String_TA(engine::saves::Path_Text(engine::saves::Path_Kind::Recordings), text, length));
}

// ---- 0x1402c3280 -----------------------------------------------------------
// Original name unknown. Sorts three 12-byte records into ascending order of
// their float key at +0. Two records are swapped only when the earlier key is
// strictly greater (comiss + jbe), so an unordered (NaN) comparison never
// swaps. The network is: (1,2); then if 2 > 3, swap (2,3) and, if 1 > 2 now,
// swap (1,2) again.
struct SortRecord12 {
    float Key_00;
    float Value_04;
    std::uint32_t Tag_08;
};
static_assert(sizeof(SortRecord12) == 0x0c);

void Swap_Sort_Records(SortRecord12* first, SortRecord12* second) {
    const SortRecord12 saved = *first;
    *first = *second;
    *second = saved;
}

void Sort_Three_Records(SortRecord12* first, SortRecord12* second, SortRecord12* third) {
    if (first->Key_00 > second->Key_00) {
        Swap_Sort_Records(first, second);
    }
    if (second->Key_00 > third->Key_00) {
        Swap_Sort_Records(second, third);
        if (first->Key_00 > second->Key_00) {
            Swap_Sort_Records(first, second);
        }
    }
}

// ---- 0x1402c7950 -----------------------------------------------------------
// Original name unknown. Linear search of a 32-bit int array (count at +0x16c8,
// pointer at +0x16d0) for the argument. Returns the first index, or -1 when the
// value is absent or the count is not positive.
struct IntListOwner {
    std::uint8_t Unknown00[0x16c8];
    std::int32_t Count_16C8;
    std::uint8_t Unknown16CC[4];
    std::int32_t* Items_16D0;
};
static_assert(offsetof(IntListOwner, Count_16C8) == 0x16c8);
static_assert(offsetof(IntListOwner, Items_16D0) == 0x16d0);

std::int32_t Find_Item_Index_Or_Minus_One(IntListOwner* self, std::int32_t value) {
    for (std::int32_t index = 0; index < self->Count_16C8; ++index) {
        if (self->Items_16D0[index] == value) {
            return index;
        }
    }
    return -1;
}

// ---- 0x1402c8020 / 0x1402c8050 ---------------------------------------------
// Original names unknown. Two tables of 13 records, 24 bytes each (object
// pointer at +0, int flag at +8), at owner+0xd20 and owner+0xe58. An index
// that is unsigned and at most 12 whose flag equals 1 returns the record's
// pointer. Any other index returns the address of the global at 0x140a17130.
struct SlotRecord24 {
    void* Object_00;
    std::int32_t Flag_08;
    std::uint8_t Unknown0C[12];
};
static_assert(sizeof(SlotRecord24) == 0x18);

struct SlotTableOwner {
    std::uint8_t Unknown000[0xd20];
    SlotRecord24 Table_D20[13];
    SlotRecord24 Table_E58[13];
};
static_assert(offsetof(SlotTableOwner, Table_D20) == 0xd20);
static_assert(offsetof(SlotTableOwner, Table_E58) == 0xe58);

void* Table_D20_Object_Or_Default(SlotTableOwner* self,std::uint32_t index) {return engine::ui::Gameplay_Single_Texture_Name(self,index,false);}

void* Table_E58_Object_Or_Default(SlotTableOwner* self,std::uint32_t index) {return engine::ui::Gameplay_Single_Texture_Name(self,index,true);}

}  // namespace
}  // namespace leaf_ff

REIMPL_REPLACE(0x1402c1250, leaf_ff::Entry_Level_At_Most);
REIMPL_REPLACE(0x1402c2bc0, leaf_ff::Assign_Global_String_From_Text);
REIMPL_REPLACE(0x1402c3280, leaf_ff::Sort_Three_Records);
REIMPL_REPLACE(0x1402c7950, leaf_ff::Find_Item_Index_Or_Minus_One);
REIMPL_REPLACE(0x1402c8020, leaf_ff::Table_D20_Object_Or_Default);
REIMPL_REPLACE(0x1402c8050, leaf_ff::Table_E58_Object_Or_Default);

namespace leaf { void Sort_Three_Records_LR_Entry(void* a, void* b, void* c) { leaf_ff::Sort_Three_Records(static_cast<leaf_ff::SortRecord12*>(a), static_cast<leaf_ff::SortRecord12*>(b), static_cast<leaf_ff::SortRecord12*>(c)); } } // 0x1402c3280

namespace leaf_ff {void* Assign_Recordings_Directory_Entry(const char* text){return Assign_Global_String_From_Text(text);}}
