#include "startup_window.hpp"
#include "application_startup.hpp"
#include "application_state.hpp"
#include "window_platform.hpp"
#include "window_collection.hpp"
#include "window_state.hpp"
#include "render_thread.hpp"
#include "device.hpp"
#include "frame_completion.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_ru/leaf_api_ru.hpp"
#include "core/hook.hpp"
namespace engine::graphics {
namespace {constinit HWND startup_window=nullptr;}
HWND Startup_Display_Window() noexcept{return startup_window;}
void Publish_Startup_Display_Window(HWND window) noexcept{startup_window=window;}
Application_Startup_Result Initialize_Render_Application(HWND window,HWND focus,Accept_Display configuration,std::uint8_t reference,std::uint8_t fullscreen,std::uint32_t width,std::uint32_t height,std::uint32_t format,HMONITOR monitor) {
    Application().Setup_Active=1;
    Bind_Render_Thread();
    *Window_Main_Field<void*,0x8>()=focus;
    Initialize_Application_Title();
    *Requested_Mode_Field<std::uint32_t,0x0>()=width;
    *Requested_Mode_Field<std::uint32_t,0x4>()=height;
    *Requested_Mode_Field<std::uint32_t,0x8>()=format;
    Application().Requested_Selection_Flag=fullscreen^1;
    if(Device()) {const auto status=Prepare_Window_Reset();if(FAILED(status))return {status,false};}
    Release_Device();
    Release_Api();
    Initialize_Window_Platform(static_cast<HMONITOR>(monitor));
    *Window_Main_Field<void*,0x0>()=window;
    *Windowed_Field<std::uint8_t>()=1;
    *Display_Field<std::uint8_t,0x91>()=0;
    *Display_Field<std::uint8_t,0x92>()=0;
    *Display_Field<std::uint8_t,0x93>()=0;
    *Display_Field<std::uint8_t,0x94>()=0;
    *Display_Field<std::uint8_t,0x95>()=0;
    *Display_Field<std::uint8_t,0x96>()=0;
    *Display_Field<std::uint8_t,0x97>()=0;
    *Display_Field<std::uint32_t,0x9c>()=0;
    *Display_Field<std::uint8_t,0x98>()=1;
    *Display_Field<std::uint8_t,0x99>()=0;
    Application().Startup_Counter=0;
    Reset_Application_Information();
    *Display_Field<std::uint8_t,0x9a>()=0;
    *Display_Field<std::uint8_t,0x9b>()=1;
    auto*& d3d=*Api_Field<IDirect3D9*>();
    Initialize_Api();
    if(!d3d)return {static_cast<HRESULT>(0x82000001u),true};
    *Enumeration_Field<IDirect3D9*,0x0>()=d3d;
    Display_Enumeration_State().Accept=configuration;
    *Enumeration_Field<std::uint32_t,0x24>()=8;
    *Enumeration_Field<std::uint8_t,0x31>()=1;
    const auto error=static_cast<std::int32_t>(Enumerate_Displays(Display_Enumeration_State()));
    if(error<0) {
        // IDirect3D9 slot 2: IUnknown::Release.
        if(d3d) Release_Api();
        return {error,true};
    }
    if(!*Window_Main_Field<void*,0x8>()) *Window_Main_Field<void*,0x8>()=*Window_Main_Field<void*,0x0>();
    Capture_Window_Style();
    GetWindowRect(static_cast<HWND>(*Window_Main_Field<void*,0x0>()),Window_Main_Field<RECT,0x10>());
    GetClientRect(static_cast<HWND>(*Window_Main_Field<void*,0x0>()),Window_Main_Field<RECT,0x20>());
    const bool full=leaf::Select_Fullscreen_Combo_NJ(0,reference,monitor);
    const bool win=leaf::Select_Windowed_Display_NI(false,reference!=0,monitor);
    if(Application().Requested_Selection_Flag && full) *Display_Field<std::uint8_t,0x0>()=0;
    if(!win) {
        if(!full) {
            // IDirect3D9 slot 2: IUnknown::Release.
            if(d3d) Release_Api();
            return {static_cast<HRESULT>(0x82000003u),true};
        }
        *Display_Field<std::uint8_t,0x0>()=0;
    }
    *Current_Window_Field<void*>()=Window_Main_Field<void,0x0>();
    Clear_Deferred_Frame_Resource();
    return {S_OK,false};
}
}
namespace leaf {
bool Initialize_D3D_Application_RU(void* window,void* focus,void* configuration,std::uint8_t reference,std::uint8_t fullscreen,std::uint32_t width,std::uint32_t height,std::uint32_t format,void* monitor) {
    const auto status=engine::graphics::Initialize_Render_Application(static_cast<HWND>(window),static_cast<HWND>(focus),reinterpret_cast<engine::graphics::Accept_Display>(configuration),reference,fullscreen,width,height,format,static_cast<HMONITOR>(monitor));
    if(FAILED(status.Status)){if(status.Report_Error)Display_D3D_Error_NV(status.Status,1);return false;}
    return true;
}
}
REIMPL_REPLACE(0x140176160,leaf::Initialize_D3D_Application_RU);
