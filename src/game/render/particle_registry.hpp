#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
void Clear_Particle_Membership_List(void* list);
// Registry owns one reference to each constructed alParticlesConstants.
// Access is serialized by the asset/particle owner, as in the recovered engine.
void Register_Particle_Constants(void*);
std::size_t Particle_Registry_Count() noexcept;
std::uintptr_t Clear_Particle_Registry();
void Destroy_Particle_Registry();
}
