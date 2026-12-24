#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
struct Application_Information {
    std::uint32_t Counter0=0,Counter4=0;
    const char* Title=nullptr;
    char Device_Description[1024]{},Text_Buffer[1024]{},Adapter_Name[1024]{};
};
static_assert(offsetof(Application_Information,Title)==8 && offsetof(Application_Information,Device_Description)==0x10 && offsetof(Application_Information,Text_Buffer)==0x410 && offsetof(Application_Information,Adapter_Name)==0x810 && sizeof(Application_Information)==0xc10);
struct Application_State {
    Application_Information Information;
    std::uint32_t Startup_Counter=0;
    std::uint8_t Requested_Selection_Flag=0,Setup_Active=0,Suppress_Errors=0;
};
Application_State& Application() noexcept;
// Recovered startup only clears the first byte of each text buffer.
void Initialize_Application_Title() noexcept;
void Reset_Application_Information() noexcept;
}
