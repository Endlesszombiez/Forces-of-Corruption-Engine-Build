#include "game/collision/collision_common.hpp"

#include <cstdint>
#include "game/leaf/leaf_api.hpp"

namespace collision {

namespace {

// Object list of a collision: vector of pointers at +0x40 (begin) and +0x48 (end).
std::uint64_t Object_Count(void* collision) {
    const std::int64_t bytes = static_cast<std::int64_t>(reinterpret_cast<std::intptr_t>(Field<void*>(collision, 0x48))) -
                               static_cast<std::int64_t>(reinterpret_cast<std::intptr_t>(Field<void*>(collision, 0x40)));
    return static_cast<std::uint64_t>(bytes >> 3);
}

}  // namespace

// Notifies each listed object's partner (query id 1 on the element, vtable
// slot 0x180 with the collision's value at +0x38). Count is re-read every pass.
void Collision_Notify_Objects(void* collision) {
    if (Object_Count(collision) == 0) return;
    std::uint64_t i = 0;
    do {
        void* element = Field<void**>(collision, 0x40)[i];
        if (element) {
            void* partner = Query_Interface(element, 1);
            if (partner) {
                using Notify = void (*)(void*, std::uint32_t);
                Notify notify = reinterpret_cast<Notify>((*static_cast<void***>(partner))[0x180 / sizeof(void*)]);
                notify(partner, Field<std::uint32_t>(collision, 0x38));
            }
        }
        ++i;
    } while (i < Object_Count(collision));
}

// First listed object (other than `object`) whose interface (query id 0x16) is
// missing, or is not related to `object` by 0x140405500. Null when none.
void* Collision_Select_Peer(void* collision, void* object) {
    if (Object_Count(collision) == 0) return nullptr;
    for (std::uint64_t i = 0; i < Object_Count(collision); ++i) {
        void* element = Field<void**>(collision, 0x40)[i];
        if (element != object) {
            void* interface_object = Query_Interface(element, 0x16);
            if (!interface_object) return element;
            if (!static_cast<bool>(leaf::Owner_List_Contains_Pointer(interface_object, object))) return element;
        }
    }
    return nullptr;
}

}  // namespace collision

REIMPL_REPLACE(0x1405c6970, collision::Collision_Notify_Objects);
REIMPL_REPLACE(0x1405c7100, collision::Collision_Select_Peer);
