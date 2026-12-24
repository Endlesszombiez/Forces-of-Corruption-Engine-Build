#include "game/render/color_components.hpp"
#include "float4.hpp"
// Four-float (RGBA-style) helpers. Original names unknown; they operate on a
// float[4] at the first argument and return that pointer.
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"

// Sets all four components to 1.0f (bit pattern 0x3f800000).
float* Float4_Set_One(float* out) {
    out[0] = 1.0f;
    out[1] = 1.0f;
    out[2] = 1.0f;
    out[3] = 1.0f;
    return out;
}
REIMPL_REPLACE(0x1401f92f0, Float4_Set_One);

// Copies four 32-bit words from src to dst (bit copy, no float conversion).
float* Float4_Copy(float* dst, const float* src) {
    // Separate word loads/stores preserve original forward-copy behavior even
    // for overlapping ranges. The temporary also permits unaligned byte ranges
    // without aliasing a float object through a uint32_t pointer.
    auto* d = reinterpret_cast<unsigned char*>(dst);
    const auto* s = reinterpret_cast<const unsigned char*>(src);
    for (unsigned offset = 0; offset < 16; offset += 4) {
        std::uint32_t word;
        std::memcpy(&word, s + offset, 4);
        std::memcpy(d + offset, &word, 4);
    }
    return dst;
}
REIMPL_REPLACE(0x1401f9320, Float4_Copy);

// Stores x, y, z, w in order. The fourth float is the fifth argument (stack).
float* Float4_Set(float* out, float x, float y, float z, float w) {
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
    return out;
}
REIMPL_REPLACE(0x1401f9340, Float4_Set);

// Converts four signed integers to floats, each divided by 255.0f
// (divss, float precision). Components are stored in argument order.
float* Float4_From_Bytes(float* out, std::int32_t a, std::int32_t b, std::int32_t c, std::int32_t d) {
    out[0] = static_cast<float>(a) / engine::graphics::Color_Channel_Divisor;
    out[1] = static_cast<float>(b) / engine::graphics::Color_Channel_Divisor;
    out[2] = static_cast<float>(c) / engine::graphics::Color_Channel_Divisor;
    out[3] = static_cast<float>(d) / engine::graphics::Color_Channel_Divisor;
    return out;
}
REIMPL_REPLACE(0x1401f93e0, Float4_From_Bytes);

namespace leaf {
float* Copy_Float4(float* dst, const float* src) { return ::Float4_Copy(dst, src); }
}

namespace leaf_f {
// 0x1401f9470. Stores four bytes as floats in 0..1 (each divided by 255.0f,
// single precision). Arguments are stored in order.
void Float4_From_Byte_Args(float* out, std::uint8_t a, std::uint8_t b, std::uint8_t c, std::uint8_t d) {
    out[0] = static_cast<float>(a) / engine::graphics::Color_Channel_Divisor;
    out[1] = static_cast<float>(b) / engine::graphics::Color_Channel_Divisor;
    out[2] = static_cast<float>(c) / engine::graphics::Color_Channel_Divisor;
    out[3] = static_cast<float>(d) / engine::graphics::Color_Channel_Divisor;
}
REIMPL_REPLACE(0x1401f9470, Float4_From_Byte_Args);

} // namespace leaf_f
