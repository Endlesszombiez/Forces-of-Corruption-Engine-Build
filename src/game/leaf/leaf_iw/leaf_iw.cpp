#include "game/leaf/leaf_rt/leaf_api_rt.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
// Leaf group iw: 25 small original functions from the assignment list. Ten are
// recovered here (see REPORT.txt for the other fifteen and why they were
// skipped). The original names are unknown; the names describe what each
// routine does. Float constants in .rdata are written as literals (the address
// is in the comment); values in writable .data (0x140b2c3xx, 0x140b3962x) are
// read at run time.

#include "core/hook.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/net/bit_stream.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

// The CRT math functions are called through reimpl::call, as in the rest of the
// game code: cosf 0x140776150, sinf 0x140776650, sqrtf 0x140776d48.

// Small-angle guard of the original: when the exponent bits of the argument are
// at or below 0x1d000000 (unsigned), cos(x) is taken as 1.0 and sin(x) as x.
bool Is_Tiny_Angle(float value) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof bits);
    return (bits & 0x7f800000u) <= 0x1d000000u;
}

float Cosine_Or_One(float angle) {
    return Is_Tiny_Angle(angle) ? 1.0f : foundation::Cosine(angle);
}

// ---- 0x14014ad00 ------------------------------------------------------------
// Original name unknown. Stores two angles a and b and derived cosines of their
// half angles: +0x108 = a, +0x10c = b, +0x110 = cos(b/2), and
// +0x114 = 1.0 / (cos(a/2) - cos(b/2)). cos is taken as 1.0 for tiny arguments.
struct Angle_Pair_Object {
    std::uint8_t pad_0[0x108];
    float A;
    float B;
    float Cos_Half_B;
    float Inverse_Cos_Difference;
};
static_assert(offsetof(Angle_Pair_Object, A) == 0x108);
static_assert(offsetof(Angle_Pair_Object, B) == 0x10c);
static_assert(offsetof(Angle_Pair_Object, Cos_Half_B) == 0x110);
static_assert(offsetof(Angle_Pair_Object, Inverse_Cos_Difference) == 0x114);

void Set_Angle_Pair_Cosines(void* self, float a, float b) {
    auto* object = static_cast<Angle_Pair_Object*>(self);
    object->B = b;
    object->A = a;
    const float half_b = b * 0.5f;  // .rdata 0x1408007c0 is 0.5
    object->Cos_Half_B = Cosine_Or_One(half_b);
    const float half_a = a * 0.5f;
    const float cos_half_a = Cosine_Or_One(half_a);
    // The original evaluates cos(b/2) a second time for the difference.
    const float cos_half_b = Cosine_Or_One(half_b);
    object->Inverse_Cos_Difference = 1.0f / (cos_half_a - cos_half_b);  // 1.0 at 0x1407ffaf8
}
REIMPL_REPLACE(0x14014ad00, Set_Angle_Pair_Cosines);

// ---- 0x1401f9910 ------------------------------------------------------------
// Original name unknown. Multiplies the four floats at `self` by `scale`, clamps
// each product into [0, 1] (a negative product becomes 0; the minss tail keeps
// NaN as is), stores the clamped values back into `self` and into `out`, and
// returns `out` (the original leaves the out pointer in rax).
float Clamp_Product_Unit_Or_Zero(float value) {
    if (0.0f > value) return 0.0f;
    return (1.0f < value) ? 1.0f : value;  // movaps 1.0; minss
}

float* Scale_Clamp_Vector4(float* self, float* out, float scale) {
    const float x = Clamp_Product_Unit_Or_Zero(scale * self[0]);
    self[0] = x;
    const float y = Clamp_Product_Unit_Or_Zero(scale * self[1]);
    self[1] = y;
    const float z = Clamp_Product_Unit_Or_Zero(scale * self[2]);
    self[2] = z;
    const float w = Clamp_Product_Unit_Or_Zero(scale * self[3]);
    self[3] = w;
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
    return out;
}
REIMPL_REPLACE(0x1401f9910, Scale_Clamp_Vector4);

