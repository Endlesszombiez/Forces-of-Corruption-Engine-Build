// Engine-owned D3D9 layouts, in the vertex-type registry's format order.
#include "game/model/vertex_declarations.hpp"
#include "core/hook.hpp"
#include <array>
#include <cstdlib>
#include <utility>

namespace model {
namespace {
// alD3dVertN
constexpr D3DVERTEXELEMENT9 Elements_0[] = {
    {0, 0, 2, 0, 0, 0},
    {0, 12, 2, 0, 3, 0},
    {255, 0, 17, 0, 0, 0},
};
// alD3dVertNC
constexpr D3DVERTEXELEMENT9 Elements_1[] = {
    {0, 0, 2, 0, 0, 0},
    {0, 12, 2, 0, 3, 0},
    {0, 24, 4, 0, 10, 0},
    {0, 28, 4, 0, 10, 1},
    {255, 0, 17, 0, 0, 0},
};
// alD3dVertNU2
constexpr D3DVERTEXELEMENT9 Elements_2[] = {
    {0, 0, 2, 0, 0, 0},
    {0, 12, 2, 0, 3, 0},
    {0, 24, 1, 0, 5, 0},
    {255, 0, 17, 0, 0, 0},
};
// alD3dVertNU2C
constexpr D3DVERTEXELEMENT9 Elements_3[] = {
    {0, 0, 2, 0, 0, 0},
    {0, 12, 2, 0, 3, 0},
    {0, 24, 4, 0, 10, 0},
    {0, 28, 1, 0, 5, 0},
    {255, 0, 17, 0, 0, 0},
};
// alD3dVertNU2U3
constexpr D3DVERTEXELEMENT9 Elements_4[] = {
    {0, 0, 2, 0, 0, 0},
    {0, 12, 2, 0, 3, 0},
    {0, 24, 1, 0, 5, 0},
    {0, 32, 2, 0, 6, 0},
    {255, 0, 17, 0, 0, 0},
};
// alD3dVertNU2U3U3
constexpr D3DVERTEXELEMENT9 Elements_5[] = {
    {0, 0, 2, 0, 0, 0},
    {0, 12, 2, 0, 3, 0},
    {0, 24, 1, 0, 5, 0},
    {0, 32, 2, 0, 6, 0},
    {0, 44, 2, 0, 7, 0},
    {255, 0, 17, 0, 0, 0},
};
// alD3dVertNU2U3U3C
constexpr D3DVERTEXELEMENT9 Elements_6[] = {
    {0, 0, 2, 0, 0, 0},
    {0, 12, 2, 0, 3, 0},
    {0, 24, 4, 0, 10, 0},
    {0, 28, 1, 0, 5, 0},
    {0, 36, 2, 0, 6, 0},
    {0, 48, 2, 0, 7, 0},
    {255, 0, 17, 0, 0, 0},
};
// alD3dVertRSkinNU2
constexpr D3DVERTEXELEMENT9 Elements_7[] = {
    {0, 0, 2, 0, 0, 0},
    {0, 12, 7, 0, 3, 0},
    {0, 20, 6, 0, 5, 0},
    {255, 0, 17, 0, 0, 0},
};
// alD3dVertRSkinNU2C
constexpr D3DVERTEXELEMENT9 Elements_8[] = {
    {0, 0, 2, 0, 0, 0},
    {0, 12, 7, 0, 3, 0},
    {0, 20, 4, 0, 10, 0},
    {0, 24, 1, 0, 5, 0},
    {255, 0, 17, 0, 0, 0},
};
// alD3dVertRSkinNU2U3U3
constexpr D3DVERTEXELEMENT9 Elements_9[] = {
    {0, 0, 2, 0, 0, 0},
    {0, 12, 7, 0, 3, 0},
    {0, 20, 1, 0, 5, 0},
    {0, 28, 2, 0, 6, 0},
    {0, 40, 2, 0, 7, 0},
    {255, 0, 17, 0, 0, 0},
};
// alD3dVertB4I4NU2
constexpr D3DVERTEXELEMENT9 Elements_10[] = {
    {0, 0, 2, 0, 0, 0},
    {0, 12, 3, 0, 1, 0},
    {0, 28, 4, 0, 2, 0},
    {0, 32, 2, 0, 3, 0},
    {0, 44, 1, 0, 5, 0},
    {255, 0, 17, 0, 0, 0},
};
// alD3dVertB4I4NU2C
constexpr D3DVERTEXELEMENT9 Elements_11[] = {
    {0, 0, 2, 0, 0, 0},
    {0, 12, 3, 0, 1, 0},
    {0, 28, 4, 0, 2, 0},
    {0, 32, 2, 0, 3, 0},
    {0, 44, 4, 0, 10, 0},
    {0, 48, 1, 0, 5, 0},
    {255, 0, 17, 0, 0, 0},
};
// alD3dVertB4I4NU2U3U3
constexpr D3DVERTEXELEMENT9 Elements_12[] = {
    {0, 0, 2, 0, 0, 0},
    {0, 12, 3, 0, 1, 0},
    {0, 28, 4, 0, 2, 0},
    {0, 32, 2, 0, 3, 0},
    {0, 44, 1, 0, 5, 0},
    {0, 52, 2, 0, 6, 0},
    {0, 64, 2, 0, 7, 0},
    {255, 0, 17, 0, 0, 0},
};
// alD3dVertB4I4NU2U3U3C
constexpr D3DVERTEXELEMENT9 Elements_13[] = {
    {0, 0, 2, 0, 0, 0},
    {0, 12, 3, 0, 1, 0},
    {0, 28, 4, 0, 2, 0},
    {0, 32, 2, 0, 3, 0},
    {0, 44, 4, 0, 10, 0},
    {0, 48, 1, 0, 5, 0},
    {0, 56, 2, 0, 6, 0},
    {0, 68, 2, 0, 7, 0},
    {255, 0, 17, 0, 0, 0},
};
// alD3dVertGrass
constexpr D3DVERTEXELEMENT9 Elements_14[] = {
    {0, 0, 2, 0, 0, 0},
    {0, 12, 6, 0, 5, 0},
    {0, 16, 1, 0, 5, 1},
    {255, 0, 17, 0, 0, 0},
};
struct Layout { const D3DVERTEXELEMENT9* Elements; std::size_t Count; };
constexpr Layout Layouts[] = {
    {Elements_0, std::size(Elements_0)},
    {Elements_1, std::size(Elements_1)},
    {Elements_2, std::size(Elements_2)},
    {Elements_3, std::size(Elements_3)},
    {Elements_4, std::size(Elements_4)},
    {Elements_5, std::size(Elements_5)},
    {Elements_6, std::size(Elements_6)},
    {Elements_7, std::size(Elements_7)},
    {Elements_8, std::size(Elements_8)},
    {Elements_9, std::size(Elements_9)},
    {Elements_10, std::size(Elements_10)},
    {Elements_11, std::size(Elements_11)},
    {Elements_12, std::size(Elements_12)},
    {Elements_13, std::size(Elements_13)},
    {Elements_14, std::size(Elements_14)},
};
static_assert(std::size(Layouts) == Vertex_Declaration_Count);
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
int creations_until_failure = -1;
#endif
using Declarations = std::array<IDirect3DVertexDeclaration9*, Vertex_Declaration_Count>;
void Release(Declarations& declarations) noexcept {
    for (auto*& declaration : declarations)
        if (auto* previous = std::exchange(declaration, nullptr)) previous->Release();
}
struct Declaration_Storage {
    Declarations Items{};
    ~Declaration_Storage() { Release(Items); }
};
Declaration_Storage& Storage() noexcept {
    static Declaration_Storage storage;
    return storage;
}
template <std::size_t Index>
const D3DVERTEXELEMENT9* Get_Elements() noexcept { return Layouts[Index].Elements; }
} // namespace

const D3DVERTEXELEMENT9* Vertex_Declaration_Elements(std::size_t index) noexcept {
    return index < Vertex_Declaration_Count ? Layouts[index].Elements : nullptr;
}
std::size_t Vertex_Declaration_Element_Count(std::size_t index) noexcept {
    return index < Vertex_Declaration_Count ? Layouts[index].Count : 0;
}
IDirect3DVertexDeclaration9* Vertex_Declaration(std::size_t index) noexcept {
    return index < Vertex_Declaration_Count ? Storage().Items[index] : nullptr;
}
HRESULT Initialize_Vertex_Declarations(IDirect3DDevice9* device) noexcept {
    if (!device) return E_POINTER;
    Declarations pending{};
    for (std::size_t i = 0; i < Vertex_Declaration_Count; ++i) {
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
        if (creations_until_failure == 0) { Release(pending); return E_OUTOFMEMORY; }
        if (creations_until_failure > 0) --creations_until_failure;
#endif
        const auto status = device->CreateVertexDeclaration(Layouts[i].Elements, &pending[i]);
        if (FAILED(status)) { Release(pending); return status; }
    }
    Storage().Items.swap(pending);
    Release(pending);
    return S_OK;
}
void Clear_Vertex_Declarations() noexcept { Release(Storage().Items); }
int Register_Vertex_Declarations_Exit() noexcept {
    // Destruction must register first: legacy callbacks can be registered before
    // the renderer starts and will then run while Storage is still alive.
    (void)Storage();
    return std::atexit(Clear_Vertex_Declarations);
}
REIMPL_REPLACE(0x14017d360, (model::Get_Elements<0>));
REIMPL_REPLACE(0x14017d370, (model::Get_Elements<1>));
REIMPL_REPLACE(0x14017d380, (model::Get_Elements<2>));
REIMPL_REPLACE(0x14017d390, (model::Get_Elements<3>));
REIMPL_REPLACE(0x14017d3a0, (model::Get_Elements<4>));
REIMPL_REPLACE(0x14017d3b0, (model::Get_Elements<5>));
REIMPL_REPLACE(0x14017d3c0, (model::Get_Elements<6>));
REIMPL_REPLACE(0x14017d3d0, (model::Get_Elements<7>));
REIMPL_REPLACE(0x14017d3e0, (model::Get_Elements<8>));
REIMPL_REPLACE(0x14017d3f0, (model::Get_Elements<9>));
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
void testing::Fail_Vertex_Declaration_After(int count) noexcept { creations_until_failure = count; }
#endif
REIMPL_REPLACE(0x14017d310, (model::Get_Elements<10>));
REIMPL_REPLACE(0x14017d320, (model::Get_Elements<11>));
REIMPL_REPLACE(0x14017d330, (model::Get_Elements<12>));
REIMPL_REPLACE(0x14017d340, (model::Get_Elements<13>));
REIMPL_REPLACE(0x14017d350, (model::Get_Elements<14>));
REIMPL_REPLACE(0x1400139b0, model::Register_Vertex_Declarations_Exit);
REIMPL_REPLACE(0x1407eb4d0, model::Clear_Vertex_Declarations);
} // namespace model
