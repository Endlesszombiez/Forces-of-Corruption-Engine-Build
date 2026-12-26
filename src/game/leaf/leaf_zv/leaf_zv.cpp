#include "game/ai/task_force.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/leaf/leaf_acs/leaf_api_acs.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/core/folded_stubs.hpp"
#include "game/lua/script/binding_names.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include <cmath>
#include "game/statics/tiny_templates.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/render/weather_system.hpp"
#include "game/lua/script/callback_names.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/gameobject/registry_resources.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/modes/perception_grid_lists.hpp"
#include "game/statics/static_templates.hpp"
#include "game/lua/script/budget_wrapper.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/render/window_collection.hpp"
#include "game/render/render_diagnostics.hpp"
#include "game/render/window_state.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/render/device_state.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
// Original names unknown; group ZV. Layouts follow the cited original routines.
#include "core/hook.hpp"
#include "leaf_api_zv.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_oo/leaf_api_oo.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include <bit>
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot_ZV(void* object, std::size_t slot) { return (*static_cast<F**>(object))[slot]; }
struct Position_ZV { float X,Y,Z; };
static_assert(sizeof(Position_ZV)==12);
// DestinationClass, writes at 1405ea9f2..1405eaa41, consumed by 1404f8200.
struct Order_ZV {
 Position_ZV Position,Facing,Offset; std::int32_t Kind; void* Target;
 std::uint64_t Auxiliary; std::uint32_t Value; Position_ZV Direction;
 std::uint32_t Flags,Unknown4c,Unknown50; float Weight; std::uint32_t Unknown58;
 std::uint8_t Options[8]; std::uint32_t Padding;
};
FIELD(Order_ZV,Position,0); FIELD(Order_ZV,Facing,0xc); FIELD(Order_ZV,Offset,0x18);
FIELD(Order_ZV,Kind,0x24); FIELD(Order_ZV,Target,0x28); FIELD(Order_ZV,Auxiliary,0x30);
FIELD(Order_ZV,Value,0x38); FIELD(Order_ZV,Direction,0x3c); FIELD(Order_ZV,Flags,0x48);
FIELD(Order_ZV,Unknown4c,0x4c); FIELD(Order_ZV,Unknown50,0x50); FIELD(Order_ZV,Weight,0x54);
FIELD(Order_ZV,Unknown58,0x58); FIELD(Order_ZV,Options,0x5c); static_assert(sizeof(Order_ZV)==0x68);
Order_ZV Default_Order_ZV() {
 Order_ZV order{}; const auto sentinel=std::uint32_t{0x5d5e0b6b};
 std::memcpy(&order.Offset.X,&sentinel,4); std::memcpy(&order.Offset.Y,&sentinel,4);
 std::memcpy(&order.Offset.Z,&sentinel,4); order.Unknown4c=0x3f;
 std::memcpy(&order.Weight,&sentinel,4); order.Options[0]=1; order.Options[3]=1;
 return order;
}
// Movement command owner; 1405ea932, 1405ea94a, 1405ea96f.
struct Move_Command_ZV {
 std::uint8_t Pad00[0xa0]; GameObjectClass* Object; std::uint8_t PadA8[0x24];
 float Speed; std::int32_t State; std::uint32_t StateValue; float StateFloat;
 std::uint8_t PadDC[9]; std::uint8_t RestoreState;
};
FIELD(Move_Command_ZV,Object,0xa0); FIELD(Move_Command_ZV,Speed,0xcc);
FIELD(Move_Command_ZV,State,0xd0); FIELD(Move_Command_ZV,StateValue,0xd4);
FIELD(Move_Command_ZV,StateFloat,0xd8); FIELD(Move_Command_ZV,RestoreState,0xe5);
struct Locomotor_Flag_ZV { std::uint8_t Pad[0x29c]; std::uint8_t HasSpeed; };
FIELD(Locomotor_Flag_ZV,HasSpeed,0x29c);
struct Object_Locomotor_ZV { std::uint8_t Pad[0xa8]; Locomotor_Flag_ZV* Locomotor; };
FIELD(Object_Locomotor_ZV,Locomotor,0xa8);
struct Wrapper_ZV { std::uint8_t Pad[0x60]; void* Object; }; FIELD(Wrapper_ZV,Object,0x60);
struct Blocking_ZV { std::uint8_t Pad[0x40]; std::uint8_t Done,NeedsUpdate; std::uint8_t Pad42[6]; void* Wrapper; };
FIELD(Blocking_ZV,Done,0x40); FIELD(Blocking_ZV,NeedsUpdate,0x41); FIELD(Blocking_ZV,Wrapper,0x48);
struct Formation_ZV { std::uint8_t Pad[0x10]; game_stl::Vector<void*> Formations,Objects; };
FIELD(Formation_ZV,Formations,0x10); FIELD(Formation_ZV,Objects,0x28);
struct Signal_Object_ZV { std::uint8_t Pad[0x38]; std::uint8_t Signal; }; FIELD(Signal_Object_ZV,Signal,0x38);
void* Signal_Dispatcher_ZV() {
 void* instance=engine::signals::Get_Dispatcher();
 return instance;
}
// Spawn owner / data pack: fields from 14071d01b..14071d1b6.
struct Spawn_Data_ZV { std::uint8_t Pad[0x39c]; std::int32_t SpawnedId,Countdown; Position_ZV Position; };
FIELD(Spawn_Data_ZV,SpawnedId,0x39c); FIELD(Spawn_Data_ZV,Countdown,0x3a0); FIELD(Spawn_Data_ZV,Position,0x3a4);
struct Spawn_Object_ZV { std::uint8_t Pad[0x58]; std::int32_t Owner; std::uint8_t Pad5c[0xa4]; Spawn_Data_ZV* Data; };
FIELD(Spawn_Object_ZV,Owner,0x58); FIELD(Spawn_Object_ZV,Data,0x100);
struct Spawn_Type_ZV { std::uint8_t Pad[0x1688]; std::int32_t Movement; }; FIELD(Spawn_Type_ZV,Movement,0x1688);
struct Spawn_Result_ZV { std::uint8_t Pad[0x50]; std::int32_t Id; std::uint8_t Pad54[0x24]; Position_ZV Position;
 std::uint8_t Pad84[0x214]; Spawn_Type_ZV* Type; };
FIELD(Spawn_Result_ZV,Id,0x50); FIELD(Spawn_Result_ZV,Position,0x78); FIELD(Spawn_Result_ZV,Type,0x298);
struct Spawn_Behavior_ZV { std::uint8_t Pad[0x188]; void* Type; std::uint8_t Pad190[8]; void* Effect; };
FIELD(Spawn_Behavior_ZV,Type,0x188); FIELD(Spawn_Behavior_ZV,Effect,0x198);
// Spatial state constructor writes through +0xa8; original local is 0xb0 bytes.
struct Spatial_State_ZV { std::uint8_t Pad[0x20]; std::int32_t Kind; Position_ZV Position;
 std::uint8_t Pad30[0x18]; float Radius; std::uint8_t Pad4c[0x12]; std::uint8_t Flag5e,Flag5f;
 std::uint8_t Pad60[0x48]; std::int32_t Movement; std::uint8_t PadAc[4]; };
FIELD(Spatial_State_ZV,Kind,0x20); FIELD(Spatial_State_ZV,Position,0x24); FIELD(Spatial_State_ZV,Radius,0x48);
FIELD(Spatial_State_ZV,Flag5e,0x5e); FIELD(Spatial_State_ZV,Flag5f,0x5f); FIELD(Spatial_State_ZV,Movement,0xa8);
static_assert(sizeof(Spatial_State_ZV)==0xb0);
struct Mode_Registry_ZV { void** VTable; std::uint8_t Pad08[0x10]; void* Registry; };
FIELD(Mode_Registry_ZV,Registry,0x18);
}
namespace leaf {
bool Reset_Device_Succeeded_ZV() { return Reset_Device_With_Timer_ZP()>=0; }
REIMPL_REPLACE(0x14013eec0,leaf::Reset_Device_Succeeded_ZV);
bool Issue_Move_Command_ZV(void* self,const float* position) {
 auto* command=static_cast<Move_Command_ZV*>(self);
 void* movement=reinterpret_cast<void*>(Forward_Manager_Target_To_Tail(command->Object));
 if(!movement) return false;
 if(command->RestoreState==1) {
  if(Owner_Flag_Or_Zero(command->Object)==1) gameobject::Reset_Locomotor_State(command->Object);
  gameobject::Set_Locomotor_State(command->Object,command->State,command->StateValue,command->StateFloat);
 }
 if(command->Speed>0.0f) {
  auto* view=reinterpret_cast<Object_Locomotor_ZV*>(command->Object);
  if(view->Locomotor && view->Locomotor->HasSpeed==1) gameobject::Reset_Locomotor_29C_2A0(command->Object);
  gameobject::Set_Locomotor_Value_2A0(command->Object,command->Speed);
 }
 Order_ZV order=Default_Order_ZV(); std::memcpy(&order.Position,position,12); order.Kind=1;
 Set_Movement_Destination_ZL(movement,&order); Lock_Current_Orders_ZH(command->Object,1); return true;
}
REIMPL_REPLACE(0x1405ea910,leaf::Issue_Move_Command_ZV);
std::uint32_t Stop_Wrapped_Object_ZV(void* self,void* script) {
 auto* wrapper=static_cast<Wrapper_ZV*>(self); if(!wrapper->Object) return 0;
 auto* blocks=reinterpret_cast<std::uint8_t* const*>(__readgsqword(0x58));
 const auto index=*reimpl::at<std::uint32_t>(0x140b3b9a0);
 struct Epoch_ZV { std::uint8_t Pad[0xd4]; std::int32_t Value; };
 FIELD(Epoch_ZV,Value,0xd4);
 auto* guard=reimpl::at<std::int32_t>(0x140b393c8);
 if(*guard>reinterpret_cast<Epoch_ZV*>(blocks[index])->Value) {
  reimpl::call<void>(0x14076a054,guard);
  if(*guard==-1) { reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(0x1407f5360)); reimpl::call<void>(0x140769ff4,guard); }
 }
 auto* objects=reimpl::at<game_stl::Vector<void*>>(0x140b393b0);
 if(objects->Last!=objects->First) objects->Last=objects->First;
 auto value=reinterpret_cast<std::uint64_t>(wrapper->Object);
 if(objects->Last==objects->End) Insert_Qword_Vector_TB(objects,objects->Last,&value);
 else { *objects->Last=wrapper->Object; ++objects->Last; }
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 1405813ab/1405813bc: RCX receiver; RAX pointer result, slot 69.
 if(mode && Slot_ZV<void*(*)(void*)>(mode,69)(mode)) {
  void* system=Slot_ZV<void*(*)(void*)>(mode,69)(mode);
  Cancel_Movement_For_Objects_ZL(system,objects); return 0;
 }
 Script_Error_VR(script,reimpl::at<char>(0x1408a0c60)); return 0;
}
REIMPL_REPLACE(0x140581300,leaf::Stop_Wrapped_Object_ZV);
void* Blocking_Is_Finished_ZV(void* self) {
 auto* result=static_cast<luascript::LuaBool*>(game_stl::Game_New(0x18)); if(!result) return nullptr;
 auto* block=static_cast<Blocking_ZV*>(self);
 if(block->NeedsUpdate) Resolve_Movement_Hop_ZR(self);
 bool finished=true;
 if(!block->Done && ::engine::lua::Wrapped_Object_Value<std::uintptr_t>(block->Wrapper)) finished=false;
 result->RefCount=0; engine::lua::Initialize_Bool_Header(result); result->Value=finished;
 auto* table=luascript::Alloc_Lua_Table();
 // LuaValue<bool,5> slots 0/1: AddRef/Release, as shared LuaVar helpers.
 luascript::Push(table,result); return table;
}
REIMPL_REPLACE(0x1406af410,leaf::Blocking_Is_Finished_ZV);
void Clear_Formation_Orders_ZV(void* self) {
 auto* state=static_cast<Formation_ZV*>(self);
 for(std::uint32_t i=0;i<state->Formations.size();++i) {
  Reset_Formation_TY(state->Formations.First[i]); void* object=state->Formations.First[i];
  // signature from call site 1404f6cbe: RCX object, EDX deleting flag; slot 0.
  if(object) Slot_ZV<void*(*)(void*,std::uint32_t)>(object,0)(object,1);
 }
 for(std::uint32_t i=0;i<state->Objects.size();++i) {
  auto* object=static_cast<Signal_Object_ZV*>(state->Objects.First[i]);
  void* signal=object ? &object->Signal : nullptr;
  Find_Dword_Key_Or_Return_Self_JZ(Signal_Dispatcher_ZV(),signal,self,0x10);
 }
 state->Formations.Last=state->Formations.First; state->Objects.Last=state->Objects.First;
 Order_ZV order=Default_Order_ZV(); Set_Movement_Destination_ZL(self,&order);
}
REIMPL_REPLACE(0x1404f6c60,leaf::Clear_Formation_Orders_ZV);
void Spawn_When_Countdown_Ends_ZV(void* self,void* object) {
 if(!object) return; auto* source=static_cast<Spawn_Object_ZV*>(object); auto* data=source->Data;
 if(!data || data->Countdown<=0) return;
 --data->Countdown; if(data->Countdown!=0) return;
 auto* behavior=static_cast<Spawn_Behavior_ZV*>(self); Position_ZV facing{};
 auto* mode=*engine::modes::Manager_Field<Mode_Registry_ZV*,0x38>();
 auto* spawned=static_cast<Spawn_Result_ZV*>(Create_Object_ZI(mode->Registry,behavior->Type,source->Owner,&data->Position,&facing,1,0));
 if(!spawned) return;
 Position_ZV position=spawned->Position; mode=*engine::modes::Manager_Field<Mode_Registry_ZV*,0x38>();
 // signature from call site 14071d0ca: RCX mode, EAX mode id, slot 28.
 auto id=mode ? Slot_ZV<std::int32_t(*)(void*)>(mode,28)(mode) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
 if(id==1) {
  Spatial_State_ZV state; Construct_Spatial_State_KL(&state,spawned);
  state.Kind=1; state.Position=spawned->Position;
  void* token=Get_Singleton_Token_TY();
  state.Radius=reimpl::original<float(*)(void*,void*)>(0x140440f30)(token,spawned);
  state.Flag5e=0; state.Movement=spawned->Type->Movement; state.Flag5f=1;
  Reset_Movement_Previews_UT(&state); token=Get_Singleton_Token_TY();
  Find_Ring_Position_NR(token,&state,&position.X); Destroy_Path_Storage_UP(&state);
 }
 Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(spawned),&position.X,0);
 Apply_Light_Configuration_CA(self,spawned);
 reimpl::original<bool(*)(void*,void*,void*)>(0x14048e810)(self,spawned,behavior->Effect);
 data->SpawnedId=spawned->Id;
}
REIMPL_REPLACE(0x14071cff0,leaf::Spawn_When_Countdown_Ends_ZV);
}

