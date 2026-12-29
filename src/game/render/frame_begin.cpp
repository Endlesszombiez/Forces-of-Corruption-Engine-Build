#include "game/render/frame_handoff.hpp"
#include "frame_begin.hpp"
#include "render_features.hpp"
#include "render_target.hpp"
#include "primitive_effects.hpp"
#include "device.hpp"
#include "device_cache.hpp"
#include "render_state.hpp"
#include "render_thread.hpp"
#include "transform_state.hpp"
#include "window_collection.hpp"
#include "window_state.hpp"
#include "diagnostic_names.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "core/hook.hpp"
#include <xmmintrin.h>
namespace engine::graphics {
std::uintptr_t Run_Global_Render_Effect() {
    auto effect=[] {return Get_Primitive_Effect(Primitive_Effect::Global);};
    auto* p=effect();if(!p)return 0;
    auto slot=[]<class F>(alD3dEffect* object,unsigned index){return reinterpret_cast<F>((*reinterpret_cast<void***>(object))[index]);};
    slot.operator()<std::uint32_t(*)(void*,void*,void*)>(p,8)(p,nullptr,nullptr);
    p=effect();slot.operator()<std::uintptr_t(*)(void*,std::uint32_t)>(p,9)(p,0);
    p=effect();slot.operator()<std::uintptr_t(*)(void*)>(p,10)(p);
    p=effect();return slot.operator()<std::uintptr_t(*)(void*)>(p,11)(p);
}
bool Begin_Render_Frame(void* target,void* depth,std::uint8_t clear,std::uint8_t color,
    std::uint8_t stencil,std::uint32_t face,Frame_Start_Policy policy,Frame_Start_Recovery recover) {
    if(!Device()||!Is_Render_Thread()||!policy||!recover)return false;
    if(!frames::Before_Frame() || !Device() || !Is_Render_Thread())return false;
    auto* device=Device();const auto status=device->TestCooperativeLevel();
    if(status!=S_OK){if(status==D3DERR_DEVICENOTRESET)recover();return false;}
    *Lighting_Workaround_Storage()=policy();
    if(target)static_cast<alD3dRenderTarget*>(target)->Bind(0,face);
    if(depth)static_cast<alD3dDepthBuffer*>(depth)->Bind();
    const auto flags=static_cast<DWORD>(clear|(color?D3DCLEAR_ZBUFFER:0)|(stencil?D3DCLEAR_STENCIL:0));
    frames::Begin();
    const auto cleared=device->Clear(0,nullptr,flags,Render_Features().Clear_Color,1.0f,0);
    if(FAILED(cleared)){OutputDebugStringA(Diagnostic_Name(cleared));OutputDebugStringA("\n");}
    // Preserve recovered behavior: Clear/BeginScene errors do not bypass global
    // effect/culling setup. A failed cooperative-level check does bypass it.
    device->BeginScene();
    ++*Device_Cache_Field<std::uint32_t,0x1d04>();
    const auto mode=Transforms().Enabled?D3DCULL_CCW:D3DCULL_CW;
    auto& cached=*Device_Cache_Field<std::uint32_t,0x138>();
    if(cached!=static_cast<std::uint32_t>(mode)){cached=mode;device->SetRenderState(D3DRS_CULLMODE,mode);}
    Run_Global_Render_Effect();return true;
}
HRESULT Clear_Render_Rectangle(std::uint32_t flags,const float* start,const float* end) {
    std::uint32_t width,height;
    if(*Windowed_Field<std::uint8_t>()) {
        auto* window=*Current_Window_Field<Window_Record*>();
        width=static_cast<std::uint32_t>(window->Client.Right)-static_cast<std::uint32_t>(window->Client.Left); height=static_cast<std::uint32_t>(window->Client.Bottom)-static_cast<std::uint32_t>(window->Client.Top);
    } else {width=*Fullscreen_Field<std::uint32_t,0x0>();height=*Fullscreen_Field<std::uint32_t,0x4>();}
    D3DRECT rect;
    if(start && end) {
        float w=static_cast<float>(static_cast<std::int32_t>(width)),h=static_cast<float>(static_cast<std::int32_t>(height));
        rect.x1=_mm_cvttss_si32(_mm_set_ss(w*start[0])); rect.y1=_mm_cvttss_si32(_mm_set_ss(h*start[1]));
        rect.x2=_mm_cvttss_si32(_mm_set_ss(w*end[0])); rect.y2=_mm_cvttss_si32(_mm_set_ss(h*end[1]));
    } else {rect.x1=0;rect.y1=0;rect.x2=static_cast<LONG>(width);rect.y2=static_cast<LONG>(height);}
    // IDirect3DDevice9 slot 43 = Clear.
    return (*Device_Field<IDirect3DDevice9*>())->Clear(1,&rect,flags,Render_Features().Clear_Color,1.0f,0);
}
}
namespace leaf {
std::uintptr_t Run_Global_Effect_OY(){return engine::graphics::Run_Global_Render_Effect();}
void Set_Render_Global_RW(std::uint32_t value){engine::graphics::Render_Features().Clear_Color=value;}
std::int32_t Clear_Device_Rectangle_MP(std::uint32_t flags,const float* start,const float* end){return engine::graphics::Clear_Render_Rectangle(flags,start,end);}
}
REIMPL_REPLACE(0x140180d20,leaf::Run_Global_Effect_OY);
REIMPL_REPLACE(0x140178470,leaf::Set_Render_Global_RW);
REIMPL_REPLACE(0x1401788a0,leaf::Clear_Device_Rectangle_MP);
