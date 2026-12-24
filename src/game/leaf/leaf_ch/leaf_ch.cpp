#include "game/modes/manager.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_frame.hpp"
#include "game/render/irradiance.hpp"
#include "leaf_api_ch.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include <cstddef>
#include <cstdint>
#include <vector>
#include <bit>
#include <xmmintrin.h>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"

namespace leaf {
namespace {
// Original names unknown. Each 40-byte record embeds the counted pair list
// consumed by 0x1404c4e00 at +8 (not an STL vector).
struct PairList {
    std::uint64_t Unknown0;
    void* Entries;
    std::int32_t Count;
    std::uint8_t Unknown14[0xc];
};
struct Record { std::uint64_t Unknown0; PairList Pairs; };
static_assert(sizeof(Record) == 0x28);
static_assert(offsetof(Record, Pairs) == 8);
static_assert(offsetof(PairList, Entries) == 8);
static_assert(offsetof(PairList, Count) == 0x10);
struct DimensionOwner {
    std::uint8_t Prefix[0x658];
    float Scale;
    std::uint8_t Gap65c[0x1610-0x65c];
    std::vector<Record> Records;
    std::uint8_t Gap1628[0x16bc-0x1628];
    float Width, Height;
    std::uint8_t Gap16c4[8];
    float AlternateWidth, AlternateHeight;
};
static_assert(offsetof(DimensionOwner, Scale) == 0x658);
static_assert(offsetof(DimensionOwner, Records) == 0x1610);
static_assert(offsetof(DimensionOwner, Width) == 0x16bc);
static_assert(offsetof(DimensionOwner, Height) == 0x16c0);
static_assert(offsetof(DimensionOwner, AlternateWidth) == 0x16cc);
static_assert(offsetof(DimensionOwner, AlternateHeight) == 0x16d0);
struct ModelBounds { float Center[3], Extent[3]; std::uint8_t Tail[8]; };
static_assert(sizeof(ModelBounds) == 0x20);
static_assert(offsetof(ModelBounds, Extent) == 0xc);

// Keep the original SSE destination/source order. Arithmetic may otherwise be
// commuted by the optimizer, changing which NaN payload survives.
__declspec(noinline) float Ordered_Add_CH(float left, float right) {
    return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(left), _mm_set_ss(right)));
}
__declspec(noinline) float Ordered_Sub_CH(float left, float right) {
    return _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(left), _mm_set_ss(right)));
}
__declspec(noinline) float Ordered_Mul_CH(float left, float right) {
    return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(left), _mm_set_ss(right)));
}



}

// Original name unknown. Index is explicitly uint32 and each helper call is
// followed by a fresh read of the vector's storage and count.
bool Record_Lists_Contain_Key_CH(void* self, void* key) {
    auto* owner = static_cast<DimensionOwner*>(self);
    if (owner->Records.empty()) return false;
    std::uint32_t index = 0;
    do {
        if (Pair_List_Contains_Key(&owner->Records[index].Pairs, key)) return true;
        ++index;
    } while (static_cast<std::uint64_t>(index) < owner->Records.size());
    return false;
}
REIMPL_REPLACE(0x140370630, Record_Lists_Contain_Key_CH);





// Mathematical arrays below have 12 row-major affine-matrix or 27 SH
// coefficients. Original names unknown. Scalar operation/store order is
// intentional, including zero products and alias-visible input reloads.

