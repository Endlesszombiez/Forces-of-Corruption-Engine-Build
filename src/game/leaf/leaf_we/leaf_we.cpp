#include "game/ui/menu_dialogs.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/ai/perception_selectors.hpp"
#include "game/leaf/leaf_l/flag_value_positive.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_t/leaf_api_t.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/script/weighted_type_list.hpp"
#include "game/ai/perception_parameters.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/ai/parameter_bindings.hpp"
#include "game/players/control_source_query.hpp"
#include "game/collision/collision_common.hpp"
#include "game/render/shader_parameter_names.hpp"
#include "game/players/color_lookup.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/players/index_lookup.hpp"
#include "game/net/broadcaster.hpp"
#include "game/video/playback.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/foundation/movie_database.hpp"
#include "game/text/text_crawl.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/render/particle_geometry.hpp"
#include "game/render/particle_state.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/profile/network_profile.hpp"
#include "game/application/startup_settings.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/graphics_detail.hpp"
#include "game/render/terrain_patch.hpp"
#include "game/render/renderable_mesh_type.hpp"
#include "game/render/model_access.hpp"
#include "game/localization/database.hpp"
#include "game/xml/document.hpp"
// Assigned recovery group WE. Original names unknown unless identified below.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_no/leaf_api_no.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include <cstring>
namespace {
// Particle-system fields read/written by 0x140168770.
struct Particle_Type_WE { std::uint8_t Pad0[0xc8]; std::uint8_t Enabled; std::uint8_t PadC9[0x31c-0xc9]; std::uint8_t Flags; };
static_assert(offsetof(Particle_Type_WE,Enabled)==0xc8);
static_assert(offsetof(Particle_Type_WE,Flags)==0x31c);
struct Particle_WE {
 std::uint8_t Pad0[0x100]; Particle_Type_WE* Type;
 std::uint8_t Pad108[0x18]; std::uint32_t Current;
 std::uint8_t Pad124[0x74]; std::uint32_t First[3]; std::uint32_t Second[3];
 std::uint32_t Unknown1B0; float Step; float Input; std::uint8_t Updating;
 std::uint8_t Pad1BD[3]; std::uint32_t Saved;
};
static_assert(offsetof(Particle_WE,Type)==0x100);
static_assert(offsetof(Particle_WE,Current)==0x120);
static_assert(offsetof(Particle_WE,First)==0x198);
static_assert(offsetof(Particle_WE,Second)==0x1a4);
static_assert(offsetof(Particle_WE,Step)==0x1b4);
static_assert(offsetof(Particle_WE,Input)==0x1b8);
static_assert(offsetof(Particle_WE,Updating)==0x1bc);
static_assert(offsetof(Particle_WE,Saved)==0x1c0);
struct Height_Owner_WE { std::uint8_t Pad[0xc0]; std::uint8_t Vector[0x18]; };
static_assert(offsetof(Height_Owner_WE,Vector)==0xc0);
struct Height_Input_WE { std::uint32_t Count; std::uint32_t Padding; void* Node; };
static_assert(offsetof(Height_Input_WE,Node)==8);
// Movie definition: strings, five 0x38-byte list sentinels and crawl state.
struct Movie_WE {
 game_stl::String Name; std::uint32_t Kind; std::uint32_t Pad24;
 game_stl::String File; game_stl::List Lists[5]; void* Unknown98;
 void* Crawl; game_stl::String CrawlName; std::int32_t StartFrame,EndFrame,Frame;
 std::uint16_t Flags;
};
static_assert(offsetof(Movie_WE,Kind)==0x20);
static_assert(offsetof(Movie_WE,File)==0x28);
static_assert(offsetof(Movie_WE,Lists)==0x48);
static_assert(offsetof(Movie_WE,Unknown98)==0x98);
static_assert(offsetof(Movie_WE,Crawl)==0xa0);
static_assert(offsetof(Movie_WE,CrawlName)==0xa8);
static_assert(offsetof(Movie_WE,StartFrame)==0xc8);
static_assert(offsetof(Movie_WE,EndFrame)==0xcc);
static_assert(offsetof(Movie_WE,Frame)==0xd0);
static_assert(offsetof(Movie_WE,Flags)==0xd4);
struct Frame_WE { std::uint8_t Pad[0xc]; std::int32_t Number; };
static_assert(offsetof(Frame_WE,Number)==0xc);
struct Task_Type_WE { std::uint8_t Pad[0xf0]; void* Key; };
static_assert(offsetof(Task_Type_WE,Key)==0xf0);
struct Task_WE { std::uint8_t Pad0[0x30]; void** RefVtable; std::uint8_t Pad38[0x68]; Task_Type_WE* Type; };
static_assert(offsetof(Task_WE,RefVtable)==0x30);
static_assert(offsetof(Task_WE,Type)==0xa0);
struct Task_Node_WE { Task_Node_WE* Next; void* Previous; void* Key; Task_WE** First; Task_WE** Last; };
static_assert(offsetof(Task_Node_WE,Next)==0);
static_assert(offsetof(Task_Node_WE,First)==0x18);
static_assert(offsetof(Task_Node_WE,Last)==0x20);
struct Task_List_WE { void* Unknown; Task_Node_WE* Head; };
static_assert(offsetof(Task_List_WE,Head)==8);
struct Task_Owner_WE { std::uint8_t Pad[0x40]; Task_List_WE* List; };
static_assert(offsetof(Task_Owner_WE,List)==0x40);
}
namespace leaf {
void Set_Graphics_Override_WE(std::uint8_t enabled) {
 engine::graphics::Set_Reduced_Graphics(enabled);
 Apply_Graphics_Detail_WB();
}
REIMPL_REPLACE(0x14025fd00,leaf::Set_Graphics_Override_WE);
bool Maximum_Default_Evaluations_WE(void* self,void* input,double* output) {
 // RIP 0x140669f37 + 0x3d9f51 = 0x140a43e88.
 return Maximum_Matching_Evaluations_WB(self,input,output,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e88>());
}
REIMPL_REPLACE(0x140669f30,leaf::Maximum_Default_Evaluations_WE);
void Set_Particle_Inputs_WE(void* self,const std::uint32_t* first,const std::uint32_t* second,float input) {
 auto* s=static_cast<Particle_WE*>(self);
 if(s->Type->Enabled && !*engine::graphics::Particle_Override_Field()) return;
 for(int i=0;i<3;++i) s->First[i]=first[i];
 for(int i=0;i<3;++i) s->Second[i]=second[i];
 s->Current=s->Saved;s->Input=input;
 if(s->Type->Flags&2) { s->Updating=1;Update_Particle_System_VR(s,s->Step);s->Updating=0; }
}
REIMPL_REPLACE(0x140168770,leaf::Set_Particle_Inputs_WE);
void Resize_And_Update_Height_WE(void* self,const void* input) {
    engine::graphics::Update_Terrain_Patch_Heights(self,input);
}
void Print_Scored_Node_WE(void* self) {
 game_stl::String text;
 void* formatted=Format_Scored_Record_UE(self,&text);
 Append_Console_Line_UT(engine::ai::Get_Diagnostics_Manager(),formatted);
 if(text.Capacity>=16) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
}
REIMPL_REPLACE(0x1404dbf10,leaf::Print_Scored_Node_WE);
void* Construct_Movie_Definition_WE(void* self,void* cursor) {return engine::resources::Construct_Movie_Definition(self,cursor);}
REIMPL_REPLACE(0x1405db4f0,leaf::Construct_Movie_Definition_WE);
void Remove_Tasks_For_Key_WE(void* self,void* key) {
 auto* s=static_cast<Task_Owner_WE*>(self);
 for(auto* n=s->List->Head->Next;n!=s->List->Head;n=n->Next) {
  auto* last=n->Last;auto* first=n->First;
  for(std::int32_t i=0;i<static_cast<std::int32_t>(last-first);++i) {
   if(first[i]->Type->Key==key) {
    Cancel_Build_Task_UQ(first[i]);
    Copy_Build_Task_Pointers_OT(n->First+i+1,n->Last,n->First+i);
    last=n->Last;auto* task=last[-1];
    if(task) {
     // Signature from call site 0x1404d51f6: rcx=&task.RefVtable; no other defined arguments.
     reinterpret_cast<void(*)(void*)>(task->RefVtable[1])(&task->RefVtable);
     last=n->Last;
    }
    n->Last=--last;--i;first=n->First;
   }
  }
 }
}
REIMPL_REPLACE(0x1404d5150,leaf::Remove_Tasks_For_Key_WE);
}

