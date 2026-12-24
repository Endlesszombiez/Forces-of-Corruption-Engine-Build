#pragma once
#include <cstdint>
namespace engine::graphics {
// ID3DXInclude has two callbacks and no IUnknown base.
struct Effect_Include_Vtable {
    std::uint32_t (*Open)(void*,std::uintptr_t,const char*,const void*,void**,std::uint32_t*);
    std::int32_t (*Close)(void*,void*);
};
struct Effect_Include_Handler {
    const Effect_Include_Vtable* Vtable;
    char Directory[260];
};
static_assert(sizeof(Effect_Include_Handler)==272);
void* Construct_Effect_Include(void* storage,const char* path);
std::uint32_t Open_Effect_Include(void* self,std::uintptr_t kind,const char* name,const void* parent,void** data,std::uint32_t* bytes) noexcept;
std::int32_t Close_Effect_Include(void* self,void* data) noexcept;
}
