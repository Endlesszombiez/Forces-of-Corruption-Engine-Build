// Leaf group fn: small float geometry routines (line points, unit normals, a
// 2x2 transform with origin, and the axis-separation maximum). Original names
// are unknown for all of them; the names describe what each routine computes.

#include "core/hook.hpp"
#include "game/leaf/sum_of_squares_sqrt.hpp"
#include "game/leaf/leaf_fv/leaf_api_fv.hpp"

#include <cstdint>

namespace leaf_fn {
namespace {

// Eight floats read by the line and transform routines. Field names follow
// the role each routine gives them; the layout is the same for every caller.
struct LineBlock {
    float V0X_00;     // 0x00
    float V0Y_04;     // 0x04
    float V1X_08;     // 0x08
    float V1Y_0C;     // 0x0c
    float OriginX_10; // 0x10
    float OriginY_14; // 0x14
    float Scale_18;   // 0x18
    float Param_1C;   // 0x1c
};
static_assert(sizeof(LineBlock) == 0x20);
static_assert(offsetof(LineBlock, OriginX_10) == 0x10);
static_assert(offsetof(LineBlock, Param_1C) == 0x1c);

struct Vec2 {
    float X_00;
    float Y_04;
};
static_assert(sizeof(Vec2) == 0x8);

// Output of the normal routines: a point followed by a direction.
struct PointDir {
    Vec2 Point;
    Vec2 Dir;
};
static_assert(sizeof(PointDir) == 0x10);

// Two axes and a center, the 0x18-byte record read by the axis-separation
// routine at 0x14020dc90 (which reads the center at +0x10).
struct AxisBox {
    Vec2 Axis0_00;
    Vec2 Axis1_08;
    Vec2 Center_10;
};
static_assert(sizeof(AxisBox) == 0x18);

// Scales (Dir.X, Dir.Y) to unit length when the squared length is positive.
// The length is the CRT sqrtf at 0x140776d48. The original compares the
// length as a double against 0; for floats that is the same test as
// comparing in float. The reciprocal is computed once and multiplied into
// both components (Dir.Y first, then Dir.X; the order does not change the
// result).
void Normalize_Dir(PointDir* out) {
    const float length = leaf_math::Sqrt_Sum_Of_Squares(out->Dir.X_00 * out->Dir.X_00 + out->Dir.Y_04 * out->Dir.Y_04);
    if (length > 0.0f) {
        const float inverse = 1.0f / length;
        out->Dir.Y_04 = inverse * out->Dir.Y_04;
        out->Dir.X_00 = inverse * out->Dir.X_00;
    }
}

// ---- 0x14020d380 -----------------------------------------------------------
// Original name unknown. out = (Param * V1X + OriginX, Param * V1Y + OriginY).


// ---- 0x14020d3b0 -----------------------------------------------------------
// Original name unknown. out = (OriginX - Param * V1X, OriginY - Param * V1Y).


// ---- 0x14020d3f0 -----------------------------------------------------------
// Original name unknown. Point = (Scale * V0X + OriginX, Scale * V0Y + OriginY);
// direction = (-V0X, -V0Y) normalized. The direction is written before the
// length is taken, so a zero-length direction keeps the negated values.
PointDir* Scaled_Point_And_Negated_Dir_Unit(const LineBlock* self, PointDir* out) {
    out->Point.X_00 = self->Scale_18 * self->V0X_00 + self->OriginX_10;
    out->Point.Y_04 = self->Scale_18 * self->V0Y_04 + self->OriginY_14;
    out->Dir.X_00 = -self->V0X_00;
    out->Dir.Y_04 = -self->V0Y_04;
    Normalize_Dir(out);
    return out;
}

// ---- 0x14020d4a0 -----------------------------------------------------------
// Original name unknown. Point = (OriginX - Scale * V0X, OriginY - Scale * V0Y);
// direction = (V0X, V0Y) normalized.
PointDir* Offset_Point_And_Dir_Unit(const LineBlock* self, PointDir* out) {
    out->Point.Y_04 = self->OriginY_14 - self->Scale_18 * self->V0Y_04;
    out->Point.X_00 = self->OriginX_10 - self->Scale_18 * self->V0X_00;
    out->Dir.X_00 = self->V0X_00;
    out->Dir.Y_04 = self->V0Y_04;
    Normalize_Dir(out);
    return out;
}

// ---- 0x14020d540 -----------------------------------------------------------
// Original name unknown. Point = (Param * V1X + OriginX, Param * V1Y + OriginY);
// direction = (-V1X, -V1Y) normalized.
PointDir* Line_Point_And_Negated_Dir_Unit(const LineBlock* self, PointDir* out) {
    out->Point.Y_04 = self->Param_1C * self->V1Y_0C + self->OriginY_14;
    out->Point.X_00 = self->Param_1C * self->V1X_08 + self->OriginX_10;
    out->Dir.X_00 = -self->V1X_08;
    out->Dir.Y_04 = -self->V1Y_0C;
    Normalize_Dir(out);
    return out;
}

// ---- 0x14020d5f0 -----------------------------------------------------------
// Original name unknown. Point = (OriginX - Param * V1X, OriginY - Param * V1Y);
// direction = (V1X, V1Y) normalized.
PointDir* Reverse_Point_And_Dir_Unit(const LineBlock* self, PointDir* out) {
    out->Point.Y_04 = self->OriginY_14 - self->Param_1C * self->V1Y_0C;
    out->Point.X_00 = self->OriginX_10 - self->Param_1C * self->V1X_08;
    out->Dir.X_00 = self->V1X_08;
    out->Dir.Y_04 = self->V1Y_0C;
    Normalize_Dir(out);
    return out;
}

// ---- 0x14020db20 -----------------------------------------------------------
// Original name unknown. Applies the 2x2 matrix (V0X, V0Y, V1X, V1Y) to the
// offset of point from the origin: d = point - origin, out = (d.y*V0Y + d.x*V0X,
// d.y*V1Y + d.x*V1X), with the products added in that order.
Vec2* Transform_Point_By_Basis(const LineBlock* self, Vec2* out, const Vec2* point) {
    const float dy = point->Y_04 - self->OriginY_14;
    const float dx = point->X_00 - self->OriginX_10;
    out->X_00 = dy * self->V0Y_04 + dx * self->V0X_00;
    out->Y_04 = dy * self->V1Y_0C + dx * self->V1X_08;
    return out;
}

// ---- 0x14020db70 -----------------------------------------------------------
// Original name unknown. Blends Param (the 0x1c field) with the argument t:
// out = ((Param * V1X + t * V0X) + OriginX, (t * V0Y + Param * V1Y) + OriginY).
Vec2* Blend_Point_With_Argument(const LineBlock* self, Vec2* out, float t) {
    out->Y_04 = t * self->V0Y_04 + self->Param_1C * self->V1Y_0C + self->OriginY_14;
    out->X_00 = self->Param_1C * self->V1X_08 + t * self->V0X_00 + self->OriginX_10;
    return out;
}

// ---- 0x14020dbc0 -----------------------------------------------------------
// Original name unknown. Like the function above with subtraction:
// out = ((t * V0X - Param * V1X) + OriginX, (t * V0Y - Param * V1Y) + OriginY).
Vec2* Blend_Point_Difference_With_Argument(const LineBlock* self, Vec2* out, float t) {
    out->Y_04 = (t * self->V0Y_04 - self->Param_1C * self->V1Y_0C) + self->OriginY_14;
    out->X_00 = (t * self->V0X_00 - self->Param_1C * self->V1X_08) + self->OriginX_10;
    return out;
}

// ---- 0x14020dc10 -----------------------------------------------------------
// Original name unknown. The largest of four axis-separation values: the
// axes of a (Axis0, Axis1) and of b (Axis0, Axis1), each tested by
// 0x14020dc90(a, b, axis). The running maximum is replaced when it is <= the
// next value; the last value is replaced by the maximum only when it is
// strictly smaller. Ties and NaN follow these comparisons exactly.
float Max_Axis_Separation(const AxisBox* a, const AxisBox* b) {
    float best = leaf::Axis_Separation_Gap(const_cast<AxisBox*>(a), const_cast<AxisBox*>(b), &a->Axis0_00.X_00);
    float value = leaf::Axis_Separation_Gap(const_cast<AxisBox*>(a), const_cast<AxisBox*>(b), &a->Axis1_08.X_00);
    if (!(best > value)) {  // comiss/ja: NaN takes the new value
        best = value;
    }
    value = leaf::Axis_Separation_Gap(const_cast<AxisBox*>(a), const_cast<AxisBox*>(b), &b->Axis0_00.X_00);
    if (!(best > value)) {  // comiss/ja: NaN takes the new value
        best = value;
    }
    value = leaf::Axis_Separation_Gap(const_cast<AxisBox*>(a), const_cast<AxisBox*>(b), &b->Axis1_08.X_00);
    if (value < best) {
        value = best;
    }
    return value;
}

}  // namespace
}  // namespace leaf_fn

REIMPL_REPLACE(0x14020d3f0, leaf_fn::Scaled_Point_And_Negated_Dir_Unit);
REIMPL_REPLACE(0x14020d4a0, leaf_fn::Offset_Point_And_Dir_Unit);
REIMPL_REPLACE(0x14020d540, leaf_fn::Line_Point_And_Negated_Dir_Unit);
REIMPL_REPLACE(0x14020d5f0, leaf_fn::Reverse_Point_And_Dir_Unit);
REIMPL_REPLACE(0x14020db20, leaf_fn::Transform_Point_By_Basis);
REIMPL_REPLACE(0x14020db70, leaf_fn::Blend_Point_With_Argument);
REIMPL_REPLACE(0x14020dbc0, leaf_fn::Blend_Point_Difference_With_Argument);
REIMPL_REPLACE(0x14020dc10, leaf_fn::Max_Axis_Separation);
