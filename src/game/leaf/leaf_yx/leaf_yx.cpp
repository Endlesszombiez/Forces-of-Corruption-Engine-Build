#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_an/leaf_api_an.hpp"
#include "game/modes/mode_vectors.hpp"
#include <vector>
#include "game/foundation/wide_copy.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/lua/script/global_values.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ui/hero_models.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ai/perception_lifetime.hpp"
#include "game/config/production.hpp"
#include "game/lua/script/named_pool.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/render/terrain_renderer_updates.hpp"
#include "game/render/terrain_geometry_api.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/core/debug.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cmath>

namespace {
// Original names unknown. Layouts follow the fields in the listed routines.
struct Weather_YX { std::uint64_t Unknown; std::uint32_t Choice; };
static_assert(offsetof(Weather_YX, Choice)==8);
struct Curve_YX { std::uint8_t Unknown[0x5e8]; std::uint8_t Records[0x297]; std::uint8_t Refresh; };
static_assert(offsetof(Curve_YX, Records)==0x5e8);
static_assert(offsetof(Curve_YX, Refresh)==0x87f);
struct Particle_YX { std::uint8_t Unknown[0x118]; Curve_YX* Type; std::uint8_t Unknown120[0x148]; std::uint8_t Refresh; };
static_assert(offsetof(Particle_YX,Type)==0x118);
static_assert(offsetof(Particle_YX,Refresh)==0x268);
struct Terrain_YX { void* Vtable; void* Terrain; std::uint32_t Width; std::uint8_t Unknown14[12]; void** Tiles; std::uint8_t Unknown28[0xf0]; void* Heights; };
static_assert(offsetof(Terrain_YX,Terrain)==8);
static_assert(offsetof(Terrain_YX,Width)==0x10);
static_assert(offsetof(Terrain_YX,Tiles)==0x20);
static_assert(offsetof(Terrain_YX,Heights)==0x118);
struct Script_YX { std::uint8_t Unknown[0x123]; std::uint8_t In_Use; std::uint8_t Pooled; };
static_assert(offsetof(Script_YX,In_Use)==0x123);
static_assert(offsetof(Script_YX,Pooled)==0x124);
struct Script_Node_YX { Script_Node_YX* Next; void* Prev; Script_YX* Script; };
static_assert(offsetof(Script_Node_YX,Next)==0);
static_assert(offsetof(Script_Node_YX,Script)==0x10);
struct Pool_Node_YX { Pool_Node_YX* Next; void* Prev; game_stl::String Name; Script_Node_YX* Scripts; };
static_assert(offsetof(Pool_Node_YX,Next)==0);
static_assert(offsetof(Pool_Node_YX,Name)==0x10);
static_assert(offsetof(Pool_Node_YX,Scripts)==0x30);
struct Value_Node_YX { Value_Node_YX* Next; void* Prev; game_stl::String Name; void* Value; };
static_assert(offsetof(Value_Node_YX,Next)==0);
static_assert(offsetof(Value_Node_YX,Name)==0x10);
static_assert(offsetof(Value_Node_YX,Value)==0x30);

struct Bounds_YX { float Center[3]; float Extents[3]; };
static_assert(sizeof(Bounds_YX)==0x18);
// Signature from call sites 0x140371c5f and 0x140372e57: rcx receiver,
// eax result; other volatile registers have no defined argument values.
std::int32_t Current_Mode_YX() {
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(!mode) return *engine::modes::Manager_Field<std::int32_t,0x1c>();
 return (*static_cast<std::int32_t(***)(void*)>(mode))[28](mode);
}
// Signature from call sites 0x140371c8d / 0x140372e8b: rcx receiver, rdx
// output bounds. The stack reserves 0x20 bytes before saved XMM registers.
void Model_Bounds_YX(void* model, Bounds_YX* bounds) {
 (*static_cast<void(***)(void*,Bounds_YX*)>(model))[11](model,bounds);
}

}
namespace leaf {
void Set_Weather_Choice_YX(void* self,std::uint32_t choice,std::uint8_t update) {
 static_cast<Weather_YX*>(self)->Choice=choice;
 if(update==1 && choice!=7) Start_Weather_Audio_YO(static_cast<void*>(&audio::Weather_Audio()),0,0.0f,choice);
}
REIMPL_REPLACE(0x140364f00,leaf::Set_Weather_Choice_YX);
std::uintptr_t Append_Particle_Flag_YX(void* self,std::uint8_t flag,float time) {
 auto* p=static_cast<Particle_YX*>(self);
 auto result=reimpl::original<std::uint64_t(*)(void*,std::uint8_t,float)>(0x14016f500)(p->Type->Records,flag,time);
 if(p->Refresh || p->Type->Refresh) return Refresh_Particles_YI(self,1);
 return result;
}
REIMPL_REPLACE(0x140162660,leaf::Append_Particle_Flag_YX);
// alD3dTerrainRender slot 6. Both recovered tail targets are void.
void Rebuild_Terrain_Cell_YX(void* self,std::int32_t x,std::int32_t y,std::uint8_t geometry,std::uint8_t layers,std::uint8_t colors) {
 engine::graphics::Update_Terrain_Renderer_Patch(self,x,y,geometry,layers,colors);
}
REIMPL_REPLACE(0x14018fb60,leaf::Rebuild_Terrain_Cell_YX);
void Free_Script_Pool_YX() {
 if(!engine::lua::Peek_Named_Script_Pool())return;
 auto* head=*engine::lua::Named_Script_Pool_Field<Pool_Node_YX*,8>();
 for(auto* pool=head->Next; pool!=head; pool=pool->Next) {
  for(auto* node=pool->Scripts->Next;node!=pool->Scripts;node=node->Next) {
   auto* script=node->Script;
   if(script->In_Use) {
    // RIP target 0x140244d15 + 0x61119b, checked against original string bytes.
    Debug_Printf("LuaScript::Free_Script_Pool -- Script: %s:%8.8X is still in use.\012",pool->Name.c_str(),script);
    script->Pooled=0;
   } else { script->Pooled=0; Shutdown_Script_YQ(script); }
  }
  head=*engine::lua::Named_Script_Pool_Field<Pool_Node_YX*,8>();
 }
 engine::lua::Clear_Script_Pool_Table(engine::lua::Named_Script_Pool_Field<void>());
}
REIMPL_REPLACE(0x140244cc0,leaf::Free_Script_Pool_YX);
std::uint32_t Save_Global_Values_YX(void* writer) {return engine::lua::Save_Global_Values(writer);}
REIMPL_REPLACE(0x1402566e0,leaf::Save_Global_Values_YX);


}