// ---- 0x14020bdc0 ------------------------------------------------------------
// Original name unknown. Classifies a sphere (x, y, z, radius at the argument)
// against six planes stored at +0x30 (16 bytes each: a, b, c, d; the signed
// distance is a*x + b*y + c*z - d). Returns 1 as soon as one plane has the
// sphere entirely on its positive side (distance > radius). Otherwise every
// plane contributes 2 (distance < -radius) or 8 (straddles), and the result is
// 2 when all six contribute 2, else 8.
struct Plane_Coefficients {
    float A;
    float B;
    float C;
    float D;
};
static_assert(sizeof(Plane_Coefficients) == 0x10);

struct Six_Plane_Object {
    std::uint8_t pad_0[0x30];
    Plane_Coefficients Planes[6];
};
static_assert(offsetof(Six_Plane_Object, Planes) == 0x30);
static_assert(sizeof(Six_Plane_Object) == 0x90);

struct Sphere_Query {
    float X;
    float Y;
    float Z;
    float Radius;
};
static_assert(sizeof(Sphere_Query) == 0x10);

std::uint32_t Classify_Sphere_Six_Planes(void* self, void* sphere) {
    auto* object = static_cast<Six_Plane_Object*>(self);
    const auto* query = static_cast<const Sphere_Query*>(sphere);
    std::uint32_t combined = 0;
    for (int index = 0; index < 6; ++index) {
        const Plane_Coefficients& plane = object->Planes[index];
        const float distance = ((query->X * plane.A + query->Y * plane.B) + query->Z * plane.C) - plane.D;
        const float radius = query->Radius;
        if (distance > radius) return 1u;
        const std::uint32_t code = (-radius > distance) ? 2u : 8u;
        combined |= code;
    }
    return combined == 2u ? 2u : 8u;
}
REIMPL_REPLACE(0x14020bdc0, Classify_Sphere_Six_Planes);

// ---- Segment tests against the planes (0x140232f20 and 0x140233010) ---------
// Both routines test four segments of the object against one plane through
// Intersect_Plane_Line_CO (0x140233de0) and AND the results. Every call is made;
// a null result (or fraction) pointer skips only that one call and leaves the
// running result unchanged.
struct Plane_Segment_Object {
    std::uint8_t pad_0[0x90];
    float Start[4][3];  // +0x90, +0x9c, +0xa8, +0xb4
    float End[4][3];    // +0xc0, +0xcc, +0xd8, +0xe4
};
static_assert(offsetof(Plane_Segment_Object, Start) == 0x90);
static_assert(offsetof(Plane_Segment_Object, End) == 0xc0);

// 0x140232f20: each of the four results is optional (null skips that segment).
bool Test_Four_Plane_Segments(void* self, const float* plane, float* result0, float* result1,
                              float* result2, float* result3) {
    auto* object = static_cast<Plane_Segment_Object*>(self);
    bool all = true;
    float* results[4] = {result0, result1, result2, result3};
    for (int index = 0; index < 4; ++index) {
        if (results[index] == nullptr) continue;
        const bool hit = leaf::Intersect_Plane_Line_CO(plane, object->Start[index], object->End[index],
                                                       results[index], nullptr);
        all = all && hit;
    }
    return all;
}
REIMPL_REPLACE(0x140232f20, Test_Four_Plane_Segments);

// 0x140233010: all four segments are always tested; each writes three floats at
// results + 0, 3, 6, 9 and a fraction at fractions + 0, 1, 2, 3.
bool Test_Four_Plane_Segments_With_Fractions(void* self, const float* plane, float* results,
                                             float* fractions) {
    auto* object = static_cast<Plane_Segment_Object*>(self);
    bool all = true;
    for (int index = 0; index < 4; ++index) {
        const bool hit = leaf::Intersect_Plane_Line_CO(plane, object->Start[index], object->End[index],
                                                       results + 3 * index, fractions + index);
        all = all && hit;
    }
    return all;
}
REIMPL_REPLACE(0x140233010, Test_Four_Plane_Segments_With_Fractions);

