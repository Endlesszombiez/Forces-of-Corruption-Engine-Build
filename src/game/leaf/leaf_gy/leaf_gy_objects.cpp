#include "game/leaf/leaf_gy/rectangle_cells.hpp"
#include "game/config/game_constants.hpp"
// Leaf group gy: small routines on collision/component objects and a grid
// visitor. Original names are unknown for all of them; the names describe
// what each routine does.

#include <xmmintrin.h>

#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"

namespace leaf {
namespace {

// Object whose field at +0x298 holds a component pointer (the component is
// read through 0x140372560, 0x140370f00 and 0x140371b10 as in the original).
struct Component_Owner {
    std::uint8_t Pad_0[0x298];
    void* Component_298;
};
static_assert(offsetof(Component_Owner, Component_298) == 0x298);

// Component record: the kind at +0x16a0 is compared for equality.
struct Component_Record {
    std::uint8_t Pad_0[0x16a0];
    std::int32_t Kind_16a0;
};
static_assert(offsetof(Component_Record, Kind_16a0) == 0x16a0);

// Truncates toward zero like cvttss2si (0x80000000 when out of range).
std::int32_t Truncate_Float(float value) {
    return _mm_cvtt_ss2si(_mm_set_ss(value));
}

// ---- 0x1405d0440 -----------------------------------------------------------
// Original name unknown. Sums a term over the object pointers in [first, last).
// Each non-null object whose 0x14041b450(object, 0) result is non-null adds
// (radius * k0 + (double)(speed / extent) * (360 / (pi * 2)) * k1) * 2.0 * 1.02,
// where radius = Collision_Object_Radius(entry), extent = 0x140372560 of the
// component at +0x298 and speed = Collision_Type_Speed(component, entry). The
// first argument (rcx) is not read. Returns 0.0 for an empty range.
float Sum_Angular_Terms(void* /*unused*/, void** first, void** last) {
    float total = 0.0f;
    if (first == last) {
        return total;
    }
    // .rdata constants: pi, 2.0 (double), 360.0, 2.0f, 1.02f.
    const double pi = 3.141592653589793;
    const double two = 2.0;
    const double degrees = 360.0;
    for (void** it = first; it != last; ++it) {
        if (*it == nullptr) {
            continue;
        }
        void* entry = leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(*it), 0);
        if (entry == nullptr) {
            continue;
        }
        // Runtime global at 0x140b16c30 (in .bss/.data, read at run time).
        const float radius = collision::Collision_Object_Radius(entry) * *engine::config::Game_Constants_Field<float,0x1430>();
        auto* owner = static_cast<Component_Owner*>(entry);
        const float extent = leaf::Scaled_Field_38C_By_Mode(owner->Component_298);
        const float speed = collision::Collision_Type_Speed(owner->Component_298, entry);
        const float ratio = speed / extent;
        // Operation order matches the original: (360 / (pi * 2)) * ratio * k.
        double scaled = degrees / (pi * two);
        scaled = scaled * static_cast<double>(ratio);
        scaled = scaled * static_cast<double>(*engine::config::Game_Constants_Field<float,0x1444>());
        float term = radius + static_cast<float>(scaled);
        term = term * 2.0f;
        term = term * 1.02f;
        total = total + term;
    }
    return total;
}
REIMPL_REPLACE(0x1405d0440, Sum_Angular_Terms);

// ---- 0x14067ea40 -----------------------------------------------------------
// Original name unknown. Tests whether two objects' extents overlap on two
// axes. Both objects must have a non-null component at +0x298; equal
// components overlap at once; components of different kinds at +0x16a0 do
// not. Otherwise each object's extent is 0x140371b10(component) * 20 * 0.5 and
// the object's two bounds come from Collision_Object_Dimensions. The result
// is true only when both one-sided tests pass (comiss with NaN fails them).
bool Objects_Overlap_Two_Axes(void* /*unused*/, void* first, void* second) {
    if (first == nullptr || second == nullptr) {
        return false;
    }
    void* component_a = static_cast<Component_Owner*>(first)->Component_298;
    if (component_a == nullptr) {
        return false;
    }
    void* component_b = static_cast<Component_Owner*>(second)->Component_298;
    if (component_b == nullptr) {
        return false;
    }
    if (component_a == component_b) {
        return true;
    }
    if (static_cast<Component_Record*>(component_a)->Kind_16a0 !=
        static_cast<Component_Record*>(component_b)->Kind_16a0) {
        return false;
    }
    float a_first = 0.0f;
    float a_second = 0.0f;
    float b_first = 0.0f;
    float b_second = 0.0f;
    collision::Collision_Object_Dimensions(first, &a_first, &a_second);
    collision::Collision_Object_Dimensions(second, &b_first, &b_second);

    float a_half = tiny::Get_Float_Field<0x16d4>(component_a);
    a_half = a_half * 20.0f;
    a_half = a_half * 0.5f;
    float b_half = tiny::Get_Float_Field<0x16d4>(component_b);
    b_half = b_half * 20.0f;
    b_half = b_half * 0.5f;

    // Written as >= so that NaN fails, as comiss with jb does in the original.
    const bool b_side_ok = (b_half + b_first >= a_first) && (b_half + b_second >= a_second);
    const bool a_side_ok = (a_half + a_first >= b_first) && (a_half + a_second >= b_second);
    return b_side_ok && a_side_ok;
}
REIMPL_REPLACE(0x14067ea40, Objects_Overlap_Two_Axes);

// ---- 0x140654b70 -----------------------------------------------------------
// Original name unknown. The object is a grid with its origin at +0xa0/+0xa4,
// column and row counts at +0xb0/+0xb4 and cell size at +0xb8 (width) and
// +0xbc (height). The rectangle (x, y, w, h) at param_2 is mapped to a range
// of cells: columns from trunc((x - ox) / cw) (clamped to 0) to
// min(cols - 1, trunc((x - ox + w) / cw)); rows from trunc((oy - (y + h)) /
// ch) (clamped to 0) to min(rows - 1, trunc((oy - y) / ch)). The callee
// 0x140654d90 is run on every cell (column in edx, row in r8d, the entry r8
// and r9 values, then the two stack arguments) and the results are OR-ed.
struct Cell_Grid {
    std::uint8_t Pad_0[0xa0];
    float Origin_x_a0;
    float Origin_y_a4;
    std::uint8_t Pad_a8[0xb0 - 0xa8];
    std::int32_t Columns_b0;
    std::int32_t Rows_b4;
    float Cell_width_b8;
    float Cell_height_bc;
};
static_assert(offsetof(Cell_Grid, Origin_x_a0) == 0xa0);
static_assert(offsetof(Cell_Grid, Columns_b0) == 0xb0);
static_assert(offsetof(Cell_Grid, Rows_b4) == 0xb4);
static_assert(offsetof(Cell_Grid, Cell_width_b8) == 0xb8);
static_assert(offsetof(Cell_Grid, Cell_height_bc) == 0xbc);

std::uint32_t Visit_Grid_Cells_Overlapping_Rect(void* self, const float* rect, std::uintptr_t param_3,
                                                std::uintptr_t param_4, std::uint8_t param_5,
                                                std::uintptr_t param_6) {
    auto* grid = static_cast<Cell_Grid*>(self);
    const float x = rect[0];
    const float y = rect[1];
    const float w = rect[2];
    const float h = rect[3];

    std::int32_t col_begin = Truncate_Float((x - grid->Origin_x_a0) / grid->Cell_width_b8);
    if (col_begin < 0) {
        col_begin = 0;
    }
    std::int32_t col_end = grid->Columns_b0 - 1;
    const std::int32_t col_candidate = Truncate_Float(((x - grid->Origin_x_a0) + w) / grid->Cell_width_b8);
    if (col_candidate < col_end) {
        col_end = col_candidate;
    }

    std::int32_t row_end = grid->Rows_b4 - 1;
    const std::int32_t row_candidate = Truncate_Float((grid->Origin_y_a4 - y) / grid->Cell_height_bc);
    if (row_candidate < row_end) {
        row_end = row_candidate;
    }
    std::int32_t row_begin = Truncate_Float((grid->Origin_y_a4 - (h + y)) / grid->Cell_height_bc);
    if (row_begin < 0) {
        row_begin = 0;
    }

    std::uint32_t result = 0;
    for (std::int32_t row = row_begin; row <= row_end; ++row) {
        for (std::int32_t col = col_begin; col <= col_end; ++col) {
            result |= static_cast<std::uint32_t>(leaf::Match_Grid_Units_NI(self, col, row, reinterpret_cast<void*>(param_3), reinterpret_cast<void*>(param_4), param_5,
                                                  reinterpret_cast<void*>(param_6)));
        }
    }
    return result;
}
REIMPL_REPLACE(0x140654b70, Visit_Grid_Cells_Overlapping_Rect);

}  // namespace
}  // namespace leaf
namespace leaf {
std::uint32_t Visit_Grid_Cells_Overlapping_Rect_GY(void* self,const float* rect,void* selector,void* player,std::uint8_t flag,void* excluded) {
    return Visit_Grid_Cells_Overlapping_Rect(self,rect,reinterpret_cast<std::uintptr_t>(selector),reinterpret_cast<std::uintptr_t>(player),flag,reinterpret_cast<std::uintptr_t>(excluded));
}
}
