#pragma once
#include <array>
#include <cstdint>
namespace engine::graphics {
// Engine primitive kinds: triangles, strip, fan, lines, quads, alternate triangle list.
// Quad callers expand indices and select triangle-list topology before drawing.
inline constexpr std::array<std::uint32_t,6> Primitive_Types={4,5,6,2,4,4};
}
