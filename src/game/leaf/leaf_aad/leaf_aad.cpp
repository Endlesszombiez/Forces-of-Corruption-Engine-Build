#include "game/events/imperial_unrest.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/lua/script/lua_script.hpp"
#include "game/config/damage.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/leaf/leaf_o/next_mode_value.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/statics/static_templates.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/modes/movement_system.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/data_manager.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/render/color_components.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/localization/database.hpp"
#include "game/io/content.hpp"
#include "game/io/archive_manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/net/float_quantizer.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_acl/leaf_api_acl.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_ox/leaf_api_ox.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/datapack/dp_b/gui_data_pack.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/collision/collision_common.hpp"
#include <emmintrin.h>
#include "core/hook.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/core/debug.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jt/leaf_api_jt.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kc/leaf_api_kc.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include <windows.h>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
namespace {
#define FIELD(T,N,O) static_assert(offsetof(T,N)==O)
template<class F> F Slot_AAD(void* p,std::size_t n) {return (*static_cast<F**>(p))[n];}
// Intrusive GameObjectClass list; 1402aafe0 loads the embedded +18 link.
struct Link_AAD {void* Previous; Link_AAD* Next; void* Reserved; void* Object_Link;};
FIELD(Link_AAD,Next,8); FIELD(Link_AAD,Object_Link,0x18);
struct Capture_List_AAD {std::uint8_t Pad[0x40]; Link_AAD Head;}; FIELD(Capture_List_AAD,Head,0x40);
struct Capture_Object_AAD {void* Vtable; std::uint8_t Pad08[0x367]; std::int8_t Capture_Index; std::uint8_t Pad370[0xb]; std::int8_t Other_Index;};
FIELD(Capture_Object_AAD,Capture_Index,0x36f); FIELD(Capture_Object_AAD,Other_Index,0x37b);
struct Projectile_Type_AAD {std::uint8_t Pad[0x440]; std::uint32_t Mask; std::uint8_t Pad444[0x30]; float Category;};
FIELD(Projectile_Type_AAD,Mask,0x440); FIELD(Projectile_Type_AAD,Category,0x474);
struct Projectile_Object_AAD {std::uint8_t Pad[0x298]; Projectile_Type_AAD* Type;}; FIELD(Projectile_Object_AAD,Type,0x298);
// 14054aa30 uses +28 for position, unlike the object-target constructor.
struct Position_Request_AAD {Projectile_Object_AAD* Source; std::uint8_t Unwritten08[0x10]; std::uint64_t Bone; void* Target; float Position[3]; std::int32_t Target_Bone; void* Output; float Category; std::uint32_t Mask; float Scale; std::uint8_t Probe,Result; std::uint8_t Pad4e[2];};
FIELD(Position_Request_AAD,Source,0);FIELD(Position_Request_AAD,Bone,0x18);FIELD(Position_Request_AAD,Target,0x20);FIELD(Position_Request_AAD,Position,0x28);FIELD(Position_Request_AAD,Target_Bone,0x34);FIELD(Position_Request_AAD,Output,0x38);FIELD(Position_Request_AAD,Category,0x40);FIELD(Position_Request_AAD,Mask,0x44);FIELD(Position_Request_AAD,Scale,0x48);FIELD(Position_Request_AAD,Probe,0x4c);FIELD(Position_Request_AAD,Result,0x4d);static_assert(sizeof(Position_Request_AAD)==0x50);
struct Selection_AAD {std::uint8_t Pad[0x590]; void* Selected; std::uint8_t Pad598[9]; std::uint8_t Selection_Dirty; std::uint8_t Pad5a2[0x2e]; std::uint8_t Tooltip_Dirty; std::uint8_t Pad5d1[0x1b4b]; std::uint32_t Mode; std::uint8_t Pad2120[0x580]; std::int32_t Lock_Count; std::uint8_t Enabled;};
FIELD(Selection_AAD,Selected,0x590);FIELD(Selection_AAD,Selection_Dirty,0x5a1);FIELD(Selection_AAD,Tooltip_Dirty,0x5d0);FIELD(Selection_AAD,Mode,0x211c);FIELD(Selection_AAD,Lock_Count,0x26a0);FIELD(Selection_AAD,Enabled,0x26a4);
struct Selected_Name_AAD {std::uint8_t Pad[0x140]; game_stl::WString Name;};FIELD(Selected_Name_AAD,Name,0x140);
struct Group_Move_AAD {std::uint8_t Pad[0x40]; std::int32_t Start_Frame; std::uint8_t Pad44; std::uint8_t Complete;};FIELD(Group_Move_AAD,Start_Frame,0x40);FIELD(Group_Move_AAD,Complete,0x45);
struct Mode_Frame_AAD {std::uint8_t Pad[0x10]; std::int32_t Frame;};FIELD(Mode_Frame_AAD,Frame,0x10);
struct Lua_Bool_AAD {void* Vtable; std::int32_t References; std::uint32_t Padding; std::uint8_t Value;}; FIELD(Lua_Bool_AAD,References,8);FIELD(Lua_Bool_AAD,Value,0x10);
struct Lua_Table_AAD {std::uint8_t Pad[0x10]; game_stl::Vector<void*> Values;};FIELD(Lua_Table_AAD,Values,0x10);
struct Movement_System_AAD {void* Vtable;game_stl::Vector<void*> Coordinators;};FIELD(Movement_System_AAD,Coordinators,8);
}
namespace leaf {
void Clear_Mode_Selection_AAD(void* self) {
 Reset_Command_Mode_ZW(self);
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(mode) {
  // signature from call site 140036c38: RCX receiver, AL predicate.
  auto tactical=Slot_AAD<std::uint8_t(*)(void*)>(mode,30)(mode);
  mode=*engine::modes::Manager_Field<void*,0x38>();
  if(tactical==1) {
   // signature from call sites 140036c49/140036c5f: RCX receiver, RAX interface.
   void* controller=Slot_AAD<void*(*)(void*)>(mode,61)(mode);
   tiny::Store_Byte_Field<0x10d,0>(controller);
   mode=*engine::modes::Manager_Field<void*,0x38>();
   controller=Slot_AAD<void*(*)(void*)>(mode,61)(mode);
   tiny::Store_Byte_Field<0x10c,0>(controller);
   Clear_Selection_Notify_UP(engine::ui::Command_Bar_At<void,0x140b27f60>(),0,0,0);return;
  }
  // signature from call site 140036c90: RCX receiver, AL predicate.
  if(mode && Slot_AAD<std::uint8_t(*)(void*)>(mode,31)(mode)==1)
   tiny::Store_Byte_Field<0x48,0>(engine::graphics::Galactic_Camera<void>());
 }
 Clear_Selection_Notify_UP(engine::ui::Command_Bar_At<void,0x140b27f60>(),0,0,0);
}
REIMPL_REPLACE(0x140036c20,leaf::Clear_Mode_Selection_AAD);
void Refresh_Capture_Owners_AAD(void* self) {
 auto* list=static_cast<Capture_List_AAD*>(self);
 for(auto* link=list->Head.Next;link!=&list->Head;link=link->Next) {
  auto* object=link->Object_Link?reinterpret_cast<Capture_Object_AAD*>(static_cast<std::uint8_t*>(link->Object_Link)-0x18):nullptr;
  if(object && object->Capture_Index!=-1 && object->Other_Index!=-1) {
   // signature from call site 1402ab009: RCX object, EDX=0x3d, RAX interface.
   void* capture=Slot_AAD<void*(*)(void*,std::uint32_t)>(object,2)(object,0x3d);
   if(capture)Set_Capture_Owner_ZI(capture,-1,leaf::Get_Child_Value_4_Or_Minus_One_O(engine::modes::Manager_Field<void,0x0>()));
  }
 }
}
REIMPL_REPLACE(0x1402aafb0,leaf::Refresh_Capture_Owners_AAD);
std::uint32_t Probe_Projectile_Position_AAD(void* source,const float* position,void* output) {
 Position_Request_AAD request;
 request.Source=static_cast<Projectile_Object_AAD*>(source); request.Bone=~std::uint64_t{0};request.Target=nullptr;request.Target_Bone=-1;request.Category=0;
 request.Mask=engine::config::Default_Damage_Hash();request.Scale=0;request.Result=0;
 if(request.Source){request.Category=request.Source->Type->Category;request.Mask=request.Source->Type->Mask;request.Scale=Get_Object_Scale_WI(request.Source->Type,source);}
 request.Position[0]=position[0];request.Position[1]=position[1];request.Position[2]=position[2];request.Probe=1;request.Output=output;
 Spawn_Projectile_ZU(&request);return request.Result;
}
REIMPL_REPLACE(0x14054aa30,leaf::Probe_Projectile_Position_AAD);
void Select_Object_And_Layout_AAD(void* self,void* selected) {
 auto* s=static_cast<Selection_AAD*>(self);if(!selected || s->Selected==selected)return;
 if(s->Mode==1){if(!s->Enabled)return;}else if(s->Mode-2<2 && s->Lock_Count>0)return;
 if(!Change_UI_Selection_CO(self,selected))return;
 game_stl::WString name;Copy_Construct_WString(&name,&static_cast<Selected_Name_AAD*>(selected)->Name);
 s->Tooltip_Dirty=1;s->Selection_Dirty=1;Populate_Type_Tooltip_ZX(self,selected,0,nullptr);Layout_Panel_Rows_YW(self,0);
 if(name.Capacity>=8)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity*2+2);
}
REIMPL_REPLACE(0x1402e3200,leaf::Select_Object_And_Layout_AAD);
void* Poll_Group_Move_Result_AAD(void* self) {
 auto* s=static_cast<Group_Move_AAD*>(self);
 if(!s->Complete){auto* mode=*engine::modes::Manager_Field<Mode_Frame_AAD*,0x38>();std::uint32_t now=mode?static_cast<std::uint32_t>(mode->Frame):0;if(static_cast<std::int32_t>(now-static_cast<std::uint32_t>(s->Start_Frame))>150)Move_Group_Direction_ZX(self,0);}
 auto* value=static_cast<Lua_Bool_AAD*>(game_stl::Game_New(0x18));if(!value)return nullptr;
 value->References=0;engine::lua::Initialize_Bool_Header(value);value->Value=s->Complete;
 auto* table=reinterpret_cast<Lua_Table_AAD*>(luascript::Alloc_Lua_Table());
 // LuaValue<bool,5> slots 0/1 are AddRef/Release (1401f92b0/1401f92c0).
 Slot_AAD<void(*)(void*)>(value,0)(value);
 void* temporary=value;
 if(table->Values.Last==table->Values.End)Insert_Ref_Vector_TB(&table->Values,table->Values.Last,&temporary);
 else {*table->Values.Last=value;Slot_AAD<void(*)(void*)>(value,0)(value);++table->Values.Last;}
 Slot_AAD<void(*)(void*)>(value,1)(value);return table;
}
REIMPL_REPLACE(0x14073a8d0,leaf::Poll_Group_Move_Result_AAD);
void* Delete_Movement_Coordinator_System_AAD(void* self,std::uint32_t flags) {
 return engine::modes::Delete_Movement_System(self,flags);
}
REIMPL_REPLACE(0x140425d20,leaf::Delete_Movement_Coordinator_System_AAD);
void Issue_Space_Degenerate_Move_AAD(void* self,void* target) {
 // signature from call site 1405d2046: RCX self, RDX entry target, R8D=0.
 Slot_AAD<void(*)(void*,void*,std::uint32_t)>(self,3)(self,target,0);
 // Recovered 1404f7360 reads only RCX; its callers ignore residual RAX.
 Issue_Degenerate_Move_ZT(self);
}
REIMPL_REPLACE(0x1405d2030,leaf::Issue_Space_Degenerate_Move_AAD);
}

