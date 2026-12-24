#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/string_container_cleanup.hpp"
namespace engine::graphics {
inline constexpr char Weather_Filename[]="./Data/XML/WeatherScenarios.xml";
struct Weather_Phase {
 float Emitter_Intensity,Lightning_Intensity,Fog_Plane_Interpolation_Alpha;
 std::int32_t Weather;float Duration,Ease_Out_Duration;game_stl::String Name;
};
struct Weather_Scenario {game_stl::String Name,Emitter_Name;std::uint8_t Randomize,Padding[7];game_stl::Vector<Weather_Phase*> Phases;};
struct Weather_Node {foundation::StringTreeLinks Links;std::uint32_t Key,Padding;Weather_Scenario* Value;};
struct Weather_Tree {foundation::StringTreeLinks* Head;std::uint64_t Size;};
struct Weather_Database {std::uint8_t Loaded,Padding[7];std::uint64_t Timestamp;game_stl::String Filename;Weather_Tree Objects;};
static_assert(sizeof(Weather_Phase)==0x38 && offsetof(Weather_Phase,Name)==0x18);
static_assert(sizeof(Weather_Scenario)==0x60 && offsetof(Weather_Scenario,Phases)==0x48);
static_assert(sizeof(Weather_Node)==0x30 && offsetof(Weather_Node,Value)==0x28);
static_assert(sizeof(Weather_Database)==0x40 && offsetof(Weather_Database,Objects)==0x30);
void* Construct_Weather_Phase(void*,void*);
void Parse_Weather_Phase(void*,void*);
int Weather_Parse_Depth() noexcept;
void* Construct_Weather_Scenario(void*,void*);
void Clear_Weather(Weather_Database&) noexcept;
void Construct_Weather_Database(Weather_Database&);
void Destroy_Weather_Database(Weather_Database&) noexcept;
Weather_Database& Weather_Scenarios();
void Shutdown_Weather() noexcept;
Weather_Scenario* Find_Weather(Weather_Database&,const char*);
bool Load_Weather(Weather_Database&,const game_stl::String&,std::uint8_t update);
}