void Euler_Degrees_Matrix_CH(const float* angles, float* matrix)
{
  float oldA;
  float oldB;
  float sine;
  float angleOrCosine;
  float cosine;
  
  matrix[2] = 0.0f;
  matrix[3] = 0.0f;
  matrix[4] = 0.0f;
  matrix[7] = 0.0f;
  matrix[8] = 0.0f;
  matrix[9] = 0.0f;
  matrix[0] = 1.0f;
  matrix[1] = 0.0f;
  matrix[5] = 1.0f;
  matrix[6] = 0.0f;
  matrix[10] = 1.0f;
  matrix[0xb] = 0.0f;
  angleOrCosine = Ordered_Mul_CH(0.017453292f, angles[2]);
  sine = angleOrCosine;
  if (0x1d000000 < (std::bit_cast<std::uint32_t>(angleOrCosine) & 0x7f800000)) {
    sine = (float)foundation::Sine(angleOrCosine);
  }
  cosine = 1.0f;
  if ((std::bit_cast<std::uint32_t>(angleOrCosine) & 0x7f800000) < 0x1d000001) {
    angleOrCosine = 1.0f;
  }
  else {
    angleOrCosine = (float)foundation::Cosine(angleOrCosine);
  }
  oldA = *matrix;
  oldB = matrix[4];
  *matrix = Ordered_Add_CH(Ordered_Mul_CH(oldA, angleOrCosine), Ordered_Mul_CH(matrix[1], sine));
  matrix[1] = Ordered_Sub_CH(Ordered_Mul_CH(matrix[1], angleOrCosine), Ordered_Mul_CH(oldA, sine));
  matrix[4] = Ordered_Add_CH(Ordered_Mul_CH(oldB, angleOrCosine), Ordered_Mul_CH(matrix[5], sine));
  matrix[5] = Ordered_Sub_CH(Ordered_Mul_CH(matrix[5], angleOrCosine), Ordered_Mul_CH(oldB, sine));
  oldA = matrix[9];
  matrix[9] = Ordered_Sub_CH(Ordered_Mul_CH(oldA, angleOrCosine), Ordered_Mul_CH(matrix[8], sine));
  matrix[8] = Ordered_Add_CH(Ordered_Mul_CH(matrix[8], angleOrCosine), Ordered_Mul_CH(oldA, sine));
  angleOrCosine = Ordered_Mul_CH(0.017453292f, angles[1]);
  sine = angleOrCosine;
  if (0x1d000000 < (std::bit_cast<std::uint32_t>(angleOrCosine) & 0x7f800000)) {
    sine = (float)foundation::Sine(angleOrCosine);
  }
  if ((std::bit_cast<std::uint32_t>(angleOrCosine) & 0x7f800000) < 0x1d000001) {
    angleOrCosine = 1.0f;
  }
  else {
    angleOrCosine = (float)foundation::Cosine(angleOrCosine);
  }
  oldA = *matrix;
  oldB = matrix[4];
  *matrix = Ordered_Sub_CH(Ordered_Mul_CH(oldA, angleOrCosine), Ordered_Mul_CH(matrix[2], sine));
  matrix[2] = Ordered_Add_CH(Ordered_Mul_CH(matrix[2], angleOrCosine), Ordered_Mul_CH(oldA, sine));
  matrix[4] = Ordered_Sub_CH(Ordered_Mul_CH(oldB, angleOrCosine), Ordered_Mul_CH(matrix[6], sine));
  matrix[6] = Ordered_Add_CH(Ordered_Mul_CH(matrix[6], angleOrCosine), Ordered_Mul_CH(oldB, sine));
  oldA = matrix[10];
  matrix[10] = Ordered_Add_CH(Ordered_Mul_CH(oldA, angleOrCosine), Ordered_Mul_CH(matrix[8], sine));
  matrix[8] = Ordered_Sub_CH(Ordered_Mul_CH(matrix[8], angleOrCosine), Ordered_Mul_CH(oldA, sine));
  angleOrCosine = Ordered_Mul_CH(0.017453292f, angles[0]);
  sine = angleOrCosine;
  if (0x1d000000 < (std::bit_cast<std::uint32_t>(angleOrCosine) & 0x7f800000)) {
    sine = (float)foundation::Sine(angleOrCosine);
  }
  if (0x1d000000 < (std::bit_cast<std::uint32_t>(angleOrCosine) & 0x7f800000)) {
    cosine = (float)foundation::Cosine(angleOrCosine);
  }
  angleOrCosine = matrix[1];
  oldA = matrix[5];
  matrix[1] = Ordered_Add_CH(Ordered_Mul_CH(angleOrCosine, cosine), Ordered_Mul_CH(matrix[2], sine));
  matrix[2] = Ordered_Sub_CH(Ordered_Mul_CH(matrix[2], cosine), Ordered_Mul_CH(angleOrCosine, sine));
  angleOrCosine = matrix[9];
  matrix[5] = Ordered_Add_CH(Ordered_Mul_CH(oldA, cosine), Ordered_Mul_CH(matrix[6], sine));
  matrix[6] = Ordered_Sub_CH(Ordered_Mul_CH(matrix[6], cosine), Ordered_Mul_CH(oldA, sine));
  matrix[9] = Ordered_Add_CH(Ordered_Mul_CH(angleOrCosine, cosine), Ordered_Mul_CH(matrix[10], sine));
  matrix[10] = Ordered_Sub_CH(Ordered_Mul_CH(matrix[10], cosine), Ordered_Mul_CH(angleOrCosine, sine));
  return;
}
REIMPL_REPLACE(0x14020b350, Euler_Degrees_Matrix_CH);