namespace {
// D3D renderer secondary device and frame-state cache; 140178250.
struct Renderer_ZV { void** VTable; std::uint8_t Pad08[0x28]; void* Device; };
FIELD(Renderer_ZV,Device,0x30);
struct Frame_Cache_ZV {
 std::uint64_t First[3]; std::uint8_t Gap18[4]; std::uint32_t Value1c;
 std::uint64_t Vectors[16],Tail[8]; std::uint8_t Stage0[0x3fc]; std::uint32_t StageCount;
 std::uint8_t Stage1[0x400],Stage2[0x400],Zeros[0xff0]; std::uint32_t Counts[14];
};
FIELD(Frame_Cache_ZV,First,0); FIELD(Frame_Cache_ZV,Value1c,0x1c); FIELD(Frame_Cache_ZV,Vectors,0x20);
FIELD(Frame_Cache_ZV,Tail,0xa0); FIELD(Frame_Cache_ZV,Stage0,0xe0); FIELD(Frame_Cache_ZV,StageCount,0x4dc);
FIELD(Frame_Cache_ZV,Stage1,0x4e0); FIELD(Frame_Cache_ZV,Stage2,0x8e0);
FIELD(Frame_Cache_ZV,Zeros,0xce0); FIELD(Frame_Cache_ZV,Counts,0x1cd0);
// Player faction member, story parameter strings and reference list layouts.
struct Player_View_ZV { std::uint8_t Pad[0x68]; void* Faction; }; FIELD(Player_View_ZV,Faction,0x68);
struct Removal_Owner_ZV { std::uint8_t Pad[0xc8]; void** Objects; std::int32_t Count; std::uint32_t Capacity; };
FIELD(Removal_Owner_ZV,Objects,0xc8); FIELD(Removal_Owner_ZV,Count,0xd0); FIELD(Removal_Owner_ZV,Capacity,0xd4);
struct Object_Owner_ZV { std::uint8_t Pad[0x58]; std::int32_t Owner; }; FIELD(Object_Owner_ZV,Owner,0x58);
struct Story_Media_ZV { std::uint8_t Pad[0x50]; game_stl::String Parameter0,Parameter1;
 std::uint8_t Pad90[0xa0]; game_stl::String Speech,Movie,Loop; };
FIELD(Story_Media_ZV,Parameter0,0x50); FIELD(Story_Media_ZV,Parameter1,0x70);
FIELD(Story_Media_ZV,Speech,0x130); FIELD(Story_Media_ZV,Movie,0x150); FIELD(Story_Media_ZV,Loop,0x170);
struct Evac_Command_ZV { std::uint8_t Pad[0x28]; void* Object; }; FIELD(Evac_Command_ZV,Object,0x28);
struct Evac_Counter_ZV { std::uint8_t Pad[0x5c]; std::int32_t Remaining; }; FIELD(Evac_Counter_ZV,Remaining,0x5c);
struct Evac_Type_ZV { std::uint8_t Pad[0x1270]; void* Sound; }; FIELD(Evac_Type_ZV,Sound,0x1270);
struct Evac_Faction_ZV { std::uint8_t Pad[0x6c0]; void* Sound; std::uint8_t Pad6c8[0x19f4]; float Distance; };
FIELD(Evac_Faction_ZV,Sound,0x6c0); FIELD(Evac_Faction_ZV,Distance,0x20bc);
struct Evac_Object_ZV { std::uint8_t Pad[0x58]; std::int32_t Owner; std::uint8_t Pad5c[0x1c];
 Position_ZV Position; std::uint8_t Pad84[0x14]; float Angle; std::uint8_t Pad9c[0x1fc]; Evac_Type_ZV* Type; void* Appearance; };
FIELD(Evac_Object_ZV,Owner,0x58); FIELD(Evac_Object_ZV,Position,0x78); FIELD(Evac_Object_ZV,Angle,0x98);
FIELD(Evac_Object_ZV,Type,0x298); FIELD(Evac_Object_ZV,Appearance,0x2a0);
void* Player_ZV(std::int32_t index) { return collision::Find_Owner_By_Index(::players::Primary_Field<void>(),index); }
// Both pointer vectors and special-ability state used by 1406ab200/140707390.
struct Alliance_Command_ZV { std::uint8_t Pad[8]; void* Callback; std::uint8_t Pad10[0x20]; game_stl::Vector<void*> Objects; };
FIELD(Alliance_Command_ZV,Callback,8); FIELD(Alliance_Command_ZV,Objects,0x30);
#pragma pack(push, 1)
struct Ability_State_ZV { std::uint8_t Pad[0x19c]; std::uint64_t Timers; };
#pragma pack(pop)
FIELD(Ability_State_ZV,Timers,0x19c);
struct Ability_Object_ZV { std::uint8_t Pad[0x58]; std::int32_t Owner; std::uint8_t Pad5c[0x1c]; Position_ZV Position;
 std::uint8_t Pad84[0x7c]; Ability_State_ZV* Ability; std::uint8_t Pad108[0x1a8]; Ability_Object_ZV* Container;
 std::uint8_t Pad2b8[0x90]; std::uint8_t TeamSlot; std::uint8_t Pad349[0x2f]; std::uint8_t RechargeSlot;
 std::uint8_t Pad379[0x27]; std::uint8_t Flags,Flags1; std::uint8_t Pad3a2[0x12]; std::uint8_t Selected; };
FIELD(Ability_Object_ZV,Owner,0x58); FIELD(Ability_Object_ZV,Position,0x78); FIELD(Ability_Object_ZV,Ability,0x100);
FIELD(Ability_Object_ZV,Container,0x2b0); FIELD(Ability_Object_ZV,TeamSlot,0x348); FIELD(Ability_Object_ZV,RechargeSlot,0x378);
FIELD(Ability_Object_ZV,Flags,0x3a0); FIELD(Ability_Object_ZV,Flags1,0x3a1); FIELD(Ability_Object_ZV,Selected,0x3b4);
}
namespace leaf {
void Remove_Objects_Except_Faction_ZV(void* self,void* faction,std::uint8_t respawn) {
 auto* owner=static_cast<Removal_Owner_ZV*>(self); std::int32_t boundary=owner->Count;
 for(std::int32_t i=boundary-1;i>=0;--i,--boundary) {
  void* object=owner->Objects[i]; if(!object) continue;
  if(faction) { auto* player=static_cast<Player_View_ZV*>(Player_ZV(static_cast<Object_Owner_ZV*>(object)->Owner)); if(player && player->Faction==faction) continue; }
  void* child=nullptr;
  while(Find_Selectable_In_Hierarchy_VM(object,&child)) {
   if(respawn) Schedule_Hero_Respawn_ZI(child,nullptr,0.0f,0);
   leaf_h::Release_Self_And_Child(static_cast<leaf_h::ReleasableObject*>(child));
  }
  Destroy_Object_ZI(object,1);
  if(i>=0 && i<owner->Count) {
   const auto remaining=static_cast<std::uint32_t>(owner->Count-i-1);
   if(remaining) {
    if(owner->Capacity&0x80000000u) std::memmove(owner->Objects+i,owner->Objects+boundary,static_cast<std::int64_t>(static_cast<std::int32_t>(remaining))*8);
    else if(static_cast<std::int32_t>(remaining)>0) {
     if(i>boundary) { std::int32_t source=owner->Count-1,dest=i-1+static_cast<std::int32_t>(remaining);
      for(std::uint32_t n=0;n<remaining;++n) owner->Objects[dest--]=owner->Objects[source--];
     } else for(std::uint32_t n=0;n<remaining;++n) owner->Objects[i+n]=owner->Objects[i+n+1];
    }
   }
   --owner->Count;
  }
 }
}
REIMPL_REPLACE(0x1404b7860,leaf::Remove_Objects_Except_Faction_ZV);
void Execute_Story_Media_ZV(void* self) {
 auto* event=static_cast<Story_Media_ZV*>(self);
 if(event->Parameter0.Size) Execute_Text_Command_ZQ(self);
 if(event->Speech.Size) {
  const char* text=event->Speech.c_str();
  if(event->Parameter0.Size || text) {
   if(!text && event->Parameter0.Size) text=event->Parameter0.c_str();
   audio::Reset_Speech_Conversation();
   Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),1);
   game_stl::String name; game_stl::Construct_Empty(&name); Assign_String_TA(&name,text,std::strlen(text));
   Queue_Speech_Event_TZ(audio::Speech_Field<void,0x0>(),&name); game_stl::Tidy(&name);
   Story_Log_Printf_NL("STORY REWARD - Speech %s\n",text);
  }
 }
 if(!event->Movie.Size) return;
 const char* movie=event->Movie.c_str(); const char* loop=event->Loop.Size ? event->Loop.c_str() : "0";
 if(!event->Parameter0.Size && !movie) { Story_Log_Printf_NL("STORY REWARD - ERROR!  Commandbar movie failed due to incomplete parameters.\r\n"); return; }
 bool repeat=false;
 if(!event->Loop.Size) repeat=foundation::Parse_Integer(loop)!=0;
 else if(event->Parameter1.Size) { if(!loop) loop=event->Parameter1.c_str(); repeat=foundation::Parse_Integer(loop)!=0; }
 else if(loop) repeat=foundation::Parse_Integer(loop)!=0;
 if(!movie) movie=event->Parameter0.c_str(); Play_Screen_Movie_WL(engine::ui::Command_Bar_At<void,0x140b27f60>(),movie,static_cast<std::uint8_t>(repeat));
}
REIMPL_REPLACE(0x1404608c0,leaf::Execute_Story_Media_ZV);
bool Advance_Evacuation_ZV(void* self,void* state,std::uint32_t* result) {
 auto* command=static_cast<Evac_Command_ZV*>(self); auto* counter=static_cast<Evac_Counter_ZV*>(state);
 auto* object=static_cast<Evac_Object_ZV*>(command->Object); const auto remaining=counter->Remaining;
 float angle=((0x1.921fb6p+1f)* (2.0f))/ (360.0f);
 angle=angle*object->Angle; const Position_ZV origin=object->Position;
 const auto exponent=std::bit_cast<std::uint32_t>(angle)&0x7f800000u;
 float sine=exponent>0x1d000000u ? foundation::Sine(angle):angle;
 float cosine=exponent>0x1d000000u ? foundation::Cosine(angle):1.0f;
 if(remaining==90) {
  object=static_cast<Evac_Object_ZV*>(command->Object); void* sound=object->Type->Sound;
  if(!sound) { auto* player=static_cast<Player_View_ZV*>(Player_ZV(object->Owner)); sound=static_cast<Evac_Faction_ZV*>(player->Faction)->Sound; }
  if(sound) Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,&static_cast<Evac_Object_ZV*>(command->Object)->Position,nullptr,0.0f,0);
  object=static_cast<Evac_Object_ZV*>(command->Object); void* appearance=object->Appearance;
  if(appearance) Set_Visibility_State_VS(appearance,Is_Unit_Ability_Enabled_VU(object,9,1)?1:0,1);
 }
 float distance;
 if(remaining>90) distance=8.125f;
 else {
  auto* player=static_cast<Player_View_ZV*>(Player_ZV(static_cast<Evac_Object_ZV*>(command->Object)->Owner));
  // Original deliberately loads address 0x20bc when the player lookup fails.
  distance=player ? static_cast<Evac_Faction_ZV*>(player->Faction)->Distance : reinterpret_cast<Evac_Faction_ZV*>(std::uintptr_t{0})->Distance;
 }
 Position_ZV position{origin.X+cosine*distance,origin.Y+sine*distance,origin.Z+distance*0.0f};
 Set_Position_Refresh(static_cast<GameObjectClass*>(command->Object),&position.X,0);
 const auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(remaining)-1);
 if(!next) Destroy_Object_ZI(command->Object,1); else counter->Remaining=next;
 *result=0x650000; return true;
}
REIMPL_REPLACE(0x1405cd680,leaf::Advance_Evacuation_ZV);
bool Move_Two_Allied_Players_ZV(void* self,void* source) {
 auto* input=static_cast<game_stl::Vector<void*>*>(source); std::int32_t first=-1,second=-1;
 for(auto* current=input->First;current!=input->Last;++current) {
  if(!*current) continue; const auto owner=static_cast<Ability_Object_ZV*>(*current)->Owner;
  if(first==-1) first=owner; else if(second==-1) { second=owner; if(owner==first) second=-1; }
  else if(owner!=first && owner!=second) return false;
 }
 if(first==-1 || second==-1) return false; void* player=Player_ZV(first);
 if(!player || !leaf_f::Get_Flag_Is_One(static_cast<leaf_f::FlagTableOwner*>(player),second)) return false;
 auto* command=static_cast<Alliance_Command_ZV*>(self); auto& objects=command->Objects;
 if(&objects!=input) {
  const auto count=input->size(); void** begin=input->First;
  if(objects.capacity()<count) Reset_Qword_Capacity_SW(&objects,count);
  std::memmove(objects.First,begin,count*8); objects.Last=objects.First+count;
 }
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 1406ab311: slot 69, RCX receiver, RAX system pointer.
 void* system=Slot_ZV<void*(*)(void*)>(mode,69)(mode);
 if(system) for(auto* it=objects.First;it!=objects.Last;++it) {
  auto* object=static_cast<Ability_Object_ZV*>(*it); if(!object) continue;
  Count_Selected_Behaviors_PU(object,1,1); object->Selected=1;
  if(object->Container && object->Container->TeamSlot!=0xff) object->Container->Selected=1;
  if(!Can_Move_Object_PU(system,object)) continue;
  void* coordinator=Create_Movement_Coordinator_UA(system); if(!coordinator) continue;
  Remove_Object_From_Coordinators_NM(system,object);
  // signature from call site 1406ab3bc: slot 3, RCX coordinator, RDX object, R8D zero.
  Slot_ZV<void(*)(void*,void*,std::uint32_t)>(coordinator,3)(coordinator,object,0);
  Order_ZV order=Default_Order_ZV(); order.Position=object->Position; order.Kind=1;
  Set_Movement_Destination_ZL(coordinator,&order);
 }
 // signature from call site 1406ab459: slot 0, RCX callback, RDX self.
 Slot_ZV<void(*)(void*,void*)>(command->Callback,0)(command->Callback,self); return true;
}
REIMPL_REPLACE(0x1406ab200,leaf::Move_Two_Allied_Players_ZV);
void End_Ability_Effect_ZV(void* self,void* object,void* target) {
 Remove_Named_Object_Effect(self,object,target,0); auto* unit=static_cast<Ability_Object_ZV*>(object);
 if(unit->TeamSlot!=0xff) {
  // signature from call site 1407073dd: slot 2, RCX object, EDX behavior id 22.
  void* team=Slot_ZV<void*(*)(void*,std::uint32_t)>(unit,2)(unit,0x16);
  const auto count=collision::Interface_Member_Count(team);
  for(std::int32_t i=0;i<count;++i) {
   auto* child=static_cast<Ability_Object_ZV*>(collision::Interface_Member_At(team,i));
   if(Has_Unit_Ability_VO(child,0x2d)) { Position_ZV zero{}; Perform_Ability_ZH(child,0x2d,0,&zero,-1,0x3fffff); }
   child->Flags1&=0xef;
  }
 }
 auto* state=unit->Ability;
 if(Is_Unit_Ability_Enabled_VU(unit,0x2d,1)) {
  state->Timers=0; Position_ZV zero{}; Perform_Ability_ZH(unit,0x2d,0,&zero,-1,0x3fffff);
  if(unit->RechargeSlot!=0xff) {
   // signature from call site 1407074c2: slot 2, RCX object, EDX behavior id 70.
   void* recharge=Slot_ZV<void*(*)(void*,std::uint32_t)>(unit,2)(unit,0x46);
   if(recharge) {
    bool arm=true;
    if(reimpl::original<bool(*)(void*,std::int32_t)>(0x14042f7e0)(recharge,0x2d)) arm=!(Ability_Recharge_Fraction_Remaining(recharge,0x2d)>=0.5f);
    const auto flags=static_cast<Ability_Object_ZV*>(target)->Flags&0x42;
    if(unit->RechargeSlot!=0xff) { if(flags || arm) Arm_Modified_Recharge_VV(recharge,0x2d); else Refresh_Recharge_Preserving_Fraction_VX(recharge,0x2d); }
   }
  }
 }
 auto* signal=static_cast<Signal_Object_ZV*>(object);
 Dispatch_Optional_Signal_UB(Signal_Dispatcher_ZV(),&signal->Signal,0x29,0);
}
REIMPL_REPLACE(0x140707390,leaf::End_Ability_Effect_ZV);
}

