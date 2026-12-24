// Production particle curve sampling and render-settings initialization.
// Recovered implementations moved from KV/HL/NA/AH; no image resolver.
#include "core/hook.hpp"
#include "game/render/particle_curves.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/timing/clock.hpp"
#include <cmath>
#include <cstdlib>
#include <cstddef>
#include <cstdint>

namespace {
#define FIELD(T,M,O) static_assert(offsetof(T,M)==O)
constexpr float kPiFloat = 3.1415927f;
bool Equal_Or_Unordered(float x,float y) { return !(x < y || x > y); }
// ---- 0x140170a20 ------------------------------------------------------------
// Original name unknown. Byte blend at parameter t between lo and hi. The
// int32 mode at +0x28 selects: 1 = cosine ease, 2 = constant (returns the
// first byte), anything else = linear. The linear result is masked to a byte;
// the cosine result is the raw int truncation. When hi == lo the cosine mode
// returns the first byte and the linear mode returns the second byte.
struct Byte_Blend_Mode_Hl {
    std::uint8_t pad_0[0x28];
    std::int32_t Mode_28;
};
static_assert(offsetof(Byte_Blend_Mode_Hl, Mode_28) == 0x28);

std::uint32_t Blend_Byte_By_Mode(void* self, std::uint8_t first, std::uint8_t second,
                                 float t, float lo, float hi) {
    const std::int32_t mode = static_cast<Byte_Blend_Mode_Hl*>(self)->Mode_28;
    if (mode == 1) {
        if (Equal_Or_Unordered(hi, lo)) {
            return first;
        }
        const float phase = ((t - lo) / (hi - lo)) * kPiFloat;
        const float r = std::cos(phase);
        const float f = (1.0f - r) * 0.5f;
        const float value = (1.0f - f) * static_cast<float>(first) + static_cast<float>(second) * f;
        return static_cast<std::uint32_t>(static_cast<std::int32_t>(value));
    }
    if (mode == 2) {
        return first;
    }
    std::uint32_t result = second;
    if (!Equal_Or_Unordered(hi, lo)) {
        const float value = ((hi - t) * static_cast<float>(first) +
                             (t - lo) * static_cast<float>(second)) /
                            (hi - lo);
        result = static_cast<std::uint32_t>(static_cast<std::int32_t>(value));
    }
    return result & 0xff;
}
REIMPL_REPLACE(0x140170a20, Blend_Byte_By_Mode);

// ---- 0x140170b20 ------------------------------------------------------------
// Original name unknown. Float version of the blend above with the same mode
// selection at +0x28 and the same equal-endpoint rules. Returns float in xmm0.
float Blend_Float_By_Mode(void* self, float first, float second, float t, float lo,
                          float hi) {
    const std::int32_t mode = static_cast<Byte_Blend_Mode_Hl*>(self)->Mode_28;
    if (mode == 1) {
        if (Equal_Or_Unordered(hi, lo)) {
            return first;
        }
        const float phase = ((t - lo) / (hi - lo)) * kPiFloat;
        const float r = std::cos(phase);
        const float f = (1.0f - r) * 0.5f;
        return (1.0f - f) * first + f * second;
    }
    if (mode == 2) {
        return first;
    }
    if (Equal_Or_Unordered(hi, lo)) {
        return second;
    }
    return ((hi - t) * first + (t - lo) * second) / (hi - lo);
}
REIMPL_REPLACE(0x140170b20, Blend_Float_By_Mode);

// Settings object initialized by 1401a4e30; original class name unknown.
struct RenderSettings {
    std::int32_t Mode; std::uint32_t Zero4, Zero8, ZeroC;
    float Scale10, Scale14, Scale18, Half1C, Scale20;
    std::uint8_t Flag24, Pad25[3]; float Scale28;
    std::uint8_t Flag2C, Pad2D[3]; float Value30, Scale34, Scale38, Scale3C, Scale40;
    std::uint8_t Flag44;
};
FIELD(RenderSettings, Mode, 0); FIELD(RenderSettings, Zero4, 4); FIELD(RenderSettings, Zero8, 8);
FIELD(RenderSettings, ZeroC, 0xc); FIELD(RenderSettings, Scale10, 0x10); FIELD(RenderSettings, Scale14, 0x14);
FIELD(RenderSettings, Scale18, 0x18); FIELD(RenderSettings, Half1C, 0x1c); FIELD(RenderSettings, Scale20, 0x20);
FIELD(RenderSettings, Flag24, 0x24); FIELD(RenderSettings, Scale28, 0x28); FIELD(RenderSettings, Flag2C, 0x2c);
FIELD(RenderSettings, Value30, 0x30); FIELD(RenderSettings, Scale34, 0x34); FIELD(RenderSettings, Scale38, 0x38);
FIELD(RenderSettings, Scale3C, 0x3c); FIELD(RenderSettings, Scale40, 0x40); FIELD(RenderSettings, Flag44, 0x44);
template<class T> struct Curve_Key_KV { T Value; std::uint8_t Padding[4-sizeof(T)]; float Time; };
// A separate specialization avoids a zero-sized padding array for float keys.
template<> struct Curve_Key_KV<float> { float Value; float Time; };
template<class T> struct Curve_KV {
    game_stl::Vector<Curve_Key_KV<T>> Keys;
    T First; std::uint8_t Padding[8-sizeof(T)]; T Last;
};
static_assert(sizeof(Curve_Key_KV<std::uint8_t>) == 8);
static_assert(sizeof(Curve_Key_KV<float>) == 8);
using Byte_Curve_KV = Curve_KV<std::uint8_t>;
using Float_Curve_KV = Curve_KV<float>;
FIELD(Byte_Curve_KV, Keys, 0); FIELD(Byte_Curve_KV, First, 0x18); FIELD(Byte_Curve_KV, Last, 0x20);
FIELD(Float_Curve_KV, Keys, 0); FIELD(Float_Curve_KV, First, 0x18); FIELD(Float_Curve_KV, Last, 0x20);
FIELD(Curve_Key_KV<std::uint8_t>, Value, 0); FIELD(Curve_Key_KV<std::uint8_t>, Time, 4);
FIELD(Curve_Key_KV<float>, Value, 0); FIELD(Curve_Key_KV<float>, Time, 4);
template<class T, class Blend> std::uint64_t Sample_Curve(Curve_KV<T>* self, T* out, std::int32_t count, Blend blend) {
    const auto size = self->Keys.First ? self->Keys.Last - self->Keys.First : 0;
    std::uint64_t result = static_cast<std::uint64_t>(size);
    if (size == 0) {
        if (count > 0) {
            const float step = 1.0f / static_cast<float>(count);
            for (std::int32_t i = 0; i < count; ++i) {
                const float t = static_cast<float>(i) * step;
                const auto blended = blend(self, self->First, self->Last, t, 0.0f, 1.0f);
                *out++ = static_cast<T>(blended);
                if constexpr (sizeof(T) == 1) result = blended;
            }
        }
        return result;
    }
    const float first_time = self->Keys.First[0].Time;
    const float last_time = self->Keys.First[size-1].Time;
    const T last_value = self->Keys.First[size-1].Value;
    if (count <= 0) return result;
    const float step = 1.0f / static_cast<float>(count);
    for (std::int32_t i = 0; i < count; ++i) {
        const float t = static_cast<float>(i) * step;
        T a, b; float lo, hi;
        if (!(t > first_time)) {
            a = self->First; b = self->Keys.First[0].Value; lo = 0.0f; hi = first_time;
        } else if (t > last_time) {
            a = last_value; b = self->Last; lo = last_time; hi = 1.0f;
        } else {
            auto* keys = self->Keys.First;
            if (!(t >= keys[0].Time)) {
                a = self->First; b = keys[0].Value; lo = 0.0f; hi = first_time;
            } else {
                const auto intervals = static_cast<std::uint64_t>(self->Keys.Last - keys) - 1;
                std::int32_t found = -1;
                if (intervals != 0) {
                    std::uint32_t j = 0;
                    do {
                        if (t >= keys[j].Time && !(t > keys[static_cast<std::uint32_t>(j + 1)].Time)) {
                            found = static_cast<std::int32_t>(j); break;
                        }
                        ++j;
                    } while (j < intervals);
                }
                if (found == -3) {
                    a = self->First; b = keys[0].Value; lo = 0.0f; hi = first_time;
                } else {
                    // Original fallback is index -1, including its preceding-record read.
                    a = keys[found].Value; b = keys[static_cast<std::int64_t>(found) + 1].Value;
                    lo = keys[found].Time; hi = keys[static_cast<std::int64_t>(found) + 1].Time;
                }
            }
        }
        const auto blended = blend(self, a, b, t, lo, hi);
        *out++ = static_cast<T>(blended);
        if constexpr (sizeof(T) == 1) result = blended;
    }
    return result;
}
} // namespace

