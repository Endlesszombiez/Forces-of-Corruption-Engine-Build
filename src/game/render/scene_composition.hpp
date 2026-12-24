#pragma once
#include <windows.h>
namespace engine::graphics {
struct Bloom_Settings {float Cutoff,Strength,Size;};
// Recovered data initializer at a129f4 is4; this value is a blur iteration count
// here, independent of the primitive topology table's sixth element.
inline constexpr int Default_Bloom_Iterations=4;
// Scene target already contains the saved scene. Bloom composes over the current
// output; distortion first captures the actual backbuffer distortion map.
HRESULT Compose_Bloom(const Bloom_Settings&,int iterations=Default_Bloom_Iterations) noexcept;
HRESULT Compose_Distortion() noexcept;
}