#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include <vector>
#include "game/application/development_session.hpp"
#include "game/render/frame_diagnostic_capture.hpp"
namespace {
using U32=std::uint32_t;using I32=std::int32_t;using U8=std::uint8_t;using Word=std::uintptr_t;
template<class Fn> Fn Slot_WE(void* object,std::size_t slot){return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]);}
struct Effect_WE {void** Vtable;U8 Pad8[0x178];U8 Mode;};
static_assert(offsetof(Effect_WE,Mode)==0x180);
struct Effect_Object_WE {U8 Pad0[0x58];I32 Owner;U8 Pad5C[0x2d9];std::int8_t Marker;};
static_assert(offsetof(Effect_Object_WE,Owner)==0x58);static_assert(offsetof(Effect_Object_WE,Marker)==0x335);
struct Owner_Id_WE {U32 Unknown;I32 Id;};static_assert(offsetof(Owner_Id_WE,Id)==4);
struct Diag_Data_WE {U8 Pad0[0x68];void** First;void** Last;};
static_assert(offsetof(Diag_Data_WE,First)==0x68);static_assert(offsetof(Diag_Data_WE,Last)==0x70);
struct Diag_Wrapper_WE {void* Unknown;Diag_Data_WE* Data;};static_assert(offsetof(Diag_Wrapper_WE,Data)==8);
struct Type_Link_WE {void* Unknown;Type_Link_WE* Next;};static_assert(offsetof(Type_Link_WE,Next)==8);
struct Shader_Pair_WE {void* Unknown;void* Shader;};static_assert(offsetof(Shader_Pair_WE,Shader)==8);static_assert(sizeof(Shader_Pair_WE)==16);
struct Material_WE {U8 Pad0[0xf0];Shader_Pair_WE* Shaders;I32 Count;};
static_assert(offsetof(Material_WE,Shaders)==0xf0);static_assert(offsetof(Material_WE,Count)==0xf8);
struct Binding_Map_WE {U8 Flags[4];float Load;game_stl::ListNode* Head;Word Size;game_stl::Vector<Word> Buckets;Word Mask,Count;};
static_assert(offsetof(Binding_Map_WE,Head)==8);static_assert(offsetof(Binding_Map_WE,Size)==0x10);static_assert(sizeof(Binding_Map_WE)==0x40);
// PerceptionParameterBindingsClass, 0x1408683e0; the complete 0x78-byte local.
struct Bindings_WE {void* Vtable;Binding_Map_WE Map;Word Value48;U32 Value50;U8 Pad54[4];void* Context;U32* First;U32* Last;Word State;};
static_assert(offsetof(Bindings_WE,Map)==8);static_assert(offsetof(Bindings_WE,Value48)==0x48);static_assert(offsetof(Bindings_WE,Value50)==0x50);static_assert(offsetof(Bindings_WE,Context)==0x58);static_assert(offsetof(Bindings_WE,First)==0x60);static_assert(offsetof(Bindings_WE,Last)==0x68);static_assert(offsetof(Bindings_WE,State)==0x70);static_assert(sizeof(Bindings_WE)==0x78);
struct Eval_Type_WE {U8 Pad0[0x4c];I32 Id;U8 Pad50[0x428];U32 Selector;};
static_assert(offsetof(Eval_Type_WE,Id)==0x4c);static_assert(offsetof(Eval_Type_WE,Selector)==0x478);
struct Evaluator_WE {U8 Pad0[0x98];Eval_Type_WE* Type;};static_assert(offsetof(Evaluator_WE,Type)==0x98);
struct Context_WE {U8 Pad0[0x40];void* Source;void* Extra;Eval_Type_WE* Type;};
static_assert(offsetof(Context_WE,Source)==0x40);static_assert(offsetof(Context_WE,Extra)==0x48);static_assert(offsetof(Context_WE,Type)==0x50);
struct Request_WE {void* Vtable;Binding_Map_WE Map;Word Value48;U32 Value50;U8 Pad54[4];Context_WE* Context;};
static_assert(offsetof(Request_WE,Map)==8);static_assert(offsetof(Request_WE,Value48)==0x48);static_assert(offsetof(Request_WE,Value50)==0x50);static_assert(offsetof(Request_WE,Context)==0x58);
void Append_WE(game_stl::Vector<U32>* v,const U32* value){if(v->Last==v->End)leaf::Insert_Dword_Reallocate_TA(v,v->Last,value);else{*v->Last=*value;++v->Last;}}
game_stl::Vector<U32>* Reset_Lua_Bit_Parameters_WE(const U32* value){auto* v=&engine::ai::Perception_Parameters(engine::ai::Perception_Parameter_List::Lua_Bit_Results);if(v->Last!=v->First)v->Last=v->First;Append_WE(v,value);return v;}
game_stl::Vector<U32>* Reset_Selector_WE(Word base,Word,const U32* value){auto* v=&engine::ai::Perception_Selector(base);if(v->Last!=v->First)v->Last=v->First;Append_WE(v,value);return v;}
void Setup_Bindings_WE(Bindings_WE* b,void* context,Word selector){leaf::Construct_Perception_Bindings_QF(b);auto* v=&engine::ai::Perception_Selector(selector);b->Context=context;b->First=v->First;b->Last=v->Last;b->State=0;}
// Signatures from call sites 0x140669f99, 0x14066a165/1dd/237 and
// 0x14066a179/1f1/24a: rcx receiver only for slots 8/5; rcx,rdx,r8 for slot 1; AL result.
bool Eval_Item_WE(void* item,Bindings_WE* bindings,double* output){void* evaluator=Slot_WE<void*(*)(void*)>(item,5)(item);return Slot_WE<bool(*)(void*,void*,double*)>(evaluator,1)(evaluator,bindings,output);}
}
namespace leaf {
void Update_Global_Movie_WE(){
 if(!engine::ui::Movie_UI_Scene<void*>())return;
 auto movie=[](){return *engine::video::Field<Movie_WE*,0x140b306d0>();};
 if(!movie() || !movie()->Crawl || !*engine::video::Field<Frame_WE*,0x140b30690>())return;
 I32 frame=(*engine::video::Field<Frame_WE*,0x140b30690>())->Number;
 if(Is_Enabled_SF(movie()->Crawl)){
  Forward_Flags_Tail_Entry(0,1,1,nullptr,nullptr);Update_Hero_Frame_UU(movie(),frame);
  if(engine::development::Background()) {
   static const bool capture = engine::development::Environment("EAW_FORK_CAPTURE_CRAWL") == "1";
   static int previous = -1;
   const int elapsed = frame - movie()->StartFrame;
   if(capture && elapsed != previous && (elapsed == 120 || elapsed == 420)) {
    std::fprintf(stderr,"Movie crawl: name=%s frame=%d\n",movie()->CrawlName.c_str(),frame);
    engine::graphics::Request_Development_Stage_Capture();
   }
   previous = elapsed;
  }
  if(movie()->EndFrame>=0 && movie()->EndFrame<=frame && movie()->Crawl && Is_Enabled_SF(movie()->Crawl))
   reimpl::original<void(*)(void*)>(0x1405dc490)(movie());
 }else if(movie()->StartFrame<=frame && movie()->Crawl && !Is_Enabled_SF(movie()->Crawl) && movie()->Crawl){
  // 0x1405db390's pass-through rdx is unused by its target 0x1405dafa0.
  reimpl::original<void(*)(void*,Word)>(0x1405db390)(movie()->Crawl,0);
 }
}
REIMPL_REPLACE(0x14044e2f0,leaf::Update_Global_Movie_WE);
void Print_Diagnostic_Items_WE(void* self){auto* s=static_cast<Diag_Wrapper_WE*>(self);
 for(auto** item=s->Data->First;item!=s->Data->Last;++item)Print_Diagnostic_Node_WB(statics::AI_Diagnostics_Manager(),*item);
}
REIMPL_REPLACE(0x1406111f0,leaf::Print_Diagnostic_Items_WE);
U32 Apply_Effect_By_Mode_WE(void* self,void* object,void* target){
 // Signature from call site 0x14070a35b: untouched entry rcx,rdx,r8; AL read.
 if(!Slot_WE<bool(*)(void*,void*,void*)>(self,5)(self,object,target))return 0;
 if(static_cast<Effect_WE*>(self)->Mode==1 && static_cast<Effect_Object_WE*>(object)->Marker!=-1){
  auto* owner=static_cast<Owner_Id_WE*>(Get_Cached_Owner_Value_KR(object));
  return Apply_Effect_To_Player_VY(self,object,::players::Native_Index_Lookup<void*(*)(void*,I32)>()(::players::Primary_Field<void>(),owner->Id));
 }
 return Apply_Type_Modifiers_WB(self,object,target);
}
REIMPL_REPLACE(0x14070a340,leaf::Apply_Effect_By_Mode_WE);
U8 Transfer_Type_Effects_WE(void* self,void* object,void* target,void* previous,void* next){
 if(!object || !target)return 0;
 if(object==target){if(static_cast<Effect_WE*>(self)->Mode!=1)return 0;U8 result=0;
  if(previous){result=static_cast<U8>(Remove_Type_Effects_WA(self,target,previous));Remove_Named_Object_Effect(self,target,target,1);}
  if(next){result|=static_cast<U8>(Apply_Effect_To_Player_VY(self,target,next));Apply_Named_Object_Effect(self,target,target,1,1);}return result;
 }
 auto* owner=::players::Native_Index_Lookup<void*(*)(void*,I32)>()(::players::Primary_Field<void>(),static_cast<Effect_Object_WE*>(object)->Owner);
 if(!owner || gameobject::Find_Chain_Object_With_Marker(static_cast<GameObjectClass*>(object))!=target)return 0;
 U8 result=0;
 // Signatures from 0x14070ab00/1c: rcx,rdx,r8 computed; AL read. Slots 31 and 30.
 if(owner==previous || !previous)result=Slot_WE<U8(*)(void*,void*,void*)>(self,31)(self,object,target);
 if(owner==next)result|=Slot_WE<U8(*)(void*,void*,void*)>(self,30)(self,object,target);
 return result;
}
REIMPL_REPLACE(0x14070aa20,leaf::Transfer_Type_Effects_WE);
void Colorize_Child_Materials_WE(void* self,const float* color){
 I32 count=static_cast<I32>(engine::graphics::Hierarchy_Count_As<Word>(self));
 for(I32 i=0;i<count;++i){void* child=Pair16_Value_At(self,i);if(!child)continue;
  // Signature from call sites 0x1402664ed/50f: rcx only, RAX list pointer, slot 4.
  auto has=[&](Word type){for(auto* n=Slot_WE<Type_Link_WE*(*)(void*)>(child,4)(child);n;n=n->Next)if(n==(type==0x140a12370?engine::graphics::Hierarchy_Type<Type_Link_WE>():(type==0x140a12540?engine::graphics::Mesh_Type<Type_Link_WE>():reimpl::at<Type_Link_WE>(type))))return true;return false;};
  bool material=has(0x140a12540);bool composite=has(0x140a12370);
  if(!material){if(composite)Colorize_Child_Materials_WE(child,color);continue;}
  auto* m=static_cast<Material_WE*>(child);I32 shaderCount=m->Count;float rgba[4]={color[0],color[1],color[2],1.0f};
  for(I32 j=0;j<shaderCount;++j){void* shader=m->Shaders[j].Shader;if(!shader)continue;
   // Signature from 0x14026658b: rcx shader,rdx string; EAX read; slot 17.
   I32 parameter=Slot_WE<I32(*)(void*,const char*)>(shader,17)(shader,engine::graphics::shader_names::Colorization);
   if(parameter!=-1){Clone_Material_Shader_OY(child,j);shader=m->Shaders[j].Shader;
    // Signature from 0x1402665ba: rcx,edx,r8=&rgba; no result consumed; slot 20.
    Slot_WE<void(*)(void*,I32,const float*)>(shader,20)(shader,parameter,rgba);
   }
  }
 }
}
REIMPL_REPLACE(0x140266480,leaf::Colorize_Child_Materials_WE);
U32 Evaluate_Selector_Ratio_WE(void* self,void* request,double* output,U32 numerator,U32 denominator){
 auto* r=static_cast<Request_WE*>(request);auto* s=static_cast<Evaluator_WE*>(self);void* source=r->Context->Source;U32 selector=s->Type->Selector;
 double a=0,b=0;auto* v=Reset_Selector_WE(0x140b39e50,0x1407f7800,&selector);Append_WE(v,&numerator);
 Bindings_WE first;Setup_Bindings_WE(&first,r->Context,0x140b39e50);
 if(!static_cast<U8>(Evaluate_Next_Token_OK(source,&first,&a))){Destroy_Perception_Bindings_VT(&first);return 0;}
 v=Reset_Selector_WE(0x140b39e70,0x1407f7b10,&selector);Append_WE(v,&denominator);
 Bindings_WE second;Setup_Bindings_WE(&second,r->Context,0x140b39e70);
 bool result=static_cast<U8>(Evaluate_Next_Token_OK(source,&second,&b))!=0;
 if(result){if(b==0){if(a!=0)result=false;else *output=0;}else *output=a/b;}
 Destroy_Perception_Bindings_VT(&second);Destroy_Perception_Bindings_VT(&first);return result?1u:0u;
}
REIMPL_REPLACE(0x14066a730,leaf::Evaluate_Selector_Ratio_WE);
U8 Evaluate_Context_Ratio_WE(void*,void* request,double* output,U8 alternate){auto* r=static_cast<Request_WE*>(request);
 U32 selector=r->Context->Type->Selector;auto* denominator=Reset_Selector_WE(0x140b3af68,0x1407fab00,&selector);
 Append_WE(denominator,reinterpret_cast<U32*>(&engine::ai::Perception_Token_Slot(alternate?0x140a43e14:0x140a43e18)));
 auto* numerator=Reset_Selector_WE(0x140b3af88,0x1407fae10,engine::ai::Perception_Token_Field<U32,0x140a43c58>());
 void* extra=r->Context->Extra;if(extra){
  // Signature from call site 0x14072e941: rcx receiver; RAX tested, slot 6.
  if(Slot_WE<Word(*)(void*)>(extra,6)(extra))Append_WE(numerator,engine::ai::Perception_Token_Field<U32,0x140a43e08>());
 }
 Append_WE(numerator,reinterpret_cast<U32*>(&engine::ai::Perception_Token_Slot(alternate?0x140a43e58:0x140a43e54)));
 if(!r->Context->Source)return 0;
 return static_cast<U8>(Evaluate_Ratio_WB(r->Context->Source,request,output,reinterpret_cast<const std::uint64_t*>(numerator),reinterpret_cast<const std::uint64_t*>(denominator)));
}
REIMPL_REPLACE(0x14072e7d0,leaf::Evaluate_Context_Ratio_WE);
bool Fraction_Equal_Evaluations_WE(void* self,void* request,double* output,U32 firstSelector,U32 secondSelector){auto* r=static_cast<Request_WE*>(request);
 auto* source=r->Context->Source;
 auto* items=Slot_WE<game_stl::Vector<void*>*(*)(void*)>(source,8)(source);
 Reset_Selector_WE(0x140b39f50,0x1407f74f0,engine::ai::Perception_Token_Field<U32,0x140a43dc4>());
 Reset_Selector_WE(0x140b39f70,0x1407f76b0,&firstSelector);Reset_Selector_WE(0x140b39f90,0x1407f7aa0,&secondSelector);
 *output=0;I32 matched=0;U32 i=0;
 if(items->Last!=items->First){do{
  Bindings_WE id;Setup_Bindings_WE(&id,r->Context,0x140b39f50);double value;
  if(!Eval_Item_WE(items->First[i],&id,&value)){Destroy_Perception_Bindings_VT(&id);return false;}
  if(static_cast<Evaluator_WE*>(self)->Type->Id==_mm_cvttsd_si32(_mm_set_sd(value))){
   Bindings_WE first;Setup_Bindings_WE(&first,r->Context,0x140b39f70);double a;
   if(!Eval_Item_WE(items->First[i],&first,&a)){Destroy_Perception_Bindings_VT(&first);Destroy_Perception_Bindings_VT(&id);return false;}
   Bindings_WE second;Setup_Bindings_WE(&second,r->Context,0x140b39f90);double b;
   if(!Eval_Item_WE(items->First[i],&second,&b)){Destroy_Perception_Bindings_VT(&second);Destroy_Perception_Bindings_VT(&first);Destroy_Perception_Bindings_VT(&id);return false;}
   if(a==b)*output=*output+1.0;++matched;Destroy_Perception_Bindings_VT(&second);Destroy_Perception_Bindings_VT(&first);
  }
  Destroy_Perception_Bindings_VT(&id);++i;
 }while(static_cast<Word>(i)<static_cast<Word>(items->Last-items->First));if(*output!=0)*output=*output/static_cast<double>(matched);}
 return true;
}
REIMPL_REPLACE(0x140669f60,leaf::Fraction_Equal_Evaluations_WE);
U8 Evaluate_Copied_Context_WE(void* self,void* request,U32 selector,U32 parameter,double* output){auto* s=static_cast<Evaluator_WE*>(self);auto* r=static_cast<Request_WE*>(request);
 if(!s->Type)return 0;void* source=r->Context->Source;if(!source)return 0;
 auto* v=Reset_Selector_WE(0x140b3aa00,0x1407f9d30,engine::ai::Perception_Token_Field<U32,0x140a43c70>());
 // Signature from 0x1406dc777: rcx self only, EAX result, slot 13.
 U32 id=Slot_WE<U32(*)(void*)>(self,13)(self);Append_WE(v,&id);Append_WE(v,&selector);
 Bindings_WE b;Setup_Bindings_WE(&b,r->Context,0x140b3aa00);
 if(&b.Map!=&r->Map){
  std::memcpy(b.Map.Flags,r->Map.Flags,8);
  // LEA rsp+0x50 is b.Map.Head, not b.Map (rsp+0x48).
  Assign_Binding_List_PH(&b.Map.Head,r->Map.Head->Next,r->Map.Head);
  Rehash_Integer_Table_KU(&b.Map,Bucket_Count_For_Size_JL(&b.Map,b.Map.Size));
 }
 b.Value48=r->Value48;b.Value50=r->Value50;double value=0;
 if(!static_cast<U8>(Evaluate_Next_Token_OK(source,&b,&value))){Destroy_Perception_Bindings_VT(&b);return 0;}
 U8 result=Evaluate_Normalized_WC(self,request,parameter,value,output);Destroy_Perception_Bindings_VT(&b);return result;
}
REIMPL_REPLACE(0x1406dc6b0,leaf::Evaluate_Copied_Context_WE);
}

