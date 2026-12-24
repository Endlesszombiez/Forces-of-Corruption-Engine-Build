#include "game/saves/command_callbacks.hpp"
#include "game/leaf/leaf_abm/leaf_api_abm.hpp"
namespace engine::saves {
namespace {
constinit Save_Command_Callback save_handler=&leaf::Save_And_Show_Confirmation_ABM;
constinit Invasion_Save_Callback invasion_handler=&leaf::Capture_And_Auto_Save_ABM;
}
Save_Command_Callback& Save_Command_Handler() noexcept{return save_handler;}
Invasion_Save_Callback& Invasion_Save_Handler() noexcept{return invasion_handler;}
void Initialize_Command_Callbacks() noexcept{save_handler=&leaf::Save_And_Show_Confirmation_ABM;invasion_handler=&leaf::Capture_And_Auto_Save_ABM;}
}
