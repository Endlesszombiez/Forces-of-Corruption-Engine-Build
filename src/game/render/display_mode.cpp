#include "game/application/development_session.hpp"
#include "display_mode.hpp"
#include "frame_lifecycle.hpp"
#include "window_state.hpp"
#include "window_platform.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include <d3d9.h>
namespace engine::graphics {
Display_Mode_Result Change_Display_Mode(std::int32_t width,std::int32_t height,
 std::int32_t refresh,Display_Reset reset) {
 if(!reset || !frames::Before_Display_Change())return {D3DERR_INVALIDCALL,FALSE};
 const auto previous=*Fullscreen_Field<std::int32_t,8>();
 *Fullscreen_Field<std::int32_t>()=width;*Fullscreen_Field<std::int32_t,4>()=height;
 *Fullscreen_Field<std::int32_t,8>()=refresh==-1?previous:refresh;
 Switch_Window_Style_And_Menu();
 leaf::Set_Presentation_Parameters_KO(nullptr,nullptr);
 const auto status=reset();
 // The original still enumerates/positions after Reset failure; retain that order.
 Refresh_Monitor_Bounds();const auto bounds=Window_Platform().Monitor_Bounds;
 const auto positioned=SetWindowPos(*Window_Main_Field<HWND>(),HWND_TOPMOST,
  bounds.left,bounds.top,bounds.right-bounds.left,bounds.bottom-bounds.top,engine::development::Window_Position_Flags(SWP_SHOWWINDOW));
 return {status,positioned};
}
}
