#include "game/foundation/modifier_functors.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/ai/plan_behavior.hpp"
#include "game/ai/task_force.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/foundation/string_case.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_ad/leaf_api_ad.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/ai/property_lists.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/statics/static_templates.hpp"
#include "game/collision/collision_common.hpp"
#include "game/players/index_lookup.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/modes/world_callbacks.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/type_wrapper.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/simulation/random_state.hpp"
#include "game/events/ev_b/production_event.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/lua/script/production_command.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/signals/runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_material.hpp"
#include "game/render/particle_geometry.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "leaf_api_yy.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_yr/leaf_api_yr.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <cstring>

namespace {
// Original names unknown. Layouts follow the member accesses in these routines.
struct Script_Holder_YY { char Pad[0x10]; void* Script; std::uint8_t Active; };
static_assert(offsetof(Script_Holder_YY,Script)==0x10);
static_assert(offsetof(Script_Holder_YY,Active)==0x18);
struct Owner_YY { char Pad[0x28]; void* Object; };
static_assert(offsetof(Owner_YY,Object)==0x28);
struct Indexed_Reference_YY { std::uint32_t Index; char Padding[4]; void* Object; };
static_assert(offsetof(Indexed_Reference_YY,Index)==0);
static_assert(offsetof(Indexed_Reference_YY,Object)==8);
static_assert(sizeof(Indexed_Reference_YY)==16);
struct Reference_Owner_YY { char Pad[0x158]; game_stl::Vector<Indexed_Reference_YY> Entries; };
static_assert(offsetof(Reference_Owner_YY,Entries)==0x158);
struct Geometry_Table_YY { char Pad[0xe0]; std::uint32_t Index; };
static_assert(offsetof(Geometry_Table_YY,Index)==0xe0);
struct Geometry_YY { Geometry_Table_YY* Table; };
static_assert(offsetof(Geometry_YY,Table)==0);
struct Particle_Inner_YY { char Pad[0x4f8]; char Red[0x50]; char Green[0x50]; char Blue[0x50]; char Pad5e8[0x288]; std::int32_t Multiplier; char Pad874[0xb]; std::uint8_t Refresh; };
static_assert(offsetof(Particle_Inner_YY,Red)==0x4f8);
static_assert(offsetof(Particle_Inner_YY,Green)==0x548);
static_assert(offsetof(Particle_Inner_YY,Blue)==0x598);
static_assert(offsetof(Particle_Inner_YY,Multiplier)==0x870);
static_assert(offsetof(Particle_Inner_YY,Refresh)==0x87f);
struct Particle_YY { char Pad[0xf8]; std::int32_t Enabled; char Padfc[4]; void* Detail; char Pad108[0x10]; Particle_Inner_YY* Inner; char Pad120[0x148]; std::uint8_t Immediate; char Pad269[0x37]; float DetailValue; char Pad2a4[4]; game_stl::Vector<void*> Vertices; std::int32_t FirstVertex; std::int32_t Count; };
static_assert(offsetof(Particle_YY,Enabled)==0xf8);
static_assert(offsetof(Particle_YY,Detail)==0x100);
static_assert(offsetof(Particle_YY,Inner)==0x118);
static_assert(offsetof(Particle_YY,Immediate)==0x268);
static_assert(offsetof(Particle_YY,DetailValue)==0x2a0);
static_assert(offsetof(Particle_YY,Vertices)==0x2a8);
static_assert(offsetof(Particle_YY,FirstVertex)==0x2c0);
static_assert(offsetof(Particle_YY,Count)==0x2c4);
// Reference-count slots: signatures from call sites 140136fe0/14013703e
// and 140488ad3; only the receiver is defined following previous calls.
void Reference_YY(void* object,std::size_t slot) { auto fn=(*static_cast<void(***)(void*)>(object))[slot]; fn(object); }
}
namespace leaf {
void Clear_Script_Holder_YY(void* self) {
 auto* h=static_cast<Script_Holder_YY*>(self);
 if(h->Script) { Shutdown_Script_YQ(h->Script); if(h->Script) {Reference_YY(h->Script,1); h->Script=nullptr;} }
 h->Active=0;
}
REIMPL_REPLACE(0x140488ab0,leaf::Clear_Script_Holder_YY);
std::uintptr_t Set_Particle_Color_Curves_YY(void* self,std::uint32_t color,float time) {
 auto* p=static_cast<Particle_YY*>(self);
 using Append=std::uint64_t(*)(void*,std::uint8_t,float);
 reimpl::original<Append>(0x14016f500)(p->Inner->Red,static_cast<std::uint8_t>(color),time);
 reimpl::original<Append>(0x14016f500)(p->Inner->Green,static_cast<std::uint8_t>(color>>8),time);
 reimpl::original<Append>(0x14016f500)(p->Inner->Blue,static_cast<std::uint8_t>(color>>16),time);
 if(p->Immediate || p->Inner->Refresh) return Refresh_Particles_YI(self,1);
 return reinterpret_cast<std::uintptr_t>(p->Inner);
}
REIMPL_REPLACE(0x1401620b0,leaf::Set_Particle_Color_Curves_YY);
void Prepare_Particle_Vertices_YY(void* self,void* camera,std::uint8_t advance) {
 auto* p=static_cast<Particle_YY*>(self);
 // ucomiss + je treats unordered as equal.
 const float baseline=*engine::graphics::Particle_Detail_Field();
 if(!std::isnan(baseline) && !std::isnan(p->DetailValue) && baseline!=p->DetailValue) {Update_Particle_Detail_YR(p->Detail,2);advance=1;}
 void* output=nullptr;
 if(p->Enabled && p->Count && (p->Immediate || static_cast<std::int32_t>(p->Vertices.size())*p->Inner->Multiplier==p->Count)) {
  engine::graphics::Advance_Primitive_Vertex_24(p->Count,&output,&p->FirstVertex);
  Transform_Direction_Tables_PZ(self,static_cast<float* const*>(camera));
  Set_Snapped_Grid_Matrix_WM(self,static_cast<const float* const*>(camera));
  if(p->Immediate) Write_Particle_Vertices_VT(self,camera,output);
  else {Emit_Particle_Vertices_SP(self,camera,output,advance);Resize_Qwords_TZ(&p->Vertices,0);}
 }
}
REIMPL_REPLACE(0x140162b50,leaf::Prepare_Particle_Vertices_YY);
void Append_Geometry_Reference_YY(void* self,void* source) {
 void* object=Combine_Geometry_Thunk_YT(source);
 if(!object) return;
 Reference_YY(object,0);
 Indexed_Reference_YY record;
 record.Index=(*static_cast<Geometry_YY**>(source))->Table->Index; record.Object=object;
 Reference_YY(object,0);
 auto& entries=static_cast<Reference_Owner_YY*>(self)->Entries;
 if(entries.Last==entries.End) Insert_Indexed_Reference_SH(&entries,entries.Last,&record);
 else {entries.Last->Index=record.Index;entries.Last->Object=object;Reference_YY(object,0);++entries.Last;}
 Reference_YY(object,1);Reference_YY(object,1);
}
REIMPL_REPLACE(0x140136fb0,leaf::Append_Geometry_Reference_YY);
void Set_Owner_Fleet_Idle_YY(void* self,std::uint8_t conditional) {
 auto* object=static_cast<Owner_YY*>(self)->Object;
 if(!object) return;
 // Signature from call site 14062f5ff: rcx owner, edx component kind 0x16.
 void* list=(*static_cast<void*(***)(void*,std::uint32_t)>(object))[2](object,0x16);
 if(!list) return;
 const auto count=collision::Interface_Member_Count(list);
 for(std::int32_t i=0;i<count;++i) {void* fleet=collision::Interface_Member_At(list,i);if(fleet) Begin_Idle_Animation_YM(fleet,conditional);}
}
REIMPL_REPLACE(0x14062f5e0,leaf::Set_Owner_Fleet_Idle_YY);
}

