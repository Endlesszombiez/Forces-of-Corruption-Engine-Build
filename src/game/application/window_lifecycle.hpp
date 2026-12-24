#pragma once
#include "runtime.hpp"
namespace engine::application {
struct Window_Lifecycle_Operations {
    void (*Resize)();
    void (*Refresh_Cursor)();
    // Null retains the legacy system operation for existing adapters.
    void (*Release_Cursor_Clip)()=nullptr;
};
// Production ACV calls after IME consumption. Unhandled messages continue to
// ACV's input/tactical handlers before normal default processing.
bool Handle_Window_Lifecycle(Runtime&,HWND,UINT,WPARAM,LPARAM,const Window_Lifecycle_Operations&,LRESULT&);
// Original ACV WM_ACTIVATEAPP semantics;also reached through the normal lifecycle dispatcher.
void Process_Application_Activation(Runtime&,WPARAM);
LRESULT Default_Window_Message(HWND,UINT,WPARAM,LPARAM);
const Window_Lifecycle_Operations& Production_Window_Lifecycle();
void Set_Diagnostics_Activity(std::uint64_t);
}
