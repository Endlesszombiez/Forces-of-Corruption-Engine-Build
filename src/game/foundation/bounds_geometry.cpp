#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include <cstddef>
#include <cstdint>
namespace {
struct Affine2Ap {float A_0,B_4,C_8,D_c,Tx_10,Ty_14,X_18,Y_1c;};
static_assert(sizeof(Affine2Ap)==0x20);
struct PairBits {std::uint32_t X,Y;};
struct FourPairs {PairBits Third,Fourth,First,Second;};
static_assert(sizeof(FourPairs)==0x20&&offsetof(FourPairs,First)==0x10&&offsetof(FourPairs,Second)==0x18);
struct Vector2 {float X,Y;};
struct OrientedBox2 {Vector2 AxisX,AxisY,Center;float HalfWidth;};
static_assert(sizeof(OrientedBox2)==0x1c&&offsetof(OrientedBox2,Center)==0x10&&offsetof(OrientedBox2,HalfWidth)==0x18);
struct ScaleOffset_20d310 {float X_0,Y_4;std::uint8_t Pad8[8];float Offset_X_10,Offset_Y_14,Scale_18;};
static_assert(offsetof(ScaleOffset_20d310,Offset_X_10)==0x10&&offsetof(ScaleOffset_20d310,Scale_18)==0x18);
float* Transform_Point_Scale_Offset(void* self, float* out) {
    const auto* t = static_cast<const ScaleOffset_20d310*>(self);
    // All reads happen before the stores, as in the original.
    const float x = t->X_0;
    const float y = t->Y_4;
    const float scale = t->Scale_18;
    const float offset_x = t->Offset_X_10;
    const float offset_y = t->Offset_Y_14;
    out[0] = scale * x + offset_x;
    out[1] = scale * y + offset_y;
    return out;
}
REIMPL_REPLACE(0x14020d310, Transform_Point_Scale_Offset);
}
namespace leaf { float* Transform_Scale_Offset_LS_Entry(void* self, float* out) { return Transform_Point_Scale_Offset(self, out); } } // 0x14020d310
namespace leaf {
float* Affine2_Apply_Plus(void* self, float* out) {
    const auto* m = static_cast<const Affine2Ap*>(self);
    const float x = m->X_18;
    const float y = m->Y_1c;
    const float out0 = y * m->C_8 + x * m->A_0 + m->Tx_10;
    const float out1 = x * m->B_4 + y * m->D_c + m->Ty_14;
    out[1] = out1;
    out[0] = out0;
    return out;
}
REIMPL_REPLACE(0x14020d1c0, leaf::Affine2_Apply_Plus);
float* Affine2_Apply_Minus(void* self, float* out) {
    const auto* m = static_cast<const Affine2Ap*>(self);
    const float x = m->X_18;
    const float y = m->Y_1c;
    const float out0 = x * m->A_0 - y * m->C_8 + m->Tx_10;
    const float out1 = x * m->B_4 - y * m->D_c + m->Ty_14;
    out[1] = out1;
    out[0] = out0;
    return out;
}
REIMPL_REPLACE(0x14020d210, leaf::Affine2_Apply_Minus);
float* Affine2_Apply_Negated_X(void* self, float* out) {
    const auto* m = static_cast<const Affine2Ap*>(self);
    const float x = m->X_18;
    const float y = m->Y_1c;
    const float out0 = y * m->C_8 + (-x) * m->A_0 + m->Tx_10;
    const float out1 = (-x) * m->B_4 + y * m->D_c + m->Ty_14;
    out[1] = out1;
    out[0] = out0;
    return out;
}
REIMPL_REPLACE(0x14020d260, leaf::Affine2_Apply_Negated_X);
float* Affine2_Apply_Negated_XY(void* self, float* out) {
    const auto* m = static_cast<const Affine2Ap*>(self);
    const float x = m->X_18;
    const float y = m->Y_1c;
    const float out0 = (-y) * m->C_8 + (-x) * m->A_0 + m->Tx_10;
    const float out1 = (-x) * m->B_4 + (-y) * m->D_c + m->Ty_14;
    out[1] = out1;
    out[0] = out0;
    return out;
}
REIMPL_REPLACE(0x14020d2b0, leaf::Affine2_Apply_Negated_XY);
void* Construct_Four_Pairs_BS(void* object, const void* first, const void* second, const void* third, const void* fourth) {
    auto* self = static_cast<FourPairs*>(object);
    self->Third = {0, 0}; self->Fourth = {0, 0};
    const auto* c = static_cast<const PairBits*>(third);
    const auto* d = static_cast<const PairBits*>(fourth);
    const auto* a = static_cast<const PairBits*>(first);
    const auto* b = static_cast<const PairBits*>(second);
    self->Third.X = c->X; self->Third.Y = c->Y;
    self->Fourth.X = d->X; self->Fourth.Y = d->Y;
    self->First.X = a->X; self->First.Y = a->Y;
    self->Second.X = b->X; self->Second.Y = b->Y;
    return self;
}
REIMPL_REPLACE(0x14020d080, Construct_Four_Pairs_BS);
}
void* leaf::Box_Lower_Corner(const void* box, void* output) {
    const auto& shape = *static_cast<const OrientedBox2*>(box);
    auto& corner = *static_cast<Vector2*>(output);
    const float y = shape.Center.Y - shape.HalfWidth * shape.AxisX.Y;
    const float x = shape.Center.X - shape.HalfWidth * shape.AxisX.X;
    corner.Y = y;
    corner.X = x;
    return output;
}
REIMPL_REPLACE(0x14020d340, leaf::Box_Lower_Corner);
namespace leaf_fn {namespace {
struct LineBlock {float V0X_00,V0Y_04,V1X_08,V1Y_0C,OriginX_10,OriginY_14,Scale_18,Param_1C;};
struct Vec2 {float X_00,Y_04;};
static_assert(sizeof(LineBlock)==0x20&&offsetof(LineBlock,OriginX_10)==0x10&&offsetof(LineBlock,Param_1C)==0x1c);
}
Vec2* Line_Point_At_Param(const LineBlock* self, Vec2* out) {
    out->X_00 = self->Param_1C * self->V1X_08 + self->OriginX_10;
    out->Y_04 = self->Param_1C * self->V1Y_0C + self->OriginY_14;
    return out;
}
REIMPL_REPLACE(0x14020d380, leaf_fn::Line_Point_At_Param);
Vec2* Line_Point_At_Param_Reverse(const LineBlock* self, Vec2* out) {
    out->Y_04 = self->OriginY_14 - self->Param_1C * self->V1Y_0C;
    out->X_00 = self->OriginX_10 - self->Param_1C * self->V1X_08;
    return out;
}
REIMPL_REPLACE(0x14020d3b0, leaf_fn::Line_Point_At_Param_Reverse);
}
namespace leaf { void* Line_Point_LS_Entry(const void* self, void* out) { return leaf_fn::Line_Point_At_Param(static_cast<const leaf_fn::LineBlock*>(self), static_cast<leaf_fn::Vec2*>(out)); } } // 0x14020d380
namespace leaf { void* Line_Point_Reverse_LS_Entry(const void* self, void* out) { return leaf_fn::Line_Point_At_Param_Reverse(static_cast<const leaf_fn::LineBlock*>(self), static_cast<leaf_fn::Vec2*>(out)); } } // 0x14020d3b0
