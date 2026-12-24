#include "game/foundation/random_state.hpp"
#include "game/audio/sfx_manager.hpp"
// Leaf group gs: small routines on object fields. Original names are unknown
// for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/io/dynamic_vector.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/leaf/leaf_aat/leaf_api_aat.hpp"
#include "game/leaf/leaf_aas/leaf_api_aas.hpp"

namespace leaf {
namespace {

// ---- 0x1404b7570 -----------------------------------------------------------
// Original name unknown. Removes element `index` from a DynamicVectorClass of
// 16-byte elements by shifting the tail down one slot. Returns false and
// changes nothing when the index is out of range. An allocated vector moves
// the tail with one memmove; an unallocated one copies element by element,
// forward. The count is decremented on every success.
struct Pair16 {
    std::uint64_t Lo_0;
    std::uint64_t Hi_8;
};
static_assert(sizeof(Pair16) == 0x10);

bool Vector16_Erase_At(void* self, std::int32_t index) {
    auto* vector = static_cast<DynamicVectorClass<Pair16>*>(self);
    const std::int32_t count = vector->Count();
    if (index < 0 || index >= count) {
        return false;
    }
    // Elements after index: (count - index) - 1 in 32-bit arithmetic.
    const std::int32_t tail = count - index - 1;
    if (tail != 0) {
        if (vector->IsAllocated != 0) {
            std::memmove(&vector->Vector[index], &vector->Vector[index + 1],
                         static_cast<std::size_t>(tail) << 4);
        } else {
            for (std::int32_t i = 0; i < tail; ++i) {
                vector->Vector[index + i] = vector->Vector[index + i + 1];
            }
        }
    }
    vector->ActiveCount = count - 1;
    return true;
}

// ---- Cell grid shared by 0x14050e8c0, 0x14050e9c0 and 0x14050eb90 ----------
// Original name unknown. A rectangular grid of cells. Cell_Index_Tables_18
// holds per-table arrays of signed cell indices (-1 means no cell). Records
// and item tables carry values that are hashed by the routines below.
struct Grid_Record {
    std::uint8_t Pad_00[0x14];
    std::uint32_t Value_14;
    std::uint8_t Pad_18[0x4];
};
static_assert(sizeof(Grid_Record) == 0x1c);

struct Grid_Record_Set {
    std::uint8_t Pad_00[0x10];
    Grid_Record* Records_10;
};
static_assert(offsetof(Grid_Record_Set, Records_10) == 0x10);

struct Grid_Item {
    std::uint32_t* Table_0;
    std::uint8_t Pad_08[0x10];
};
static_assert(sizeof(Grid_Item) == 0x18);

struct Grid_Item_Set {
    Grid_Item* Items_0;
    std::uint8_t Pad_08[0x10];
};
static_assert(sizeof(Grid_Item_Set) == 0x18);

struct Cell_Grid {
    std::uint8_t Pad_00[0x18];
    std::int32_t** Cell_Index_Tables_18;
    std::uint8_t Pad_20[0x10];
    Grid_Record_Set** Record_Sets_30;
    std::uint8_t Pad_38[0x28];
    Grid_Item_Set* Item_Sets_60;
    std::int32_t Row_Stride_68;
    std::uint8_t Pad_6c[0x34];
    std::int32_t Col_Origin_a0;
    std::int32_t Row_Origin_a4;
    std::int32_t Col_Count_a8;
    std::int32_t Row_Count_ac;
    std::int32_t Table_Index_b0;
    std::int32_t Table_Index_b4;
};
static_assert(offsetof(Cell_Grid, Cell_Index_Tables_18) == 0x18);
static_assert(offsetof(Cell_Grid, Record_Sets_30) == 0x30);
static_assert(offsetof(Cell_Grid, Item_Sets_60) == 0x60);
static_assert(offsetof(Cell_Grid, Row_Stride_68) == 0x68);
static_assert(offsetof(Cell_Grid, Col_Origin_a0) == 0xa0);
static_assert(offsetof(Cell_Grid, Row_Origin_a4) == 0xa4);
static_assert(offsetof(Cell_Grid, Col_Count_a8) == 0xa8);
static_assert(offsetof(Cell_Grid, Row_Count_ac) == 0xac);
static_assert(offsetof(Cell_Grid, Table_Index_b0) == 0xb0);
static_assert(offsetof(Cell_Grid, Table_Index_b4) == 0xb4);

// True when x is in [Col_Origin, Col_Origin + Col_Count) and y is in
// [Row_Origin, Row_Origin + Row_Count). The sums wrap as 32-bit values.
bool In_Cell_Range(const Cell_Grid* grid, std::int32_t x, std::int32_t y) {
    const auto col_end = static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Col_Origin_a0) +
                                                   static_cast<std::uint32_t>(grid->Col_Count_a8));
    if (x < grid->Col_Origin_a0 || x >= col_end) {
        return false;
    }
    const auto row_end = static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Row_Origin_a4) +
                                                   static_cast<std::uint32_t>(grid->Row_Count_ac));
    return y >= grid->Row_Origin_a4 && y < row_end;
}

