#include "game/leaf/leaf_ga/leaf_api_ga.hpp"
// Leaf group ga: a three-way sort of 0x28-byte records by a float key, and a
// bounds-checked cell lookup in a two-dimensional int grid.
// The original names are unknown; the names describe what the routines do.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"

namespace {

// ---- 0x14051ffb0 ------------------------------------------------------------
// Original name unknown. Sorts the three 0x28-byte records at a, b and c into
// ascending order of the float key at +0x24, using the same three
// compare-and-swap steps as the original: swap(a, b) if b.key > a.key,
// swap(b, c) if c.key > b.key, then swap(a, b) if b.key > a.key again. A NaN
// key never compares greater, so no swap happens, as in the original's jbe.
struct Sort_Record {
    std::uint8_t Head_0[0x24];
    float Key_24;
};
static_assert(sizeof(Sort_Record) == 0x28);
static_assert(offsetof(Sort_Record, Key_24) == 0x24);

void Swap_Sort_Records(Sort_Record* first, Sort_Record* second) {
    const Sort_Record saved = *first;
    *first = *second;
    *second = saved;
}

void Sort_Three_Records_By_Key24(void* a, void* b, void* c) {
    auto* first = static_cast<Sort_Record*>(a);
    auto* second = static_cast<Sort_Record*>(b);
    auto* third = static_cast<Sort_Record*>(c);
    if (second->Key_24 > first->Key_24) Swap_Sort_Records(first, second);
    if (third->Key_24 > second->Key_24) Swap_Sort_Records(second, third);
    if (second->Key_24 > first->Key_24) Swap_Sort_Records(first, second);
}
REIMPL_REPLACE(0x14051ffb0, Sort_Three_Records_By_Key24);

// ---- 0x14050e810 ------------------------------------------------------------
// Original name unknown. Calls 0x14050fcd0(self, index, xy) first; its result is
// ignored. Returns -1 unless index is 0, the row pointer at grid+0x18[0] is
// non-null, and the point (xy[0], xy[1]) lies inside the grid's x range
// [X0, X0 + width) and y range [Y0, Y0 + height). The result is the int at
// row[x + (y - Y0) * stride - X0].
struct Grid_Cells {
    std::uint8_t Pad_0[0x18];
    std::int32_t** Rows_18;
    std::uint8_t Pad_20[0x68 - 0x20];
    std::int32_t Stride_68;
    std::uint8_t Pad_6c[0xa0 - 0x6c];
    std::int32_t X0_a0;
    std::int32_t Y0_a4;
    std::int32_t Width_a8;
    std::int32_t Height_ac;
};
static_assert(offsetof(Grid_Cells, Rows_18) == 0x18);
static_assert(offsetof(Grid_Cells, Stride_68) == 0x68);
static_assert(offsetof(Grid_Cells, X0_a0) == 0xa0);
static_assert(offsetof(Grid_Cells, Height_ac) == 0xac);

std::int32_t Grid_Cell_Value(void* self, std::int32_t index, void* xy) {
    leaf::Rebuild_Collision_Grid_UB(self);  // rdx/r8 are not read
    if (index != 0) return -1;

    auto* grid = static_cast<Grid_Cells*>(self);
    std::int32_t* row = grid->Rows_18[0];
    if (row == nullptr) return -1;

    const auto* point = static_cast<const std::int32_t*>(xy);
    const std::int32_t x = point[0];
    const std::int32_t y = point[1];
    if (x < grid->X0_a0) return -1;
    if (x >= grid->X0_a0 + grid->Width_a8) return -1;
    if (y < grid->Y0_a4) return -1;
    if (y >= grid->Y0_a4 + grid->Height_ac) return -1;

    // Unsigned arithmetic gives the same bits as the original's 32-bit ops.
    const std::uint32_t offset = static_cast<std::uint32_t>(x) +
                                 static_cast<std::uint32_t>(y - grid->Y0_a4) *
                                     static_cast<std::uint32_t>(grid->Stride_68) -
                                 static_cast<std::uint32_t>(grid->X0_a0);
    return row[static_cast<std::int32_t>(offset)];
}
REIMPL_REPLACE(0x14050e810, Grid_Cell_Value);

}  // namespace

namespace leaf { void Sort_Three_Records_By_Key24_GA(void* a,void* b,void* c) { ::Sort_Three_Records_By_Key24(a,b,c); } }
