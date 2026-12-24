#include "modifier_services.hpp"
#include "game/collision/collision_common.hpp"

namespace collision {

// Comparator functor operator(self, value, best): true when value > best, with
// the original's NaN behavior: false only when best > value (ordered), and
// otherwise the result is value != best.
bool Modifier_Float_Greater(void* self, const float* value, const float* best) {
    (void)self;
    const float b = *best;
    const float v = *value;
    if (b > v) return false;
    return v != b;
}

// Sum functor operator(self, a, b): *a + *b.
float Modifier_Float_Plus(void* self, const float* a, const float* b) {
    (void)self;
    return *a + *b;
}

}  // namespace collision

REIMPL_REPLACE(0x14033fa70, collision::Modifier_Float_Greater);
REIMPL_REPLACE(0x14027f1f0, collision::Modifier_Float_Plus);
