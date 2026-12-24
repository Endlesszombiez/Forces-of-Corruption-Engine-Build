#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include <cstddef>
#include "core/hook.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
namespace {
struct AlternateHeightTypeCI {
    std::uint8_t Pad0[0x658];
    float Scale;
    std::uint8_t Pad65c[0x16d0-0x65c];
    float AlternateHeight;
};
static_assert(offsetof(AlternateHeightTypeCI, Scale)==0x658);
static_assert(offsetof(AlternateHeightTypeCI, AlternateHeight)==0x16d0);
}
namespace leaf {
// Original name unknown. Ordinary/model fallback is identical to140372040.
float Alternate_Scaled_Height_CI(void* type) {
    auto* self=static_cast<AlternateHeightTypeCI*>(type);
    if (self->AlternateHeight>0.0f) return self->Scale*self->AlternateHeight;
    return Scaled_Height_CH(type);
}
REIMPL_REPLACE(0x140372100, Alternate_Scaled_Height_CI);
}