namespace {
struct Vec3_AAD {float X,Y,Z;};static_assert(sizeof(Vec3_AAD)==12);
struct Signal_Link_AAD {std::uint8_t Pad[0x38]; std::uint8_t Begin;};FIELD(Signal_Link_AAD,Begin,0x38);
struct Behavior_Object_AAD {std::uint8_t Pad[0x54]; std::uint32_t Object_Id; std::uint32_t Owner; std::uint8_t Pad5c[0x1c]; Vec3_AAD Position,Orientation; std::uint8_t Pad90[0x20]; Signal_Link_AAD* Signal; std::uint8_t Padb8[0x1e8]; void* Model; std::uint8_t Pad2a8[8]; Behavior_Object_AAD* Linked; void* Registry;};
FIELD(Behavior_Object_AAD,Object_Id,0x54);FIELD(Behavior_Object_AAD,Owner,0x58);FIELD(Behavior_Object_AAD,Position,0x78);FIELD(Behavior_Object_AAD,Orientation,0x84);FIELD(Behavior_Object_AAD,Signal,0xb0);FIELD(Behavior_Object_AAD,Model,0x2a0);FIELD(Behavior_Object_AAD,Linked,0x2b0);FIELD(Behavior_Object_AAD,Registry,0x2b8);
struct Behavior_AAD {std::uint8_t Pad[0x28]; Behavior_Object_AAD* Object; std::uint8_t Pad30[0x10]; void* Container;};FIELD(Behavior_AAD,Object,0x28);FIELD(Behavior_AAD,Container,0x40);
struct Mode_Registry_AAD {std::uint8_t Pad[0x18];void* Registry;};FIELD(Mode_Registry_AAD,Registry,0x18);
void* Registry_AAD(){return (*engine::modes::Manager_Field<Mode_Registry_AAD*,0x38>())->Registry;}
struct Transfer_AAD {std::uint8_t Pad[0x48]; void* Type; std::uint8_t Pad50[0x48]; void* Object_Signal; void* Registry_Signal; Behavior_Object_AAD** Objects; std::int32_t Count;};FIELD(Transfer_AAD,Type,0x48);FIELD(Transfer_AAD,Object_Signal,0x98);FIELD(Transfer_AAD,Registry_Signal,0xa0);FIELD(Transfer_AAD,Objects,0xa8);FIELD(Transfer_AAD,Count,0xb0);
struct Motion_State_AAD {std::uint8_t Pad[0x2c];Vec3_AAD Destination;std::uint8_t Pad38[0x50];Vec3_AAD Previous;std::uint8_t Pad94[0x21e];std::uint8_t Transition;};FIELD(Motion_State_AAD,Destination,0x2c);FIELD(Motion_State_AAD,Previous,0x88);FIELD(Motion_State_AAD,Transition,0x2b2);
}
namespace leaf {
void Damage_Contained_And_Owner_AAD(void* self,std::uint32_t cause,float amount,void* source) {
 auto* s=static_cast<Behavior_AAD*>(self);
 // signature from call site 1406cbda7: RCX container, EDX=4, RAX interface.
 void* container=Slot_AAD<void*(*)(void*,std::uint32_t)>(s->Container,2)(s->Container,4);
 for(std::int32_t i=0;i<static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(container,s->Container));++i){
  void* child=leaf_h::Holder_Pointer_At_Or_Null(container,reinterpret_cast<leaf_h::PointerHolderOwner*>(s->Container),static_cast<std::uint32_t>(i));
  // signature from call site 1406cbded: RCX source, RAX damage source.
  void* damageSource=source?Slot_AAD<void*(*)(void*)>(source,46)(source):nullptr;
  Take_Damage_ZT(child,cause,amount,damageSource,nullptr,nullptr,nullptr,0,0,~0u,0,nullptr,0,nullptr);
 }
 // signature from call site 1406cbe73: RCX source, RAX damage source.
 void* damageSource=source?Slot_AAD<void*(*)(void*)>(source,46)(source):nullptr;
 Take_Damage_ZT(s->Object,cause,amount,damageSource,nullptr,nullptr,nullptr,0,0,~0u,0,nullptr,0,nullptr);
}
REIMPL_REPLACE(0x1406cbd70,leaf::Damage_Contained_And_Owner_AAD);
void Transfer_Objects_And_Notify_AAD(void* self,void* transfer) {
 auto* s=static_cast<Behavior_AAD*>(self);auto* t=static_cast<Transfer_AAD*>(transfer);
 Remove_Player_Object_NY(Registry_AAD(),s->Object);
 for(std::int32_t i=0;i<t->Count;++i){auto* object=t->Objects[i];
  if(gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(object)))Lock_Current_Orders_ZH(object->Linked,0);
  Lock_Current_Orders_ZH(object,0);reimpl::original<void(*)(void*)>(0x1403ac210)(object);
  if(object->Signal)object->Signal->Begin=1;
  if(object->Linked && object->Linked->Signal)object->Linked->Signal->Begin=1;
  Distribute_Type_Value_PC(Registry_AAD(),object,t->Type);
 }
 Signal_Link_AAD* link=nullptr;
 if(!Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()) && s->Object->Object_Id!=0x3fffff){
  auto* selected=reimpl::original<Behavior_Object_AAD*(*)(void*,void*,std::uint32_t)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),*engine::modes::Manager_Field<void*,0x38>(),s->Object->Object_Id);
  if(selected)link=reinterpret_cast<Signal_Link_AAD*>(selected);
 }
 void* signalObject=link?static_cast<void*>(&link->Begin):(s->Object?static_cast<void*>(&reinterpret_cast<Signal_Link_AAD*>(s->Object)->Begin):nullptr);
 Dispatch_Optional_Signal_UB(statics::Signal_Generator(),signalObject,0x19,reinterpret_cast<std::uintptr_t>(&t->Object_Signal));
 Dispatch_Optional_Signal_UB(statics::Signal_Generator(),Registry_AAD(),0x1d,reinterpret_cast<std::uintptr_t>(&t->Registry_Signal));t->Count=0;
}
REIMPL_REPLACE(0x1406438a0,leaf::Transfer_Objects_And_Notify_AAD);
void Reset_Movement_State_AAD(void* self,void* state) {
 auto* s=static_cast<Behavior_AAD*>(self);auto* m=static_cast<Motion_State_AAD*>(state);Vec3_AAD destination=m->Destination;Vec3_AAD orientation=s->Object->Orientation;m->Previous=destination;
 Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(s->Object),&destination.X,0);m->Transition=0;
 tiny::Set_Dword_Field<0x48>(state,0);
 Set_Object_Position_Pair(s->Object,&orientation.X);Lock_Current_Orders_ZH(s->Object,0);
 // signature from call sites 1405c9def/1405c9dfd: RCX behavior, EDX=0 only at second call.
 Slot_AAD<void(*)(void*)>(self,65)(self);Slot_AAD<void(*)(void*,std::uint32_t)>(self,39)(self,0);
 if(!gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(s->Object))){
  void* link=s->Object?static_cast<void*>(&reinterpret_cast<Signal_Link_AAD*>(s->Object)->Begin):nullptr;
  Dispatch_Optional_Signal_UB(statics::Signal_Generator(),link,0x19,0);
  void* mode=*engine::modes::Manager_Field<void*,0x38>();
  // signature from call site 1405c9e42: RCX mode, RAX coordinator system.
  void* coordinators=Slot_AAD<void*(*)(void*)>(mode,69)(mode);if(!coordinators)return;
  Remove_Object_From_Coordinators_NM(coordinators,s->Object);Ensure_Movement_Coordinator_UQ(s->Object);
 }
 *engine::camera::Motion_Field<float,0x1ac>()=(0x1.fffffep+127f);*engine::camera::Motion_Field<float,0x1b0>()=0;
}
REIMPL_REPLACE(0x1405c9d40,leaf::Reset_Movement_State_AAD);
void* Create_Attached_Object_AAD(void* self,void* type) {
 auto* s=static_cast<Behavior_Object_AAD*>(self);if(!type)return nullptr;
 if(s->Model && game::Get_Hierarchy_Model(s->Model)){
  if(*engine::config::Game_Constants_Field<std::int32_t,0x119e8>()<=0)return nullptr;
  for(std::int32_t i=0;i<*engine::config::Game_Constants_Field<std::int32_t,0x119e8>();++i){
   const auto* names=*engine::config::Game_Constants_Field<game_stl::String*,0x119e0>();
   const char* key=names[i].c_str();void* model=game::Get_Hierarchy_Model(s->Model);
   const auto bone=Find_Owner_String_Index_RW(model,key);if(bone>=0)return Query_Object_And_Fill(self,type,bone);
  }
 }
 void* object=Create_Object_ZI(s->Registry,type,static_cast<std::int32_t>(s->Owner),&s->Position,&s->Orientation,0,0);
 if(object){Vec3_AAD translation{0,0,0};Attach_To_Parent_XN(object,self,0,&translation.X);}return object;
}
REIMPL_REPLACE(0x14038d580,leaf::Create_Attached_Object_AAD);
}

namespace {
struct Move_Command_AAD {std::uint8_t Pad[0x24];std::int32_t List_Index;std::uint8_t Pad28[0x20];Vec3_AAD Position;std::uint32_t Flags;std::uint8_t Change_State;};FIELD(Move_Command_AAD,List_Index,0x24);FIELD(Move_Command_AAD,Position,0x48);FIELD(Move_Command_AAD,Flags,0x54);FIELD(Move_Command_AAD,Change_State,0x58);
struct Facing_Command_AAD {std::uint8_t Pad[0x24];std::int32_t List_Index;std::uint8_t Pad28[0x20];Vec3_AAD Facing,Position;float Angle;std::uint32_t Flags;};FIELD(Facing_Command_AAD,List_Index,0x24);FIELD(Facing_Command_AAD,Facing,0x48);FIELD(Facing_Command_AAD,Position,0x54);FIELD(Facing_Command_AAD,Angle,0x60);FIELD(Facing_Command_AAD,Flags,0x64);
#pragma pack(push,1)
// Order record written at 1403ad25e..1403ad2dc and 1403aecb2..1403aed5f.
struct Movement_Order_AAD {Vec3_AAD Position;std::uint32_t Value0c;std::uint64_t Value10;Vec3_AAD Facing;std::uint32_t Kind;std::uint64_t Value20,Value28,Value30;std::uint32_t Value38;float Angle;std::uint32_t Flags;std::uint64_t Mask;std::uint64_t Sentinel;std::uint8_t Active;std::uint32_t Options;std::uint16_t Tail;std::uint8_t Enabled;};
#pragma pack(pop)
FIELD(Movement_Order_AAD,Position,0);FIELD(Movement_Order_AAD,Value0c,0xc);FIELD(Movement_Order_AAD,Value10,0x10);FIELD(Movement_Order_AAD,Facing,0x18);FIELD(Movement_Order_AAD,Kind,0x24);FIELD(Movement_Order_AAD,Value20,0x28);FIELD(Movement_Order_AAD,Value28,0x30);FIELD(Movement_Order_AAD,Value30,0x38);FIELD(Movement_Order_AAD,Value38,0x40);FIELD(Movement_Order_AAD,Angle,0x44);FIELD(Movement_Order_AAD,Flags,0x48);FIELD(Movement_Order_AAD,Mask,0x4c);FIELD(Movement_Order_AAD,Sentinel,0x54);FIELD(Movement_Order_AAD,Active,0x5c);FIELD(Movement_Order_AAD,Options,0x5d);FIELD(Movement_Order_AAD,Tail,0x61);FIELD(Movement_Order_AAD,Enabled,0x63);static_assert(sizeof(Movement_Order_AAD)==0x64);
struct Mode_Events_AAD {std::uint8_t Pad[0xa0];std::uint8_t Events;};FIELD(Mode_Events_AAD,Events,0xa0);
struct Object_List_AAD {std::uint8_t Pad[8];Link_AAD Head;};FIELD(Object_List_AAD,Head,8);
struct Movable_Type_AAD {std::uint8_t Pad[0x74];std::uint8_t Movable;};FIELD(Movable_Type_AAD,Movable,0x74);
struct Movable_Object_AAD {std::uint8_t Pad[0x298];Movable_Type_AAD* Type;std::uint8_t Pad2a0[0x93];std::int8_t Index;};FIELD(Movable_Object_AAD,Type,0x298);FIELD(Movable_Object_AAD,Index,0x333);
float Quantize_AAD(float value,std::int32_t axis){return net::Quantize_Range(net::Event_Quantizers().data(),value,axis);}
void Dispatch_Order_AAD(void* list,const Vec3_AAD* position,Movement_Order_AAD* order){
 if(order->Flags&8)leaf::Dispatch_Movement_Order_ZY(Registry_AAD(),list,&position->X,order,1,0);
 else leaf::Move_Object_List_ZL(Registry_AAD(),list,&position->X,order,1,0);
 auto* mode=*engine::modes::Manager_Field<Mode_Events_AAD*,0x38>();leaf::Post_Unit_Moved_Events_NZ(&mode->Events,list,position);
}
}
namespace leaf {
void Execute_Position_Order_AAD(void* self){
 auto* s=static_cast<Move_Command_AAD*>(self);
 s->Position.X=Quantize_AAD(s->Position.X,1);s->Position.Y=Quantize_AAD(s->Position.Y,2);s->Position.Z=Quantize_AAD(s->Position.Z,3);
 if(static_cast<float>(foundation::Absolute(static_cast<double>(s->Position.Z)))<(0x1.a36e2ep-14f))s->Position.Z=0;
 void* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(Registry_AAD()),s->List_Index);if(!list)return;
 if(s->Change_State==1){auto* objects=static_cast<Object_List_AAD*>(list);for(auto* link=objects->Head.Next;link!=&objects->Head;link=link->Next){auto* object=link->Object_Link?reinterpret_cast<Movable_Object_AAD*>(static_cast<std::uint8_t*>(link->Object_Link)-0x18):nullptr;
  if(object && object->Index!=-1 && object->Type->Movable==1){void* mode=*engine::modes::Manager_Field<void*,0x38>();
   // signature from call site 1403ad224: RCX mode, RAX movement system.
   void* system=Slot_AAD<void*(*)(void*)>(mode,69)(mode);if(system)Change_Locomotor_State_ZL(object,system,0);
  }
 }}
 Movement_Order_AAD order;order.Position=s->Position;order.Value0c=0;order.Value10=0;order.Facing={std::bit_cast<float>(0x5d5e0b6bu),std::bit_cast<float>(0x5d5e0b6bu),std::bit_cast<float>(0x5d5e0b6bu)};order.Kind=1;order.Value20=0;order.Value28=0;order.Value30=0;order.Value38=0;order.Angle=0;order.Flags=s->Flags;order.Mask=0x3f;order.Sentinel=0x5d5e0b6b;order.Active=0;order.Options=0x1000000;order.Tail=0;order.Enabled=1;
 // Sample the actual recipient list after event decoding and before dispatch.
 static const bool trace=engine::development::Background()&&
     engine::development::Environment("EAW_FORK_SELECTION_CYCLE")=="1";
 if(trace&&s->List_Index==0){
  auto* head=&static_cast<Object_List_AAD*>(list)->Head;
  unsigned count=0;
  for(auto* link=head->Next;link!=head;link=link->Next){
   auto* member=static_cast<const std::uint8_t*>(link->Object_Link);
   std::uint32_t id=0x3fffff;
   if(member)std::memcpy(&id,member-0x18+0x50,sizeof id);
   std::fprintf(stderr,"Fork selection recipient: index=%u id=%u\n",count++,id);
  }
  std::fprintf(stderr,"Fork selection dispatch: player=%d count=%u x=%.6f y=%.6f\n",
               s->List_Index,count,s->Position.X,s->Position.Y);
  std::fflush(stderr);
 }
 Dispatch_Order_AAD(list,&s->Position,&order);
}
REIMPL_REPLACE(0x1403ad100,leaf::Execute_Position_Order_AAD);
void Execute_Facing_Order_AAD(void* self){
 auto* s=static_cast<Facing_Command_AAD*>(self);
 s->Facing.X=Quantize_AAD(s->Facing.X,1);s->Facing.Y=Quantize_AAD(s->Facing.Y,2);s->Facing.Z=Quantize_AAD(s->Facing.Z,3);
 s->Position.X=Quantize_AAD(s->Position.X,1);s->Position.Y=Quantize_AAD(s->Position.Y,2);s->Position.Z=Quantize_AAD(s->Position.Z,3);s->Angle=Quantize_AAD(s->Angle,6);
 void* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(Registry_AAD()),s->List_Index);if(!list)return;
 Movement_Order_AAD order;order.Position=s->Position;
 // +0xc..+0x17 holds the facing vector, followed by three sentinels.
 order.Value0c=std::bit_cast<std::uint32_t>(s->Facing.X);std::memcpy(&order.Value10,&s->Facing.Y,8);
 order.Facing={std::bit_cast<float>(0x5d5e0b6bu),std::bit_cast<float>(0x5d5e0b6bu),std::bit_cast<float>(0x5d5e0b6bu)};order.Kind=2;order.Value20=0;order.Value28=0;order.Value30=0;order.Value38=0;order.Angle=s->Angle;order.Flags=s->Flags;order.Mask=0x3f;order.Sentinel=0x5d5e0b6b;order.Active=1;order.Options=0x1000000;order.Tail=0;order.Enabled=1;
 Dispatch_Order_AAD(list,&s->Position,&order);
}
REIMPL_REPLACE(0x1403aebb0,leaf::Execute_Facing_Order_AAD);
}

