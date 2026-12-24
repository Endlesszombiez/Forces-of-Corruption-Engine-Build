#pragma once
#include <cstddef>
#include <cstdint>
#include <d3d9.h>
namespace model {
struct Vertex_Type;
// Complete recovered ten-slot interface; conversions return defined EAX bits.
struct Vertex_Type_Methods {
    Vertex_Type* (*Delete)(Vertex_Type*, std::uint32_t) noexcept;
    std::uint32_t (*Size)(const Vertex_Type*) noexcept;
    std::uint32_t (*Format)(const Vertex_Type*) noexcept;
    const D3DVERTEXELEMENT9* (*Elements)(const Vertex_Type*) noexcept;
    const char* (*Name)(const Vertex_Type*) noexcept;
    bool (*Has_Skin)(const Vertex_Type*) noexcept;
    std::uint32_t (*Position)(const Vertex_Type*, const void*, void*) noexcept;
    std::uint32_t (*Normal)(const Vertex_Type*, const void*, void*) noexcept;
    std::uint32_t (*Pack)(const Vertex_Type*, void*, const void*) noexcept;
    std::uint64_t (*Unpack)(const Vertex_Type*, void*, const void*) noexcept;
};
struct Vertex_Type { const Vertex_Type_Methods* Methods; };
static_assert(sizeof(Vertex_Type)==8 && sizeof(Vertex_Type_Methods)==80);
HRESULT Initialize_Vertex_Types() noexcept;
void Clear_Vertex_Types() noexcept;
int Register_Vertex_Types_Exit() noexcept;
Vertex_Type* Get_Vertex_Type(std::int32_t index) noexcept;
const char* Vertex_Type_Name(std::int32_t index) noexcept;
std::int32_t Find_Vertex_Type(const char* name) noexcept;
std::uint64_t Unpack_Vertex(std::int32_t index, void* general, const void* packed) noexcept;
}
