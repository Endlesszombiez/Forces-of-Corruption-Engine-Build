#pragma once
#include <windows.h>
#include "game/statics/msvc_stl.hpp"
namespace engine::graphics {
// D3DXPARAMETER_DESC ABI. Class at+10 is distinct from Type at+14.
struct Effect_Parameter_Description {
    const char* Name;const char* Semantic;
    std::uint32_t Class,Type,Rows,Columns,Elements,Annotations,StructMembers,Flags,Bytes;
    std::uint32_t Padding;
};
static_assert(sizeof(Effect_Parameter_Description)==0x38);
static_assert(offsetof(Effect_Parameter_Description,Class)==0x10);
static_assert(offsetof(Effect_Parameter_Description,Type)==0x14);
static_assert(offsetof(Effect_Parameter_Description,Bytes)==0x30);
struct Effect_Parameter {
    void* Handle;Effect_Parameter_Description Description;void* Data;
};
static_assert(sizeof(Effect_Parameter)==0x48 && offsetof(Effect_Parameter,Data)==0x40);
using Effect_Parameter_Vector=game_stl::Vector<Effect_Parameter>;
Effect_Parameter_Vector& Effect_Parameters(void* effect) noexcept;
// Clears owned values, preserving capacity. A failed refresh leaves an empty,
// reusable cache; no stale handles from a previous compiled effect remain.
void Clear_Effect_Parameter_Values(void* effect) noexcept;
void Destroy_Effect_Parameters(void* effect) noexcept;
HRESULT Cache_Effect_Parameters(void* effect) noexcept;
void* Clear_Effect_Engine_Parameters(void* effect);
void Destroy_Effect_Engine_Parameters(void* effect);
// Destroys all owned contents of the recovered0x1e8 object. Resource-list and
// membership/base teardown belong to the surrounding object destructor.
void Destroy_Effect_Contents(void* effect);
std::uint32_t* Effect_Instance_Count_Field() noexcept;
}