#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include <windows.h>
namespace {
struct Script_Node_YY { Script_Node_YY* Next; Script_Node_YY* Prev; game_stl::String Name; void* Value; };
static_assert(offsetof(Script_Node_YY,Next)==0);
static_assert(offsetof(Script_Node_YY,Name)==0x10);
static_assert(offsetof(Script_Node_YY,Value)==0x30);
struct Script_Record_YY { void* Unknown; Script_Node_YY* Head; char Pad[0x30]; };
static_assert(offsetof(Script_Record_YY,Head)==8);
static_assert(sizeof(Script_Record_YY)==0x40);
struct Script_Records_YY { char Pad[0x28]; Script_Record_YY* First; Script_Record_YY* Last; };
static_assert(offsetof(Script_Records_YY,First)==0x28);
static_assert(offsetof(Script_Records_YY,Last)==0x30);
struct Command_Record_YY { void* Values[4]; std::uint64_t Unknown; };
static_assert(sizeof(Command_Record_YY)==0x28);
static_assert(offsetof(Command_Record_YY,Values)==0);
struct Command_YY { char Pad[0x28]; std::uint64_t Identity; char Pad30[0x10]; game_stl::Vector<Command_Record_YY> Records; void* Final; void* Optional; };
static_assert(offsetof(Command_YY,Identity)==0x28);
static_assert(offsetof(Command_YY,Records)==0x40);
static_assert(offsetof(Command_YY,Final)==0x58);
static_assert(offsetof(Command_YY,Optional)==0x60);
struct Plan_YY { void* Vtable; std::uint64_t Links; void* RefVtable; std::uint64_t RefCount; char Diagnostics[0x28]; void* Script; void* A; void* B; std::uint64_t Unknown60; game_stl::Vector<void*> References; char Pad80[0x10]; void* Owned; std::uint64_t Unknown98; void* C; };
static_assert(offsetof(Plan_YY,Vtable)==0);
static_assert(offsetof(Plan_YY,RefVtable)==0x10);
static_assert(offsetof(Plan_YY,Diagnostics)==0x20);
static_assert(offsetof(Plan_YY,Script)==0x48);
static_assert(offsetof(Plan_YY,A)==0x50);
static_assert(offsetof(Plan_YY,B)==0x58);
static_assert(offsetof(Plan_YY,References)==0x68);
static_assert(offsetof(Plan_YY,Owned)==0x90);
static_assert(offsetof(Plan_YY,C)==0xa0);
struct Material_YY { char Data[0xb0]; };
static_assert(sizeof(Material_YY)==0xb0);
struct Material_Vector_YY { void* Vtable; Material_YY* Data; std::int32_t Count; std::uint32_t CapacityFlags; };
static_assert(offsetof(Material_Vector_YY,Data)==8);
static_assert(offsetof(Material_Vector_YY,Count)==0x10);
static_assert(offsetof(Material_Vector_YY,CapacityFlags)==0x14);
struct Ray_Type_YY {char Pad[0x1688];std::uint32_t MaskA;char Pad168c[0xc];std::uint32_t MaskB;};
static_assert(offsetof(Ray_Type_YY,MaskA)==0x1688);
static_assert(offsetof(Ray_Type_YY,MaskB)==0x1698);
struct Ray_Object_YY {char Pad[0x298]; Ray_Type_YY* Type;};
static_assert(offsetof(Ray_Object_YY,Type)==0x298);
struct Ray_Query_YY {float Start[3];float End[3];void* Object;std::uint32_t MaskA,MaskB;float Radius;std::uint32_t Zero;float One,Scale;std::uint32_t Zero40;std::uint16_t Mode;std::uint8_t Flag46,Flag47;std::uint16_t Zero48;};
static_assert(offsetof(Ray_Query_YY,Start)==0);
static_assert(offsetof(Ray_Query_YY,End)==0xc);
static_assert(offsetof(Ray_Query_YY,Object)==0x18);
static_assert(offsetof(Ray_Query_YY,MaskA)==0x20);
static_assert(offsetof(Ray_Query_YY,MaskB)==0x24);
static_assert(offsetof(Ray_Query_YY,Radius)==0x28);
static_assert(offsetof(Ray_Query_YY,Zero)==0x2c);
static_assert(offsetof(Ray_Query_YY,One)==0x30);
static_assert(offsetof(Ray_Query_YY,Scale)==0x34);
static_assert(offsetof(Ray_Query_YY,Zero40)==0x38);
static_assert(offsetof(Ray_Query_YY,Mode)==0x3c);
static_assert(offsetof(Ray_Query_YY,Flag46)==0x3e);
static_assert(offsetof(Ray_Query_YY,Flag47)==0x3f);
static_assert(offsetof(Ray_Query_YY,Zero48)==0x40);
}
namespace leaf {
std::uint32_t Save_Script_Records_YY(void* self,void* script,void* output) {
 auto* owner=static_cast<Script_Records_YY*>(self);auto* w=static_cast<ChunkWriterClass*>(output);
 std::int32_t count=static_cast<std::int32_t>(owner->Last-owner->First);
 if(!count) return 1;
 std::uint8_t ok=static_cast<std::uint8_t>(w->Begin_Chunk(0));
 ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(1));
 ok &= static_cast<std::uint8_t>(w->Write(&count,4,nullptr));
 ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
 ok &= static_cast<std::uint8_t>(w->End_Chunk());
 for(std::int32_t i=0;i<count;++i) {
  auto* record=owner->First+i;
  ok &= static_cast<std::uint8_t>(w->Begin_Chunk(2));
  for(auto* node=record->Head->Next;node!=record->Head;node=node->Next) {
   ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(3));
   ok &= static_cast<std::uint8_t>(w->Write_String(node->Name.c_str(),nullptr));
   ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
  }
  ok &= static_cast<std::uint8_t>(w->End_Chunk());
  for(auto* node=record->Head->Next;node!=record->Head;node=node->Next) {
   ok &= static_cast<std::uint8_t>(w->Begin_Chunk(4));
   ok &= static_cast<std::uint8_t>(Save_Script_Value_YQ(w,node->Value,script));
   ok &= static_cast<std::uint8_t>(w->End_Chunk());
  }
 }
 return ok;
}
REIMPL_REPLACE(0x140256dc0,leaf::Save_Script_Records_YY);
std::uint8_t Save_Command_References_YY(void* self,void* script,void* output) {
 auto* c=static_cast<Command_YY*>(self);auto* w=static_cast<ChunkWriterClass*>(output);
 std::int32_t count=static_cast<std::int32_t>(c->Records.size());
 w->Begin_Chunk(2);
 auto identity=reinterpret_cast<std::uintptr_t>(&c->Identity);
 std::uint8_t ok=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(1));
 ok &= static_cast<std::uint8_t>(w->Write(&identity,8,nullptr));ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
 foundation::note_saved_identity(identity);
 if(c->Optional) {ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(0));ok &= static_cast<std::uint8_t>(w->Write(&c->Optional,8,nullptr));ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());}
 ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(3));ok &= static_cast<std::uint8_t>(w->Write(&count,4,nullptr));ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());w->End_Chunk();
 for(std::int32_t i=0;i<static_cast<std::int32_t>(c->Records.size());++i) {
  w->Begin_Chunk(4);
  for(std::uint32_t n=0;n<4;++n) {ok &= static_cast<std::uint8_t>(w->Begin_Chunk(n+5));ok &= static_cast<std::uint8_t>(Save_Script_Value_YQ(w,c->Records.First[i].Values[n],script));ok &= static_cast<std::uint8_t>(w->End_Chunk());}
  w->End_Chunk();
 }
 ok &= static_cast<std::uint8_t>(w->Begin_Chunk(9));ok &= static_cast<std::uint8_t>(Save_Script_Value_YQ(w,c->Final,script));ok &= static_cast<std::uint8_t>(w->End_Chunk());return ok;
}
REIMPL_REPLACE(0x14057f4c0,leaf::Save_Command_References_YY);
void Destroy_Plan_Behavior_Contents_YY(void* self) {
 auto* p=static_cast<Plan_YY*>(self);
 // RTTI confirmed: PlanBehaviorClass, all three subobject vtables.
 engine::ai::Install_Plan_Behavior_Tables(p);
 if(p->Script) Shutdown_Script_YQ(p->Script);
 if(p->Owned) {Destroy_Owned_Vector_NB(p->Owned);game_stl::Game_Delete(p->Owned,0x10);}
 // Signatures from call sites 1405f69b7/69cf/69de/69ed: reference slot 1, rcx only.
 if(p->C) Reference_YY(p->C,1);
 for(auto** group=p->References.First;group!=p->References.Last;++group)
  engine::ai::Retire_Plan_Task_Force(*group,p);
 Tidy_Reference_Vector_MC(&p->References);
 if(p->B) Reference_YY(p->B,1);if(p->A) Reference_YY(p->A,1);if(p->Script) Reference_YY(p->Script,1);
 Destroy_AI_Diagnostics_WG(p->Diagnostics,0,0,0);
 engine::ai::Install_Plan_Behavior_Base_Tables(p);
 reinterpret_cast<MultiLinkedListMember*>(p)->Unlink_All();
}
void* Delete_Plan_Behavior_YY(void* self,std::uint32_t flags){return engine::ai::Delete_Plan_Behavior(self,flags);}
REIMPL_REPLACE(0x1405f6940,leaf::Delete_Plan_Behavior_YY);
void Reset_Material_Vector_YY(void* self) {
 engine::graphics::Reset_Terrain_Materials(self,engine::graphics::Terrain_Material_Textures());
}
REIMPL_REPLACE(0x140139590,leaf::Reset_Material_Vector_YY);
bool Check_Path_Length_YY(void*,void* object,const float* start,const float* end) {
 const float dy=start[1]-end[1],dx=start[0]-end[0],dz=start[2]-end[2];
 const float length=foundation::Square_Root((dy*dy+dx*dx)+dz*dz);
 if(!(length>0.0f)) return true;
 Ray_Query_YY query;
 std::memcpy(query.Start,start,12);std::memcpy(query.End,end,12);query.Object=object;
 const auto* type=static_cast<Ray_Object_YY*>(object)->Type;
 query.MaskA=type->MaskA;query.MaskB=type->MaskB;query.Zero=0;query.One=1.0f;query.Scale=1.5f;query.Zero40=0;query.Mode=1;query.Flag46=0;query.Flag47=1;query.Zero48=0;
 query.Radius=GameObject_Get_Bounds_Radius_OV(object);
 // Frame reserves 0x60 bytes for the path result; constructor writes 0x48.
 alignas(8) char path[0x60];Init_Default_Record(path);
 void* manager=reimpl::original<void*(*)()>(0x1403b7cb0)();
 const auto found=Refine_Path_Clearance_YO(manager,&query,path);
 const bool result=static_cast<std::uint8_t>(found)!=0 && !(Compute_Path_Length_BU(path)>length*2.0f);
 reinterpret_cast<LocomotorSubObject*>(path)->~LocomotorSubObject();return result;
}
REIMPL_REPLACE(0x140679e20,leaf::Check_Path_Length_YY);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "game/leaf/leaf_xo/leaf_api_xo.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_ys/leaf_api_ys.hpp"
#include "game/chunk/chunk_reader.hpp"
namespace {
template<class R,class... A> R Slot_YY(void* object,std::size_t slot,A... args) {return (*static_cast<R(***)(void*,A...)>(object))[slot](object,args...);}
struct Component_YY {char Pad[0x80];void* Source;char Pad88[0x10];std::uint64_t Style;char Pada0[8];std::uint32_t Flags;};
static_assert(offsetof(Component_YY,Source)==0x80);
static_assert(offsetof(Component_YY,Style)==0x98);
static_assert(offsetof(Component_YY,Flags)==0xa8);
void* Template_YY(std::int32_t index) {return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(index));}
void* Widget_String_YY(void* widget) {return (+[](void* receiver) -> void* { return static_cast<void*>(const_cast<char*>(::statics::String_Field_Or_Null<0x70>(reinterpret_cast<const std::uint8_t*>(receiver)))); })(widget);}
float* Widget_Size_YY(void* widget) {return static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(widget));}
struct Pointer_Dynamic_YY {void* Vtable;void** Data;std::int32_t Count;std::uint32_t CapacityFlags;};
static_assert(offsetof(Pointer_Dynamic_YY,Data)==8);
static_assert(offsetof(Pointer_Dynamic_YY,Count)==0x10);
static_assert(offsetof(Pointer_Dynamic_YY,CapacityFlags)==0x14);
void Append_Component_YY(Pointer_Dynamic_YY* v,void* component) {
 auto capacity=static_cast<std::int32_t>(v->CapacityFlags<<1)>>1;
 if(capacity<=v->Count) {const auto grow=capacity/10<10?10:capacity/10;leaf::Resize_Pointer_Vector_BV(v,static_cast<std::uint32_t>(capacity+grow),0,1);}
 v->Data[v->Count]=component;++v->Count;
}
struct Planet_Row_YY {void* Object;char Rest[0x180];};
static_assert(sizeof(Planet_Row_YY)==0x188);
static_assert(offsetof(Planet_Row_YY,Object)==0);
struct Recharge_GUI_YY {char Pad[8];Pointer_Dynamic_YY Components;char Pad20[0xdc0];Planet_Row_YY* Rows;char Pade8[0x1940];char Name[0x20];};
static_assert(offsetof(Recharge_GUI_YY,Components)==8);
static_assert(offsetof(Recharge_GUI_YY,Rows)==0xde0);
static_assert(offsetof(Recharge_GUI_YY,Name)==0x2728);
struct Owner_Value_YY {std::uint32_t Unknown;std::int32_t Owner;};
static_assert(offsetof(Owner_Value_YY,Owner)==4);
struct Recharge_Name_YY {char Pad[0x1820];game_stl::String Name;};
static_assert(offsetof(Recharge_Name_YY,Name)==0x1820);
struct Tactical_GUI_YY {char Pad[0x1130];Pointer_Dynamic_YY Components;char Pad1148[0x18];std::uint8_t Second;char Pad1161;std::uint8_t Active;char Pad1163[0xfb9];std::int32_t Mode;};
static_assert(offsetof(Tactical_GUI_YY,Components)==0x1130);
static_assert(offsetof(Tactical_GUI_YY,Second)==0x1160);
static_assert(offsetof(Tactical_GUI_YY,Active)==0x1162);
static_assert(offsetof(Tactical_GUI_YY,Mode)==0x211c);
struct Shader_YY {char Pad[0x20];std::uint32_t A,B;};
static_assert(offsetof(Shader_YY,A)==0x20);
static_assert(offsetof(Shader_YY,B)==0x24);
struct Effect_YY {char Pad[0x20];std::uint32_t A,B;char Pad28[8];Shader_YY* Shader;char Pad38[0x20];std::uint32_t Count;};
static_assert(offsetof(Effect_YY,A)==0x20);
static_assert(offsetof(Effect_YY,B)==0x24);
static_assert(offsetof(Effect_YY,Shader)==0x30);
static_assert(offsetof(Effect_YY,Count)==0x58);
struct Recharge_Entry_YY {void* Widget;std::uint64_t Unknown;std::uint8_t Complete;};
static_assert(offsetof(Recharge_Entry_YY,Widget)==0);
static_assert(offsetof(Recharge_Entry_YY,Unknown)==8);
static_assert(offsetof(Recharge_Entry_YY,Complete)==0x10);
struct Recharge_Node_YY {Recharge_Node_YY* Left;Recharge_Node_YY* Parent;Recharge_Node_YY* Right;std::uint8_t Color,Nil;char Pad[6];std::uint64_t Key;Recharge_Entry_YY* Value;};
static_assert(offsetof(Recharge_Node_YY,Left)==0);
static_assert(offsetof(Recharge_Node_YY,Parent)==8);
static_assert(offsetof(Recharge_Node_YY,Right)==0x10);
static_assert(offsetof(Recharge_Node_YY,Nil)==0x19);
static_assert(offsetof(Recharge_Node_YY,Key)==0x20);
static_assert(offsetof(Recharge_Node_YY,Value)==0x28);
struct Recharge_Map_YY {Recharge_Node_YY* Head;std::uint64_t Count;};
static_assert(offsetof(Recharge_Map_YY,Head)==0);
struct Recharge_Map_Owner_YY {char Pad[0x2008];Recharge_Map_YY Map;};
static_assert(offsetof(Recharge_Map_Owner_YY,Map)==0x2008);
struct Cooldown_YY {char Pad[0xb8];std::int32_t Start;};
static_assert(offsetof(Cooldown_YY,Start)==0xb8);
struct Recharge_Object_YY {char Pad[0x58];std::int32_t Owner;char Pad5c[0x6c];Cooldown_YY* Cooldown;};
static_assert(offsetof(Recharge_Object_YY,Owner)==0x58);
static_assert(offsetof(Recharge_Object_YY,Cooldown)==0xc8);
struct Int_Node_YY {Int_Node_YY* Next;Int_Node_YY* Prev;std::int32_t Value;};
static_assert(offsetof(Int_Node_YY,Next)==0);
static_assert(offsetof(Int_Node_YY,Value)==0x10);
struct Recharge_Player_YY {char Pad[0x230];Int_Node_YY* Head;std::uint64_t Size;std::int32_t Minimum,Maximum;std::uint8_t ClampMin,ClampMax;};
static_assert(offsetof(Recharge_Player_YY,Head)==0x230);
static_assert(offsetof(Recharge_Player_YY,Minimum)==0x240);
static_assert(offsetof(Recharge_Player_YY,Maximum)==0x244);
static_assert(offsetof(Recharge_Player_YY,ClampMin)==0x248);
static_assert(offsetof(Recharge_Player_YY,ClampMax)==0x249);
}
namespace leaf {

void Update_Recharge_Labels_YY(void* self,std::int32_t index) {
 auto* gui=static_cast<Recharge_GUI_YY*>(self);void* object=gui->Rows[index].Object;
 auto owner=Current_Pointer_Field_4C(::players::Primary_Field<void>());
 auto* value=static_cast<Owner_Value_YY*>(Get_Cached_Owner_Value_KR(object));auto objectOwner=value->Owner;
 Current_Pointer(::players::Primary_Field<void>());Find_Named_Element_Entry((&engine::factions::Primary()),gui->Name);
 if(owner!=objectOwner) return;
 // Signature from call site 14030f229: rcx object, edx component 6, pointer rax.
 void* recharge=Slot_YY<void*>(object,2,std::uint32_t{6});
 for(std::int32_t i=0;i<2;++i) {
  float ratio;
  void* entry=Get_First_Recharge_Entry_BU(recharge,object,i,&ratio,nullptr,nullptr);
  if(!entry) continue;
  auto* model=static_cast<Component_YY*>(Template_YY(i==0?0x1e3:0x1e2));
  void* widget=Create_Component_YP(model->Source);
  // Signatures from call sites 14030f284/290/29c/2b5/32e (and second copy):
  // rcx widget; edx zero for 1/15/22; xmm1 ratio and r8d zero for 30;
  // rdx text, r8d zero for 20. rdx at the float call is vtable scratch.
  Slot_YY<void>(widget,1,std::uint32_t{0});Slot_YY<void>(widget,15,std::uint32_t{0});Slot_YY<void>(widget,22,std::uint32_t{0});Slot_YY<void>(widget,30,ratio,std::uint32_t{0});
  Append_Component_YY(&gui->Components,widget);
  game_stl::String text;Copy_String_Construct(&text,&static_cast<Recharge_Name_YY*>(entry)->Name);
  Slot_YY<void>(widget,20,text.c_str(),std::uint32_t{0});game_stl::Tidy(&text);
 }
}
REIMPL_REPLACE(0x14030f1a0,leaf::Update_Recharge_Labels_YY);
void Update_Tactical_Indicator_YY(void* self) {
 auto* gui=static_cast<Tactical_GUI_YY*>(self);
 if(gui->Mode!=2 || Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()) || Player_Activity_State_OR(Current_Pointer(::players::Primary_Field<void>()))!=3) {gui->Active=0;return;}
 void* widget;
 if(gui->Active) widget=gui->Components.Data[gui->Second?1:0];
 else {widget=Clone_Component_YP(Template_YY(0x232),0,nullptr,nullptr);reimpl::original<void(*)(void*,void**,std::uint32_t)>(0x1402f91e0)(&gui->Components,&widget,0);}
 auto* table=*static_cast<void***>(widget);
 auto text=static_cast<void*>(const_cast<char*>(statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(widget), 0)));
 // Signatures from call sites 1402dee51/6a/7e/92 and 1402deed6/ef9/f11:
 // rcx widget; text rdx+r8d zero; height xmm1; ratio xmm1+r8d zero;
 // wide text edx zero+r8b one+r9d zero; final rdx texture.
 reinterpret_cast<void(*)(void*,void*,std::uint32_t)>(table[20])(widget,text,0);
 table=*static_cast<void***>(widget);float* size=Widget_Size_YY(widget);
 reinterpret_cast<void(*)(void*,float)>(table[8])(widget,size[1]);
 Slot_YY<void>(widget,30,1.0f,std::uint32_t{0});Slot_YY<void>(widget,41,std::uint32_t{0},std::uint8_t{1},std::uint32_t{0});
 Set_Pointer_Slot_RX(widget,nullptr,1);Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(1),2);
 auto setTexture=[](void* w,std::int32_t n) {auto* vt=*static_cast<void***>(w);auto* t=reimpl::original<void*(*)(void*,std::int32_t)>(0x14034be00)(w,n);reinterpret_cast<void(*)(void*,void*)>(vt[22])(w,t);};
 if(gui->Second) {setTexture(widget,2);setTexture(gui->Components.Data[0],0);}else setTexture(widget,3);
 gui->Active=1;
}
REIMPL_REPLACE(0x1402ded90,leaf::Update_Tactical_Indicator_YY);
void Update_Object_Recharge_YY(void* self,void* target) {
 auto& map=static_cast<Recharge_Map_Owner_YY*>(self)->Map;const auto key=reinterpret_cast<std::uint64_t>(target);
 auto* node=map.Head->Parent;auto* found=map.Head;
 while(!node->Nil) {if(node->Key<key) node=node->Right;else {found=node;node=node->Left;}}
 Recharge_Entry_YY* entry;
 if(!found->Nil && found->Key<=key && found!=map.Head) entry=found->Value;
 else {
  entry=static_cast<Recharge_Entry_YY*>(game_stl::Game_New(0x18));auto* model=static_cast<Component_YY*>(Template_YY(0x230));entry->Widget=Create_Component_YP(model->Source);
  // Signatures from call sites 1403160eb/0f7/142: rcx widget, edx zero;
  // slot20 receives rdx text and r8d zero after the text accessor.
  Slot_YY<void>(entry->Widget,1,std::uint32_t{0});Slot_YY<void>(entry->Widget,15,std::uint32_t{0});Set_Pointer_Slot_RX(entry->Widget,target,0);
  auto* widget=static_cast<Component_YY*>(entry->Widget);widget->Style=model->Style;widget->Flags=model->Flags;
  auto* vt=*reinterpret_cast<void***>(widget);auto* text=Widget_String_YY(model);reinterpret_cast<void(*)(void*,void*,std::uint32_t)>(vt[20])(widget,text,0);
  entry->Unknown=0;entry->Complete=1;*static_cast<Recharge_Entry_YY**>(Find_Or_Insert_Qword_TC(&map,&key))=entry;
 }
 auto* object=static_cast<Recharge_Object_YY*>(target);
 const auto elapsed=static_cast<std::int32_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()-static_cast<std::uint32_t>(object->Cooldown->Start));
 void* manager=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 140316192: rcx manager, edx owner id; rax player.
 auto* player=static_cast<Recharge_Player_YY*>(Slot_YY<void*>(manager,68,object->Owner));
 if(!player)return;
 std::int32_t sum=0;
 void* plus=engine::modifiers::Int_Plus_Table();
 for(auto* n=player->Head->Next;n!=player->Head;n=n->Next) {
  if(n==player->Head->Next) sum=n->Value;
  // Plus<int> slot0, signature from call site 1403161c8: rcx functor address,
  // rdx accumulated integer, r8 node integer; eax result.
  else sum=Slot_YY<std::int32_t>(&plus,0,&sum,&n->Value);
 }
 auto denominator=sum;
 if(player->ClampMin==1 && sum<player->Minimum) denominator=player->Minimum;
 if(player->ClampMax==1 && denominator>player->Maximum) denominator=player->Maximum;
 if(elapsed<denominator) {entry->Complete=0;Slot_YY<void>(entry->Widget,30,static_cast<float>(elapsed)/static_cast<float>(denominator),std::uint32_t{0});}
}
REIMPL_REPLACE(0x140316050,leaf::Update_Object_Recharge_YY);
}

