#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::config {
struct Multiplayer_Values {
    std::uint32_t Credits=0,Start_Tech=0,Max_Tech=0,Auto_Resolve=0;
    std::uint32_t Game_Timer=0,Win_Condition=0,Win_Integer=0;
    float Win_Float=0;
    std::uint8_t Heroes=1,Superweapons=1,Prebuilt_Base=1,Random_Events=1,Free_Units=1;
    std::uint8_t Padding25[3]{};
    std::uint32_t Land_Victory=17,Space_Victory=21;
};
static_assert(sizeof(Multiplayer_Values)==0x30 && offsetof(Multiplayer_Values,Win_Float)==0x1c);
static_assert(offsetof(Multiplayer_Values,Heroes)==0x20 && offsetof(Multiplayer_Values,Free_Units)==0x24 && offsetof(Multiplayer_Values,Land_Victory)==0x28);
struct Multiplayer_Configuration {Multiplayer_Values Values;bool Loaded=false;};
struct Multiplayer_Options {
    std::uint32_t Credits,Start_Tech,Max_Tech,Auto_Resolve,Game_Timer,Win_Condition,Win_Integer;
    float Win_Float;
    std::uint8_t Flags,Padding21[3];
};
static_assert(sizeof(Multiplayer_Options)==0x24 && offsetof(Multiplayer_Options,Flags)==0x20);
void Construct_Multiplayer_Configuration(void* owner);
void Reset_Multiplayer_Configuration(void* owner);
void Destroy_Multiplayer_Configuration(void* owner) noexcept;
void Bind_Multiplayer_Configuration(void* owner);
void Publish_Multiplayer_Configuration(void* owner);
const Multiplayer_Configuration& Multiplayer_Configuration_For(void* owner);
// Null before the explicit application binding or after that owner is destroyed.
const Multiplayer_Configuration* Current_Multiplayer_Configuration() noexcept;
enum class Multiplayer_Property {Unknown,Applied,Ignored,Invalid};
Multiplayer_Property Apply_Multiplayer_Property(void* owner,const game_stl::String& key,const game_stl::String& value);
void* Snapshot_Multiplayer_Options(void* out);
void Apply_Multiplayer_Overrides(void* out,std::int32_t mode,std::uint8_t preserve);
}
