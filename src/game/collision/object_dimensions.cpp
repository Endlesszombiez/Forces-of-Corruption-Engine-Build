#include "game/collision/collision_common.hpp"

#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"

namespace collision {

// Virtual predicate at byte offset `slot_offset` of the vtable (called with only `this`).
bool Virtual_Predicate(void* object, std::size_t slot_offset) {
    using Predicate = bool (*)(void*);
    Predicate predicate = reinterpret_cast<Predicate>((*static_cast<void***>(object))[slot_offset / sizeof(void*)]);
    return predicate(object);
}

// Selects the alternate measurement helper for the component at +0x298.
// Taken when the component's flag at +0xd1 is set and the object's flag at
// +0x333 is not -1, and then either query(1) reports slot 0x130 non-null (first
// test) or the nested component at +0xa8 has its flag at +0x2b3 set, or query(1)
// reports slot 0x120 (second test).
bool Use_Alternate_Extent(void* object) {
    void* component = Field<void*>(object, 0x298);
    if (Field<std::uint8_t>(component, 0xd1) != 0 && Field<std::int8_t>(object, 0x333) != -1) {
        void* other = Query_Interface(object, 1);
        if (other && Virtual_Predicate(other, 0x130)) return true;
    }
    // Query/predicate callbacks may replace or clear the component.
    void* second_component = Field<void*>(object, 0x298);
    if (second_component && Field<std::uint8_t>(second_component, 0xd1) != 0 && Field<std::int8_t>(object, 0x333) != -1) {
        void* nested = Field<void*>(object, 0xa8);
        if (nested && Field<std::uint8_t>(nested, 0x2b3) != 0) return true;
        void* other = Query_Interface(object, 1);
        if (other && Virtual_Predicate(other, 0x120)) return true;
    }
    return false;
}

// Object width and height. An object with a team-style interface uses the team
// bounds record (half-extents at +0x18 and +0x1c); otherwise the component at
// +0x298 is measured by one of two unrecovered helpers.
void Collision_Object_Dimensions(void* object, float* width, float* height) {
    void* interface_object = Query_Interface(object, 0x16);
    void* other = Query_Interface(object, 1);
    if (interface_object && other && Virtual_Predicate(other, 0x230)) {
        float bounds[8];
        Initialize_Collision_Bounds(bounds);
        Team_Member_Bounds(interface_object, bounds);
        *width = bounds[6];
        *height = bounds[7];
        return;
    }

    void* component = Field<void*>(object, 0x298);
    if (!component) {
        *width = 0.0f;
        *height = 0.0f;
        return;
    }
    if (Use_Alternate_Extent(object)) {
        leaf::Alternate_Dimensions_CH(component, width, height);
    } else {
        leaf::Get_Type_Dimensions_YX(component, width, height);
    }
}

}  // namespace collision

REIMPL_REPLACE(0x140396850, collision::Collision_Object_Dimensions);