namespace {
struct Orbit_State_AAD {std::uint8_t Pad[0xc];Vec3_AAD Origin;std::uint8_t Pad18[0xc];float Start_Time;std::uint8_t Pad28[0xc];Vec3_AAD Orientation;float Damage,Interval,Next_Damage;std::uint32_t Source_Id;};FIELD(Orbit_State_AAD,Origin,0xc);FIELD(Orbit_State_AAD,Start_Time,0x24);FIELD(Orbit_State_AAD,Orientation,0x34);FIELD(Orbit_State_AAD,Damage,0x40);FIELD(Orbit_State_AAD,Interval,0x44);FIELD(Orbit_State_AAD,Next_Damage,0x48);FIELD(Orbit_State_AAD,Source_Id,0x4c);
struct Named_Type_AAD {std::uint8_t Pad[0xf8];game_stl::String Name;};FIELD(Named_Type_AAD,Name,0xf8);
struct Health_Object_AAD {std::uint8_t Pad[0x58];std::int32_t Owner;float Health;std::uint8_t Pad60[0x18];Vec3_AAD Position;std::uint8_t Pad84[0x7c];void* Data;std::uint8_t Pad108[0x190];Named_Type_AAD* Type;void* Model;std::uint8_t Pad2a8[0x92];std::int8_t Area_Index;std::uint8_t Pad33b[0xd];std::int8_t Repair_Index;std::uint8_t Pad349[0x5e];std::uint8_t Disabled;};FIELD(Health_Object_AAD,Owner,0x58);FIELD(Health_Object_AAD,Health,0x5c);FIELD(Health_Object_AAD,Position,0x78);FIELD(Health_Object_AAD,Data,0x100);FIELD(Health_Object_AAD,Type,0x298);FIELD(Health_Object_AAD,Model,0x2a0);FIELD(Health_Object_AAD,Area_Index,0x33a);FIELD(Health_Object_AAD,Repair_Index,0x348);FIELD(Health_Object_AAD,Disabled,0x3a7);
struct Area_Behavior_AAD {std::uint8_t Pad[0x178];float Factor,Radius,Health_Delta;std::uint8_t Pad184[4];std::uint8_t Single_Target;};FIELD(Area_Behavior_AAD,Factor,0x178);FIELD(Area_Behavior_AAD,Radius,0x17c);FIELD(Area_Behavior_AAD,Health_Delta,0x180);FIELD(Area_Behavior_AAD,Single_Target,0x188);
struct Player_Id_AAD {std::uint8_t Pad[0x4c];std::int32_t Id;};FIELD(Player_Id_AAD,Id,0x4c);
struct Area_Data_AAD {std::uint8_t Pad[0x394];std::int32_t Countdown;};FIELD(Area_Data_AAD,Countdown,0x394);
}
namespace leaf {
void Update_Orbit_And_Damage_AAD(void*,void* object,void* state){
 auto* o=static_cast<Health_Object_AAD*>(object);auto* s=static_cast<Orbit_State_AAD*>(state);
 const float now=static_cast<float>(static_cast<std::uint64_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()))/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
 const float elapsed=now-s->Start_Time;float phase=elapsed / *engine::config::Game_Constants_Field<float,0x2c8>();if(phase<0)phase=0;
 float fade=1;if(*engine::config::Game_Constants_Field<float,0x2cc>()>elapsed)fade=elapsed / *engine::config::Game_Constants_Field<float,0x2cc>();
 // Telekinesis uses a single orbit phase for tilt and height.
 constexpr float two_pi=6.2831855f;
 static_assert(std::bit_cast<std::uint32_t>(two_pi)==0x40c90fdbu);
 const float angle=phase*two_pi;
 const bool rotate=(std::bit_cast<std::uint32_t>(angle)&0x7f800000)>0x1d000000;
 const float cosine=rotate?foundation::Cosine(angle):1.0f;
 const float sine=rotate?foundation::Sine(angle):angle;
 const float tilt=*engine::config::Game_Constants_Field<float,0x2d0>();
 Vec3_AAD orientation{
  Wrap_Degrees_To_0_360(s->Orientation.X+(cosine*tilt)*fade),
  Wrap_Degrees_To_0_360(s->Orientation.Y+(sine*tilt)*fade),
  s->Orientation.Z};
 Set_Object_Position_Pair(object,&orientation.X);
 float height=sine * *engine::config::Game_Constants_Field<float,0x2d4>()+*engine::config::Game_Constants_Field<float,0x2c0>();
 Vec3_AAD position{s->Origin.X,s->Origin.Y,s->Origin.Z+height};Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(object),&position.X,0);
 if(now>=s->Next_Damage && s->Next_Damage!=0){void* source=collision::Find_Object_By_Id(Registry_AAD(),s->Source_Id);Take_Damage_ZT(object,3,s->Damage,source,nullptr,nullptr,nullptr,0,0,~0u,0,nullptr,0,nullptr);
 s->Next_Damage=s->Interval+s->Next_Damage;
 leaf::Debug_Printf_RZ("Damaged %s for %f points of damage. %f remaning health.\012",o->Type->Name.c_str(),static_cast<double>(s->Damage),static_cast<double>(o->Health));
 if(void* sound=*audio::Audio_Constants_Field<void*,0x128>())Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,object,0,0);
 }
}
REIMPL_REPLACE(0x14063f730,leaf::Update_Orbit_And_Damage_AAD);
void Countdown_Area_Damage_AAD(void* self,void* object){
 if(!object)return;auto* o=static_cast<Health_Object_AAD*>(object);auto* data=static_cast<Area_Data_AAD*>(o->Data);if(!data || data->Countdown<=0)return;if(--data->Countdown!=0)return;
 auto* s=static_cast<Area_Behavior_AAD*>(self);const float amount=Clamped_Ratio_Of_Child_Value_Entry(object)*s->Factor;Set_Object_Shield_ZH(object,0);
 DynamicVectorClass<void*> players;players.VTable=engine::players::Player_Vector_Table(0x1408159c8);players.VectorMax=0;players.IsAllocated=-1;
 auto heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();players.Vector=static_cast<void**>((*reimpl::at<void*(*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,0x40));players.ActiveCount=0;players.VectorMax=8;players.IsAllocated=-1;
 Collect_Players_With_Flag_BT(::players::Primary_Field<void>(),o->Owner,&players);
 for(std::int32_t i=0;i<players.ActiveCount;++i){Vec3_AAD position=o->Position;auto* player=static_cast<Player_Id_AAD*>(players.Vector[i]);auto* objects=static_cast<DynamicVectorClass<void*>*>(Query_Radius_Objects_VY(Registry_AAD(),-1,player->Id,&position.X,s->Radius,0x7fffffff,0));
  if(objects){const auto count=objects->ActiveCount;for(std::int32_t j=0;j<count;++j){auto* target=static_cast<Health_Object_AAD*>(objects->Vector[j]);if(target && target->Area_Index==-1)Take_Damage_ZT(target,1,amount,object,nullptr,nullptr,nullptr,0,0,~0u,0,nullptr,0,nullptr);}}
 }
 players.VTable=engine::players::Player_Vector_Table(0x1408159c8);
 if(players.Vector){if(players.IsAllocated){heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<BOOL(*)(HANDLE,DWORD,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,players.Vector);}else game_stl::Game_Delete(players.Vector,0);}
}
REIMPL_REPLACE(0x14071c9a0,leaf::Countdown_Area_Damage_AAD);
void Apply_Area_Effect_AAD(void* self,void* object){
 auto* s=static_cast<Area_Behavior_AAD*>(self);auto* o=static_cast<Health_Object_AAD*>(object);if(0.0f>=s->Factor)return;
 auto owner=o->Owner;auto* player=static_cast<Player_Id_AAD*>(::collision::Find_Flagged_Owner(::players::Primary_Field<void>()));
 if(player->Id==owner){owner=Lookup_Value08_Or_Minus_One_LE_Entry(engine::modes::Manager_Field<void,0x0>());if(owner==-1)return;}
 Vec3_AAD position=o->Position;auto* objects=static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX(Registry_AAD(),-1,-1,-1,&position.X,s->Factor,0x7fffffff,-1));if(!objects)return;
 bool applied=false;Health_Object_AAD* best=nullptr;float minimum=1;
 for(std::int32_t i=0;i<objects->ActiveCount;++i){auto* target=static_cast<Health_Object_AAD*>(objects->Vector[i]);
  if(!target || target->Repair_Index!=-1 || !leaf_h::Test_Object_Against_Owner(reinterpret_cast<leaf_h::PairFieldsOwner*>(self),target) || !Relate_Related_Owner_Pair_Entry(target,static_cast<std::uintptr_t>(static_cast<std::uint32_t>(owner)),0) || !target->Model)continue;
  const float fraction=Get_Speed_Fraction_RN(target);if(0.0f>=fraction || target->Disabled)continue;
  if(s->Single_Target==1){if(minimum>Get_Speed_Fraction_RN(target)){best=target;minimum=Get_Speed_Fraction_RN(target);}}
  else {Apply_Effect_To_Two_Objects_CG(self,nullptr,target);if(!(s->Health_Delta>=0.0f) && target->Model)Take_Damage_ZT(target,5,-s->Health_Delta,object,nullptr,nullptr,nullptr,0,0,~0u,0,nullptr,0,nullptr);applied=true;}
 }
 if(s->Single_Target==1){if(!best)return;Apply_Effect_To_Two_Objects_CG(self,object,best);if(!(s->Health_Delta>=0.0f) && best->Model)Take_Damage_ZT(best,5,-s->Health_Delta,object,nullptr,nullptr,nullptr,0,0,~0u,0,nullptr,0,nullptr);applied=true;}
 if(!s->Single_Target && applied)Apply_Effect_To_Two_Objects_CG(self,object,nullptr);
}
REIMPL_REPLACE(0x1406fbc20,leaf::Apply_Area_Effect_AAD);
}

