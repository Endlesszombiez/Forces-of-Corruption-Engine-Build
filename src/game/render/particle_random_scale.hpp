#pragma once
#include <bit>
#include <cstdint>
namespace engine::graphics {
// Exact value-only original readonly particle datum at 0x140819b2c.
// Provenance: tf-scale-original-contract-h; no original address or resolver.
inline constexpr float Particle_Random_Offset_Scale =
    std::bit_cast<float>(std::uint32_t{0x38800100u});
static_assert(std::bit_cast<std::uint32_t>(Particle_Random_Offset_Scale)==0x38800100u);
// Exact value-only original readonly U datum; tf-u-offline-contract-codex.
inline constexpr float Particle_Random_Unit_Scale =
    std::bit_cast<float>(std::uint32_t{0x38000100u});
static_assert(std::bit_cast<std::uint32_t>(Particle_Random_Unit_Scale)==0x38000100u);
}
