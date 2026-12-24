#pragma once
#include "game/io/dynamic_vector.hpp"
#include "game/statics/msvc_stl.hpp"
namespace audio {
inline constexpr char Weather_Audio_Filename[]="./Data/XML/WeatherAudio.xml";
struct Weather_Loop {game_stl::String First;float Threshold;std::uint32_t Padding;game_stl::String Second;};
struct Weather_Intermittent {game_stl::String First,Second;float Values[3];std::uint32_t Padding;};
struct Weather_Ambient {game_stl::String First,Second;float Values[2];};
struct Weather_Audio_Record {std::uint32_t Kind,Padding;void* Resource;float Threshold,Minimum,Maximum;std::uint32_t Tail;};
struct Weather_Environment {void* Resource;float Minimum,Maximum;};
struct Weather_Audio_Manager {
 std::uint8_t Loaded,Padding01[3];std::uint32_t Pause_Count;std::uint64_t Timestamp;game_stl::String Filename;
 std::uint8_t Active,Padding31[3];std::int32_t Weather;std::uint32_t Countdown,Padding3c;
 void* Loop;void* Event;std::uint32_t Minimum,Maximum,Flags,Padding5c;
 DynamicVectorClass<Weather_Intermittent> Intermittent;DynamicVectorClass<Weather_Loop> Loops;DynamicVectorClass<Weather_Ambient> Ambient;
 DynamicVectorClass<Weather_Audio_Record> Loop_Groups[5],Intermittent_Groups[5];Weather_Environment Environments[8];
};
static_assert(sizeof(Weather_Loop)==0x48&&offsetof(Weather_Loop,Second)==0x28);
static_assert(sizeof(Weather_Intermittent)==0x50&&sizeof(Weather_Ambient)==0x48&&sizeof(Weather_Audio_Record)==0x20);
static_assert(sizeof(Weather_Audio_Manager)==0x218&&offsetof(Weather_Audio_Manager,Filename)==0x10);
static_assert(offsetof(Weather_Audio_Manager,Intermittent)==0x60&&offsetof(Weather_Audio_Manager,Loops)==0x78&&offsetof(Weather_Audio_Manager,Ambient)==0x90);
static_assert(offsetof(Weather_Audio_Manager,Loop_Groups)==0xa8&&offsetof(Weather_Audio_Manager,Intermittent_Groups)==0x120&&offsetof(Weather_Audio_Manager,Environments)==0x198);
// Synchronous allocation-handler exclusion, not cross-thread synchronization.
struct Weather_Audio_Operation {Weather_Audio_Operation();~Weather_Audio_Operation();Weather_Audio_Operation(const Weather_Audio_Operation&)=delete;};
Weather_Audio_Manager& Weather_Audio();
std::int32_t Initialize_Weather_Audio();
void Shutdown_Weather_Audio();
void Construct_Weather_Audio(Weather_Audio_Manager&);
void Clear_Weather_Audio(Weather_Audio_Manager&);
void Destroy_Weather_Audio(Weather_Audio_Manager&);
bool Load_Weather_Audio(Weather_Audio_Manager&,const game_stl::String&);
void Parse_Weather_Audio(Weather_Audio_Manager&,void*);
int Weather_Audio_Parse_Depth() noexcept;
// Types 23/24/26 use native property-table offsets and preserve token semantics.
bool Convert_Weather_Audio_Record(void* vector,std::uint32_t type,const game_stl::String&);
void Resize_Weather_Audio_Vector(void*,std::uint32_t type,std::uint32_t capacity,std::uint8_t activate,std::uint8_t preserve);
}