namespace {
struct Death_State_AAD {std::uint8_t Pad[8];float Value,Target,Velocity,Duration,Reciprocal;std::int32_t Deadline;void* Spline;float Progress,Angle,Override_Delay;std::uint8_t Flying;std::uint8_t Pad35[3];Vec3_AAD Motion;};FIELD(Death_State_AAD,Value,8);FIELD(Death_State_AAD,Target,0xc);FIELD(Death_State_AAD,Velocity,0x10);FIELD(Death_State_AAD,Duration,0x14);FIELD(Death_State_AAD,Reciprocal,0x18);FIELD(Death_State_AAD,Deadline,0x1c);FIELD(Death_State_AAD,Spline,0x20);FIELD(Death_State_AAD,Progress,0x28);FIELD(Death_State_AAD,Angle,0x2c);FIELD(Death_State_AAD,Override_Delay,0x30);FIELD(Death_State_AAD,Flying,0x34);FIELD(Death_State_AAD,Motion,0x38);
struct Death_Type_AAD {std::uint8_t Pad[0xd08];std::uint32_t Immediate;std::uint8_t Pad_d0c[0x8c];std::int32_t Animation;std::uint8_t Pad_d9c[0x1470];float Travel;std::uint8_t Pad2210[0x80];float Delay,Duration;};FIELD(Death_Type_AAD,Immediate,0xd08);FIELD(Death_Type_AAD,Animation,0xd98);FIELD(Death_Type_AAD,Travel,0x220c);FIELD(Death_Type_AAD,Delay,0x2290);FIELD(Death_Type_AAD,Duration,0x2294);
struct Death_Mode_AAD {std::uint8_t Pad[0x63e];std::uint8_t Special;};FIELD(Death_Mode_AAD,Special,0x63e);
struct Death_Object_AAD {std::uint8_t Pad[0x78];Vec3_AAD Position,Orientation;std::uint8_t Pad90[0x140];Death_State_AAD* Death;std::uint8_t Pad1d8[0xc0];Death_Type_AAD* Type;std::uint8_t Pad2a0[0x18];Death_Mode_AAD* Mode;};FIELD(Death_Object_AAD,Position,0x78);FIELD(Death_Object_AAD,Orientation,0x84);FIELD(Death_Object_AAD,Death,0x1d0);FIELD(Death_Object_AAD,Type,0x298);FIELD(Death_Object_AAD,Mode,0x2b8);
std::int32_t Frame_AAD(){auto* mode=*engine::modes::Manager_Field<Mode_Frame_AAD*,0x38>();return mode?mode->Frame:0;}
}
namespace leaf {
std::uint32_t Update_Death_Motion_AAD(void* self,void* object,std::uint32_t frame){
 static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),static_cast<std::int32_t>(frame));
 auto* o=static_cast<Death_Object_AAD*>(object);auto* d=o->Death;auto* type=o->Type;if(!d || !type)return 0x80650001;
 if(d->Flying){
  if(d->Angle==0){Build_Direction_Spline_XU(self,object);d->Angle=o->Orientation.X;}
  const float length=foundation::Square_Root((d->Motion.X*d->Motion.X+d->Motion.Y*d->Motion.Y)+d->Motion.Z*d->Motion.Z);
  void* spline=d->Spline;const float limit=length*o->Type->Travel;const float step=length/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());d->Progress=step+d->Progress;
  float point[12];bool finished=d->Progress>=limit || step==0 || !spline;
  if(!finished && spline)finished=!Evaluate_Spline_KQ(spline,d->Progress,point,nullptr,nullptr);
  if(finished){Spawn_Object_Transition_Effects_ZY(self,object,0);if(d->Spline){
   // signature from call site 14058d604: RCX spline, slot 1 release, return unused.
   Slot_AAD<void(*)(void*)>(d->Spline,1)(d->Spline);d->Spline=nullptr;
  }Destroy_Object_ZI(object,1);}
  else {Vec3_AAD heading;Direction_To_Euler_BV(&heading,&o->Position,point);Clamp_Heading_Toward_Source_Entry(object,&heading,-1, true,true);heading={d->Angle+20.0f,o->Orientation.Y,o->Orientation.Z};d->Angle=heading.X;Set_Object_Position_Pair(object,&heading.X);Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(object),point,0);}
  return 0x650000;
 }
 if(0.025f>=d->Value){Destroy_Object_ZI(object,1);return 0x650000;}
 if(d->Deadline<0){float delay=type->Delay;if(d->Override_Delay!=0 && localization::Region_As<std::int32_t>()!=3 && !o->Mode->Special)delay=d->Override_Delay;
  if(delay>=0 && (gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(object))!=o->Type->Animation ||  ::gameobject::Object_Animation_State(object)==2))d->Deadline=static_cast<std::int32_t>(static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*delay))+static_cast<std::uint32_t>(Frame_AAD()));
 }
 if(d->Deadline>=0){if(type->Immediate){if(Frame_AAD()>=d->Deadline)Destroy_Object_ZI(static_cast<Behavior_AAD*>(self)->Object,1);return 0x650000;}
  if(Frame_AAD()>=d->Deadline && d->Target!=0){d->Target=0;d->Duration=o->Type->Duration;d->Reciprocal=1.0f/d->Duration;}}
 const float omega=d->Reciprocal*2.0f;const float x=omega * *engine::simulation::Synchronizer_Field<float,0x24>();
 const float polynomial=((x*0.48f)*x+(x+1.0f))+((x*0.235f)*x)*x;const float attenuation=1.0f/polynomial;
 const float difference=d->Value-d->Target;const float temp=(difference*omega+d->Velocity) * *engine::simulation::Synchronizer_Field<float,0x24>();
 const float value=(temp+difference)*attenuation+d->Target;const float velocity=(d->Velocity-temp*omega)*attenuation;d->Value=value;d->Velocity=velocity;return 0x650000;
}
REIMPL_REPLACE(0x14058d430,leaf::Update_Death_Motion_AAD);
}

namespace {
static_assert(sizeof(WIN32_FIND_DATAA)==0x140);static_assert(offsetof(WIN32_FIND_DATAA,cFileName)==0x2c);
void Free_String_AAD(game_stl::String* s){if(s->Capacity>=16)game_stl::Deallocate_Bytes(s->Pointer,s->Capacity+1);}
void Make_String_AAD(game_stl::String* s,const char* text,std::uint64_t size){game_stl::Construct_Empty(s);leaf::Assign_String_TA(s,text,size);}
void* File_Cache_AAD(){return engine::ai::Get_Data_Manager();}
bool Dot_File_AAD(const char* name){return name[0]=='.' && (!name[1] || (name[1]=='.' && !name[2]));}
void Erase_Lua_Suffix_AAD(game_stl::String* name){
 const auto position=name->Size-4;if(name->Size<position){reimpl::original<void(*)()>(0x1400501e0)();__assume(0);}
 const auto count=name->Size-position<4?name->Size-position:4;name->Size-=count;char* data=name->Capacity>=16?name->Pointer:name->Buffer;std::memmove(data+position,data+position+count,name->Size-position+1);
}
// Inlined string concatenation allocation from 1404e7fa0..1404e80ef.
void Concat_Strings_AAD(game_stl::String* out,const game_stl::String* a,const game_stl::String* b){
 if(0x7fffffffffffffff-a->Size<b->Size){reimpl::original<void(*)()>(0x140022610)();__assume(0);}
 const auto total=a->Size+b->Size;out->Pointer=nullptr;out->Size=total;out->Capacity=15;
 char* data=out->Buffer;if(total>15){auto cap=total|15;if(cap>0x7fffffffffffffff)cap=0x7fffffffffffffff;else if(cap<22)cap=22;out->Pointer=static_cast<char*>(game_stl::Allocate_Bytes(cap+1));out->Capacity=cap;data=out->Pointer;}
 std::memmove(data,a->c_str(),a->Size);std::memmove(data+a->Size,b->c_str(),b->Size);data[total]=0;
}
}
namespace leaf {
std::uint32_t Load_Evaluator_Directory_AAD(void* self,std::uint8_t reload){
 Add_Lua_Search_Directory_UA("Data/Scripts/Evaluators/");
 if(reload)return 1;
 const std::string base=".\\Data\\Scripts\\Evaluators\\";
 WIN32_FIND_DATAA data{};auto* manager=The_Archive_Manager();
 void* handle=engine_io::Find_First(*manager,(base+"*.lua").c_str(),&data);
 std::uint8_t result=1;
 if(handle!=INVALID_HANDLE_VALUE){
  struct Search{void* Owner;void* Handle;~Search(){engine_io::Close_Search(Owner,Handle);}} search{manager,handle};
  do{if(!Dot_File_AAD(data.cFileName)){
   const std::string filename=data.cFileName;
   if(filename.size()<4){result=0;continue;}
   const std::string stem=filename.substr(0,filename.size()-4),full=base+filename;
   // The recovered result is the last processed file's result,initially true.
   result=static_cast<std::uint8_t>(Load_And_Cache_Script_ZU(self,&stem,0,0));
   if(result)Cache_File_Timestamp_QQ(File_Cache_AAD(),&full);
  }}while(engine_io::Find_Next(manager,handle,&data));
 }
 return result;
}
REIMPL_REPLACE(0x1405e8220,leaf::Load_Evaluator_Directory_AAD);
bool Load_Plan_Directories_AAD(void* self,std::uint8_t reload){
 const char* searches[]={"Data/Scripts/AI/","Data/Scripts/AI/SpaceMode/","Data/Scripts/AI/LandMode/","Data/Scripts/AI/StoryArc/","Data/Scripts/Interventions/"};
 const char* space_directory=".\\Data\\Scripts\\AI\\SpaceMode\\";
 const char* directories[]={".\\Data\\Scripts\\AI\\",space_directory,".\\Data\\Scripts\\AI\\LandMode\\",".\\Data\\Scripts\\AI\\StoryArc\\",".\\Data\\Scripts\\Interventions\\"};
 for(auto* directory:searches)Add_Lua_Search_Directory_UA(directory);
 bool found=false,result=true;auto* archive=The_Archive_Manager();
 for(auto* directory:directories){
  const std::string pattern=std::string(directory)+"*.lua";WIN32_FIND_DATAA data{};
  void* handle=engine_io::Find_First(*archive,pattern.c_str(),&data);
  if(handle==INVALID_HANDLE_VALUE){Debug_Printf_RZ("No plan definition files could be found in directory %s!\n",pattern.c_str());continue;}
  struct Search{void* Owner;void* Handle;~Search(){engine_io::Close_Search(Owner,Handle);}} search{archive,handle};found=true;
  do{if(!Dot_File_AAD(data.cFileName)){
   const std::string filename=data.cFileName,full=std::string(directory)+filename;
   if(reload&&Registry_File_Date_Matches_KZ(File_Cache_AAD(),&full))continue;
   // The original removes exactly four bytes and returns the last attempted result.
   // Reject an undersized filename instead of underflowing the substring position.
   if(filename.size()<4){result=false;continue;}
   const std::string name=filename.substr(0,filename.size()-4);
   // Only the SpaceMode plan set uses the new compound category reader.
   result=Load_Directory_Plan_ZW(self,&name,reload,directory==space_directory);
   if(!result)Debug_Printf_RZ("Unable to read lua script file %s!",full.c_str());
   else Cache_File_Timestamp_QQ(File_Cache_AAD(),&full);
  }}while(engine_io::Find_Next(archive,handle,&data));
 }
 return found&&result;
}
REIMPL_REPLACE(0x1404e7e30,leaf::Load_Plan_Directories_AAD);
}

namespace {
struct Cable_AAD {std::uint8_t Pad[0xd8];game_stl::Vector<void*> Paths;std::uint8_t Padf0[0x174];float Speed;std::uint8_t Pad268[0x20];std::uint8_t Release;};FIELD(Cable_AAD,Paths,0xd8);FIELD(Cable_AAD,Speed,0x264);FIELD(Cable_AAD,Release,0x288);
struct Cable_State_AAD {std::uint8_t Pad[0x138];std::int32_t Mode,Timer,Target;std::uint32_t Padding;Cable_AAD* Cable;};FIELD(Cable_State_AAD,Mode,0x138);FIELD(Cable_State_AAD,Timer,0x13c);FIELD(Cable_State_AAD,Target,0x140);FIELD(Cable_State_AAD,Cable,0x148);
struct Cable_Behavior_AAD {std::uint8_t Pad[0x18];game_stl::String Key;std::uint8_t Pad38[0x154];float Wait;};FIELD(Cable_Behavior_AAD,Key,0x18);FIELD(Cable_Behavior_AAD,Wait,0x18c);
struct Moving_AAD {std::uint8_t Pad[0xec];float Speed;};FIELD(Moving_AAD,Speed,0xec);
struct Spawn_Id_AAD {std::uint8_t Pad[0x50];std::int32_t Id;};FIELD(Spawn_Id_AAD,Id,0x50);
struct Cable_Object_AAD {std::uint8_t Pad[0x5c];float Health;std::uint8_t Pad60[0x18];Vec3_AAD Position;std::uint8_t Pad84[0x24];Moving_AAD* Moving;std::uint8_t Padb0[0x50];Cable_State_AAD* Data;std::uint8_t Pad108[0x1b8];Spawn_Id_AAD* Replacement;};FIELD(Cable_Object_AAD,Health,0x5c);FIELD(Cable_Object_AAD,Position,0x78);FIELD(Cable_Object_AAD,Moving,0xa8);FIELD(Cable_Object_AAD,Data,0x100);FIELD(Cable_Object_AAD,Replacement,0x2c0);
struct Crc_Target_AAD {std::uint8_t Pad[0x10];std::uint32_t Id;};FIELD(Crc_Target_AAD,Id,0x10);
struct Crc_Result_AAD {Crc_Target_AAD** Items;std::uint64_t Count;};FIELD(Crc_Result_AAD,Items,0);FIELD(Crc_Result_AAD,Count,8);
struct Weapon_Type_AAD {std::uint8_t Pad[0x4ec];float Delay;std::int32_t Count;std::uint8_t Pad4f4[0xd4c];void* Fire_Sound;std::uint8_t Pad1248[0x400];std::uint64_t Target_Mask;std::uint8_t Pad1650[0x798];std::int32_t Sound_Index;std::uint32_t Padding;std::uint64_t Weapon_Mask;};FIELD(Weapon_Type_AAD,Delay,0x4ec);FIELD(Weapon_Type_AAD,Count,0x4f0);FIELD(Weapon_Type_AAD,Fire_Sound,0x1240);FIELD(Weapon_Type_AAD,Target_Mask,0x1648);FIELD(Weapon_Type_AAD,Sound_Index,0x1de8);FIELD(Weapon_Type_AAD,Weapon_Mask,0x1df0);
struct Weapon_AAD {std::uint8_t Pad[0x28];std::uint8_t Active;};FIELD(Weapon_AAD,Active,0x28);
struct Armed_Object_AAD {std::uint8_t Pad[0x58];std::int32_t Owner;std::uint8_t Pad5c[0x1c];Vec3_AAD Position;std::uint8_t Pad84[0xd4];Weapon_AAD* Weapon;std::uint8_t Pad160[0x138];Weapon_Type_AAD* Type;std::uint8_t Pad2a0[0x100];std::uint8_t Flags;};FIELD(Armed_Object_AAD,Owner,0x58);FIELD(Armed_Object_AAD,Position,0x78);FIELD(Armed_Object_AAD,Weapon,0x158);FIELD(Armed_Object_AAD,Type,0x298);FIELD(Armed_Object_AAD,Flags,0x3a0);
struct Sound_Type_AAD {std::uint8_t Pad[0x2518];std::int32_t Own_Count;std::uint8_t Pad251c[0x44];std::int32_t Allied_Count;};FIELD(Sound_Type_AAD,Own_Count,0x2518);FIELD(Sound_Type_AAD,Allied_Count,0x2560);
struct Sound_Player_AAD {std::uint8_t Pad[0x4c];std::int32_t Id;std::uint8_t Pad50[0x18];Sound_Type_AAD* Type;};FIELD(Sound_Player_AAD,Id,0x4c);FIELD(Sound_Player_AAD,Type,0x68);
}
namespace leaf {
bool Advance_Cable_Capture_AAD(void* self,void* object){
 auto* b=static_cast<Cable_Behavior_AAD*>(self);auto* o=static_cast<Cable_Object_AAD*>(object);auto* d=o->Data;if(!d)return false;
 auto* entry=static_cast<Crc_Result_AAD*>(Find_Crc_Keyed_Entry(d,*reinterpret_cast<const std::string*>(&b->Key)));Cable_Object_AAD* target=nullptr;
 if(entry->Count>0)target=static_cast<Cable_Object_AAD*>(collision::Find_Object_By_Id(Registry_AAD(),entry->Items[0]->Id));else if(d->Target>=0)target=static_cast<Cable_Object_AAD*>(collision::Find_Object_By_Id(Registry_AAD(),static_cast<std::uint32_t>(d->Target)));
 if(!d->Cable)return false;
 if(!target){leaf::Set_Cable_Particle_Fixed_ACH(d->Cable,0,0);d->Cable->Release=1;d->Cable->Speed=70;leaf::al3DCable_Remove_Collision_Body_ACL(d->Cable,0);d->Cable=nullptr;d->Timer=-1;d->Target=-1;d->Mode=7;return false;}
 Set_Cable_Collision_PH(self,d->Cable,1,target,0);Advance_Path_Position_QR(self,object,target,d,0);Advance_Path_Position_QR(self,object,target,d,static_cast<std::int32_t>(d->Cable->Paths.Last-d->Cable->Paths.First)-1);
 d->Timer=static_cast<std::int32_t>(static_cast<std::uint32_t>(d->Timer)+1);if(d->Timer<=30)return false;d->Cable->Speed=70;
 if(!(target->Moving->Speed>0) && !(Sum_Remaining_Paths_QL(target->Moving,&target->Position.X)>(0x1.a36e2ep-14f))){d->Mode=5;auto wait=_mm_cvttss_si32(_mm_set_ss(b->Wait));d->Timer=wait<70?70:wait;Refresh_Object_Then_Forward(target);Lock_Current_Orders_ZH(target,1);return true;}
 d->Cable->Release=1;leaf::al3DCable_Remove_Collision_Body_ACL(d->Cable,0);d->Mode=6;d->Timer=-1;Take_Damage_ZT(target,8,target->Health,object,nullptr,nullptr,nullptr,0,1,~0u,0,nullptr,0,nullptr);Remove_Named_Object_Effect(self,object,target,0);d->Target=target->Replacement?target->Replacement->Id:-1;return true;
}
REIMPL_REPLACE(0x1406f3800,leaf::Advance_Cable_Capture_AAD);
bool Fire_Weapon_At_Object_AAD(void*,void* source,void* target){
 auto* s=static_cast<Armed_Object_AAD*>(source);auto* t=static_cast<Armed_Object_AAD*>(target);if(!s||!t)return false;auto* weapon=s->Weapon;if(!weapon||Range_Fraction_Of_Global_Clamped(weapon)<1.0f||!s->Type||!t->Type||(t->Flags&0x40)||Relate_Flag_Owner_Pair_Entry(t,static_cast<std::uint32_t>(s->Owner),0)==1)return false;
 if(!(t->Type->Target_Mask&s->Type->Weapon_Mask)||s==t||!s->Type)return false;
 Position_Request_AAD request;Construct_Object_Scale_Record_WS(&request,s);request.Target=t;Spawn_Projectile_ZU(&request);auto* type=s->Type;
 if(type->Fire_Sound){Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<void,0x0>(),type->Fire_Sound,&s->Position,s,0,0);type=s->Type;}
 const float scale=Float_4E8_Per_Count_158(type,s);reimpl::original<void(*)(void*,const void*,float,std::int32_t,float)>(0x140491770)(weapon,t,scale,type->Count,type->Delay);weapon->Active=0;
 auto* player=static_cast<Sound_Player_AAD*>(Current_Pointer(::players::Primary_Field<void>()));if(!player)return true;auto index=s->Type->Sound_Index;if(index<0)return true;void* sound;
 if(s->Owner!=player->Id && !Flag_Table_Is_Clear_For_Entry(player,collision::Find_Owner_By_Index(::players::Primary_Field<void>(),s->Owner))){if(!collision::Owners_Related(player,collision::Find_Owner_By_Index(::players::Primary_Field<void>(),s->Owner))||index>=player->Type->Allied_Count)return true;sound=reimpl::original<void*(*)(void*,std::int32_t)>(0x14033e600)(player->Type,index);}
 else {if(index>=player->Type->Own_Count)return true;sound=reimpl::original<void*(*)(void*,std::int32_t)>(0x14033e660)(player->Type,index);}
 if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0,0,0);return true;
}
REIMPL_REPLACE(0x140491cd0,leaf::Fire_Weapon_At_Object_AAD);
}