// ---- 0x140234710 ------------------------------------------------------------
// Original name unknown. Conjugates and normalizes a quaternion stored as four
// floats (x, y, z, w): x, y and z are negated and all four are scaled by
// 1 / |q|, where |q| = sqrtf(((x*x + y*y) + z*z) + w*w).
struct Quaternion_Floats {
    float X;
    float Y;
    float Z;
    float W;
};
static_assert(sizeof(Quaternion_Floats) == 0x10);

void Conjugate_And_Normalize_Quaternion(void* self) {
    auto* q = static_cast<Quaternion_Floats*>(self);
    const float length_squared = ((q->X * q->X + q->Y * q->Y) + q->Z * q->Z) + q->W * q->W;
    const float length = foundation::Square_Root(length_squared);
    const float inverse = 1.0f / length;  // 1.0 at 0x1407ffaf8
    q->X = (-q->X) * inverse;  // sign mask 0x140800860 (-0.0f)
    q->Y = (-q->Y) * inverse;
    q->Z = (-q->Z) * inverse;
    q->W = inverse * q->W;
}
REIMPL_REPLACE(0x140234710, Conjugate_And_Normalize_Quaternion);

// ---- 0x1403aba90 ------------------------------------------------------------
// Original name unknown. A float curve over x with six writable constants:
//   t = (c384 / c380) * x
//   a = c380 * cos(t) - c388,  b = c380 * sin(t) - c38c
//   result = sqrtf((b*b + a*a) + c390*c390) - c394 * x
// cos(t) is 1.0 and sin(t) is t for tiny t (the same guard as the trig helpers).
float Arc_Offset_Curve(float x) {
    const float scale = leaf::Curved_Intercept_State().Radius;
    const float ratio = leaf::Curved_Intercept_State().Travel_Per_Second / scale;
    const float t = ratio * x;
    const bool tiny = Is_Tiny_Angle(t);
    const float cosine = tiny ? 1.0f : foundation::Cosine(t);
    const float sine = tiny ? t : foundation::Sine(t);
    const float a = scale * cosine - leaf::Curved_Intercept_State().Origin_X;
    const float b = scale * sine - leaf::Curved_Intercept_State().Origin_Y;
    const float c = leaf::Curved_Intercept_State().Origin_Z;
    const float length = foundation::Square_Root(((b * b) + (a * a)) + c * c);
    return length - leaf::Curved_Intercept_State().Projectile_Per_Second * x;
}
REIMPL_REPLACE(0x1403aba90, Arc_Offset_Curve);

// ---- 0x1405d1980 ------------------------------------------------------------
// Original name unknown. Takes the entry 0 of two pointer-span owners (leaf_h's
// Pointer_Span_At_Or_Null) and returns whether the second object lies farther
// from the reference point (globals 0x140b39628, 0x140b3962c, 0x140b39630) than
// the first. Both distances are computed before the comparison.
struct Span_Position_Object {
    std::uint8_t pad_0[0x78];
    float X;
    float Y;
    float Z;
};
static_assert(offsetof(Span_Position_Object, X) == 0x78);
static_assert(offsetof(Span_Position_Object, Z) == 0x80);

float Distance_To_Reference(const Span_Position_Object* position) {
    const float dx = position->X - engine::modes::Formation_Sort_State().Origin[0];
    const float dy = position->Y - engine::modes::Formation_Sort_State().Origin[1];
    const float dz = position->Z - engine::modes::Formation_Sort_State().Origin[2];
    return foundation::Square_Root(((dx * dx) + (dy * dy)) + (dz * dz));
}

