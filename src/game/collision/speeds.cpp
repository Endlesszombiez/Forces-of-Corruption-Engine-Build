#include "game/collision/collision_common.hpp"

#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"

namespace collision {

// Smallest unadjusted speed over the team's members, starting from the -1.0
// sentinel. Note the original's test: the accumulator is replaced when it
// still holds the sentinel exactly or when it is greater than the new speed.
// Returns the sentinel when no member qualifies.
float Interface_Minimum_Member_Speed(void* interface_object) {
    void* team = Field<void*>(interface_object, 0x28);
    void* list = Field<void*>(team, 0x110);
    if (!list) return 0.0f;
    const float sentinel = -1.0f;
    float accumulator = sentinel;
    for (std::int32_t i = 0; i < Field<std::int32_t>(list, 0x18); ++i) {
        void* member = Field<void**>(list, 0x10)[i];
        if (!member) continue;
        void* component = Field<void*>(member, 0x298);
        if (!component) continue;
        const float speed = Collision_Type_Unadjusted_Speed(component, member);
        if (accumulator == sentinel || accumulator > speed) accumulator = speed;
    }
    return accumulator;
}

// Speed of the object (+0x37c), capped at the minimum speed of the owner's
// team when the owner has an interface (query id 0x16). Uses the same minss
// operand order as the original: the object's speed is the first operand.
float Collision_Type_Unadjusted_Speed(void* object, void* owner) {
    if (!owner) return Field<float>(object, 0x37c);
    void* interface_object = Query_Interface(owner, 0x16);
    if (!interface_object) return Field<float>(object, 0x37c);
    const float minimum = Interface_Minimum_Member_Speed(interface_object);
    const float own = Field<float>(object, 0x37c);
    return own < minimum ? own : minimum;
}

// Same cap as above, then the adjustment step (adjust_movement_speed, 140376990).
float Collision_Type_Speed(void* object, void* owner) {
    float speed;
    if (owner) {
        void* interface_object = Query_Interface(owner, 0x16);
        if (interface_object) {
            const float minimum = Interface_Minimum_Member_Speed(interface_object);
            // Query and member callbacks can change the type's speed.
            const float own = Field<float>(object, 0x37c);
            speed = own < minimum ? own : minimum;
        } else {
            speed = Field<float>(object, 0x37c);
        }
    } else {
        speed = Field<float>(object, 0x37c);
    }
    return static_cast<float>(leaf::Adjust_Movement_Speed_PO(object, owner, speed));
}

// Behavior factor for the object: the product of the factors of its two type
// behaviors (indices 0 and 1 of the component at +0x298), and, when that
// product is exactly 1.0 and the flag at +0x348 is not 0xff, the smallest factor
// among the interface members (1e18 when none). The product is multiplied by
// the members' minimum only when it is not exactly 1e18.
float Object_Behavior_Factor(void* object, std::uint32_t param) {
    float factor = 1.0f;
    void* component = Field<void*>(object, 0x298);

    std::uint32_t index = Type_Behavior_Index(component, 0);
    if (index <= 0x4c && index != 0x22) {
        const std::size_t entry_offset = 0x3d0 + static_cast<std::size_t>(index) * 16;
        void* entry = Field<void*>(object, entry_offset);
        if (entry && Field<std::uint8_t>(object, entry_offset + 8) != 0) factor = Behavior_Factor(entry, param);
    }

    index = Type_Behavior_Index(component, 1);
    if (index <= 0x4c && index != 0x22) {
        const std::size_t entry_offset = 0x3d0 + static_cast<std::size_t>(index) * 16;
        void* entry = Field<void*>(object, entry_offset);
        if (entry && Field<std::uint8_t>(object, entry_offset + 8) != 0) factor = factor * Behavior_Factor(entry, param);
    }

    if (factor == 1.0f && Field<std::uint8_t>(object, 0x348) != 0xff) {
        void* interface_object = Query_Interface(object, 0x16);
        if (interface_object) {
            float best = 1e18f;
            for (std::int32_t i = 0; i < Interface_Member_Count(interface_object); ++i) {
                void* element = Interface_Member_At(interface_object, i);
                if (element) {
                    const float value = Object_Behavior_Factor(element, param);
                    if (!(value > best)) best = value;
                }
            }
            if (!(best == 1e18f)) factor = factor * best;
        }
    }
    return factor;
}

}  // namespace collision

REIMPL_REPLACE(0x1404049e0, collision::Interface_Minimum_Member_Speed);
REIMPL_REPLACE(0x140371160, collision::Collision_Type_Unadjusted_Speed);
REIMPL_REPLACE(0x140370f00, collision::Collision_Type_Speed);
REIMPL_REPLACE(0x140398010, collision::Object_Behavior_Factor);