namespace {
struct Spawn_State_AAD {std::uint8_t Pad[0x2d8];Vec3_AAD Position;std::uint32_t Source,Spawned;};FIELD(Spawn_State_AAD,Position,0x2d8);FIELD(Spawn_State_AAD,Source,0x2e4);FIELD(Spawn_State_AAD,Spawned,0x2e8);
struct Spawn_Type_AAD {std::uint8_t Pad[0x4bc];float Scale;std::uint8_t Pad4c0[0x1dd8];game_stl::String Bone;};FIELD(Spawn_Type_AAD,Scale,0x4bc);FIELD(Spawn_Type_AAD,Bone,0x2298);
struct Spawn_Object_AAD {std::uint8_t Pad[0x50];std::uint32_t Id;std::uint8_t Pad54[0x24];Vec3_AAD Position;std::uint8_t Pad84[0x7c];Spawn_State_AAD* Data;std::uint8_t Pad108[0x190];Spawn_Type_AAD* Type;void* Model;std::uint8_t Pad2a8[0xf8];std::uint8_t Flags;};FIELD(Spawn_Object_AAD,Id,0x50);FIELD(Spawn_Object_AAD,Position,0x78);FIELD(Spawn_Object_AAD,Data,0x100);FIELD(Spawn_Object_AAD,Type,0x298);FIELD(Spawn_Object_AAD,Model,0x2a0);FIELD(Spawn_Object_AAD,Flags,0x3a0);
struct Spawn_Behavior_AAD {std::uint8_t Pad[0x180];float Distance;std::uint32_t Padding;game_stl::String Type_Name;};FIELD(Spawn_Behavior_AAD,Distance,0x180);FIELD(Spawn_Behavior_AAD,Type_Name,0x188);
// Constructor 140549d70 writes 0x50 bytes; +18 is a dword bone, +38 type override.
struct Spawn_Request_AAD {void* Source;std::uint8_t Unwritten[0x10];std::int32_t Bone;std::uint32_t Padding;void* Target;Vec3_AAD Position;std::int32_t Target_Bone;void* Type;float Category;std::uint32_t Mask;float Scale;std::uint8_t Probe,Result;std::uint16_t Tail;};FIELD(Spawn_Request_AAD,Bone,0x18);FIELD(Spawn_Request_AAD,Target,0x20);FIELD(Spawn_Request_AAD,Position,0x28);FIELD(Spawn_Request_AAD,Type,0x38);FIELD(Spawn_Request_AAD,Scale,0x48);FIELD(Spawn_Request_AAD,Probe,0x4c);static_assert(sizeof(Spawn_Request_AAD)==0x50);
}
namespace leaf {
std::uintptr_t Update_Spawn_Approach_AAD(void* self,void* object){
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 14071420a: RCX mode; EAX state.
 if(Slot_AAD<std::int32_t(*)(void*)>(mode,28)(mode)!=1 || !object)return 0;
 auto* o=static_cast<Spawn_Object_AAD*>(object);auto* d=o->Data;if(!d)return 0;auto* b=static_cast<Spawn_Behavior_AAD*>(self);
 auto transition=[&](){// signature from call site 14071445d/14071461c: RCX self, RDX object, R8D=3; R9 volatile, tail pass-through rule 9.
  return Slot_AAD<std::uintptr_t(*)(void*,void*,std::uint32_t,std::uintptr_t)>(self,15)(self,object,3,0);};
 auto query=[&](){// signature from call sites 140714406/419/5a3/5ba: RCX object, EDX=0x4e, RAX interface.
  return Slot_AAD<void*(*)(void*,std::uint32_t)>(object,2)(object,0x4e);};
 const auto animation=gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(object));
 if(animation==0x6c){if(d->Spawned==0x3fffff){const float elapsed=gameobject::Get_Unknown2A0_Float_Or_Minus_One(reinterpret_cast<GameObjectClass*>(object));const auto frames=reimpl::original<std::int32_t(*)(void*)>(0x140395570)(object);
  if(elapsed>static_cast<float>(frames/2)){d=o->Data;if(d){auto* type=static_cast<Spawn_Type_AAD*>(Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),b->Type_Name.c_str()));if(!type)return 0;
   void* model=game::Get_Hierarchy_Model(o->Model);void* source=collision::Find_Object_By_Id(Registry_AAD(),d->Source);Spawn_Request_AAD request;Construct_Object_Scale_Record_WS(&request,object);request.Position=d->Position;request.Scale=type->Scale;request.Probe=0;request.Result=1;request.Type=type;request.Target=source;request.Bone=Find_Owner_String_Index_RW(model,o->Type->Bone.c_str());
   auto* spawned=static_cast<Spawn_Object_AAD*>(Spawn_Projectile_ZU(&request));if(spawned){d->Spawned=spawned->Id;Change_Object_Animation_YF(spawned,0x6f,0xffff,1,0.1f,3.0f,0,0,0,0);if(!query())return 0;void* interface=query();if(interface)reimpl::original<void(*)(void*,void*)>(0x140635450)(interface,object);return 0;}
  }return transition();}}
  if( ::gameobject::Object_Animation_State(object)==2)Change_Object_Animation_YF(object,0x6d,0xffff,1,0.1f,1.0f,0,0,0,0);return 0;
 }
 if(animation==0x6d){auto* target=d->Spawned==0x3fffff?nullptr:static_cast<Spawn_Object_AAD*>(collision::Find_Object_By_Id(Registry_AAD(),d->Spawned));if(!target||(target->Flags&0x42))return transition();float dy=o->Position.Y-target->Position.Y,dx=o->Position.X-target->Position.X,dz=o->Position.Z-target->Position.Z;float distance=foundation::Square_Root((dy*dy+dx*dx)+dz*dz);if(!(b->Distance>distance))return 0;Change_Object_Animation_YF(object,0x6e,0xffff,0,0.1f,3.0f,0,0,0,0);if(!query())return 0;void* interface=query();if(interface)reimpl::original<void(*)(void*,void*)>(0x140635310)(interface,object);return 0;}
 if(animation==0x6e &&  ::gameobject::Object_Animation_State(object)==2)return transition();return 0;
}
REIMPL_REPLACE(0x1407141f0,leaf::Update_Spawn_Approach_AAD);
}

