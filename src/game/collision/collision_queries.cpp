#include "game/foundation/math_runtime.hpp"
#include "game/collision/collision_common.hpp"

#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"

namespace collision {

// Initializes a 0x20-byte bounds record: 1.0f at +0x00 and +0x0c, zeros elsewhere.
void* Initialize_Collision_Bounds(void* bounds) {
    Store<std::uint64_t>(bounds, 0x00, 0x3f800000);
    Store<std::uint64_t>(bounds, 0x08, 0);
    Store<std::uint64_t>(bounds, 0x0c, 0x3f800000);
    Store<std::uint64_t>(bounds, 0x14, 0);
    Store<std::uint32_t>(bounds, 0x1c, 0);
    return bounds;
}

// Radius from the object's dimensions: sqrt(x*x + y*y).
float Collision_Object_Radius(void* object) {
    float x = 0.0f;
    float y = 0.0f;
    Collision_Object_Dimensions(object, &x, &y);
    const float sum = x * x + y * y;
    return foundation::Square_Root(sum);  // CRT sqrtf
}

// Whether the object's owner is eligible as a collision peer: owner at
// registry index +0x58, its component at +0x68, and a flag at +0x2f88 set
// after the state check at 0x14039b950 fails.
bool Collision_Peer_Eligible(void* object) {
    if (!object) return false;
    void* owner = Find_Owner_By_Index(Owner_Manager(), Field<std::int32_t>(object, 0x58));
    if (!owner) return false;
    void* component = Field<void*>(owner, 0x68);
    if (!component) return false;
    if (leaf::Is_Unit_Ability_Enabled_VU(object, 7, true)) return false;
    return Field<std::uint8_t>(component, 0x2f88) != 0;
}

// Pair test: both objects have owners that are related, the first object's
// virtual slot 2 (with argument 0x26) returns non-null, and the components at
// +0x298 pass their flag checks.
bool Collision_Pair_Related(void* object, void* other) {
    if (!object || !other) return false;
    void* owner_a = Find_Owner_By_Index(Owner_Manager(), Field<std::int32_t>(object, 0x58));
    if (!owner_a) return false;
    void* owner_b = Find_Owner_By_Index(Owner_Manager(), Field<std::int32_t>(other, 0x58));
    if (!owner_b) return false;
    if (!Owners_Related(owner_a, owner_b)) return false;

    using Slot2 = void* (*)(void*, std::int32_t);
    Slot2 slot2 = reinterpret_cast<Slot2>((*static_cast<void***>(object))[2]);
    if (!slot2(object, 0x26)) return false;

    void* component_a = Field<void*>(object, 0x298);
    if (!component_a) return false;
    void* component_b = Field<void*>(other, 0x298);
    if (!component_b) return false;
    if (Field<std::uint8_t>(component_b, 0x18) != 0) return true;
    if (Field<std::uint8_t>(component_a, 0x19) == 0) return false;
    return Field<std::uint8_t>(component_b, 0x1a) != 0;
}

}  // namespace collision

REIMPL_REPLACE(0x14020cfb0, collision::Initialize_Collision_Bounds);
REIMPL_REPLACE(0x1403969f0, collision::Collision_Object_Radius);
REIMPL_REPLACE(0x1405c8890, collision::Collision_Peer_Eligible);
REIMPL_REPLACE(0x1405c8900, collision::Collision_Pair_Related);