namespace {
struct Threat_Node_ZV { Threat_Node_ZV* Next; Threat_Node_ZV* Prev; std::uint64_t Value; void* Member; };
FIELD(Threat_Node_ZV,Next,0); FIELD(Threat_Node_ZV,Prev,8); FIELD(Threat_Node_ZV,Member,0x18);
struct Threat_List_ZV { void** VTable; Threat_Node_ZV Head; };
FIELD(Threat_List_ZV,Head,8);
struct Threat_Command_ZV { std::uint8_t Pad[0x40]; Threat_List_ZV* Objects; void* Target;
 std::uint8_t Active,Failed; std::uint8_t Pad52[2]; std::int32_t Limit; };
FIELD(Threat_Command_ZV,Objects,0x40); FIELD(Threat_Command_ZV,Target,0x48);
FIELD(Threat_Command_ZV,Active,0x50); FIELD(Threat_Command_ZV,Failed,0x51); FIELD(Threat_Command_ZV,Limit,0x54);
struct Threat_Member_ZV { std::uint8_t Pad[0x40]; std::int32_t Owner; }; FIELD(Threat_Member_ZV,Owner,0x40);
struct Threat_Cells_ZV { std::uint8_t Pad[0x90]; std::uint8_t Cells; }; FIELD(Threat_Cells_ZV,Cells,0x90);
struct Laser_State_ZV { std::uint8_t Pad[0x300]; std::uint8_t Phase,Animated; std::uint8_t Pad302[2]; std::int32_t Deadline,Index; };
FIELD(Laser_State_ZV,Phase,0x300); FIELD(Laser_State_ZV,Animated,0x301); FIELD(Laser_State_ZV,Deadline,0x304); FIELD(Laser_State_ZV,Index,0x308);
struct Laser_Object_ZV { std::uint8_t Pad[0x100]; Laser_State_ZV* State; std::uint8_t Pad108[0x198]; void* Model;
 std::uint8_t Pad2a8[0xb6]; std::uint8_t LaserSlot; };
FIELD(Laser_Object_ZV,State,0x100); FIELD(Laser_Object_ZV,Model,0x2a0); FIELD(Laser_Object_ZV,LaserSlot,0x35e);
struct Laser_Behavior_ZV { std::uint8_t Pad[0x188]; std::uint32_t Animation; std::uint8_t Pad18c[0x3c];
 std::uint8_t Animate; std::uint8_t Pad1c9[3]; float Scale,Unknown1d0,Duration; };
FIELD(Laser_Behavior_ZV,Animation,0x188); FIELD(Laser_Behavior_ZV,Animate,0x1c8); FIELD(Laser_Behavior_ZV,Scale,0x1cc); FIELD(Laser_Behavior_ZV,Duration,0x1d4);
struct Mode_Time_ZV { std::uint8_t Pad[0x10]; std::int32_t Frame; }; FIELD(Mode_Time_ZV,Frame,0x10);
struct Mode_Story_ZV { std::uint8_t Pad[0xa0]; std::uint8_t Story; }; FIELD(Mode_Story_ZV,Story,0xa0);
struct Attack_Entry_ZV { void** Records; std::uint64_t Count; }; FIELD(Attack_Entry_ZV,Records,0); FIELD(Attack_Entry_ZV,Count,8);
struct Attack_Id_ZV { std::uint8_t Pad[0x10]; std::uint32_t Id; }; FIELD(Attack_Id_ZV,Id,0x10);
struct Attack_State_ZV { std::uint8_t Pad[0x270]; void* Target; std::int32_t Index; }; FIELD(Attack_State_ZV,Target,0x270); FIELD(Attack_State_ZV,Index,0x278);
struct Attack_Object_ZV { std::uint8_t Pad[0xf0]; void* Combat; std::uint8_t PadF8[8]; Attack_State_ZV* State;
 std::uint8_t Pad108[0x240]; std::uint8_t TeamSlot; };
FIELD(Attack_Object_ZV,Combat,0xf0); FIELD(Attack_Object_ZV,State,0x100); FIELD(Attack_Object_ZV,TeamSlot,0x348);
struct Attack_Ability_ZV { std::uint8_t Pad[0x18]; std::string Name; }; FIELD(Attack_Ability_ZV,Name,0x18);
struct Attack_Record_Type_ZV { std::uint8_t Pad[0x20]; std::int32_t Id; std::uint8_t Pad24[0x28]; std::uint8_t Enabled,Special; };
FIELD(Attack_Record_Type_ZV,Id,0x20); FIELD(Attack_Record_Type_ZV,Enabled,0x4c); FIELD(Attack_Record_Type_ZV,Special,0x4d);
struct Attack_Record_ZV { std::uint8_t Pad[0x20]; Attack_Record_Type_ZV* Type; float Remaining; };
FIELD(Attack_Record_ZV,Type,0x20); FIELD(Attack_Record_ZV,Remaining,0x28);
}
namespace leaf {
void Move_Group_To_Least_Threat_ZV(void* self) {
 auto* command=static_cast<Threat_Command_ZV*>(self);
 auto fail=[&] { command->Failed=1; };
 auto* list=command->Objects; if(!list || list->Head.Prev==&list->Head) { fail(); return; }
 void* member=list->Head.Prev->Member;
 auto* first=member ? static_cast<Threat_Member_ZV*>(member) : reinterpret_cast<Threat_Member_ZV*>(std::uintptr_t{0x18});
 void* player=Player_ZV(first->Owner);
 if(!player || !command->Target) { fail(); return; }
 void* map=*engine::modes::Tactical_Perception_Grid_Field<void*>(); Order_ZV order=Default_Order_ZV(); order.Kind=1;
 if(!map) { fail(); return; }
 // signature from call site 1406b07d6: slot 8, RCX receiver; XMM1 is the low float of the default constant.
 void* cells=Slot_ZV<void*(*)(void*,float)>(command->Target,8)(command->Target,0.0f);
 const auto limit=command->Limit; Position_ZV point; Position_ZV* result;
 if(cells) result=reinterpret_cast<Position_ZV*>(Least_Threat_In_Cell_List_OO(map,&point.X,&static_cast<Threat_Cells_ZV*>(cells)->Cells,limit,player));
 else {
  // signature from call site 1406b080a: slot 14, RCX receiver, RDX 20-byte rectangle output local.
  float rectangle[5]; auto* bounds=Slot_ZV<const float*(*)(void*,float*)>(command->Target,14)(command->Target,rectangle);
  result=reinterpret_cast<Position_ZV*>(Least_Threat_In_Rectangle_OO(map,&point.X,bounds,limit,player));
 }
 order.Position=*result; const float invalid=(0x1.bc16d6p+59f);
 if(result->X==invalid && result->Y==invalid && result->Z==invalid) { fail(); return; }
 void* mode=*engine::modes::Manager_Field<void*,0x38>(); list=command->Objects; auto* node=list->Head.Prev;
 // signature from call site 1406b0878: slot 69; RCX mode, defined XMM1/Y and XMM2/Z; result in RAX.
 void* system=Slot_ZV<void*(*)(void*,float,float)>(mode,69)(mode,result->Y,result->Z);
 if(!system) { fail(); return; } void* coordinator=Create_Movement_Coordinator_UA(system);
 if(!coordinator) { fail(); return; }
 for(;node!=&list->Head;node=node->Prev) {
  auto* value=static_cast<std::uint8_t*>(node->Member); void* object=value ? value-0x18 : nullptr;
  Remove_Object_From_Coordinators_NM(system,object); value=static_cast<std::uint8_t*>(node->Member); object=value ? value-0x18 : nullptr;
  // signature from call site 1406b08cf: slot 3; RCX coordinator, RDX object, R8D zero.
  Slot_ZV<void(*)(void*,void*,std::uint32_t)>(coordinator,3)(coordinator,object,0);
 }
 Set_Movement_Destination_ZL(coordinator,&order); command->Active=0;
}
REIMPL_REPLACE(0x1406b06f0,leaf::Move_Group_To_Least_Threat_ZV);
bool Fire_Super_Laser_ZV(void* self,void* object,void* target) {
 // signature from call site 140714fbb: slot 5, RCX self, untouched RDX object/R8 target.
 if(!Slot_ZV<bool(*)(void*,void*,void*)>(self,5)(self,object,target)) return false;
 auto* unit=static_cast<Laser_Object_ZV*>(object); if(!unit->State || !Scan_Records_From_Index_Entry(object,0x37)) return false;
 if(!Check_Target_With_Script_Override(self,object,target,nullptr) || Check_Target_Exclusion_With_Script_Override(self,object,target,nullptr)) return false;
 Apply_Named_Object_Effect(self,object,target,0,0); Position_ZV zero{}; Perform_Ability_ZH(object,0x37,1,&zero,-1,0x3fffff);
 auto* state=unit->State; auto* ability=static_cast<Laser_Behavior_ZV*>(self);
 state->Phase=0; const float frames=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*ability->Duration;
 state->Deadline=static_cast<std::int32_t>(frames)+(*engine::modes::Manager_Field<Mode_Time_ZV*,0x38>())->Frame; state->Index=-1;
 void* animation=nullptr;
 if(unit->LaserSlot!=0xff && ability->Animate) {
  // signature from call site 1407150d8: slot 2, RCX object, EDX behavior id 44.
  animation=Slot_ZV<void*(*)(void*,std::uint32_t)>(object,2)(object,0x2c);
 }
 if(animation) {
  reimpl::original<void(*)(void*,void*)>(0x14042b400)(animation,target); Set_Linked_Scale_RW(animation,ability->Scale);
  reimpl::original<void(*)(void*,std::uint8_t)>(0x14042b420)(animation,1); state->Animated=0;
 } else {
  const float seconds=static_cast<float>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>()))/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
  Set_Model_Animation_State_RO(unit->Model,5,ability->Animation,0,0.0f,1.0f,seconds,0); state->Animated=1;
 }
 auto* mode=*engine::modes::Manager_Field<Mode_Story_ZV*,0x38>(); Post_Generic_Story_Trigger_UR(&mode->Story,reimpl::at<char>(0x1408cc3f0)); return true;
}
REIMPL_REPLACE(0x140714fa0,leaf::Fire_Super_Laser_ZV);
void Refresh_Attack_Ability_ZV(void* self,void* object) {
 if(!object) return; auto* unit=static_cast<Attack_Object_ZV*>(object); auto* state=unit->State; if(!state) return;
 auto* entry=static_cast<Attack_Entry_ZV*>(Find_Crc_Keyed_Entry(state,static_cast<Attack_Ability_ZV*>(self)->Name));
 void* target=nullptr;
 auto registry=[] { return (*engine::modes::Manager_Field<Mode_Registry_ZV*,0x38>())->Registry; };
 auto trace=[&](const char* step,const void* subject,const char* reason) {
  engine::application::Observe_Ion_Refresh(object,target,step,subject,reason);
 };
 auto fallback=[&](const void* subject,const char* reason) {
  trace("cancel",subject,reason);
  // Slot 31, RCX self/RDX object/R8 target at 140704fd7, 1407050f3 and 14070523e.
  Slot_ZV<void(*)(void*,void*,void*)>(self,31)(self,object,target);
 };
 if(entry->Count) {
  target=collision::Find_Object_By_Id(registry(),static_cast<Attack_Id_ZV*>(*entry->Records)->Id);
  if(target && static_cast<Attack_Object_ZV*>(target)->Combat && ::leaf::Ratio_104_Below_Limit_Entry(static_cast<Attack_Object_ZV*>(target)->Combat)) {
   fallback(target,"target104"); return;
  }
 }
 if(!Is_Unit_Ability_Enabled_VU(object,0x29,1)) { fallback(object,"inactive"); return; }
 Action_Veto_VN veto;
 if(!Check_Object_Action_VN(object,0x29,0,1,&veto)) { fallback(veto.Object,veto.Reason); return; }
 bool found=false;
 if(unit->TeamSlot!=0xff) {
  // signature from call site 140705051: slot 2, RCX object, EDX behavior id 22.
  void* team=Slot_ZV<void*(*)(void*,std::uint32_t)>(object,2)(object,0x16);
  const auto count=collision::Interface_Member_Count(team);
  for(std::int32_t i=0;i<count;++i) {
   void* child=collision::Interface_Member_At(team,i);
   if(Is_Unit_Ability_Enabled_VU(child,0x29,1)) {
    if(Check_Object_Action_VN(child,0x29,0,1,&veto)) { found=true; break; }
    trace("disable",child,veto.Reason);
    Position_ZV zero{}; Perform_Ability_ZH(child,0x29,0,&zero,-1,0x3fffff);
   }
  }
  if(!found) { fallback(object,"no_member"); return; }
 }
 if(!target) return;
 if(unit->Combat && ::leaf::Ratio_104_Below_Limit_Entry(unit->Combat)) { fallback(object,"team104"); return; }
 if(static_cast<Attack_Object_ZV*>(target)->Combat && ::leaf::Ratio_104_Below_Limit_Entry(static_cast<Attack_Object_ZV*>(target)->Combat)) {
  fallback(target,"target104_recheck"); return;
 }
 std::uint32_t index=0xffffffff; void* attached=Find_Attached_Target_BQ(object,&index);
 void* previous=state->Target;
 if(attached==previous && (state->Index==-1 || index==static_cast<std::uint32_t>(state->Index))) return;
 // signature from call site 1407051ab: slot 5, RCX self/RDX object, R8 previous target defined at 140705179.
 if(!Slot_ZV<bool(*)(void*,void*,void*)>(self,5)(self,object,previous)) { fallback(object,"retarget"); return; }
 std::int32_t id=0;
 if(state->Index>=0) {
  auto* record=static_cast<Attack_Record_ZV*>(Vector_Element_Or_Null(state->Target,state->Index));
  if(record) {
   auto* type=record->Type;
   if(type->Enabled && (!type || type->Special!=1 || !(0.0f>=record->Remaining))) id=type->Id;
   else state->Index=-1;
  }
 }
 Dispatch_Attack_WB(object,state->Target,id,1,0,0xffffffffu,0);
}
REIMPL_REPLACE(0x140704f50,leaf::Refresh_Attack_Ability_ZV);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/ability/perceptual_evaluator.hpp"
namespace {
// ReferenceListClass<GameObjectClass>, 140628820 stack construction and 14029aaa0 members.
struct Reference_List_ZV { void** VTable; Threat_Node_ZV Head; std::uint64_t Reserved;
 std::uint32_t Count,Unique,Tag; std::uint32_t Padding; void* Owner; };
FIELD(Reference_List_ZV,Head,8); FIELD(Reference_List_ZV,Reserved,0x28);
FIELD(Reference_List_ZV,Count,0x30); FIELD(Reference_List_ZV,Unique,0x34);
FIELD(Reference_List_ZV,Tag,0x38); FIELD(Reference_List_ZV,Owner,0x40);
static_assert(sizeof(Reference_List_ZV)==0x48);
struct Member_Object_ZV { void** VTable; std::uint8_t Pad08[0x10]; std::uint8_t Membership; };
FIELD(Member_Object_ZV,Membership,0x18);
struct Team_Array_ZV { std::uint8_t Pad[0x10]; void** Objects; std::int32_t Count; };
FIELD(Team_Array_ZV,Objects,0x10); FIELD(Team_Array_ZV,Count,0x18);
struct Team_Object_ZV { std::uint8_t Pad[0x110]; Team_Array_ZV* Team; };
FIELD(Team_Object_ZV,Team,0x110);
void* Member_Object_From_Link_ZV(void* member) { return member ? static_cast<std::uint8_t*>(member)-0x18 : nullptr; }
void Drain_Reference_List_ZV(Reference_List_ZV* list) {
 leaf::Destroy_GameObject_Reference_List_TD(list);
}
struct Dynamic_Storage_ZV { void** VTable; void* Buffer; std::int32_t Count; std::uint32_t Capacity; };
FIELD(Dynamic_Storage_ZV,Buffer,8); FIELD(Dynamic_Storage_ZV,Count,0x10); FIELD(Dynamic_Storage_ZV,Capacity,0x14);
void Clear_Dynamic_Storage_ZV(Dynamic_Storage_ZV* value) {
 if(!value->Buffer) return;
 if(value->Capacity&0x80000000u) {
  void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
  (*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,value->Buffer);
 } else game_stl::Game_Delete(value->Buffer,0);
 value->Capacity&=0x80000000u; value->Buffer=nullptr; value->Count=0;
}
// GameObjectManagerClass, member teardown order in 14029aaa0.
struct Object_Manager_ZV {
 void** VTable; std::uint8_t Pad08[0x10]; std::uint32_t Count; std::uint8_t Pad1c[0x1c];
 Reference_List_ZV Objects; std::uint8_t Hash[0x48];
 void* ArrayC8; void* ArrayD0; void* OwnedD8; void* OwnedE0;
 Reference_List_ZV ListE8,List130,List178; void* Array1c0;
 Reference_List_ZV List1c8,List210,List258,List2a0,List2e8,List330,List378;
 Dynamic_Storage_ZV Vector3c0,Vector3d8,Vector3f0;
 Reference_List_ZV List408;
 Dynamic_Storage_ZV Vector450,Vector468,Vector480;
 std::uint8_t Parts498[0xa8]; void* Array540; void* Array548; void* Array550; void* Owned558;
 Reference_List_ZV List560,List5a8; Dynamic_Storage_ZV Creation;
};
FIELD(Object_Manager_ZV,Count,0x18);
FIELD(Object_Manager_ZV,Objects,0x38);
FIELD(Object_Manager_ZV,Hash,0x80);
FIELD(Object_Manager_ZV,ArrayC8,0xc8);
FIELD(Object_Manager_ZV,ArrayD0,0xd0);
FIELD(Object_Manager_ZV,OwnedD8,0xd8);
FIELD(Object_Manager_ZV,OwnedE0,0xe0);
FIELD(Object_Manager_ZV,Array1c0,0x1c0);
FIELD(Object_Manager_ZV,List408,0x408);
FIELD(Object_Manager_ZV,Parts498,0x498);
FIELD(Object_Manager_ZV,Array540,0x540);
FIELD(Object_Manager_ZV,Array548,0x548);
FIELD(Object_Manager_ZV,Array550,0x550);
FIELD(Object_Manager_ZV,Owned558,0x558);
FIELD(Object_Manager_ZV,List560,0x560);
FIELD(Object_Manager_ZV,List5a8,0x5a8);
FIELD(Object_Manager_ZV,Creation,0x5f0);
FIELD(Object_Manager_ZV,ListE8,0xe8);
FIELD(Object_Manager_ZV,List130,0x130);
FIELD(Object_Manager_ZV,List178,0x178);
FIELD(Object_Manager_ZV,List1c8,0x1c8);
FIELD(Object_Manager_ZV,List210,0x210);
FIELD(Object_Manager_ZV,List258,0x258);
FIELD(Object_Manager_ZV,List2a0,0x2a0);
FIELD(Object_Manager_ZV,List2e8,0x2e8);
FIELD(Object_Manager_ZV,List330,0x330);
FIELD(Object_Manager_ZV,List378,0x378);
FIELD(Object_Manager_ZV,Vector3c0,0x3c0);
FIELD(Object_Manager_ZV,Vector3d8,0x3d8);
FIELD(Object_Manager_ZV,Vector3f0,0x3f0);
FIELD(Object_Manager_ZV,Vector450,0x450);
FIELD(Object_Manager_ZV,Vector468,0x468);
FIELD(Object_Manager_ZV,Vector480,0x480);
void Delete_Cookie_Array_ZV(void* array,std::size_t slot) {
 if(!array) return;
 auto* cookie=static_cast<std::uint64_t*>(array)-1;
 if(!*cookie) foundation::Deallocate_Sized(cookie,8);
 // signature from call sites 14029ab07/34/60/8d and 14029abfb/14029ac28: RCX, EDX=3.
 else Slot_ZV<void*(*)(void*,std::uint32_t)>(array,slot)(array,3);
}
}
namespace leaf {
bool Move_Reference_Group_ZV(void* self,const float* position) {
 auto* object=static_cast<Ability_Object_ZV*>(self); void* container=object->Container;
 const bool group=container && static_cast<Ability_Object_ZV*>(container)->TeamSlot!=0xff;
 if(group && Get_First_Node_Link(static_cast<Team_Object_ZV*>(container)->Team)!=self) return false;
 struct Local_List_ZV { Reference_List_ZV List; std::uint64_t Tail; } local;
 auto& list=local.List; gameobject::Install_Registry_Reference_List_Table(&list);
 list.Head.Next=list.Head.Prev=&list.Head; list.Head.Value=0; list.Head.Member=nullptr;
 list.Reserved=0; list.Count=0; list.Unique=1; list.Tag=0xfffffc19; list.Owner=nullptr;
 Order_ZV order=Default_Order_ZV(); std::memcpy(&order.Position,position,12); order.Kind=1; order.Flags=1;
 auto attach=[&](void* value) {
  auto* member=static_cast<Member_Object_ZV*>(value);
  if(Attach_Intrusive_Membership_BP(&list,member ? &member->Membership : nullptr,1)==1) {
   // signature from call sites 1406289e4/140628a06/140628a9b: slot 0, RCX only.
   Slot_ZV<void(*)(void*)>(value,0)(value);
  }
 };
 if(group) {
  auto* team=static_cast<Team_Object_ZV*>(container)->Team; const auto count=static_cast<std::int64_t>(team->Count);
  for(std::int64_t i=0;i<count;++i) attach(static_cast<std::int32_t>(i)<team->Count ? team->Objects[i] : nullptr);
  attach(container);
 } else attach(self);
 Move_Object_List_ZL((*engine::modes::Manager_Field<Mode_Registry_ZV*,0x38>())->Registry,&list,position,&order,0,0);
 gameobject::Install_Registry_Reference_List_Table(&list);
 while(list.Head.Prev!=&list.Head && Member_Object_From_Link_ZV(list.Head.Prev->Member)) {
  void* out; void* value=Member_Object_From_Link_ZV(Take_First_Membership(&list,&out));
  // signature from call sites 140628a70/140628af5: release slot 1, RCX only.
  if(value) Slot_ZV<void(*)(void*)>(value,1)(value);
 }
 Set_Generic_Multi_Linked_List_Vtable_RW(&list); return true;
}
REIMPL_REPLACE(0x140628820,leaf::Move_Reference_Group_ZV);
void Destroy_Object_Manager_ZV(void* self) {
 auto* owner=static_cast<Object_Manager_ZV*>(self); gameobject::Install_Registry_Table(owner);
 for(auto* node=owner->Objects.Head.Prev;node!=&owner->Objects.Head;node=node->Prev)
  Mark_Object_For_Removal_ZJ(Member_Object_From_Link_ZV(node->Member));
 Delete_Cookie_Array_ZV(owner->ArrayC8,1); Delete_Cookie_Array_ZV(owner->ArrayD0,0);
 Delete_Cookie_Array_ZV(owner->Array1c0,1); Delete_Cookie_Array_ZV(owner->Array540,0);
 // signature from call sites 14029abb3/14029abc9/14029abdf: deleting slot 0, EDX=1.
 for(void* value:{owner->Owned558,owner->OwnedD8,owner->OwnedE0})
  if(value) Slot_ZV<void*(*)(void*,std::uint32_t)>(value,0)(value,1);
 Delete_Cookie_Array_ZV(owner->Array550,1); Delete_Cookie_Array_ZV(owner->Array548,1);
 owner->OwnedD8=nullptr; owner->Array1c0=nullptr; owner->ArrayC8=nullptr; owner->ArrayD0=nullptr;
 owner->Array540=nullptr; owner->Owned558=nullptr; owner->OwnedE0=nullptr; owner->Array548=nullptr; owner->Count=0;
 Clear_Dynamic_Storage_ZV(&owner->Creation); gameobject::Install_Registry_Vector_Table(&owner->Creation,gameobject::Registry_Vector::Creation);
 Clear_Dynamic_Storage_ZV(&owner->Creation);
 Drain_Reference_List_ZV(&owner->List5a8); Drain_Reference_List_ZV(&owner->List560);
 statics::Destroy_Hash_Map<0x1404f2d80,0x30>(owner->Parts498+0x40);statics::Destroy_Hash_Map<0x1404f2d80,0x30>(owner->Parts498);
 gameobject::Destroy_Registry_Vector(&owner->Vector480,gameobject::Registry_Vector::Conflicts);
 gameobject::Destroy_Registry_Vector(&owner->Vector468,gameobject::Registry_Vector::Conflicts);
 gameobject::Destroy_Registry_Vector(&owner->Vector450,gameobject::Registry_Vector::Pointers);
 engine::modes::Delete_Perception_Object_List(&owner->List408,0);
 gameobject::Destroy_Registry_Vector(&owner->Vector3f0,gameobject::Registry_Vector::Pointers);
 gameobject::Destroy_Registry_Vector(&owner->Vector3d8,gameobject::Registry_Vector::References);
 gameobject::Destroy_Registry_Vector(&owner->Vector3d8,gameobject::Registry_Vector::Pointers);
 gameobject::Destroy_Registry_Vector(&owner->Vector3c0,gameobject::Registry_Vector::Pointers);
 Drain_Reference_List_ZV(&owner->List378);
 Drain_Reference_List_ZV(&owner->List330);
 Drain_Reference_List_ZV(&owner->List2e8);
 Drain_Reference_List_ZV(&owner->List2a0);
 Drain_Reference_List_ZV(&owner->List258);
 Drain_Reference_List_ZV(&owner->List210);
 Drain_Reference_List_ZV(&owner->List1c8);
 Drain_Reference_List_ZV(&owner->List178);
 Drain_Reference_List_ZV(&owner->List130);
 Drain_Reference_List_ZV(&owner->ListE8);
 statics::Destroy_Hash_Map_Trivial<0x20>(owner->Hash);
 Drain_Reference_List_ZV(&owner->Objects); game::Destroy_Signal_Generator(self);
}
REIMPL_REPLACE(0x14029aaa0,leaf::Destroy_Object_Manager_ZV);
}