#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/statics/singletons.hpp"
#include "game/core/debug.hpp"
namespace {
void Heap_Control_Name_YY(game_stl::String* text,std::uintptr_t va,std::uint64_t length) {
 text->Pointer=static_cast<char*>(game_stl::Game_New(0x20));text->Size=length;text->Capacity=0x1f;std::memcpy(text->Pointer,reimpl::at<const char>(va),length+1);
}
struct Global_Mode_YY {char Pad[0xc];std::int32_t Mode;};
static_assert(offsetof(Global_Mode_YY,Mode)==0xc);
struct Fleet_Path_YY {char Pad[0x80];std::uint32_t Index;char Pad84[0x34];game_stl::Vector<std::uint32_t> Route;};
static_assert(offsetof(Fleet_Path_YY,Index)==0x80);
static_assert(offsetof(Fleet_Path_YY,Route)==0xb8);
struct Fleet_State_YY {char Pad[0x7c];std::uint8_t Idle;};
static_assert(offsetof(Fleet_State_YY,Idle)==0x7c);
struct Fleet_Type_YY {char Pad[0xf8];game_stl::String Name;};
static_assert(offsetof(Fleet_Type_YY,Name)==0xf8);
struct Fleet_Object_YY {char Pad[0x38];char Signal[0x20];std::int32_t Owner;char Pad5c[0x4c];Fleet_Path_YY* Path;char Padb0[0x10];Fleet_State_YY* State;char Padc8[0x1d0];Fleet_Type_YY* Type;};
static_assert(offsetof(Fleet_Object_YY,Signal)==0x38);
static_assert(offsetof(Fleet_Object_YY,Owner)==0x58);
static_assert(offsetof(Fleet_Object_YY,Path)==0xa8);
static_assert(offsetof(Fleet_Object_YY,State)==0xc0);
static_assert(offsetof(Fleet_Object_YY,Type)==0x298);
struct Game_Manager_YY {char Pad[0x18];void* Registry;};
static_assert(offsetof(Game_Manager_YY,Registry)==0x18);
}
namespace leaf {
void Open_Fleet_Summary_YY(void* object) {
 if(*reimpl::at<std::uint8_t>(0x140a62568)==1 || !object) return;
 // Signature from call site 140114689: rcx object; eax mode.
 if(Slot_YY<std::int32_t>(object,28)!=0) return;
 void* gui=engine::ui::Primary_GUI_Field<void,0>();auto* id=reimpl::at<std::int32_t>(0x140a1222c);
 game_stl::String name;Heap_Control_Name_YY(&name,0x140818510,0x19);
 *id=static_cast<std::int32_t>(Create_Named_Dialog_UZ(gui,&name,reimpl::at<void>(0x140114df0),0,1,1.0f,1));game_stl::Tidy(&name);
 Heap_Control_Name_YY(&name,0x1407ffb28,0x17);Set_Gadget_Visible_NY(gui,*id,reinterpret_cast<const std::string*>(&name),0);game_stl::Tidy(&name);
 *reimpl::at<std::int32_t>(0x140a62360)=2;*reimpl::at<std::uint32_t>(0x140a62570)=0;Populate_Fleet_Summary_YT(object);*reimpl::at<std::uint8_t>(0x140a62568)=1;
 const std::uintptr_t controls[]={0x1408056e0,0x1408056f8,0x140805710,0x140805728,0x140805728,0x1408182e0,0x1408182f8,0x140818310,0x1408182f8};
 const std::uint64_t lengths[]={0x13,0x14,0x13,0x18,0x18,0x14,0x10,0x11,0x10};
 for(std::size_t i=0;i<9;++i) {
  if(i<6) Heap_Control_Name_YY(&name,controls[i],lengths[i]);
  else {game_stl::Construct_Empty(&name);leaf::Assign_String_TA(&name,reimpl::at<const char>(controls[i]),lengths[i]);}
  if(i==4 || i==8) Dispatch_Gadget_Flag21_BS(gui,*id,reinterpret_cast<const std::string*>(&name),1);
  else engine::ui::Set_Named_Listbox_Visible_Count(gui,*id,&name,i<4?1:2);
  game_stl::Tidy(&name);
 }
 if((*engine::modes::Manager_Field<Global_Mode_YY*,0x38>())->Mode==0) {if(!*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()) {*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()=1;*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>()=0;}*engine::ui::Panel_Phase_Field<std::int32_t>()=3;}
}
REIMPL_REPLACE(0x140114660,leaf::Open_Fleet_Summary_YY);
void Prepare_Nearby_Fleet_Conflict_YY(void*,void* attacker,void* planet) {
 auto* a=static_cast<Fleet_Object_YY*>(attacker);auto* p=static_cast<Fleet_Object_YY*>(planet);
 auto* game=static_cast<Game_Manager_YY*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
 auto* list=static_cast<Pointer_Dynamic_YY*>(Collect_Objects_Of_Type_BQ(game->Registry,a->Type,nullptr));
 const auto planetOwner=p->Owner,attackerOwner=a->Owner;const auto count=list->Count;
 for(std::int64_t i=0;i<count;++i) {
  auto* fleet=static_cast<Fleet_Object_YY*>(list->Data[i]);
  // Signature from call site 140569793: rcx fleet, edx component 4; pointer result.
  void* locomotor=Slot_YY<void*>(fleet,2,std::uint32_t{4});
  if(fleet==a || gameobject::Fleet_Target(locomotor,fleet)!=p || (fleet->Owner!=planetOwner && fleet->Owner!=attackerOwner) || !fleet->Path) continue;
  if(fleet->Path->Route.size()!=0) {
   const auto id=fleet->Path->Route.First[fleet->Path->Index];game=static_cast<Game_Manager_YY*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
   if(::collision::Find_Object_By_Id(game->Registry,id)!=p) continue;
  }
  auto* state=fleet->State;auto* path=fleet->Path;
  Debug_Printf("Nearby %s fleet joins conflict at %s (player %d)\n",
               fleet->Owner==attackerOwner?"attacking":"defending",p->Type->Name.c_str(),fleet->Owner);
  Attach_Fleet_To_Planet_XL(locomotor,fleet,p,-2,1);Set_Contained_Float_SD(locomotor,fleet,0.0f);Set_Fleet_Tether_Target_YL(locomotor,fleet,nullptr,0);
  if(path->Route.size()!=0) path->Route.Last=path->Route.First;
  state->Idle=1;void* signals=engine::signals::Get_Dispatcher();Dispatch_Optional_Signal_UB(signals,fleet->Signal,10,0);
 }
}
REIMPL_REPLACE(0x140569700,leaf::Prepare_Nearby_Fleet_Conflict_YY);
}

