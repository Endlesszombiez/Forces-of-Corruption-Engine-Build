#pragma once
#include <cstdint>
namespace engine::graphics {
// ABI tables preserve the recovered integer/void bounds entries.
void Install_Emitter_Tables(void*) noexcept;
void Install_Particle_Group_Tables(void*) noexcept;
bool Native_Particle_Group(const void*) noexcept;
const char* Particle_Group_Name() noexcept;
const char* Emitter_Name(void*) noexcept;
const char* Particle_Group_Object_Name(void*) noexcept;
std::uint32_t Emitter_Local_Bounds(void*,void*);
void Particle_Group_Local_Bounds(void*,void*);
void Emitter_Queue();
std::uint64_t Attach_Particle_Group(void*,void*);
std::uint64_t Detach_Particle_Group(void*,void*);
}
