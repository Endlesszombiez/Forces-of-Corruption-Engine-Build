#include "sfx_order.hpp"
#include "sfx_active.hpp"
#include "lifecycle.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "core/hook.hpp"
#include <cstdlib>
#include <stdexcept>
#include <xmmintrin.h>
namespace audio {
namespace {
const ActiveSFX* Event(const void* slot) {
    if (!slot) throw std::invalid_argument("SFX comparator has no pointer slot");
    const auto* event = static_cast<const ActiveSFX*>(*static_cast<void* const*>(slot));
    if (!event) throw std::invalid_argument("SFX comparator has no event");
    if (event->Kind > 3)
        throw std::logic_error("SFX comparator unknown-kind stack dependency is unreconstructed");
    return event;
}
GameObjectClass* Attachment(const ActiveSFX& event) {
    auto* object = static_cast<GameObjectClass*>(event.Attached);
    if (!object)
        throw std::logic_error("SFX comparator missing-attachment stack dependency is unreconstructed");
    if (!object->Type) throw std::logic_error("SFX comparator attachment has no live type");
    return object;
}
const float* Position(const ActiveSFX& event, float* scratch) {
    // Kind2 uses its stored position even when it also records an attachment.
    if (event.Kind == 2) return event.Position;
    return gameobject::Get_Position_With_Type_Offset(Attachment(event), scratch);
}
__m128 Distance(float x, float y, float z, float rx, float ry, float rz) {
    const auto dx = _mm_sub_ss(_mm_set_ss(x), _mm_set_ss(rx));
    const auto dy = _mm_sub_ss(_mm_set_ss(y), _mm_set_ss(ry));
    const auto dz = _mm_sub_ss(_mm_set_ss(z), _mm_set_ss(rz));
    return _mm_add_ss(_mm_add_ss(_mm_mul_ss(dx, dx), _mm_mul_ss(dy, dy)),
                      _mm_mul_ss(dz, dz));
}
}
std::int32_t Compare_SFX_Distance(const void* left, const void* right) {
    const auto* a = Event(left);
    const auto* b = Event(right);
    if (a->Kind <= 1) return b->Kind <= 1 ? 0 : -1;
    if (b->Kind <= 1) return 1;
    // One reference snapshot per comparison, before either object accessor.
    const auto* reference = static_cast<const volatile float*>(Primary_Audio().Position);
    const float rx = reference[0];
    const float ry = reference[1];
    const float rz = reference[2];
    float scratch[3];
    const auto* position = Position(*a, scratch);
    const float ax = position[0], ay = position[1], az = position[2];
    b = Event(right); // Original reloads the right pointer slot after the left accessor.
    position = Position(*b, scratch);
    const auto leftDistance = Distance(ax, ay, az, rx, ry, rz);
    const auto rightDistance = Distance(position[0], position[1], position[2], rx, ry, rz);
    // COMISS right,left + JB includes unordered and raises invalid for quiet NaN.
    // Equal distances deliberately return -1, including self comparisons.
    // Express the complement: MSVC can lower ordered-less with reversed operands.
    // Masked FP results/flags are preserved; unmasked trap timing is not promised.
    return _mm_comige_ss(rightDistance, leftDistance) ? -1 : 1;
}
void Sort_Spatial_SFX(void** items, std::size_t count) {
    if (count && !items) throw std::invalid_argument("SFX sort has no pointer array");
    for (std::size_t i = 0; i < count; ++i) {
        const auto* event = Event(items + i);
        if (event->Kind == 3) (void)Attachment(*event);
    }
    if (count > 1) {
        // Construction failure occurs before sorting, never after a partial reorder.
        (void)Primary_Audio();
        std::qsort(items, count, sizeof(void*), Compare_SFX_Distance);
    }
}
}
REIMPL_REPLACE(0x1402d3d90, audio::Compare_SFX_Distance);
