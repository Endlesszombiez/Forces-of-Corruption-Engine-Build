#include "ingame_options_state.hpp"
#include "gui_manager_runtime.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "core/hook.hpp"
namespace engine::ui {
void Close_Auto_Resolve_Result(){auto& state=Auto_Resolve_Result();if(!state.Active)return;leaf::Disable_Entry_By_Id_BP(Primary_GUI_Field<void,0>(),state.Dialog,true);state.Dialog=-1;state.Active=false;}
}
REIMPL_REPLACE(0x140086370,engine::ui::Close_Auto_Resolve_Result);
