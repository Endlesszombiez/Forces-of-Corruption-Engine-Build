#include "color_conversion.hpp"
#include "color_components.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "core/hook.hpp"

namespace engine::graphics {
void Set_Color_From_Bytes(void* color, std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a) {
    leaf_f::Float4_From_Byte_Args(static_cast<float*>(color), r, g, b, a);
}

// ---- 0x1401f9450 ------------------------------------------------------------
// Original name unknown. Stores four float arguments: the first three in
// registers (xmm1..xmm3) and the fourth from the stack.
struct FourFloats_f9450 {
    float A_0;
    float B_4;
    float C_8;
    float D_c;
};
static_assert(sizeof(FourFloats_f9450) == 0x10);

void Store_Four_Floats(void* self, float a, float b, float c, float d) {
    auto* out = static_cast<FourFloats_f9450*>(self);
    out->D_c = d;
    out->A_0 = a;
    out->B_4 = b;
    out->C_8 = c;
}
REIMPL_REPLACE(0x1401f9450, Store_Four_Floats);


// ---- 0x1401f94d0 ----------------------------------------------------------
// cvttss2si: truncating float to int32; NaN and out-of-range values give the
// "integer indefinite" value 0x80000000.
namespace {
std::int32_t Truncate_Float_To_Int32(float value) {
    if (value >= -2147483648.0f && value < 2147483648.0f) {
        return static_cast<std::int32_t>(value);
    }
    return static_cast<std::int32_t>(0x80000000u);
}

} // namespace

// Converts four floats (0..1 color components, x y z w) to bytes with
// (int)(component * 255.0f), truncated to the low byte, and stores each
// into its own byte pointer.
void Float_Color_To_Bytes(const float* color, std::uint8_t* out_x, std::uint8_t* out_y, std::uint8_t* out_z,
                          std::uint8_t* out_w) {
    *out_x = static_cast<std::uint8_t>(Truncate_Float_To_Int32(color[0] * Color_Channel_Divisor));
    *out_y = static_cast<std::uint8_t>(Truncate_Float_To_Int32(color[1] * Color_Channel_Divisor));
    *out_z = static_cast<std::uint8_t>(Truncate_Float_To_Int32(color[2] * Color_Channel_Divisor));
    *out_w = static_cast<std::uint8_t>(Truncate_Float_To_Int32(color[3] * Color_Channel_Divisor));
}
REIMPL_REPLACE(0x1401f94d0, Float_Color_To_Bytes);

}
