#pragma once
#include "game/statics/msvc_stl.hpp"
#include <type_traits>
namespace engine::application {
struct Startup_Settings {
    std::uint16_t Local_Port=0,Broadcast2=0,Broadcast3=0,Broadcast4=0;
    std::uint32_t Network_Port=1234,Sync_Filter=15,XML_Checksum=0,Raw_XML_Checksum=0,Checksum_Build=0,Checksum_Build_Override=0;
    std::uint8_t Input_Mode_Override=0,Audio_Option=0;
    std::int32_t FPS_Cap=200,Language=-1;
    std::uint8_t Window_Mode_Override=0,Media_Center=0,Multiplayer=0,Deep_Sync=0;
    std::uint8_t Recording_Enabled=0,Recording_Auxiliary=0,Skip_Base_Search=0,Skip_Base_Search_Alternate=0;
    // Release-build startup/debug controls: original .data tail initializes all to zero.
    std::uint8_t Quick_Map=0,Quick_Recording=0,Debug_Commands_Active=0,Debug_Commands_Allowed=0;
    std::uint8_t Suppress_Startup_Presentation=0,Skip_Intro_Movie=0;
    std::uint8_t Enable_Startup_Logging=0; // a61b0e: distinct from the logging service default.
    const char* Save_Extension="PetroglyphFoC64Save";
    game_stl::String Recording_Path,Launch_Save,Base_Path_Override;
    Startup_Settings();
    ~Startup_Settings();
    Startup_Settings(const Startup_Settings&)=delete;
    Startup_Settings& operator=(const Startup_Settings&)=delete;
};
Startup_Settings& Startup();
// Existing recovered callers sometimes access the low byte of a shared DWORD.
// Keep those aliasing semantics while moving the actual data out of the image.
template<class T,class U>T* Startup_Field(U* field) noexcept {
    if constexpr(!std::is_void_v<T>)static_assert(sizeof(T)<=sizeof(U));return reinterpret_cast<T*>(field);
}
}