#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/core/debug.hpp"
namespace {
struct Pointer_Dynamic_WE {void* Vtable;void** Data;I32 Count;U32 Capacity;};
static_assert(offsetof(Pointer_Dynamic_WE,Data)==8);static_assert(offsetof(Pointer_Dynamic_WE,Count)==0x10);static_assert(offsetof(Pointer_Dynamic_WE,Capacity)==0x14);
struct Positioned_WE {U8 Pad[0x78];float Position[3];};static_assert(offsetof(Positioned_WE,Position)==0x78);
struct Production_WE {U8 Pad[0xa0];Task_Type_WE* Type;U8 PadA8[0x31];U8 Selected;};
static_assert(offsetof(Production_WE,Type)==0xa0);static_assert(offsetof(Production_WE,Selected)==0xd9);
struct Production_Node_WE {void* Previous;Production_Node_WE* Next;void* Unknown;void* Listener;};
static_assert(offsetof(Production_Node_WE,Next)==8);static_assert(offsetof(Production_Node_WE,Listener)==0x18);
struct Production_List_WE {void* Unknown;Production_Node_WE Sentinel;};static_assert(offsetof(Production_List_WE,Sentinel)==8);
struct Production_Mode_WE {U8 Pad[0x40];Production_List_WE* List;};static_assert(offsetof(Production_Mode_WE,List)==0x40);
struct Production_State_WE {U8 Pad[0x50];Production_Mode_WE* Mode;};static_assert(offsetof(Production_State_WE,Mode)==0x50);
struct Production_Root_WE {U8 Pad[0x28];Production_State_WE* State;};static_assert(offsetof(Production_Root_WE,State)==0x28);
struct Mouse_Data_WE {game_stl::String Name;U32 Hash;};static_assert(offsetof(Mouse_Data_WE,Hash)==0x20);
struct Saved_Values_WE {U8 Pad[0x30];U8 Identity;U8 Pad31[0xf];game_stl::Vector<U32> Values;void* Lua;};
static_assert(offsetof(Saved_Values_WE,Identity)==0x30);static_assert(offsetof(Saved_Values_WE,Values)==0x40);static_assert(offsetof(Saved_Values_WE,Lua)==0x58);
}
namespace leaf {
void Sort_Dynamic_Objects_By_Distance_WE(void*,void* vector,void* origin){if(!origin)return;
 auto* v=static_cast<Pointer_Dynamic_WE*>(vector);float position[3];std::memcpy(position,static_cast<Positioned_WE*>(origin)->Position,12);
 game_stl::Vector<void*> copy{};I32 count=v->Count;
 if(count){if(static_cast<std::uint64_t>(static_cast<std::int64_t>(count))>0x1fffffffffffffff)Throw_Container_Length_RX();Reserve_Copy_Qword_Memcpy_LL_Entry(&copy,static_cast<std::uint64_t>(count));count=v->Count;}
 bool complete=true;
 for(I32 i=0;i<count;++i){void* item=v->Data[i];if(!item){complete=false;break;}if(copy.Last==copy.End)Insert_Qword_Vector_TB(&copy,copy.Last,reinterpret_cast<const std::uint64_t*>(&item));else *copy.Last++=item;count=v->Count;}
 if(complete && copy.First!=copy.Last){Sort_Objects_By_Distance_VV(copy.First,copy.Last,copy.Last-copy.First,position);v->Count=0;I32 used=0;
  for(auto** it=copy.First;it!=copy.Last;++it){void* item=*it;I32 capacity=static_cast<I32>(v->Capacity<<1)>>1;if(used>=capacity){I32 grow=capacity/10;if(grow<10)grow=10;Resize_Pointer_Vector_BV(v,static_cast<U32>(capacity+grow),0,1);}v->Data[v->Count]=item;++v->Count;used=v->Count;}
 }
 if(copy.First)game_stl::Deallocate_Bytes(copy.First,static_cast<Word>(copy.End-copy.First)*8);
}
REIMPL_REPLACE(0x1403fefc0,leaf::Sort_Dynamic_Objects_By_Distance_WE);
float Select_Production_Within_Budget_WE(void* self,float budget) {
    auto* root=static_cast<Production_Root_WE*>(Get_Target_Child_Value_UB(self));
    auto* list=root->State->Mode->List;
    // Borrow the queued tasks only for this refund. The recovered static
    // scratch vector and its CRT initialization guard have no native owner.
    std::vector<void*> candidates;
    for(auto* node=list->Sentinel.Next; node!=&list->Sentinel; node=node->Next) {
        if(!node->Listener) continue;
        auto* item=reinterpret_cast<Production_WE*>(static_cast<U8*>(node->Listener)-0x40);
        if(!item->Type || item->Type->Key!=self || !Has_Valid_Index_SA(item)) continue;
        const float cost=Get_Production_Cost_WC(item);
        if(cost>0 && budget>=cost) candidates.push_back(item);
    }
    if(candidates.size()>1) {
        const auto compare=reimpl::original<bool(*)(const void*,const void*)>(0x1405f83c0);
        Sort_Pointers_By_Callback_VP(candidates.data(),candidates.data()+candidates.size(),
                                     static_cast<std::int64_t>(candidates.size()),compare);
    }
    float total=0;
    for(void* item:candidates) {
        const float cost=Get_Production_Cost_WC(item);
        if(budget>=cost) {
            static_cast<Production_WE*>(item)->Selected=1;
            budget-=cost;
            total+=cost;
        }
    }
    if(engine::development::Background() && engine::development::Environment("EAW_FORK_CAMPAIGN_END")=="1") {
        std::fprintf(stderr,"Fork AI production refund: eligible=%zu spent=%.9g remaining=%.9g\n",
                     candidates.size(),total,budget);
        std::fflush(stderr);
    }
    return total;
}
REIMPL_REPLACE(0x1405f7d40,leaf::Select_Production_Within_Budget_WE);
U32 Load_Saved_Value_Vector_WE(void* self,void* context,void* reader){auto* s=static_cast<Saved_Values_WE*>(self);auto* r=static_cast<ChunkReaderClass*>(reader);U8 success=1;
 while(r->Open_Chunk()){switch(r->Cur_Chunk_Id()){
 case 0:success&=static_cast<U8>(Walk_Chunks_With_Callback_LF_Entry(self,context,reader));break;
 case 1:while(r->Open_Micro_Chunk()){if(r->Cur_Micro_Chunk_Id()==4){std::uint64_t saved=0;success&=static_cast<U8>(r->Read(&saved,8,nullptr));foundation::register_saved_identity(saved,reinterpret_cast<Word>(self?&s->Identity:nullptr));}r->Close_Micro_Chunk();}break;
 case 2:{s->Values.Last=s->Values.First;U8 valid=1;while(r->Open_Micro_Chunk()){if(r->Cur_Micro_Chunk_Id()==3){U32 value;valid&=static_cast<U8>(r->Read(&value,4,nullptr));if(valid)Append_WE(&s->Values,&value);}r->Close_Micro_Chunk();}success&=valid;break;}
 case 3:success&=Load_Lua_Value_VO(reader,&s->Lua,context);break;
 default:break;
 }r->Close_Chunk();}
 return success;
}
REIMPL_REPLACE(0x140512240,leaf::Load_Saved_Value_Vector_WE);
}