#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/core/debug.hpp"
namespace {
struct Tree_Node_ZV { Tree_Node_ZV *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[6]; std::int32_t Key; };
FIELD(Tree_Node_ZV,Left,0); FIELD(Tree_Node_ZV,Parent,8); FIELD(Tree_Node_ZV,Right,0x10);
FIELD(Tree_Node_ZV,Nil,0x19); FIELD(Tree_Node_ZV,Key,0x20);
Tree_Node_ZV* Tree_Next_ZV(Tree_Node_ZV* node) {
 if(!node->Right->Nil) { node=node->Right; while(!node->Left->Nil) node=node->Left; return node; }
 auto* parent=node->Parent; while(!parent->Nil && node==parent->Right) { node=parent; parent=parent->Parent; } return parent;
}
struct Object_Key_Item_ZV { std::uint8_t Prefix[0x10]; std::uint8_t Key[0x20]; };
static_assert(sizeof(Object_Key_Item_ZV)==0x30); FIELD(Object_Key_Item_ZV,Key,0x10);
struct Target_Map_ZV { std::uint8_t Pad[0xa0]; Tree_Node_ZV* Head; std::uint64_t Size; };
FIELD(Target_Map_ZV,Head,0xa0);
struct Combat_Target_ZV { std::uint8_t Pad[0x138]; Target_Map_ZV* Target; }; FIELD(Combat_Target_ZV,Target,0x138);
struct Target_Object_ZV { std::uint8_t Pad[0xf0]; Combat_Target_ZV* Combat; std::uint8_t PadF8[8]; void* Ability;
 std::uint8_t Pad108[0x1d8]; void* Parent; }; FIELD(Target_Object_ZV,Combat,0xf0); FIELD(Target_Object_ZV,Ability,0x100); FIELD(Target_Object_ZV,Parent,0x2e0);
struct Ability_Ids_ZV { std::uint8_t Pad[0x180]; game_stl::Vector<std::int32_t> Ids; }; FIELD(Ability_Ids_ZV,Ids,0x180);
struct Effect_Type_ZV { std::uint8_t Pad[0x60]; void* Type; }; FIELD(Effect_Type_ZV,Type,0x60);
struct Weapon_Type_ZV { std::uint8_t Pad[0xf8]; game_stl::String Name; std::uint8_t Pad118[0x1ccc]; std::int32_t Index; };
FIELD(Weapon_Type_ZV,Name,0xf8); FIELD(Weapon_Type_ZV,Index,0x1de4);
struct Weapon_Faction_ZV { game_stl::String Name; std::uint8_t Pad20[0x2088]; std::uint8_t Enabled;
 std::uint8_t Pad20a9[0xa5f]; Weapon_Type_ZV* First; void* Unknown; Weapon_Type_ZV* Second; };
FIELD(Weapon_Faction_ZV,Name,0); FIELD(Weapon_Faction_ZV,Enabled,0x20a8); FIELD(Weapon_Faction_ZV,First,0x2b08); FIELD(Weapon_Faction_ZV,Second,0x2b18);
struct Weapon_Player_ZV { std::uint8_t Pad[0x28]; game_stl::WString Name; std::uint8_t Pad48[4]; std::int32_t Id;
 std::uint8_t Pad50[0x18]; Weapon_Faction_ZV* Faction; }; FIELD(Weapon_Player_ZV,Name,0x28); FIELD(Weapon_Player_ZV,Id,0x4c); FIELD(Weapon_Player_ZV,Faction,0x68);
struct Player_List_ZV { std::uint8_t Pad[0x20]; Weapon_Player_ZV** Players; std::int32_t Count; };
FIELD(Player_List_ZV,Players,0x20); FIELD(Player_List_ZV,Count,0x28);
struct Weapon_Source_ZV { std::uint8_t Pad[0x78]; Position_ZV Position,Facing; std::uint8_t Pad90[0x208]; Weapon_Type_ZV* Type; };
FIELD(Weapon_Source_ZV,Position,0x78); FIELD(Weapon_Source_ZV,Facing,0x84); FIELD(Weapon_Source_ZV,Type,0x298);
struct Pointer_Array_ZV { void** VTable; void** Data; std::int32_t Count; std::uint32_t Capacity; };
FIELD(Pointer_Array_ZV,Data,8); FIELD(Pointer_Array_ZV,Count,0x10);
}
namespace leaf {
void End_Target_Records_ZV(void* self,void* object,void* target) {
 auto* unit=static_cast<Target_Object_ZV*>(object); auto* state=static_cast<Ability_Ids_ZV*>(unit->Ability);
 if(!state) return;
 // signature from call site 1406f5d8d: slot 2, RCX object/EDX=9; pointer result.
 void* component=Slot_ZV<void*(*)(void*,std::uint32_t)>(object,2)(object,9); if(!component) return;
 auto registry=[] { return (*engine::modes::Manager_Field<Mode_Registry_ZV*,0x38>())->Registry; };
 for(std::uint32_t i=0;i<state->Ids.size();++i) if(collision::Find_Object_By_Id(registry(),state->Ids.First[i])) {
  // signature from call site 1406f5de1: slot 27, RCX component/DL=1, no result.
  Slot_ZV<void(*)(void*,std::uint8_t)>(component,27)(component,1);
 }
 state->Ids.Last=state->Ids.First; Position_ZV zero{}; Perform_Ability_ZH(object,0x25,0,&zero,-1,0x3fffff);
 if(target && static_cast<Target_Object_ZV*>(target)->Combat->Target) {
  std::uint8_t buffer[40]; void* key=Init_Object_Key_From_Name(self,buffer,object,0);
  auto* map=static_cast<Target_Object_ZV*>(target)->Combat->Target;
  for(auto* node=map->Head->Left;node!=map->Head;node=Tree_Next_ZV(node)) {
   const auto id=node->Key; auto* records=static_cast<game_stl::Vector<Object_Key_Item_ZV>*>(Tree_Vector_Value_TA(&map->Head,&id));
   for(auto* current=records->First;current!=records->Last;) {
    if(!leaf_h::Record_Key_Equal(reinterpret_cast<leaf_h::RecordKey*>(current->Key),static_cast<leaf_h::RecordKey*>(key))) ++current;
    else { std::memmove(current,current+1,static_cast<std::size_t>(records->Last-current-1)*sizeof(*current)); Clear_Object_Key_Record((records->Last-1)->Key); --records->Last; }
   }
  }
  Clear_Object_Key_Record(buffer);
 }
 Dispatch_Optional_Signal_UB(Signal_Dispatcher_ZV(),&static_cast<Signal_Object_ZV*>(object)->Signal,0x29,0);
 auto* effect=static_cast<Effect_Type_ZV*>(Scan_Records_From_Index_Entry(object,0x25)); if(!effect) return;
 if(effect->Type) {
  auto* matches=static_cast<Pointer_Array_ZV*>(Collect_Objects_Of_Type_BQ(registry(),effect->Type,nullptr)); if(!matches) return;
  for(std::int64_t i=0;i<static_cast<std::int64_t>(matches->Count);++i) {
   void* value=matches->Data[i]; if(value && static_cast<Target_Object_ZV*>(value)->Parent==target) { Detach_Object_Collections_RI(registry(),value); break; }
  }
 }
 Remove_Named_Object_Effect(self,object,target,0);
}
REIMPL_REPLACE(0x1406f5d50,leaf::End_Target_Records_ZV);
void Create_Player_Space_Weapons_ZV(void* self) {
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 140293d83: GameMode slot 28, RCX only, EAX mode id.
 const auto id=mode ? Slot_ZV<std::int32_t(*)(void*)>(mode,28)(mode) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
 if(id!=2) return; Position_ZV zero{},position{},facing{};
 auto* found=static_cast<Pointer_Array_ZV*>(Filter_Objects_KX(static_cast<Mode_Registry_ZV*>(mode)->Registry,99,-1,-1,&zero.X,0.0f,0x7fffffff,-1));
 auto* source=found && found->Count>0 ? static_cast<Weapon_Source_ZV*>(found->Data[0]) : nullptr;
 if(source) { position=source->Position; facing=source->Facing; }
 void* capturedMode=*engine::modes::Manager_Field<void*,0x38>(); auto* players=static_cast<Player_List_ZV*>(self);
 for(std::int32_t i=0;i<players->Count;++i) {
  auto* player=players->Players[i]; if(!player || !player->Faction || !player->Faction->Enabled) continue;
  auto* faction=player->Faction;
  auto spawn=[&](Weapon_Type_ZV* type) {
   if(!type || type->Index<0) return;
   Debug_Printf("Setting space special weapon %d '%s' at object '%s' for player %S(%s)\012",type->Index,type->Name.c_str(),source ? source->Type->Name.c_str() : reimpl::at<char>(0x14085b6e0),player->Name.c_str(),faction->Name.c_str());
   void* value=Create_Object_ZI((*engine::modes::Manager_Field<Mode_Registry_ZV*,0x38>())->Registry,type,player->Id,&position,&facing,1,0);
   Register_Stacked_Object_ZJ(capturedMode,value);
  };
  spawn(faction->First); spawn(faction->Second);
 }
}
REIMPL_REPLACE(0x140293d60,leaf::Create_Player_Space_Weapons_ZV);
}

