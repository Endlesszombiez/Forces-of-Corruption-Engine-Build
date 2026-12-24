#pragma once
#include <windows.h>
#include <d3d9.h>
#include <cstdint>
namespace engine::graphics {
struct Cursor_Hotspot {std::uint32_t X=0,Y=0;};
// Produces an owned scratch surface using the recovered mask/overlay conversion.
// Caller releases the surface. Failed calls leave output null. Allocation failure
// propagates the engine allocator exception after releasing temporary resources.
HRESULT Create_Icon_Cursor_Surface(IDirect3DDevice9& device,HICON icon,std::int32_t overlay,
                                  IDirect3DSurface9*& output,Cursor_Hotspot& hotspot);
HRESULT Set_Device_Icon_Cursor(IDirect3DDevice9* device,HICON icon,std::int32_t overlay);
}