#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/statics/singletons.hpp"
#include <windows.h>
namespace {
struct Float_Key_WE {U8 Pad[0x28];float Key;};static_assert(offsetof(Float_Key_WE,Key)==0x28);
struct Sort_Record_WE {std::uint64_t Data[4];U32 Unknown20;float Key;};static_assert(offsetof(Sort_Record_WE,Key)==0x24);static_assert(sizeof(Sort_Record_WE)==0x28);
struct Pointer_Partition_WE {void** First;void** Last;};
struct Record_Partition_WE {Sort_Record_WE* First;Sort_Record_WE* Last;};
struct Team_Info_WE {void* Unknown;Pointer_Dynamic_WE Members;U8 Pad20[0x58];float Value;U8 Pad7C[0x19];U8 Special;};
static_assert(offsetof(Team_Info_WE,Members)==8);static_assert(offsetof(Team_Info_WE,Value)==0x78);static_assert(offsetof(Team_Info_WE,Special)==0x95);
struct Team_Type_WE {U8 Pad[0xa1];U8 Special;};static_assert(offsetof(Team_Type_WE,Special)==0xa1);
struct Team_Object_WE {U8 Pad0[0x38];U8 Generator[0x28];U8 Pad60[0x60];Team_Info_WE* Info;U8 PadC8[0x1d0];Team_Type_WE* Type;U8 Pad2A0[0x10];Team_Object_WE* Parent;U8 Pad2B8[0x7e];std::int8_t Marker;U8 Pad337[0x69];U8 Flags;};
static_assert(offsetof(Team_Object_WE,Generator)==0x38);static_assert(offsetof(Team_Object_WE,Info)==0xc0);static_assert(offsetof(Team_Object_WE,Type)==0x298);static_assert(offsetof(Team_Object_WE,Parent)==0x2b0);static_assert(offsetof(Team_Object_WE,Marker)==0x336);static_assert(offsetof(Team_Object_WE,Flags)==0x3a0);
struct Team_Owner_WE {U8 Pad0[0x18];U8 Listener[0x10];Team_Object_WE* Object;};static_assert(offsetof(Team_Owner_WE,Listener)==0x18);static_assert(offsetof(Team_Owner_WE,Object)==0x28);
struct Crawl_Node_WE {Crawl_Node_WE* Left;Crawl_Node_WE* Parent;Crawl_Node_WE* Right;U8 Color;U8 Nil;U8 Pad1A[6];I32 Key;U8 Pad24[4];void* Value;};
static_assert(offsetof(Crawl_Node_WE,Left)==0);static_assert(offsetof(Crawl_Node_WE,Parent)==8);static_assert(offsetof(Crawl_Node_WE,Right)==0x10);static_assert(offsetof(Crawl_Node_WE,Color)==0x18);static_assert(offsetof(Crawl_Node_WE,Nil)==0x19);static_assert(offsetof(Crawl_Node_WE,Key)==0x20);static_assert(offsetof(Crawl_Node_WE,Value)==0x28);static_assert(sizeof(Crawl_Node_WE)==0x30);
// Draw3DTextCrawlClass, RTTI vtable 0x1408a6818.
struct Crawl_WE {void* Vtable;U32 References;U8 PadC[4];U8 Record[0x50];void* Render;void* Texture;void* Transform;void* Unknown78;void* Auxiliary;void* Font;void* Unknown90;void* Unknown98;U8 Enabled;U8 PadA1[3];U32 Flags;I32 Index;float Pair[2];U8 PadB4[4];game_stl::String Name;Crawl_Node_WE* Head;Word Count;void* Current;U8 Active;};
static_assert(offsetof(Crawl_WE,References)==8);static_assert(offsetof(Crawl_WE,Record)==0x10);static_assert(offsetof(Crawl_WE,Render)==0x60);static_assert(offsetof(Crawl_WE,Texture)==0x68);static_assert(offsetof(Crawl_WE,Transform)==0x70);static_assert(offsetof(Crawl_WE,Unknown78)==0x78);static_assert(offsetof(Crawl_WE,Auxiliary)==0x80);static_assert(offsetof(Crawl_WE,Font)==0x88);static_assert(offsetof(Crawl_WE,Unknown90)==0x90);static_assert(offsetof(Crawl_WE,Unknown98)==0x98);static_assert(offsetof(Crawl_WE,Enabled)==0xa0);static_assert(offsetof(Crawl_WE,Flags)==0xa4);static_assert(offsetof(Crawl_WE,Index)==0xa8);static_assert(offsetof(Crawl_WE,Pair)==0xac);static_assert(offsetof(Crawl_WE,Name)==0xb8);static_assert(offsetof(Crawl_WE,Head)==0xd8);static_assert(offsetof(Crawl_WE,Count)==0xe0);static_assert(offsetof(Crawl_WE,Current)==0xe8);static_assert(offsetof(Crawl_WE,Active)==0xf0);
void Release_Crawl_Member_WE(void*& member){if(member){Slot_WE<void(*)(void*)>(member,1)(member);member=nullptr;}}
}
namespace leaf {
void Sort_Float_Key_Pointers_WE(void** first,void** last,std::int64_t ideal,U8 predicate){
 auto key=[](void* p){return static_cast<Float_Key_WE*>(p)->Key;};
 while(last-first>32){if(ideal<=0){
  auto sift=[&](std::int64_t start,std::int64_t count,void* value){auto hole=start;auto bottom=(count-1)>>1;while(hole<bottom){auto child=hole*2+1+static_cast<std::int64_t>(!(key(first[hole*2+1])>key(first[hole*2+2])));first[hole]=first[child];hole=child;}if(hole==bottom && !(count&1)){first[hole]=first[count-1];hole=count-1;}while(start<hole){auto parent=(hole-1)>>1;if(!(key(value)>key(first[parent])))break;first[hole]=first[parent];hole=parent;}first[hole]=value;};
  auto count=last-first;for(auto start=count/2;start>0;){--start;void* value=first[start];sift(start,count,value);}if(count<2)return;
  for(auto* end=last-1;end-first>=1;--end){void* value=*end;*end=*first;sift(0,end-first,value);}return;
 }
 Pointer_Partition_WE middle;Partition_Float_Pointers_LQ(&middle,first,last);ideal=(ideal>>1)+(ideal>>2);
 if(middle.First-first<last-middle.Last){Sort_Float_Key_Pointers_WE(first,middle.First,ideal,predicate);first=middle.Last;}else{Sort_Float_Key_Pointers_WE(middle.Last,last,ideal,predicate);last=middle.First;}
 }
 if(first==last)return;for(auto* current=first+1;current!=last;++current){void* value=*current;
 if(key(first[0])>key(value)){std::memmove(first+1,first,static_cast<std::size_t>(current-first)*8);*first=value;}
 else {auto* hole=current;while(key(hole[-1])>key(value)){*hole=hole[-1];--hole;}*hole=value;}
 }
}
REIMPL_REPLACE(0x140211290,leaf::Sort_Float_Key_Pointers_WE);
void Sort_Descending_Records_WE(void* begin,void* end,std::int64_t ideal,U8 predicate){auto* first=static_cast<Sort_Record_WE*>(begin);auto* last=static_cast<Sort_Record_WE*>(end);
 while(last-first>=33){if(ideal<=0){auto count=last-first;auto bottom=(count-1)>>1;
  for(auto start=count/2;start>0;){--start;Sort_Record_WE value=first[start];auto hole=start;while(hole<bottom){auto child=hole*2+1+static_cast<std::int64_t>(!(first[hole*2+2].Key>first[hole*2+1].Key));first[hole]=first[child];hole=child;}if(hole==bottom && !(count&1)){first[hole]=first[count-1];hole=count-1;}while(start<hole){auto parent=(hole-1)>>1;if(!(first[parent].Key>value.Key))break;first[hole]=first[parent];hole=parent;}first[hole]=value;}
  while(last-first>=2){Sort_Record_WE value=last[-1];last[-1]=first[0];--last;Sift_Float_Record_Heap_KS(first,0,static_cast<std::uint64_t>(last-first),&value);}return;
 }
 Record_Partition_WE middle;Partition_Descending_Records_PV(&middle,first,last,predicate);ideal=(ideal>>1)+(ideal>>2);
 if(middle.First-first<last-middle.Last){Sort_Descending_Records_WE(first,middle.First,ideal,predicate);first=middle.Last;}else{Sort_Descending_Records_WE(middle.Last,last,ideal,predicate);last=middle.First;}
 }
 if(first==last)return;for(auto* current=first+1;current!=last;++current){Sort_Record_WE value=*current;if(value.Key>first->Key){std::memmove(first+1,first,static_cast<std::size_t>(current-first)*sizeof(*first));*first=value;}
 else {auto* hole=current;while(value.Key>hole[-1].Key){*hole=hole[-1];--hole;}*hole=value;}}
}
REIMPL_REPLACE(0x140520740,leaf::Sort_Descending_Records_WE);
void Update_Fleet_From_Object_WE(void* self,void* object,void* target,U8 raid){Pointer_Dynamic_WE copy{};engine::modes::Install_Vector_Table(&copy,engine::modes::Vector_Kind::Object_Pointers);
 if(static_cast<Effect_Object_WE*>(object)->Marker==-1)Append_Contained_Objects_CF(object,&copy,0);
 else {auto* source=static_cast<Pointer_Dynamic_WE*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(object));if(&copy!=source){copy.Capacity=source->Capacity;I32 capacity=static_cast<I32>(copy.Capacity<<1)>>1;if(capacity){auto amount=static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity));Word bytes=amount>~Word(0)/8?~Word(0):amount*8;
   if(copy.Capacity&0x80000000u)copy.Data=static_cast<void**>(HeapAlloc(GetProcessHeap(),0,bytes));else copy.Data=reimpl::original<void**(*)(Word)>(0x140769c9c)(bytes);
   copy.Capacity=(copy.Capacity&0x80000000u)|(static_cast<U32>(capacity)&0x7fffffffu);
   for(I32 i=0;i<source->Count;++i)copy.Data[i]=source->Data[i];copy.Count=source->Count;
  }}
 }
 Update_Fleet_Widget_VZ(self,&copy,target,raid,0);engine::modes::Install_Vector_Table(&copy,engine::modes::Vector_Kind::Object_Pointers);
 if(copy.Data){if(copy.Capacity&0x80000000u)HeapFree(GetProcessHeap(),0,copy.Data);else game_stl::Game_Delete(copy.Data,0);}
}
REIMPL_REPLACE(0x1403df2e0,leaf::Update_Fleet_From_Object_WE);
void Attach_Team_Member_WE(void* self,void* owner,void* member){auto* s=static_cast<Team_Owner_WE*>(self);auto* source=static_cast<Team_Object_WE*>(owner);auto* item=static_cast<Team_Object_WE*>(member);
 if(!source || !item || s->Object!=source || (source->Flags&2) || !source->Info || (item->Flags&2))return;
 auto* info=source->Info;if(info->Members.Data){for(I32 i=0;i<info->Members.Count;++i)if(info->Members.Data[i]==item)return;}
 Dynamic_Vector_Add_Pointer(&info->Members,&item);(+[](void* receiver, void* linked) -> void { ::gameobject::Set_Linked_Object(static_cast<GameObjectClass*>(receiver), static_cast<GameObjectClass*>(linked)); })(item,source);Reveal_Unit_And_Team_VX(self,item,info);
 while(source->Parent && source->Parent->Marker!=-1){auto* parent=source->Parent;auto* parentInfo=parent->Info;parentInfo->Value=info->Value>parentInfo->Value?info->Value:parentInfo->Value;source=parent;info=parentInfo;}
 auto count=[](){return static_cast<I32>((*::players::Primary_Field<void**, 0x8>()) - (*::players::Primary_Field<void**>()));};
 for(I32 i=0;i<count();++i){void* player=::players::Native_Index_Lookup<void*(*)(void*,I32)>()(::players::Primary_Field<void>(),i);if(player)Notify_Owner_Visibility_VR(source,player);}
 if(item->Type->Special)info->Special=1;Attach_Signal_If_Present_QP(statics::Signal_Generator(),item->Generator,s->Listener,0x28);
}
REIMPL_REPLACE(0x140430d90,leaf::Attach_Team_Member_WE);
void* Construct_Text_Crawl_WE(void* self,void* cursor){return engine::text::Construct_Text_Crawl(self,cursor);}
REIMPL_REPLACE(0x1405d8b20,leaf::Construct_Text_Crawl_WE);
}