#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_zn/leaf_api_zn.hpp"
namespace {
struct Buff_Record_ZV { std::uint64_t Key; void* Type; }; FIELD(Buff_Record_ZV,Type,8);
struct Buff_Ability_ZV { std::uint8_t Pad[0x70]; Buff_Record_ZV* Records; std::int32_t Count;
 std::uint8_t Pad7c[0xfc]; game_stl::String Name; std::uint8_t Allies; };
FIELD(Buff_Ability_ZV,Records,0x70); FIELD(Buff_Ability_ZV,Count,0x78); FIELD(Buff_Ability_ZV,Name,0x178); FIELD(Buff_Ability_ZV,Allies,0x198);
void* Heap_ZV() { return (*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(); }
void* Heap_Allocate_ZV(std::uint64_t bytes) { return (*reimpl::at<void*(*)(void*,std::uint32_t,std::uint64_t)>(reimpl::Import::KERNEL32_HeapAlloc))(Heap_ZV(),0,bytes); }
void Heap_Free_ZV(void* value) { (*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(Heap_ZV(),0,value); }
}
namespace leaf {
std::uint8_t Apply_Player_Buffs_ZV(void* self,void* object,std::uint8_t enabled) {
 if(!object) return 0; void* player=Player_ZV(static_cast<Object_Owner_ZV*>(object)->Owner); if(!player) return 0;
 auto* ability=static_cast<Buff_Ability_ZV*>(self); void** players=nullptr; std::int32_t count=0,capacity=0;
 // Local capacity's high bit is initialized and preserved: only process-heap allocation paths are reachable.
 if(ability->Allies==1) {
  auto* all=::players::Primary_Field<game_stl::Vector<void*>>();
  for(std::int32_t i=0;i<static_cast<std::int32_t>(all->size());++i) {
   void* candidate=Player_ZV(i); if(!Flag_Table_Is_Clear_For_Entry(player,candidate)) continue;
   if(count>=capacity) {
    const auto grown=capacity+(capacity/10<10 ? 10 : capacity/10);
    if(!grown) { if(players) Heap_Free_ZV(players); players=nullptr; capacity=0; count=0; }
    else if(!players) { players=static_cast<void**>(Heap_Allocate_ZV(static_cast<std::uint64_t>(grown)*8)); capacity=grown; count=0; }
    else {
     players=static_cast<void**>((*reimpl::at<void*(*)(void*,std::uint32_t,void*,std::uint64_t)>(reimpl::Import::KERNEL32_HeapReAlloc))(Heap_ZV(),0,players,static_cast<std::uint64_t>(grown)*8));
     capacity=grown; if(count>grown) count=grown;
    }
   }
   players[count++]=candidate;
  }
 } else { players=static_cast<void**>(Heap_Allocate_ZV(0x50)); count=1; players[0]=player; }
 std::uint8_t result=0;
 for(std::int32_t i=0;i<count;++i) {
  player=players[i]; if(!player) continue;
  for(std::int32_t j=0;j<ability->Count;++j) {
   void* type=ability->Records[j].Type; if(!type) continue;
   game_stl::String name; game_stl::Construct_Empty(&name); const char* text=ability->Name.c_str();
   Assign_String_TA(&name,text,std::strlen(text));
   result|=static_cast<std::uint8_t>(Set_Type_Special_Ability_ZM(player,type,&name,enabled^1)); game_stl::Tidy(&name);
  }
 }
 if(result==1) Apply_Effect_To_Two_Objects_CG(self,object,nullptr);
 if(players) Heap_Free_ZV(players); return result;
}
REIMPL_REPLACE(0x1406f8fb0,leaf::Apply_Player_Buffs_ZV);
void Open_Battle_End_Dialog_ZV(void* self) {
 void* gui=engine::ui::Primary_GUI_Field<void,0>(); auto* dialog=&engine::ui::Battle_End().Dialog;
 if(engine::ui::Dialog_Activity().Battle_End==1 && engine::ui::Find_Visible_Dialog_By_Id(gui,*dialog)) return;
 void* mode=*engine::modes::Manager_Field<void*,0x38>(); if(!mode) return;
 // signature from call sites 140088097/140088413: GameMode slot 28, RCX only, EAX mode id.
 if(Slot_ZV<std::int32_t(*)(void*)>(mode,28)(mode)!=0 || *engine::modes::Manager_Field<std::uint8_t,0xf0>()==1) return;
 engine::ui::Battle_End().Forced=0; engine::ui::Battle_End().Mode=*engine::modes::Manager_Field<std::uint32_t,0x18>();
 engine::ui::Battle_End().Continue_Vote=0; engine::ui::Battle_End().Results=self;
 game_stl::String name; name.Pointer=static_cast<char*>(game_stl::Game_New(0x20)); name.Size=0x15; name.Capacity=0x1f;
 std::memcpy(name.Pointer,"IDD_BATTLE_END_DIALOG",0x15); name.Pointer[0x15]=0;
 *dialog=Create_Named_Dialog_UZ(gui,&name,reinterpret_cast<void*>(&leaf::Process_Battle_End_Event_ACS),9,1,::engine::constants::Scalar_One,0); game_stl::Tidy(&name);
 if(!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>()) && *engine::modes::Manager_Field<std::int32_t,0x2c>()<=0)
  reimpl::original<std::int32_t(*)(void*)>(0x14028bb80)(engine::modes::Manager_Field<void,0x0>());
 const char* names[]={"IDC_SAVE_REPLAY_BUTTON","IDC_DIALOG_CLOSE_BUTTON","IDC_LAND_INVADE_BUTTON","IDC_STATIC_BOUNTY"};
 const std::uint64_t lengths[]={0x16,0x17,0x16,0x11};
 for(std::size_t i=0;i<4;++i) {
  name.Pointer=static_cast<char*>(game_stl::Game_New(0x20)); name.Size=lengths[i]; name.Capacity=0x1f;
  std::memcpy(name.Pointer,names[i],lengths[i]); name.Pointer[lengths[i]]=0;
  Set_Gadget_Visible_NY(gui,static_cast<std::int32_t>(*dialog),reinterpret_cast<const std::string*>(&name),0); game_stl::Tidy(&name);
 }
 mode=*engine::modes::Manager_Field<void*,0x38>();
 const auto modeId=mode ? Slot_ZV<std::int32_t(*)(void*)>(mode,28)(mode) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
 const auto populated=Populate_Battle_Summary_ZN(modeId,-1,*static_cast<void**>(engine::ui::Battle_End().Results));
 void* playback=*(populated==1 ? audio::Audio_Constants_Field<void*,0xe8>() : audio::Audio_Constants_Field<void*,0x110>());
 if(playback) Queue_Playback_TX(audio::Music_Field<void,0x0>(),playback,0x10,0,0);
 *audio::Saved_Music_Kind_Field<std::uint32_t>()=*audio::Music_Field<std::uint32_t,0xc>(); *engine::modes::Manager_Field<std::uint8_t,0x1e1>()=1;
 *audio::Saved_Music_Event_Field<void*>()=Get_First_Playback_Sequence(audio::Music_Field<void,0x0>()); engine::ui::Dialog_Activity().Battle_End=1;
}
REIMPL_REPLACE(0x140088050,leaf::Open_Battle_End_Dialog_ZV);
}

#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
namespace {
bool Lua_Type_ZV(luascript::LuaVar* value,std::uintptr_t type) {
 if(!value) return false;
 for(auto* info=value->Get_Type_Info();info;info=info->Parent) if(engine::lua::Type_Matches(info,type)) return true;
 return false;
}
struct Special_Type_ZV { std::uint8_t Pad[0x1e]; std::uint8_t Space; std::uint8_t Pad1f[0x1dc5]; std::int32_t Index; };
FIELD(Special_Type_ZV,Space,0x1e); FIELD(Special_Type_ZV,Index,0x1de4);
}
namespace leaf {
void* Spawn_Special_Weapon_ZV(void*,void* script,void* args) {
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 1406aa7b8: slot 28, RCX mode, EAX id. RDX script/R8 args remain entry parameters.
 const auto modeId=mode ? Slot_ZV<std::int32_t(*)(void*,void*,void*)>(mode,28)(mode,script,args) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
 if(modeId!=2) { Script_Error_VR(script,reimpl::at<char>(0x1408bd4f0)); return nullptr; }
 auto* parameters=static_cast<luascript::LuaTable*>(args);
 if(parameters->Value.size()!=2) { Script_Error_VR(script,reimpl::at<char>(0x1408bd540),parameters->Value.size()); return nullptr; }
 auto* string=parameters->Value.First[0];
 if(!Lua_Type_ZV(string,0x140a157d0)) { Script_Error_VR(script,reimpl::at<char>(0x1408bd590)); return nullptr; }
 string->AddRef(); auto* name=&static_cast<luascript::LuaString*>(string)->Value;
 auto* type=static_cast<Special_Type_ZV*>(Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(name)));
 if(!type) { Script_Error_VR(script,reimpl::at<char>(0x1408bd5e0),name->c_str()); string->Release(); return nullptr; }
 if(!type->Space) { Script_Error_VR(script,reimpl::at<char>(0x1408bd630),name->c_str()); string->Release(); return nullptr; }
 if(type->Index<0) { Script_Error_VR(script,reimpl::at<char>(0x1408bd6a0),name->c_str(),type->Index); string->Release(); return nullptr; }
 auto* wrapper=parameters->Value.First[1];
 if(!Lua_Type_ZV(wrapper,0x140a44260)) { Script_Error_VR(script,reimpl::at<char>(0x1408bd710)); string->Release(); return nullptr; }
 wrapper->AddRef(); auto* player=reinterpret_cast<Weapon_Player_ZV*>(tiny::Get_Qword_Field<0x28>(wrapper));
 luascript::LuaTable* result=nullptr;
 if(!player) Script_Error_VR(script,reimpl::at<char>(0x1408bd760));
 else {
  Position_ZV zero{};
  auto* found=static_cast<Pointer_Array_ZV*>(Filter_Objects_KX((*engine::modes::Manager_Field<Mode_Registry_ZV*,0x38>())->Registry,99,-1,-1,&zero.X,0.0f,0x7fffffff,-1));
  if(!found->Count) Script_Error_VR(script,reimpl::at<char>(0x1408bd7d0));
  else if(auto* source=static_cast<Weapon_Source_ZV*>(found->Data[0])) {
   Position_ZV position=source->Position,facing=source->Facing;
   void* object=Create_Object_ZI((*engine::modes::Manager_Field<Mode_Registry_ZV*,0x38>())->Registry,type,player->Id,&position,&facing,1,0);
   if(object) {
    Register_Stacked_Object_ZJ(*engine::modes::Manager_Field<void*,0x38>(),object);
    auto* value=static_cast<luascript::LuaVar*>(Wrap_Game_Object_RP(object,script,1));
    if(value) { result=luascript::Alloc_Lua_Table(); luascript::Push(result,value); }
   }
  }
 }
 wrapper->Release(); string->Release(); return result;
}
REIMPL_REPLACE(0x1406aa790,leaf::Spawn_Special_Weapon_ZV);
}

