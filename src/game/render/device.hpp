#pragma once
#include "game/render/device_state.hpp"
#include <d3d9.h>

namespace engine::graphics {
bool Initialize_Api() noexcept;
HRESULT Create_Device(UINT adapter,D3DDEVTYPE type,HWND focus,DWORD flags,D3DPRESENT_PARAMETERS* parameters) noexcept;
HRESULT Reset_Device(D3DPRESENT_PARAMETERS* parameters) noexcept;
ULONG Release_Device() noexcept;
ULONG Release_Api() noexcept;
HRESULT Set_Vertex_Constants_I(UINT first,const int* values,UINT count) noexcept;
HRESULT Set_Vertex_Constants_B(UINT first,const BOOL* values,UINT count) noexcept;
HRESULT Set_Pixel_Constants_F(UINT first,const float* values,UINT count) noexcept;
HRESULT Set_Pixel_Constants_I(UINT first,const int* values,UINT count) noexcept;
HRESULT Set_Pixel_Constants_B(UINT first,const BOOL* values,UINT count) noexcept;
}