// Offset of (x, y) in a cell index table: (y - Row_Origin) * Row_Stride -
// Col_Origin + x, in 32-bit wrapping arithmetic.
std::uint32_t Cell_Table_Index(const Cell_Grid* grid, std::int32_t x, std::int32_t y) {
    const std::uint32_t row = (static_cast<std::uint32_t>(y) - static_cast<std::uint32_t>(grid->Row_Origin_a4)) *
                              static_cast<std::uint32_t>(grid->Row_Stride_68);
    return row - static_cast<std::uint32_t>(grid->Col_Origin_a0) + static_cast<std::uint32_t>(x);
}

// Linear congruential step used by the three hash routines. The multiplier
// and increment are read from .rdata at run time (0x140851168 and
// 0x14085116c). Three steps are taken from the input value; the last state
// is stored in the writable global at 0x140a13e20.
std::uint32_t Hash_Cell_Value(std::uint32_t value) { return foundation::Hash_Cell_Value(value); }

// Same as Hash_Cell_Value, except that the top bits of the last state are
// forced to one before the shift (0x14050eb90 does this; the other two do
// not). The state global is still updated.
std::uint32_t Hash_Item_Value(std::uint32_t value) { return foundation::Hash_Item_Value(value); }

// ---- 0x14050e8c0 -----------------------------------------------------------
// Original name unknown. Calls 0x14050fcd0 first (it refreshes the grid, the
// same on every path), then returns the hash of the cell index stored in the
// table at (x, y). Returns 0 when (x, y) is outside the grid or the cell is -1.
std::uint32_t Grid_Cell_Hash_Direct(Cell_Grid* grid, std::int32_t x, std::int32_t y) {
    leaf::Rebuild_Collision_Grid_UB(grid);
    if (!In_Cell_Range(grid, x, y)) {
        return 0;
    }
    const std::int32_t* table = grid->Cell_Index_Tables_18[grid->Table_Index_b0];
    const std::int32_t cell = table[Cell_Table_Index(grid, x, y)];
    if (cell == -1) {
        return 0;
    }
    return Hash_Cell_Value(static_cast<std::uint32_t>(cell));
}

// ---- 0x14050e9c0 -----------------------------------------------------------
// Original name unknown. Like Grid_Cell_Hash_Direct, but hashes the value
// stored in the record at the cell index (record stride 0x1c, value at +0x14).
std::uint32_t Grid_Cell_Hash_Record(Cell_Grid* grid, std::int32_t x, std::int32_t y) {
    leaf::Rebuild_Collision_Grid_UB(grid);
    if (!In_Cell_Range(grid, x, y)) {
        return 0;
    }
    const std::int32_t* table = grid->Cell_Index_Tables_18[grid->Table_Index_b0];
    const std::int32_t cell = table[Cell_Table_Index(grid, x, y)];
    if (cell == -1) {
        return 0;
    }
    const Grid_Record_Set* set = grid->Record_Sets_30[grid->Table_Index_b0];
    const std::uint32_t value = set->Records_10[static_cast<std::uint32_t>(cell)].Value_14;
    return Hash_Cell_Value(value);
}

// ---- 0x14050eb90 -----------------------------------------------------------
// Original name unknown. Reads the record value for the cell, then looks that
// value up in the table at Item_Sets_60[Table_Index_b0].Items[Table_Index_b4]
// and hashes the table entry (with the wide tail of Hash_Item_Value).
std::uint32_t Grid_Cell_Hash_Item(Cell_Grid* grid, std::int32_t x, std::int32_t y) {
    leaf::Rebuild_Collision_Grid_UB(grid);
    if (!In_Cell_Range(grid, x, y)) {
        return 0;
    }
    const std::int32_t* table = grid->Cell_Index_Tables_18[grid->Table_Index_b0];
    const std::int32_t cell = table[Cell_Table_Index(grid, x, y)];
    if (cell == -1) {
        return 0;
    }
    const Grid_Record_Set* set = grid->Record_Sets_30[grid->Table_Index_b0];
    const std::uint32_t record_value = set->Records_10[static_cast<std::uint32_t>(cell)].Value_14;
    const Grid_Item_Set& item_set = grid->Item_Sets_60[grid->Table_Index_b0];
    const std::uint32_t item_value = item_set.Items_0[grid->Table_Index_b4].Table_0[record_value];
    return Hash_Item_Value(item_value);
}

// ---- 0x1404caea0 -----------------------------------------------------------
// Original name unknown. A per-object dispatcher: the emitter at +0x28 holds an
// owner whose +0x298 pointer is a settings block. The block's flags decide
// which effect passes run on the emitter. Callee names are unknown; the
// argument lists come from the disassembly.
struct Fx_Settings;