#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
namespace {
struct Event_Array_ZV { void** VTable; std::uint8_t Pad08[8]; void** Data; std::int32_t Count; }; FIELD(Event_Array_ZV,Data,0x10); FIELD(Event_Array_ZV,Count,0x18);
struct Event_Observer_ZV { std::uint8_t Pad[0x10]; std::int32_t Remaining; std::uint8_t Pad14[4]; luascript::LuaTable* Results; void* Script; };
FIELD(Event_Observer_ZV,Remaining,0x10); FIELD(Event_Observer_ZV,Results,0x18); FIELD(Event_Observer_ZV,Script,0x20);
struct Task_Event_ZV { std::uint8_t Pad[0xf0]; void* Plan; }; FIELD(Task_Event_ZV,Plan,0xf0);
struct Task_Plan_ZV { std::uint8_t Pad[0x88]; void* Manager; }; FIELD(Task_Plan_ZV,Manager,0x88);
struct Task_Manager_ZV { std::uint8_t Pad[0x68]; void* Force; }; FIELD(Task_Manager_ZV,Force,0x68);
struct Player_AI_ZV { std::uint8_t Pad[0x360]; void* AI; }; FIELD(Player_AI_ZV,AI,0x360);
struct AI_Table_Value_ZV { std::uint8_t Pad[0x38]; void* Receiver; }; FIELD(AI_Table_Value_ZV,Receiver,0x38);
struct AI_Table_Object_ZV { std::uint8_t Pad[0x50]; AI_Table_Value_ZV* Data; }; FIELD(AI_Table_Object_ZV,Data,0x50);
}
namespace leaf {
void Receive_Object_Array_ZV(void* self,void* generator,std::uintptr_t,void* event) {
 void* base=static_cast<std::uint8_t*>(self)-0x30;
 Find_Dword_Key_Or_Return_Self_JZ(Signal_Dispatcher_ZV(),generator,base ? self : nullptr,0x19);
 if(!event) return;
 // signature from call site 1406a148c: event slot 0, RCX only, type-record pointer result.
 auto* info=Slot_ZV<const luascript::LuaVarTypeInfo*(*)(void*)>(event,0)(event);
 while(info && !engine::lua::Type_Matches(info,0x140a2bf10)) info=info->Parent;
 if(!info) return;
 auto* observer=static_cast<Event_Observer_ZV*>(self); --observer->Remaining;
 auto* task=static_cast<luascript::LuaVar*>(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(base)));
 auto* values=static_cast<Event_Array_ZV*>(event);
 if(Lua_Type_ZV(task,0x140a441e0)) {
  struct Epoch_ZV { std::uint8_t Pad[0xd4]; std::int32_t Value; }; FIELD(Epoch_ZV,Value,0xd4);
  auto** blocks=reinterpret_cast<Epoch_ZV**>(__readgsqword(0x58)); auto* guard=reimpl::at<std::int32_t>(0x140b3a300);
  if(*guard>blocks[*reimpl::at<std::uint32_t>(0x140b3b9a0)]->Value) {
   reimpl::call<void>(0x14076a054,guard);
   if(*guard==-1) { reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(0x1407f84a0)); reimpl::call<void>(0x140769ff4,guard); }
  }
  auto* seen=reimpl::at<game_stl::Vector<void*>>(0x140b3a2e8); if(seen->size()) seen->Last=seen->First;
  for(std::int32_t i=0;i<values->Count;++i) {
   auto* object=static_cast<Ability_Object_ZV*>(values->Data[i]); if(!object) continue;
   if(object->Container) {
    object=object->Container; bool duplicate=false;
    for(std::uint32_t j=0;j<seen->size();++j) if(seen->First[j]==object) { duplicate=true; break; }
    if(duplicate) continue;
   }
   auto* taskView=reinterpret_cast<Task_Event_ZV*>(task);
   auto* wrapped=static_cast<luascript::LuaVar*>(Wrap_Game_Object_RP(object,reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(taskView->Plan)),1));
   luascript::LuaTable* arguments=nullptr;
   if(wrapped) { arguments=luascript::Alloc_Lua_Table(); luascript::Push(arguments,wrapped); if(arguments) arguments->AddRef(); }
   void* context=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(taskView->Plan));
   // signature from call site 1406a1742: TaskForce slot 20, RCX task/RDX context/R8 argument table.
   Slot_ZV<void(*)(void*,void*,void*)>(task,20)(task,context,arguments);
   void* value=object;
   if(seen->Last==seen->End) Insert_Qword_Vector_TB(seen,seen->Last,reinterpret_cast<const std::uint64_t*>(&value)); else { *seen->Last=value; ++seen->Last; }
   auto* plan=static_cast<Task_Plan_ZV*>(taskView->Plan);
   Attach_Object_To_Task_Force_ZP(static_cast<Task_Manager_ZV*>(plan->Manager)->Force,object);
   Queue_Sole_Reference_UQ(&arguments,0,0,0); if(arguments) arguments->Release();
  }
  return;
 }
 if(!observer->Results) {
  auto* table=luascript::Alloc_Lua_Table();
  if(observer->Results!=table) { if(observer->Results) observer->Results->Release(); observer->Results=table; if(table) table->AddRef(); }
 }
 for(std::int32_t i=0;i<values->Count;++i) {
  auto* object=static_cast<Ability_Object_ZV*>(values->Data[i]); if(!object) continue;
  if(gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(object))) object=object->Container;
  std::uint32_t j=0;
  for(;static_cast<std::int32_t>(j)<static_cast<std::int32_t>(observer->Results->Value.size());++j) {
   auto* wrapper=observer->Results->Value.First[j];
   if(Lua_Type_ZV(wrapper,0x140a43b18) && ::engine::lua::Wrapped_Object_Value<void*>(wrapper)==object) break;
  }
  if(j!=observer->Results->Value.size()) continue;
  auto* wrapper=static_cast<luascript::LuaVar*>(Wrap_Game_Object_RP(object,observer->Script,1)); luascript::Push(observer->Results,wrapper);
  auto* player=static_cast<Player_AI_ZV*>(Player_ZV(object->Owner));
  if(player->AI) {
   void* iterator; auto** found=static_cast<AI_Table_Object_ZV**>(Find_Element_Iterator_By_Key_Entry(player->AI,&iterator,reinterpret_cast<std::uint64_t>(*engine::modes::Manager_Field<void*,0x38>())));
   // The original loads +0x50 from the object's first qword, then +0x38 from that record.
   auto* table=*reinterpret_cast<AI_Table_Object_ZV**>(*found); void* receiver=table->Data->Receiver;
   // signature from call site 1406a18b5: slot 20, RCX receiver/RDX object.
   Slot_ZV<void(*)(void*,void*)>(receiver,20)(receiver,object);
  }
 }
}
REIMPL_REPLACE(0x1406a1440,leaf::Receive_Object_Array_ZV);
}

#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_ui/leaf_api_ui.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_xc/leaf_api_xc.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
namespace {
struct Plan_Definition_ZV { std::uint8_t Pad[0x28]; game_stl::Vector<void*> Groups; game_stl::String ScriptName;
 std::uint8_t Pad60[0x4c]; float Budget; };
FIELD(Plan_Definition_ZV,Groups,0x28); FIELD(Plan_Definition_ZV,ScriptName,0x40); FIELD(Plan_Definition_ZV,Budget,0xac);
struct Plan_Context_ZV { std::uint8_t Pad[0x20]; void* Owner; std::uint8_t Pad28[0x28]; Plan_Definition_ZV* Definition; };
FIELD(Plan_Context_ZV,Owner,0x20); FIELD(Plan_Context_ZV,Definition,0x50);
struct Plan_Owner_ZV { std::uint8_t Pad[0x58]; void* Target; std::uint8_t Pad60[8]; void* Records; };
FIELD(Plan_Owner_ZV,Target,0x58); FIELD(Plan_Owner_ZV,Records,0x68);
struct AI_Plan_ZV { std::uint8_t Pad[0x48]; luascript::LuaVar* Script; luascript::LuaVar* Target; void* Player;
 Plan_Definition_ZV* Definition; game_stl::Vector<luascript::LuaVar*> Groups; std::uint8_t Flag80;
 std::uint8_t Pad81[7]; Plan_Owner_ZV* Owner; void* Linked; std::uint8_t Flag98; std::uint8_t Pad99[7]; luascript::LuaVar* Budget; };
FIELD(AI_Plan_ZV,Script,0x48); FIELD(AI_Plan_ZV,Target,0x50); FIELD(AI_Plan_ZV,Player,0x58); FIELD(AI_Plan_ZV,Definition,0x60);
FIELD(AI_Plan_ZV,Groups,0x68); FIELD(AI_Plan_ZV,Flag80,0x80); FIELD(AI_Plan_ZV,Owner,0x88); FIELD(AI_Plan_ZV,Linked,0x90); FIELD(AI_Plan_ZV,Flag98,0x98); FIELD(AI_Plan_ZV,Budget,0xa0);
struct Script_Flag_ZV { std::uint8_t Pad[0x122]; std::uint8_t BaseDefinitions; }; FIELD(Script_Flag_ZV,BaseDefinitions,0x122);
struct Budget_Wrapper_ZV { std::uint8_t Pad[0x20]; std::uint32_t Kind; std::uint32_t Padding; void* Plan; };
FIELD(Budget_Wrapper_ZV,Kind,0x20); FIELD(Budget_Wrapper_ZV,Plan,0x28);
struct Group_Definition_ZV { std::uint8_t Pad[0x28]; game_stl::String Name; }; FIELD(Group_Definition_ZV,Name,0x28);
struct Group_Thread_ZV { std::uint8_t Pad[0xf8]; std::int32_t Thread; std::uint8_t PadFc[4]; void* Record; };
FIELD(Group_Thread_ZV,Thread,0xf8); FIELD(Group_Thread_ZV,Record,0x100);
void Assign_Lua_Reference_ZV(luascript::LuaVar*& destination,luascript::LuaVar* source) {
 if(destination==source) return; if(destination) destination->Release(); destination=source; if(source) source->AddRef();
}
}
namespace leaf {
std::uint32_t Initialize_AI_Plan_ZV(void* self,void* input) {
 auto* plan=static_cast<AI_Plan_ZV*>(self); auto* context=static_cast<Plan_Context_ZV*>(input);
 void* storage=game_stl::Game_New(0x10); plan->Linked=storage ? Construct_Linked_Owner_SE(storage,self) : nullptr;
 auto* definition=context->Definition; plan->Definition=definition; void* acquired;
 auto** result=Acquire_Pooled_Lua_Script_ZM(&acquired,&definition->ScriptName,0);
 // 1405f711b reloads the acquired reference after releasing the old script.
 if(plan->Script!=*result) {
  if(plan->Script) plan->Script->Release(); plan->Script=static_cast<luascript::LuaVar*>(*result);
  if(plan->Script) plan->Script->AddRef();
 }
 if(acquired) static_cast<luascript::LuaVar*>(acquired)->Release();
 if(!plan->Script) return 0;
 void* object=nullptr; auto* location=static_cast<luascript::LuaVar*>(nullptr);
 auto* owner=static_cast<Plan_Owner_ZV*>(context->Owner);
 if(owner->Target) {
  // signature from call site 1405f7159: slot 6, RCX target, pointer result.
  object=Slot_ZV<void*(*)(void*)>(owner->Target,6)(owner->Target);
  location=static_cast<luascript::LuaVar*>(Get_Target_Location_Wrapper_XU(static_cast<Plan_Owner_ZV*>(context->Owner)->Target,plan->Script,1));
  if(location) location->AddRef();
  if(object) {
   auto* signal=&static_cast<Signal_Object_ZV*>(object)->Signal;
   Attach_Signal_If_Present_QP(Signal_Dispatcher_ZV(),signal,self,0x1a);
   Attach_Signal_If_Present_QP(Signal_Dispatcher_ZV(),signal,self,0x10);
  }
 }
 Assign_Lua_Reference_ZV(plan->Target,static_cast<luascript::LuaVar*>(Wrap_Game_Object_RP(object,plan->Script,1)));
 plan->Owner=static_cast<Plan_Owner_ZV*>(context->Owner); Register_Script_Builtins_XB(plan->Script); Register_Game_Lua_Commands_XC(plan->Script);
 if(reinterpret_cast<Script_Flag_ZV*>(plan->Script)->BaseDefinitions) {
  void* temporary; Invoke_Named_Callback_YW(plan->Script,&temporary,engine::lua::callback_names::Base_Definitions,nullptr,0);
  if(temporary) static_cast<luascript::LuaVar*>(temporary)->Release();
 }
 Forward_Object58_Two_Pointers_Entry(plan->Script,plan->Target,const_cast<char*>("Target"));
 if(location) Forward_Object58_Two_Pointers_Entry(plan->Script,location,const_cast<char*>("AITarget"));
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 1405f727a: GameMode slot 30, RCX only, AL predicate.
 if(!Slot_ZV<bool(*)(void*)>(mode,30)(mode)) {
  reimpl::original<void(*)(void*,float)>(0x140691950)(plan->Owner,plan->Definition->Budget);
  auto* budget=static_cast<luascript::LuaVar*>(engine::lua::New_Budget_Wrapper(0x80e));
  reinterpret_cast<Budget_Wrapper_ZV*>(budget)->Kind=0x80e; Assign_Lua_Reference_ZV(plan->Budget,budget);
  reinterpret_cast<Budget_Wrapper_ZV*>(plan->Budget)->Plan=self;
  Forward_Object58_Two_Pointers_Entry(plan->Script,plan->Budget,const_cast<char*>("Budget"));
 }
 std::uint32_t i=0;
 for(;static_cast<std::int32_t>(i)<static_cast<std::int32_t>(definition->Groups.size());++i) {
  auto* groupDefinition=static_cast<Group_Definition_ZV*>(definition->Groups.First[i]);
  auto* group=static_cast<luascript::LuaVar*>(Create_Target_Group_YZ(groupDefinition,self,input)); if(!group) continue;
  if(plan->Owner->Records) reinterpret_cast<Group_Thread_ZV*>(group)->Record=Query_AI_Plan_Record_CW(plan->Owner->Records,static_cast<std::int32_t>(i));
  group->AddRef();
  if(plan->Groups.Last==plan->Groups.End) reimpl::original<void(*)(void*,void*,void*)>(0x140045680)(&plan->Groups,plan->Groups.Last,&group);
  else { *plan->Groups.Last=group; group->AddRef(); ++plan->Groups.Last; }
  group->Release();
  Forward_Object58_Two_Pointers_Entry(plan->Script,group,const_cast<char*>(groupDefinition->Name.c_str()));
  Forward_Object58_Two_Pointers_Entry(plan->Script,plan->Player,const_cast<char*>(engine::lua::binding_names::PlayerObject));
  game_stl::String thread; game_stl::Construct_Empty(&thread); thread.Size=7; std::memcpy(thread.Buffer,engine::lua::callback_names::Thread_Suffix,7); thread.Buffer[7]=0;
  const auto length=groupDefinition->Name.Size; const char* text=groupDefinition->Name.c_str(); game_stl::String* inserted;
  if(length<=8) { thread.Size=length+7; std::memmove(thread.Buffer+length,thread.Buffer,8); std::memmove(thread.Buffer,text,static_cast<std::size_t>(length)); inserted=&thread; }
  else inserted=reimpl::original<game_stl::String*(*)(game_stl::String*,std::uint64_t,std::uint64_t,std::uint64_t,const char*,std::uint64_t)>(0x140057d10)(&thread,length,0,0,text,length);
  game_stl::String name=*inserted; game_stl::Construct_Empty(inserted); game_stl::Tidy(&thread);
  const auto threadId=Create_Script_Thread_YV(plan->Script,name.c_str(),nullptr,0); game_stl::Tidy(&name);
  if(threadId==-1) {
   // The script global is already published but the plan drops this group.
   auto* last=*(plan->Groups.Last-1);
   engine::ai::Retire_Plan_Task_Force(last,plan);
   if(last) last->Release();
   --plan->Groups.Last;
  }
  else { reinterpret_cast<Group_Thread_ZV*>(group)->Thread=threadId; Load_Named_Script_Objects_UI(plan->Linked,group); }
 }
 if(location) location->Release(); return static_cast<std::int32_t>(i)>0;
}
REIMPL_REPLACE(0x1405f7090,leaf::Initialize_AI_Plan_ZV);
}

