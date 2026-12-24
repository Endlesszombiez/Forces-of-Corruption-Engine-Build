#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/render/window_state.hpp"
#include "game/leaf/leaf_pp/leaf_api_pp.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/render/application_state.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <cstring>
namespace engine::graphics {
Application_State& Application() noexcept {static Application_State state;return state;}
void Initialize_Application_Title() noexcept {Application().Information.Title="D3D9 Application";}
void Reset_Application_Information() noexcept {
    auto& info=Application().Information;
    info.Counter0=0;info.Counter4=0;info.Device_Description[0]=0;info.Text_Buffer[0]=0;info.Adapter_Name[0]=0;
}
}
namespace leaf {
std::int32_t Display_D3D_Error_NV(std::int32_t error,std::int32_t action) {
    auto& application=engine::graphics::Application();if(application.Suppress_Errors)return error;
    const char* text="Generic application error. Enable\ndebug output for detailed information.";
    switch(static_cast<std::uint32_t>(error)) {
    case 0x8007000e:text="Not enough memory.";break;
    case 0x82000001:text="Could not initialize Direct3D. You may\nwant to check that the latest version of\nDirectX is correctly installed on your\nsystem.  Also make sure that this program\nwas compiled with header files that match\nthe installed DirectX DLLs.";break;
    case 0x82000003:text="Could not find any compatible Direct3D\ndevices.";break;
    case 0x82000004:text="This application cannot run in a desktop\nwindow with the current display settings.\nPlease change your desktop settings to a\n16- or 32-bit display mode and re-run this\napplication.";break;
    case 0x82000005:text="No hardware-accelerated Direct3D devices\nwere found.";break;
    case 0x82000006:text="This application requires functionality that is\nnot available on your Direct3D hardware\naccelerator.";break;
    case 0x82000007:text="Your Direct3D hardware accelerator cannot\nrender into a window.\nPress F2 while the app is running to see a\nlist of available devices and modes.";break;
    case 0x82000008:text="Your Direct3D hardware accelerator cannot\nrender into a window with the current\ndesktop display settings.\nPress F2 while the app is running to see a\nlist of available devices and modes.";break;
    case 0x82000009:text="This application requires functionality that is\nnot available on your Direct3D hardware\naccelerator with the current desktop display\nsettings.\nPress F2 while the app is running to see a\nlist of available devices and modes.";break;
    case 0x80070002:case 0x8200000b:text="Could not load required media.";break;
    case 0x8200000c:text="Could not reset the Direct3D device.";break;
    case 0x8200000a:text="A D3D object has a non-zero reference\ncount (meaning things were not properly\ncleaned up).";break;
    case 0x8200000d:text="Warning: Nothing will be rendered.\nThe reference rendering device was selected, but your\ncomputer only has a reduced-functionality reference device\ninstalled.  Install the DirectX SDK to get the full\nreference device.\n";break;
    case 0x8876017c:text="Not enough video memory.";break;
    default:break;
    }
    // Longest mapped text plus either suffix fits the recovered 512-byte buffer.
    char message[0x200];std::strcpy(message,text);
    if(action==1){application.Suppress_Errors=1;std::strcat(message,"\n\nThis application will now exit.");}
    else if(action==2)std::strcat(message,"\n\nSwitching to the reference rasterizer,\na software device that implements the entire\nDirect3D feature set, but runs very slowly.");
    if(engine::development::Current().Enabled&&engine::development::Current().Background){OutputDebugStringA(message);std::fprintf(stderr,"Direct3D error 0x%08x: %s\n",static_cast<unsigned>(error),message);}
    else MessageBoxA(nullptr,message,application.Information.Title,action==1?MB_ICONHAND:MB_ICONEXCLAMATION);
    if(action==1)TerminateProcess(GetCurrentProcess(),0);
    return error;
}
REIMPL_REPLACE(0x14017a460,leaf::Display_D3D_Error_NV);
}

namespace leaf {
std::uint32_t Select_Reference_Display_PP(std::uint8_t reference, void* monitor) {
    const bool fullscreen=Select_Fullscreen_Combo_NJ(0,reference,monitor);
    const bool windowed=Select_Windowed_Display_NI(false,reference!=0,monitor);
    if(engine::graphics::Application().Requested_Selection_Flag && fullscreen) *engine::graphics::Display_Field<std::uint8_t,0x0>()=0;
    if(!windowed) {
        if(!fullscreen) return 0x82000003u;
        *engine::graphics::Display_Field<std::uint8_t,0x0>()=0;
    }
    return 0;
}
REIMPL_REPLACE(0x140179760, leaf::Select_Reference_Display_PP);
}
