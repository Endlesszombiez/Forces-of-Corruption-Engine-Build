#include "debugger_state.hpp"
#include "target_wrapper.hpp"
#include "game_object_wrapper.hpp"
#include "type_wrapper.hpp"
#include "player_wrapper.hpp"
#include "diagnostics.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include <cstdlib>
#include <stdexcept>
namespace engine::lua {
namespace {Debug_State state;bool registered=false;}
Debug_State& Debugger_State(){if(!registered){if(std::atexit(Destroy_Debugger_State))throw std::runtime_error("Debugger exit registration failed");registered=true;}return state;}
void Destroy_Debug_Records() noexcept {
 for(auto* p=state.Records.First;p!=state.Records.Last;++p){game_stl::Tidy(&p->Second);game_stl::Tidy(&p->First);}game_stl::Free_Storage(&state.Records);
}
void Destroy_Debug_Frames() noexcept {
 for(auto* p=state.Frames.First;p!=state.Frames.Last;++p)if(*p)reinterpret_cast<void(*)(void*)>((*static_cast<void***>(*p))[1])(*p);game_stl::Free_Storage(&state.Frames);
}
void Destroy_Debugger_State() noexcept {Destroy_Debug_Records();Destroy_Debug_Frames();state.Paused=0;state.Mode=state.Frame=0;state.Selected=nullptr;state.Thread=-1;}
void Set_Debug_Mode_If_Paused(std::int32_t mode) noexcept {if(state.Paused){state.Mode=mode;state.Paused=0;}}
void Reset_Script_Subsystems(){
 leaf::Shutdown_Script_Globals_ZB();Destroy_Target_Wrapper_Cache();Destroy_Game_Object_Wrapper_Cache();Destroy_Type_Wrapper_Cache();Destroy_Player_Wrapper_Cache();
 auto& c=Callbacks();c.Message=nullptr;c.Error=nullptr;c.Warning=nullptr;c.Files=nullptr;c.Shutdown=nullptr;
 leaf::Reset_Lua_Debugger_RB();leaf::Ensure_Hash_397c8_QF();leaf::Ensure_Hash_397d8_QF();leaf::Ensure_Global_Hash_QE();leaf::Ensure_Hash_39830_QF();
}
}
