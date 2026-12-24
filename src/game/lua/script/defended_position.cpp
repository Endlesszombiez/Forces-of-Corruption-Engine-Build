#include "game/lua/script/game_commands.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/lua/cleanup.hpp"
#include "game/config/perception.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_rt/leaf_api_rt.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "core/hook.hpp"
namespace {
template<class Fn>Fn Slot(void* p,unsigned slot){return (*reinterpret_cast<Fn**>(p))[slot];}
}
void* engine::lua::Query_Most_Defended(void*,void* script,void* input){
 auto* mode=*modes::Manager_Field<void*,0x38>();int kind=*modes::Manager_Field<int,0x1c>();
 if(mode)kind=Slot<int(*)(void*)>(mode,28)(mode);
 if(!kind){leaf::Script_Error_VR(script,"Get_Most_Defended_Position -- this script function may only be used in tactical modes.");return nullptr;}
 auto* args=static_cast<luascript::LuaTable*>(input);const auto count=luascript::Param_Count(args);
 if(count!=2){leaf::Script_Error_VR(script,"Get_Most_Defended_Position -- invalid number of parameters.  Expected 2, got %d.",count);return nullptr;}
 struct References {luascript::LuaVar* Target;luascript::LuaVar* Player;} held{};
 return With_Cleanup(&held,+[](void* raw) noexcept {auto* r=static_cast<References*>(raw);if(r->Player)r->Player->Release();if(r->Target)r->Target->Release();},[&]()->void* {
 void* hint=nullptr;auto* value=luascript::Param(args,0);
 if(value && luascript::Is_Kind_Of(value,0x140a44280)){value->AddRef();held.Target=value;auto* target=static_cast<luascript::AITargetLocationWrapper*>(value)->Target;if(target)hint=Slot<void*(*)(void*)>(target,8)(target);}
 value=luascript::Param(args,1);
 if(!value || !luascript::Is_Kind_Of(value,0x140a44260)){leaf::Script_Error_VR(script,"Get_Most_Defended_Position -- invalid type for parameter 2.  Expected player.");return nullptr;}
 value->AddRef();held.Player=value;float position[3];
 if(!hint){
  if(!leaf::Resolve_Wrapper_Position_PU(luascript::Param(args,0),position,nullptr)){leaf::Script_Error_VR(script,"Get_Most_Defended_Position -- invalid type for parameter 1.  Expected object that can define a position.");return nullptr;}
  if(kind==1){mode=*modes::Manager_Field<void*,0x38>();hint=Slot<void*(*)(void*,const float*)>(mode,48)(mode,position);if(!hint){leaf::Lua_Warning_WA(script,"Get_Most_Defended_Position -- cannot translate target to hint zone; map may not be zoned.");return nullptr;}}
 }
 auto* grid=modes::Tactical_Perception_Grid();if(!grid)return nullptr;
 float result[3];auto* player=static_cast<luascript::PlayerWrapper*>(held.Player)->Player;float* selected;
 if(kind==1)selected=leaf::Best_List_Threat_Cell_RT(grid,result,static_cast<char*>(hint)+0x90,~std::uint64_t{},player);
 else {
  // Original skips writing position when a target supplies a hint, then reads
  // unwritten stack bytes. Keep that undefined path explicit, without a position.
  if(hint){leaf::Script_Error_VR(script,"Get_Most_Defended_Position -- target hint has no defined position in this tactical mode.");return nullptr;}
  const float size=config::Evaluator_Region_Size(2);float rectangle[]{position[0]-size/2.0f,position[1]-size/2.0f,size,size};selected=leaf::Best_Rectangle_Threat_Cell_RT(grid,result,rectangle,~std::uint64_t{},player);
 }
 return luascript::Return_Variable(nullptr,static_cast<luascript::LuaVar*>(leaf::Create_Record820_From_Triple_Entry(selected)));
 });
}
REIMPL_REPLACE(0x14069f3a0,engine::lua::Query_Most_Defended);
