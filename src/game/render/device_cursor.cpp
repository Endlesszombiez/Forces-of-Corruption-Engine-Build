#include "device_cursor.hpp"
#include "game/application/background_cursor.hpp"
#include "device_cursor_pixels.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <limits>
namespace engine::graphics {
namespace {
struct Cursor_Resources {
    ICONINFO Info{};
    HDC Screen=nullptr;
    std::uint32_t* Mask=nullptr;
    std::uint32_t* Color=nullptr;
    IDirect3DSurface9* Surface=nullptr;
    bool Locked=false;
    ~Cursor_Resources() {
        if(Locked) Surface->UnlockRect();
        if(Surface) Surface->Release();
        foundation::Deallocate(Color);foundation::Deallocate(Mask);
        if(Screen) ReleaseDC(nullptr,Screen);
        if(Info.hbmColor) DeleteObject(Info.hbmColor);
        if(Info.hbmMask) DeleteObject(Info.hbmMask);
    }
};
BITMAPINFO Bitmap_Info(LONG width,LONG height) noexcept {
    BITMAPINFO info{};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth=width;info.bmiHeader.biHeight=height;
    info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=32;info.bmiHeader.biCompression=BI_RGB;
    return info;
}
}
void Convert_Icon_Cursor_Pixels(void* output,std::size_t pitch,std::uint32_t width,
                               std::uint32_t height,const std::uint32_t* mask,
                               const std::uint32_t* color,std::int32_t overlay) noexcept {
    constexpr std::uint16_t pattern[5]={0xccc0,0xa2a0,0xa4a0,0xa2a0,0xccc0};
    for(UINT y=0;y<height;++y) {
        auto* destination=reinterpret_cast<std::uint32_t*>(static_cast<unsigned char*>(output)+static_cast<std::size_t>(y)*pitch);
        for(UINT x=0;x<width;++x) {
            const auto index=static_cast<std::size_t>(height-y-1)*width+x;
            auto pixel=(!color?mask[index]:color[index])|0xff000000u;
            const auto transparent=!color?mask[static_cast<std::size_t>(height*2-y-1)*width+x]:mask[index];
            if(transparent) pixel=0;
            if(overlay && x<12 && y<5 && ((pattern[y]>>(15-x))&1)) pixel|=0xff808080u;
            destination[x]=pixel;
        }
    }
}
HRESULT Create_Icon_Cursor_Surface(IDirect3DDevice9& device,HICON icon,std::int32_t overlay,
                                  IDirect3DSurface9*& output,Cursor_Hotspot& hotspot) {
    output=nullptr;hotspot={};Cursor_Resources resources;
    BITMAP bitmap{};
    if(!GetIconInfo(icon,&resources.Info) || !GetObjectA(resources.Info.hbmMask,sizeof(bitmap),&bitmap)) return E_FAIL;
    if(bitmap.bmWidth<=0 || bitmap.bmHeight<=0) return E_INVALIDARG;
    const auto width=static_cast<UINT>(bitmap.bmWidth),full_height=static_cast<UINT>(bitmap.bmHeight);
    const bool mono=resources.Info.hbmColor==nullptr;
    const UINT height=mono?full_height/2:full_height;
    if(!height || (mono && (full_height&1))) return E_INVALIDARG;
    const auto mask_pixels=static_cast<std::uint64_t>(width)*full_height;
    if(mask_pixels>(std::numeric_limits<std::size_t>::max)()/sizeof(std::uint32_t)) return E_OUTOFMEMORY;
    auto status=device.CreateOffscreenPlainSurface(width,height,D3DFMT_A8R8G8B8,D3DPOOL_SCRATCH,&resources.Surface,nullptr);
    if(FAILED(status)) return status;
    resources.Mask=static_cast<std::uint32_t*>(foundation::Allocate(static_cast<std::size_t>(mask_pixels)*sizeof(std::uint32_t)));
    resources.Screen=GetDC(nullptr);if(!resources.Screen) return E_FAIL;
    auto info=Bitmap_Info(bitmap.bmWidth,bitmap.bmHeight);
    // GetDIBits requires the queried bitmap not to be selected into a DC.
    if(GetDIBits(resources.Screen,resources.Info.hbmMask,0,full_height,resources.Mask,&info,DIB_RGB_COLORS)!=static_cast<int>(full_height)) return E_FAIL;
    if(!mono) {
        const auto color_bytes=static_cast<std::size_t>(width)*height*sizeof(std::uint32_t);
        resources.Color=static_cast<std::uint32_t*>(foundation::Allocate(color_bytes));
        info=Bitmap_Info(bitmap.bmWidth,static_cast<LONG>(height));
        if(GetDIBits(resources.Screen,resources.Info.hbmColor,0,height,resources.Color,&info,DIB_RGB_COLORS)!=static_cast<int>(height)) return E_FAIL;
    }
    D3DLOCKED_RECT locked{};status=resources.Surface->LockRect(&locked,nullptr,0);
    if(FAILED(status)) return status;
    resources.Locked=true;
    if(!locked.pBits || locked.Pitch<0 || static_cast<std::uint64_t>(locked.Pitch)<static_cast<std::uint64_t>(width)*4) return E_FAIL;
    Convert_Icon_Cursor_Pixels(locked.pBits,static_cast<std::size_t>(locked.Pitch),width,height,resources.Mask,resources.Color,overlay);
    resources.Locked=false;status=resources.Surface->UnlockRect();if(FAILED(status)) return status;
    hotspot={resources.Info.xHotspot,resources.Info.yHotspot};output=resources.Surface;resources.Surface=nullptr;
    return S_OK;
}
HRESULT Set_Device_Icon_Cursor(IDirect3DDevice9* device,HICON icon,std::int32_t overlay) {
    if(!device) return D3DERR_INVALIDCALL;
    if(!engine::application::Desktop_Cursor_Allowed())return S_OK;
    IDirect3DSurface9* surface=nullptr;Cursor_Hotspot hotspot;
    const auto status=Create_Icon_Cursor_Surface(*device,icon,overlay,surface,hotspot);
    if(FAILED(status)) return status;
    const auto result=device->SetCursorProperties(hotspot.X,hotspot.Y,surface);
    surface->Release();return SUCCEEDED(result)?S_OK:result;
}
REIMPL_REPLACE(0x1401aa610,engine::graphics::Set_Device_Icon_Cursor);
}
