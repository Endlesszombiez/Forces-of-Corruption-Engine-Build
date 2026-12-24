#pragma once
#include "graphics_profiles.hpp"
#include "display_enumeration.hpp"
#include <array>
namespace engine::graphics {
struct Graphics_Benchmarks {std::array<float,4> Fill;float Vertex;};
float& Hardware_Processor_GHz() noexcept;
void Set_Hardware_Processor_MHz(std::uint32_t) noexcept;
const char* Selected_Adapter_Description() noexcept;
void Populate_Hardware_Profile(Hardware_Profile&,const D3DCAPS9&,const D3DADAPTER_IDENTIFIER9&,float cpu_ghz,std::uint32_t texture_bytes,const Graphics_Benchmarks&);
// Device identity/memory/CPU are owned; the caller supplies measured benchmark values.
void Capture_Hardware_Profile(Hardware_Profile&,const Graphics_Benchmarks&);
}
