#pragma once
#include <windows.h>
#include <unknwn.h>
#include <cstdint>
#include <string_view>
namespace engine::graphics {
HRESULT Create_D3DX_Effect(void* device,const void* source,std::uint32_t size,const void* defines,
    void* includes,std::uint32_t flags,void* pool,IUnknown** effect,IUnknown** diagnostics) noexcept;
HRESULT Initialize_Effect_Pool() noexcept;
IUnknown* Effect_Pool() noexcept;
std::uint32_t Release_Effect_Pool() noexcept;
std::string_view Solid_Color_Effect_Source() noexcept;
HRESULT Create_Solid_Color_Effect(void* storage) noexcept;
std::uintptr_t Compile_Effect_File(const char* source,const char* destination) noexcept;
}