#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include <bit>
namespace {
struct Eval_Frame_WE {Binding_Map_WE Map;void* Source;void* Item;void* Extra;};
static_assert(offsetof(Eval_Frame_WE,Source)==0x40);static_assert(offsetof(Eval_Frame_WE,Item)==0x48);static_assert(offsetof(Eval_Frame_WE,Extra)==0x50);static_assert(sizeof(Eval_Frame_WE)==0x58);
void Construct_Inline_Bindings_WE(Bindings_WE* b){engine::ai::Install_Parameter_Bindings_Table(b);b->Map.Flags[0]=0;b->Map.Size=0;b->Map.Head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x20));b->Map.Head->Next=b->Map.Head;b->Map.Head->Prev=b->Map.Head;b->Map.Buckets.First=nullptr;b->Map.Buckets.Last=nullptr;b->Map.Buckets.End=nullptr;b->Map.Load=1.0f;b->Map.Mask=7;b->Map.Count=8;leaf::Assign_Qword_Storage_KO(&b->Map.Buckets,16,reinterpret_cast<Word>(b->Map.Head));b->Value48=0;b->Value50=0;b->State=0;}
struct Owner_Flags_WE {U8 Pad0[0x108];U8 Special;U8 Pad109[2];U8 Ignore;};static_assert(offsetof(Owner_Flags_WE,Special)==0x108);static_assert(offsetof(Owner_Flags_WE,Ignore)==0x10b);
struct Owner_State_WE {U8 Pad0[0x62];U8 Disabled;U8 Pad63[5];Owner_Flags_WE* Flags;U8 Pad70[0x2f0];void* Child;};static_assert(offsetof(Owner_State_WE,Disabled)==0x62);static_assert(offsetof(Owner_State_WE,Flags)==0x68);static_assert(offsetof(Owner_State_WE,Child)==0x360);
struct Target_Type_WE {U8 Pad0[0x2f4];I32 Index;U8 Pad2F8[0x5c];I32 Alias;};static_assert(offsetof(Target_Type_WE,Index)==0x2f4);static_assert(offsetof(Target_Type_WE,Alias)==0x354);
struct Target_WE {U8 Pad[0xb8];Target_Type_WE* Type;};static_assert(offsetof(Target_WE,Type)==0xb8);
struct Owner_Filter_WE {U8 Pad[0x108];Owner_State_WE* Owner;U8 Pad110[0x10];U8 AllowSpecial,AllowNormal;};static_assert(offsetof(Owner_Filter_WE,Owner)==0x108);static_assert(offsetof(Owner_Filter_WE,AllowSpecial)==0x120);static_assert(offsetof(Owner_Filter_WE,AllowNormal)==0x121);
struct Eval_Child_WE {U8 Pad[0x38];void* Source;};static_assert(offsetof(Eval_Child_WE,Source)==0x38);
struct Script_Context_WE {void** Vtable;U8 Pad8[8];Word Allocator;};static_assert(offsetof(Script_Context_WE,Allocator)==0x10);
struct Script_Request_WE {U8 Pad[0x38];Script_Context_WE* Context;};static_assert(offsetof(Script_Request_WE,Context)==0x38);
struct Lua_List_WE {void** Vtable;U8 Pad8[8];game_stl::Vector<void*> Values;};static_assert(offsetof(Lua_List_WE,Values)==0x10);
struct Lua_Bool_WE {void* Vtable;U32 References;U8 PadC[4];U8 Value;U8 Pad11[7];};static_assert(offsetof(Lua_Bool_WE,References)==8);static_assert(offsetof(Lua_Bool_WE,Value)==0x10);static_assert(sizeof(Lua_Bool_WE)==0x18);
struct Lua_Object_WE {U8 Pad[0xf8];U8 UserData;};static_assert(offsetof(Lua_Object_WE,UserData)==0xf8);
void Retain_WE(void* p){Slot_WE<void(*)(void*)>(p,0)(p);}void Release_WE(void* p){Slot_WE<void(*)(void*)>(p,1)(p);}
void Push_Lua_WE(Lua_List_WE* list,void* value){if(list->Values.Last==list->Values.End)leaf::Insert_Ref_Vector_TB(&list->Values,list->Values.Last,&value);else{*list->Values.Last=value;if(value)Retain_WE(value);++list->Values.Last;}}
struct Build_Player_WE {U8 Pad0[0x68];void* Key;float Budget;U8 Pad74[0x32c];void* Manager;};static_assert(offsetof(Build_Player_WE,Key)==0x68);static_assert(offsetof(Build_Player_WE,Budget)==0x70);static_assert(offsetof(Build_Player_WE,Manager)==0x3a0);
struct Build_Holder_WE {U8 Pad[0x28];Build_Player_WE* Player;};static_assert(offsetof(Build_Holder_WE,Player)==0x28);
struct Build_Flags_WE {U8 Pad0[0xa8];U8 FlagA8;U8 PadA9[0x27];U8 FlagD0;};static_assert(offsetof(Build_Flags_WE,FlagA8)==0xa8);static_assert(offsetof(Build_Flags_WE,FlagD0)==0xd0);
struct Build_Plan_WE {U8 Pad0[0x20];void* Owner;Build_Holder_WE* Holder;U8 Pad30[0x14];float Cost;U8 Pad48[8];Build_Flags_WE* Flags;U8 Pad58[0x78];void** Types;};static_assert(offsetof(Build_Plan_WE,Owner)==0x20);static_assert(offsetof(Build_Plan_WE,Holder)==0x28);static_assert(offsetof(Build_Plan_WE,Cost)==0x44);static_assert(offsetof(Build_Plan_WE,Flags)==0x50);static_assert(offsetof(Build_Plan_WE,Types)==0xd0);
struct Build_Owner_WE {U8 Pad0[0x58];void* Enabled;U8 Pad60[0x30];Production_Root_WE* Root;};static_assert(offsetof(Build_Owner_WE,Enabled)==0x58);static_assert(offsetof(Build_Owner_WE,Root)==0x90);
struct Build_Mode_WE {U8 Pad[0x38];void* Registry;};static_assert(offsetof(Build_Mode_WE,Registry)==0x38);
struct Producer_List_WE {U8 Pad[0x120];game_stl::Vector<void*> Producers;};static_assert(offsetof(Producer_List_WE,Producers)==0x120);
struct Build_Unit_WE {U8 Pad[0x298];void* Type;};static_assert(offsetof(Build_Unit_WE,Type)==0x298);
}
namespace leaf {
U8 Matches_Owner_Filter_WE(void* self,void* target){auto* s=static_cast<Owner_Filter_WE*>(self);auto* object=static_cast<Target_WE*>(target);
 if(leaf::Flag_Clear_And_Value_Positive_Entry(Get_Cached_Owner_Value_KR(target),s->Owner) || (object->Type->Index!=-1 && s->Owner->Flags->Ignore))return 1;
 if(! ::players::Control_Source_Present<bool, void*>(s->Owner) || s->Owner->Disabled){
  // Signature from 0x1403f27bc: rcx target, edx=3; RAX component, slot 2.
  void* component=Slot_WE<void*(*)(void*,U32)>(target,2)(target,3);
  if(!(reimpl::original<Word(*)(void*)>(0x1403f8b70)(component)&1))return s->AllowSpecial;
  if(leaf::Entry_Absent_Or_Sub_Flag_Set_W(Get_Cached_Owner_Value_KR(target)) && s->AllowSpecial)return 1;
  if(!leaf::Entry_Absent_Or_Sub_Flag_Set_W(Get_Cached_Owner_Value_KR(target)) && s->AllowNormal)return 1;return 0;
 }
 auto* child=static_cast<Eval_Child_WE*>(Find_Current_Global_Child_ST(s->Owner->Child,0));void* source=child->Source;Eval_Frame_WE frame;
 Construct_Hash_Map_U32_JL(&frame,reinterpret_cast<Word>(source));Insert_Evaluator_Alias_QQ(&frame,*engine::ai::Perception_Token_Field<I32,0x140a43c58>(),object->Type->Alias);frame.Extra=s->Owner;
 auto* v=Reset_Selector_WE(0x140b2eeb0,0x1407f0e70,engine::ai::Perception_Token_Field<U32,0x140a43c58>());Append_WE(v,engine::ai::Perception_Token_Field<U32,0x140a43dc4>());
 Bindings_WE b;Construct_Inline_Bindings_WE(&b);b.Context=&frame;b.First=v->First;b.Last=v->Last;double result=0;U8 answer=1;
 if(static_cast<U8>(Evaluate_Next_Token_OK(source,&b,&result))){auto* owner=static_cast<Owner_State_WE*>(::players::Native_Index_Lookup<void*(*)(void*,I32)>()(::players::Primary_Field<void>(),_mm_cvttsd_si32(_mm_set_sd(result))));if(!owner)answer=s->AllowSpecial;else answer=(owner->Flags->Special?s->AllowSpecial:s->AllowNormal)?1:0;}
 Destroy_Perception_Bindings_VT(&b);foundation::Destroy_Trivial_Hash_Map32(&frame);return answer;
}
REIMPL_REPLACE(0x1403f2510,leaf::Matches_Owner_Filter_WE);
void* Evaluate_Lua_Bit_Results_WE(void*,void*,void* wrapper,void* request,void* arguments){auto* r=static_cast<Script_Request_WE*>(request);double bits=0;Eval_Frame_WE frame;
 Construct_Hash_Map_U32_JL(&frame,r->Context->Allocator);
 // Signature from 0x14069b6be: rcx context only; RAX value, slot 5.
 void* value=Slot_WE<void*(*)(void*)>(r->Context,5)(r->Context);Lookup_Key_Ptr_Flag_Entry(&frame,*engine::ai::Perception_Token_Field<I32,0x140a43c58>(),value);
 frame.Extra=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(wrapper));frame.Item=r->Context;
 auto* v=Reset_Lua_Bit_Parameters_WE(engine::ai::Perception_Token_Field<U32,0x140a43c58>());
 // Signature from 0x14069b76a: rcx context only; RAX tested, slot 6.
 if(Slot_WE<Word(*)(void*)>(r->Context,6)(r->Context))Append_WE(v,engine::ai::Perception_Token_Field<U32,0x140a43e08>());Append_WE(v,engine::ai::Perception_Token_Field<U32,0x140a43ee4>());
 Bindings_WE b;Construct_Inline_Bindings_WE(&b);b.Context=&frame;b.First=v->First;b.Last=v->Last;
 auto count=[&](){return static_cast<I32>(statics::Vector_Size_Divided<0x28,0x28>(static_cast<const std::uint8_t*>(arguments)));};auto special=[&](I32 i){return engine::lua::Weighted_Type_List_Is_Special(arguments,i);};
 U32 objects=0;for(I32 i=0;i<count();++i){Word payload;U32 key;if(special(i)){payload=reinterpret_cast<Word>(statics::Record28_Field<0x8>(static_cast<const std::uint8_t*>(arguments),i));key=*engine::ai::Perception_Token_Field<U32,0x140a43c60>();}else{auto* obj=static_cast<Lua_Object_WE*>(statics::Record28_Field<0x18>(static_cast<const std::uint8_t*>(arguments),i));payload=reinterpret_cast<Word>(&obj->UserData);key=*engine::ai::Perception_Token_Field<U32,0x140a43c68>();++objects;}Add_Weighted_Lua_Value_TO(&b,key,std::bit_cast<double>(payload));}
 Evaluate_Next_Token_OK(reinterpret_cast<void*>(r->Context->Allocator),&b,&bits);U32 mask=static_cast<U32>(std::bit_cast<std::uint64_t>(bits));
 auto* list=reinterpret_cast<Lua_List_WE*>(luascript::Alloc_Lua_Table());U32 objectIndex=0;
 for(I32 i=0;i<count();++i){U32 index;if(special(i))index=objects++;else index=objectIndex++;
  auto* boolean=static_cast<Lua_Bool_WE*>(game_stl::Game_New(0x18));if(boolean){boolean->References=0;boolean->Value=static_cast<U8>((mask>>(index&31))&1);engine::lua::Initialize_Bool_Header(boolean);Retain_WE(boolean);}Push_Lua_WE(list,boolean);if(boolean)Release_WE(boolean);
 }
 Lua_List_WE* result=nullptr;if(list){result=reinterpret_cast<Lua_List_WE*>(luascript::Alloc_Lua_Table());Retain_WE(list);Push_Lua_WE(result,list);Release_WE(list);}
 Destroy_Perception_Bindings_VT(&b);foundation::Destroy_Trivial_Hash_Map32(&frame);return result;
}
REIMPL_REPLACE(0x14069b670,leaf::Evaluate_Lua_Bit_Results_WE);
float Score_Build_Plan_WE(void*,I32 index,void* plan){auto* s=static_cast<Build_Plan_WE*>(plan);void* type=s->Types[index];auto special=[&](){return leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x2a,-1);};
 if(!special() && (s->Flags->FlagD0 || s->Flags->FlagA8))return 0;
 float cost=special()?static_cast<float>(Scaled_Tactical_Cost_QB(type,s->Holder->Player)):Modified_Object_Cost_QL(s->Holder->Player->Manager,type);
 // comiss 0,cost; jae rejects <=0, but admits NaNs. The next ja also admits NaNs.
 if(0.0f>=cost)return (0x1.bc16d6p+59f);cost=cost+s->Cost;if(cost>s->Holder->Player->Budget)return (0x1.bc16d6p+59f);
 if(special()){if(!static_cast<Build_Owner_WE*>(s->Owner)->Enabled)return (0x1.bc16d6p+59f);bool found=false;void* key=s->Holder->Player->Key;
  auto* units=engine::ai::Selection_Cache_Buffer<game_stl::Vector<void*>>(engine::ai::Selection_Buffer::BuildObjects);for(U32 i=0;static_cast<Word>(i)<static_cast<Word>(units->Last-units->First);++i){auto* unit=static_cast<Build_Unit_WE*>(units->First[i]);if(unit){I32 count=static_cast<I32>(Production_Option_Count_BW(unit->Type,key));for(I32 j=0;j<count;++j)if(Production_Option_At_BW(unit->Type,key,j)==type){found=true;break;}}}if(found)return 1.0f;
 }else if(Can_Build_Type_VY(s->Holder->Player,type)){
  auto* root=static_cast<Build_Owner_WE*>(s->Owner)->Root;auto* mode=reinterpret_cast<Build_Mode_WE*>(root->State->Mode);auto* producers=static_cast<Producer_List_WE*>(mode->Registry);
  for(U32 i=0;static_cast<Word>(i)<static_cast<Word>(producers->Producers.Last-producers->Producers.First);++i)if(Can_Build_Type_VX(s->Holder->Player->Manager,type,producers->Producers.First[i],0))return 1.0f;
 }
 return (0x1.bc16d6p+59f);
}
REIMPL_REPLACE(0x140727d30,leaf::Score_Build_Plan_WE);
}

