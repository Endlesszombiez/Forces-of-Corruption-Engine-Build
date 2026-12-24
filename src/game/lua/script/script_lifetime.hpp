#pragma once
#include <cstdint>
namespace game_stl {struct String;}
namespace lua50 {struct lua_State;}
namespace engine::lua {
// Holds caller-owned construction storage alive while Lua owns/releases userdata.
// Removing this temporary reference never dispatches deletion at zero.
class Script_Initialization_Hold {
 void* Script;
public:
 explicit Script_Initialization_Hold(void*) noexcept;
 ~Script_Initialization_Hold();
 Script_Initialization_Hold(const Script_Initialization_Hold&)=delete;
 Script_Initialization_Hold& operator=(const Script_Initialization_Hold&)=delete;
};
struct Script_Registration_Snapshot {bool Existed;std::uint64_t Value;};
Script_Registration_Snapshot Capture_Script_Registration(void*) noexcept;
Script_Registration_Snapshot Capture_Script_Registration_For_ID(std::uint32_t) noexcept;
void Rollback_Script_State(void*,Script_Registration_Snapshot) noexcept;
void Destroy_Partial_Script(void*,Script_Registration_Snapshot) noexcept;
[[noreturn]] void Throw_Script_Initialization_Error(lua50::lua_State*,int);
void* New_Script();
void Assign_Module_Stem(game_stl::String*,const game_stl::String*);
const void* Script_Type() noexcept;
void Install_Script_Tables(void*) noexcept;
using Adjusted_Member_Call=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
void Bind_Adjusted_Script_Member(void*,const char*,Adjusted_Member_Call,std::uint8_t);
void Bind_Script_Debug_Query(void*);
std::uint32_t& Next_Script_ID() noexcept;
std::uint8_t& Script_Debug_Enabled() noexcept;
void*& Script_Debug_Observer() noexcept;
void Release_Script_Debug_Observer();
void Tidy_Script_Records(void*);
void* Delete_Script(void*,std::uint32_t);
}
