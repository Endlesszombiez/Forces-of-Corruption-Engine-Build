#include "game/render/display_enumeration.hpp"
#include "game/render/window_state.hpp"
#include "vulkan_display.hpp"
#include "game/render/device_state.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "core/hook.hpp"
namespace g=engine::graphics;
namespace {template<class T> T* Element(g::Display_Array* a,std::uint32_t i){return static_cast<T*>(foundation::Mode_Array_Element(a,i));}}
namespace leaf {
bool Select_Windowed_Display_NI(bool hardware, bool reference, void* monitor) {
    if(!*g::Api_Field<IDirect3D9*>() || !g::Display_Enumeration_State().Adapters)return false;
    D3DDISPLAYMODE mode{};
    // IDirect3D9 slots 8 GetAdapterDisplayMode and 15 GetAdapterMonitor;
    // 0x140176293 stores Direct3DCreate9's result in this global.
    if(FAILED((*g::Api_Field<IDirect3D9*>())->GetAdapterDisplayMode(0,&mode)))return false;
    g::Display_Adapter* selectedAdapter=nullptr;
    g::Display_Device* selectedDevice=nullptr;
    g::Display_Combination* selected=nullptr;
    auto array=[] { return g::Display_Enumeration_State().Adapters; };
    bool finished=false;
    for (std::uint32_t a=0; a<array()->Count && !finished; ++a) {
        auto* adapter=static_cast<g::Display_Adapter*>(foundation::Mode_Array_Element(array(),a));
        auto actual=(*engine::graphics::Api_Field<IDirect3D9*>())->GetAdapterMonitor(adapter->Index);
        if (monitor && monitor!=actual) continue;
        for (std::uint32_t d=0; d<adapter->Devices->Count && !finished; ++d) {
            auto* device=static_cast<g::Display_Device*>(foundation::Mode_Array_Element(adapter->Devices,d));
            if ((hardware && device->Type!=1) || (reference && device->Type!=2)) continue;
            for (std::uint32_t m=0; m<device->Combinations->Count; ++m) {
                auto* candidate=static_cast<g::Display_Combination*>(foundation::Mode_Array_Element(device->Combinations,m));
                if (candidate->Windowed && candidate->Adapter_Format==mode.Format &&
                    (!selected || (selected->Type!=1 && candidate->Type==1) ||
                     (candidate->Type==1 && candidate->Back_Buffer_Format==candidate->Adapter_Format))) {
                    selectedAdapter=adapter; selectedDevice=device; selected=candidate;
                    if (candidate->Type==1 && candidate->Back_Buffer_Format==candidate->Adapter_Format) { finished=true; break; }
                }
            }
        }
    }
    if (!selected) return false;
    *engine::graphics::Display_Field<std::uint32_t,0x44>()=*engine::graphics::Window_Main_Field<std::uint32_t,0x28>()-*engine::graphics::Window_Main_Field<std::uint32_t,0x20>();
    *engine::graphics::Display_Field<std::uint32_t,0x48>()=*engine::graphics::Window_Main_Field<std::uint32_t,0x2c>()-*engine::graphics::Window_Main_Field<std::uint32_t,0x24>();
    *engine::graphics::Display_Field<g::Display_Adapter*,0x8>()=selectedAdapter;
    *engine::graphics::Display_Field<g::Display_Device*,0x10>()=selectedDevice;
    *engine::graphics::Display_Field<g::Display_Combination*,0x18>()=selected;
    *engine::graphics::Display_Field<bool,0x0>()=true;
    *engine::graphics::Display_Field<D3DDISPLAYMODE,0x20>()=mode;
    auto first=[](g::Display_Array* v) { return *static_cast<std::uint32_t*>(foundation::Mode_Array_Element(v,0)); };
    if (*engine::graphics::Depth_Enabled_Field<bool>()) *engine::graphics::Display_Field<std::uint32_t,0x30>()=first(selected->Depth);
    *engine::graphics::Display_Field<std::uint32_t,0x34>()=first(selected->Samples);
    *engine::graphics::Display_Field<std::uint32_t,0x38>()=0;
    *engine::graphics::Display_Field<std::uint32_t,0x3c>()=first(selected->Processing);
    *engine::graphics::Display_Field<std::uint32_t,0x40>()=first(selected->Intervals);
    return true;
}
REIMPL_REPLACE(0x140179210,leaf::Select_Windowed_Display_NI);
bool Select_Fullscreen_Combo_NJ(std::uint8_t requireHAL,std::uint8_t requireREF,void* monitor) {
    if(!*g::Api_Field<IDirect3D9*>() || !g::Display_Enumeration_State().Adapters)return false;
    g::Display_Adapter* selectedAdapter=nullptr; g::Display_Device* selectedDevice=nullptr; g::Display_Combination* selected=nullptr;
    D3DDISPLAYMODE selectedMode{};
    auto adapters=[] { return g::Display_Enumeration_State().Adapters; };
    for(std::uint32_t i=0;i<adapters()->Count;++i) {
        auto* adapter=Element<g::Display_Adapter>(adapters(),i);
        auto* d3d=*engine::graphics::Api_Field<IDirect3D9*>();
        // IDirect3D9 from Direct3DCreate9 in 140176160: slots 15 and 8.
        auto* adapterMonitor=d3d->GetAdapterMonitor(adapter->Index);
        if(monitor && monitor!=adapterMonitor) continue;
        D3DDISPLAYMODE desktop;
        if(FAILED((*g::Api_Field<IDirect3D9*>())->GetAdapterDisplayMode(adapter->Index,&desktop)))continue;
        for(std::uint32_t j=0;j<adapter->Devices->Count;++j) {
            auto* device=Element<g::Display_Device>(adapter->Devices,j);
            if(requireHAL && device->Type!=1) continue;
            if(requireREF && device->Type!=2) continue;
            for(std::uint32_t k=0;k<device->Combinations->Count;++k) {
                auto* combo=Element<g::Display_Combination>(device->Combinations,k);
                const bool matches=combo->Adapter_Format==desktop.Format;
                if(combo->Windowed) continue;
                bool choose=!selected || (selected->Type!=1 && device->Type==1);
                if(!choose && combo->Type==1) {
                    if(selected->Adapter_Format==desktop.Format) choose=matches && combo->Back_Buffer_Format==combo->Adapter_Format;
                    else choose=matches;
                }
                if(choose) {
                    selectedAdapter=adapter; selectedDevice=device; selected=combo; selectedMode=desktop;
                    if(device->Type==1 && matches && combo->Back_Buffer_Format==combo->Adapter_Format) goto chosen;
                }
            }
        }
    }
chosen:
    if(!selected) return false;
    D3DDISPLAYMODE mode{}; D3DDISPLAYMODE fallback{}, uhd{};
    for(std::uint32_t i=0;i<selectedAdapter->Modes->Count;++i) {
        auto* candidate=Element<D3DDISPLAYMODE>(selectedAdapter->Modes,i);
        if(candidate->Format!=selected->Adapter_Format) continue;
        if (g::Native_4K_Active() && candidate->Width == g::UHD_Width && candidate->Height == g::UHD_Height &&
            (!uhd.Width || candidate->RefreshRate == selectedMode.RefreshRate)) uhd = *candidate;
        if(candidate->Width==g::Requested_Mode().Width && candidate->Height==g::Requested_Mode().Height && candidate->RefreshRate==g::Requested_Mode().Refresh) { mode=*candidate; break; }
        // The original tests height but both height paths copy the candidate.
        if(candidate->Width==selectedMode.Width || fallback.Width==0) { mode=*candidate; fallback=mode; }
    }
    if (uhd.Width && (mode.Width != g::UHD_Width || mode.Height != g::UHD_Height)) mode = uhd;
    if(!mode.Width || !mode.Height)return false;
    *engine::graphics::Fullscreen_Field<D3DDISPLAYMODE,0x0>()=mode;
    *engine::graphics::Display_Field<g::Display_Adapter*,0x50>()=selectedAdapter; *engine::graphics::Display_Field<g::Display_Device*,0x58>()=selectedDevice; *engine::graphics::Display_Field<g::Display_Combination*,0x60>()=selected;
    *engine::graphics::Display_Field<std::uint8_t,0x0>()=0;
    if(*engine::graphics::Depth_Enabled_Field<std::uint8_t>()) *engine::graphics::Display_Field<std::uint32_t,0x78>()=*Element<std::uint32_t>(selected->Depth,0);
    *engine::graphics::Display_Field<std::uint32_t,0x7c>()=*Element<std::uint32_t>(selected->Samples,0);
    *engine::graphics::Display_Field<std::uint32_t,0x80>()=0;
    *engine::graphics::Display_Field<std::uint32_t,0x84>()=*Element<std::uint32_t>(selected->Intervals,0);
    const std::uint32_t zero=0;
    *engine::graphics::Display_Field<std::uint32_t,0x88>()=foundation::Mode_Array_Contains(selected->Processing,&zero)?0:*Element<std::uint32_t>(selected->Processing,0);
    return true;
}
REIMPL_REPLACE(0x140179460,leaf::Select_Fullscreen_Combo_NJ);
}
