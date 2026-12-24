#include "game/modes/manager.hpp"
// Leaf group ga: counts the entries of an owner's list whose object lies within a
// radius of a point. The original name is unknown.

#include "core/hook.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"

#include <cstddef>
#include <cstdint>

namespace {

// ---- 0x1404d3770 ------------------------------------------------------------
// Original name unknown. Walks the circular list whose sentinel is at owner+0xe8.
// Each node has its next pointer at +0, an object id (int) at +0x10 and a flag
// qword at +0x20. Nodes with a nonzero flag are skipped. For the others the
// object is looked up by id in the registry (game object at 0x140b15418, its
// registry at +0x18) and the squared distance from the point (x, y, z at
// +0x78, +0x7c, +0x80) is compared with radius * radius: the node counts when
// that squared distance is not greater than radius squared. A missing object
// is skipped. The result is the number of counted nodes.
struct Radius_Node {
    Radius_Node* Next_0;
    std::uint8_t Pad_8[8];
    std::int32_t Id_10;
    std::uint8_t Pad_14[0xc];
    std::uint64_t Flag_20;
};
static_assert(offsetof(Radius_Node, Id_10) == 0x10);
static_assert(offsetof(Radius_Node, Flag_20) == 0x20);

struct Radius_Owner {
    std::uint8_t Pad_0[0xe8];
    Radius_Node* Sentinel_e8;
};
static_assert(offsetof(Radius_Owner, Sentinel_e8) == 0xe8);

struct Game_Object_Registry_Holder {
    std::uint8_t Pad_0[0x18];
    void* Registry_18;
};
static_assert(offsetof(Game_Object_Registry_Holder, Registry_18) == 0x18);

struct Positioned_Object {
    std::uint8_t Pad_0[0x78];
    float X_78;
    float Y_7c;
    float Z_80;
};
static_assert(offsetof(Positioned_Object, Z_80) == 0x80);

std::int32_t Count_Within_Radius(void* self, const float* center, float radius) {
    auto* owner = static_cast<Radius_Owner*>(self);
    Radius_Node* sentinel = owner->Sentinel_e8;
    const float radius_squared = radius * radius;
    std::int32_t count = 0;

    for (Radius_Node* node = sentinel->Next_0; node != sentinel; node = node->Next_0) {
        if (node->Flag_20 != 0) continue;

        // The registry is re-read for every node, as in the original.
        auto* game = static_cast<Game_Object_Registry_Holder*>(*engine::modes::Manager_Field<void*,0x38>());
        void* object = collision::Find_Object_By_Id(game->Registry_18, static_cast<std::uint32_t>(node->Id_10));
        if (object == nullptr) continue;

        auto* position = static_cast<Positioned_Object*>(object);
        const float dx = position->X_78 - center[0];
        const float dy = position->Y_7c - center[1];
        const float dz = position->Z_80 - center[2];
        const float distance_squared = dx * dx + dy * dy + dz * dz;
        // Plain <= matches the original's jb skip, which also skips NaN.
        if (distance_squared <= radius_squared) ++count;
    }
    return count;
}
REIMPL_REPLACE(0x1404d3770, Count_Within_Radius);

}  // namespace
