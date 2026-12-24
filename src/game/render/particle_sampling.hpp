#pragma once
#include <cstdint>
namespace engine::graphics {
float Sample_Particle_Size(void* particles,std::int32_t index);
void Advance_Particle_Phase(void* particles,std::int32_t index);
}
