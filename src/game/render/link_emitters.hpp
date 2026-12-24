#pragma once
#include <cstdint>
namespace engine::graphics {
void Set_Link_Emitter_Poses(void* state,float progress,float scale,float length);
void Set_Link_Emitter_Enabled(void* emitter,std::uint8_t value);
}