#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/leaf/leaf_og/leaf_api_og.hpp"
#include "game/leaf/leaf_pd/leaf_api_pd.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
namespace {
struct Save_List_Node_ZV { Save_List_Node_ZV *Next,*Prev; std::uint32_t Id; std::uint8_t Flag; };
FIELD(Save_List_Node_ZV,Id,0x10); FIELD(Save_List_Node_ZV,Flag,0x14);
struct Save_List_ZV { void* Proxy; Save_List_Node_ZV* Head; std::uint64_t Count; }; FIELD(Save_List_ZV,Head,8);
struct Save_Unit_ZV { std::uint8_t Pad[0x11c]; std::uint32_t Id; }; FIELD(Save_Unit_ZV,Id,0x11c);
struct Save_Player_Target_ZV { std::uint8_t Pad[0x50]; std::uint8_t Enabled; }; FIELD(Save_Player_Target_ZV,Enabled,0x50);
// GameModeClass fields serialized by 140362f60.
struct Save_Mode_ZV {
 void** VTable;
 std::uint8_t Pad8[0x4];
 std::uint32_t Id;
 std::uint32_t Value;
 std::uint8_t Pad14[0x4];
 void* Manager;
 std::uint8_t Pad20[0x8];
 void* Settings;
 void* Reference;
 void* Grid;
 void* Bombardment;
 std::uint8_t Pad48[0x8];
 game_stl::String Name;
 std::uint8_t Pad70[0x28];
 std::uint8_t Flag98;
 std::uint8_t Flag99;
 std::uint8_t Pad9a[0x2];
 std::uint32_t State;
 std::uint8_t Story[0xf8];
 Save_Player_Target_ZV** Targets;
 std::uint8_t Pad1a0[0x40];
 Pointer_Array_ZV* Arrays;
 std::int32_t ArrayCount;
 std::uint8_t Pad1ec[0x4];
 void* Groups;
 std::uint32_t GroupValue;
 std::uint8_t Pad1fc[0x38];
 std::uint32_t Value234;
 Save_List_ZV List;
 std::uint8_t Pad250[0x28];
 std::uint8_t Flag278;
 std::uint8_t Pad279[0xf];
 Position_ZV* Positions;
 std::int32_t PositionCount;
 std::uint8_t Pad294[0xc];
 void* Model;
 Save_Unit_ZV* Unit;
 std::uint8_t Pad2b0[0xc];
 std::uint32_t Value2bc;
 std::uint32_t Value2c0;
 std::uint32_t Value2c4;
 std::uint32_t Value2c8;
 std::uint8_t Pad2cc[0x3];
 std::uint8_t Flag2cf;
 std::uint8_t Flag2d0;
 std::uint8_t Flag2d1;
 std::uint8_t Pad2d2[0x2];
 std::uint32_t Value2d4;
 std::uint8_t Pad2d8[0x28];
 game_stl::String Name300;
};
FIELD(Save_Mode_ZV,VTable,0x0);
FIELD(Save_Mode_ZV,Id,0xc);
FIELD(Save_Mode_ZV,Value,0x10);
FIELD(Save_Mode_ZV,Manager,0x18);
FIELD(Save_Mode_ZV,Settings,0x28);
FIELD(Save_Mode_ZV,Reference,0x30);
FIELD(Save_Mode_ZV,Grid,0x38);
FIELD(Save_Mode_ZV,Bombardment,0x40);
FIELD(Save_Mode_ZV,Name,0x50);
FIELD(Save_Mode_ZV,Flag98,0x98);
FIELD(Save_Mode_ZV,Flag99,0x99);
FIELD(Save_Mode_ZV,State,0x9c);
FIELD(Save_Mode_ZV,Story,0xa0);
FIELD(Save_Mode_ZV,Targets,0x198);
FIELD(Save_Mode_ZV,Arrays,0x1e0);
FIELD(Save_Mode_ZV,ArrayCount,0x1e8);
FIELD(Save_Mode_ZV,Groups,0x1f0);
FIELD(Save_Mode_ZV,GroupValue,0x1f8);
FIELD(Save_Mode_ZV,Value234,0x234);
FIELD(Save_Mode_ZV,List,0x238);
FIELD(Save_Mode_ZV,Flag278,0x278);
FIELD(Save_Mode_ZV,Positions,0x288);
FIELD(Save_Mode_ZV,PositionCount,0x290);
FIELD(Save_Mode_ZV,Model,0x2a0);
FIELD(Save_Mode_ZV,Unit,0x2a8);
FIELD(Save_Mode_ZV,Value2bc,0x2bc);
FIELD(Save_Mode_ZV,Value2c0,0x2c0);
FIELD(Save_Mode_ZV,Value2c4,0x2c4);
FIELD(Save_Mode_ZV,Value2c8,0x2c8);
FIELD(Save_Mode_ZV,Flag2cf,0x2cf);
FIELD(Save_Mode_ZV,Flag2d0,0x2d0);
FIELD(Save_Mode_ZV,Flag2d1,0x2d1);
FIELD(Save_Mode_ZV,Value2d4,0x2d4);
FIELD(Save_Mode_ZV,Name300,0x300);
}
namespace leaf {
std::uint8_t Save_Game_Mode_ZV(void* self,void* output,std::uint8_t componentOnly) {
 auto* mode=static_cast<Save_Mode_ZV*>(self); auto* writer=static_cast<ChunkWriterClass*>(output);
 const auto arrayCount=mode->ArrayCount; std::uint32_t ok=writer->Begin_Chunk(0)&1;
 auto mini=[&](std::uint8_t id,const void* value,std::int32_t size) {
  ok&=static_cast<std::uint32_t>(writer->Begin_Micro_Chunk(id)); ok&=static_cast<std::uint32_t>(writer->Write(value,size,nullptr)); ok&=static_cast<std::uint32_t>(writer->End_Micro_Chunk());
 };
 auto text=[&](std::uint8_t id,const game_stl::String& value) {
  ok&=static_cast<std::uint32_t>(writer->Begin_Micro_Chunk(id)); ok&=static_cast<std::uint32_t>(writer->Write_String(value.c_str(),nullptr)); ok&=static_cast<std::uint32_t>(writer->End_Micro_Chunk());
 };
 if(!componentOnly) {
  text(6,mode->Name); mini(7,&mode->GroupValue,4); mini(0,&mode->Id,4);
  mini(3,&mode->Flag98,1); mini(4,&mode->Flag99,1); mini(5,&mode->Value,4);
  mini(0x11,&mode->Value2bc,4); mini(0x12,&mode->Value2c0,4); mini(0x13,&mode->Value2c4,4); mini(0x14,&mode->Value2c8,4);
  mini(8,&mode->Value234,4); mini(9,&mode->Flag278,1); mini(10,&mode->Flag2d0,1); mini(11,&mode->Flag2cf,1); mini(12,&mode->Value2d4,4);
  const std::uint32_t unit=mode->Unit ? mode->Unit->Id : 0; mini(13,&unit,4); mini(14,&mode->Flag2d1,1); mini(0x15,&arrayCount,4); text(0x16,mode->Name300);
  // signature from call site 140363390: GameMode slot 30, RCX only, AL predicate.
  if(Slot_ZV<std::uint8_t(*)(void*)>(self,30)(self)==1) {
   const auto count=static_cast<std::int32_t>(::players::Primary_Field<game_stl::Vector<void*>>()->size());
   for(std::int32_t i=0;i<count;++i) {
    auto* player=static_cast<Weapon_Player_ZV*>(Player_ZV(i)); if(!player) continue;
    const auto id=player->Id; auto* target=mode->Targets[id]; if(target && target->Enabled==1) mini(0x17,&id,4);
   }
   for(std::int32_t i=0;i<mode->PositionCount;++i) mini(0x18,&mode->Positions[i],12);
  }
 }
 writer->End_Chunk();
 if(mode->Manager) { ok&=static_cast<std::uint32_t>(writer->Begin_Chunk(1)); ok&=static_cast<std::uint32_t>(static_cast<std::uint8_t>(Save_Manager_Objects_ZR(mode->Manager,writer,componentOnly,0))); writer->End_Chunk(); }
 ok&=static_cast<std::uint32_t>(writer->Begin_Chunk(8));
 // signature from call site 1403634e4: GameMode slot 16, RCX/RDX writer/R8D flag, AL success.
 ok&=static_cast<std::uint32_t>(Slot_ZV<std::uint8_t(*)(void*,void*,std::uint32_t)>(self,16)(self,writer,componentOnly)); ok&=static_cast<std::uint32_t>(writer->End_Chunk());
 if(componentOnly) return static_cast<std::uint8_t>(ok);
 // signature from call sites 140363511/140363532: GameMode slot 61, RCX only, pointer result.
 if(Slot_ZV<void*(*)(void*)>(self,61)(self)) {
  ok&=static_cast<std::uint32_t>(writer->Begin_Chunk(0x12)); void* properties=Slot_ZV<void*(*)(void*)>(self,61)(self);
  ok&=static_cast<std::uint32_t>(Save_Properties_PZ(properties,writer)); writer->End_Chunk();
 }
 if(mode->Settings) { ok&=static_cast<std::uint32_t>(writer->Begin_Chunk(2)); ok&=static_cast<std::uint32_t>(Save_Named_Record_Settings_LS(mode->Settings,writer)); writer->End_Chunk(); }
 if(mode->Reference) {
  // signature from call sites 140363588/14036359d: slots 6/7, RCX reference, AL predicate.
  std::uint32_t id=0;
  if(Slot_ZV<std::uint8_t(*)(void*)>(mode->Reference,6)(mode->Reference)==1) id=9;
  else if(Slot_ZV<std::uint8_t(*)(void*)>(mode->Reference,7)(mode->Reference)==1) id=10;
  if(id) { ok&=static_cast<std::uint32_t>(writer->Begin_Chunk(id)); ok&=static_cast<std::uint32_t>(Save_Reference_Settings_LS(mode->Reference,writer)); writer->End_Chunk(); }
 }
 if(mode->Grid) { ok&=static_cast<std::uint32_t>(writer->Begin_Chunk(11)); ok&=static_cast<std::uint32_t>(static_cast<std::uint8_t>(Save_Grid_Records_OO(mode->Grid,writer))); writer->End_Chunk(); }
 if(mode->Bombardment) { ok&=static_cast<std::uint32_t>(writer->Begin_Chunk(0x15)); ok&=static_cast<std::uint32_t>(static_cast<std::uint8_t>(Save_Planetary_Bombardment_OG(mode->Bombardment,writer))); writer->End_Chunk(); }
 ok&=static_cast<std::uint32_t>(writer->Begin_Chunk(3)); ok&=static_cast<std::uint32_t>(reimpl::original<std::uint8_t(*)(void*,void*)>(0x140490520)(&mode->State,writer)); writer->End_Chunk();
 ok&=static_cast<std::uint32_t>(writer->Begin_Chunk(4)); ok&=static_cast<std::uint32_t>(Save_Story_State_ZO(mode->Story,writer)); writer->End_Chunk();
 // signature from call sites 140363681/140363972: GameMode slot 28, RCX only, EAX id.
 if(Slot_ZV<std::int32_t(*)(void*)>(self,28)(self)==0) { ok&=static_cast<std::uint32_t>(writer->Begin_Chunk(13)); ok&=static_cast<std::uint32_t>(Write_Global_Build_Tasks_KM(writer)); ok&=static_cast<std::uint32_t>(writer->End_Chunk()); }
 // signature from call sites 1403636b5/1403636f2/14036372f: GameMode slots 69/70/71, RCX only, pointer result.
 void* system=Slot_ZV<void*(*)(void*)>(self,69)(self);
 if(system) { ok&=static_cast<std::uint32_t>(writer->Begin_Chunk(5)); ok&=static_cast<std::uint32_t>(reimpl::original<std::uint8_t(*)(void*,void*)>(0x140426dc0)(system,writer)); ok&=static_cast<std::uint32_t>(writer->End_Chunk()); }
 system=Slot_ZV<void*(*)(void*)>(self,70)(self);
 if(system) { ok&=static_cast<std::uint32_t>(writer->Begin_Chunk(6)); ok&=static_cast<std::uint32_t>(Save_Collision_Owner_PD(system,writer)); ok&=static_cast<std::uint32_t>(writer->End_Chunk()); }
 system=Slot_ZV<void*(*)(void*)>(self,71)(self);
 if(system) { ok&=static_cast<std::uint32_t>(writer->Begin_Chunk(7)); ok&=static_cast<std::uint32_t>(Save_Owner_Collections_NG(system,writer)); ok&=static_cast<std::uint32_t>(writer->End_Chunk()); }
 if(mode->Groups) { ok&=static_cast<std::uint32_t>(writer->Begin_Chunk(14)); ok&=static_cast<std::uint32_t>(Save_Reference_Groups_LS(mode->Groups,writer)); ok&=static_cast<std::uint32_t>(writer->End_Chunk()); }
 if(reinterpret_cast<std::uintptr_t>(self)==std::uintptr_t{0}-0x238 || !writer) ok=0;
 else {
  std::uint32_t listOk=writer->Begin_Chunk(15)&1;
  for(auto* node=mode->List.Head->Next;node!=mode->List.Head;node=node->Next) {
   std::uint32_t element=writer->Begin_Chunk(0)&1;
   element&=static_cast<std::uint32_t>(writer->Begin_Micro_Chunk(1)); element&=static_cast<std::uint32_t>(writer->Write(&node->Id,4,nullptr)); element&=static_cast<std::uint32_t>(writer->End_Micro_Chunk());
   element&=static_cast<std::uint32_t>(writer->Begin_Micro_Chunk(2)); element&=static_cast<std::uint32_t>(writer->Write(&node->Flag,1,nullptr)); element&=static_cast<std::uint32_t>(writer->End_Micro_Chunk());
   element&=static_cast<std::uint32_t>(writer->End_Chunk()); listOk&=static_cast<std::uint32_t>(element);
  }
  listOk&=static_cast<std::uint32_t>(writer->End_Chunk()); ok&=static_cast<std::uint32_t>(listOk);
 }
 if(mode->Model) { ok&=static_cast<std::uint32_t>(writer->Begin_Chunk(0x11)); ok&=static_cast<std::uint32_t>(Save_Model_Records_NQ(mode->Model,writer,0)); ok&=static_cast<std::uint32_t>(writer->End_Chunk()); }
 for(std::int32_t i=0;i<mode->ArrayCount;++i) {
  auto* array=&mode->Arrays[i]; auto count=static_cast<std::int64_t>(array->Count);
  std::uint32_t arrayOk=writer->Begin_Chunk(0x13)&1;
  for(std::int32_t j=0;static_cast<std::int64_t>(j)<count;++j) {
   arrayOk&=static_cast<std::uint32_t>(writer->Begin_Micro_Chunk(4)); arrayOk&=static_cast<std::uint32_t>(writer->Write(&array->Data[j],8,nullptr)); arrayOk&=static_cast<std::uint32_t>(writer->End_Micro_Chunk());
  }
  arrayOk&=static_cast<std::uint32_t>(writer->End_Chunk()); ok&=static_cast<std::uint32_t>(arrayOk);
 }
 if(Slot_ZV<std::int32_t(*)(void*)>(self,28)(self)==1) {
  ok&=static_cast<std::uint32_t>(writer->Begin_Chunk(0x14)); ok&=static_cast<std::uint32_t>(reimpl::original<std::uint8_t(*)(void*,void*)>(0x140469ff0)(static_cast<void*>(&engine::graphics::Weather_System()),writer)); ok&=static_cast<std::uint32_t>(writer->End_Chunk());
 }
 return static_cast<std::uint8_t>(ok);
}
REIMPL_REPLACE(0x140362f60,leaf::Save_Game_Mode_ZV);
}