#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
namespace {
struct Move_Config_WE { U8 Pad0[0x48]; I32 Kind; U8 Pad4C[0xa0]; float Speed; };
static_assert(offsetof(Move_Config_WE,Kind)==0x48);
static_assert(offsetof(Move_Config_WE,Speed)==0xec);
struct Move_Type_WE { U8 Pad0[0xd5]; U8 Special; };
static_assert(offsetof(Move_Type_WE,Special)==0xd5);
struct Move_Mode_WE { U8 Pad0[0x63e]; U8 Predict; };
static_assert(offsetof(Move_Mode_WE,Predict)==0x63e);
struct Triple_WE { float X,Y,Z; };
struct Move_Object_WE { void* Vtable; U8 Pad8[0x10]; U8 Owner[0x60]; Triple_WE Position,Orientation; U8 Pad90[0x18]; Move_Config_WE* Config; U8 PadB0[0x1e8]; Move_Type_WE* Type; U8 Pad2A0[0x18]; Move_Mode_WE* Mode; U8 Pad2C0[0xe7]; U8 Disabled; };
static_assert(offsetof(Move_Object_WE,Owner)==0x18);
static_assert(offsetof(Move_Object_WE,Position)==0x78);
static_assert(offsetof(Move_Object_WE,Orientation)==0x84);
static_assert(offsetof(Move_Object_WE,Config)==0xa8);
static_assert(offsetof(Move_Object_WE,Type)==0x298);
static_assert(offsetof(Move_Object_WE,Mode)==0x2b8);
static_assert(offsetof(Move_Object_WE,Disabled)==0x3a7);
struct Mover_WE { void* Vtable; U8 Pad8[0x20]; Move_Object_WE* Object; };
static_assert(offsetof(Mover_WE,Object)==0x28);
struct Mode_Manager_WE { void* Vtable; U8 Pad8[0x10]; leaf_c::Entry72Owner* Entries; };
static_assert(offsetof(Mode_Manager_WE,Entries)==0x18);
struct Predicted_Path_WE { I32 Frame; U32 Padding; game_stl::Vector<Triple_WE> Positions; U8 Pad20[0x30]; U32 Mask; U8 Unknown54; U8 Building; };
static_assert(offsetof(Predicted_Path_WE,Frame)==0);
static_assert(offsetof(Predicted_Path_WE,Positions)==8);
static_assert(offsetof(Predicted_Path_WE,Mask)==0x50);
static_assert(offsetof(Predicted_Path_WE,Building)==0x55);
// Stack rbp-60..rbp+20; constructor 5c46a0 writes through +6d.
struct Route_Record_WE { game_stl::Vector<U8> Storage; U8 Member[0x68]; };
static_assert(offsetof(Route_Record_WE,Storage)==0);
static_assert(offsetof(Route_Record_WE,Member)==0x18);
static_assert(sizeof(Route_Record_WE)==0x80);
void Append_Position_WE(Predicted_Path_WE* p,const Triple_WE& value) {
 if(p->Positions.Last==p->Positions.End) leaf::Insert_Triple_Vector_TB(&p->Positions,p->Positions.Last,&value);
 else *p->Positions.Last++=value;
}
}
namespace leaf {
I32 Choose_Movement_Animation_WE(void* self,float* parameter,float* duration,U32* flags,float* frame) {
 auto* s=static_cast<Mover_WE*>(self);auto* config=s->Object->Config;void* type=s->Object->Type;
 float time=config->Speed;float speed=collision::Collision_Type_Speed(type,s->Object);  // rdx = Object (14062c44e)
 I32 previous=::gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(s->Object));bool force=false;
 // Signature from call site 14062c4ab: rcx=self, rdx is vtable scratch; xmm0 result.
 float rate=Slot_WE<float(*)(void*)>(self,92)(self);
 if(rate>0) {
  if(config->Kind==0x14) force=(time/rate)* (0x1.110a14p-5f)<*engine::config::Game_Constants_Field<float,0x1510>();
  else if(config->Kind==0x2a) {
   Triple_WE old=s->Object->Position,position=old;
   if(Locomotor_Parent_Offset_Position_OR(self,&position.X)) {
    float dy=old.Y-position.Y,dx=old.X-position.X,dz=old.Z-position.Z;
    float distance=foundation::Square_Root((dy*dy+dx*dx)+dz*dz);
    force=distance<(config->Speed*config->Speed)/(rate*2.0f);
   }
  }
 }
 I32 mode;float factor;bool flag=false,was43=false;
 if((time==0 && Object_Animation_Frame_Count_ML(s->Object,0x42)==0)||force) {mode=Get_Dominant_Relation_WC(s->Object);factor=1.0f;goto selected;}
 if(previous==0x42 && gameobject::Model_Flag_108(s->Object)) {flag=true;goto choose42;}
 if(previous==2 && gameobject::Model_Flag_108(s->Object)) goto choose2;
 was43=previous==0x43 && gameobject::Model_Flag_108(s->Object);
 flag=Is_Unit_Ability_Enabled_VU(s->Object,7,1);
 if(flag||was43) {
  mode=0x43;
  if(Object_Animation_Frame_Count_ML(s->Object,mode)) {factor=Acceleration_Time_PS(type,s->Object);goto scale;}
  flag=false;if(was43) goto choose2;
 }
choose42:
 if(!(speed* *engine::config::Game_Constants_Field<float,0x1504>()>time)&&!flag) goto choose2;
 if(!Object_Animation_Frame_Count_ML(s->Object,0x42)) goto choose2;
 mode=0x42;factor=Turn_Time_PS(type,s->Object);goto scale;
choose2:
 mode=2;factor=Movement_Time_Factor_PT(type,s->Object);
scale:
 factor=(config->Speed/speed)*factor;
selected:
 *duration=factor;
 if(reimpl::original<bool(*)(I32)>(0x14027b5e0)(previous)||Is_Special_Render_Mode_CO(previous)) {
  *flags=0xffff;*parameter=*engine::config::Game_Constants_Offset<float>(Is_Special_Surface_Type(mode)?0x1524:0x1520);
  I32 count=static_cast<I32>(Object_Animation_Frame_Count_ML(s->Object,mode));
  if(count>0) *frame=static_cast<float>(foundation::random_integer(engine::simulation::Random_State_Field<U32>(),0,count-1));
 } else if(reimpl::original<bool(*)(I32)>(0x14027b5e0)(mode)) {
  *flags=0;*parameter=*engine::config::Game_Constants_Offset<float>(Is_Special_Surface_Type(mode)?0x1514:0x1510);*frame=0;
 } else {
  *flags=((previous==2&&mode==0x42)||(previous==0x42&&mode==2))?reimpl::original<U32(*)(void*)>(0x140395680)(s->Object):0xffff;
  *parameter=((previous==0x43)!=(mode==0x43))?0.4f:0.2f;
  U32 a=Object_Animation_Frame_Count_ML(s->Object,previous),b=Object_Animation_Frame_Count_ML(s->Object,mode);
  float value=(::gameobject::Get_Unknown2A0_Float_Or_Minus_One(reinterpret_cast<GameObjectClass*>(s->Object))/static_cast<float>(a))*static_cast<float>(b);
  float maximum=static_cast<float>(b)-1.0f;*frame=value<0?0:(maximum<value?maximum:value);
 }
 if(*duration==0)*duration=0.01f;return mode;
}
REIMPL_REPLACE(0x14062c420,leaf::Choose_Movement_Animation_WE);
void Create_Predicted_Path_WE(void* self,void* object,void* route) {
 auto* o=static_cast<Move_Object_WE*>(object);if(!o||o->Disabled)return;
 auto* manager=*engine::modes::Manager_Field<Mode_Manager_WE*,0x38>();
 // Signature from call site 14053a947: rcx=manager; eax mode.
 I32 mode=manager?Slot_WE<I32(*)(void*)>(manager,28)(manager):*engine::modes::Manager_Field<I32,0x1c>();
 if(mode==2&&o->Type->Special){reimpl::original<void(*)(void*,void*)>(0x140539470)(self,object);return;}
 if(!o->Mode||!o->Mode->Predict)return;
 // Signature from call sites 14053a9aa/9bf: rcx object, edx=1; rcx component only (rdx vtable scratch).
 void* component=Slot_WE<void*(*)(void*,U32)>(object,2)(object,1);
 if(!component||!Slot_WE<bool(*)(void*)>(component,68)(component))return;
 auto* config=o->Config;I32 frame=*engine::simulation::Synchronizer_Field<I32,0x0>();Route_Record_WE record;
 leaf::Construct_Path_Cursor_T(&record,route);
 Triple_WE position=o->Position,orientation=o->Orientation;float speed=config->Speed;U8 created;
 auto* path=static_cast<Predicted_Path_WE*>(Ensure_Object_Mask_RG(self,object,&created));
 if(path) {
  U32 oldMask=path->Mask;U32 mask=static_cast<U32>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(1)));
  Reset_Id_Record(path);path->Building=1;path->Frame=frame;Append_Position_WE(path,position);
  Triple_WE nextPosition=position,nextOrientation=orientation;float nextSpeed=speed;U32 iteration=0;
  while(!leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(&record))) {
   // Signature from call site 14053ab5f: rcx component, rdx record, r8d frame, r9 position;
   // stack orientation, float speed, output position/orientation/speed pointers. AL success.
   using Step=bool(*)(void*,void*,I32,const Triple_WE*,const Triple_WE*,float,Triple_WE*,Triple_WE*,float*);
   if(!Slot_WE<Step>(component,59)(component,&record,frame,&position,&orientation,speed,&nextPosition,&nextOrientation,&nextSpeed)) {
    Remove_Waypoint_Entry_WA(self,object);goto cleanupPath;
   }
   Append_Position_WE(path,nextPosition);speed=nextSpeed;++frame;++iteration;position=nextPosition;orientation=nextOrientation;
   if(iteration>9000)break;
  }
  path->Mask=mask;path->Building=0;Mark_First_Entry_For_Each_Bit(self,oldMask);Mark_First_Entry_For_Each_Bit(self,mask);
  I32 index=Current_Pointer_Field_4C(::players::Primary_Field<void>());
  auto* found=leaf_c::Entry72_At((*engine::modes::Manager_Field<Mode_Manager_WE*,0x38>())->Entries,index);
  if(found)Set_Path_Display_Visible_UV(path,static_cast<U8>(Value_List_Contains(found,&o->Owner)));
 }