namespace leaf { std::uint32_t Blend_Byte_KV_Entry(void* self, std::uint8_t first, std::uint8_t second, float t, float lo, float hi) { return Blend_Byte_By_Mode(self, first, second, t, lo, hi); } float Blend_Float_KV_Entry(void* self, float first, float second, float t, float lo, float hi) { return Blend_Float_By_Mode(self, first, second, t, lo, hi); } }  // 0x140170a20, 0x140170b20

namespace leaf {
std::uint64_t Sample_Byte_Curve_KV(void* self, std::uint8_t* out, std::int32_t count) {
    return Sample_Curve(static_cast<Byte_Curve_KV*>(self), out, count, Blend_Byte_KV_Entry);
}
REIMPL_REPLACE(0x14016fa40, leaf::Sample_Byte_Curve_KV);

void Sample_Float_Curve_KV(void* self, float* out, std::int32_t count) {
    Sample_Curve(static_cast<Float_Curve_KV*>(self), out, count, Blend_Float_KV_Entry);
}
REIMPL_REPLACE(0x14016fc60, leaf::Sample_Float_Curve_KV);

void* Initialize_Render_Settings_NA(void* self) {
    const auto seed = engine::timing::Clock_Ticks();
    std::srand(seed);
    auto* s = static_cast<RenderSettings*>(self);
    s->Scale10 = 1.0f; s->Zero4 = 0; s->Zero8 = 0; s->ZeroC = 0;
    s->Flag24 = 0; s->Flag2C = 0; s->Flag44 = 0;
    s->Scale14 = 1.0f; s->Scale18 = 1.0f; s->Half1C = 0.5f; s->Scale20 = 1.0f;
    s->Scale38 = 1.0f; s->Scale3C = 1.0f; s->Scale40 = 1.0f; s->Scale28 = 1.0f;
    s->Value30 = 2.0f; s->Scale34 = 1.0f; s->Mode = 2;
    return self;
}
REIMPL_REPLACE(0x1401a4e30, leaf::Initialize_Render_Settings_NA);

} // namespace leaf

