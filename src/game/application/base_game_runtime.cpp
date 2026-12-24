#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/application/base_game.hpp"
#include "game/io/content_root.hpp"
#include "game/core/debug.hpp"
#include "game/profile/registry_profile.hpp"
#include "core/hook.hpp"
#include <windows.h>
namespace engine::application {
std::uint32_t Locate_Base_Game(const char* supplied_path,Base_Game_Notice notice) {
    struct Key {
        void* Value=nullptr;
        Key(){profile_registry::Open_Key(&Value,"Software\\LucasArts\\Star Wars Empire At War\\1.0",0,0,1);}
        ~Key(){profile_registry::Close_Key(&Value);}
    } key;
    static std::uint32_t revision=0;
    const auto result=engine::application::Discover_Base_Game(supplied_path,key.Value,revision);
    if(result==engine::application::Base_Game_Result::Found) {
        Debug_Printf("Setting FALLBACK_PATH to %s\n",engine_io::Base_Game_Path().c_str());
        return 1;
    }
    if(engine::development::Current().Enabled&&engine::development::Current().Background)std::fprintf(stderr,"Base-game asset discovery: %s\n",Base_Game_Error(result));
    else if(notice)notice(Base_Game_Error(result),"Forces of Corruption",MB_ICONHAND);
    else MessageBoxA(nullptr,Base_Game_Error(result),"Forces of Corruption",MB_ICONHAND);
    return 0;
}
}
namespace leaf {
std::uint32_t Locate_Base_Game_TJ(const char* supplied_path){return engine::application::Locate_Base_Game(supplied_path);}
REIMPL_REPLACE(0x14021dce0,leaf::Locate_Base_Game_TJ);
}
