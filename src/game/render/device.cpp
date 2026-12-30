#include "game/io/verbose_log.hpp"
#include "mesh_submission.hpp"
#include "frame_replay.hpp"
#include "rigid_scene.hpp"
#include "view_visibility.hpp"
#include "game/anim/pose_publication.hpp"
#include "game/render/device_cache.hpp"
#include "game/ui/enhancements.hpp"
#include "game/ui/model_viewer.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "vulkan_display.hpp"
#include <wrl/client.h>
#include "game/profile/enhancements.hpp"
#include "game/render/device.hpp"
#include "frame_metrics.hpp"
#include "shader_packet.hpp"
#include "depth_packet.hpp"
#include "opaque_groups.hpp"
#include "texture_conversion.hpp"
#include "core/hook.hpp"
#include "game/render/render_thread.hpp"
#include <atomic>
#include <stdexcept>
#include <algorithm>
#include <utility>

namespace engine::graphics {
namespace { IDirect3D9* api=nullptr; IDirect3DDevice9* device=nullptr; std::atomic<std::uint32_t> render_thread{0}; }
std::uint32_t Render_Thread_Id() noexcept { return render_thread.load(std::memory_order_acquire); }
bool Is_Render_Thread() noexcept { return Render_Thread_Id()==GetCurrentThreadId(); }
void Bind_Render_Thread() noexcept { render_thread.store(GetCurrentThreadId(),std::memory_order_release); }
namespace frames {
namespace {
// The installed hidden session has already validated its private check-*
// profile. Only inspect owner-side accounting, never the running tape.
struct Generation_Trace {
    const char* reason;
    bool enabled=false,drained=false,complete=false;
    explicit Generation_Trace(const char* why) noexcept : reason(why) {
        if (!development::Background() || !development::Current().Installed) return;
        wchar_t flag[2]{};
        const auto error=GetLastError();
        enabled=GetEnvironmentVariableW(L"EAW_FORK_SCOUT_ROUNDTRIP",flag,2)==1 && flag[0]==L'1';
        SetLastError(error);
        if (enabled) Report("before");
    }
    ~Generation_Trace() { if (enabled) Report("after"); }
    void Report(const char* phase) const noexcept {
        const auto error=GetLastError();
        const int saved_errno=errno;
        unsigned long saved_doserrno=0;
        (void)_get_doserrno(&saved_doserrno);
        const auto& q=channel;
        unsigned busy=0;
        for (const auto& slot:q.slots) busy+=slot.busy;
        // Complete may issue one final GPU event between these snapshots.
        // The retirement record for the old generation has the final totals.
        std::fprintf(stderr,
            "Fork generation reason=%.32s phase=%s generation=%llu serial=%llu thread=%lu owner=%u attached=%u worker=%u"
            " submitted=%u reclaimed=%u cancelled=%u outstanding=%u busy=%u awaiting=%u producing=%u capturing=%u"
            " uploads=%u failed=%u fault=%ld exception=%u drained=%u complete=%u\n",
            reason ? reason : "unknown",phase,q.generation,q.serial,GetCurrentThreadId(),q.owner,
            unsigned(q.real!=nullptr),unsigned(q.worker),q.submitted,q.reclaimed,q.cancelled,
            q.submitted-q.reclaimed-q.cancelled,busy,unsigned(awaiting),unsigned(q.producing),
            unsigned(capturing!=nullptr),unsigned(Has_Open_Uploads()),unsigned(q.failed||q.needs_restore),
            static_cast<long>(q.fault),unsigned(bool(q.exception)),unsigned(drained),unsigned(complete));
        std::fflush(stderr);
        (void)_set_doserrno(saved_doserrno);
        errno=saved_errno;
        SetLastError(error);
    }
};
}
}
void frames::End_Generation(const char* reason) {
    Generation_Trace trace(reason);
    // Stop submission before the old mode's first mutation. A failed
    // event query must leave the pinned packet in quarantine.
    trace.drained=Drain(reason);
    if (!trace.drained) throw std::runtime_error("Cannot retire graphics generation");
    Check_Completion();
    animation::poses::publication.Reset();
    visibility::ticks.Reset();
    rigid::Reset();
    // A sealed shader packet can still be waiting for the next update.
    shader_jobs::Reset();
    Depth_Jobs().Reset();
    opaque::Jobs().Reset();
    trace.complete=true;
}
IDirect3D9** Api_Storage() noexcept { return &api; }
IDirect3DDevice9** Device_Storage() noexcept { submission::Fence(submission::Barrier::Binding); return &device; }
IDirect3DDevice9* Device() noexcept { submission::Fence(); return device; }
REIMPL_REPLACE(0x1401771a0,engine::graphics::Device);
REIMPL_REPLACE(0x14013f260,engine::graphics::Device);
IDirect3D9* Create_Vulkan_Api() noexcept;
bool Vulkan_Queue_Lost(IDirect3DDevice9*) noexcept;
namespace {
Microsoft::WRL::ComPtr<IDirect3D9> pending;
bool vulkan = false, native_4k = false;
float interface_scale = 1.f;
// Compare effective choices with the launch request. A rejected mode is
// already processed and another restart with the same settings won't help.
struct Display_Request {
    bool Vulkan, UHD;
    int Scale, Samples;
    bool Water, Lighting, HDUnits;
    bool operator==(const Display_Request&) const = default;
};
Display_Request Requested(const enhancements::Preferences& prefs) noexcept {
    using enhancements::Feature;
    return {prefs.Enabled(Feature::Vulkan), prefs.Enabled(Feature::Native_4K),
            prefs.Enabled(Feature::UI_Scaling) ? prefs.ScalePercent : 100, prefs.Requested_Samples(),
            prefs.Enabled(Feature::Water), prefs.Enabled(Feature::Lighting), prefs.Enabled(Feature::HD_Art)};
}
Display_Request launch{false, false, 100, -1};
unsigned active_samples=0;
float detail_bias=1;
void Choose_Samples(UINT adapter,D3DDEVTYPE type,D3DPRESENT_PARAMETERS& p) noexcept {
    if (launch.Samples<0 || !api) return;
    D3DDISPLAYMODE desktop{};
    auto fmt=p.BackBufferFormat;
    if (fmt==D3DFMT_UNKNOWN && SUCCEEDED(api->GetAdapterDisplayMode(adapter,&desktop))) fmt=desktop.Format;
    p.MultiSampleType=D3DMULTISAMPLE_NONE;
    p.MultiSampleQuality=0;
    if (p.SwapEffect!=D3DSWAPEFFECT_DISCARD || fmt==D3DFMT_UNKNOWN) return;
    for (int n=launch.Samples;n>=2;n/=2) {
        auto mode=static_cast<D3DMULTISAMPLE_TYPE>(n);
        auto supports=[&](D3DFORMAT format) {
            DWORD levels=0;
            return SUCCEEDED(api->CheckDeviceMultiSampleType(adapter,type,format,p.Windowed,mode,&levels)) && levels;
        };
        if (supports(fmt) && (!p.EnableAutoDepthStencil || supports(p.AutoDepthStencilFormat))) {
            p.MultiSampleType=mode;
            break;
        }
    }
}
void Inspect_Backbuffer(IDirect3DDevice9* d) noexcept {
    D3DSURFACE_DESC desc{};
    Microsoft::WRL::ComPtr<IDirect3DSurface9> back;
    if (FAILED(d->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&back)) || FAILED(back->GetDesc(&desc))) return;
    active_samples=desc.MultiSampleType;
    // Projected coverage is an area. Cap the bias to avoid forcing a whole fleet to LOD max.
    detail_bias=std::clamp(float(desc.Height)/864.f,1.f,2.f);
    std::fprintf(stderr,"Fidelity backbuffer: requested=%d actual=%u quality=%lu bias=%.2f\n",
                 launch.Samples,active_samples,desc.MultiSampleQuality,detail_bias);
}
}
unsigned Active_Samples() noexcept {return active_samples;}
bool HD_Units_Active() noexcept {return launch.HDUnits;}
bool Enhanced_Water() noexcept {return launch.Water;}
bool Enhanced_Lighting() noexcept {return launch.Lighting;}
float Detail_Bias() noexcept {
    return enhancements::Enabled(enhancements::Feature::Unit_Detail) ? detail_bias : 1.f;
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

bool Restart_Required(const enhancements::Preferences& draft) noexcept {
    return Requested(draft)!=Requested(enhancements::Applied()) && Display_State(draft)==Display_Status::Restart;
}

Display_Status Display_State(const enhancements::Preferences& draft) noexcept {
    const auto request = Requested(draft);
    const Display_Request active{vulkan, Native_4K_Active(), int(interface_scale * 100 + .5f),launch.Samples,launch.Water,launch.Lighting,launch.HDUnits};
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
    // The full frame and legacy mesh workers cannot share a device.
    // DXVK exposes the same D3D9 command interface. Its own command stream
    // stays below the proxy and its GPU event queries still gate retirement.
    // Keep window operations, creation, reset and final Release on this thread.
    submission::mode=submission::Mode::Off;
    if (vulkan && development::Background() && !HD_Units_Active()) {
        try {
            auto value=development::Environment("EAW_FORK_MESH_SUBMIT");
            if (development::Environment("EAW_FORK_WORKERS")!="0") {
                if (value=="inline") submission::mode=submission::Mode::Inline;
                if (value=="1") submission::mode=submission::Mode::Worker;
            }
        } catch (...) {}
        if (submission::mode!=submission::Mode::Off) flags|=D3DCREATE_MULTITHREADED;
    }
    bool replay=false,worker=false;
    if (development::Background() && parameters->Windowed && !HD_Units_Active() &&
        submission::mode==submission::Mode::Off) {
        try {
            const auto option=development::Environment("EAW_FORK_FRAME_REPLAY");
            const bool dxvk=development::Environment("EAW_FORK_DXVK_REPLAY")=="1";
            // Never silently switch a DXVK replay request to native D3D9
            // when initialization fell back. Ordinary selection is unchanged.
            if (vulkan==dxvk && (!dxvk || (development::Current().Installed &&
                development::Environment("EAW_FORK_MESH_SUBMIT").empty() &&
                development::Environment("EAW_FORK_WORKERS")!="0"))) {
                worker=option=="worker";
                replay=worker || (!dxvk && option=="inline");
            }
        } catch (...) {}
        if (replay) flags|=D3DCREATE_MULTITHREADED;
    }
    IDirect3DDevice9* created=nullptr;
    auto selected=*parameters;
    Choose_Samples(adapter,type,selected);
    auto status=api->CreateDevice(adapter,type,focus,flags,&selected,&created);
    if (FAILED(status) && launch.Samples>0 && selected.MultiSampleType!=D3DMULTISAMPLE_NONE) {
        if (created) { created->Release(); created=nullptr; }
        selected=*parameters;
        selected.MultiSampleType=D3DMULTISAMPLE_NONE;
        selected.MultiSampleQuality=0;
        status=api->CreateDevice(adapter,type,focus,flags,&selected,&created);
    }
    if (SUCCEEDED(status)) { *parameters=selected; Inspect_Backbuffer(created); }
    if(engine::development::Current().Enabled)std::fprintf(stderr,"Development D3D CreateDevice: status=0x%08x adapter=%u type=%u focus=%p flags=0x%08x window=%p size=%ux%u windowed=%d format=%u depth=%u multisample=%u quality=%u swap=%u\n",static_cast<unsigned>(status),adapter,static_cast<unsigned>(type),static_cast<void*>(focus),flags,static_cast<void*>(parameters->hDeviceWindow),parameters->BackBufferWidth,parameters->BackBufferHeight,parameters->Windowed,static_cast<unsigned>(parameters->BackBufferFormat),static_cast<unsigned>(parameters->AutoDepthStencilFormat),static_cast<unsigned>(parameters->MultiSampleType),parameters->MultiSampleQuality,static_cast<unsigned>(parameters->SwapEffect));
    verbose::Log("graphics", "create status=0x%08x size=%ux%u windowed=%d", unsigned(status),
                 parameters->BackBufferWidth, parameters->BackBufferHeight, parameters->Windowed);
    if(SUCCEEDED(status)) {
        device=replay ? frames::Attach(created,worker,vulkan ? Vulkan_Queue_Lost : nullptr) : created;
        Reset_Device_Cache();
        Bind_Render_Thread();
        if (replay) std::fprintf(stderr,
            "Fork frame device backend=%s owner=%lu worker=%u attached=%u mesh_worker=%u\n",
            vulkan ? "dxvk" : "d3d9",GetCurrentThreadId(),unsigned(worker),
            unsigned(device!=created && frames::Enabled()),unsigned(submission::mode!=submission::Mode::Off));
    }
    else if(created) created->Release();
    return status;
}
HRESULT Reset_Device(D3DPRESENT_PARAMETERS* parameters) noexcept {
    if(!device || !parameters) return D3DERR_INVALIDCALL;
    if(engine::development::Background() && (!parameters->Windowed || IsWindowVisible(parameters->hDeviceWindow))) return D3DERR_INVALIDCALL;
    if (!frames::Drain("reset")) return D3DERR_DEVICELOST;
    submission::Stop();
    animation::poses::publication.Reset();
    visibility::ticks.Reset();
    rigid::Reset();
    shader_jobs::Reset();
    Depth_Jobs().Reset();
    opaque::Jobs().Reset();
    frame_metrics::Reset();
    engine::ui::enhancements::viewer.Drop_Depth();
    auto selected=*parameters;
    D3DDEVICE_CREATION_PARAMETERS creation{};
    if (SUCCEEDED(device->GetCreationParameters(&creation))) Choose_Samples(creation.AdapterOrdinal,creation.DeviceType,selected);
    auto result=device->Reset(&selected);
    if (FAILED(result) && result!=D3DERR_DEVICELOST && launch.Samples>0 && selected.MultiSampleType!=D3DMULTISAMPLE_NONE) {
        selected=*parameters;
        selected.MultiSampleType=D3DMULTISAMPLE_NONE;
        selected.MultiSampleQuality=0;
        result=device->Reset(&selected);
    }
    if (SUCCEEDED(result)) { *parameters=selected; Inspect_Backbuffer(device); }
    verbose::Log("graphics", "reset status=0x%08x size=%ux%u", unsigned(result),
                 parameters->BackBufferWidth, parameters->BackBufferHeight);
    if(SUCCEEDED(result))Reset_Device_Cache();
    return result;
}
ULONG Release_Device() noexcept {
    frames::Detach();
    submission::Stop();
    submission::mode=submission::Mode::Off;
    Finish_Texture_Cache_Writes();
    animation::poses::publication.Reset();
    visibility::ticks.Reset();
    rigid::Reset();
    shader_jobs::Reset();
    Depth_Jobs().Reset();
    opaque::Jobs().Reset();
    frame_metrics::Reset();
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
    submission::Fence();
    return device ? device->SetVertexShaderConstantI(first,values,count) : D3DERR_INVALIDCALL;
}
REIMPL_REPLACE(0x140177900,engine::graphics::Set_Vertex_Constants_I);
HRESULT Set_Vertex_Constants_B(UINT first,const BOOL* values,UINT count) noexcept {
    submission::Fence();
    return device ? device->SetVertexShaderConstantB(first,values,count) : D3DERR_INVALIDCALL;
}
REIMPL_REPLACE(0x140177930,engine::graphics::Set_Vertex_Constants_B);
HRESULT Set_Pixel_Constants_F(UINT first,const float* values,UINT count) noexcept {
    submission::Fence(submission::Barrier::Pixel);
    return device ? device->SetPixelShaderConstantF(first,values,count) : D3DERR_INVALIDCALL;
}
REIMPL_REPLACE(0x1401779a0,engine::graphics::Set_Pixel_Constants_F);
HRESULT Set_Pixel_Constants_I(UINT first,const int* values,UINT count) noexcept {
    submission::Fence(submission::Barrier::Pixel);
    return device ? device->SetPixelShaderConstantI(first,values,count) : D3DERR_INVALIDCALL;
}
REIMPL_REPLACE(0x1401779d0,engine::graphics::Set_Pixel_Constants_I);
HRESULT Set_Pixel_Constants_B(UINT first,const BOOL* values,UINT count) noexcept {
    submission::Fence(submission::Barrier::Pixel);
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