namespace {
struct Script_Node_AAD {Script_Node_AAD* Next;Script_Node_AAD* Previous;game_stl::String Name;void* Value;};FIELD(Script_Node_AAD,Next,0);FIELD(Script_Node_AAD,Previous,8);FIELD(Script_Node_AAD,Name,0x10);FIELD(Script_Node_AAD,Value,0x30);
struct Script_Bucket_AAD {Script_Node_AAD* First;Script_Node_AAD* Last;};FIELD(Script_Bucket_AAD,First,0);FIELD(Script_Bucket_AAD,Last,8);
struct Script_Map_AAD {std::uint64_t Policy;Script_Node_AAD* Head;std::uint64_t Size;Script_Bucket_AAD* Buckets;void* Buckets_Last;void* Buckets_End;std::uint64_t Mask;};FIELD(Script_Map_AAD,Head,8);FIELD(Script_Map_AAD,Size,0x10);FIELD(Script_Map_AAD,Buckets,0x18);FIELD(Script_Map_AAD,Mask,0x30);
struct Script_Directory_AAD {void* Vtable;Script_Map_AAD Map;};FIELD(Script_Directory_AAD,Map,8);
struct Script_Search_AAD {void* First;Script_Node_AAD* Node;};FIELD(Script_Search_AAD,Node,8);static_assert(sizeof(Script_Search_AAD)==16);
Script_Node_AAD* Find_Script_AAD(Script_Directory_AAD* self,const game_stl::String* name){auto* key=leaf::Uppercase_Thread_String_UB(name);auto hash=reimpl::original<std::uint64_t(*)(void*,const void*)>(0x14011f9c0)(&self->Map,key);Script_Search_AAD out;auto* result=static_cast<Script_Search_AAD*>(leaf::Find_String_Hash_Position_KO(&self->Map,&out,key,hash));return result->Node?result->Node:self->Map.Head;}
}
namespace leaf {
std::uint32_t Load_Script_Directory_State_AAD(void* self,void* reader){
 auto* s=static_cast<Script_Directory_AAD*>(self);auto* r=static_cast<ChunkReaderClass*>(reader);game_stl::String name;game_stl::Construct_Empty(&name);std::uint8_t success=1;
 while(r->Open_Chunk()){const auto chunk=r->Cur_Chunk_Id();if(chunk==0)success&=static_cast<std::uint8_t>(r->Read_String(reinterpret_cast<std::string*>(&name),nullptr));else if(chunk==1){auto* node=Find_Script_AAD(s,&name);void* retained=node!=s->Map.Head?node->Value:nullptr;
  if(retained){
   // signature from call site 1405e7aa0: RCX script; slot 0 retain, result unused.
   Slot_AAD<void(*)(void*)>(retained,0)(retained);node=Find_Script_AAD(s,&name);
   if(node!=s->Map.Head){if(node->Value){// signature from call site 1405e7af5: RCX directory, RDX node value defined after prior call.
     Slot_AAD<void(*)(void*,void*)>(self,3)(self,node->Value);}
    const auto hash=reimpl::original<std::uint64_t(*)(void*,const void*)>(0x14011f9c0)(&s->Map,&node->Name);auto& bucket=s->Map.Buckets[hash&s->Map.Mask];if(bucket.Last==node){if(bucket.First==node)bucket.First=bucket.Last=s->Map.Head;else bucket.Last=node->Previous;}else if(bucket.First==node)bucket.First=node->Next;
    --s->Map.Size;node->Previous->Next=node->Next;node->Next->Previous=node->Previous;Free_Named_Object_IZ_Entry(&s->Map.Head,node);
   }
   // signature from call site 1405e7b6c: RCX retained script, slot 1 release.
   Slot_AAD<void(*)(void*)>(retained,1)(retained);
  }
  Load_And_Cache_Script_ZU(self,&name,0,1);node=Find_Script_AAD(s,&name);void* script=node!=s->Map.Head?node->Value:nullptr;
  if(script){// signature from call sites 1405e7bea/1405e7c0a: RCX script, slots 0 retain/1 release.
   Slot_AAD<void(*)(void*)>(script,0)(script);success&=static_cast<std::uint8_t>(Load_Script_ZF(script,reader));Slot_AAD<void(*)(void*)>(script,1)(script);}
 }r->Close_Chunk();}Free_String_AAD(&name);return success;
}
REIMPL_REPLACE(0x1405e79d0,leaf::Load_Script_Directory_State_AAD);
}
namespace {
struct Surface_List_AAD {std::uint8_t Pad[0xe0];Armed_Object_AAD** Objects;std::int32_t Count;};FIELD(Surface_List_AAD,Objects,0xe0);FIELD(Surface_List_AAD,Count,0xe8);
struct Surface_Planet_AAD {std::uint8_t Pad[0xb8];Surface_List_AAD* Surface;std::uint8_t Padc0[0x1d8];Named_Type_AAD* Type;};FIELD(Surface_Planet_AAD,Surface,0xb8);FIELD(Surface_Planet_AAD,Type,0x298);
struct Team_Behavior_AAD {std::uint8_t Pad[0x28];void* Owner;};FIELD(Team_Behavior_AAD,Owner,0x28);
}
namespace leaf {
void Retreat_Surface_Objects_AAD(void* self,void* planet,std::int32_t owner,std::uint8_t alternate){
 if(!planet)return;auto* p=static_cast<Surface_Planet_AAD*>(planet);auto* surface=p->Surface;if(surface->Count<1)return;auto* fleet=static_cast<Spawn_Id_AAD*>(Create_Galactic_Fleet_ZY(self,owner));
 // signature from call sites 1402ba8b9/1402ba8f6: RCX object, EDX selector (4/5), RAX interface.
 auto* team=static_cast<Team_Behavior_AAD*>(Slot_AAD<void*(*)(void*,std::uint32_t)>(fleet,2)(fleet,4));
 for(std::int32_t i=0;i<surface->Count;++i){auto* object=surface->Objects[i];auto* behavior=static_cast<Team_Behavior_AAD*>(Slot_AAD<void*(*)(void*,std::uint32_t)>(object,2)(object,5));if(!(object->Flags&2)&&object->Owner==owner){Detach_Unit_Effect_WL(behavior,behavior->Owner,planet);Attach_Team_Member_WE(team,team->Owner,object);auto* type=reinterpret_cast<Named_Type_AAD*>(object->Type);leaf::Debug_Printf_RZ("%s: Retreating %s from surface.\012",p->Type->Name.c_str(),type->Name.c_str());--i;}}
 if(static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(team,team->Owner))==0)Destroy_Object_ZI(fleet,1);
 else {Attach_Fleet_To_Planet_XL(team,fleet,planet,-2,0);Set_Fleet_Tether_Target_YL(team,team->Owner,nullptr,0);
  void* destination=alternate?Find_Nearest_Eligible_Alternate_Object_CV(self,planet,owner,nullptr):Find_Nearest_Eligible_Owner_Object_CV(self,planet,owner,nullptr);
  if(!destination)destination=alternate?Find_Nearest_Eligible_Owner_Object_CV(self,planet,owner,nullptr):Find_Nearest_Eligible_Alternate_Object_CV(self,planet,owner,nullptr);
  if(!destination)destination=Find_Nearest_Eligible_Any_Owner_Object_CV(self,planet,nullptr);if(!destination)destination=Find_Nearest_Eligible_Object_CV(self,planet,planet);if(!destination)destination=planet;
  void* event=game_stl::Game_New(0x50);if(event){event=reimpl::original<void*(*)(void*)>(0x1403af290)(event);if(event){// signature from call site 1402baa7c: RCX event, slot 0 retain.
    Slot_AAD<void(*)(void*)>(event,0)(event);}}
  Set_Dword_Pair_SD(event,static_cast<std::uint32_t>(fleet->Id),static_cast<std::uint32_t>(static_cast<Spawn_Id_AAD*>(destination)->Id));
  // signature from call sites 1402baa97/1402baaa0: RCX event, slots 4 execute/1 release.
  Slot_AAD<void(*)(void*)>(event,4)(event);Slot_AAD<void(*)(void*)>(event,1)(event);
 }
 for(std::int32_t i=static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(team,fleet))-1;i>=0;--i){void* object=leaf_h::Holder_Pointer_At_Or_Null(team,reinterpret_cast<leaf_h::PointerHolderOwner*>(fleet),static_cast<std::uint32_t>(i));if(object){auto* signal=static_cast<Signal_Link_AAD*>(object);Dispatch_Optional_Signal_UB(statics::Signal_Generator(),&signal->Begin,0x1b,0);}}
}
REIMPL_REPLACE(0x1402ba850,leaf::Retreat_Surface_Objects_AAD);
}

namespace {
struct Box_AAD {Vec3_AAD Center,Extent;};FIELD(Box_AAD,Center,0);FIELD(Box_AAD,Extent,12);static_assert(sizeof(Box_AAD)==24);
struct Matrix_AAD {float Rows[3][4];};static_assert(sizeof(Matrix_AAD)==48);
struct Crush_Type_AAD {std::uint8_t Pad[0x18];std::uint8_t Crushable,Crusher,Special_Crushable,Explicit_Boxes;std::uint8_t Pad1c[0x2bc];game_stl::Vector<Box_AAD> Boxes;std::uint8_t Pad2f0[0x7c];std::uint32_t Cause;};FIELD(Crush_Type_AAD,Crushable,0x18);FIELD(Crush_Type_AAD,Crusher,0x19);FIELD(Crush_Type_AAD,Special_Crushable,0x1a);FIELD(Crush_Type_AAD,Explicit_Boxes,0x1b);FIELD(Crush_Type_AAD,Boxes,0x2d8);FIELD(Crush_Type_AAD,Cause,0x36c);
struct Render_Proxy_AAD {void* Vtable;};FIELD(Render_Proxy_AAD,Vtable,0);
struct Crush_Object_AAD {std::uint8_t Pad[0x28];Render_Proxy_AAD Proxy;std::uint8_t Pad30[0x28];std::int32_t Owner;std::uint8_t Pad5c[0x1c];Vec3_AAD Position;std::uint8_t Pad84[0x1c4];Matrix_AAD Transform;std::uint8_t Pad278[0x20];Crush_Type_AAD* Type;void* Model;};FIELD(Crush_Object_AAD,Proxy,0x28);FIELD(Crush_Object_AAD,Owner,0x58);FIELD(Crush_Object_AAD,Position,0x78);FIELD(Crush_Object_AAD,Transform,0x248);FIELD(Crush_Object_AAD,Type,0x298);FIELD(Crush_Object_AAD,Model,0x2a0);
float Abs_AAD(float value){return std::bit_cast<float>(std::bit_cast<std::uint32_t>(value)&0x7fffffff);}
float Max_Second_AAD(float a,float b){return a>b?a:b;}
}
namespace leaf {
std::uint32_t Update_Crush_Collisions_AAD(void* self,void* object,std::uint32_t frame){
 reinterpret_cast<BehaviorClass*>(self)->BehaviorClass::Update(reinterpret_cast<GameObjectClass*>(object),static_cast<std::int32_t>(frame));if(!GameObjectClass_Has_Active_Orders_OI(object))return 0x650000;auto* o=static_cast<Crush_Object_AAD*>(object);game_stl::Vector<Box_AAD> boxes{};
 if(o->Type->Explicit_Boxes)Assign_Words24_Vector_SP(&boxes,o->Type->Boxes.First,o->Type->Boxes.Last);
 else {void* model=o->Model;if(!model)return 0x650000;if(!game::Get_Hierarchy_Model(model))return 0x650000;game_stl::Vector<std::int32_t> bones{};const auto count=static_cast<std::int32_t>(Find_Matching_Item_Indices_TX(game::Get_Hierarchy_Model(model),"CRUSHER",&bones));
  for(std::int64_t i=0;i<count;++i){void* node=Pair16_Value_At(game::Get_Hierarchy_Model(model),bones.First[i]);if(node){struct Box_Output {Box_AAD Box;std::uint8_t Tail[24];};Box_Output out;
   // signature from call site 14062a0b9: RCX node, RDX stack output (0x30-byte scratch), return unused; R8 addresses vtable only.
   Slot_AAD<void(*)(void*,void*)>(node,10)(node,&out);if(boxes.Last==boxes.End)Insert_Six_Words_SH(&boxes,boxes.Last,&out.Box);else *boxes.Last++=out.Box;}}
  if(bones.First)game_stl::Free_Storage(&bones);
 }
 const auto count=static_cast<std::int32_t>(boxes.Last-boxes.First);float minz=(0x1.fffffep+127f),miny=minz,minx=minz,maxy=(-0x1.fffffep+127f),maxx=maxy;
 for(std::int32_t i=0;i<count;++i){const auto& b=boxes.First[i];float v=b.Center.X+b.Extent.X;if(!(maxx>v))maxx=v;v=b.Center.Y+b.Extent.Y;if(!(maxy>v))maxy=v;v=b.Center.X-b.Extent.X;if(!(v>minx))minx=v;v=b.Center.Y-b.Extent.Y;if(!(v>miny))miny=v;v=b.Center.Z-b.Extent.Z;if(!(v>minz))minz=v;}
 const float yspan=maxy-miny,xzspan=maxx-minz,xspan=maxx-minx;float candidate=Abs_AAD(yspan)>Abs_AAD(xzspan)?yspan:xzspan;float span=Abs_AAD(xspan)>Abs_AAD(candidate)?xspan:(Abs_AAD(yspan)>Abs_AAD(xzspan)?yspan:xzspan);
 auto* bounds=static_cast<Box_AAD*>(GameObject_Get_Bounds_PA(object));float radius=Max_Second_AAD(Abs_AAD(span),bounds->Extent.X);radius=Max_Second_AAD(radius,bounds->Extent.Y);radius=Max_Second_AAD(radius,bounds->Extent.Z);Matrix_AAD matrix=o->Transform,inverse;Invert_Affine_Matrix_RC(&matrix,&inverse);matrix=inverse;
 const auto players=static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);
 for(std::int32_t i=0;i<players;++i){auto* player=static_cast<Player_Id_AAD*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));if(!player)continue;if(!collision::Owners_Related(player,collision::Find_Owner_By_Index(::players::Primary_Field<void>(),o->Owner)))continue;
  Vec3_AAD position=o->Position;auto* list=static_cast<DynamicVectorClass<Crush_Object_AAD*>*>(Query_Radius_Objects_VY(Registry_AAD(),-1,player->Id,&position.X,radius/2.0f,0x7fffffff,0));const auto capacity=list->VectorMax;const bool heap=list->IsAllocated!=0;Crush_Object_AAD** copy=nullptr;std::int32_t copied=0;
  if(capacity){const auto bytes=static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity))*8;if(heap){const auto processHeap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();copy=static_cast<Crush_Object_AAD**>((*reimpl::at<LPVOID(*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(processHeap,0,bytes));}else copy=static_cast<Crush_Object_AAD**>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(bytes));
   copied=list->ActiveCount;for(std::int32_t n=0;n<copied;++n){copy[n]=list->Vector[n];copied=list->ActiveCount;}}
  for(std::int64_t n=0;n<copied;++n){auto* target=copy[n];if(!((target->Type->Special_Crushable&&o->Type->Crusher)||target->Type->Crushable))continue;if(!o->Type->Crusher&&!gameobject::Check_Type_Slots(reinterpret_cast<GameObjectClass*>(target),2))continue;
   // signature from call site 14062a5da: RCX embedded render proxy, RAX bounds pointer.
   auto* targetBox=Slot_AAD<Box_AAD*(*)(void*)>(&target->Proxy,1)(&target->Proxy);const Box_AAD world=*targetBox;Box_AAD local;float* centers=&local.Center.X;float* extents=&local.Extent.X;
   for(std::size_t row=0;row<3;++row){const auto& r=matrix.Rows[row];centers[row]=((world.Center.X*r[0]+r[3])+world.Center.Y*r[1])+world.Center.Z*r[2];extents[row]=((Abs_AAD(world.Extent.X*r[0])+0.0f)+Abs_AAD(world.Extent.Y*r[1]))+Abs_AAD(world.Extent.Z*r[2]);}
   for(std::int32_t box=0;box<count;++box)if(Classify_Box_Against_Box_BV(&local,&boxes.First[box])==8){const auto cause=o->Type->Cause;Vec3_AAD heading;Direction_To_Euler_BV(&heading,&target->Position,&o->Position);Set_Object_Position_Pair(target,&heading.X);Take_Damage_ZT(target,cause,1000000.0f,object,nullptr,nullptr,nullptr,0,0,~0u,0,nullptr,0,nullptr);break;}
  }
  if(copy){if(heap){const auto processHeap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<BOOL(*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(processHeap,0,copy);}else game_stl::Game_Delete(copy,0);}
 }
 if(boxes.First)game_stl::Free_Storage(&boxes);return 0x650000;
}
REIMPL_REPLACE(0x140629fa0,leaf::Update_Crush_Collisions_AAD);
}

