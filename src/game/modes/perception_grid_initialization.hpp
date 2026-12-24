#pragma once
#include "perception_grid_storage.hpp"
namespace engine::modes {
using Perception_Player_Count=std::int32_t(*)();
// Successful initialization preserves retained buffers and surviving source values.
// A failed initialization drains created lists and leaves an empty retryable grid;
// source values remain valid,including any completed resize. No signal callbacks.
void Initialize_Perception_Grid_Storage(void*,const float*,const float*,std::int32_t,std::int32_t,Perception_Player_Count);
}