#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/foundation/random_hash.hpp"
#include <intrin.h>
namespace {
struct Lua_Tag_YY {void* Unknown;Lua_Tag_YY* Parent;};
static_assert(offsetof(Lua_Tag_YY,Parent)==8);
struct Lua_Arguments_YY {char Pad[0x10];game_stl::Vector<void*> Values;};
static_assert(offsetof(Lua_Arguments_YY,Values)==0x10);
struct Lua_String_YY {char Pad[0x10];game_stl::String Text;};
static_assert(offsetof(Lua_String_YY,Text)==0x10);
bool Has_Tag_YY(void* object,std::uintptr_t tag) {
 // Signature from call sites 14069614c/1ae/1ff/292: rcx Lua value,
 // slot4 returns the tag chain. Refcount slots 0/1 take rcx only.
 for(auto* t=Slot_YY<Lua_Tag_YY*>(object,4);t;t=t->Parent) if(engine::lua::Type_Matches(t,tag)) return true;
 return false;
}
void* Cast_Lua_YY(void* value,std::uintptr_t tag) {if(!value)return nullptr;Reference_YY(value,0);void* result=nullptr;if(Has_Tag_YY(value,tag)){Reference_YY(value,0);result=value;}Reference_YY(value,1);return result;}
void Set_Reference_YY(void** destination,void* value) {if(*destination!=value){if(*destination)Reference_YY(*destination,1);*destination=value;if(value)Reference_YY(value,0);}}
struct Production_Status_YY {char Pad[0x40];void* Player;void* Type;void* Planet;void* Unknown;void* Budget;char Pad68[4];std::uint32_t ID;};
static_assert(offsetof(Production_Status_YY,Player)==0x40);
static_assert(offsetof(Production_Status_YY,Type)==0x48);
static_assert(offsetof(Production_Status_YY,Planet)==0x50);
static_assert(offsetof(Production_Status_YY,Budget)==0x60);
static_assert(offsetof(Production_Status_YY,ID)==0x6c);
struct Production_Object_YY {char Pad[0x4c];std::int32_t ID;};
static_assert(offsetof(Production_Object_YY,ID)==0x4c);
struct Production_Planet_YY {char Pad[0x50];std::int32_t ID;};
static_assert(offsetof(Production_Planet_YY,ID)==0x50);
struct Production_Type_YY {char Pad[0xf0];std::int32_t ID;char Padf4[0x7a8];std::int32_t Requirement;};
static_assert(offsetof(Production_Type_YY,ID)==0xf0);
static_assert(offsetof(Production_Type_YY,Requirement)==0x89c);
void* Unwrap_YY(void* value) {return reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(value));}
struct Refit_Strategy_YY {char Pad[0x38];void* Players;char Pad40[0x10];void* Builder;};
static_assert(offsetof(Refit_Strategy_YY,Players)==0x38);
static_assert(offsetof(Refit_Strategy_YY,Builder)==0x50);
struct Refit_Child_YY {char Pad[0x28];Refit_Strategy_YY* Strategy;};
static_assert(offsetof(Refit_Child_YY,Strategy)==0x28);
struct Category_Score_YY {std::uint32_t Category;float Cumulative;};
static_assert(sizeof(Category_Score_YY)==8);
static_assert(offsetof(Category_Score_YY,Category)==0);
static_assert(offsetof(Category_Score_YY,Cumulative)==4);
struct Refit_World_YY {char Pad[0x68];void* Owner;char Pad70[0x14];std::int32_t Tech;};
static_assert(offsetof(Refit_World_YY,Owner)==0x68);
static_assert(offsetof(Refit_World_YY,Tech)==0x84);
struct Refit_Context_Data_YY {char Pad[0x2c];std::uint32_t Category;};
static_assert(offsetof(Refit_Context_Data_YY,Category)==0x2c);
struct Refit_Context_YY {char Pad[0x48];Refit_Context_Data_YY** Data;};
static_assert(offsetof(Refit_Context_YY,Data)==0x48);
struct Refit_Plan_YY {char Pad[0x88];Refit_Context_YY* Context;};
static_assert(offsetof(Refit_Plan_YY,Context)==0x88);
struct Refit_YY {char Pad[0xe8];void* Categories;Refit_Plan_YY* Plan;};
static_assert(offsetof(Refit_YY,Categories)==0xe8);
static_assert(offsetof(Refit_YY,Plan)==0xf0);
void Guard_Refit_Scores_YY() {
 const auto index=*reimpl::at<std::uint32_t>(0x140b3b9a0);auto* tls=reinterpret_cast<char**>(__readgsqword(0x58));
 struct Epoch_YY {char Pad[0xd4];std::int32_t Value;};static_assert(offsetof(Epoch_YY,Value)==0xd4);
 auto* guard=reimpl::at<std::int32_t>(0x140b3a8c8);
 if(*guard>reinterpret_cast<Epoch_YY*>(tls[index])->Value) {reimpl::call<void>(0x14076a054,guard);if(*guard==-1){reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(0x1407f9840));reimpl::call<void>(0x140769ff4,guard);}}
}
}
namespace leaf {
void* Produce_Object_YY(void* self,void* script,void* arguments) {
 auto* args=static_cast<Lua_Arguments_YY*>(arguments);
 if(args->Values.size()!=3){Script_Error_VR(script,"ProduceObjectClass::Function_Call -- Invalid Number of parameters: %d should be 3.",args->Values.size());return nullptr;}
 void* player=Cast_Lua_YY(args->Values.First[0],0x140a44260);
 return engine::lua::With_Reference(player,[&]() -> void* {
  void* type=Cast_Lua_YY(args->Values.First[1],0x140a44270);
  return engine::lua::With_Reference(type,[&]() -> void* {
   if(!type){void* value=args->Values.First[1];if(value && Has_Tag_YY(value,0x140a157d0)){auto* native=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),static_cast<Lua_String_YY*>(value)->Text.c_str());if(native){type=engine::lua::Wrap_Type(native,script);if(type)Reference_YY(type,0);}}}
   void* planet=Cast_Lua_YY(args->Values.First[2],0x140a43b18);
   return engine::lua::With_Reference(planet,[&]() -> void* {
    if(!player || !type || !planet){auto ok="Ok";auto bad="Invalid";Script_Error_VR(script,"ProduceObjectClass::Function_Call -- Invalid parameter, Player: %s, Object: %s, Planet: %s",player?ok:bad,type?ok:bad,planet?ok:bad);return nullptr;}
    auto* held=static_cast<luascript::LuaVar*>(Create_Production_Status_QF(0x805));held->AddRef();
    return engine::lua::With_Reference(held,[&]() -> void* {
     auto* status=reinterpret_cast<Production_Status_YY*>(held);
     void* budget=Forward_Object58_Flag_Entry(script,const_cast<char*>("Budget"),0);if(budget)Reference_YY(budget,0);
     return engine::lua::With_Reference(budget,[&]() -> void* {
      // Lua nil is represented by a fresh null LuaPointer, not a BudgetWrapper.
      void* effective=budget;
      if(budget && static_cast<luascript::LuaVar*>(budget)->Get_Type_Info()==engine::lua::Pointer_Type() && !static_cast<luascript::LuaPointer*>(budget)->Value)effective=nullptr;
      auto id=engine::lua::Next_Production_Request()&0x7f;Set_Ref_Field_28(status,self);
      Set_Reference_YY(&status->Player,player);Set_Reference_YY(&status->Type,type);Set_Reference_YY(&status->Planet,planet);status->ID=id;Set_Reference_YY(&status->Budget,effective);
      if(status->Budget){auto cost=Get_Type_Cost_VS(Unwrap_YY(type),nullptr);Set_Owned_Record_Float_SC(status->Budget,static_cast<float>(static_cast<std::int32_t>(cost)));}
      Slot_YY<void>(status,16,std::uint32_t{0});
      auto eventID=engine::lua::Next_Production_Request();
      void* planetObject=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x60>(planet));void* typeObject=Unwrap_YY(type);void* playerObject=Unwrap_YY(player);
      if(!Can_Produce_Type_WC(playerObject,typeObject,planetObject,0,1,nullptr,nullptr)){++engine::lua::Next_Production_Request();Script_Error_VR(script,"ProduceObjectClass::Function_Call -- Scheduling Production Event Failed!");return nullptr;}
      ProductionEventClass event;
      Store_Record_0x48_To_0x5c(&event,static_cast<Production_Type_YY*>(typeObject)->ID,static_cast<Production_Planet_YY*>(planetObject)->ID,static_cast<std::int32_t>(eventID),0,-1,-1);
      event.PlayerID=static_cast<Production_Object_YY*>(playerObject)->ID;Process_Tactical_Production_YT(&event);
      ++engine::lua::Next_Production_Request();
      // The explicit temporary reference survives result allocation failure and
      // is released by native Lua cleanup after the result table retains it.
      return luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),held);
     });
    });
   });
  });
 });
}
REIMPL_REPLACE(0x1406960e0,leaf::Produce_Object_YY);
void Refit_Production_Categories_YY(void* self,float budget,void* object,void* counts,float divisor,std::int32_t multiplier,void* output) {
 auto* refit=static_cast<Refit_YY*>(self);auto* quantities=static_cast<game_stl::Vector<std::int32_t>*>(counts);
 Guard_Refit_Scores_YY();auto* scores=reimpl::at<game_stl::Vector<Category_Score_YY>>(0x140b3a8b0);if(scores->size()!=0)scores->Last=scores->First;
 auto* child=static_cast<Refit_Child_YY*>(Get_Target_Child_Value_UB(refit->Plan));void* builder=child->Strategy->Builder;
 // Signatures from call sites 1406ce00e/039/046: rcx object + edx 3;
 // rcx players slot8 returns pointer to vector; rcx selected player slot7 returns AI.
 void* component=Slot_YY<void*>(object,2,std::uint32_t{3});child=static_cast<Refit_Child_YY*>(Get_Target_Child_Value_UB(refit->Plan));void* players=child->Strategy->Players;
 auto index=gameobject::Planetary_Index(component);
 auto* playerList=Slot_YY<game_stl::Vector<void*>*>(players,8);void* ai=Slot_YY<void*>(playerList->First[index],7);
 auto* world=reimpl::original<Refit_World_YY*(*)(void*)>(0x1405f7020)(refit->Plan);void* owner=world->Owner;
 for(std::uint32_t i=0;i<quantities->size();++i) {
  auto capacity=Pointer_Table_Item_Field_18_Entry(refit->Categories,static_cast<std::int32_t>(i));auto current=quantities->First[i];auto desired=static_cast<std::int32_t>((static_cast<float>(capacity)/divisor)*static_cast<float>(multiplier));
  if(current<desired) {float weight=static_cast<float>(desired-current);if(weight>0.0f){Category_Score_YY score{i,(scores->size()==0?0.0f:scores->Last[-1].Cumulative)+weight};if(scores->Last==scores->End)Insert_Qword_SU(scores,scores->Last,&score);else {*scores->Last=score;++scores->Last;}}}
 }
 if(static_cast<std::int32_t>(scores->size())==0)return;
 while(budget>0.0f) {
  std::uint32_t category=0;auto n=static_cast<std::uint32_t>(scores->size());
  if(n && !(0.0f>=scores->First[n-1].Cumulative)) {
   const double sample=leaf_h::Random_Float_Between(0.0f,scores->First[n-1].Cumulative);
   std::uint32_t low=0,high=static_cast<std::uint32_t>(scores->size())-1,last=high;
   for(;;){auto mid=(low+high)>>1;const double previous=mid?scores->First[mid-1].Cumulative:0.0f;if(previous>=sample){if(!mid){category=scores->First[0].Category;break;}high=mid-1;}else if(!(sample>scores->First[mid].Cumulative)){category=scores->First[mid].Category;break;}else if(mid>=last){category=scores->First[last].Category;break;}else low=mid+1;}
  }
  auto* list=static_cast<game_stl::Vector<void*>*>(Item_Body_At_Index_Entry(refit->Categories,static_cast<std::int32_t>(category)));
  const auto count=list->size();if(count>0x1fffffffffffffffULL)reimpl::original<void(*)()>(0x1400225f0)();
  game_stl::Vector<void*> candidates{};
  if(count){candidates.First=static_cast<void**>(game_stl::Allocate_Bytes(count*8));candidates.Last=candidates.End=candidates.First+count;std::memmove(candidates.First,list->First,count*8);}
  void* selected=nullptr;
  for(;;) {
   if(candidates.size()==0){if(candidates.First)game_stl::Free_Storage(&candidates);return;}
   const auto i=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(candidates.size())-1);selected=candidates.First[i];
   bool valid=List_Contains_Pointer(selected,owner) && static_cast<std::int32_t>(Get_Type_Cost_VS(selected,nullptr))>0;
   if(valid){world=reimpl::original<Refit_World_YY*(*)(void*)>(0x1405f7020)(refit->Plan);valid=static_cast<Production_Type_YY*>(selected)->Requirement<=world->Tech;if(valid)valid=Average_Production_Time_YO(ai,selected,(*refit->Plan->Context->Data)->Category,1)!=1e18f;}
   if(valid)break;
   std::memmove(candidates.First+i,candidates.First+i+1,static_cast<std::size_t>(candidates.Last-(candidates.First+i+1))*8);--candidates.Last;
  }
  auto cost=static_cast<std::int32_t>(Get_Type_Cost_VS(selected,nullptr));
  // The cost comparison precedes the capacity query in the original.
  if(budget<static_cast<float>(cost)){if(candidates.First)game_stl::Free_Storage(&candidates);return;}
  auto capacity=Pointer_Table_Item_Field_18_Entry(refit->Categories,static_cast<std::int32_t>(category));
  if(static_cast<std::int32_t>((static_cast<float>(capacity)/divisor)*static_cast<float>(multiplier))<=quantities->First[category]){if(candidates.First)game_stl::Free_Storage(&candidates);return;}
  budget-=static_cast<float>(cost);auto* task=Create_Build_Task_PN(builder,selected,object,self,category,0);Append_Referenced_Object_UA(output,task);Append_Type_And_Value_YK(self,selected,category);++quantities->First[category];if(candidates.First)game_stl::Free_Storage(&candidates);
 }
}
REIMPL_REPLACE(0x1406cdf60,leaf::Refit_Production_Categories_YY);
}