namespace {
struct Landing_State_AAD {std::uint8_t Pad[0x14];Vec3_AAD Direction;std::uint8_t Pad20[0xc];Vec3_AAD Start;std::uint8_t Pad38[0x24];std::int32_t Frame;std::uint8_t Pad60[0x200];std::uint8_t Complete;std::uint8_t Pad261[0x51];std::uint8_t Transition;};FIELD(Landing_State_AAD,Direction,0x14);FIELD(Landing_State_AAD,Start,0x2c);FIELD(Landing_State_AAD,Frame,0x5c);FIELD(Landing_State_AAD,Complete,0x260);FIELD(Landing_State_AAD,Transition,0x2b2);
struct Landing_Mode_AAD {std::uint8_t Pad[0x628];Vec3_AAD Center;};FIELD(Landing_Mode_AAD,Center,0x628);
struct Landing_Object_AAD {std::uint8_t Pad[0x58];std::int32_t Owner;std::uint8_t Pad5c[0x1c];Vec3_AAD Position;std::uint8_t Pad84[0x21c];void* Model;std::uint8_t Pad2a8[0x10];Landing_Mode_AAD* Mode;std::uint8_t Pad2c0[0x8b];std::int8_t Visibility_Index;std::uint8_t Pad34c[0x56];std::uint8_t Flags;};FIELD(Landing_Object_AAD,Owner,0x58);FIELD(Landing_Object_AAD,Position,0x78);FIELD(Landing_Object_AAD,Model,0x2a0);FIELD(Landing_Object_AAD,Mode,0x2b8);FIELD(Landing_Object_AAD,Visibility_Index,0x34b);FIELD(Landing_Object_AAD,Flags,0x3a2);
struct Landing_Behavior_AAD {std::uint8_t Pad[0x28];Landing_Object_AAD* Object;};FIELD(Landing_Behavior_AAD,Object,0x28);
struct Landing_Faction_AAD {std::uint8_t Pad[0x6b0];void* Sound;};FIELD(Landing_Faction_AAD,Sound,0x6b0);
struct Landing_Player_AAD {std::uint8_t Pad[0x68];Landing_Faction_AAD* Type;};FIELD(Landing_Player_AAD,Type,0x68);
}
namespace leaf {
bool Update_Landing_Motion_AAD(void* self,void* state,std::uint32_t* interval){
 *interval=0x650000;auto* b=static_cast<Landing_Behavior_AAD*>(self);auto* d=static_cast<Landing_State_AAD*>(state);auto frame=d->Frame;
 if(frame==-1){const float low=*engine::camera::Motion_Field<float,0x1ac>(),high=*engine::camera::Motion_Field<float,0x1b0>();float fraction=0.5f;
  if(high-low>1.0f){const float speed=*engine::camera::Motion_Field<float,0x16c>();const Vec3_AAD axis{*engine::camera::Motion_Field<float,0x198>(),*engine::camera::Motion_Field<float,0x19c>(),*engine::camera::Motion_Field<float,0x1a0>()};auto* object=b->Object;const auto start=d->Start,position=object->Position;const auto center=object->Mode->Center;
   const float plane=((speed*d->Direction.Y+center.Y)*axis.Y+(speed*d->Direction.X+center.X)*axis.X)+(speed*d->Direction.Z+center.Z)*axis.Z;
   const float denominator=((start.Y-position.Y)*axis.Y+(start.X-position.X)*axis.X)+(start.Z-position.Z)*axis.Z;
   const float numerator=((plane*axis.Y-position.Y)*axis.Y+(plane*axis.X-position.X)*axis.X)+(plane*axis.Z-position.Z)*axis.Z;
   Vec3_AAD point;const float absolute=static_cast<float>(foundation::Absolute(static_cast<double>(denominator)));
   if(!(absolute>=(0x1.a36e2ep-14f)))point={0,0,0};else {const float ratio=numerator/denominator;point={position.X+ratio*(start.X-position.X),(start.Y-position.Y)*ratio+position.Y,(start.Z-position.Z)*ratio+position.Z};}
   const float dx=start.X-point.X,dy=start.Y-point.Y,dz=start.Z-point.Z;const float distance=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);fraction=1.0f-(distance-low)/(high-low);
   auto bits=[](float value){return std::bit_cast<std::uint32_t>(value);};
   Log_Masked_Stack_UT(0x10,"CLD: %f, %f, %f (%08X, %08X, %08X)\nCV: %f, %f, %f (%08X, %08X, %08X)\nCDD: %f, %f, %f (%08X, %08X, %08X)\nHEP: %f, %f, %f (%08X, %08X, %08X)\nIHyperD: %f (%08X)\nMinD: %f (%08X)\nMaxD: %f (%08X)\n",static_cast<double>(point.X),static_cast<double>(point.Y),static_cast<double>(point.Z),bits(point.X),bits(point.Y),bits(point.Z),static_cast<double>(d->Direction.X),static_cast<double>(d->Direction.Y),static_cast<double>(d->Direction.Z),bits(d->Direction.X),bits(d->Direction.Y),bits(d->Direction.Z),static_cast<double>(axis.X),static_cast<double>(axis.Y),static_cast<double>(axis.Z),bits(axis.X),bits(axis.Y),bits(axis.Z),static_cast<double>(start.X),static_cast<double>(start.Y),static_cast<double>(start.Z),bits(start.X),bits(start.Y),bits(start.Z),static_cast<double>(speed),bits(speed),static_cast<double>(low),bits(low),static_cast<double>(high),bits(high));
   if(0.0f>fraction)fraction=0;else fraction=1.0f<fraction?1.0f:fraction;
  }else fraction=1.0f<fraction?1.0f:fraction;
  const auto phase=_mm_cvttss_si32(_mm_set_ss(fraction*4.0f));frame=static_cast<std::int32_t>(static_cast<std::uint32_t>(foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),1,4))+static_cast<std::uint32_t>(phase)*5);if(frame<0)frame=0;else if(frame>24)frame=24;d->Frame=frame;
 }
 auto visible=[&](std::uint8_t hidden){Set_Flag_Pair(b->Object->Model,hidden);if(hidden)b->Object->Flags|=1;else b->Object->Flags&=0xfe;};
 auto query=[&](std::uint32_t selector){// signature from call sites 140627271/140627410/14062742f: RCX object, EDX selector, RAX interface.
  return Slot_AAD<void*(*)(void*,std::uint32_t)>(b->Object,2)(b->Object,selector);};
 if(*engine::camera::Motion_Field<std::uint8_t,0x34f>()){if(!*events::Scheduled_Field<std::uint8_t,0xbe>())visible(1);return true;}
 frame=static_cast<std::int32_t>(static_cast<std::uint32_t>(frame)+1);if(frame>=150){if(d->Complete==1)Restore_Locomotion_From_State_ZW(self,state);return true;}d->Frame=frame;
 if(frame<25){if(!*events::Scheduled_Field<std::uint8_t,0xbe>())visible(1);void* behavior=query(0x18);if(behavior&&!Has_Positive_Count_SB(behavior)){// signature from call site 140627296: RCX behavior; RDX vtable scratch only; return unused.
   Slot_AAD<void(*)(void*)>(behavior,24)(behavior);}return true;}
 if(d->Transition&&frame<35&&!*events::Scheduled_Field<std::uint8_t,0xbe>())visible(1);
 if(frame==35){auto* player=static_cast<Landing_Player_AAD*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),b->Object->Owner));void* sound=player->Type->Sound;if(sound)Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,b->Object,0,0);
  const auto related=Child_Id_Lookup_Then_Flag_Clear(b->Object,Current_Pointer(::players::Primary_Field<void>()),0);if(related==1||b->Object->Visibility_Index==-1)visible(0);else {const auto owner=Current_Pointer_Field_4C(::players::Primary_Field<void>());if(!Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),owner,b->Object,0)||!engine::visibility::Fog_Of_War_Enabled())visible(0);}
  if(d->Transition){gameobject::Set_Light_Effect_State(reinterpret_cast<GameObjectClass*>(b->Object),6);Vec3_AAD zero{0,0,0};gameobject::Set_Light_Effect_Chunk1(reinterpret_cast<GameObjectClass*>(b->Object),reinterpret_cast<const std::int32_t*>(&zero));const auto frames=static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*4);gameobject::Set_Light_Effect_Float_24(reinterpret_cast<GameObjectClass*>(b->Object),115.0f/static_cast<float>(frames));Ensure_Holder_And_Set_Ratio_Entry(b->Object);void* attachment=query(0x4b);Remove_Object_Attachment_TC(b->Object,attachment);}
 }else if(frame==120){void* behavior=query(0x18);if(behavior){// signature from call site 14062743d: RCX behavior, return unused; R8 holds vtable only.
   Slot_AAD<void(*)(void*)>(behavior,23)(behavior);}}
 const auto direction=d->Direction;const float step=reimpl::original<float(*)(void*,std::int32_t)>(0x14049d400)(engine::camera::Motion_Field<void,0x0>(),frame);auto* o=b->Object;Vec3_AAD position{o->Position.X+direction.X*step,o->Position.Y+direction.Y*step,o->Position.Z+direction.Z*step};Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(o),&position.X,0);
 if(::leaf::Target48_Flag30_Or_True_J_Entry(b->Object->Model)&&!d->Transition){const float dx=position.X-d->Start.X,dy=position.Y-d->Start.Y,dz=position.Z-d->Start.Z;const float distance=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);if(7000.0f>distance){visible(0);gameobject::Set_Light_Effect_State(reinterpret_cast<GameObjectClass*>(b->Object),0);}}return true;
}
REIMPL_REPLACE(0x140626c80,leaf::Update_Landing_Motion_AAD);
}

