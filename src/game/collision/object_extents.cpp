#include "game/collision/object_extents.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"

namespace collision {

// Object width: the team bounds half-extent at +0x18 when the object has a
// team-style interface (0 when the team bounds fail), otherwise the component
// measurement from 140371f30 or 140371e70.
float Collision_Object_Width(void* object) {
    void* interface_object = Query_Interface(object, 0x16);
    void* other = Query_Interface(object, 1);
    if (interface_object && other && Virtual_Predicate(other, 0x230)) {
        float bounds[8];
        Initialize_Collision_Bounds(bounds);
        if (!Team_Member_Bounds(interface_object, bounds)) return 0.0f;
        return bounds[6];
    }
    void* component = Field<void*>(object, 0x298);
    if (!component) return 0.0f;
    if (Use_Alternate_Extent(object)) return static_cast<float>(leaf::Alternate_Scaled_Width_CH(component));
    return static_cast<float>(leaf::Scaled_Width_CH(component));
}

// Object height: as the width, with the half-extent at +0x1c and the component
// measurement from 140372100 or 140372040.
float Collision_Object_Height(void* object) {
    void* interface_object = Query_Interface(object, 0x16);
    void* other = Query_Interface(object, 1);
    if (interface_object && other && Virtual_Predicate(other, 0x230)) {
        float bounds[8];
        Initialize_Collision_Bounds(bounds);
        if (!Team_Member_Bounds(interface_object, bounds)) return 0.0f;
        return bounds[7];
    }
    void* component = Field<void*>(object, 0x298);
    if (!component) return 0.0f;
    if (Use_Alternate_Extent(object)) return static_cast<float>(leaf::Alternate_Scaled_Height_CI(component));
    return static_cast<float>(leaf::Scaled_Height_CH(component));
}

}  // namespace collision

REIMPL_REPLACE(0x140396a30, collision::Collision_Object_Width);
REIMPL_REPLACE(0x140396b70, collision::Collision_Object_Height);
