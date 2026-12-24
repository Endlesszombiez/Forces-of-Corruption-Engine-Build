#pragma once
#include <cstdint>

namespace leaf {
void Advance_SFX_States_XT(void* self, std::uint32_t time, std::uint32_t frame); // 0x1402d7a40
void Update_SFX_Events_XT(void* self, std::uint32_t time, std::uint32_t frame, std::uint32_t iterations); // 0x1402d72c0
bool Restore_Tactical_Camera_XT(void* self, std::uint8_t environment); // 0x1402ccd80
std::int32_t Play_Named_SFX_XT(void* self, const void* name, float volume, std::uint8_t force, std::uint32_t iterations); // 0x1402d5010
std::int32_t Play_SFX_XT(void* self, void* event, float volume, std::uint8_t force, std::uint32_t iterations); // 0x1402d5290
}
