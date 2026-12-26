#include "game/io/verbose_log.hpp"
#include "game/render/device_cache.hpp"
#include "game/ui/enhancements.hpp"
#include "game/ui/model_viewer.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "vulkan_display.hpp"
#include <wrl/client.h>
#include "game/profile/enhancements.hpp"
#include "game/render/device.hpp"
#include "core/hook.hpp"
#include "game/render/render_thread.hpp"
#include <atomic>
#include <utility>

namespace engine::graphics {
namespace { IDirect3D9* api=nullptr; IDirect3DDevice9* device=nullptr; std::atomic<std::uint32_t> render_thread{0}; }
std::uint32_t Render_Thread_Id() noexcept { return render_thread.load(std::memory_order_acquire); }
bool Is_Render_Thread() noexcept { return Render_Thread_Id()==GetCurrentThreadId(); }
void Bind_Render_Thread() noexcept { render_thread.store(GetCurrentThreadId(),std::memory_order_release); }
IDirect3D9** Api_Storage() noexcept { return &api; }
IDirect3DDevice9** Device_Storage() noexcept { return &device; }
IDirect3DDevice9* Device() noexcept { return device; }
REIMPL_REPLACE(0x1401771a0,engine::graphics::Device);
REIMPL_REPLACE(0x14013f260,engine::graphics::Device);
IDirect3D9* Create_Vulkan_Api() noexcept;
namespace {
Microsoft::WRL::ComPtr<IDirect3D9> pending;
bool vulkan = false, native_4k = false;
float interface_scale = 1.f;
// Compare effective choices with the launch request. A rejected mode is
// already processed and another restart with the same settings won't help.
struct Display_Request {
    bool Vulkan, UHD;
    int Scale;
    bool operator==(const Display_Request&) const = default;
};
Display_Request Requested(const enhancements::Preferences& prefs) noexcept {
    using enhancements::Feature;
    return {prefs.Enabled(Feature::Vulkan), prefs.Enabled(Feature::Native_4K),
            prefs.Enabled(Feature::UI_Scaling) ? prefs.ScalePercent : 100};
}
Display_Request launch{false, false, 100};
}
float Interface_Scale() noexcept { return interface_scale; }
bool Vulkan_Active() noexcept { return vulkan; }
bool Native_4K_Active() noexcept { return vulkan && native_4k; }

void Prepare_Renderer() noexcept {
    launch = Requested(enhancements::Applied());
    if (!launch.Vulkan) return;
    SetEnvironmentVariableW(L"DXVK_LOG_PATH", development::Current().Root.c_str());
    pending.Attach(Create_Vulkan_Api());
    vulkan = pending != nullptr;
    if (!vulkan) {
        std::fputs("Vulkan unavailable. Falling back to Direct3D 9.\n", stderr);
        return;
    }
    if (enhancements::Enabled(enhancements::Feature::UI_Scaling)) {
        interface_scale = launch.Scale / 100.f;
        std::fprintf(stderr, "HD UI scale: %d%%\n", launch.Scale);
    }
    // Monitor bounds and the client rectangle must both be physical pixels.
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
}

void Select_Native_4K(const RECT& monitor) noexcept {
    if (!vulkan || !launch.UHD) return;
    // A hidden window can host a full-sized surface independent of scanout.
    const bool offscreen = development::Background() &&
        !GetEnvironmentVariableW(L"EAW_FORK_USE_MONITOR_BOUNDS", nullptr, 0);
    native_4k = offscreen ||
        (monitor.right - monitor.left >= UHD_Width && monitor.bottom - monitor.top >= UHD_Height);
    if (!native_4k) std::fputs("Vulkan 4K unavailable on this display. Keeping the selected size.\n", stderr);
}

Display_Status Display_State(const enhancements::Preferences& draft) noexcept {
    const auto request = Requested(draft);
    const Display_Request active{vulkan, Native_4K_Active(), int(interface_scale * 100 + .5f)};
    if (request == active) return Display_Status::Active;
    if (request != launch) return Display_Status::Restart;
    if (!vulkan) return Display_Status::Vulkan_Unavailable;
    return Display_Status::UHD_Unavailable;
}

bool Initialize_Api() noexcept {
    if(api) return true;
    if (vulkan) api = pending ? pending.Detach() : Create_Vulkan_Api();
    else api = Direct3DCreate9(D3D_SDK_VERSION);
    verbose::Log("graphics", "backend=%s ready=%d scale=%.2f", vulkan ? "Vulkan" : "Direct3D 9", api != nullptr, interface_scale);
    std::fprintf(stderr, "Graphics backend: %s\n", vulkan ? "Vulkan (DXVK)" : "Direct3D 9");
    return api!=nullptr;
}
HRESULT Create_Device(UINT adapter,D3DDEVTYPE type,HWND focus,DWORD flags,D3DPRESENT_PARAMETERS* parameters) noexcept {
    if(!api || device || !parameters) return D3DERR_INVALIDCALL;
    // Background validation must never enter exclusive fullscreen or activate a visible window.
    if(engine::development::Background()) {
        if(!parameters->Windowed || IsWindowVisible(focus) || IsWindowVisible(parameters->hDeviceWindow)) return D3DERR_INVALIDCALL;
        flags|=D3DCREATE_NOWINDOWCHANGES;
    }
    IDirect3DDevice9* created=nullptr;
    const auto status=api->CreateDevice(adapter,type,focus,flags,parameters,&created);
    if(engine::development::Current().Enabled)std::fprintf(stderr,"Development D3D CreateDevice: status=0x%08x adapter=%u type=%u focus=%p flags=0x%08x window=%p size=%ux%u windowed=%d format=%u depth=%u multisample=%u quality=%u swap=%u\n",static_cast<unsigned>(status),adapter,static_cast<unsigned>(type),static_cast<void*>(focus),flags,static_cast<void*>(parameters->hDeviceWindow),parameters->BackBufferWidth,parameters->BackBufferHeight,parameters->Windowed,static_cast<unsigned>(parameters->BackBufferFormat),static_cast<unsigned>(parameters->AutoDepthStencilFormat),static_cast<unsigned>(parameters->MultiSampleType),parameters->MultiSampleQuality,static_cast<unsigned>(parameters->SwapEffect));
    verbose::Log("graphics", "create status=0x%08x size=%ux%u windowed=%d", unsigned(status),
                 parameters->BackBufferWidth, parameters->BackBufferHeight, parameters->Windowed);
    if(SUCCEEDED(status)) { device=created; Reset_Device_Cache(); Bind_Render_Thread(); }
    else if(created) created->Release();
    return status;
}
HRESULT Reset_Device(D3DPRESENT_PARAMETERS* parameters) noexcept {
    if(!device || !parameters) return D3DERR_INVALIDCALL;
    if(engine::development::Background() && (!parameters->Windowed || IsWindowVisible(parameters->hDeviceWindow))) return D3DERR_INVALIDCALL;
    engine::ui::enhancements::viewer.Drop_Depth();
    const auto result=device->Reset(parameters);
    verbose::Log("graphics", "reset status=0x%08x size=%ux%u", unsigned(result),
                 parameters->BackBufferWidth, parameters->BackBufferHeight);
    if(SUCCEEDED(result))Reset_Device_Cache();
    return result;
}
ULONG Release_Device() noexcept {
    engine::ui::enhancements::Release_Textures();
    auto* previous=std::exchange(device,nullptr);
    Reset_Device_Cache();
    return previous ? previous->Release() : 0;
}
ULONG Release_Api() noexcept {
    auto* previous=std::exchange(api,nullptr);
    return previous ? previous->Release() : 0;
}
HRESULT Set_Vertex_Constants_I(UINT first,const int* values,UINT count) noexcept {
    return device ? device->SetVertexShaderConstantI(first,values,count) : D3DERR_INVALIDCALL;
}
REIMPL_REPLACE(0x140177900,engine::graphics::Set_Vertex_Constants_I);
HRESULT Set_Vertex_Constants_B(UINT first,const BOOL* values,UINT count) noexcept {
    return device ? device->SetVertexShaderConstantB(first,values,count) : D3DERR_INVALIDCALL;
}
REIMPL_REPLACE(0x140177930,engine::graphics::Set_Vertex_Constants_B);
HRESULT Set_Pixel_Constants_F(UINT first,const float* values,UINT count) noexcept {
    return device ? device->SetPixelShaderConstantF(first,values,count) : D3DERR_INVALIDCALL;
}
REIMPL_REPLACE(0x1401779a0,engine::graphics::Set_Pixel_Constants_F);
HRESULT Set_Pixel_Constants_I(UINT first,const int* values,UINT count) noexcept {
    return device ? device->SetPixelShaderConstantI(first,values,count) : D3DERR_INVALIDCALL;
}
REIMPL_REPLACE(0x1401779d0,engine::graphics::Set_Pixel_Constants_I);
HRESULT Set_Pixel_Constants_B(UINT first,const BOOL* values,UINT count) noexcept {
    return device ? device->SetPixelShaderConstantB(first,values,count) : D3DERR_INVALIDCALL;
}
REIMPL_REPLACE(0x140177a00,engine::graphics::Set_Pixel_Constants_B);
// D3DX effect-state adapters use this, register, data, count and return S_OK
// after forwarding, matching the recovered effect-state manager contract.
namespace {
template<class T,HRESULT(*Apply)(UINT,T*,UINT) noexcept>
std::int64_t Effect_Constants(void*,UINT first,T* values,UINT count) noexcept {
    Apply(first,values,count);
    return 0;
}
}
REIMPL_REPLACE(0x1401b5480,(Effect_Constants<const int,Set_Vertex_Constants_I>));
REIMPL_REPLACE(0x1401b54b0,(Effect_Constants<const BOOL,Set_Vertex_Constants_B>));
REIMPL_REPLACE(0x1401b5500,(Effect_Constants<const float,Set_Pixel_Constants_F>));
REIMPL_REPLACE(0x1401b5530,(Effect_Constants<const int,Set_Pixel_Constants_I>));
REIMPL_REPLACE(0x1401b5560,(Effect_Constants<const BOOL,Set_Pixel_Constants_B>));
}
