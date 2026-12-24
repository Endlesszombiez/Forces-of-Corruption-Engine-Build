#include "game/application/development_session.hpp"
#include "game/application/command_line.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_act/leaf_api_act.hpp"
#include "core/hook.hpp"
#include <cstring>
#include <stdexcept>
#include <string>
#include <string_view>
namespace engine::application {
std::uint8_t Parse_Command_Line(const char* input,Startup_Settings& state,const Command_Runtime& services){
    if(!input || !services.Apply)throw std::invalid_argument("Command line requires input and production services");
    const std::string command(input),extension=std::string(".")+state.Save_Extension;
    const auto save=command.find(extension);
    auto action=[&](Command_Action kind,const std::string& text,std::int32_t number=0){return services.Apply(kind,text.c_str(),number);};
    // Original strtok delimiters are space and double quote; quotes do not group.
    for(auto begin=command.find_first_not_of(" \"");begin!=std::string::npos;){
        auto end=command.find_first_of(" \"",begin);if(end==std::string::npos)end=command.size();
        const std::string original=command.substr(begin,end-begin);std::string token=original;foundation::Uppercase(token.data());
        const auto starts=[&](std::string_view prefix){return token.starts_with(prefix);};
        const auto number=[&](std::size_t offset){return foundation::Parse_Integer(original.c_str()+offset);};
        if(starts("DEVSESSION=")){} // Independent entry has validated this development option.
        else if(starts("LOCALPORT=")){state.Local_Port=static_cast<std::uint16_t>(number(10));state.Network_Port=state.Local_Port;}
        else if(starts("MONITOR="))action(Command_Action::Monitor,original,number(8));
        else if(starts("WINDOWED")){action(Command_Action::Windowed,original,1);state.Window_Mode_Override=1;}
        else if(starts("FULLSCREEN")){action(Command_Action::Windowed,original,0);state.Window_Mode_Override=1;}
        else if(starts("-MCE"))state.Media_Center=1;
        else if(starts("MODPATH=")){
            const auto path=original.substr(8);action(Command_Action::Priority_Root,path);
            action(Command_Action::Effect_Path,path+"DATA\\ART\\SHADERS\\");
            action(Command_Action::Effect_Path,path+"DATA\\ART\\SHADERS\\TERRAIN\\");
        }
        else if(starts("STEAMMOD="))action(Command_Action::Workshop,original.substr(9));
        else if(starts("FALLBACKPATH="))action(Command_Action::Fallback_Root,original.substr(13));
        else if(starts("LOGFILE="))action(Command_Action::Logfile,original.substr(8));
        else if(starts("RANDOMLOGFILE=")){action(Command_Action::Random_Logfile,original.substr(14));action(Command_Action::Random_History,original,1);}
        else if(starts("SYNCLOGFILTER=")){state.Sync_Filter=static_cast<std::uint32_t>(number(14));action(Command_Action::Random_History,original,1);}
        else if(starts("SCREENWIDTH="))action(Command_Action::Width,original,number(12));
        else if(starts("SCREENHEIGHT="))action(Command_Action::Height,original,number(13));
        else if(starts("BCAST2="))state.Broadcast2=static_cast<std::uint16_t>(number(7));
        else if(starts("BCAST3="))state.Broadcast3=static_cast<std::uint16_t>(number(7));
        else if(starts("BCAST4="))state.Broadcast4=static_cast<std::uint16_t>(number(7));
        else if(starts("PROFILE="))action(Command_Action::Profile,original,number(8));
        else if(starts("LOWRAM"))action(Command_Action::Low_Memory,original,1);
        else if(starts("FPSCAP="))state.FPS_Cap=number(7);
        else if(starts("MULTI"))state.Multiplayer=1;
        else if(starts("SAFEMODE"))action(Command_Action::Safe_Mode,original,1);
        else if(starts("LANGUAGE="))state.Language=action(Command_Action::Language,original.substr(9));
        else if(starts("DEEPSYNC"))state.Deep_Sync=1;
        else if(starts("MPRECORDFILE=")){
            leaf::Append_String_TY(&state.Recording_Path,original.c_str()+13,original.size()-13);state.Recording_Enabled=1;
        }
        else if(save==std::string::npos)action(Command_Action::Warning,"Warning: Unsupported command line argument: "+token+"\n");
        begin=command.find_first_not_of(" \"",end);
    }
    if(save!=std::string::npos){
        const std::string prefix=command.substr(0,save);const auto quote=prefix.rfind('"'),space=prefix.rfind(' ');
        // Preserve the recovered last-space inclusion. A bare save path had no
        // valid source pointer in the original; accept its whole prefix safely.
        const auto start=quote!=std::string::npos?quote+1:space!=std::string::npos?space:0;
        const std::string path=prefix.substr(start)+extension;
        leaf::Assign_String_TA(&state.Launch_Save,path.data(),path.size());
    }
    return 1;
}
}
namespace leaf {
std::uint8_t Parse_Command_Line_ACT(const char* input){return engine::application::Parse_Command_Line(input,engine::application::Startup(),engine::application::Command_Services());}
}
REIMPL_REPLACE(0x140067d70,leaf::Parse_Command_Line_ACT);
