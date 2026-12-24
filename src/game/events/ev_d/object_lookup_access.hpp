#pragma once
// Object registry lookup by id (0x1402aca60): recovered in
// game/collision/object_lookup.cpp, which has no header yet. The registry is
// the object at game+0x18 (game is the object at 0x140b15418).
#include <cstdint>

namespace collision {
void* Find_Object_By_Id(void* registry, std::uint32_t id);
}  // namespace collision