#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
namespace {
struct Radar_YY {char Pad[0xfa0];std::uint8_t Active;char Padfa1[7];void* Model;char Padfb0[0x10];void* Camera;void* Scene;char Padfd0[0x114c];std::int32_t Mode;char Pad2120[0x7e8];void* Gate;char Pad2910[0x124];std::uint8_t Alternate;char Pad2a35[0x123];std::uint8_t Hidden;};
static_assert(offsetof(Radar_YY,Active)==0xfa0);
static_assert(offsetof(Radar_YY,Model)==0xfa8);
static_assert(offsetof(Radar_YY,Camera)==0xfc0);
static_assert(offsetof(Radar_YY,Scene)==0xfc8);
static_assert(offsetof(Radar_YY,Mode)==0x211c);
static_assert(offsetof(Radar_YY,Gate)==0x2908);
static_assert(offsetof(Radar_YY,Alternate)==0x2a34);
static_assert(offsetof(Radar_YY,Hidden)==0x2b58);
struct Radar_Global_YY {char Pad[0x18];void* Camera;char Pad20[0x24];std::int32_t Enabled;};
static_assert(offsetof(Radar_Global_YY,Camera)==0x18);
static_assert(offsetof(Radar_Global_YY,Enabled)==0x44);
}
namespace leaf {
void Update_Galactic_Radar_YY(void* self) {
 auto* r=static_cast<Radar_YY*>(self);void* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x204));auto* vt=*static_cast<void***>(widget);void* text=Widget_String_YY(widget);
 // Signature from call site 1403ed838: rcx widget, rdx text, r8d zero.
 reinterpret_cast<void(*)(void*,void*,std::uint32_t)>(vt[20])(widget,text,0);
 if(r->Mode!=1 || reimpl::original<bool(*)(void*)>(0x14030a6a0)(self) || r->Hidden || r->Gate) {
  if(r->Model && r->Active){
   // Signature from call site 1403edcd7: rcx scene, rdx model.
   Slot_YY<void>(r->Scene,6,r->Model);Set_Flag_Pair(r->Model,1);r->Active=0;
  }return;
 }
 if(!r->Model){void* model=Load_Model_Animations_YP("data/art/models/i_galactic_radar.alo",nullptr);if(model){Set_Reference_YY(&r->Model,model);Set_Flag_Pair(model,1);leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(model)),0);r->Active=0;}}
 if(!r->Model)return;
 // Signature from call site 1403ed923: rcx scene, rdx tested model.
 if(!r->Active){Slot_YY<void>(r->Scene,5,r->Model);Set_Flag_Pair(r->Model,0);r->Active=1;}
 void* frame=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(r->Alternate?0x2c2:0x4d));float* frameSize=Widget_Size_YY(frame);
 // Signature from call site 1403ed96a: rcx widget, dl one; r8 is vtable scratch.
 Slot_YY<void>(widget,15,std::uint8_t{1});
 auto global=[](){return engine::graphics::Galactic_Camera<Radar_Global_YY>();};float bounds[12];reimpl::original<void(*)(void*,float*)>(0x1402619f0)(global()->Camera,bounds);
 float denominator=(bounds[11]+bounds[10]*-1.0f)-bounds[11];
 float x=(((bounds[3]+bounds[2]*-1.0f)-bounds[3])/denominator)*(0.0f-bounds[11])+bounds[3];
 float y=(((bounds[7]+bounds[6]*-1.0f)-bounds[7])/denominator)*(0.0f-bounds[11])+bounds[7];
 float* size=Widget_Size_YY(frame);float offset[3]={x/380.0f*(size[0]/2.0f),y/460.0f*(size[1]/2.0f)-10.0f,0.0f};
 float opacity=1.0f;
 if(global()->Enabled){float value=1.0f-leaf::Float_3c_If_Int_44_Nonzero_AD(global());opacity=0.125f>value?0.125f:(1.0f<value?1.0f:value);}
 // Signature from call site 1403edac1: rcx widget, xmm1 opacity.
 Slot_YY<void>(widget,8,opacity);Set_Flag_Pair(r->Model,global()->Enabled!=0);size=Widget_Size_YY(widget);
 float halfX=size[0]/2.0f,halfY=size[1]/2.0f,frameX=frameSize[0]/2.0f,frameY=frameSize[1]/2.0f;
 if(-frameX>offset[0]-halfX)offset[0]+=(-frameX-(offset[0]-halfX));
 if(offset[0]+halfX>frameX)offset[0]-=((offset[0]+halfX)-frameX);
 if(-frameY>offset[1]-halfY)offset[1]+=(-frameY-(offset[1]-halfY));
 if(halfY+offset[1]>frameY)offset[1]-=((halfY+offset[1])-frameY);
 float projected[2];float* point=Project_Component_Offset_MC(self,projected,frame,offset);float origin[4],direction[12];Camera_Pixel_Ray_RY(r->Camera,static_cast<std::int32_t>(point[0]),static_cast<std::int32_t>(point[1]),origin,direction);
 if(r->Model){origin[0]=static_cast<float>(Round_Float_To_Int(origin[0]))+0.5f;origin[1]=static_cast<float>(Round_Float_To_Int(origin[1]))+0.5f;float matrix[12]={1,0,0,origin[0],0,1,0,origin[1],0,0,1,origin[2]};
  // Signature from call site 1403edc9a: rcx model, rdx matrix.
  Slot_YY<void>(r->Model,5,static_cast<float*>(matrix));}
}
REIMPL_REPLACE(0x1403ed800,leaf::Update_Galactic_Radar_YY);
}