cleanupPath:
 reinterpret_cast<LocomotorSubObject*>(record.Member)->~LocomotorSubObject();
 if(record.Storage.First)game_stl::Deallocate_Bytes(record.Storage.First,static_cast<Word>(record.Storage.End-record.Storage.First)&~Word{7});
}
REIMPL_REPLACE(0x14053a900,leaf::Create_Predicted_Path_WE);
}

#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
namespace {
struct Sell_Type_WE { U8 Pad0[0x140]; game_stl::WString Name; };
static_assert(offsetof(Sell_Type_WE,Name)==0x140);
struct Sell_Producer_WE { void* Vtable; U8 Pad8[0x330]; U8 State; };
static_assert(offsetof(Sell_Producer_WE,State)==0x338);
struct Sell_Object_WE { U8 Pad0[0x298]; void* Type; U8 Pad2A0[0x10]; Sell_Producer_WE* Producer; U8 Pad2B8[0x74]; float Price; U8 Pad330[0x61]; U8 FirstState,SecondState; };
static_assert(offsetof(Sell_Object_WE,Type)==0x298);
static_assert(offsetof(Sell_Object_WE,Producer)==0x2b0);
static_assert(offsetof(Sell_Object_WE,Price)==0x32c);
static_assert(offsetof(Sell_Object_WE,FirstState)==0x391);
static_assert(offsetof(Sell_Object_WE,SecondState)==0x392);
struct Sell_Owner_WE { U8 Pad0[0x1000]; float Scale; U8 Pad1004[0x10cc]; void* Widget; };
static_assert(offsetof(Sell_Owner_WE,Scale)==0x1000);
static_assert(offsetof(Sell_Owner_WE,Widget)==0x20d0);
struct Font_Size_WE { U8 Pad0[0x10]; I32 Width; };
static_assert(offsetof(Font_Size_WE,Width)==0x10);
struct Widget_Font_WE { void* Vtable; Font_Size_WE* Metrics; U8 Pad10[0x30]; float Scale; };
static_assert(offsetof(Widget_Font_WE,Metrics)==8);
static_assert(offsetof(Widget_Font_WE,Scale)==0x40);
struct Widget_Extent_WE { U8 Pad0[0x14]; float Width; };
static_assert(offsetof(Widget_Extent_WE,Width)==0x14);
void Copy_Wide_WE(game_stl::WString& dst,const game_stl::WString* src) {
 if(&dst!=src)leaf::Assign_Wide_Text_TC(&dst,src->c_str(),src->Size);
}
}
namespace leaf {
void Update_Sell_Button_WE(void* self) {
 auto* s=static_cast<Sell_Owner_WE*>(self);if(!s->Widget)return;
 auto* object=reinterpret_cast<Sell_Object_WE*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(s->Widget),0));if(!object)return;
 game_stl::WString text{},label{},name{};text.Capacity=label.Capacity=name.Capacity=7;
 float color[4];Float4_Set_One(color);bool busy=false;
 if(!(object->FirstState==0xff&&object->SecondState==0xff)&&object->Producer&&object->Producer->State!=0xff) {
  // Signature from call site 140310f0c: rcx producer, edx=6, rax component.
  void* production=Slot_WE<void*(*)(void*,U32)>(object->Producer,2)(object->Producer,6);
  if(production)busy=Production_Contains_Type_CQ(production,object->Type);
 }
 void* texture;float temporary[4];
 if(busy) {
  GameObject_Get_Effective_Type_OV(object);
  Copy_Wide_WE(label,static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_PRODUCTION_IN_PROGRESS01")));
  Format_Wide_String_TZ(&text,L" %s ",label.c_str());
  texture=reimpl::original<void*(*)(void*)>(0x14034c0d0)(s->Widget);
  auto* result=engine::graphics::Color_Constructor<float*(*)(float*,I32,I32,I32,I32)>(temporary,128,128,128,255);
  std::memcpy(color,result,16);
 } else {
  auto* type=static_cast<Sell_Type_WE*>(GameObject_Get_Effective_Type_OV(object));
  I32 price=static_cast<I32>(Get_Type_Cost_VS(type,nullptr))/2;
  float amount=object->Price;
  if(amount>1.0f)price=Round_Float_To_Int(amount/2.0f);else if(amount>0)price=0;
  Copy_Wide_WE(label,static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_BUTTON_SELL")));
  Copy_Wide_WE(name,&type->Name);
  Format_Wide_String_TZ(&text,L" %s %s ($ %d) ",label.c_str(),name.c_str(),price);
  texture=(+[](void* receiver) -> void* { return static_cast<void*>(const_cast<char*>(::statics::String_Field_Or_Null<0x70>(reinterpret_cast<const std::uint8_t*>(receiver)))); })(s->Widget);
  auto* result=engine::graphics::Color_Constructor<float*(*)(float*,I32,I32,I32,I32)>(temporary,255,255,255,255);
  std::memcpy(color,result,16);
 }
 // Signatures from call sites 140311107 (rcx,rdx texture,r8d=0), 1121 (rcx,rdx text,r8b=1,r9d=0).
 Slot_WE<void(*)(void*,void*,U32)>(s->Widget,20)(s->Widget,texture,0);
 Slot_WE<void(*)(void*,void*,U8,U32)>(s->Widget,41)(s->Widget,&text,1,0);
 // Signature from call sites 140311133/1151: rcx widget, dl=1, rax font record.
 auto* font=Slot_WE<Widget_Font_WE*(*)(void*,U8)>(s->Widget,78)(s->Widget,1);I32 width=font->Metrics->Width;
 font=Slot_WE<Widget_Font_WE*(*)(void*,U8)>(s->Widget,78)(s->Widget,1);
 float extent=static_cast<float>(width)*(font->Scale*s->Scale);
 // Signature from call sites 140311172/1187: rcx widget only, rax extent.
 Slot_WE<Widget_Extent_WE*(*)(void*)>(s->Widget,76)(s->Widget)->Width=extent;
 Slot_WE<Widget_Extent_WE*(*)(void*)>(s->Widget,79)(s->Widget)->Width=extent;
 // Signature from call site 1403111e5: rcx, edx/r8d/r9d RGB, stack byte alpha, byte=1.
 using Color=void(*)(void*,I32,I32,I32,U8,U8);
 Slot_WE<Color>(s->Widget,37)(s->Widget,static_cast<I32>(color[0]*255.0f),static_cast<I32>(color[1]*255.0f),static_cast<I32>(color[2]*255.0f),static_cast<U8>(static_cast<I32>(color[3]*255.0f)),1);
 // Signature from call site 140311206: vtable saved before 34c5e0, rcx widget and rdx texture.
 auto set=Slot_WE<void(*)(void*,void*)>(s->Widget,23);
 void* image=reimpl::original<void*(*)(void*,U32)>(0x14034c5e0)(s->Widget,0);set(s->Widget,image);
 // Signature from call site 14031121a: rcx widget, edx zero-extended busy byte.
 Slot_WE<void(*)(void*,U32)>(s->Widget,16)(s->Widget,static_cast<U32>(busy));
 void* anchor=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x73));
 auto* point=reimpl::original<float*(*)(void*)>(0x14034c0b0)(anchor);float position[2]={point[0]-extent/2.0f,point[1]};
 // Signature from call site 140311264: rcx widget, rdx address of two floats.
 Slot_WE<void(*)(void*,float*)>(s->Widget,45)(s->Widget,position);

 game_stl::Tidy(&name);game_stl::Tidy(&label);game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x140310e40,leaf::Update_Sell_Button_WE);
}

