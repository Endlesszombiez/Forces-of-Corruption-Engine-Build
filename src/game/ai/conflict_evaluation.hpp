#pragma once
#include <cstdint>
namespace engine::ai {
// Typed access to the existing faction and perception-cache policies.
std::intptr_t Conflict_Faction(void* behavior,void* object);
std::uint32_t Conflict_Element_Count(void* cache,std::int32_t index);
}
