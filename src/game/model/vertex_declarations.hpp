#pragma once
#include <cstddef>
#include <d3d9.h>

namespace model {
inline constexpr std::size_t Vertex_Declaration_Count = 15;
// Format order is shared with the recovered vertex-type registry. Elements
// include D3DDECL_END. Returned arrays and declarations are borrowed.
const D3DVERTEXELEMENT9* Vertex_Declaration_Elements(std::size_t index) noexcept;
std::size_t Vertex_Declaration_Element_Count(std::size_t index) noexcept;
IDirect3DVertexDeclaration9* Vertex_Declaration(std::size_t index) noexcept;
// All fifteen declarations publish together. A failure preserves the old set.
HRESULT Initialize_Vertex_Declarations(IDirect3DDevice9* device) noexcept;
void Clear_Vertex_Declarations() noexcept;
int Register_Vertex_Declarations_Exit() noexcept;
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
namespace testing {
// Fail the creation boundary after this many successful COM calls; -1 disables.
void Fail_Vertex_Declaration_After(int count) noexcept;
}
#endif
}
