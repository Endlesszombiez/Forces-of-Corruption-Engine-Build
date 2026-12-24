#include "game/foundation/trigonometry.hpp"
#include "game/collision/collision_common.hpp"

#include <cstdint>

namespace collision {

namespace {

// Pi as stored by the original (0x40490fdb), used for the degree-to-radian term.
float Pi_Single() noexcept {
    const std::uint32_t bits = 0x40490fdb;
    float value;
    std::memcpy(&value, &bits, sizeof value);
    return value;
}

std::uint32_t Float_Bits(float value) noexcept {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof bits);
    return bits;
}

}  // namespace

// Team bounds record (0x20 bytes): [0] cos, [4] sin, [8] -sin, [0xc] cos,
// [0x10]/[0x14] team position, [0x18]/[0x1c] half-extents plus team padding.
// Each member contributes its component position +/- its object dimensions
// (140396850), and the extents are the min/max over the members. The min/max
// tests are written as the original's "!(a > b)" comparisons, so NaN handling matches.
bool Team_Member_Bounds(void* interface_object, float* out) {
    void* team = Field<void*>(interface_object, 0x28);
    void* list = Field<void*>(team, 0x110);
    if (!list) return false;
    const std::int32_t count = Field<std::int32_t>(list, 0x18);
    if (count == 0) return false;

    float max_x = 0.0f;
    float min_x = 0.0f;
    float max_y = 0.0f;
    float min_y = 0.0f;
    for (std::int32_t i = 0; i < count; ++i) {
        // The team and its member list are re-read every iteration, as in the original.
        void* live_team = Field<void*>(interface_object, 0x28);
        if (!live_team) continue;
        void* live_list = Field<void*>(live_team, 0x110);
        if (!live_list) continue;
        if (i < 0 || i >= Field<std::int32_t>(live_list, 0x18)) continue;
        void* member = Field<void**>(live_list, 0x10)[i];
        if (!member) continue;
        void* component = Field<void*>(member, 0xa8);
        if (!component) continue;

        const float x = Field<float>(component, 0x114);
        const float y = Field<float>(component, 0x118);
        float width = 0.0f;
        float height = 0.0f;
        Collision_Object_Dimensions(member, &width, &height);

        const float lower_y = y - height;
        const float upper_y = y + height;
        const float upper_x = x + width;
        const float lower_x = x - width;
        if (!(lower_y > min_y)) min_y = lower_y;
        if (!(max_y > upper_y)) max_y = upper_y;
        if (!(max_x > upper_x)) max_x = upper_x;
        if (!(lower_x > min_x)) min_x = lower_x;
    }

    team = Field<void*>(interface_object, 0x28);
    // (pi * 2.0) / 360.0 * team heading (+0x8c), in the original's order of operations.
    float angle = (Pi_Single() * 2.0f) / 360.0f;
    angle = angle * Field<float>(team, 0x8c);
    const float padding = Field<float>(Field<void*>(team, 0x298), 0x16ac);

    // Small angles bypass sinf/cosf (the exponent test is on the raw bits).
    const bool small = (Float_Bits(angle) & 0x7f800000) <= 0x1d000000;
    const float sine = small ? angle : foundation::Sine(angle);
    const float cosine = small ? 1.0f : foundation::Cosine(angle);

    team = Field<void*>(interface_object, 0x28);
    const float half_x = (max_x - min_x) * 0.5f + padding;
    const float half_y = (max_y - min_y) * 0.5f + padding;

    Store<float>(out, 0x10, Field<float>(team, 0x78));
    Store<float>(out, 0x14, Field<float>(team, 0x7c));
    Store<float>(out, 0x04, sine);
    Store<float>(out, 0x00, cosine);
    Store<float>(out, 0x08, -sine);
    Store<float>(out, 0x0c, cosine);
    Store<float>(out, 0x18, half_x);
    Store<float>(out, 0x1c, half_y);
    return true;
}

}  // namespace collision

REIMPL_REPLACE(0x140404450, collision::Team_Member_Bounds);
