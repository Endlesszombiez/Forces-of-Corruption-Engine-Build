#pragma once
#include <cstdint>
namespace leaf {
void Set_Particle_Transient_Flag(void*,std::uint8_t);
// Borrowed lookup: does not acquire or remove a membership reference.
void* First_Registered_Particle(void*);
void Clear_Particle_Transient_Flag(void*);
std::uint64_t Relink_Inner_1108_1110(void*);
std::uint64_t Set_Inner_410_And_Refresh(void*,std::uint32_t);
void Reset_Flag_194_If_Pending(void*);
void Init_Vectors_1c4_1d0(void*);
}
