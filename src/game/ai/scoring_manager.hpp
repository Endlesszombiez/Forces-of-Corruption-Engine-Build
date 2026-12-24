#pragma once
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
namespace lua50 {struct lua_State;}
namespace engine::ai {
struct Scoring_Manager{void* Table;MultiLinkedListNode* Chain;void* Script;std::uint8_t Loaded,SuppressReset;std::uint8_t Padding[6];};
static_assert(sizeof(Scoring_Manager)==0x20 && offsetof(Scoring_Manager,Script)==0x10);
void* Construct_Scoring_Manager(void*);
void* Delete_Scoring_Manager(void*,std::uint32_t);
void* Get_Scoring_Manager();
std::uint32_t Scoring_Checksum(void*,std::uint32_t seed); // 0x140485700
void* Peek_Scoring_Manager() noexcept;
void Destroy_Scoring_Manager();
void* Scoring_Holder() noexcept;
void* Restore_Scoring_Holder() noexcept;
bool Attach_Scoring_Script(void*,const char*,std::uint8_t fresh,std::uint8_t discard);
std::uint8_t Initialize_Scoring_Script(void*);
bool Reset_Scoring_Script(void*);
void Reload_Scoring_Script(void*,void* names);
void Drop_Scoring_Script(void*);
bool Scoring_Retiring(void*) noexcept;
lua50::lua_State* Scoring_Script_State(void*) noexcept;
// Script-replacing operations must not retain a protected frame on the old VM.
std::uint32_t Run_Scoring_Operation(void*,std::uint32_t(*)(void*),void*,bool protect_initial_state=true);
}
