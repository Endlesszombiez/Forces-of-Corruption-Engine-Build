#pragma once
#include "game/foundation/mode_array.hpp"
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <type_traits>
namespace engine::graphics {
using Display_Array=foundation::Mode_Array;
using Accept_Display=bool(*)(const D3DCAPS9*,std::uint32_t,D3DFORMAT);
struct Display_Enumeration {
    IDirect3D9* D3D;Display_Array* Adapters;Accept_Display Accept;
    std::uint32_t Minimum_Width,Minimum_Height,Minimum_Component_Bits,Minimum_Alpha_Bits,Minimum_Depth_Bits,Minimum_Stencil_Bits;
    std::uint8_t Use_Depth,Allow_Mixed,Skip_Fullscreen,Skip_Windowed;
    std::uint32_t Padding;Display_Array* Formats;
};
struct Display_Combination {
    std::uint32_t Adapter;D3DDEVTYPE Type;D3DFORMAT Adapter_Format,Back_Buffer_Format;std::uint8_t Windowed,Padding[7];
    Display_Array *Depth,*Samples,*Qualities,*Conflicts,*Processing,*Intervals;
};
struct Display_Device {std::uint32_t Adapter;D3DDEVTYPE Type;D3DCAPS9 Caps;Display_Array* Combinations;};
struct Display_Adapter {std::uint32_t Index,Padding;D3DADAPTER_IDENTIFIER9 Identifier;Display_Array* Modes;Display_Array* Devices;};
struct Requested_Display_Mode {std::uint32_t Width,Height,Refresh;};
static_assert(sizeof(Display_Enumeration)==0x40 && offsetof(Display_Enumeration,Minimum_Depth_Bits)==0x28 && offsetof(Display_Enumeration,Formats)==0x38);
static_assert(sizeof(Display_Combination)==0x48 && offsetof(Display_Combination,Depth)==0x18 && offsetof(Display_Combination,Intervals)==0x40);
static_assert(sizeof(Display_Device)==0x140 && offsetof(Display_Device,Combinations)==0x138);
static_assert(sizeof(Display_Adapter)==0x468 && offsetof(Display_Adapter,Modes)==0x458 && offsetof(Display_Adapter,Devices)==0x460);
Display_Enumeration& Display_Enumeration_State() noexcept;
Requested_Display_Mode& Requested_Mode() noexcept;
void* Initialize_Display_Enumeration(void* self) noexcept;
void Clear_Display_Enumeration(Display_Enumeration& self) noexcept;
std::uint32_t Enumerate_Displays(Display_Enumeration& self) noexcept;
void Destroy_Display_Adapter(Display_Adapter& self) noexcept;
void Destroy_Display_Device(Display_Device& self) noexcept;
void Destroy_Display_Combination(Display_Combination& self) noexcept;
std::int32_t Compare_Display_Modes(const void* a,const void* b) noexcept;
unsigned char* Device_Info_Storage() noexcept;
HRESULT Refresh_Device_Information(IDirect3DDevice9* device) noexcept;
template<class T,std::size_t Offset=0> T* Device_Info_Field() noexcept {
    static_assert(Offset<0x5a0);if constexpr(!std::is_void_v<T>)static_assert(Offset+sizeof(T)<=0x5a0);
    return reinterpret_cast<T*>(Device_Info_Storage()+Offset);
}
}

namespace engine::graphics {
template<class T,std::size_t Offset=0> T* Enumeration_Field() noexcept {
    static_assert(Offset<0x40);if constexpr(!std::is_void_v<T>)static_assert(Offset+sizeof(T)<=0x40);
    return reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&Display_Enumeration_State())+Offset);
}
template<class T,std::size_t Offset=0> T* Requested_Mode_Field() noexcept {
    static_assert(Offset<0xc);if constexpr(!std::is_void_v<T>)static_assert(Offset+sizeof(T)<=0xc);
    return reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&Requested_Mode())+Offset);
}
}
