#include "game/application/command_line.hpp"
#include "game/application/runtime.hpp"
#include "game/application/launch_display.hpp"
#include "game/render/window_platform.hpp"
#include "game/render/texture_policy.hpp"
#include "game/render/graphics_startup.hpp"
#include "game/render/effect_cache.hpp"
#include "game/audio/miles_drivers.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/io/file_class.hpp"
#include "game/io/logging.hpp"
#include "game/io/random_history.hpp"
#include "game/profile/registry_profile.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/leaf/leaf_act/leaf_api_act.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_api.hpp"
#include <cstring>
namespace engine::application {
namespace {
struct Text {game_stl::String Value;Text(const char* value){game_stl::Construct_Empty(&Value);leaf::Assign_String_TA(&Value,value,std::strlen(value));}~Text(){game_stl::Tidy(&Value);}};
std::int32_t Apply(Command_Action kind,const char* text,std::int32_t number){
    switch(kind){
    case Command_Action::Monitor:graphics::Monitor_Selection().Requested_Index=number;break;
    case Command_Action::Windowed:Current().Windowed=static_cast<std::uint8_t>(number);break;
    case Command_Action::Priority_Root:FileClass::Add_Priority_Data_Root(std::string(text));break;
    case Command_Action::Effect_Path:graphics::Add_Effect_Search_Path(text);break;
    case Command_Action::Workshop:{Text value(text);leaf::Add_Workshop_Shader_Paths_ACT(steam::Get_Lobby(),&value.Value);break;}
    case Command_Action::Fallback_Root:FileClass::Add_Fallback_Data_Root(std::string(text));break;
    case Command_Action::Logfile:logging::Set_Filename(text);break;
    case Command_Action::Random_Logfile:logging::Set_Random_History_Name(text);break;
    case Command_Action::Random_History:logging::Set_Random_History(static_cast<std::uint8_t>(number));break;
    case Command_Action::Width:Launch_Display().Set_Width(number);break;
    case Command_Action::Height:Launch_Display().Set_Height(number);break;
    case Command_Action::Profile:profile_registry::Set_Profile_Index_Override(number);break;
    case Command_Action::Low_Memory:graphics::Set_Low_Memory_Mode(1);break;
    case Command_Action::Safe_Mode:graphics::Set_Forced_Graphics_Fallback(1);audio::Request_Provider_Reset(1);*input::Force_Software_Cursor_Field()=1;break;
    case Command_Action::Language:return leaf::Find_Name_Index_CaseInsensitive(text);
    case Command_Action::Warning:leaf::Log_Warn_Message_Popup("%s",reinterpret_cast<std::uint64_t>(text),0);break;
    }
    return 0;
}
}
const Command_Runtime& Command_Services(){static const Command_Runtime services{Apply};return services;}
}