#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"

namespace {
// Fleet-detail map nodes and GUI owner fields read by 1402efb40.
struct Fleet_Node_ZV { Fleet_Node_ZV *Left,*Parent,*Right; std::uint8_t Color,Nil,Pad[6]; void* Type; void* Object; std::int32_t Quantity; };
FIELD(Fleet_Node_ZV,Nil,0x19); FIELD(Fleet_Node_ZV,Type,0x20); FIELD(Fleet_Node_ZV,Object,0x28); FIELD(Fleet_Node_ZV,Quantity,0x30);
struct Fleet_Map_ZV { Fleet_Node_ZV* Head; std::uint64_t Size; };
struct Fleet_Record_ZV { void* Object; std::uint8_t Pad[0x180]; }; static_assert(sizeof(Fleet_Record_ZV)==0x188);
struct Fleet_Owner_ZV { std::uint8_t Pad[0x560]; Dynamic_Storage_ZV Icons; std::uint8_t Pad578[0x868]; Fleet_Record_ZV* Records; };
FIELD(Fleet_Owner_ZV,Icons,0x560); FIELD(Fleet_Owner_ZV,Records,0xde0);
struct Fleet_Object_ZV { void** VTable; std::uint8_t Pad8[0x290]; void* Type; std::uint8_t Pad2a0[0x10]; void* Container; std::uint8_t Pad2b8[0x7f]; std::uint8_t Flag337; };
FIELD(Fleet_Object_ZV,Type,0x298); FIELD(Fleet_Object_ZV,Container,0x2b0); FIELD(Fleet_Object_ZV,Flag337,0x337);
struct Fleet_Component_ZV { std::uint8_t Pad[0x28]; void* Selection; }; FIELD(Fleet_Component_ZV,Selection,0x28);
struct Fleet_Button_ZV { std::uint8_t Pad[0xbc]; std::int32_t Order; }; FIELD(Fleet_Button_ZV,Order,0xbc);
Fleet_Node_ZV* Fleet_Next_ZV(Fleet_Node_ZV* node) {
 if(!node->Right->Nil) { node=node->Right; while(!node->Left->Nil) node=node->Left; }
 else { auto* parent=node->Parent; while(!parent->Nil && node==parent->Right) { node=parent; parent=parent->Parent; } node=parent; }
 return node;
}
}
namespace leaf {
void Populate_Fleet_Icons_ZV(void* self,std::int32_t index,std::int32_t category,void* control) {
 auto* owner=static_cast<Fleet_Owner_ZV*>(self); auto* parent=owner->Records[index].Object;
 Fleet_Map_ZV tree; tree.Size=0; tree.Head=static_cast<Fleet_Node_ZV*>(game_stl::Game_New(0x38));
 tree.Head->Left=tree.Head->Parent=tree.Head->Right=tree.Head; tree.Head->Color=tree.Head->Nil=1;
 const bool specialMode=(+[](void*, std::int32_t) -> bool { return ::folded::Return_True(); })(parent,-1);
 bool known=false,enemy=false,allGate=true,allSelection=true;
 auto* attached=static_cast<Pointer_Array_ZV*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(parent));
 void* player=Current_Pointer(::players::Primary_Field<void>()); bool special=false;
 for(std::int32_t i=0;i<attached->Count;++i) {
  if(reimpl::original<bool(*)(void*,void*,void*)>(0x1403d7390)(self,attached->Data[i],parent) && !Child_Id_Lookup_Then_Flag_Clear(attached->Data[i],player,0)) { special=true; break; }
 }
 auto collect=[&](std::int32_t kind,bool hostile) {
  const auto playerId=Current_Pointer_Field_4C(::players::Primary_Field<void>());
  Dynamic_Storage_ZV contained{},objects{};
  engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers); engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);
  // signature from call sites 1402efc8b and repeated branches: GameObject slot 2, RCX and EDX=3; R8 is vtable scratch.
  void* component=Slot_ZV<void*(*)(void*,std::int32_t)>(parent,2)(parent,3);
  Collect_Objects_By_Tag_BU(component,parent,kind,&objects);
  for(std::int32_t i=0;i<objects.Count;++i) {
   void* object=static_cast<void**>(objects.Buffer)[i];
   bool related=Relate_Flag_Owner_Pair_Entry(object,static_cast<std::uintptr_t>(playerId),0)!=0;
   if(related==hostile) continue;
   bool include=true;
   if(hostile) {
    bool friendly=reimpl::original<bool(*)(void*,void*,void*)>(0x1403d7400)(self,object,parent);
    bool hostileHere=false;
    if(friendly) known=true;
    else if(reimpl::original<bool(*)(void*,void*,void*)>(0x1403d7390)(self,object,parent)) { hostileHere=true; enemy=true; }
    include=friendly||hostileHere;
   } else known=true;
   if(!Get_Object_Gate(object)) allGate=false;
   // signature from call sites 1402efce9 and repeated branches: GameObject slot 2, RCX/EDX=4, pointer result.
   auto* selection=static_cast<Fleet_Component_ZV*>(Slot_ZV<void*(*)(void*,std::int32_t)>(object,2)(object,4));
   if(selection && !Selection_Matches_Masks_OW(selection,selection->Selection)) allSelection=false;
   if(include) { Append_Contained_Objects_CF(object,&contained,0); Collect_GUI_Families_VV(self,object,&contained,0,0x80,&tree,0x3c6,nullptr); contained.Count=0; }
  }
  engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers); Clear_Dynamic_Storage_ZV(&objects);
  engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers); Clear_Dynamic_Storage_ZV(&contained);
 };
 if(special && category==0) { for(std::int32_t kind=0;kind<3;++kind) collect(kind,true); }
 else if(special && category==2) { collect(0,false); collect(2,false); }
 else collect(category,false);
 if((known||enemy||specialMode) && tree.Size) {
  void* prototype=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x1ea));
  void* preferred=enemy ? Highest_Eligible_Score_KR(self,&tree,parent) : nullptr;
  std::uint32_t amount=0;
  for(auto* node=tree.Head->Left;node!=tree.Head;node=Fleet_Next_ZV(node)) {
   auto id=*engine::modes::Manager_Field<std::int32_t,0x1c>(); void* mode=*engine::modes::Manager_Field<void*,0x38>();
   // signature from call site 1402f0669: GameMode slot 28, RCX only, EAX index.
   if(mode) id=Slot_ZV<std::int32_t(*)(void*)>(mode,28)(mode);
   amount+=static_cast<std::uint32_t>(Field_Pair_By_Index(node->Type,id))*static_cast<std::uint32_t>(node->Quantity);
  }
  Populate_Fleet_Detail_ZR(self,static_cast<Fleet_Object_ZV*>(tree.Head->Left->Object)->Container,1,static_cast<std::int32_t>(amount),control,allSelection,allGate);
  game_stl::WString label; label.Buffer[0]=0; label.Size=0; label.Capacity=7;
  if(allSelection) {
   Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),"TEXT_RAID_FLEET",&label);
   if(allGate) {
    game_stl::WString stealth; stealth.Buffer[0]=0; stealth.Size=0; stealth.Capacity=7;
    Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),"TEXT_STEALTH_FLEET",&stealth);
    Append_WString_ST(&label,reimpl::at<wchar_t>(0x140803074),2); Append_WString_ST(&label,stealth.c_str(),stealth.Size); game_stl::Tidy(&stealth);
   }
  } else if(allGate) Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),"TEXT_STEALTH_FLEET",&label);
  if(allSelection||allGate) Create_Wrapped_Text_YY(self,reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x1e7)),&label,&owner->Icons,nullptr,1,0,0,0,0);
  // Each group emits one button. Keep the per-button check for reentrant callbacks.
  const auto needed=tree.Size+owner->Icons.Count;
  if(tree.Size>10 && needed<=(INT_MAX>>1) && needed>(owner->Icons.Capacity&0x7fffffffu))
   Resize_Pointer_Vector_BV(&owner->Icons,static_cast<std::uint32_t>(needed),0,1);
  std::int32_t x=0,column=0;
  for(auto* node=tree.Head->Left;node!=tree.Head;node=Fleet_Next_ZV(node)) {
   void* button=Clone_Component_YP(prototype,0,nullptr,reinterpret_cast<void*>(static_cast<std::intptr_t>(x)));
   auto& icons=owner->Icons; const auto capacity=static_cast<std::int32_t>(icons.Capacity<<1)>>1;
   if(capacity<=icons.Count) Resize_Pointer_Vector_BV(&icons,capacity+(capacity/10<10 ? 10 : capacity/10),0,1);
   static_cast<void**>(icons.Buffer)[icons.Count]=button; ++icons.Count;
   auto* object=static_cast<Fleet_Object_ZV*>(node->Object);
   bool iconKnown=object==preferred;
   if(!iconKnown) { if(specialMode && Has_Super_Category_NF(object->Type)) iconKnown=true; else iconKnown=known; }
   Configure_Object_Icon_TS(reinterpret_cast<std::uintptr_t>(self),button,object,node->Type,node->Quantity,iconKnown,0,0);
   // signature from call sites 1402f091f/1402f093d: GUI slots 44/22, RCX and EDX integer, no return read.
   Slot_ZV<void(*)(void*,std::int32_t)>(button,44)(button,static_cast<Fleet_Button_ZV*>(button)->Order+1);
   if(object->Flag337==0xff || !known) Slot_ZV<void(*)(void*,std::int32_t)>(button,22)(button,0);
   auto scaleSlot=Slot_ZV<void(*)(void*,float)>(button,8);
   float* scale=static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(button));
   // signature from call site 1402f0961: slot 8, RCX and XMM1 loaded from returned float.
   scaleSlot(button,*scale); Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(static_cast<std::intptr_t>(x)),1);
   std::uint8_t extent[0x20];
   // signature from call site 1402f0982: slot 85, RCX/RDX output at rbp+1f; RAX points to float extent.
   auto* size=Slot_ZV<float*(*)(void*,void*)>(button,85)(button,extent);
   auto width=static_cast<std::int32_t>(std::ceil(*size)); x+=width;
   if(column==0) { auto half=width/2; Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(static_cast<std::intptr_t>(half)),1); x+=half; column=1; }
   else if(++column>=6) { Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(1),0); x=0; column=0; }
  }
  game_stl::Tidy(&label);
 }
 auto* node=tree.Head->Parent;
 while(!node->Nil) { reimpl::original<void(*)(void*,void*,Fleet_Node_ZV*)>(0x14010cb00)(&tree,&tree,node->Right); auto* next=node->Left; game_stl::Game_Delete(node,0x38); node=next; }
 game_stl::Game_Delete(tree.Head,0x38);
}
REIMPL_REPLACE(0x1402efb40,leaf::Populate_Fleet_Icons_ZV);
}