#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_yu/leaf_api_yu.hpp"
namespace {
struct Selection_Value_YY {char Pad[0x30];float Limit;};
static_assert(offsetof(Selection_Value_YY,Limit)==0x30);
struct Selection_Context_YY {char Pad[0x48];Selection_Value_YY** Value;};
static_assert(offsetof(Selection_Context_YY,Value)==0x48);
struct Selection_YY {char Pad[0x20];Selection_Context_YY* Context;char Pad28[8];float Base,Scale,Estimate;char Pad3c[0xc];float Limit;char Pad4c[0xc];game_stl::Vector<std::uint64_t> Selected;game_stl::Vector<std::uint32_t> Values;game_stl::Vector<void*> Objects;game_stl::Vector<std::uint32_t> Indices;game_stl::Vector<std::uint32_t> Costs;game_stl::Vector<void*> Candidates;char Pade8[0x1c];std::uint32_t Iteration;char Pad108[0x18];game_stl::Vector<std::uint32_t> Modes;char Pad138[0x60];std::int32_t Mode;char Pad19c[0x10];std::uint32_t Mask;};
static_assert(offsetof(Selection_YY,Context)==0x20);
static_assert(offsetof(Selection_YY,Base)==0x30);
static_assert(offsetof(Selection_YY,Scale)==0x34);
static_assert(offsetof(Selection_YY,Estimate)==0x38);
static_assert(offsetof(Selection_YY,Limit)==0x48);
static_assert(offsetof(Selection_YY,Selected)==0x58);
static_assert(offsetof(Selection_YY,Values)==0x70);
static_assert(offsetof(Selection_YY,Objects)==0x88);
static_assert(offsetof(Selection_YY,Indices)==0xa0);
static_assert(offsetof(Selection_YY,Costs)==0xb8);
static_assert(offsetof(Selection_YY,Candidates)==0xd0);
static_assert(offsetof(Selection_YY,Iteration)==0x104);
static_assert(offsetof(Selection_YY,Modes)==0x120);
static_assert(offsetof(Selection_YY,Mode)==0x198);
static_assert(offsetof(Selection_YY,Mask)==0x1ac);
struct Selection_Score_YY {float Score;std::int32_t Index,Other;char Padc[4];std::uint32_t Cost,Value;char Pad18[0x48];game_stl::Vector<void*> Objects;game_stl::Vector<std::uint32_t> Indices;char Pad90[0x28];};
static_assert(offsetof(Selection_Score_YY,Score)==0);
static_assert(offsetof(Selection_Score_YY,Index)==4);
static_assert(offsetof(Selection_Score_YY,Other)==8);
static_assert(offsetof(Selection_Score_YY,Cost)==0x10);
static_assert(offsetof(Selection_Score_YY,Value)==0x14);
static_assert(offsetof(Selection_Score_YY,Objects)==0x60);
static_assert(offsetof(Selection_Score_YY,Indices)==0x78);
static_assert(sizeof(Selection_Score_YY)==0xb8);
void Append_Dword_YY(game_stl::Vector<std::uint32_t>* v,const std::uint32_t* value){if(v->Last==v->End)leaf::Insert_Dword_Reallocate_TA(v,v->Last,value);else{*v->Last=*value;++v->Last;}}
}
namespace leaf {
void Select_Production_Candidates_YY(void* self) {
 auto* s=static_cast<Selection_YY*>(self);++s->Iteration;Reset_Selection_Cache_UD(self);
 auto criteria=[&]()->game_stl::Vector<void*>& {return engine::ai::Property_Lists()[s->Mode];};
 // Signatures from call sites 1406c3e3f/eaf/f19/4579: rcx criterion,
 // rdx selector, r8 mode reloaded by the preceding loop-count code
 // (slot4 only preserves it on its first iteration); results ignored. Slot1 at 1406c403b additionally
 // receives edx candidate index and r8 selector and returns xmm0 float.
 for(auto slot:{std::size_t{5},std::size_t{3},std::size_t{4}}){std::uint32_t mask=1;for(std::int32_t i=0;i<static_cast<std::int32_t>(criteria().size());++i){if(slot!=4)s->Mask=mask;Slot_YY<void>(criteria().First[i],slot,self,slot!=4 || i==0?static_cast<std::uintptr_t>(static_cast<std::intptr_t>(s->Mode)):std::uintptr_t{0});mask=(mask<<1)|(mask>>31);}}
 auto* scores=engine::ai::Selection_Cache_Buffer<game_stl::Vector<Selection_Score_YY>>(engine::ai::Selection_Buffer::GoalRecords);
 for(;;){
  for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Candidates.size());++i){bool remove=false;auto& rec=scores->First[i];rec.Score=0;rec.Index=-1;rec.Other=-1;rec.Value=0xffffffff;
   for(std::int32_t j=0;j<static_cast<std::int32_t>(criteria().size());++j){float score=Slot_YY<float>(criteria().First[j],1,i,self);if(score==1e18f){
     // Signature from call site 1406c405f: rcx criterion; al is tested.
     if(Slot_YY<bool>(criteria().First[j],7))remove=true;scores->First[i].Score=-score;j=static_cast<std::int32_t>(criteria().size());
    }else scores->First[i].Score=score+scores->First[i].Score;
   }
   if(remove){std::memmove(s->Candidates.First+i,s->Candidates.First+i+1,static_cast<std::size_t>(s->Candidates.Last-(s->Candidates.First+i+1))*8);--s->Candidates.Last;Move_Plan_Records_LB(scores->First+i+1,scores->Last,scores->First+i);Destroy_Four_Vectors_KT(scores->Last-1);--scores->Last;--i;}
  }
  if (s->Selected.size()) {
   // The original checks for a sole surviving choice before each rejection.
   // Count once and update in order so the last choice is still protected.
   // The negated comparison counts unordered scores just as the scan did.
   auto active = [](float score) { return !(score <= -1e18f); };
   std::size_t remaining = 0;
   for (auto* score = scores->First; score != scores->Last; ++score)
    if (active(score->Score)) ++remaining;
   for (std::uint32_t i = 0; remaining > 1 && i < scores->size(); ++i) {
    if (!active(scores->First[i].Score)) continue;
    std::uint32_t count = 0;
    for (auto* p = s->Selected.First; p != s->Selected.Last; ++p)
     if (*p == reinterpret_cast<std::uint64_t>(s->Candidates.First[i])) ++count;
    if (static_cast<float>(count) / static_cast<float>(static_cast<std::uint32_t>(s->Selected.size())) >= 0.5f) {
     scores->First[i].Score = -1e18f;
     --remaining;
    }
   }
  }
  std::int32_t selected=-1;float best=-1e18f;for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Candidates.size());++i)if(scores->First[i].Score>best){selected=i;best=scores->First[i].Score;}
  if(selected==-1){for(std::int32_t i=0;i<static_cast<std::int32_t>(criteria().size());++i)Slot_YY<void>(criteria().First[i],6,self);return;}
  auto* candidate=reinterpret_cast<std::uint64_t*>(s->Candidates.First+selected);if(s->Selected.Last==s->Selected.End)Insert_Qword_Vector_TB(&s->Selected,s->Selected.Last,candidate);else{*s->Selected.Last=*candidate;++s->Selected.Last;}
  auto value=static_cast<std::uint32_t>(selected);Append_Dword_YY(engine::ai::Selection_Cache_Buffer<game_stl::Vector<std::uint32_t>>(engine::ai::Selection_Buffer::SelectedIndices),&value);
  Append_Dword_YY(&s->Values,&scores->First[selected].Value);Append_Dword_YY(&s->Costs,&scores->First[selected].Cost);
  // The fifth stack bytes at 1406c440a/4432 are unused by both callees.
  Insert_Qword_Range_SM(&s->Objects,s->Objects.Last,scores->First[selected].Objects.First,scores->First[selected].Objects.Last);
  Insert_Dword_Range_SN(&s->Indices,s->Indices.First,scores->First[selected].Indices.First,scores->First[selected].Indices.Last);
  if(s->Mode==0){std::uint32_t mode=0xffffffff;Append_Dword_YY(&s->Modes,&mode);}
  // Signature from call site 1406c44bb: rcx criterion, edx selection, r8 self.
  for(std::int32_t i=0;i<static_cast<std::int32_t>(criteria().size());++i)Slot_YY<void>(criteria().First[i],2,selected,self);
  Estimate_Selected_Production_YU(self);if(s->Limit>0){float limit=s->Limit;float context=(*s->Context->Value)->Limit;if(context>=0 && !(context>limit))limit=context;s->Estimate=limit*s->Scale+s->Base;}
 }
}
REIMPL_REPLACE(0x1406c3da0,leaf::Select_Production_Candidates_YY);
}