bool Is_Second_Span0_Farther_From_Reference(void* first, void* second) {
    const auto* a = static_cast<const Span_Position_Object*>(
        leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(first), 0));
    const float distance_a = Distance_To_Reference(a);
    const auto* b = static_cast<const Span_Position_Object*>(
        leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(second), 0));
    const float distance_b = Distance_To_Reference(b);
    return distance_b > distance_a;
}
REIMPL_REPLACE(0x1405d1980, Is_Second_Span0_Farther_From_Reference);

// ---- 0x1401a88c0 ------------------------------------------------------------
// Original name unknown. Destroys six child slots at +0x18..+0x40 of the object:
// each non-null child goes through the forward-to-field destructor (0x1401a82c0,
// which frees the object at child+8), then the game's sized delete with size 0x20.
// The object itself is not freed and no value is returned.
struct Six_Child_Slot_Object {
    std::uint8_t pad_0[0x18];
    void* Child_18;
    void* Child_20;
    void* Child_28;
    void* Child_30;
    void* Child_38;
    void* Child_40;
};
static_assert(offsetof(Six_Child_Slot_Object, Child_18) == 0x18);
static_assert(offsetof(Six_Child_Slot_Object, Child_40) == 0x40);

void Destroy_Child_Slot_Object(void* child) {
    if (child != nullptr) {
        statics::Forward_To_Field<0x8, 0x140769c94>(child, 0, 0, 0);
        reimpl::call<void>(0x140769c94, child, static_cast<std::uint64_t>(0x20));
    }
}

void Destroy_Six_Child_Slots(void* self) {
    auto* object = static_cast<Six_Child_Slot_Object*>(self);
    Destroy_Child_Slot_Object(object->Child_18);
    Destroy_Child_Slot_Object(object->Child_20);
    Destroy_Child_Slot_Object(object->Child_28);
    Destroy_Child_Slot_Object(object->Child_30);
    Destroy_Child_Slot_Object(object->Child_38);
    Destroy_Child_Slot_Object(object->Child_40);
}
REIMPL_REPLACE(0x1401a88c0, Destroy_Six_Child_Slots);

// ---- 0x140204ef0 ------------------------------------------------------------
// Original name unknown. Writes a wide string into a BitStreamClass: fails
// (false, nothing written) when the text is null or when the remaining bits
// (Write_Limit - Write_Position) are below 16 * length + 8. Otherwise writes the
// length as an 8-bit value and then each character as 16 bits (sign-extended from
// the wchar_t), ignoring each character write's result, and returns true. An
// empty string writes only the length byte.
bool Write_Wide_String_Bits(void* self, const wchar_t* text) {
    if (text == nullptr) return false;
    auto* stream = static_cast<BitStreamClass*>(self);
    std::uint64_t length = 0;
    while (text[length] != 0) ++length;
    const std::int32_t remaining = stream->Write_Limit - stream->Write_Position;
    const std::int32_t needed = static_cast<std::int32_t>((static_cast<std::uint32_t>(length) << 4) + 8u);
    if (remaining < needed) return false;
    if (!stream->Write_Bits(static_cast<std::uint32_t>(static_cast<std::uint8_t>(length)), 8)) return false;
    const std::uint32_t count = static_cast<std::uint32_t>(length);
    for (std::uint32_t index = 0; index < count; ++index) {
        const std::int32_t character = static_cast<std::int16_t>(text[index]);
        stream->Write_Bits(static_cast<std::uint32_t>(character), 16);
    }
    return true;
}
REIMPL_REPLACE(0x140204ef0, Write_Wide_String_Bits);

}  // namespace

namespace engine::modes {bool Compare_Formation_Span_Distance(const void* a,const void* b){return ::Is_Second_Span0_Farther_From_Reference(const_cast<void*>(a),const_cast<void*>(b));}}

namespace leaf {
Curved_Intercept_Parameters& Curved_Intercept_State() noexcept {static Curved_Intercept_Parameters state{};return state;}
float Evaluate_Curved_Intercept_IW(float time){return ::Arc_Offset_Curve(time);}
}
