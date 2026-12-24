#pragma once
#include <Windows.h>
#include <cstdint>
namespace engine::application {
inline constexpr char Window_Class[]="TESTWINCLASS";
inline constexpr char Window_Title[]="Star Wars: Empire at War: Forces of Corruption";
inline constexpr wchar_t Network_Title[]=L"Star Wars(R): Empire at War(TM): Forces of Corruption(TM)";
inline constexpr char Instance_Mutex[]="EAWIsRunning";
struct Runtime {
    HWND Window=nullptr;
    HINSTANCE Instance=nullptr;
    HANDLE Mutex=INVALID_HANDLE_VALUE;
    bool Quit=false;
    // Application settings are distinct from the renderer's display state.
    std::uint8_t Windowed=0,UI_Ready=0,Active=1;
    std::uint8_t Input_Enabled=1,Focus_Paused=0,Never_Pause_In_Background=0;
    std::uint32_t Reload_Request_Ticks=0;
    std::uint8_t* Story_Activity=nullptr;
    std::uint8_t* Diagnostics_Activity=nullptr;
    // Scene initialization/cleanup explicitly controls this drawable lifetime.
    void* Menu_Version_Text=nullptr;
    std::int32_t Quit_Code=0;
    bool Owns_Mutex=false,Owns_Class=false;
    WNDPROC Procedure=nullptr;
    Runtime()=default;
    ~Runtime();
    Runtime(const Runtime&)=delete;
    Runtime& operator=(const Runtime&)=delete;
};
Runtime& Current();
enum class Instance_Result { Acquired,Existing,Failed };
Instance_Result Acquire_Instance(Runtime&,const char* name=Instance_Mutex);
bool Release_Instance(Runtime&);
struct Window_Request {
    HINSTANCE Instance;
    WNDPROC Procedure;
    LONG Width,Height,Origin_X=0,Origin_Y=0;
    int Show=SW_SHOWNORMAL;
};
bool Create_Window(Runtime&,const Window_Request&);
bool Destroy_Window(Runtime&);
bool Shutdown(Runtime&);
// Register after window callbacks have constructed their process-owned dependencies.
bool Schedule_Shutdown();
std::uint32_t Pump_Messages(Runtime&);
// Full-engine adapter: configured resolution and production engine callback.
bool Create_Engine_Window(void* instance,std::int32_t show);
}
