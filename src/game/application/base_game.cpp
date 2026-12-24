#include "game/application/base_game.hpp"
#include "game/io/content_root.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/profile/registry_profile.hpp"
#include <windows.h>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>
namespace engine::application {
namespace {
bool Readable(const std::string& path) {
    const std::unique_ptr<FILE, decltype(&std::fclose)> file(std::fopen(path.c_str(), "r"), &std::fclose);
    return file != nullptr;
}
std::string Executable_Path(void* key) {
    DWORD bytes=0,type=0;
    if(RegQueryValueExA(static_cast<HKEY>(key),"ExePath",nullptr,&type,nullptr,&bytes)!=ERROR_SUCCESS ||
       (type!=REG_SZ && type!=REG_EXPAND_SZ) || !bytes)return {};
    // Registry values need not include a NUL. The owned spare byte terminates
    // such values; never interpret an unterminated fixed stack buffer.
    std::vector<char> text(static_cast<std::size_t>(bytes)+1,0);
    if(RegQueryValueExA(static_cast<HKEY>(key),"ExePath",nullptr,&type,
       reinterpret_cast<BYTE*>(text.data()),&bytes)!=ERROR_SUCCESS ||
       (type!=REG_SZ && type!=REG_EXPAND_SZ))return {};
    return text.data();
}
Base_Game_Result Publish(const std::string& path) {
    leaf::Assign_String_TA(&engine_io::Base_Game_Path(),path.data(),path.size());
    return Base_Game_Result::Found;
}
}
Base_Game_Result Discover_Base_Game(const char* supplied,void* key,std::uint32_t& revision) {
    if(key)revision=profile_registry::Read_Dword(&key,"Revision",0);
    if(supplied && Readable(std::string(supplied)+"StarWars.exe"))return Publish(supplied);
    if(Readable("../GameData/Data/megafiles.xml"))return Publish("..\\GameData\\");
    if(Readable("../../EAW/Run/LaunchSWEAW.bat"))return Publish("..\\..\\EAW\\Run\\");
    if(Readable("../GameData/sweaw.exe"))return Publish("..\\GameData\\");
    if(key) {
        auto executable=Executable_Path(key);
        if(!executable.empty() && Readable(executable)) {
            if(revision<10105)return Base_Game_Result::Revision_Too_Old;
            const auto slash=executable.rfind('\\');
            if(slash!=std::string::npos)executable.resize(slash+1);
            return Publish(executable);
        }
    }
    return Base_Game_Result::Missing;
}
const char* Base_Game_Error(Base_Game_Result result) noexcept {
    switch(result) {
    case Base_Game_Result::Revision_Too_Old:return "Forces of Corruption requires Empire At War v1.05 in order to run.\nPlease check www.LucasArts.com for game updates.";
    case Base_Game_Result::Missing:return "Unable to locate the installation path of Star Wars: Empire At War. Cannot launch the Force of Corruption Expansion!";
    default:return nullptr;
    }
}
}
