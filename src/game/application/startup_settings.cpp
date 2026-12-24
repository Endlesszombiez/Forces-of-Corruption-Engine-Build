#include "game/application/startup_settings.hpp"
#include <cstring>
namespace engine::application {
Startup_Settings::Startup_Settings(){
    game_stl::Construct_Empty(&Recording_Path);game_stl::Construct_Empty(&Launch_Save);game_stl::Construct_Empty(&Base_Path_Override);
    constexpr char initial[]=".\\Recordings\\";
    std::memcpy(Recording_Path.Buffer,initial,sizeof initial);Recording_Path.Size=sizeof initial-1;
}
Startup_Settings::~Startup_Settings(){game_stl::Tidy(&Base_Path_Override);game_stl::Tidy(&Launch_Save);game_stl::Tidy(&Recording_Path);}
Startup_Settings& Startup(){static Startup_Settings value;return value;}
}