#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_yu/leaf_api_yu.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/io/dynamic_vector.hpp"
namespace {
struct Map_Value_YX { Map_Value_YX* Next; void* Prev; std::int32_t Key; std::uint32_t Padding; void* Value; };
static_assert(offsetof(Map_Value_YX,Next)==0);
static_assert(offsetof(Map_Value_YX,Key)==0x10);
static_assert(offsetof(Map_Value_YX,Value)==0x18);
struct Value_Map_YX { std::uint8_t Unknown[0x10]; Map_Value_YX* Head; std::uint8_t Unknown18[0x30]; std::uint64_t Identity; std::uint32_t Count; };
static_assert(offsetof(Value_Map_YX,Head)==0x10);
static_assert(offsetof(Value_Map_YX,Identity)==0x48);
static_assert(offsetof(Value_Map_YX,Count)==0x50);
struct Status_YX { std::uint8_t Unknown[0x30]; std::uint8_t Identity[0x10]; std::uint8_t Flag40; std::uint8_t Flag41; std::uint8_t Unknown42[6]; void* First; void* Second; std::uint32_t State; };
static_assert(offsetof(Status_YX,Identity)==0x30);
static_assert(offsetof(Status_YX,Flag40)==0x40);
static_assert(offsetof(Status_YX,Flag41)==0x41);
static_assert(offsetof(Status_YX,First)==0x48);
static_assert(offsetof(Status_YX,Second)==0x50);
static_assert(offsetof(Status_YX,State)==0x58);
struct Camera_YX { std::uint8_t Unknown[0x30]; float Width; float Height; std::uint8_t Rest[0x2d8]; };
static_assert(offsetof(Camera_YX,Width)==0x30);
static_assert(offsetof(Camera_YX,Height)==0x34);
static_assert(sizeof(Camera_YX)==0x310);
struct Render_Node_YX { void* Unknown; Render_Node_YX* Next; void* Unknown10; void* Value; };
static_assert(offsetof(Render_Node_YX,Next)==8);
static_assert(offsetof(Render_Node_YX,Value)==0x18);
struct Render_List_YX { std::uint8_t Unknown[0x1c8]; Render_Node_YX* Head; std::uint8_t Unknown1d0[0x18]; std::uint32_t Count; std::uint32_t Unknown1ec; std::int32_t Cursor; std::uint32_t Unknown1f4; Render_Node_YX* Current; };
static_assert(offsetof(Render_List_YX,Head)==0x1c8);
static_assert(offsetof(Render_List_YX,Count)==0x1e8);
static_assert(offsetof(Render_List_YX,Cursor)==0x1f0);
static_assert(offsetof(Render_List_YX,Current)==0x1f8);
struct Render_Owner_YX { void* Vtable; Render_List_YX* List; };
static_assert(offsetof(Render_Owner_YX,List)==8);
struct Ribbon_YX { std::uint8_t Unknown[0x140]; std::uint8_t Enabled; };
static_assert(offsetof(Ribbon_YX,Enabled)==0x140);
struct Type_Links_YX { std::uint8_t Unknown[0xa60]; Type_Links_YX* Parent; std::uint8_t UnknownA68[8]; Type_Links_YX* Exclusion; };
static_assert(offsetof(Type_Links_YX,Parent)==0xa60);
static_assert(offsetof(Type_Links_YX,Exclusion)==0xa70);
struct Icon_Owner_YX { std::uint8_t Unknown[0x1130]; DynamicVectorClass<void*> First; DynamicVectorClass<void*> Second; };
static_assert(offsetof(Icon_Owner_YX,First)==0x1130);
static_assert(offsetof(Icon_Owner_YX,Second)==0x1148);
}
namespace leaf {
std::uint32_t Save_Value_Map_YX(void* self,void* writer) {
 auto* s=static_cast<Value_Map_YX*>(self); auto* w=static_cast<ChunkWriterClass*>(writer);
 w->Begin_Chunk(0);
 std::uint8_t result=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(0));
 result &= static_cast<std::uint8_t>(w->Write(&s->Identity,8,nullptr));
 result &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
 result &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(2));
 result &= static_cast<std::uint8_t>(w->Write(&s->Count,4,nullptr));
 result &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
 w->End_Chunk(); w->Begin_Chunk(1);
 for(auto* node=s->Head->Next;node!=s->Head;node=node->Next) {
  w->Begin_Chunk(2); w->Begin_Chunk(4);
  result &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(1));
  result &= static_cast<std::uint8_t>(w->Write(&node->Key,4,nullptr));
  result &= static_cast<std::uint8_t>(w->End_Micro_Chunk()); w->End_Chunk();
  result &= static_cast<std::uint8_t>(w->Begin_Chunk(3));
  result &= static_cast<std::uint8_t>(Save_Script_Value_YQ(writer,node->Value,nullptr));
  result &= static_cast<std::uint8_t>(w->End_Chunk()); w->End_Chunk();
 }
 w->End_Chunk(); return result;
}
REIMPL_REPLACE(0x1405f4a70,leaf::Save_Value_Map_YX);
std::uint8_t Save_Blocking_Status_YX(void* self,void* script,void* writer) {
 auto* s=static_cast<Status_YX*>(self); auto* w=static_cast<ChunkWriterClass*>(writer);
 std::uint8_t result=static_cast<std::uint8_t>(w->Begin_Chunk(0));
 result &= Write_Chunk_With_Callback(self,script,writer);
 result &= static_cast<std::uint8_t>(w->End_Chunk());
 result &= static_cast<std::uint8_t>(w->Begin_Chunk(1));
 result &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(2));
 result &= static_cast<std::uint8_t>(w->Write(&s->Flag41,1,nullptr));
 result &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
 result &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(3));
 result &= static_cast<std::uint8_t>(w->Write(&s->Flag40,1,nullptr));
 result &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
 void* identity=self ? s->Identity : nullptr;
 result &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(6));
 result &= static_cast<std::uint8_t>(w->Write(&identity,8,nullptr));
 result &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
 foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
 result &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(7));
 result &= static_cast<std::uint8_t>(w->Write(&s->State,4,nullptr));
 result &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
 result &= static_cast<std::uint8_t>(w->End_Chunk());
 result &= static_cast<std::uint8_t>(w->Begin_Chunk(4));
 result &= static_cast<std::uint8_t>(Save_Script_Value_YQ(writer,s->First,script));
 result &= static_cast<std::uint8_t>(w->End_Chunk());
 result &= static_cast<std::uint8_t>(w->Begin_Chunk(5));
 result &= static_cast<std::uint8_t>(Save_Script_Value_YQ(writer,s->Second,script));
 result &= static_cast<std::uint8_t>(w->End_Chunk()); return result;
}
REIMPL_REPLACE(0x1406af9b0,leaf::Save_Blocking_Status_YX);
void Render_Expanded_Ribbons_YX(void* self,void** camera,void* context) {
 (void)context; auto* owner=static_cast<Render_Owner_YX*>(self);
 auto* view=static_cast<Camera_YX*>(*camera); Camera_YX saved;
 Construct_Float_Defaults_KJ(&saved); Copy_View_State_QI(&saved,view);
 // Checked RIP constants 0x140800908, both additions use the same 0.3f.
 view->Width+=0.3f; view->Height+=0.3f;
 Dispatch_Box_Layout_By_Mode(view); Update_Camera_Frusta_QP(view); Apply_Camera_Range_TD(view);
 const auto count=owner->List->Count;
 for(std::uint32_t i=0;i<count;++i) {
  auto* list=owner->List;
  if(i==static_cast<std::uint32_t>(list->Cursor)+1) { ++list->Cursor; list->Current=list->Current->Next; }
  else if(i!=static_cast<std::uint32_t>(list->Cursor)) {
   list->Current=list->Head; list->Cursor=0;
   for(std::int32_t j=0;j<static_cast<std::int32_t>(i);++j) { list->Current=list->Current->Next; ++list->Cursor; }
  }
  struct Ribbon_Entry_YX { Ribbon_YX Object; };
  auto* ribbon=list->Current->Value ? reinterpret_cast<Ribbon_YX*>(static_cast<std::uint8_t*>(list->Current->Value)-0x10) : nullptr;
  if(ribbon->Enabled) Draw_Ribbon_YU(ribbon);
 }
 Apply_Camera_Range_TD(&saved); Copy_View_State_QI(view,&saved);
 reimpl::original<void(*)(void*)>(0x140140500)(&saved);
}
REIMPL_REPLACE(0x140191fe0,leaf::Render_Expanded_Ribbons_YX);
void* Find_Or_Create_Type_Icon_YX(void* self,void* type,std::uint8_t second,std::uint8_t front) {
 auto* owner=static_cast<Icon_Owner_YX*>(self); auto* key=static_cast<Type_Links_YX*>(type);
 auto* v=second ? &owner->Second : &owner->First;
 for(std::int32_t i=0;i<v->ActiveCount;++i) {
  void* icon=v->Vector[i];
  void* root=reinterpret_cast<void*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(icon),0));
  bool match=root==type;
  if(!match) for(auto* p=key->Parent;p;p=p->Parent) if(root==p) { Set_Pointer_Slot_RX(icon,type,0); Set_Pointer_Slot_RX(icon,nullptr,2); match=true; break; }
  if(match) { Set_Pointer_Slot_RX(icon,nullptr,1); return icon; }
  for(auto* p=key->Exclusion;p;p=p->Exclusion) if(root==p) return nullptr;
 }
 auto* definition=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x232));
 auto* icon=Clone_Component_YP(definition,0,type,nullptr);
 Set_Pointer_Slot_RX(icon,nullptr,2); Set_Pointer_Slot_RX(icon,reinterpret_cast<void*>(~std::uintptr_t{0}),3);
 const int capacity=v->VectorMax;
 if(v->ActiveCount>=capacity) Resize_Pointer_Vector_BV(v,static_cast<std::uint32_t>(capacity+(capacity/10<10?10:capacity/10)),0,1);
 if(front) { if(v->ActiveCount>0) Move_Qword_Range_JK(v,1,0,static_cast<std::uint32_t>(v->ActiveCount)); v->Vector[0]=icon; }
 else v->Vector[v->ActiveCount]=icon;
 ++v->ActiveCount; return icon;
}
REIMPL_REPLACE(0x1402deba0,leaf::Find_Or_Create_Type_Icon_YX);
}
#include "game/leaf/leaf_po/leaf_api_po.hpp"
namespace {
struct UI_Models_YX { std::uint8_t Unknown[0xfb8]; void* Scene; std::uint8_t UnknownFC0[8]; void* Hero_Scene; std::uint8_t UnknownFD0[0x1798]; DynamicVectorClass<void*> Heroes; DynamicVectorClass<void*> Leaders; std::uint8_t Ready; std::uint8_t Unknown2799[15]; DynamicVectorClass<void*> Corruption; };
static_assert(offsetof(UI_Models_YX,Scene)==0xfb8);
static_assert(offsetof(UI_Models_YX,Hero_Scene)==0xfc8);
static_assert(offsetof(UI_Models_YX,Heroes)==0x2768);
static_assert(offsetof(UI_Models_YX,Leaders)==0x2780);
static_assert(offsetof(UI_Models_YX,Ready)==0x2798);
static_assert(offsetof(UI_Models_YX,Corruption)==0x27a8);
// Signatures from call sites: reference slots 0/1 take rcx only
// (0x1402fa8d4, 0x1402faaa2, 0x1402e03ba, 0x1402e0465);
// slot 4 takes rcx, edx=0 and returns rax (0x1402fa908, 0x1402e047c);
// scene slot 5 takes rcx and rdx object (0x1402fa925, 0x1402e048f).
void Add_Reference_YX(void* object) { (*static_cast<void(***)(void*)>(object))[0](object); }
void Release_Reference_YX(void* object) { (*static_cast<void(***)(void*)>(object))[1](object); }
void* Create_Model_YX(void* object) { return (*static_cast<void*(***)(void*,std::uint32_t)>(object))[4](object,0); }
void Add_To_Scene_YX(void* scene,void* object) { (*static_cast<void(***)(void*,void*)>(scene))[5](scene,object); }
void** Append_Reference_Slot_YX(DynamicVectorClass<void*>* v) {
 const auto capacity=v->VectorMax;
 if(v->ActiveCount>=capacity) leaf::Resize_Texture_References_PO(v,capacity+(capacity/10<10?10:capacity/10),0,1);
 return &v->Vector[v->ActiveCount++];
}
void Assign_Reference_YX(void** slot,void* value) {
 if(*slot!=value) { if(*slot) Release_Reference_YX(*slot); *slot=value; if(value) Add_Reference_YX(value); }
}
}
namespace leaf {
void Create_Hero_Icons_YX(void* self) {
 engine::ui::Initialize_Hero_Models(self);
}
REIMPL_REPLACE(0x1402fa890,leaf::Create_Hero_Icons_YX);
void Create_Corruption_Icon_YX(void* self) {
 auto* s=static_cast<UI_Models_YX*>(self);
 if(s->Corruption.ActiveCount==0) {
  void* model=Load_Model_Animations_YP("data/art/models/p_icon_corrupt.alo",nullptr);
  if(model) Add_Reference_YX(model);
  Set_Flag_Pair(model,1);
  Assign_Reference_YX(Append_Reference_Slot_YX(&s->Corruption),model);
  Add_To_Scene_YX(s->Scene,model); if(model) Release_Reference_YX(model);
 }
 void* icon=Create_Model_YX(s->Corruption.Vector[0]); Add_To_Scene_YX(s->Scene,icon); Set_Flag_Pair(icon,1);
 if(icon) Add_Reference_YX(icon);
 Assign_Reference_YX(Append_Reference_Slot_YX(&s->Corruption),icon);
 if(icon) Release_Reference_YX(icon);
}
REIMPL_REPLACE(0x1402e0370,leaf::Create_Corruption_Icon_YX);
}
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <cstring>
namespace {
struct Summary_Mode_YX { std::uint8_t Unknown[12]; std::int32_t State; };
static_assert(offsetof(Summary_Mode_YX,State)==12);
void Summary_Name_YX(game_stl::String* text,std::uintptr_t address,std::uint64_t size,bool direct) {
 if(direct) { text->Pointer=static_cast<char*>(game_stl::Game_New(0x20)); text->Size=size; text->Capacity=0x1f; std::memcpy(text->Pointer,reimpl::at<const char>(address),size); text->Pointer[size]=0; }
 else { text->Pointer=nullptr; text->Size=0; text->Capacity=15; leaf::Assign_String_TA(text,reimpl::at<const char>(address),size); }
}
}
namespace leaf {
void Show_Production_Summary_YX(void* mode) {
 if(*reimpl::at<std::uint8_t>(0x140a62590)==1 || !mode) return;
 // Signature from call site 0x140117ca9: rcx receiver, eax tested.
 if((*static_cast<std::int32_t(***)(void*)>(mode))[28](mode)!=0) return;
 void* gui=engine::ui::Primary_GUI_Field<void,0>(); auto* id=reimpl::at<std::uint32_t>(0x140a12230); game_stl::String text;
 Summary_Name_YX(&text,0x140818598,0x1d,true);
 *id=Create_Named_Dialog_UZ(gui,&text,reimpl::at<void>(0x140118410),0,1,1.0f,1); game_stl::Tidy(&text);
 Summary_Name_YX(&text,0x1407ffb28,0x17,true);
 Set_Gadget_Visible_NY(gui,static_cast<std::int32_t>(*id),reinterpret_cast<const std::string*>(&text),0); game_stl::Tidy(&text);
 *reimpl::at<std::uint32_t>(0x140a62360)=0; *reimpl::at<std::uint32_t>(0x140a62598)=0;
 Update_Galactic_Summary_YU(mode); *reimpl::at<std::uint8_t>(0x140a62590)=1;
 // Constants are the checked RIP targets of each inlined string construction.
 const std::uintptr_t names[]={0x1408056e0,0x1408056f8,0x140805710,0x140805728,0x140805728,0x1408182e0,0x1408182f8,0x140818310,0x1408182e0};
 const std::uint64_t sizes[]={0x13,0x14,0x13,0x18,0x18,0x14,0x10,0x11,0x14};
 for(int i=0;i<9;++i) {
  Summary_Name_YX(&text,names[i],sizes[i],i<6);
  if(i==4 || i==8) Dispatch_Gadget_Flag21_BS(gui,static_cast<std::int32_t>(*id),reinterpret_cast<const std::string*>(&text),1);
  else engine::ui::Set_Named_Listbox_Visible_Count(gui,static_cast<std::int32_t>(*id),reinterpret_cast<const std::string*>(&text),i<4?1:2);
  game_stl::Tidy(&text);
 }
 auto* current=*engine::modes::Manager_Field<Summary_Mode_YX*,0x38>();
 if(current->State==0) {
  if(!*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()) { *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()=1; *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>()=0; }
  *engine::ui::Panel_Phase_Field<std::uint32_t>()=3;
 }
}
REIMPL_REPLACE(0x140117c80,leaf::Show_Production_Summary_YX);
}
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/collision/collision_common.hpp"
namespace {
struct Mode_Fields_YX { std::uint8_t Unknown[0x18]; void* Registry; std::uint8_t Unknown20[0x318]; void* Terrain; };
static_assert(offsetof(Mode_Fields_YX,Registry)==0x18);
static_assert(offsetof(Mode_Fields_YX,Terrain)==0x338);
struct Collision_Command_YX { std::uint8_t Unknown[0x38]; std::uint32_t Key; std::uint8_t Unknown3c[0x34]; std::uint32_t Deadline; std::uint32_t Unknown74; std::int32_t State; std::uint32_t Object_Id; std::uint32_t Retry; };
static_assert(offsetof(Collision_Command_YX,Key)==0x38);
static_assert(offsetof(Collision_Command_YX,Deadline)==0x70);
static_assert(offsetof(Collision_Command_YX,State)==0x78);
static_assert(offsetof(Collision_Command_YX,Object_Id)==0x7c);
static_assert(offsetof(Collision_Command_YX,Retry)==0x80);
// Signature from call sites 0x140687610 and 0x140687689: rcx object,
// edx=1, r8 is the vtable scratch; rax supplies the queried interface.
void* Movement_Interface_YX(void* object) { return (*static_cast<void*(***)(void*,std::uint32_t)>(object))[2](object,1); }
struct Moving_Object_YX { std::uint8_t Unknown[0x28]; void* Object; };
static_assert(offsetof(Moving_Object_YX,Object)==0x28);
struct Path_Record_YX { float Position[3]; std::uint8_t Unknown[0x28]; };
static_assert(sizeof(Path_Record_YX)==0x34);
struct Path_YX { std::uint8_t Unknown[0x18]; game_stl::Vector<Path_Record_YX> Records; std::uint8_t Unknown30[0x30]; std::uint32_t Segment; };
static_assert(offsetof(Path_YX,Records)==0x18);
static_assert(offsetof(Path_YX,Segment)==0x60);
struct Object_Fields_YX { std::uint8_t Unknown[0x50]; std::uint32_t Id; std::uint8_t Unknown54[0x244]; void* Type; };
static_assert(offsetof(Object_Fields_YX,Id)==0x50);
static_assert(offsetof(Object_Fields_YX,Type)==0x298);
struct Sweep_YX { float Half_Width; float Half_Length; float Direction[2]; float Start[2]; float End[2]; float First_Frame; float Last_Frame; std::uint32_t Object_Id; std::uint32_t Mask; std::uint64_t Unknown30; std::uint32_t Layer; std::uint32_t Unknown3c; std::uint64_t Unknown40; };
static_assert(offsetof(Sweep_YX,Half_Width)==0);
static_assert(offsetof(Sweep_YX,Half_Length)==4);
static_assert(offsetof(Sweep_YX,Direction)==8);
static_assert(offsetof(Sweep_YX,Start)==0x10);
static_assert(offsetof(Sweep_YX,End)==0x18);
static_assert(offsetof(Sweep_YX,First_Frame)==0x20);
static_assert(offsetof(Sweep_YX,Last_Frame)==0x24);
static_assert(offsetof(Sweep_YX,Object_Id)==0x28);
static_assert(offsetof(Sweep_YX,Mask)==0x2c);
static_assert(offsetof(Sweep_YX,Layer)==0x38);
static_assert(sizeof(Sweep_YX)==0x48);
}
namespace leaf {
std::uintptr_t Update_Stopped_Collision_YX(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
 (void)pass_rdx;(void)pass_r8;(void)pass_r9;
 auto* s=static_cast<Collision_Command_YX*>(self);
 if(s->Deadline && s->Deadline<=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()) { s->Deadline=0; reimpl::original<void(*)(void*)>(0x1405c6970)(self); s->State=0; }
 for(;;) {
  if(s->State==0) { if(Find_Collision_Yield_Path_YT(self)) return 0; continue; }
  if(s->State==1) {
   if(Check_Pair_Grid_WB(self)) return 0;
   auto* mode=*engine::modes::Manager_Field<Mode_Fields_YX*,0x38>();
   void* object=collision::Find_Object_By_Id(mode->Registry,s->Object_Id);
   void* movement=object?Movement_Interface_YX(object):nullptr;
   if(!movement) { s->State=3; return 0; }
   // Signatures from call sites 0x14068769e / 0x1406876c4: rcx receiver,
   // edx key, al tested. Slot 52 at 0x1406876e6 takes rcx only, al tested.
   if(!(*static_cast<bool(***)(void*,std::uint32_t)>(movement))[46](movement,s->Key)) { s->State=4; return 0; }
   if(!(*static_cast<bool(***)(void*,std::uint32_t)>(movement))[56](movement,s->Key)) { s->State=2; return 0; }
   if(!(*static_cast<bool(***)(void*)>(movement))[52](movement)) return 0;
   // Tail at 0x140687703: rcx movement, edx key; r8/r9 volatile after
   // slot 52 and therefore don't-care. Preserve all integer positions.
   return (*static_cast<std::uintptr_t(***)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(movement))[41](movement,s->Key,0,0);
  }
  if(s->State==2 || s->State==3 || s->State==4) {
   if(s->State==4 && s->Retry<=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()) { s->State=0; s->Retry=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()+30; }
   if(s->Object_Id==0x3fffff) return 0;
   auto* mode=*engine::modes::Manager_Field<Mode_Fields_YX*,0x38>();
   void* object=collision::Find_Object_By_Id(mode->Registry,s->Object_Id);
   void* movement=object?Movement_Interface_YX(object):nullptr;
   if(!movement) return 0;
   // Tail at 0x140687630: rcx movement, edx key; r8 vtable scratch,
   // r9 volatile after the query. All integer positions are preserved.
   return (*static_cast<std::uintptr_t(***)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(movement))[48](movement,s->Key,0,0);
  }
 }
}
REIMPL_REPLACE(0x140687570,leaf::Update_Stopped_Collision_YX);
bool Check_Path_Overrun_YX(void* self,void* path,const float* position) {
 if(!path) return false;
 auto* owner=static_cast<Moving_Object_YX*>(self); auto* object=static_cast<Object_Fields_YX*>(owner->Object); auto* p=static_cast<Path_YX*>(path);
 // Checked rdata values: 2 at 0x1408007d4, 360 at 0x1408007f4,
 // pi at 0x1408007dc. Keep the original multiplication/division order.
 float budget=360.0f*2.0f/Scaled_Field_38C_By_Mode(object->Type);
 budget=collision::Collision_Type_Speed(object->Type,object)*budget/(3.1415927410125732421875f*2.0f);
 float delta[3]; /* XYZ output; this routine uses only XY. */ Get_Path_Segment_Delta(path,p->Segment,delta);
 float x=delta[0],y=delta[1]; float magnitude=std::sqrt(y*y+x*x);
 if(magnitude>0.0f) { const float inverse=1.0f/magnitude; x*=inverse;y*=inverse; }
 auto* start=static_cast<float*>(Get_Entry_Clamped(&p->Records,p->Segment));
 float projection=x*(position[0]-start[0])+y*(position[1]-start[1]);
 if(!(magnitude>projection)) projection=magnitude;
 budget-=magnitude-projection;
 for(std::uint32_t i=p->Segment+1;i<static_cast<std::uint32_t>(p->Records.Last-p->Records.First)-1;++i) {
  if(0.0f>=budget) return false;
  if(!Get_Path_Segment_Delta(path,i,delta)) return false;
  budget-=std::sqrt(delta[1]*delta[1]+delta[0]*delta[0]);
 }
 if(0.0f>=budget) return false;
 magnitude=std::sqrt(delta[1]*delta[1]+delta[0]*delta[0]); x=delta[0];y=delta[1];
 if(magnitude>0.0f) { const float inverse=1.0f/magnitude;x*=inverse;y*=inverse; }
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x140646ecf: rcx mode, rax manager.
 void* manager=(*static_cast<void*(***)(void*)>(mode))[71](mode);
 if(!manager) return false;
 Sweep_YX sweep; leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(&sweep));
 auto id=Current_Mode_YX(); auto* type=GameObject_Get_Effective_Type_OV(object);
 auto* model=Get_Type_Model_YP(type,id,nullptr);
 if(model) { struct { Bounds_YX Bounds; std::uint8_t Tail[8]; } bounds; Model_Bounds_YX(model,&bounds.Bounds);sweep.Half_Width=bounds.Bounds.Extents[1];sweep.Half_Length=bounds.Bounds.Extents[0]; }
 auto* last=static_cast<float*>(Get_Entry_Clamped(&p->Records,static_cast<std::uint32_t>(p->Records.Last-p->Records.First)-1));
 sweep.Start[0]=last[0];sweep.Start[1]=last[1];sweep.End[0]=last[0]+x*budget;sweep.End[1]=y*budget+last[1];
 sweep.Direction[0]=sweep.End[0]-sweep.Start[0];sweep.Direction[1]=sweep.End[1]-sweep.Start[1];
 magnitude=std::sqrt(sweep.Direction[0]*sweep.Direction[0]+sweep.Direction[1]*sweep.Direction[1]);
 if(magnitude!=0.0f) { sweep.Direction[0]=static_cast<float>(static_cast<double>(sweep.Direction[0])/static_cast<double>(magnitude));sweep.Direction[1]=static_cast<float>(static_cast<double>(sweep.Direction[1])/static_cast<double>(magnitude)); }
 sweep.Object_Id=object->Id;sweep.Mask=0x3fffff;
 sweep.Layer=static_cast<std::uint32_t>(static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(0))));
 sweep.First_Frame=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());sweep.Last_Frame=sweep.First_Frame+1.0f;
 return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(leaf::Find_Element_By_Key_From_Source_38_Entry(manager,&sweep)))!=0;
}
REIMPL_REPLACE(0x140646c90,leaf::Check_Path_Overrun_YX);
}
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_rr/leaf_api_rr.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
namespace {
struct Effect_Record_YX { void* Model; void* Context; float Lifetime; float Alpha; float Unknown18; std::uint32_t Style; std::uint8_t Permanent; std::uint8_t Padding[7]; };
static_assert(offsetof(Effect_Record_YX,Model)==0);
static_assert(offsetof(Effect_Record_YX,Context)==8);
static_assert(offsetof(Effect_Record_YX,Lifetime)==0x10);
static_assert(offsetof(Effect_Record_YX,Alpha)==0x14);
static_assert(offsetof(Effect_Record_YX,Unknown18)==0x18);
static_assert(offsetof(Effect_Record_YX,Style)==0x1c);
static_assert(offsetof(Effect_Record_YX,Permanent)==0x20);
static_assert(sizeof(Effect_Record_YX)==0x28);
struct Effect_Owner_YX { std::uint8_t Unknown[0x2228]; DynamicVectorClass<Effect_Record_YX> Effects; std::uint8_t Unknown2240[0x38]; void* Highlight; std::uint8_t Highlight_Added; std::uint8_t Unknown2281[3]; float Highlight_Lifetime; };
static_assert(offsetof(Effect_Owner_YX,Effects)==0x2228);
static_assert(offsetof(Effect_Owner_YX,Highlight)==0x2278);
static_assert(offsetof(Effect_Owner_YX,Highlight_Added)==0x2280);
static_assert(offsetof(Effect_Owner_YX,Highlight_Lifetime)==0x2284);
struct Matrix_YX { float Rows[3][4]; };
static_assert(sizeof(Matrix_YX)==0x30);
}
namespace leaf {
void Create_UI_Effect_YX(void* self,const float* position,float lifetime,std::uint32_t style,std::uint8_t highlight,void* context) {
 auto* s=static_cast<Effect_Owner_YX*>(self); Effect_Record_YX record;
 void* definition=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x20f));
 record.Model=Clone_Component_YP(definition,0,nullptr,nullptr);record.Context=context;
 record.Lifetime=lifetime;record.Alpha=255.0f;record.Unknown18=0.0f;record.Style=style;record.Permanent=static_cast<std::uint8_t>(lifetime==-1.0f);
 Position_Credits_Component_RR(self,position,&record.Model);
 const auto capacity=s->Effects.VectorMax;
 if(s->Effects.ActiveCount>=capacity) Resize_Record40_PC(&s->Effects,capacity+(capacity/10<10?10:capacity/10),0,1);
 // Only the flag byte is initialized in the last qword of the original record.
 std::memcpy(&s->Effects.Vector[s->Effects.ActiveCount],&record,sizeof(record)); ++s->Effects.ActiveCount;
 if(!highlight) return;
 if(s->Highlight) {
  void* mode=*engine::modes::Manager_Field<void*,0x38>();
  const float x=position[0],y=position[1];float z=position[2];
  // Signatures from 0x1402de853/876: rcx mode, eax mode id;
  // from 0x1402de8c5: rcx mode, rax scene; 0x1402de991:
  // rcx highlight, rdx pointer to the complete 0x30-byte matrix.
  if(mode && (*static_cast<std::int32_t(***)(void*)>(mode))[28](mode)!=0) {
   if((*static_cast<std::int32_t(***)(void*)>(mode))[28](mode)==1) {
    auto* current=*engine::modes::Manager_Field<Mode_Fields_YX*,0x38>(); if(current) z=Terrain_Bilinear_Height_CE(current->Terrain,position[0],position[1]);
   }
   if(!s->Highlight_Added) {
    void* scene=(*static_cast<void*(***)(void*)>(mode))[32](mode); Add_To_Scene_YX(scene,s->Highlight);
    Set_Flag_Pair(s->Highlight,0); leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(s->Highlight)),1);
    const float time=static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    Set_Model_Animation_State_RO(s->Highlight,0,0,1,0.0f,1.0f,time,0);
   }
   Matrix_YX matrix={{{1.0f,0.0f,0.0f,x},{0.0f,1.0f,0.0f,y},{0.0f,0.0f,1.0f,z}}};
   (*static_cast<void(***)(void*,const Matrix_YX*)>(s->Highlight))[5](s->Highlight,&matrix);s->Highlight_Added=1;
  }
 }
 s->Highlight_Lifetime=lifetime;
}
REIMPL_REPLACE(0x1402de700,leaf::Create_UI_Effect_YX);
}
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/statics/static_templates.hpp"
namespace {
struct Production_Entry_YX { std::uint32_t Unknown; std::int32_t Owner; std::uint8_t Unknown08[0x10]; float Priority; std::uint8_t Rest[0x9c]; };
static_assert(offsetof(Production_Entry_YX,Owner)==4);
static_assert(offsetof(Production_Entry_YX,Priority)==0x18);
static_assert(sizeof(Production_Entry_YX)==0xb8);
struct Production_Type_YX { std::uint8_t Unknown[0x13]; std::uint8_t Space; std::uint8_t Unknown14[0x10]; std::uint8_t Buildable; std::uint8_t Unknown25[4]; std::uint8_t Restricted29; std::uint8_t Restricted2A; std::uint8_t Unknown2b[0x96]; std::uint8_t Requires_Player; std::uint8_t UnknownC2[0x7ba]; std::int32_t Limit; std::uint8_t Unknown880[0x1c]; std::uint32_t Category; std::uint8_t Unknown8a0[0xc0]; std::int32_t Required; std::uint8_t Unknown964[0x5fc]; std::int32_t CountF60; std::uint8_t UnknownF64[0x1c]; std::int32_t CountF80; };
static_assert(offsetof(Production_Type_YX,Space)==0x13);
static_assert(offsetof(Production_Type_YX,Buildable)==0x24);
static_assert(offsetof(Production_Type_YX,Restricted29)==0x29);
static_assert(offsetof(Production_Type_YX,Restricted2A)==0x2a);
static_assert(offsetof(Production_Type_YX,Requires_Player)==0xc1);
static_assert(offsetof(Production_Type_YX,Limit)==0x87c);
static_assert(offsetof(Production_Type_YX,Category)==0x89c);
static_assert(offsetof(Production_Type_YX,Required)==0x960);
static_assert(offsetof(Production_Type_YX,CountF60)==0xf60);
static_assert(offsetof(Production_Type_YX,CountF80)==0xf80);
struct Production_Parent_YX { std::uint8_t Unknown[0x58]; void* Object; };
static_assert(offsetof(Production_Parent_YX,Object)==0x58);
struct Production_Player_YX { std::uint8_t Unknown[0x28]; void* Player; };
static_assert(offsetof(Production_Player_YX,Player)==0x28);
struct Production_Flags_YX { std::uint8_t Unknown[0xa8]; std::uint8_t Enabled; };
static_assert(offsetof(Production_Flags_YX,Enabled)==0xa8);
struct Production_Context_YX { std::uint8_t Unknown[0x20]; Production_Parent_YX* Parent; Production_Player_YX* Player; std::uint8_t Unknown30[0x20]; Production_Flags_YX* Flags; std::uint8_t Unknown58[0x78]; Production_Type_YX** Types; std::uint8_t UnknownD8[0xc0]; std::int32_t Mode; };
static_assert(offsetof(Production_Context_YX,Parent)==0x20);
static_assert(offsetof(Production_Context_YX,Player)==0x28);
static_assert(offsetof(Production_Context_YX,Flags)==0x50);
static_assert(offsetof(Production_Context_YX,Types)==0xd0);
static_assert(offsetof(Production_Context_YX,Mode)==0x198);
bool Type_Bit_YX(void* type,std::int32_t bit) { return leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),bit,-1); }
}
namespace leaf {
float Evaluate_Production_Priority_YX(void* self,std::int32_t index,void* context) {
 (void)self; auto* c=static_cast<Production_Context_YX*>(context);
 auto* entry=&(*engine::ai::Selection_Cache_Buffer<Production_Entry_YX*>(engine::ai::Selection_Buffer::GoalRecords))[index];
 if(entry->Owner!=-1) return 0.5f;
 auto* type=c->Types[index]; const float reject=9.999999843067494e17f; // checked 0x140800804
 if(c->Mode==0) {
  for(int kind=0;kind<2;++kind) {
   if(!Type_Bit_YX(type,kind==0?0x5f:0x60)) continue;
   void* source=c->Parent->Object; if(!source) return reject;
   // Signatures from 0x140726098/af and 149/160: rcx receiver,
   // rax object; 0x1407260c0/171: rcx object, edx=3, rax interface.
   if(!(*static_cast<void*(***)(void*)>(source))[6](source)) return reject;
   source=c->Parent->Object;
   void* object=(*static_cast<void*(***)(void*)>(source))[6](source);
   void* iface=(*static_cast<void*(***)(void*,std::uint32_t)>(object))[2](object,3);
   if(!iface) return reject;
   const int limit=type->Limit;
   if(limit>=0 && reimpl::original<std::int32_t(*)(void*,void*,std::uint64_t)>(0x1403f94f0)(iface,object,reinterpret_cast<std::uint64_t>(type))>=limit) return reject;
   int count=kind==0 ? reimpl::original<std::int32_t(*)(void*,void*)>(0x1403f8af0)(iface,object) : reimpl::original<std::int32_t(*)(void*,void*)>(0x1403f8b10)(iface,object);
   void* object_type=static_cast<Object_Fields_YX*>(object)->Type;
   int capacity=kind==0 ? statics::Field_Of_Object_Or_Own<0x230,0x92c>(static_cast<const std::uint8_t*>(object_type),static_cast<const std::uint8_t*>(object)) : statics::Field_Of_Object_Or_Own<0x234,0x928>(static_cast<const std::uint8_t*>(object_type),static_cast<const std::uint8_t*>(object));
   if(capacity<=static_cast<std::int32_t>(static_cast<std::uint32_t>(count)+*engine::ai::Selection_Cache_Value<std::uint32_t>(kind==0?engine::ai::Selection_Value::Kind0Count:engine::ai::Selection_Value::Kind1Count))) return reject;
  }
 }
 if(!c->Flags->Enabled) {
  if(engine::config::Current_Production_Configuration().AI_Uses_Pop_Cap && Field_Pair_By_Index(type,c->Mode)>*engine::ai::Selection_Cache_Value<std::int32_t>(engine::ai::Selection_Value::PopulationCapacity)) (*engine::ai::Selection_Cache_Buffer<Production_Entry_YX*>(engine::ai::Selection_Buffer::GoalRecords))[index].Priority=reject;
  return (*engine::ai::Selection_Cache_Buffer<Production_Entry_YX*>(engine::ai::Selection_Buffer::GoalRecords))[index].Priority;
 }
 if(c->Mode==0) {
  void* player=c->Player->Player;
  // A model query can synchronously load meshes, effects and animations.
  // Reject ineligible types with the same scalar and roster tests first.
  if(type->Restricted2A || type->Restricted29 ||
     (!type->Space && static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr))<1) ||
     Type_Bit_YX(type,5) || type->Category>5 || Has_Super_Category_NF(type) ||
     statics::Contains_Pointer<0x1c8,0x1d0>(player,type) || Player_Contains_Member(player,type) ||
     (type->Requires_Player && !statics::Contains_Pointer<0x1b0,0x1b8>(player,type)) ||
     Type_Bit_YX(type,0x5c) || Type_Bit_YX(type,0x5b) || type->CountF60>0 || type->CountF80>0 ||
     (!type->Buildable && type->Required==0 && !Type_Bit_YX(type,0x5f) && !Type_Bit_YX(type,0x60))) return reject;
  if(type->Space && Get_Type_Model_YP(type,2,nullptr)) return reject;
 }
 return leaf_h::Random_Unit();
}
REIMPL_REPLACE(0x140726010,leaf::Evaluate_Production_Priority_YX);
}
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include <windows.h>
namespace {
struct Selection_Row_YX { void* Object; std::uint8_t Rest[0x180]; };
static_assert(sizeof(Selection_Row_YX)==0x188);
struct Selection_Owner_YX { void* Vtable; DynamicVectorClass<void*> Icons; std::uint8_t Unknown20[0xdc0]; Selection_Row_YX* Rows; };
static_assert(offsetof(Selection_Owner_YX,Icons)==8);
static_assert(offsetof(Selection_Owner_YX,Rows)==0xde0);
struct Icon_Definition_YX { std::uint8_t Unknown[0x80]; void* Factory; };
static_assert(offsetof(Icon_Definition_YX,Factory)==0x80);
struct Owner_Player_YX { std::uint8_t Unknown[0x68]; void* Player; };
static_assert(offsetof(Owner_Player_YX,Player)==0x68);
struct Object_Owner_YX { std::uint8_t Unknown[0x58]; std::int32_t Owner; };
static_assert(offsetof(Object_Owner_YX,Owner)==0x58);
struct Visibility_Type_YX { std::uint8_t Unknown[0x13]; std::uint8_t Space; std::uint8_t Ground; std::uint8_t Hero; };
static_assert(offsetof(Visibility_Type_YX,Space)==0x13);
static_assert(offsetof(Visibility_Type_YX,Ground)==0x14);
static_assert(offsetof(Visibility_Type_YX,Hero)==0x15);
// Both collectors borrow objects. Only the temporary pointer arrays belong
// to the tooltip. Keep capacity between groups and release it on every exit.
struct Selection_Objects_YX final : DynamicVectorClass<void*> {
 Selection_Objects_YX() : DynamicVectorClass<void*>{} {
  engine::modes::Install_Vector_Table(this,engine::modes::Vector_Kind::Object_Pointers);
 }
 ~Selection_Objects_YX(){engine::modes::Delete_Object_Pointers(this,0);}
 Selection_Objects_YX(const Selection_Objects_YX&)=delete;
 Selection_Objects_YX& operator=(const Selection_Objects_YX&)=delete;
};
void* Selection_Interface_YX(void* object) {
 // Signature from call sites 0x14030f530 / 0x14030fd58: rcx object,
 // edx=3, rax interface. r8 holds no defined argument after previous calls.
 return (*static_cast<void*(***)(void*,std::uint32_t)>(object))[2](object,3);
}
void Emit_Selection_Icons_YX(Selection_Owner_YX* owner,const std::vector<void*>& selected) {
 auto* definition=static_cast<Icon_Definition_YX*>(reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x1e2)));
 for(void* object:selected) {
  void* icon=leaf::Create_Component_YP(definition->Factory);
  // Signatures from call sites 0x14030fb87/93 and 0x140310637/643:
  // rcx icon, edx=0. Slot 1 here is an icon method, not a release.
  (*static_cast<void(***)(void*,std::uint32_t)>(icon))[1](icon,0);
  (*static_cast<void(***)(void*,std::uint32_t)>(icon))[15](icon,0);
  auto& v=owner->Icons;const int capacity=v.VectorMax;
  if(v.ActiveCount>=capacity) leaf::Resize_Pointer_Vector_BV(&v,static_cast<std::uint32_t>(capacity+(capacity/10<10?10:capacity/10)),0,1);
  v.Vector[v.ActiveCount++]=icon;
  void* type=object?leaf::GameObject_Get_Effective_Type_OV(object):nullptr;
  leaf::Configure_Object_Icon_TS(reinterpret_cast<std::uintptr_t>(owner),icon,object,type,1,1,0,0);
 }
}
}
namespace leaf {
void Collect_Unknown_Selection_Icons_YX(void* self,std::int32_t index) {
 auto* owner=static_cast<Selection_Owner_YX*>(self);void* object=owner->Rows[index].Object;
 void* interface=Selection_Interface_YX(object);
 Selection_Objects_YX children,contained;
 const bool visible=Object_Is_Visible_To_Owner_BU(object,-1);
 const bool ground=Has_Ground_Visibility_QL(object,-1);
 const bool owner_flag=Object_Has_Owner_Visibility_Flag_AN(object,-1);
 const bool chain=reimpl::original<bool(*)(void*,std::int32_t)>(0x14050b370)(object,-1);
 const bool hero=Object_Has_Visibility_Bit17_AN(object,-1);
 std::vector<void*> selected;
 if(visible||ground||owner_flag||chain||hero) {
  const auto id=Current_Pointer_Field_4C(::players::Primary_Field<void>());
  auto consider=[&](void* item,bool allowed) {
   if(!item) return;void* type=GameObject_Get_Effective_Type_OV(item);if(!type) return;
   if(!Relate_Flag_Owner_Pair_Entry(item,static_cast<std::uintptr_t>(id),0) && Object_Matches_Type_Selection_CV(self,item,type,static_cast<std::uint8_t>(allowed),static_cast<std::uint8_t>(owner_flag),static_cast<std::uint8_t>(chain),static_cast<std::uint8_t>(hero))) selected.push_back(item);
  };
  for(std::int32_t kind=0;kind<3;++kind) {
   Collect_Objects_By_Tag_BU(interface,object,kind,&children);
   for(std::int32_t i=0;i<children.ActiveCount;++i) {
    Append_Contained_Objects_CF(children.Vector[i],&contained,0);
    for(std::int32_t j=0;j<contained.ActiveCount;++j) consider(contained.Vector[j],visible);
    contained.ActiveCount=0;
   }
   children.ActiveCount=0;
  }
  auto* attached=static_cast<DynamicVectorClass<void*>*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(object));
  for(std::int32_t i=0;i<attached->ActiveCount;++i) consider(attached->Vector[i],ground);
  Emit_Selection_Icons_YX(owner,selected);
 }
}
REIMPL_REPLACE(0x14030f4e0,leaf::Collect_Unknown_Selection_Icons_YX);
void Collect_Space_Selection_Icons_YX(void* self,std::int32_t index,void* player) {
 auto* owner=static_cast<Selection_Owner_YX*>(self);void* object=owner->Rows[index].Object;
 void* interface=Selection_Interface_YX(object);const auto id=Current_Pointer_Field_4C(::players::Primary_Field<void>());
 Selection_Objects_YX children,contained;
 const bool owner_flag=Object_Has_Owner_Visibility_Flag_AN(object,-1);
 const bool hero=Object_Has_Visibility_Bit17_AN(object,-1);
 std::vector<void*> selected;
 auto consider=[&](void* item,bool visible,bool require_nonnull) {
  auto* type=item?static_cast<Visibility_Type_YX*>(GameObject_Get_Effective_Type_OV(item)):nullptr;
  if(require_nonnull && (!item || !type || !type->Space)) return;
  if(!player) {
   if(Relate_Flag_Owner_Pair_Entry(item,static_cast<std::uintptr_t>(id),0) && type && type->Space) selected.push_back(item);
   return;
  }
  auto* item_owner=reinterpret_cast<Owner_Player_YX*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<Object_Owner_YX*>(item)->Owner));
  if(!item_owner || item_owner->Player!=player || (!require_nonnull && (!type || !type->Space))) return;
  const auto current=Current_Pointer_Field_4C(::players::Primary_Field<void>());
  if(Relate_Flag_Owner_Pair_Entry(item,static_cast<std::uintptr_t>(current),0) ||
    (type->Space && (owner_flag || (visible && !Get_Object_Gate(item)))) ||
    (type->Ground && visible && !Get_Object_Gate(item)) ||
    (type->Hero && (hero || (visible && !Get_Object_Gate(item))))) selected.push_back(item);
 };
 for(std::int32_t kind=0;kind<3;++kind) {
  Collect_Objects_By_Tag_BU(interface,object,kind,&children);
  for(std::int32_t i=0;i<children.ActiveCount;++i) {
   const bool visible=reimpl::original<bool(*)(void*,void*,void*)>(0x1403d7400)(self,children.Vector[i],object);
   Append_Contained_Objects_CF(children.Vector[i],&contained,0);
   for(std::int32_t j=0;j<contained.ActiveCount;++j) consider(contained.Vector[j],visible,false);
   contained.ActiveCount=0;
  }
  children.ActiveCount=0;
 }
 const bool ground=Has_Ground_Visibility_QL(object,-1);
 auto* attached=static_cast<DynamicVectorClass<void*>*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(object));
 for(std::int32_t i=0;i<attached->ActiveCount;++i) consider(attached->Vector[i],ground,true);
 Emit_Selection_Icons_YX(owner,selected);
}
REIMPL_REPLACE(0x14030fd00,leaf::Collect_Space_Selection_Icons_YX);
}
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
namespace {
struct Forecast_Owner_YX { std::uint8_t Unknown[0x900]; game_stl::Vector<void*> References; void* Model; float Phase; };
static_assert(offsetof(Forecast_Owner_YX,References)==0x900);
static_assert(offsetof(Forecast_Owner_YX,Model)==0x918);
static_assert(offsetof(Forecast_Owner_YX,Phase)==0x920);
struct Forecast_List_YX { std::uint8_t Unknown[0x10]; Render_Node_YX* Head; std::uint8_t Unknown18[0x18]; std::uint32_t Count; std::uint32_t Unknown34; std::int32_t Cursor; std::uint32_t Unknown3c; Render_Node_YX* Current; };
static_assert(offsetof(Forecast_List_YX,Head)==0x10);
static_assert(offsetof(Forecast_List_YX,Count)==0x30);
static_assert(offsetof(Forecast_List_YX,Cursor)==0x38);
static_assert(offsetof(Forecast_List_YX,Current)==0x40);
struct Point_YX { float X,Y,Z; };
static_assert(sizeof(Point_YX)==12);
}
namespace leaf {
void Render_Forecast_Paths_YX(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
 Clear_Waypoint_References_UP(self,pass_rdx,pass_r8,pass_r9);
 if(!reimpl::original<bool(*)()>(0x14020e290)() && !*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc4>()) { static_cast<Forecast_Owner_YX*>(self)->Phase=0;return; }
 auto* owner=static_cast<Forecast_Owner_YX*>(self);owner->Phase=*engine::config::Game_Constants_Field<float,0x13ec>()+owner->Phase;
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // Signatures from call sites 0x14003e2bb/32b/4ed/651: rcx mode;
 // slot 28 returns eax, slots 69 and 32 return pointers.
 if(!mode || !(*static_cast<std::int32_t(***)(void*)>(mode))[28](mode)) return;
 game_stl::Vector<void*> paths{};
 const auto id=Current_Pointer_Field_4C(::players::Primary_Field<void>());
 auto* list=reinterpret_cast<Forecast_List_YX*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(static_cast<Mode_Fields_YX*>(*engine::modes::Manager_Field<void*,0x38>())->Registry),id));
 if(!list) return;
 void* source=(*static_cast<void*(***)(void*)>(mode))[69](mode);if(!source) return;
 for(std::uint32_t i=0;i<list->Count;++i) {
  const auto index=static_cast<std::int32_t>(i);
  if(index==list->Cursor+1) { ++list->Cursor;list->Current=list->Current->Next; }
  else if(index!=list->Cursor) {list->Current=list->Head;list->Cursor=0;while(list->Cursor<index) {list->Current=list->Current->Next;++list->Cursor;}}
  void* value=list->Current->Value;auto* object=value?reinterpret_cast<Object_Owner_YX*>(static_cast<std::uint8_t*>(value)-0x18):nullptr;
  if(!object || object->Owner!=id) continue;
  void* path=gameobject::Locomotor_Formation(source,object);if(!path) continue;
  auto* found=paths.First;while(found!=paths.Last && *found!=path) ++found;
  if(found!=paths.Last) continue;
  if(paths.Last!=paths.End) *paths.Last++=path;else Insert_Qword_SV(&paths,paths.Last,&path);
 }
 const auto count=paths.size();
 if(count) {
  // The HUD retains the marker prototype between previews. Its scene
  // clones are cleared each frame, the prototype at HUD teardown.
  if(!owner->Model) Assign_Reference_YX(&owner->Model,Load_Model_Animations_YP(
      engine::config::Game_Constants_Field<game_stl::String,0xd0>()->c_str(),nullptr));
  if(owner->Model && (*static_cast<void*(***)(void*)>(mode))[32](mode)) {
   for(std::uint32_t p=0;p<count;++p) {
    game_stl::Vector<Point_YX> points{};std::uint8_t terminal=0;
    Collect_Forecast_Path_XK(paths.First[p],&points,&terminal);
    const float period=*engine::config::Game_Constants_Field<float,0x13e4>()+*engine::config::Game_Constants_Field<float,0x13e8>();float phase=owner->Phase;
    for(std::uint32_t i=static_cast<std::uint32_t>(points.size());i>1;) {
     --i;if(phase>period) phase-=static_cast<float>(_mm_cvttss_si32(_mm_set_ss(phase/period)))*period;
     Point_YX current=points.First[i],previous=points.First[i-1];
     Create_Command_Line_UK(self,&current.X,&previous.X,terminal,phase);
     void* current_mode=*engine::modes::Manager_Field<void*,0x38>();
     if(current_mode) if(void* scene=(*static_cast<void*(***)(void*)>(current_mode))[32](current_mode)) {
      void* model=Create_Model_YX(owner->Model);
      Matrix_YX matrix={{{1,0,0,current.X},{0,1,0,current.Y},{0,0,1,current.Z}}};
      // Signature from call site 0x14003e6be: rcx model, rdx matrix.
      (*static_cast<void(***)(void*,const Matrix_YX*)>(model))[5](model,&matrix);Add_To_Scene_YX(scene,model);Add_Reference_YX(model);
      auto& refs=owner->References;
      if(refs.Last==refs.End) Insert_Reference_SV(&refs,refs.Last,&model);
      else {*refs.Last=model;Add_Reference_YX(model);++refs.Last;}
      Release_Reference_YX(model);
     }
     const float dx=current.X-previous.X,dy=current.Y-previous.Y,dz=current.Z-previous.Z;
     phase+=std::sqrt((dx*dx+dy*dy)+dz*dz);
    }
    if(points.First) game_stl::Free_Storage(&points);
   }
  }
 }
 if(paths.First) game_stl::Free_Storage(&paths);
}
REIMPL_REPLACE(0x14003e240,leaf::Render_Forecast_Paths_YX);
}
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
namespace {
struct Fov_Key_YX { std::int32_t Frame,Interpolation;float Value,Rise,Fall; };
static_assert(sizeof(Fov_Key_YX)==20);
struct Fov_Owner_YX { std::uint8_t Unknown[0x30];DynamicVectorClass<Fov_Key_YX> Keys;std::uint8_t Unknown48[0x48];Point_YX Eye,Target;std::uint8_t Unknowna8[0xa4];std::int32_t Frame_Pair[2];std::uint8_t Unknown154[12];Mode_Fields_YX* Mode;std::uint8_t Unknown168[0x1b8];std::int32_t Start,Object_Id,State; };
static_assert(offsetof(Fov_Owner_YX,Keys)==0x30);
static_assert(offsetof(Fov_Owner_YX,Eye)==0x90);
static_assert(offsetof(Fov_Owner_YX,Target)==0x9c);
static_assert(offsetof(Fov_Owner_YX,Frame_Pair)==0x14c);
static_assert(offsetof(Fov_Owner_YX,Mode)==0x160);
static_assert(offsetof(Fov_Owner_YX,Start)==0x320);
static_assert(offsetof(Fov_Owner_YX,Object_Id)==0x324);
static_assert(offsetof(Fov_Owner_YX,State)==0x328);
struct Camera_Settings_YX { std::uint8_t Unknown[0x48];float Fov; };
static_assert(offsetof(Camera_Settings_YX,Fov)==0x48);
struct Model_Object_YX {std::uint8_t Unknown[0x298];void* Type;};
static_assert(offsetof(Model_Object_YX,Type)==0x298);
void Insert_Fov_Key_YX(DynamicVectorClass<Fov_Key_YX>* keys,const Fov_Key_YX& key) {
 std::int32_t i=0;while(i<keys->ActiveCount && keys->Vector[i].Frame<=key.Frame) ++i;
 if(i<keys->ActiveCount) {leaf::Insert_Style_QB(keys,&key,i);return;}
 const auto capacity=static_cast<std::int32_t>(keys->VectorMax);
 if(keys->ActiveCount>=capacity) leaf::Resize_Style20_Vector_NP(keys,static_cast<std::uint32_t>(capacity+(capacity/10<10?10:capacity/10)),0,1);
 keys->Vector[keys->ActiveCount++]=key;
}
}
namespace leaf {
float Evaluate_Camera_Fov_YX(void* self,std::int32_t frame) {
 auto* owner=static_cast<Fov_Owner_YX*>(self);const auto count=owner->Keys.ActiveCount;
 // Constants 0x1408007dc=pi, 0x1408007d4=2, 0x1408007f4=360,
 // 0x140875c24=55, 0x140875c20=25, 0x140805898=10, 0x140803514=.75.
 const float pi=3.1415927410125732f;const float radians=(pi*2.0f)/360.0f;float base=radians*55.0f;
 // Signature from call site 0x14049be63: mode slot 61, rcx only, rax settings.
 if(owner->Mode) if(auto* settings=static_cast<Camera_Settings_YX*>((*reinterpret_cast<void*(***)(void*)>(owner->Mode))[61](owner->Mode))) base=radians*settings->Fov;
 auto& keys=owner->Keys;
 if(count) {
  if(count==1) return frame<keys.Vector[0].Frame?base:radians*keys.Vector[0].Value;
  if(frame>=keys.Vector[count-1].Frame) return radians*keys.Vector[count-1].Value;
  if(frame<keys.Vector[0].Frame) return base;
  std::int32_t i=1;while(i<count && keys.Vector[i].Frame<=frame) ++i;
  const auto previous=keys.Vector[i-1],next=keys.Vector[i];
  if(previous.Interpolation==2) return radians*previous.Value;
  const float weight=Integrated_Ramp_CA(reinterpret_cast<std::uintptr_t>(self),static_cast<float>(frame-previous.Frame)/static_cast<float>(next.Frame-previous.Frame),previous.Rise,next.Fall);
  return ((next.Value-previous.Value)*weight+previous.Value)*radians;
 }
 if(!owner->State || !owner->Start || reimpl::original<std::int32_t(*)(const void*)>(0x1404ad2e0)(owner->Frame_Pair)<=35 || frame<=owner->Start || owner->Object_Id==-1) return base;
 auto* object=static_cast<Model_Object_YX*>(collision::Find_Object_By_Id(owner->Mode->Registry,owner->Object_Id));if(!object) return base;
 const auto eye=owner->Eye,target=owner->Target;float angle=radians*55.0f;
 if(object->Type) if(void* model=Get_Type_Model_YP(object->Type,-1,nullptr)) {
  // Signature from call site 0x14049bf9d: model slot 12, rcx model,
  // rdx 0x20-byte bounds. Extents start at output +0xc.
  float bounds[8];(*static_cast<void(***)(void*,float*)>(model))[12](model,bounds);
  const float radius=std::sqrt((bounds[4]*bounds[4]+bounds[3]*bounds[3])+bounds[5]*bounds[5]);
  const float dy=eye.Y-target.Y,dx=eye.X-target.X,dz=eye.Z-target.Z;
  angle=std::atan(radius/std::sqrt((dy*dy+dx*dx)+dz*dz));
 }
 const float base_degrees=(360.0f/(pi*2.0f))*base;
 const float target_degrees=((360.0f/(pi*2.0f))*angle)*2.0f;
 if(!(static_cast<float>(std::fabs(static_cast<double>(base_degrees-target_degrees)))>10.0f)) return base;
 float adjusted=25.0f;if(!(25.0f>target_degrees)) adjusted=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(55.0f),_mm_set_ss(target_degrees)));
 const bool restore=owner->State==2;const float return_fov=adjusted;
 if(restore) adjusted=(adjusted-base_degrees)*0.75f+base_degrees;
 Fov_Key_YX key{frame+1,1,base_degrees,0.1f,0.1f};Insert_Fov_Key_YX(&keys,key);
 key.Frame=frame+7;key.Value=adjusted;Insert_Fov_Key_YX(&keys,key);
 if(restore) {key.Frame=frame+22;Insert_Fov_Key_YX(&keys,key);key.Frame=frame+28;key.Value=return_fov;Insert_Fov_Key_YX(&keys,key);}
 owner->Start=0;owner->Object_Id=-1;owner->State=0;return base;
}
REIMPL_REPLACE(0x14049bdf0,leaf::Evaluate_Camera_Fov_YX);
}
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include <cwchar>
#include <cstring>
namespace {
struct Timed_Text_YX {void* Component;float Lifetime;std::uint8_t Unknownc[0x24];game_stl::WString Text;float Progress;std::int32_t Wait;float Last_Time;std::uint8_t Permanent,Typewriter;};
static_assert(offsetof(Timed_Text_YX,Component)==0);
static_assert(offsetof(Timed_Text_YX,Lifetime)==8);
static_assert(offsetof(Timed_Text_YX,Text)==0x30);
static_assert(offsetof(Timed_Text_YX,Progress)==0x50);
static_assert(offsetof(Timed_Text_YX,Wait)==0x54);
static_assert(offsetof(Timed_Text_YX,Last_Time)==0x58);
static_assert(offsetof(Timed_Text_YX,Permanent)==0x5c);
static_assert(offsetof(Timed_Text_YX,Typewriter)==0x5d);
struct Text_Owner_YX {std::uint8_t Unknown[0xfc0];void* Projection;std::uint8_t Unknownfc8[0x30];float Alternate_Width;std::uint8_t Unknownffc[8];float Padding,Scale_X,Scale_Y;std::uint8_t Unknown1010[0xcc];float Origin_X,Origin_Y;std::uint8_t Unknown10e4[0x84];DynamicVectorClass<Timed_Text_YX*> Records;void* Background;};
static_assert(offsetof(Text_Owner_YX,Projection)==0xfc0);
static_assert(offsetof(Text_Owner_YX,Alternate_Width)==0xff8);
static_assert(offsetof(Text_Owner_YX,Padding)==0x1004);
static_assert(offsetof(Text_Owner_YX,Scale_X)==0x1008);
static_assert(offsetof(Text_Owner_YX,Scale_Y)==0x100c);
static_assert(offsetof(Text_Owner_YX,Origin_X)==0x10dc);
static_assert(offsetof(Text_Owner_YX,Origin_Y)==0x10e0);
static_assert(offsetof(Text_Owner_YX,Records)==0x1168);
static_assert(offsetof(Text_Owner_YX,Background)==0x1180);
struct Text_Player_YX {std::uint8_t Unknown[0x3c0];std::uint8_t Quiet;};
static_assert(offsetof(Text_Player_YX,Quiet)==0x3c0);
struct Component_Size_YX {std::uint8_t Unknown[0x14];float Width,Height;};
static_assert(offsetof(Component_Size_YX,Width)==0x14);
static_assert(offsetof(Component_Size_YX,Height)==0x18);
float Unsigned_Size_Float_YX(std::uint64_t size) {if(size>>63) {const float half=static_cast<float>((size>>1)|(size&1));return half+half;}return static_cast<float>(static_cast<std::int64_t>(size));}
}
namespace leaf {
void Update_Timed_Text_YX(void* self,float delta) {
 auto* owner=static_cast<Text_Owner_YX*>(self);
 for(std::int32_t i=owner->Records.ActiveCount-1;i>=0;--i) {
  auto* record=owner->Records.Vector[i];if(record->Permanent) continue;
  record->Lifetime-=delta;if(!(record->Lifetime<=0.0f)) continue;
  if(owner->Records.Vector) for(std::int32_t j=0;j<owner->Records.ActiveCount;++j) if(owner->Records.Vector[j]==record) {Erase_Pointer_Vector_BP(&owner->Records,j);break;}
  if(record->Component) {Destroy_Text_Button_VM(record->Component);game_stl::Game_Delete(record->Component,0x7e8);}
  Destroy_Named_Record_LU(record);game_stl::Game_Delete(record,0x70);
 }
 void* definition=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x20d));
 auto* dimensions=static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(definition));
 // Checked rdata: +5 (0x140803520), -10 (0x140805898), /2
 // (0x1408007d4), +.5 (0x1408007c0), /1000 (0x1408007f8).
 Point_YX world{owner->Origin_X+5.0f,owner->Origin_Y-10.0f,0};const float first_boundary=dimensions[1]/2.0f+world.Y;
 float screen[2]={0,0};float spacing=0,first_y=0;
 for(std::int32_t i=0;i<owner->Records.ActiveCount;++i) {
  auto* record=owner->Records.Vector[i];Project_World_Point_BW(owner->Projection,&world,&screen[0],&screen[1],nullptr);
  screen[0]*=owner->Scale_X;screen[1]=std::floor(screen[1]*owner->Scale_Y)+0.5f;
  if(!i) first_y=screen[1];else if(i==1) spacing=screen[1]-first_y;else screen[1]=static_cast<float>(i)*spacing+first_y;
  Set_Component_Position_OQ(record->Component,screen,nullptr,1);
  reimpl::original<void(*)(void*,std::uint8_t)>(0x140351030)(record->Component,0);
  if(record->Typewriter) {
   bool proceed=true;
   if(record->Wait && !(record->Progress>0.0f)) {
    auto* previous=owner->Records.Vector[i-1];proceed=previous->Progress>=Unsigned_Size_Float_YX(previous->Text.Size);
    if(proceed && record->Last_Time==0.0f) record->Last_Time=previous->Last_Time;
   }
   bool changed=false;const float total=Unsigned_Size_Float_YX(record->Text.Size);
   if(proceed && total>record->Progress) {
    const std::uint32_t elapsed=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
    const float now=static_cast<float>(static_cast<std::uint64_t>(elapsed))/1000.0f;
    const float increment=(now-record->Last_Time)* *engine::config::Game_Constants_Field<float,0x2b4>();record->Last_Time=now;record->Progress=increment+record->Progress;
    if(record->Progress>total) record->Progress=total;
    changed=_mm_cvttss_si32(_mm_set_ss(record->Progress))>0;
   }
   if(changed) {
    const auto amount=_mm_cvttss_si32(_mm_set_ss(record->Progress));const std::int32_t chars=amount>0x3ff?0x3ff:amount;
    wchar_t buffer[1088];foundation::Copy_Wide_Characters_Padded(buffer,record->Text.c_str(),static_cast<std::uint64_t>(chars));buffer[chars]=0;
    game_stl::WString text; text.Buffer[0]=0;text.Size=0;text.Capacity=7;Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer));
    // Signature from call site 0x14031db49: component slot 41,
    // rcx component, rdx text, r8b=1, r9d=0; result unused.
    (*static_cast<void(***)(void*,const void*,std::uint8_t,std::uint32_t)>(record->Component))[41](record->Component,&text,1,0);
    bool sound=true;
    if(Current_Pointer(::players::Primary_Field<void>()) && static_cast<Text_Player_YX*>(Current_Pointer(::players::Primary_Field<void>()))->Quiet==1 && tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())==1) {
     if(void* mode=*engine::modes::Manager_Field<void*,0x38>()) {
      // Signature from call site 0x14031db95: mode slot 31, rcx only, al result.
      if((*static_cast<std::uint8_t(***)(void*)>(mode))[31](mode)==1) sound=false;
     }
    }
    if(sound) {
     const char* name=reimpl::original<const char*(*)(void*)>(0x14034c5b0)(record->Component);
     game_stl::String name_string;game_stl::Construct_Empty(&name_string);Assign_String_TA(&name_string,name,std::strlen(name));
     Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&name_string,0.0f,0,0);game_stl::Tidy(&name_string);
    }
    game_stl::Tidy(&text);
   }
  }
  world.Y-=dimensions[1];
 }
 const float last_boundary=dimensions[1]/2.0f+world.Y;
 definition=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x20e));dimensions=static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(definition));
 float width=dimensions[0]+5.0f;if(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())) width=owner->Alternate_Width;
 if(!owner->Background) {
  owner->Background=Clone_Component_YP(definition,0,nullptr,nullptr);
  // Signature from call site 0x14031dd27: saved component slot 2,
  // rcx background, rdx definition subobject; result unused.
  auto initialize=(*static_cast<void(***)(void*,void*)>(owner->Background))[2];
  void* data=statics::Field_Subobject_Or_Null<0x80, 0x358>(owner->Background);initialize(owner->Background,data);
 }
 world.X=width/2.0f+owner->Origin_X;world.Y=(last_boundary+first_boundary)/2.0f;
 Project_World_Point_BW(owner->Projection,&world,&screen[0],&screen[1],nullptr);screen[0]=screen[0]*owner->Scale_X+3.0f;screen[1]*=owner->Scale_Y;
 Set_Component_Position_OQ(owner->Background,screen,nullptr,1);
 // Signature from call site 0x14031ddd5: background slot 77, rcx only, rax size record.
 auto* size=static_cast<Component_Size_YX*>((*static_cast<void*(***)(void*)>(owner->Background))[77](owner->Background));
 if(size) {size->Width=width;size->Height=(first_boundary-last_boundary)+owner->Padding*4.0f;}
}
REIMPL_REPLACE(0x14031d750,leaf::Update_Timed_Text_YX);
}
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
#include "game/leaf/leaf_yr/leaf_api_yr.hpp"
namespace {
// GalacticPerceptionSystemClass, slot 6 at vtable 0x140879878.
struct Perception_Context_YX {std::uint8_t Unknown[0x28];void* Player;};
static_assert(offsetof(Perception_Context_YX,Player)==0x28);
struct Perception_Owner_YX {std::uint8_t Unknown[0x28];Perception_Context_YX* Context;std::uint8_t Unknown30[0xa0];game_stl::Vector<void*> Targets;};
static_assert(offsetof(Perception_Owner_YX,Context)==0x28);
static_assert(offsetof(Perception_Owner_YX,Targets)==0xd0);
struct Registry_Owner_YX {std::uint8_t Unknown[0x18];void* Registry;};
static_assert(offsetof(Registry_Owner_YX,Registry)==0x18);
struct Perception_Player_YX {std::uint8_t Unknown[0x360];void* Plans;std::uint8_t Unknown368[0x110];std::uint32_t Enum;};
static_assert(offsetof(Perception_Player_YX,Plans)==0x360);
static_assert(offsetof(Perception_Player_YX,Enum)==0x478);
struct Plan_Context_YX {std::uint8_t Unknown[0x38];void* Perception;};
static_assert(offsetof(Plan_Context_YX,Perception)==0x38);
struct Enum_Node_YX {Enum_Node_YX* Next;Enum_Node_YX* Prev;std::int32_t Key;};
static_assert(offsetof(Enum_Node_YX,Prev)==8);
static_assert(offsetof(Enum_Node_YX,Key)==0x10);
struct Enum_Bucket_YX {Enum_Node_YX* First;Enum_Node_YX* Last;};
static_assert(offsetof(Enum_Bucket_YX,First)==0);
static_assert(offsetof(Enum_Bucket_YX,Last)==8);
struct Enum_Hash_YX {std::uint64_t Policy;Enum_Node_YX* Head;std::uint64_t Size;game_stl::Vector<Enum_Bucket_YX> Buckets;std::uint64_t Mask,Count;};
static_assert(sizeof(Enum_Hash_YX)==0x40);
static_assert(offsetof(Enum_Hash_YX,Head)==8);
static_assert(offsetof(Enum_Hash_YX,Buckets)==0x18);
static_assert(offsetof(Enum_Hash_YX,Mask)==0x30);
struct Enum_Owner_YX {void* Vtable;Enum_Hash_YX By_Id,By_Name;std::uint64_t Maximum;};
static_assert(offsetof(Enum_Owner_YX,By_Id)==8);
static_assert(offsetof(Enum_Owner_YX,By_Name)==0x48);
static_assert(offsetof(Enum_Owner_YX,Maximum)==0x88);
struct Enum_String_Id_YX {game_stl::String Name;std::int32_t Id;};
static_assert(offsetof(Enum_String_Id_YX,Id)==0x20);
struct Enum_Id_String_YX {std::int32_t Id;std::uint32_t Padding;game_stl::String Name;};
static_assert(offsetof(Enum_Id_String_YX,Name)==8);
struct Enum_Find_YX {void* Before;void* Found;};
static_assert(sizeof(Enum_Find_YX)==16);
void* Player_At_YX(std::int32_t index) {return collision::Find_Owner_By_Index(::players::Primary_Field<void>(),index);}
std::int32_t Player_Count_YX() {return static_cast<std::int32_t>(::players::Primary_Field<game_stl::Vector<void*>>()->size());}
void Append_Weight_YX(game_stl::Vector<void*>* list,void* value) {
 if(list->Last!=list->End) *list->Last++=value;
 else {const auto bits=reinterpret_cast<std::uint64_t>(value);leaf::Insert_Qword_Vector_TB(list,list->Last,&bits);}
}
void Set_Player_Perception_Enum_YX(Perception_Player_YX* player) {
 game_stl::String name;leaf::Format_Player_Name_UA(&name,player);std::int32_t id=-1;
 auto* enums=*reinterpret_cast<Enum_Owner_YX**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
 // Signature from call site 0x1404e23a2: enum owner slot 4,
 // rcx owner, rdx string, r8 int output; al success.
 if(!(*reinterpret_cast<bool(***)(void*,const void*,std::int32_t*)>(enums))[4](enums,&name,&id)) {
  // Share the native enum registration used during XML startup. It retains
  // canonical-name lookup, duplicate-ID policy and both map ownership paths.
  auto* values=static_cast<foundation::UInt_Enum*>(foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
  id=static_cast<std::int32_t>(static_cast<std::uint32_t>(values->Maximum)+1u);
  leaf::Register_Enum_Name_VU(values,id,&name);
 }
 player->Enum=static_cast<std::uint32_t>(id);game_stl::Tidy(&name);
}
}
namespace leaf {
void Initialize_Galactic_Perception_YX(void* self) {
 auto* owner=static_cast<Perception_Owner_YX*>(self);
 auto* active=&engine::ai::Galactic_Perception_Shared().Active;auto* inactive=&engine::ai::Galactic_Perception_Shared().Inactive;
 auto* users=reinterpret_cast<std::uint32_t*>(&engine::ai::Galactic_Perception_Shared().Users);
 if(!*users) {
  auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(Player_Count_YX()));
  if(count>active->capacity()) {if(count>0x1fffffffffffffffull) Throw_Container_Length_RX();Reserve_Copy_Qword_Memcpy_LL_Entry(active,count);}
  count=static_cast<std::uint64_t>(static_cast<std::int64_t>(Player_Count_YX()));
  if(count>inactive->capacity()) {if(count>0x1fffffffffffffffull) Throw_Container_Length_RX();Reserve_Copy_Qword_Memcpy_LL_Entry(inactive,count);}
  for(std::int32_t i=0;i<Player_Count_YX();++i) {Append_Weight_YX(active,Create_Travel_Weights_UB(Player_At_YX(i),1));Append_Weight_YX(inactive,Create_Travel_Weights_UB(Player_At_YX(i),0));}
 }
 ++*users;
 if(auto* mode=static_cast<Registry_Owner_YX*>(Find_Global_Child_SF(owner->Context))) {
  Point_YX point{0,0,0};auto* planets=static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX(mode->Registry,3,-1,-1,&point.X,0.0f,0x7fffffff,-1));
  if(planets) {
   const auto count=planets->ActiveCount;
   for(std::int32_t i=0;i<count;++i) if(void* planet=planets->Vector[i]) {
    if(void* target=Construct_Planet_Target_QT(self,planet,owner->Context->Player)) {
     Add_Reference_YX(target);auto& targets=owner->Targets;
     if(targets.Last==targets.End) Insert_Reference_SV(&targets,targets.Last,&target);
     else {*targets.Last=target;Add_Reference_YX(target);++targets.Last;}
     Release_Reference_YX(target);
     // Signature from call site 0x1404e2310: planet slot 2,
     // rcx planet, edx=3, rax interface.
     void* interface=(*static_cast<void*(***)(void*,std::uint32_t)>(planet))[2](planet,3);
     Set_Nested_State_RV(interface,static_cast<std::uint32_t>(owner->Targets.size()-1));
    }
   }
  }
 }
 const auto players=Player_Count_YX();
 for(std::int32_t i=0;i<players;++i) if(auto* player=static_cast<Perception_Player_YX*>(Player_At_YX(i))) Set_Player_Perception_Enum_YX(player);
 Register_Planet_Perceptions_UX(self);
 void* game=reimpl::original<void*(*)()>(0x14066e1d0)();Insert_Perception_Value_QQ(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c70>(),game);
 for(std::int32_t i=0;i<players;++i) if(auto* player=static_cast<Perception_Player_YX*>(Player_At_YX(i))) if(void* value=GalacticPlayerPerceptualEvaluatorClass_Create_OE(player,self)) Insert_Perception_Value_QQ(self,player->Enum,value);
 // 0x14001fa90 is the recovered empty routine.
 reimpl::original<void(*)(void*)>(0x14001fa90)(self);
 for(std::uint32_t i=0;i<owner->Targets.size();++i) {
  void* target=owner->Targets.First[i];
  // Signature from call site 0x1404e26ad: target slot 7,
  // rcx target only, rax cache.
  if(void* cache=(*static_cast<void*(***)(void*)>(target))[7](target)) for(std::int32_t j=0;j<=5;++j) Refresh_Perception_Cache_YA(cache,j,1);
 }
 for(std::uint32_t i=0;i<active->size();++i) Rebuild_Planet_Travel_Weights_TT(active->First[i]);
 for(std::uint32_t i=0;i<inactive->size();++i) Rebuild_Planet_Travel_Weights_TT(inactive->First[i]);
 if(auto* mode=static_cast<Registry_Owner_YX*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0))) {
  Point_YX point{0,0,0};auto* planets=static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX(mode->Registry,3,-1,-1,&point.X,0.0f,0x7fffffff,-1));
  if(planets) {
   for(std::int32_t i=0;i<planets->ActiveCount;++i) {
    void* planet=planets->Vector[i];Update_Object_Text_WK(planet);
    // Signature from call site 0x1404e281b: planet slot 2, rcx,
    // edx=3, rax interface, followed by the label update.
    void* interface=(*static_cast<void*(***)(void*,std::uint32_t)>(planet))[2](planet,3);Apply_Planet_Label_Color_RH(interface,planet,0);
   }
   for(std::int32_t i=0;i<Player_Count_YX();++i) {
    auto* player=static_cast<Perception_Player_YX*>(Player_At_YX(i));
    if(player->Plans) {auto* context=static_cast<Plan_Context_YX*>(Find_Current_Global_Child_ST(player->Plans,0));Evaluate_Force_Conflicts_YR(context->Perception);}
   }
  }
 }
}
REIMPL_REPLACE(0x1404e2060,leaf::Initialize_Galactic_Perception_YX);
}