#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/net/primary_network.hpp"
#include <cstdio>
namespace {
// The first seven lobby name temporaries are allocated as exactly 32 bytes.
void Lobby_Name_WE(game_stl::String& text,Word literal,Word length) {
 text.Pointer=static_cast<char*>(game_stl::Game_New(32));text.Size=length;text.Capacity=31;
 std::memcpy(text.Pointer,reimpl::at<char>(literal),length);text.Pointer[length]=0;
}
void Assign_Lobby_Name_WE(game_stl::String& text,Word literal,Word length) {
 text.Pointer=nullptr;text.Size=0;text.Capacity=15;leaf::Assign_String_TA(&text,reimpl::at<char>(literal),length);
}
}
namespace leaf {
void Initialize_Lan_Lobby_WE() {
 if(engine::ui::Menu_Dialogs().Lan_Lobby==1)return;
 // The mode owns a shutdown lease even if the UDP bind failed. Do not
 // publish a lobby or its broadcaster until a real transport is available.
 if(!*engine::net::Broadcaster_Field<U8>(0x150)) {
  auto port=*engine::application::Startup_Field<std::uint16_t >(&engine::application::Startup().Local_Port);if(!port)port=network_profile::Global().LANPort;
  if(!Initialize_Network_Mode_VW(1,port) || !net::Primary_Network_Initialized()) {
   std::fprintf(stderr,"LAN lobby could not start transport on port %u\n",unsigned(port));
   Shutdown_Network_Services_VU();
   return;
  }
 }
 void* dialogs=engine::ui::Primary_GUI_Field<void,0>();auto* window=reimpl::at<I32>(0x140a116b0);game_stl::String name;
 // RIP literals/global operands checked against next-instruction + displacement,
 // including 140815100 (single byte DB followed by NUL), callbacks and BSS globals.
 Lobby_Name_WE(name,0x140815108,20);
 *window=static_cast<I32>(Create_Named_Dialog_UZ(dialogs,&name,reimpl::at<void>(0x1400b1cd0),9,1,1.0f,1));game_stl::Tidy(&name);
 engine::ui::Mark_Dialog_Flag_F2(dialogs,*window);
 Lobby_Name_WE(name,0x140815120,17);Set_Named_Control_Text_UC(dialogs,*window,&name,player_profile::Field<void>(&PlayerProfileClass::Name));game_stl::Tidy(&name);
 game_stl::WString empty{};empty.Capacity=7;Assign_Wide_Text_TC(&empty,reimpl::at<wchar_t>(0x1407ff7e8),0);
 Lobby_Name_WE(name,0x140815138,17);Set_Named_Control_Text_UC(dialogs,*window,&name,&empty);game_stl::Tidy(&name);game_stl::Tidy(&empty);
 Lobby_Name_WE(name,0x140815150,17);engine::ui::Set_Named_Control_Active_By_Id(dialogs,*window,&name,0);game_stl::Tidy(&name);
 Lobby_Name_WE(name,0x1407ffb28,23);Set_Gadget_Visible_NY(dialogs,*window,reinterpret_cast<const std::string*>(&name),0);game_stl::Tidy(&name);
 Lobby_Name_WE(name,0x140815120,17);engine::ui::Set_Named_Control_Text_Limit(dialogs,*window,&name,20);game_stl::Tidy(&name);
 Lobby_Name_WE(name,0x140815138,17);engine::ui::Set_Named_Control_Text_Limit(dialogs,*window,&name,128);game_stl::Tidy(&name);
 auto* first=player_profile::Field<game_stl::WString>(&PlayerProfileClass::Name);auto* second=reimpl::at<game_stl::WString>(0x140a116d0);
 bool equal=first->Size==second->Size;
 if(equal)for(Word i=0;i<first->Size;++i)if(first->c_str()[i]!=second->c_str()[i]){equal=false;break;}
 Assign_Lobby_Name_WE(name,equal?0x140815120:0x140815138,17);Select_Named_Gadget_PC(dialogs,*window,&name,1);game_stl::Tidy(&name);
 void* network=engine::net::Broadcaster_Field<void>(0x0);
 if(!*engine::net::Broadcaster_Field<U8>(0x150)) {
  U32 kind=*engine::application::Startup_Field<U32>(&engine::application::Startup().XML_Checksum);Initialize_Broadcaster_UT(network,0,kind,kind);
  auto extra=*engine::application::Startup_Field<std::uint16_t >(&engine::application::Startup().Broadcast2);if(extra)reimpl::original<void(*)(void*,std::uint16_t)>(0x140333350)(network,extra);
  extra=*engine::application::Startup_Field<std::uint16_t >(&engine::application::Startup().Broadcast3);if(extra)reimpl::original<void(*)(void*,std::uint16_t)>(0x140333350)(network,extra);
  extra=*engine::application::Startup_Field<std::uint16_t >(&engine::application::Startup().Broadcast4);if(extra)reimpl::original<void(*)(void*,std::uint16_t)>(0x140333350)(network,extra);
 }
 for(I32 i=0;i<9;++i) {
  const float* source=static_cast<const float*>(players::Lookup_Color(i));float color[4];Copy_Float4(color,source);
  game_stl::String ansi;const char* literal=reimpl::at<char>(0x140815100);Assign_Lobby_Name_WE(ansi,0x140815100,std::strlen(literal));
  game_stl::WString wide;Convert_Ansi_Wide_UC(&wide,&ansi);game_stl::Tidy(&ansi);
  Assign_Lobby_Name_WE(name,0x140815168,20);
  engine::ui::Add_Named_Combobox_Item(dialogs,*window,&name,&wide,i,color,color,0,0);
  game_stl::Tidy(&name);game_stl::Tidy(&wide);
 }
 U32 selected=*player_profile::Field<U32>(&PlayerProfileClass::Color);Assign_Lobby_Name_WE(name,0x140815168,20);
 engine::ui::Select_Named_Combobox_Item(dialogs,*window,&name,selected);game_stl::Tidy(&name);
 Set_Lan_Player_Callback(network,reinterpret_cast<void(*)(void*)>(reimpl::at<void>(0x1400b2a50)));
 reimpl::original<void(*)(void*,void*)>(0x1403365a0)(network,reimpl::at<void>(0x1400b2fa0));
 reimpl::original<void(*)(void*,void*)>(0x1403364b0)(network,reimpl::at<void>(0x1400b3360));
 reimpl::original<void(*)(void*,void*)>(0x140336560)(network,reimpl::at<void>(0x1400b3950));
 reimpl::original<void(*)(void*,void*)>(0x140336570)(network,reimpl::at<void>(0x1400b3950));
 reimpl::original<void(*)(void*,void*)>(0x140336590)(network,reimpl::at<void>(0x1400b3830));
 reimpl::original<void(*)(void*,void*)>(0x140336550)(network,reimpl::at<void>(0x1400b3950));
 Reset_Game_List_View(1);engine::ui::Menu_Dialogs().Lan_Lobby=1;
}
REIMPL_REPLACE(0x1400b1240,leaf::Initialize_Lan_Lobby_WE);
}

namespace engine::ai {
bool Galactic_Player_Callback_669f30(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Maximum_Default_Evaluations_WE(p,in,const_cast<double*>(out)))!=0;}
}
