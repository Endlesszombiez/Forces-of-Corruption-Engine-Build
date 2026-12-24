#pragma once
#include <cstdint>
namespace engine::graphics {
// Recovered hierarchy ABI: update parent, evaluate dirty skeleton, then publish
// attachment transforms and visibility. The hierarchy class still needs owned
// lifetime and its remaining virtual methods before full independence.
void Update_Hierarchy_Pose(void*,std::uintptr_t=0,std::uintptr_t=0,std::uintptr_t=0);
}
