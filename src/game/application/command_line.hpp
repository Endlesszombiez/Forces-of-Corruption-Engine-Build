#pragma once
#include "game/application/startup_settings.hpp"
namespace engine::application {
enum class Command_Action {Monitor,Windowed,Priority_Root,Effect_Path,Workshop,Fallback_Root,Logfile,Random_Logfile,Random_History,Width,Height,Profile,Low_Memory,Safe_Mode,Language,Warning};
struct Command_Runtime {std::int32_t(*Apply)(Command_Action,const char*,std::int32_t);};
const Command_Runtime& Command_Services();
std::uint8_t Parse_Command_Line(const char*,Startup_Settings&,const Command_Runtime&);
}
