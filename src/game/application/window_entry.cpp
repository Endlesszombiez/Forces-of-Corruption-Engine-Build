#include "game/application/launch_display.hpp"
#include "game/application/background_pointer.hpp"
#include "game/application/background_keyboard.hpp"
#include "game/application/runtime.hpp"
#include "game/application/development_session.hpp"
#include "game/render/window_platform.hpp"
#include "game/leaf/leaf_acv/leaf_api_acv.hpp"
namespace engine::application {
namespace {
LRESULT CALLBACK Engine_Procedure(HWND window,UINT message,WPARAM wparam,LPARAM lparam){
    Observe_Background_Pointer(window,Current().Window,message,lparam);
    Observe_Background_Keyboard(window,Current().Window,message,wparam);
    return static_cast<LRESULT>(leaf::Main_Window_Procedure_ACV(window,message,wparam,lparam));
}
}
bool Create_Engine_Window(void* instance,std::int32_t show){
    graphics::Enumerate_Startup_Monitors();const auto& monitor=graphics::Monitor_Selection();
    Window_Request request{static_cast<HINSTANCE>(instance),&Engine_Procedure,
        engine::application::Launch_Display().Mode.Width,engine::application::Launch_Display().Mode.Height};
    request.Show=show;
    if(monitor.Requested_Index>=0){request.Origin_X=monitor.Bounds.left;request.Origin_Y=monitor.Bounds.top;}
    auto& state=Current();
    if(!Create_Window(state,request))return false;
    if(engine::development::Current().Enabled){RECT client{},outer{};GetClientRect(state.Window,&client);GetWindowRect(state.Window,&outer);std::fprintf(stderr,"Fork window created geometry: requested=%dx%d client=%ldx%ld outer=%ldx%ld show=%d background=%u\n",request.Width,request.Height,client.right,client.bottom,outer.right-outer.left,outer.bottom-outer.top,show,unsigned(engine::development::Background()));std::fflush(stderr);}
    if(!Schedule_Shutdown()){Destroy_Window(state);return false;}
    if(engine::development::Background())SendMessageA(state.Window,WM_ACTIVATEAPP,FALSE,0);
    return true;
}
}
