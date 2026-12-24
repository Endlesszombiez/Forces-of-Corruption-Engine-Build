#include "game/camera/tactical_runtime.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/cull_tree.hpp"
// Leaf group gn: small float routines (box union, triangle area, point on a
// clamped line, angle pair store). Original names are unknown for all of
// them; the names describe what each routine computes.

#include "core/hook.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"

namespace leaf {
namespace {

struct Vec3 {
    float X;
    float Y;
    float Z;
};
static_assert(sizeof(Vec3) == 0xc);

// minss/maxss: the result is the second operand unless the first operand
// compares strictly less (min) or strictly greater (max). A NaN in either
// operand gives the second operand, as in the instructions.
float Min_Ss(float dest, float src) {
    return dest < src ? dest : src;
}

float Max_Ss(float dest, float src) {
    return dest > src ? dest : src;
}

// ---- 0x140211790 -----------------------------------------------------------
// Original name unknown. Boxes are stored as center x,y,z followed by the
// half extents x,y,z. The destination becomes the box that bounds both
// inputs. Every component is read before any store, so dest may be `other`.
// Constants: 0x1408007c0 is 0.5f.
struct Center_Half_Box {
    Vec3 Center_0;
    Vec3 Half_C;
};
static_assert(sizeof(Center_Half_Box) == 0x18);

void Box_Union_Center_Half(Center_Half_Box* dest, const Center_Half_Box* other) {engine::graphics::Union_Cull_Box(dest,other);}

// ---- 0x140238350 -----------------------------------------------------------
// Original name unknown. Heron's formula for the triangle p1, p2, p3. The
// three edge lengths are single-precision CRT sqrtf results (0x140776d48) of
// the squared differences; the semi-perimeter and the product are double.
// The product goes to the CRT double sqrt (0x1407862dc) as a tail call, so
// the replacement returns that result. Constant 0x140854fb0 is 0.5.
double Triangle_Area_Heron(const Vec3* p1, const Vec3* p2, const Vec3* p3) {
    const float d12_x = p2->X - p1->X;
    const float d12_y = p2->Y - p1->Y;
    const float d12_z = p2->Z - p1->Z;
    const float d23_x = p3->X - p2->X;
    const float d23_y = p3->Y - p2->Y;
    const float d23_z = p3->Z - p2->Z;
    const float d31_x = p1->X - p3->X;
    const float d31_y = p1->Y - p3->Y;
    const float d31_z = p1->Z - p3->Z;

    const float len_a = foundation::Square_Root(d12_x * d12_x + d12_y * d12_y + d12_z * d12_z);
    const float len_b = foundation::Square_Root(d23_x * d23_x + d23_y * d23_y + d23_z * d23_z);
    const float len_c = foundation::Square_Root(d31_x * d31_x + d31_y * d31_y + d31_z * d31_z);

    const double a = static_cast<double>(len_a);
    const double b = static_cast<double>(len_b);
    const double c = static_cast<double>(len_c);
    const double half_perimeter = (b + a + c) * 0.5;
    const double product = (((half_perimeter - a) * half_perimeter) * (half_perimeter - b)) *
                           (half_perimeter - c);
    return foundation::Square_Root_Double(product);
}

// ---- 0x140261710 -----------------------------------------------------------
// Original name unknown. The object at +0x40 holds two endpoints (A and B)
// with x, y and z stored in separate fields. The routine computes the point
// on the line through A and B at the given depth (z), then clamps the offset
// from B to the distance |Bz - depth| along the direction -A when the
// computed offset is longer. Constant 0x1407ffaf8 is 1.0f and 0x140800860 is
// the sign mask, so negation is exact.
struct Segment_Endpoints {
    std::uint8_t Pad_0[0x8];
    float Ax_8;
    float Bx_c;
    std::uint8_t Pad_10[0x8];
    float Ay_18;
    float By_1c;
    std::uint8_t Pad_20[0x8];
    float Az_28;
    float Bz_2c;
};
static_assert(offsetof(Segment_Endpoints, Ax_8) == 0x8);
static_assert(offsetof(Segment_Endpoints, Bz_2c) == 0x2c);

struct Segment_Owner {
    std::uint8_t Pad_0[0x40];
    Segment_Endpoints* Endpoints_40;
};
static_assert(offsetof(Segment_Owner, Endpoints_40) == 0x40);

void Clamped_Point_Along_Endpoints(Segment_Owner* self, float depth, Vec3* out) {
    const Segment_Endpoints* e = self->Endpoints_40;
    const float depth_offset = depth - e->Bz_2c;
    const float span_z = (e->Bz_2c + -e->Az_28) - e->Bz_2c;
    const float inv_span = 1.0f / span_z;
    const float dx = ((e->Bx_c + -e->Ax_8) - e->Bx_c) * inv_span * depth_offset;
    const float dy = ((e->By_1c + -e->Ay_18) - e->By_1c) * inv_span * depth_offset;
    const float gap = std::fabs(e->Bz_2c - depth);
    const float length = std::sqrt(dy * dy + dx * dx + depth_offset * depth_offset);

    out->Z = depth;
    out->X = dx + e->Bx_c;
    out->Y = dy + e->By_1c;
    if (gap < length) {
        out->X = -e->Ax_8 * gap + e->Bx_c;
        out->Y = -e->Ay_18 * gap + e->By_1c;
        out->Z = -e->Az_28 * gap + e->Bz_2c;
    }
}

// ---- 0x140267ff0 -----------------------------------------------------------
// Original name unknown. Stores two angles at index in the object's angle
// arrays, derives sine/cosine style values from them (the CRT helpers
// 0x140776650 (sin) and 0x140776150 (cos) are used only when the exponent
// bits exceed 0x1d000000; smaller magnitudes use the value itself, and
// cos uses 1.0), and writes one 3-float entry of the table at +0x280 of the
// object at +0x78. The table object is then passed as `this` to a void
// routine (0x140267a70) as a tail call. The index is not bounds-checked in
// the original; callers are expected to pass 0..2.
// Constant 0x14081afc0 is 1.5707964f (pi/2 as float).
struct Float3 {
    float X;
    float Y;
    float Z;
};
static_assert(sizeof(Float3) == 0xc);

struct Angle_Vector_Table {
    std::uint8_t Pad_0[0x70];
    Float3 Vectors_70[3];
};
static_assert(offsetof(Angle_Vector_Table, Vectors_70) == 0x70);

struct Angle_Vector_Table_Owner {
    std::uint8_t Pad_0[0x280];
    Angle_Vector_Table* Table_280;
};
static_assert(offsetof(Angle_Vector_Table_Owner, Table_280) == 0x280);

struct Angle_Pair_Object {
    std::uint8_t Pad_0[0x78];
    Angle_Vector_Table_Owner* Owner_78;
    float Angle_a_80[3];
    float Angle_b_8c[3];
};
static_assert(offsetof(Angle_Pair_Object, Owner_78) == 0x78);
static_assert(offsetof(Angle_Pair_Object, Angle_a_80) == 0x80);
static_assert(offsetof(Angle_Pair_Object, Angle_b_8c) == 0x8c);

// True when the exponent bits of value are above 0x1d000000 (unsigned).
bool Exponent_Above_Small_Threshold(float value) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof bits);
    return (bits & 0x7f800000u) > 0x1d000000u;
}

