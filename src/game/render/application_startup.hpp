#pragma once
#include "display_enumeration.hpp"
#include <windows.h>
namespace engine::graphics {
// Enumerates/selects a display and initializes the application/window state.
// Device creation and its shared quality policy are a subsequent engine stage.
struct Application_Startup_Result {HRESULT Status;bool Report_Error;};
Application_Startup_Result Initialize_Render_Application(HWND window,HWND focus,Accept_Display configuration,
    std::uint8_t reference,std::uint8_t fullscreen,std::uint32_t width,
    std::uint32_t height,std::uint32_t refresh,HMONITOR monitor);
}
