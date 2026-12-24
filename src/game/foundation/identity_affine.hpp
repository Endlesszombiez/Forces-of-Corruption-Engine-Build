#pragma once
#include <array>
#include <cstddef>
namespace engine::math {
// Recovered immutable affine identity rows, shared with normal/ray defaults.
// 3x4 row-major storage; this is distinct from D3D's 4x4 transform matrices.
alignas(16) inline constexpr std::array<float,12> Identity_Affine={
 1.0f,0.0f,0.0f,0.0f,
 0.0f,1.0f,0.0f,0.0f,
 0.0f,0.0f,1.0f,0.0f};
static_assert(sizeof(Identity_Affine)==48);
template<std::size_t Row=0> constexpr const float* Identity_Affine_Data() noexcept {
 static_assert(Row<3);return Identity_Affine.data()+4*Row;
}
}
