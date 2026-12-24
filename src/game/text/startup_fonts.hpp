#pragma once
#include "game/statics/msvc_stl.hpp"
#include <string>
namespace engine::text {
struct Startup_Font_Configuration {
 std::string Object_Name;std::int32_t Size=7;
 std::string Win_Lose_Name="Arial Unicode MS",Battle_Pending_Name="Arial Unicode MS";
 std::int32_t Win_Lose_Size=36,Battle_Pending_Size=36;
};
// Per-GameConstants ownership; only an explicitly bound instance feeds startup.
void Construct_Startup_Font_Configuration(void* owner);
void Reset_Startup_Font_Configuration(void* owner);
void Destroy_Startup_Font_Configuration(void* owner) noexcept;
void Bind_Startup_Font_Configuration(void* owner);
const Startup_Font_Configuration& Startup_Font_Configuration_For(void* owner);
const Startup_Font_Configuration& Current_Startup_Font_Configuration();
// Native implementations of the startup/mode font XML properties also publish to the legacy
// object's corresponding fields for its remaining ordinary member-based consumers.
bool Apply_Startup_Font_Property(void* owner,const game_stl::String& key,const game_stl::String& value);
enum class Startup_Font_Kind {Menu,Object_Name,Status};
void* Startup_Font(Startup_Font_Kind) noexcept;
// Stage all three cache references and publish once; duplicate startup preserves
// live raw borrower pointers. New configuration takes effect after UI teardown.
bool Initialize_Startup_Fonts();
// All text/control borrowers must be destroyed first. Does not depend on UI_Ready.
void Shutdown_Startup_Fonts();
}