namespace {
// ---- 0x1401a58f0 ------------------------------------------------------------
// Original name unknown. Writes the componentwise min and max of two points
// into a box: Min at +4..+0xc, Max at +0x10..+0x18. The min/max steps use the
// MINSS/MAXSS operand order (dest < src ? dest : src, dest > src ? dest : src),
// so NaN inputs behave as the original does.
struct MinMaxBox_58f0 {
    std::uint8_t Pad0[4];
    float Min_X_4;
    float Min_Y_8;
    float Min_Z_c;
    float Max_X_10;
    float Max_Y_14;
    float Max_Z_18;
};
static_assert(offsetof(MinMaxBox_58f0, Min_X_4) == 0x4);
static_assert(offsetof(MinMaxBox_58f0, Min_Z_c) == 0xc);
static_assert(offsetof(MinMaxBox_58f0, Max_X_10) == 0x10);
static_assert(offsetof(MinMaxBox_58f0, Max_Z_18) == 0x18);

struct Point_58f0 {
    float X_0;
    float Y_4;
    float Z_8;
};

float Min_Scalar_58f0(float dest, float src) {
    return dest < src ? dest : src;
}

float Max_Scalar_58f0(float dest, float src) {
    return dest > src ? dest : src;
}

} // namespace

void engine::render::Min_Max_Of_Two_Points(void* out_box, const void* first_point, const void* second_point) {
    auto* out = static_cast<MinMaxBox_58f0*>(out_box);
    const auto* a = static_cast<const Point_58f0*>(first_point);
    const auto* b = static_cast<const Point_58f0*>(second_point);
    const float a_x = a->X_0;
    out->Min_X_4 = a_x;
    out->Min_Y_8 = a->Y_4;
    out->Min_Z_c = a->Z_8;
    out->Max_X_10 = b->X_0;
    out->Max_Y_14 = b->Y_4;
    out->Max_Z_18 = b->Z_8;
    out->Min_X_4 = Min_Scalar_58f0(a_x, b->X_0);
    out->Min_Y_8 = Min_Scalar_58f0(b->Y_4, out->Min_Y_8);
    out->Min_Z_c = Min_Scalar_58f0(b->Z_8, out->Min_Z_c);
    out->Max_X_10 = Max_Scalar_58f0(out->Max_X_10, a->X_0);
    out->Max_Y_14 = Max_Scalar_58f0(out->Max_Y_14, a->Y_4);
    out->Max_Z_18 = Max_Scalar_58f0(out->Max_Z_18, a->Z_8);
}
REIMPL_REPLACE(0x1401a58f0, engine::render::Min_Max_Of_Two_Points);


#undef FIELD
