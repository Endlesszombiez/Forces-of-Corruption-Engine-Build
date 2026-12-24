#pragma once
#include <cstdint>
namespace engine::graphics {
// Shared LOWRAM byte. Preserve raw values: most consumers test nonzero, while
// playback specifically tests1. Setting changes are serialized by engine setup.
std::uint32_t Low_Memory_Mode() noexcept;
void Set_Low_Memory_Mode(std::uint8_t value) noexcept;
bool Is_Low_Memory_Option(const char* normalized_token) noexcept;
const char* Flat_Bump_Texture_Name() noexcept;
struct Effect_Instance_Load_Options;
void Apply_Instance_Texture_Policy(Effect_Instance_Load_Options& options) noexcept;
}
