#include "game/events/factory.hpp"
#include "game/foundation/trigonometry.hpp"
// Angle conversion and BaseEventFactoryClass constructors.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"

namespace leaf_d {
namespace {

// Input record: a float angle in degrees at +0x08.
struct AngleRecord {
    std::uint8_t Unknown00[0x08];
    float Degrees;  // +0x08
};
static_assert(offsetof(AngleRecord, Degrees) == 0x08);

std::uint32_t Float_Bits(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

}  // namespace

// 14041c000. Writes out[0] = cos(radians) and out[1] = sin(radians), where
// radians = (pi * 2 / 360) * Degrees, with the float constants the original
// loads (pi = 0x40490fdb, 2.0f, 360.0f) multiplied left to right. Small values
// (exponent field <= 0x1d000000) skip the libm calls: sin is taken as the
// argument and cos as 1.0f. Returns `out`. The libm calls are the original's
// sinf/cosf at 0x140776650 and 0x140776150 (named by that shortcut).
float* Degrees_To_Cos_Sin(const AngleRecord* angle, float* out) {
    constexpr float kPi = 3.14159274f;  // 0x40490fdb
    const float radians = (kPi * 2.0f) / 360.0f * angle->Degrees;
    const std::uint32_t exponent_bits = Float_Bits(radians) & 0x7f800000u;
    float sine = radians;
    if (exponent_bits > 0x1d000000u) sine = foundation::Sine(radians);
    float cosine = 1.0f;
    if (exponent_bits > 0x1d000000u) cosine = foundation::Cosine(radians);
    out[1] = sine;
    out[0] = cosine;
    return out;
}

// 140596120 is the destructor path: reset the base table, unregister first match.
void* Construct_Base_Event_Factory(void* self) {
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(events::Destroy_Base_Factory(self)));
}
// 1405960f0 constructs and publishes a base factory, returning this.
void* Construct_Base_Event_Factory_Returning_Impl(void* self) {
    return events::Construct_Base_Factory(self);
}

}  // namespace leaf_d

REIMPL_REPLACE(0x14041c000, leaf_d::Degrees_To_Cos_Sin);
void* leaf::Construct_Base_Event_Factory_Returning(void* self) {
    return leaf_d::Construct_Base_Event_Factory_Returning_Impl(self);
}

REIMPL_REPLACE(0x140596120, leaf_d::Construct_Base_Event_Factory);
REIMPL_REPLACE(0x1405960f0, leaf::Construct_Base_Event_Factory_Returning);
namespace leaf { float* Degrees_To_Cos_Sin_LB_Entry(const void* angle, float* out) { return leaf_d::Degrees_To_Cos_Sin(static_cast<const leaf_d::AngleRecord*>(angle), out); } } // 0x14041c000