namespace {
struct Color_AAD {float R,G,B,A;};static_assert(sizeof(Color_AAD)==16);
struct Vec2_AAD {float X,Y;};static_assert(sizeof(Vec2_AAD)==8);
struct Gui_Effect_AAD {std::uint8_t Pad[0x18];std::int32_t State;std::uint32_t Padding;float X,Y,Z;};FIELD(Gui_Effect_AAD,State,0x18);FIELD(Gui_Effect_AAD,X,0x20);FIELD(Gui_Effect_AAD,Y,0x24);FIELD(Gui_Effect_AAD,Z,0x28);
struct Planet_Data_AAD {std::uint8_t Pad[0x160];std::int32_t Ground_Count;std::uint8_t Pad164[0x165];std::uint8_t Owner_Color;std::uint8_t Pad2ca[0x18];std::uint8_t Ground_Changed,Space_Changed;};FIELD(Planet_Data_AAD,Ground_Count,0x160);FIELD(Planet_Data_AAD,Owner_Color,0x2c9);FIELD(Planet_Data_AAD,Ground_Changed,0x2e2);FIELD(Planet_Data_AAD,Space_Changed,0x2e3);
struct Planet_Object_AAD {std::uint8_t Pad[0x58];std::int32_t Owner;std::uint8_t Pad5c[0x1c];Vec3_AAD Position;std::uint8_t Pad84[0x34];Planet_Data_AAD* Planet;std::uint8_t Padc0[0xf0];Gui_Effect_AAD* Gui;std::uint8_t Pad1b8[0xe0];void* Type;};FIELD(Planet_Object_AAD,Owner,0x58);FIELD(Planet_Object_AAD,Position,0x78);FIELD(Planet_Object_AAD,Planet,0xb8);FIELD(Planet_Object_AAD,Gui,0x1b0);FIELD(Planet_Object_AAD,Type,0x298);
struct Planet_Row_AAD {Planet_Object_AAD* Object;void* Reserved08[3];void* Anchor[3];void* Reserved38[2];void* Ground_Label;void* Value_Label;void* Reserved58;void* Space_Icons[5];void* Reserved88[2];void* Ground_Icons[9];void* ReservedE0[10];void* Header;void* Color_Icon;void* Reserved140;void* Inline_Icons[2];void* Selection;void* Status;void* Extra;void* Caption;void* Reserved178;std::uint8_t Highlight,Front;std::uint8_t Tail[6];};
FIELD(Planet_Row_AAD,Object,0);FIELD(Planet_Row_AAD,Anchor,0x20);FIELD(Planet_Row_AAD,Ground_Label,0x48);FIELD(Planet_Row_AAD,Value_Label,0x50);FIELD(Planet_Row_AAD,Space_Icons,0x60);FIELD(Planet_Row_AAD,Ground_Icons,0x98);FIELD(Planet_Row_AAD,Header,0x130);FIELD(Planet_Row_AAD,Color_Icon,0x138);FIELD(Planet_Row_AAD,Inline_Icons,0x148);FIELD(Planet_Row_AAD,Selection,0x158);FIELD(Planet_Row_AAD,Status,0x160);FIELD(Planet_Row_AAD,Extra,0x168);FIELD(Planet_Row_AAD,Caption,0x170);FIELD(Planet_Row_AAD,Highlight,0x180);FIELD(Planet_Row_AAD,Front,0x181);static_assert(sizeof(Planet_Row_AAD)==0x188);
struct Planet_Panel_AAD {std::uint8_t Pad[0xde0];Planet_Row_AAD* Rows;std::int32_t Count;std::uint8_t Padec[0x1c4];std::int32_t Next_Row;std::uint8_t Padfb4[0xc];void* Camera;std::uint8_t Padfc8[0x40];float Width,Height;std::uint8_t Pad1010[0x1140];void* Selected;std::uint8_t Pad2158[8];void* Dragged;std::uint8_t Pad2168[0x5c];std::uint8_t Flags;};FIELD(Planet_Panel_AAD,Rows,0xde0);FIELD(Planet_Panel_AAD,Count,0xde8);FIELD(Planet_Panel_AAD,Next_Row,0xfb0);FIELD(Planet_Panel_AAD,Camera,0xfc0);FIELD(Planet_Panel_AAD,Width,0x1008);FIELD(Planet_Panel_AAD,Height,0x100c);FIELD(Planet_Panel_AAD,Selected,0x2150);FIELD(Planet_Panel_AAD,Dragged,0x2160);FIELD(Planet_Panel_AAD,Flags,0x21c4);
struct Planet_View_AAD {std::uint8_t Pad[0x18];void* Camera;};FIELD(Planet_View_AAD,Camera,0x18);
struct Planet_Player_AAD {std::uint8_t Pad[0x68];void* Faction;};FIELD(Planet_Player_AAD,Faction,0x68);
std::int32_t Truncate_AAD(float value){return _mm_cvttss_si32(_mm_set_ss(value));}
// signature from call sites 1403ea5b6/636/75f/82f/eae85/eaf21/eaf51/eaff4/eb014/eb0b7: RCX component, DL hidden; slot 15, return unused.
void Hide_Component_AAD(void* component,std::uint8_t hidden){Slot_AAD<void(*)(void*,std::uint8_t)>(component,15)(component,hidden);}
// signature from call sites 1403ea5c8/613/716/744/7e6/814/8a4: RCX component, RDX color; slot 2, return unused.
void Color_Component_AAD(void* component,const Color_AAD& color){Slot_AAD<void(*)(void*,const Color_AAD*)>(component,2)(component,&color);}
Vec2_AAD* Component_Offset_AAD(void* component){return static_cast<Vec2_AAD*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(component));}
void Place_Component_AAD(Planet_Panel_AAD* self,void* component,const Vec3_AAD* position,Vec2_AAD* screen,bool* front=nullptr){leaf::Project_World_Point_BW(self->Camera,position,&screen->X,&screen->Y,front);screen->X*=self->Width;screen->Y*=self->Height;leaf::Set_Component_Position_OQ(component,&screen->X,nullptr,1);}
// BaseComponentClass family slot 37: TextComponentClass 140354a90 and
// TextButtonComponentClass 140354a60 forward byte channels to 1401f9470;
// all other implementations are the 14001fa90 no-op. Thus integer channels
// resolve the apparent EDX/XMM1 conflict at 1403ea4f2 and 1403ea5a7 (rule 2).
void Text_Color_AAD(void* component,const Color_AAD& color){Slot_AAD<void(*)(void*,std::uint8_t,std::uint8_t,std::uint8_t,std::uint8_t,std::uint8_t)>(component,37)(component,static_cast<std::uint8_t>(Truncate_AAD(color.R*255.0f)),static_cast<std::uint8_t>(Truncate_AAD(color.G*255.0f)),static_cast<std::uint8_t>(Truncate_AAD(color.B*255.0f)),static_cast<std::uint8_t>(Truncate_AAD(color.A*255.0f)),1);}
// signature from call sites 1403ea704/730/750/7d4/800/820: RCX component, RDX image, R8D=0; slot 20, return unused.
void Fill_Production_Icons_AAD(void** icons,std::int32_t size,std::int32_t maximum,std::int32_t active,const Color_AAD& color,const Color_AAD& dim){for(std::int32_t i=0;i<size;++i){void* component=icons[i];auto setImage=Slot_AAD<void(*)(void*,const char*,std::uint32_t)>(component,20);if(i<maximum){const char* image=statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(component), i<active?0:1);setImage(component,image,0);Color_Component_AAD(component,i<active?color:dim);Hide_Component_AAD(component,0);}else{setImage(component,nullptr,0);Hide_Component_AAD(component,1);}}}
}
namespace leaf {
void Update_Planet_Rows_AAD(void* self){
 engine::unrest::Begin_Map();
 auto* s=static_cast<Planet_Panel_AAD*>(self);void* camera=(engine::graphics::Galactic_Camera<Planet_View_AAD>())->Camera;if(!camera)return;if(!s->Count)Create_Planet_Rows_YY(self);auto count=s->Count;const auto perFrame=static_cast<std::int32_t>(static_cast<std::uint32_t>(count / *engine::simulation::Synchronizer_Field<std::int32_t,0x20>())+1);const auto update=perFrame<count?perFrame:count;
 for(std::int32_t i=0;i<update;++i){auto index=s->Next_Row;auto* row=s->Rows+index;if(row&&row->Object){Update_Planet_Command_Buttons_WR(self,row,index);index=s->Next_Row;}count=s->Count;index=static_cast<std::int32_t>(static_cast<std::uint32_t>(index)+1);s->Next_Row=index;if(index>=count)s->Next_Row=0;}
 for(std::int32_t index=0;index<s->Count;++index){auto* row=s->Rows+index;if(!row||!row->Object)continue;Update_Fleet_Entry_ZX(self,index);auto* player=static_cast<Planet_Player_AAD*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),row->Object->Owner));void* faction=player?player->Faction:nullptr;Color_AAD color;Float4_Set_One(&color.R);
  if(Is_Visible_To_Player_RN(row->Object,-1)&&row->Object->Planet->Owner_Color)color=*static_cast<Color_AAD*>(Select_Field_By_Current(faction,0));else {game_stl::String neutral;game_stl::Construct_Empty(&neutral);neutral.Size=7;std::memcpy(neutral.Buffer,"Neutral",7);neutral.Buffer[7]=0;void* type=Find_Named_Element_Entry((&engine::factions::Primary()),&neutral);color=*static_cast<Color_AAD*>(Select_Field_By_Current(type,0));Free_String_AAD(&neutral);}
  // signature from call site 1403ea405: RCX planet, EDX=3, RAX interface.
  void* production=Slot_AAD<void*(*)(void*,std::uint32_t)>(row->Object,2)(row->Object,3);auto* planet=row->Object->Planet;
  const float value=Query_Component_Value_Entry(production,row->Object);const auto rounded=Round_Float_To_Int(value);wchar_t buffer[164];Format_Wide_Counted_IY(buffer,0x80,L"+%d",rounded);game_stl::WString label;label.Pointer=nullptr;label.Size=0;label.Capacity=7;Assign_Wide_Text_TC(&label,buffer,std::wcslen(buffer));
  // signature from call site 1403ea49c: RCX label, RDX wide string, R8B=1, R9D=0.
  Slot_AAD<void(*)(void*,void*,std::uint8_t,std::uint32_t)>(row->Value_Label,41)(row->Value_Label,&label,1,0);Text_Color_AAD(row->Value_Label,color);
  std::int32_t level=0;if(Can_Produce_Ground_QL(row->Object,-1)==1){const auto ground=planet->Ground_Count;if(ground>=*engine::config::Game_Constants_Field<std::int32_t,0x194>())level=ground<*engine::config::Game_Constants_Field<std::int32_t,0x198>()?1:2;}
  // signature from call sites 1403ea520/53d/547/551: RCX label, EDX level, return unused; R8/R9 vtable/target scratch.
  Slot_AAD<void(*)(void*,std::int32_t)>(row->Ground_Label,56)(row->Ground_Label,level);Text_Color_AAD(row->Ground_Label,color);Hide_Component_AAD(row->Ground_Label,0);Color_AAD marker=color;
  engine::unrest::Map_Planet(row->Object,row->Object==s->Selected,&marker.R);
  Color_Component_AAD(row->Color_Icon,marker);
  Color_AAD selection;Copy_Float4(&selection.R,&color.R);auto* old=static_cast<Color_AAD*>(statics::Field_Subobject_Or_Null<0x80,0x358>(row->Selection));engine::graphics::Set_Color_Alpha(&selection,static_cast<std::uint8_t>(Truncate_AAD(old->A*255.0f)));Color_Component_AAD(row->Selection,selection);Hide_Component_AAD(row->Selection,row->Object==s->Selected?1:0);
  void* type=row->Object->Type;Color_AAD dim;engine::graphics::Color_Constructor<Color_AAD*(*)(void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(&dim,(static_cast<std::uint32_t>(Truncate_AAD(color.R*255.0f))&255)>>1,(static_cast<std::uint32_t>(Truncate_AAD(color.G*255.0f))&255)>>1,(static_cast<std::uint32_t>(Truncate_AAD(color.B*255.0f))&255)>>1,255);
  std::int32_t active=0;if(Can_Produce_Ground_QL(row->Object,-1))active=Get_Value_160_When_Count_130_Positive_Entry(production,row->Object);const auto groundMax=statics::Field_Of_Object_Or_Own<0x230,0x92c>(static_cast<const std::uint8_t*>(type),reinterpret_cast<const std::uint8_t*>(row->Object));Fill_Production_Icons_AAD(row->Ground_Icons,9,groundMax,active,color,dim);
  active=0;if(Can_Produce_Space_QL(row->Object,-1))active=static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xb8,0x148>(production,row->Object));const auto spaceMax=statics::Field_Of_Object_Or_Own<0x238,0x668>(static_cast<const std::uint8_t*>(type),reinterpret_cast<const std::uint8_t*>(row->Object));Fill_Production_Icons_AAD(row->Space_Icons,5,spaceMax,active,color,dim);
  if(row->Highlight==1){auto* object=row->Object;if(!object->Gui||object->Gui->State==0){game::Set_Object_GUI_State(reinterpret_cast<GameObjectClass*>(object),4);if(object->Gui){object->Gui->X=6.0f;object->Gui->Y=0;object->Gui->Z=0;}}}
  Color_Component_AAD(row->Extra,color);Vec2_AAD screen{0,0};Vec3_AAD objectPosition=row->Object->Position;Project_World_Point_BW(camera,&objectPosition,&screen.X,&screen.Y,nullptr);screen.X*=s->Width;screen.Y*=s->Height;struct Ray_Direction {Vec3_AAD Vector;std::uint8_t Tail[12];};Ray_Direction direction;Vec3_AAD origin;Camera_Pixel_Ray_RY(s->Camera,Truncate_AAD(screen.X),Truncate_AAD(screen.Y),&origin.X,&direction.Vector.X);
  void* anchor=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x1f2));const float middleHeight=Component_Offset_AAD(anchor)->Y;const auto* spread=static_cast<Vec2_AAD*>(leaf::Select_Subfield_300_Or_308_Entry(anchor));const float width=spread->X,height=spread->Y;Vec2_AAD anchorScreen{0,0};
  if(row->Anchor[0]!=s->Dragged){Vec3_AAD point{origin.X-width,origin.Y+height,origin.Z};Place_Component_AAD(s,row->Anchor[0],&point,&anchorScreen);}
  if(row->Anchor[1]!=s->Dragged){Vec3_AAD point{origin.X,origin.Y+middleHeight,origin.Z};Place_Component_AAD(s,row->Anchor[1],&point,&anchorScreen);}
  if(row->Anchor[2]!=s->Dragged){Vec3_AAD point{origin.X+width,origin.Y+height,origin.Z};Place_Component_AAD(s,row->Anchor[2],&point,&anchorScreen);}
  if(row->Header!=s->Dragged){Vec2_AAD out{0,0};Vec3_AAD point{origin.X,origin.Y+Component_Offset_AAD(row->Header)->Y,origin.Z};Place_Component_AAD(s,row->Header,&point,&out);}
  auto* offset=Component_Offset_AAD(row->Inline_Icons[0]);const float inlineHeight=offset->Y;Vec3_AAD inlinePosition{origin.X+offset->X,origin.Y,origin.Z};Vec2_AAD inlineScreen{0,0};for(auto* component:row->Inline_Icons){if(!leaf_c::Has_Flag2_In_Chain(reinterpret_cast<leaf_c::FlagNode*>(component))){Place_Component_AAD(s,component,&inlinePosition,&inlineScreen);inlinePosition.Y+=inlineHeight;}}
  offset=Component_Offset_AAD(row->Ground_Label);Vec3_AAD groundPosition{origin.X+offset->X,origin.Y,origin.Z};Vec2_AAD groundScreen{0,0};bool groundFront;Project_World_Point_BW(s->Camera,&groundPosition,&groundScreen.X,&groundScreen.Y,&groundFront);row->Front=groundFront;groundScreen.X*=s->Width;groundScreen.Y*=s->Height;Set_Component_Position_OQ(row->Ground_Label,&groundScreen.X,nullptr,1);
  // Keep the planet label's projection when there is no FoC corruption caption.
  if(row->Caption){
   offset=Component_Offset_AAD(row->Caption);
   Vec3_AAD captionPosition{origin.X+offset->X,origin.Y+offset->Y,origin.Z};
   Vec2_AAD captionScreen{0,0};
   bool captionFront;
   Place_Component_AAD(s,row->Caption,&captionPosition,&captionScreen,&captionFront);
   row->Front=captionFront;
  }
  Vec2_AAD selectionScreen{0,0};Place_Component_AAD(s,row->Selection,&origin,&selectionScreen);
  if(s->Flags&1){Hide_Component_AAD(row->Value_Label,0);offset=Component_Offset_AAD(row->Value_Label);Vec3_AAD point{origin.X+offset->X,origin.Y+offset->Y,origin.Z};Vec2_AAD out{0,0};Place_Component_AAD(s,row->Value_Label,&point,&out);}else Hide_Component_AAD(row->Value_Label,1);
  Layout_Two_Component_Rows_OX(self,&origin.X,row);
  for(std::int32_t item=0;item<2;++item){void* component=item==0?row->Status:row->Extra;if(s->Flags&4){Hide_Component_AAD(component,0);offset=Component_Offset_AAD(component);Vec3_AAD point{origin.X+offset->X,origin.Y+offset->Y,origin.Z};Vec2_AAD out{0,0};Place_Component_AAD(s,component,&point,&out);}else Hide_Component_AAD(component,1);}
  if(planet->Ground_Changed||planet->Space_Changed)Update_Planet_Command_Buttons_WR(self,row,index);Layout_Inline_Components_OX(self,&origin.X,row);if(label.Capacity>=8)game_stl::Deallocate_Bytes(label.Pointer,label.Capacity*2+2);
 }
}
REIMPL_REPLACE(0x1403ea1b0,leaf::Update_Planet_Rows_AAD);
}
