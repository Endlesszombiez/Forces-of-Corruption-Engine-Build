#pragma once
#include "game/io/dynamic_vector.hpp"
#include "game/modes/perception_grid_entry.hpp"
namespace engine::behaviors {
// AIData entry array at +8; object and behavior remain borrowed.
DynamicVectorClass<void*>* Perception_Entries(void* behavior) noexcept;
bool Append_Perception_Entry(void* behavior,void* entry);
engine::modes::Perception_Entry* Create_And_Append_Perception_Entry(void* behavior,void* object,std::int32_t index);
}
