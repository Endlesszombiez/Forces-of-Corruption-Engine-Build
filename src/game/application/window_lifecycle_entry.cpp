#include "window_lifecycle.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
namespace engine::application {
namespace {
void Resize(){leaf::Update_Client_Size_ZP();}
void Refresh(){leaf::Refresh_Cursor_PS(input::Get_Cursor_Manager());}
void Release_Clip(){ClipCursor(nullptr);}
}
const Window_Lifecycle_Operations& Production_Window_Lifecycle(){static const Window_Lifecycle_Operations operations{Resize,Refresh,Release_Clip};return operations;}
}