#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/render/model_hierarchy.hpp"
namespace {
struct Model_Point_YY {float X,Y,Z;};
static_assert(sizeof(Model_Point_YY)==12);
static_assert(offsetof(Model_Point_YY,X)==0);
static_assert(offsetof(Model_Point_YY,Y)==4);
static_assert(offsetof(Model_Point_YY,Z)==8);
struct Model_Record_YY {void* Model;DynamicVectorClass<Model_Point_YY> Points;std::int32_t Key;char Pad24[4];void* Type;std::int32_t Animation;std::uint8_t Flag;};
static_assert(offsetof(Model_Record_YY,Model)==0);
static_assert(offsetof(Model_Record_YY,Points)==8);
static_assert(offsetof(Model_Record_YY,Key)==0x20);
static_assert(offsetof(Model_Record_YY,Type)==0x28);
static_assert(offsetof(Model_Record_YY,Animation)==0x30);
static_assert(offsetof(Model_Record_YY,Flag)==0x34);
static_assert(sizeof(Model_Record_YY)==0x38);
struct Model_Node_YY {Model_Node_YY *Left,*Parent,*Right;std::uint8_t Color,Nil;char Pad1a[6];std::int32_t Key;char Pad24[4];Model_Record_YY* Value;};
static_assert(offsetof(Model_Node_YY,Left)==0);
static_assert(offsetof(Model_Node_YY,Parent)==8);
static_assert(offsetof(Model_Node_YY,Right)==0x10);
static_assert(offsetof(Model_Node_YY,Color)==0x18);
static_assert(offsetof(Model_Node_YY,Nil)==0x19);
static_assert(offsetof(Model_Node_YY,Key)==0x20);
static_assert(offsetof(Model_Node_YY,Value)==0x28);
static_assert(sizeof(Model_Node_YY)==0x30);
struct Model_Map_YY {Model_Node_YY* Head;std::uint64_t Size;};
static_assert(offsetof(Model_Map_YY,Head)==0);
static_assert(offsetof(Model_Map_YY,Size)==8);
struct Model_Location_YY {Model_Node_YY* Parent;std::uint32_t Left;char Pad[4];};
static_assert(offsetof(Model_Location_YY,Parent)==0);
static_assert(offsetof(Model_Location_YY,Left)==8);
struct Animation_Index_YY {char Pad[0xc4];std::int32_t Index;};
static_assert(offsetof(Animation_Index_YY,Index)==0xc4);
void Append_Model_Point_YY(DynamicVectorClass<Model_Point_YY>& v,const Model_Point_YY& point){
 if(v.ActiveCount>=v.VectorMax){auto capacity=v.VectorMax;auto growth=capacity/10;if(growth<10)growth=10;auto next=capacity+growth;auto* old=v.Vector;auto count=v.ActiveCount;
  if(!next){if(old){if(v.IsAllocated)(*reimpl::at<BOOL(*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,old);else game_stl::Game_Delete(old,0);v.Vector=nullptr;v.VectorMax=0;count=0;}}
  else {std::size_t bytes=static_cast<std::size_t>(static_cast<std::int64_t>(next))*12;Model_Point_YY* data;
   if(v.IsAllocated){auto heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();if(old)data=static_cast<Model_Point_YY*>((*reimpl::at<LPVOID(*)(HANDLE,DWORD,LPVOID,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,old,bytes));else data=static_cast<Model_Point_YY*>((*reimpl::at<LPVOID(*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes));}
   else {data=static_cast<Model_Point_YY*>(reimpl::call<void*>(0x140769c9c,bytes));if(old){auto copied=next<capacity?next:capacity;for(std::int32_t i=0;i<copied;++i)data[i]=old[i];game_stl::Game_Delete(old,0);}}
   v.Vector=data;v.VectorMax=next;count=old?(v.ActiveCount<next?v.ActiveCount:next):0;
  }v.ActiveCount=count;
 }auto index=v.ActiveCount;++v.ActiveCount;v.Vector[index]=point;
}
}
namespace leaf {
bool Load_Model_Record_Map_YY(void* self,void* input){
 if(!input)return false;auto* map=static_cast<Model_Map_YY*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);engine::modes::Queue_World_Callback({+[](void* p,void*){leaf::Restore_Fogged_Models_SR(p);},self});std::uint8_t success=1;
 auto close=[&](){success&=static_cast<std::uint8_t>(reader->Close_Chunk());};auto microClose=[&](){success&=static_cast<std::uint8_t>(reader->Close_Micro_Chunk());};
 while(reader->Open_Chunk()){
  if(reader->Cur_Chunk_Id()==0)while(reader->Open_Chunk()){
   if(reader->Cur_Chunk_Id()==1)while(reader->Open_Chunk()){
    if(reader->Cur_Chunk_Id()==2){auto* rec=static_cast<Model_Record_YY*>(game_stl::Game_New(0x38));if(rec){rec->Model=nullptr;engine::modes::Install_Vector_Table(&rec->Points,engine::modes::Vector_Kind::Positions);rec->Points.Vector=nullptr;rec->Points.ActiveCount=0;rec->Points.VectorMax=0;rec->Points.IsAllocated=-1;rec->Key=0x3fffff;rec->Type=nullptr;rec->Animation=-1;rec->Flag=0;}
     // Stack matrix/color storage deliberately remains uninitialized until read.
     float matrix[12];float color[10];
     while(reader->Open_Chunk()){
      auto chunk=reader->Cur_Chunk_Id();
      if(chunk==3){while(reader->Open_Micro_Chunk()){switch(reader->Cur_Micro_Chunk_Id()){
       case 0:reader->Read(&rec->Key,4,nullptr);break;
       case 1:{std::uint32_t id=0xffffffff;success&=static_cast<std::uint8_t>(reader->Read(&id,4,nullptr));rec->Type=id?Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),id):nullptr;break;}
       case 2:reader->Read(&rec->Flag,1,nullptr);break;
       case 3:reader->Read(&rec->Animation,4,nullptr);break;
      }microClose();}}
      else if(chunk==4 && rec->Type){void* model=Get_Type_Model_YP(rec->Type,-1,nullptr);
       // Signature from call site 1404eba01: rcx model, edx zero, r8 vtable scratch; rax instance.
       Set_Reference_YY(&rec->Model,Slot_YY<void*>(model,4,std::uint32_t{0}));std::int32_t animation=0,group=-1;std::uint32_t index=0xffff;
       while(reader->Open_Micro_Chunk()){switch(reader->Cur_Micro_Chunk_Id()){
        case 4:for(int i=0;i<3;++i)success&=static_cast<std::uint8_t>(reader->Read(matrix+i*4,16,nullptr));break;
        case 5:for(int i=0;i<3;++i)success&=static_cast<std::uint8_t>(reader->Read(color+i,4,nullptr));break;
        case 6:reader->Read(&animation,4,nullptr);break;
        case 8:reader->Read(&group,4,nullptr);break;
        case 9:reader->Read(&index,4,nullptr);break;
       }microClose();}
       if(success==1){
        // Signature from call site 1404ebb62: rcx instance, rdx matrix; ignored result.
        Slot_YY<void>(rec->Model,5,static_cast<float*>(matrix));Set_Model_Color_WL(rec->Model,color,0);auto* hierarchy=static_cast<Animation_Index_YY*>(game::Get_Hierarchy_Model(rec->Model));if(hierarchy && animation>=0 && animation<=Max_Object_Field_C4(hierarchy))hierarchy->Index=animation;if(group!=-1)Set_Model_Animation_State_RO(rec->Model,group,index,1,0,1,0,0);
       }
      }else if(chunk==5){while(reader->Open_Micro_Chunk()){if(reader->Cur_Micro_Chunk_Id()==7){Model_Point_YY point;success&=static_cast<std::uint8_t>(reader->Read(&point.X,4,nullptr));success&=static_cast<std::uint8_t>(reader->Read(&point.Y,4,nullptr));success&=static_cast<std::uint8_t>(reader->Read(&point.Z,4,nullptr));Append_Model_Point_YY(rec->Points,point);}microClose();}}
      close();
     }
     Model_Node_YY* node=map->Head->Parent;Model_Node_YY* lower=map->Head;Model_Location_YY location{node,0,{}};
     while(!node->Nil){location.Parent=node;if(rec->Key<=node->Key){lower=node;location.Left=1;node=node->Left;}else{location.Left=0;node=node->Right;}}
     if(lower->Nil || rec->Key<lower->Key){if(map->Size==0x555555555555555ULL)leaf::Throw_Vector_Too_Long_RZ();auto* added=static_cast<Model_Node_YY*>(game_stl::Game_New(0x30));added->Key=rec->Key;added->Value=nullptr;added->Left=added->Parent=added->Right=map->Head;added->Color=added->Nil=0;lower=static_cast<Model_Node_YY*>(Insert_Tree_Node_QI(self,&location,added));}lower->Value=rec;
    }close();
   }close();
  }close();
 }return true;
}
REIMPL_REPLACE(0x1404eb520,leaf::Load_Model_Record_Map_YY);
}

