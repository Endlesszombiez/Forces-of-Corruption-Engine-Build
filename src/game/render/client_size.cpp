#include "client_size.hpp"
#include "window_state.hpp"
#include "window_collection.hpp"
#include "window_activity.hpp"
#include "device_state.hpp"
#include <windows.h>
namespace engine::graphics {
namespace {
Window_Rect Copy(const RECT& r) {return {r.left,r.top,r.right,r.bottom};}
bool Same_Size(const Window_Rect& a,const Window_Rect& b) {
    return std::int64_t(a.Right)-a.Left==std::int64_t(b.Right)-b.Left &&
           std::int64_t(a.Bottom)-a.Top==std::int64_t(b.Bottom)-b.Top;
}
struct Timer_Lease {
    Timer_Lease(){Enter_Display_Timer();}
    ~Timer_Lease(){Leave_Display_Timer();}
};
}
std::int32_t Update_Client_Size(Resize_Device_Reset reset) {
    auto* selected=*Current_Window_Field<Window_Record*>();
    if(!selected || *Display_Field<std::uint8_t,0x95>()) return 0;
    auto* main=Window_Main_Field<Window_Record>();
    RECT mainOuter{},mainClient{},selectedOuter{},selectedClient{};
    // Query into temporaries: a destroyed secondary HWND must not partially
    // overwrite main geometry or drive a reset with stale client dimensions.
    if(!GetWindowRect(reinterpret_cast<HWND>(main->Window),&mainOuter) ||
       !GetClientRect(reinterpret_cast<HWND>(main->Window),&mainClient) ||
       !GetWindowRect(reinterpret_cast<HWND>(selected->Window),&selectedOuter) ||
       !GetClientRect(reinterpret_cast<HWND>(selected->Window),&selectedClient)) {
        const auto error=GetLastError();
        return static_cast<std::int32_t>(HRESULT_FROM_WIN32(error?error:ERROR_INVALID_WINDOW_HANDLE));
    }
    const auto oldMain=main->Client,oldSelected=selected->Client;
    main->Outer=Copy(mainOuter);main->Client=Copy(mainClient);
    selected->Outer=Copy(selectedOuter);selected->Client=Copy(selectedClient);
    if(Same_Size(oldMain,main->Client) && Same_Size(oldSelected,selected->Client)) return 0;
    Timer_Lease timer;
    *Presentation_Field<LONG,0>()=mainClient.right-mainClient.left;
    *Presentation_Field<LONG,4>()=mainClient.bottom-mainClient.top;
    if(!*Device_Field<void*>()) return 0;
    return reset?reset():static_cast<std::int32_t>(E_INVALIDARG);
}
}
