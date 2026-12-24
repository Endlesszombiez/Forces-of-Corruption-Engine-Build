#pragma once
#include <cstdint>
namespace engine::visibility {
// Shared raw gameplay visibility gate. Keep noncanonical bytes for masks and CRC.
// Separate from the renderer's Fog_Of_War_Rendering state.
std::uint8_t& Fog_Of_War_Enabled() noexcept;
}
