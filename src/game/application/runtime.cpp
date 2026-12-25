#include "game/application/development_session.hpp"
#include "game/application/runtime.hpp"
#include "game/render/vulkan_display.hpp"
#include <climits>
#include <cstdlib>
namespace engine::application {
Runtime::~Runtime(){Shutdown(*this);}
Runtime& Current(){static Runtime owner;return owner;}
bool Schedule_Shutdown(){
    // Current already exists before this hook; callbacks' statics must also exist.
    Current();
    static const bool registered=std::atexit(+[]{Shutdown(Current());})==0;
    return registered;
}
Instance_Result Acquire_Instance(Runtime& state,const char* name){
    if(state.Mutex!=INVALID_HANDLE_VALUE && state.Mutex)return state.Owns_Mutex?Instance_Result::Acquired:Instance_Result::Existing;
    const auto identity=engine::development::IPC_Name(name);
    auto handle=CreateMutexA(nullptr,TRUE,identity.c_str());const auto error=GetLastError();
    if(!handle)return Instance_Result::Failed;
    if(error==ERROR_ALREADY_EXISTS){CloseHandle(handle);return Instance_Result::Existing;}
    state.Mutex=handle;state.Owns_Mutex=true;return Instance_Result::Acquired;
}
bool Release_Instance(Runtime& state){
    if(!state.Mutex || state.Mutex==INVALID_HANDLE_VALUE)return true;
    // Release only on the owning thread; preserve a failed lease for explicit retry.
    if(state.Owns_Mutex && !ReleaseMutex(state.Mutex))return false;
    state.Owns_Mutex=false;
    if(!CloseHandle(state.Mutex))return false;
    state.Mutex=INVALID_HANDLE_VALUE;return true;
}
bool Destroy_Window(Runtime& state){
    if(state.Window){
        if(IsWindow(state.Window) && !DestroyWindow(state.Window))return false;
        state.Window=nullptr;
    }
    if(state.Owns_Class){
        if(!UnregisterClassA(Window_Class,state.Instance))return false;
        state.Owns_Class=false;
    }
    state.Procedure=nullptr;return true;
}
bool Shutdown(Runtime& state){const bool window=Destroy_Window(state);const bool mutex=Release_Instance(state);return window && mutex;}
bool Create_Window(Runtime& state,const Window_Request& request){
    if(!request.Instance || !request.Procedure || request.Width<=0 || request.Height<=0){SetLastError(ERROR_INVALID_PARAMETER);return false;}
    if(state.Window && IsWindow(state.Window)){
        if(state.Instance==request.Instance && state.Procedure==request.Procedure)return true;
        SetLastError(ERROR_ALREADY_EXISTS);return false;
    }
    if(state.Owns_Class && state.Instance!=request.Instance){SetLastError(ERROR_CLASS_ALREADY_EXISTS);return false;}
    WNDCLASSEXA wc{};wc.cbSize=sizeof wc;wc.style=0x200b;wc.lpfnWndProc=request.Procedure;
    wc.hInstance=request.Instance;wc.hIcon=LoadIconA(request.Instance,MAKEINTRESOURCEA(0x83));
    wc.hIconSm=LoadIconA(request.Instance,MAKEINTRESOURCEA(0x84));wc.hbrBackground=reinterpret_cast<HBRUSH>(6);wc.lpszClassName=Window_Class;
    if(!RegisterClassExA(&wc)){
        if(GetLastError()!=ERROR_CLASS_ALREADY_EXISTS)return false;
        WNDCLASSEXA existing{};existing.cbSize=sizeof existing;
        if(!GetClassInfoExA(request.Instance,Window_Class,&existing) || existing.lpfnWndProc!=request.Procedure ||
           existing.style!=wc.style || existing.cbClsExtra!=0 || existing.cbWndExtra!=0){SetLastError(ERROR_CLASS_ALREADY_EXISTS);return false;}
    }else state.Owns_Class=true;
    state.Instance=request.Instance;state.Procedure=request.Procedure;
    RECT rectangle{0,0,request.Width,request.Height};
    const bool borderless = graphics::Native_4K_Active() && state.Windowed;
    const DWORD style = borderless ? WS_POPUP : WS_OVERLAPPEDWINDOW;
    if(!AdjustWindowRect(&rectangle,style,FALSE)){const auto error=GetLastError();Destroy_Window(state);SetLastError(error);return false;}
    const auto width=static_cast<std::int64_t>(rectangle.right)-rectangle.left;
    const auto height=static_cast<std::int64_t>(rectangle.bottom)-rectangle.top;
    const auto x=static_cast<std::int64_t>(request.Origin_X)+(rectangle.left>0?rectangle.left:0);
    const auto y=static_cast<std::int64_t>(request.Origin_Y)+(rectangle.top>0?rectangle.top:0);
    if(width<=0 || height<=0 || width>LONG_MAX || height>LONG_MAX || x+width>LONG_MAX || y+height>LONG_MAX){
        Destroy_Window(state);SetLastError(ERROR_INVALID_PARAMETER);return false;
    }
    // Preserve the reviewed clamp: decorations may not precede the monitor origin.
    const auto title=engine::development::Current().Enabled?std::string(Window_Title)+" ["+engine::development::Current().ID+"]":std::string(Window_Title);
    const auto background=engine::development::Current().Enabled&&engine::development::Current().Background;
    state.Window=CreateWindowExA(background?(WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW):0,Window_Class,title.c_str(),style,static_cast<int>(x),static_cast<int>(y),
        static_cast<int>(width),static_cast<int>(height),nullptr,nullptr,request.Instance,nullptr);
    if(!state.Window){const auto error=GetLastError();Destroy_Window(state);SetLastError(error);return false;}
    ShowWindow(state.Window,background?SW_HIDE:borderless?SW_SHOWNORMAL:request.Show);UpdateWindow(state.Window);return true;
}
std::uint32_t Pump_Messages(Runtime& state){
    MSG message{};std::uint32_t dispatched=0;
    while(PeekMessageA(&message,nullptr,0,0,PM_REMOVE|PM_NOYIELD)){
        if(message.message==WM_QUIT){state.Quit=1;state.Quit_Code=static_cast<std::int32_t>(message.wParam);break;}
        if(!TranslateAcceleratorA(message.hwnd,nullptr,&message)){TranslateMessage(&message);DispatchMessageA(&message);++dispatched;}
    }
    return dispatched;
}
}