struct Fx_Owner {
    std::uint8_t Pad_00[0x78];
    std::uint8_t Sub_78[0x298 - 0x78];  // address handed to callees (owner + 0x78)
    Fx_Settings* Settings_298;
};
static_assert(offsetof(Fx_Owner, Sub_78) == 0x78);
static_assert(offsetof(Fx_Owner, Settings_298) == 0x298);

struct Fx_Emitter {
    std::uint8_t Pad_00[0x28];
    Fx_Owner* Owner_28;
};
static_assert(offsetof(Fx_Emitter, Owner_28) == 0x28);

struct Fx_Settings {
    std::uint8_t Pad_00[0x6c];
    std::uint8_t Flag_6c;
    std::uint8_t Flag_6d;
    std::uint8_t Flag_6e;
    std::uint8_t Flag_6f;
    std::uint8_t Flag_70;
    std::uint8_t Flag_71;
    std::uint8_t Pad_72[0x47c - 0x72];
    float Scale_47c;
    float Scale_480;
    std::uint8_t Pad_484[0x12b0 - 0x484];
    void* Ptr_12b0;
    std::uint8_t Pad_12b8[0x1a60 - 0x12b8];
    void* Ptr_1a60;
    std::uint8_t Pad_1a68[0x2430 - 0x1a68];
    std::int32_t Count_2430;
};
static_assert(offsetof(Fx_Settings, Flag_6c) == 0x6c);
static_assert(offsetof(Fx_Settings, Flag_71) == 0x71);
static_assert(offsetof(Fx_Settings, Scale_47c) == 0x47c);
static_assert(offsetof(Fx_Settings, Scale_480) == 0x480);
static_assert(offsetof(Fx_Settings, Ptr_12b0) == 0x12b0);
static_assert(offsetof(Fx_Settings, Ptr_1a60) == 0x1a60);
static_assert(offsetof(Fx_Settings, Count_2430) == 0x2430);

void Dispatch_Effect_Passes(void* self) {
    auto* emitter = static_cast<Fx_Emitter*>(self);
    Fx_Owner* owner = emitter->Owner_28;
    Fx_Settings* settings = owner->Settings_298;

    if (settings->Ptr_1a60 != nullptr) {
        const std::uintptr_t hit = reinterpret_cast<std::uintptr_t>(leaf::Create_Damage_Effect_ZJ(self, settings->Ptr_1a60,
                                                                static_cast<void*>(owner),
                                                                static_cast<const float*>(static_cast<void*>(owner->Sub_78))));
        if (hit != 0 && settings->Ptr_12b0 != nullptr) {
            // Fifth argument is a float zero on the stack; sixth is a zero byte.
            owner = emitter->Owner_28;
            leaf::Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<std::uint8_t,0x0>(), settings->Ptr_12b0,
                               static_cast<void*>(owner->Sub_78), static_cast<void*>(owner), 0.0f, std::uint8_t{0});
        }
    }

    // Both scales must be strictly positive; a NaN fails the test.
    if (settings->Scale_47c > 0.0f && settings->Scale_480 > 0.0f) {
        owner = emitter->Owner_28;
        leaf::Apply_Area_Damage_ZJ(self, static_cast<void*>(owner), static_cast<const float*>(static_cast<void*>(owner->Sub_78)),
                           nullptr, nullptr);
    }

    if (settings->Flag_6c == 1) {
        leaf::Apply_Radius_Behavior_Disable_AAT(self, static_cast<void*>(settings));
    }
    if (settings->Flag_6e == 1) {
        leaf::Distract_Nearby_Objects_AAH(self, static_cast<void*>(settings));
    }
    if (settings->Flag_6d == 1) {
        leaf::Repair_Nearby_Allies_AAI(self, static_cast<void*>(settings));
    }
    if (settings->Flag_6f == 1) {
        leaf::Capture_Nearby_Units_AAS(self, static_cast<void*>(settings));
    }
    if (settings->Flag_71 == 1) {
        leaf::Apply_Invulnerability_WS(self, static_cast<void*>(settings));
    }
    if (settings->Count_2430 != 0) {
        leaf::Apply_Radius_Modifier_AAG(self, static_cast<void*>(settings));
    }
    if (settings->Flag_70 == 1) {
        leaf::Apply_Type_Aura_AAJ(self, static_cast<void*>(settings));
    }
}

}  // namespace
}  // namespace leaf

REIMPL_REPLACE(0x1404b7570, leaf::Vector16_Erase_At);
REIMPL_REPLACE(0x14050e8c0, leaf::Grid_Cell_Hash_Direct);
REIMPL_REPLACE(0x14050e9c0, leaf::Grid_Cell_Hash_Record);
REIMPL_REPLACE(0x14050eb90, leaf::Grid_Cell_Hash_Item);
REIMPL_REPLACE(0x1404caea0, leaf::Dispatch_Effect_Passes);