void Look_At_Matrix_CH(float* matrix, const float* start, const float* end, float roll)
{
  float horizontalLengthOrCosine;
  float rollCosine;
  float scratchA;
  float scratchB;
  float verticalSine;
  float horizontalX;
  float horizontalY;
  
  verticalSine = end[2] - start[2];
  horizontalX = *end - *start;
  horizontalY = end[1] - start[1];
  scratchA = horizontalY * horizontalY + horizontalX * horizontalX;
  horizontalLengthOrCosine = (float)foundation::Square_Root(scratchA);
  if (scratchA == 0.0f) {
    horizontalY = 0.0f;
    horizontalX = 1.0f;
  }
  else {
    horizontalX = (1.0f / horizontalLengthOrCosine) * horizontalX;
    horizontalY = (1.0f / horizontalLengthOrCosine) * horizontalY;
  }
  rollCosine = 1.0f;
  scratchA = scratchA + verticalSine * verticalSine;
  if (scratchA == 0.0f) {
    verticalSine = 0.0f;
    horizontalLengthOrCosine = 1.0f;
  }
  else {
    scratchA = (float)foundation::Square_Root(scratchA);
    horizontalLengthOrCosine = (1.0f / scratchA) * horizontalLengthOrCosine;
    verticalSine = (1.0f / scratchA) * verticalSine;
  }
  roll = std::bit_cast<float>(std::bit_cast<std::uint32_t>(roll) ^ 0x80000000U);
  matrix[0] = 0.0f;
  matrix[1] = 0.0f;
  matrix[5] = 0.0f;
  matrix[6] = 0.0f;
  matrix[8] = 0.0f;
  matrix[9] = 1.0f;
  matrix[10] = 0.0f;
  matrix[2] = -1.0f;
  matrix[4] = -1.0f;
  matrix[3] = *start;
  matrix[7] = start[1];
  scratchA = start[2];
  *matrix = horizontalX * 0.0f - horizontalY * -1.0f;
  matrix[0xb] = scratchA;
  matrix[4] = horizontalX * -1.0f - horizontalY * 0.0f;
  matrix[8] = horizontalX * 0.0f - horizontalY * 0.0f;
  scratchA = horizontalY * 0.0f - horizontalX * 1.0f;
  matrix[1] = scratchA * verticalSine + horizontalLengthOrCosine * 0.0f;
  matrix[2] = scratchA * horizontalLengthOrCosine - verticalSine * 0.0f;
  scratchB = horizontalX * 0.0f + horizontalY * 0.0f;
  scratchA = horizontalX * 0.0f - horizontalY * 1.0f;
  matrix[5] = scratchA * verticalSine + horizontalLengthOrCosine * 0.0f;
  matrix[6] = scratchA * horizontalLengthOrCosine - verticalSine * 0.0f;
  matrix[10] = scratchB * horizontalLengthOrCosine - verticalSine;
  matrix[9] = scratchB * verticalSine + horizontalLengthOrCosine;
  horizontalLengthOrCosine = roll;
  if (0x1d000000 < (std::bit_cast<std::uint32_t>(roll) & 0x7f800000)) {
    horizontalLengthOrCosine = (float)foundation::Sine(roll);
  }
  if (0x1d000000 < (std::bit_cast<std::uint32_t>(roll) & 0x7f800000)) {
    rollCosine = (float)foundation::Cosine(roll);
  }
  verticalSine = *matrix;
  scratchA = matrix[4];
  *matrix = verticalSine * rollCosine + matrix[1] * horizontalLengthOrCosine;
  matrix[1] = matrix[1] * rollCosine - verticalSine * horizontalLengthOrCosine;
  verticalSine = matrix[8];
  matrix[4] = scratchA * rollCosine + matrix[5] * horizontalLengthOrCosine;
  matrix[5] = matrix[5] * rollCosine - scratchA * horizontalLengthOrCosine;
  matrix[8] = verticalSine * rollCosine + matrix[9] * horizontalLengthOrCosine;
  matrix[9] = matrix[9] * rollCosine - verticalSine * horizontalLengthOrCosine;
  return;
}
REIMPL_REPLACE(0x14022d600, Look_At_Matrix_CH);

void Accumulate_SH_Irradiance_CH(float* coefficients, const float* direction, const float* color, float weight)
{
    engine::graphics::Accumulate_SH_Irradiance(coefficients,direction,color,weight);
}
REIMPL_REPLACE(0x140236550, Accumulate_SH_Irradiance_CH);

namespace {
struct BoundsVertex { float Position[3]; std::uint8_t Other[0x20]; };
struct VertexBoundsOwner {
    std::uint8_t Prefix[0x98];
    std::vector<BoundsVertex> Vertices;
    std::uint8_t Gapb0[0x128-0xb0];
    float Center[3], Extent[3];
};
static_assert(sizeof(BoundsVertex) == 0x2c);
static_assert(offsetof(VertexBoundsOwner, Vertices) == 0x98);
static_assert(offsetof(VertexBoundsOwner, Center) == 0x128);
static_assert(offsetof(VertexBoundsOwner, Extent) == 0x134);
float Maximum(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }
float Minimum(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }
float Absolute(float value) { return std::bit_cast<float>(std::bit_cast<std::uint32_t>(value) & 0x7fffffffU); }
}

// Original name unknown. Fewer than three vertices leave old bounds intact.
// The four-vertex unroll reverses MINSS/MAXSS operand order after its first
// vertex; preserve that choice for NaNs and equal signed zeros.
void Vertex_Bounds_CH(void* self){engine::graphics::Update_Spline_Path_Bounds(self);}
REIMPL_REPLACE(0x14015c6f0, Vertex_Bounds_CH);
}