#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_no/leaf_api_no.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
namespace {
struct Planet_Type_YY {char Pad[0x140];game_stl::WString Name;char Pad160[0x1770];game_stl::String Text;char Pad18f0[0x940];game_stl::String Description;};
static_assert(offsetof(Planet_Type_YY,Name)==0x140);
static_assert(offsetof(Planet_Type_YY,Text)==0x18d0);
static_assert(offsetof(Planet_Type_YY,Description)==0x2230);
struct Planet_Object_YY {char Pad[0x298];Planet_Type_YY* Type;};
static_assert(offsetof(Planet_Object_YY,Type)==0x298);
struct Planet_UI_Row_YY {Planet_Object_YY* Object;void* Empty[3];void* Buttons[3];char Pad38[0x10];void* Name;void* Icon;void* Other;void* Five[5];void* Extra;void* Status;void* Nine[9];void* FieldE0;void* FieldE8;void* FieldF0;void* FieldF8;void* Three[3];void* Fields118[6];void* Pair[2];void* Field158;void* Text;void* Description;void* Field170;void* Field178;std::uint8_t Flag,OtherFlag;char Pad182[6];};
static_assert(offsetof(Planet_UI_Row_YY,Object)==0x0);
static_assert(offsetof(Planet_UI_Row_YY,Empty)==0x8);
static_assert(offsetof(Planet_UI_Row_YY,Buttons)==0x20);
static_assert(offsetof(Planet_UI_Row_YY,Name)==0x48);
static_assert(offsetof(Planet_UI_Row_YY,Icon)==0x50);
static_assert(offsetof(Planet_UI_Row_YY,Other)==0x58);
static_assert(offsetof(Planet_UI_Row_YY,Five)==0x60);
static_assert(offsetof(Planet_UI_Row_YY,Extra)==0x88);
static_assert(offsetof(Planet_UI_Row_YY,Status)==0x90);
static_assert(offsetof(Planet_UI_Row_YY,Nine)==0x98);
static_assert(offsetof(Planet_UI_Row_YY,FieldE0)==0xe0);
static_assert(offsetof(Planet_UI_Row_YY,FieldE8)==0xe8);
static_assert(offsetof(Planet_UI_Row_YY,FieldF0)==0xf0);
static_assert(offsetof(Planet_UI_Row_YY,FieldF8)==0xf8);
static_assert(offsetof(Planet_UI_Row_YY,Three)==0x100);
static_assert(offsetof(Planet_UI_Row_YY,Fields118)==0x118);
static_assert(offsetof(Planet_UI_Row_YY,Pair)==0x148);
static_assert(offsetof(Planet_UI_Row_YY,Field158)==0x158);
static_assert(offsetof(Planet_UI_Row_YY,Text)==0x160);
static_assert(offsetof(Planet_UI_Row_YY,Description)==0x168);
static_assert(offsetof(Planet_UI_Row_YY,Field170)==0x170);
static_assert(offsetof(Planet_UI_Row_YY,Field178)==0x178);
static_assert(offsetof(Planet_UI_Row_YY,Flag)==0x180);
static_assert(offsetof(Planet_UI_Row_YY,OtherFlag)==0x181);

static_assert(sizeof(Planet_UI_Row_YY)==0x188);
struct Planet_UI_YY {char Pad[0xdd8];DynamicVectorClass<Planet_UI_Row_YY> Rows;char PadDF0[0x1c0];std::uint32_t Selected;};
static_assert(offsetof(Planet_UI_YY,Rows)==0xdd8);
static_assert(offsetof(Planet_UI_YY,Selected)==0xfb0);
struct Planet_Global_YY {char Pad[0x18];void* Objects;};
static_assert(offsetof(Planet_Global_YY,Objects)==0x18);
void Copy_Wide_YY(game_stl::WString* dst,const game_stl::WString* src){auto size=src->Size;if(size<8){std::memcpy(dst,src->c_str(),16);dst->Capacity=7;}else{auto cap=size|7ULL;if(cap>0x7ffffffffffffffeULL)cap=0x7ffffffffffffffeULL;dst->Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(dst,cap+1));std::memmove(dst->Pointer,src->c_str(),size*2+2);dst->Capacity=cap;}dst->Size=size;}
}
namespace leaf {
void Create_Planet_Rows_YY(void* self){
 auto* global=*engine::modes::Manager_Field<Planet_Global_YY*,0x38>();if(!global)return;float point[3]={0,0,0};auto* list=static_cast<DynamicVectorClass<Planet_Object_YY*>*>(Filter_Objects_KX(global->Objects,3,-1,-1,point,0,0x7fffffff,-1));
 Planet_UI_Row_YY row;for(auto& v:row.Empty)v=nullptr;for(auto& v:row.Buttons)v=nullptr;row.Name=nullptr;row.Pair[0]=row.Pair[1]=nullptr;row.OtherFlag=0;
 constexpr std::int32_t ids[]={0x1f2,0x1f3,0x1f4,0x1f6,0x1f7,0x1f8,0x1f9,0x1fa,0x1fb,0x1fc,0x1fd,0x1fe,0x1ff,0x200,0x201,0x202,0x203,0x205,0x206,0x208,0x209,0x20a,0x20b,0x20c};void* templates[24];for(std::size_t i=0;i<24;++i)templates[i]=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(ids[i]));
 auto* ui=static_cast<Planet_UI_YY*>(self);if(ui->Rows.ActiveCount){Destroy_UI_Records_VU(self);foundation::free_dynamic_vector_storage(&ui->Rows);ui->Selected=0;}
 for(std::int32_t i=0;i<list->ActiveCount;++i){row.Object=list->Vector[i];auto index=reinterpret_cast<void*>(static_cast<std::intptr_t>(i));auto clone=[&](std::size_t t){return Clone_Component_YP(templates[t],1,index,nullptr);};
  for(std::uintptr_t j=0;j<3;++j){row.Empty[j]=nullptr;void* widget=Create_Component_YP(static_cast<Component_YY*>(templates[0])->Source);row.Buttons[j]=widget;
   // Signatures from call sites 1403d3a5e/a6a/aa6: rcx widget,
   // edx zero / dl one / xmm1 zero with r8d zero; r8 vtable is scratch.
   Slot_YY<void>(widget,1,std::uint32_t{0});Slot_YY<void>(widget,15,std::uint8_t{1});Set_Pointer_Slot_RX(widget,index,0);Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(j),1);static_cast<Component_YY*>(widget)->Flags=static_cast<Component_YY*>(templates[0])->Flags;Slot_YY<void>(widget,30,0.0f,std::uint32_t{0});
  }
  row.Name=clone(1);game_stl::WString original;Copy_Wide_YY(&original,&row.Object->Type->Name);wchar_t buffer[140];auto* source=original.c_str();std::size_t n=0;do{buffer[n]=source[n];}while(source[n++]);foundation::Uppercase_Wide(buffer);game_stl::WString upper;upper.Buffer[0]=0;upper.Size=0;upper.Capacity=7;n=0;while(buffer[n])++n;Assign_Wide_Text_TC(&upper,buffer,n);
  // Signature from call site 1403d3bed: rcx widget, rdx string, r8b one, r9d zero.
  Slot_YY<void>(row.Name,41,&upper,std::uint8_t{1},std::uint32_t{0});
  row.Icon=clone(2);row.Other=clone(3);row.Extra=clone(4);for(auto& v:row.Five)v=clone(5);row.Status=clone(6);row.FieldE0=clone(7);for(auto& v:row.Nine)v=clone(8);row.FieldE8=clone(9);row.FieldF0=clone(10);row.FieldF8=clone(11);for(auto& v:row.Three)v=clone(10);for(std::size_t j=0;j<6;++j)row.Fields118[j]=clone(12+j);row.Field158=clone(19);row.Text=clone(20);
  game_stl::String text;Copy_String_Construct(&text,&row.Object->Type->Text);
  // Signatures from call sites 1403d3e5a/ed6: rcx widget, rdx text, r8d zero.
  Slot_YY<void>(row.Text,20,text.c_str(),std::uint32_t{0});game_stl::Tidy(&text);row.Description=clone(21);Slot_YY<void>(row.Description,20,row.Object->Type->Description.c_str(),std::uint32_t{0});for(auto& v:row.Pair)v=clone(18);
  // Only FoC supplies g_corruption_text and g_corruption_icon.
  row.Field170=templates[22]?clone(22):nullptr;
  row.Field178=templates[23]?clone(23):nullptr;
  row.Flag=0;
  if(ui->Rows.ActiveCount>=ui->Rows.VectorMax){auto cap=ui->Rows.VectorMax;auto grow=cap/10;if(grow<10)grow=10;Resize_State_Vector_NO(&ui->Rows,static_cast<std::uint32_t>(cap+grow),0,1);}std::memcpy(ui->Rows.Vector+ui->Rows.ActiveCount,&row,sizeof(row));++ui->Rows.ActiveCount;game_stl::Tidy(&upper);game_stl::Tidy(&original);
 }Position_Campaign_Icons_TE(self);
}
REIMPL_REPLACE(0x1403d3790,leaf::Create_Planet_Rows_YY);
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
namespace {
struct Wrap_UI_YY {char Pad[0x1008];float Width;};
static_assert(offsetof(Wrap_UI_YY,Width)==0x1008);
struct Wrap_Metrics_YY {char Pad[8];std::uint64_t Count;};
static_assert(offsetof(Wrap_Metrics_YY,Count)==8);
void Empty_Wide_YY(game_stl::WString* s){s->Buffer[0]=0;s->Size=0;s->Capacity=7;}
void Push_Wide_YY(game_stl::Vector<game_stl::WString>* v,const game_stl::WString* value){if(v->Last==v->End)leaf::Insert_Wide_String_TC(v,v->Last,value);else{Copy_Wide_YY(v->Last,value);++v->Last;}}
}
namespace leaf {
void* Create_Wrapped_Text_YY(void* self,void* widget,void* text,void* output,const float* color,std::uint8_t trailing,std::int32_t x,std::int32_t tag,std::uint8_t adjust,std::uint32_t width){
 game_stl::WString original;Copy_Wide_YY(&original,static_cast<game_stl::WString*>(text));game_stl::Vector<game_stl::WString> lines{};void* last=nullptr;
 if(adjust){void* control=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x1e5));float* position=static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(control));x-=static_cast<std::int32_t>(*position);}
 float* size=Widget_Size_YY(widget);if(static_cast<std::int32_t>(width)<1)width=static_cast<std::uint32_t>(static_cast<std::int32_t>(*size));
 if(localization::Current_As<std::int32_t>()==5)width=static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<float>(static_cast<std::int32_t>(width))**engine::config::Game_Constants_Field<float,0x2b8>()));
 std::uint64_t wrapWidth=width;if(static_cast<Wrap_UI_YY*>(self)->Width==800.0f)wrapWidth=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<float>(wrapWidth)*0.95f));
 if(original.Size){if(original.Size<static_cast<std::uint32_t>(wrapWidth))Push_Wide_YY(&lines,&original);
  else if(static_cast<std::uint32_t>(original.Size)<=0x400){auto length=static_cast<std::int32_t>(original.Size);auto* source=engine::ui::Wrapped_Text_Scratch();if(length>0)std::memmove(source,original.c_str(),static_cast<std::size_t>(length)*2);wchar_t buffer[1036];std::int64_t at=0;
   while(at<length){std::int64_t position=0,lastSpace=-1,sourceSpace=-1;bool finished=false;
    for(;;){if(at==length){finished=true;break;}buffer[position]=source[at];buffer[position+1]=0;game_stl::WString probe;Empty_Wide_YY(&probe);std::uint64_t n=0;while(buffer[n])++n;Assign_Wide_Text_TC(&probe,buffer,n);
     if(static_cast<std::uint32_t>(probe.Size)<static_cast<std::uint32_t>(wrapWidth)){if(buffer[position]==L' '){lastSpace=position;sourceSpace=at;}++position;++at;
      if(at==length){game_stl::WString line;Empty_Wide_YY(&line);n=0;while(buffer[n])++n;Assign_Wide_Text_TC(&line,buffer,n);Push_Wide_YY(&lines,&line);game_stl::Tidy(&line);game_stl::Tidy(&probe);finished=true;break;}
      game_stl::Tidy(&probe);continue;
     }
     if(lastSpace>-1)buffer[lastSpace]=0;else buffer[position]=0;game_stl::WString line;Empty_Wide_YY(&line);n=0;while(buffer[n])++n;Assign_Wide_Text_TC(&line,buffer,n);Push_Wide_YY(&lines,&line);if(lastSpace>-1)at=sourceSpace+1;game_stl::Tidy(&line);game_stl::Tidy(&probe);break;
    }if(finished)break;
   }
  }
 }
 auto* destination=static_cast<DynamicVectorClass<void*>*>(output);
 for(std::uint32_t i=0;i<lines.size();++i){if(!lines.First[i].Size)continue;last=Clone_Component_YP(widget,0,reinterpret_cast<void*>(std::uintptr_t{1}),reinterpret_cast<void*>(static_cast<std::intptr_t>(x)));
  // Signatures from call sites 1402df3f3/403: rcx widget, rdx string,
  // r8b one, r9d zero; then rcx widget, dl one, r8 vtable scratch.
  Slot_YY<void>(last,41,lines.First+i,std::uint8_t{1},std::uint32_t{0});auto* metrics=Slot_YY<Wrap_Metrics_YY*>(last,78,std::uint8_t{1});
  if(!metrics->Count){Destroy_Text_Button_VM(last);game_stl::Game_Delete(last,0x7e8);}
  else {if(color){
    // Signature from call site 1402dfa13: rcx widget, edx red,
    // r8d zero-extended green byte, r9d blue, stack alpha byte and one.
    auto red=static_cast<std::int32_t>(color[0]*255.0f);auto green=static_cast<std::uint32_t>(static_cast<std::uint8_t>(static_cast<std::int32_t>(color[1]*255.0f)));auto blue=static_cast<std::int32_t>(color[2]*255.0f);auto alpha=static_cast<std::uint8_t>(static_cast<std::int32_t>(color[3]*255.0f));Slot_YY<void>(last,37,red,green,blue,alpha,std::uint8_t{1});
   }if(i==lines.size()-1)Set_Pointer_Slot_RX(last,reinterpret_cast<void*>(static_cast<std::intptr_t>(tag)),2);
   if(destination->ActiveCount>=destination->VectorMax){auto capacity=destination->VectorMax;auto growth=capacity/10;if(growth<10)growth=10;Resize_Pointer_Vector_BV(destination,static_cast<std::uint32_t>(capacity+growth),0,1);}destination->Vector[destination->ActiveCount]=last;++destination->ActiveCount;
  }
 }
 if(lines.size() && last && !trailing)Set_Pointer_Slot_RX(last,nullptr,0);
 for(auto* line=lines.First;line!=lines.Last;++line)game_stl::Tidy(line);if(lines.First)game_stl::Free_Storage(&lines);game_stl::Tidy(&original);return last;
}
REIMPL_REPLACE(0x1402df0c0,leaf::Create_Wrapped_Text_YY);
}