void Store_Angle_Pair_Vector(Angle_Pair_Object* self, std::int32_t index, float angle_a,
                             float angle_b) {
    self->Angle_a_80[index] = angle_a;
    self->Angle_b_8c[index] = angle_b;

    const bool large_a = Exponent_Above_Small_Threshold(angle_a);
    const float sine_a = large_a ? foundation::Sine(angle_a) : angle_a;
    const float cosine_a = large_a ? foundation::Cosine(angle_a) : 1.0f;

    const float angle_c = 1.5707964f - angle_b;
    const bool large_c = Exponent_Above_Small_Threshold(angle_c);
    const float sine_c = large_c ? foundation::Sine(angle_c) : angle_c;
    const float cosine_c = large_c ? foundation::Cosine(angle_c) : 1.0f;

    Angle_Vector_Table* table = self->Owner_78->Table_280;
    Float3* slot = &table->Vectors_70[index];
    if (slot != nullptr) {
        slot->X = sine_c * sine_a;
        slot->Y = -(sine_c * cosine_a);
        slot->Z = cosine_c;
    }
    // The original tail-jumps here with rcx still equal to the table object.
    leaf::Accumulate_Two_SH_Samples(static_cast<void*>(table));
}

}  // namespace
}  // namespace leaf

REIMPL_REPLACE(0x140238350, leaf::Triangle_Area_Heron);
REIMPL_REPLACE(0x140261710, leaf::Clamped_Point_Along_Endpoints);
REIMPL_REPLACE(0x140267ff0, leaf::Store_Angle_Pair_Vector);
namespace leaf { double Triangle_Area_KX_Entry(const void* a, const void* b, const void* c) { return Triangle_Area_Heron(static_cast<const Vec3*>(a), static_cast<const Vec3*>(b), static_cast<const Vec3*>(c)); } }  // 0x140238350

namespace leaf {
void Store_Angle_Pair_Vector_Entry(void* self, std::int32_t index, float angle_a, float angle_b) {
    Store_Angle_Pair_Vector(static_cast<Angle_Pair_Object*>(self), index, angle_a, angle_b);
}
}  // namespace leaf

namespace engine::camera {
void Clamped_Point_At_Depth(void* owner,float depth,float* out){
 leaf::Clamped_Point_Along_Endpoints(static_cast<leaf::Segment_Owner*>(owner),depth,reinterpret_cast<leaf::Vec3*>(out));
}
}
