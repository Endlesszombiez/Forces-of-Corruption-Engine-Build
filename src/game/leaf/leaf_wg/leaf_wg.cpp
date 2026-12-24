#include "game/modes/collision_grid.hpp"
#include "game/ai/perception_selectors.hpp"
#include "game/signals/visibility_data.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/gameobject/team_types.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/collision/collision_common.hpp"
#include "game/ui/deferred_dialog.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/players/control_source_query.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/foundation/campaign_record.hpp"
#include "game/statics/static_templates.hpp"
#include "game/collision/static_query_storage.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/audio/music_database.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/localization/database.hpp"
#include "game/xml/document.hpp"
#include "game/players/registry_access.hpp"
#include "game/net/float_quantizer.hpp"
// Recovered leaf_wg routines. Descriptive names are original-name unknown.
#include "core/hook.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstring>
#include <intrin.h>
namespace {
// Layouts from the corresponding instructions, with only accessed members.
struct Lobby { char Pad0[0x168]; void* LocalId; char Pad170[0xe4]; std::uint32_t State; char Pad258[0xef]; std::uint8_t Changed; };
static_assert(offsetof(Lobby,LocalId)==0x168); static_assert(offsetof(Lobby,State)==0x254); static_assert(offsetof(Lobby,Changed)==0x347);
struct LobbyEvent { char Pad0[8]; std::uint64_t Id; char Pad10[8]; std::uint32_t Kind; };
static_assert(offsetof(LobbyEvent,Id)==8); static_assert(offsetof(LobbyEvent,Kind)==0x18);
// AIDiagnosticsClass, RTTI at 0x1408a8ac8.
struct Diagnostics { void* Vtable; void* Owner; void* First; void* Second; };
static_assert(offsetof(Diagnostics,First)==0x10); static_assert(offsetof(Diagnostics,Second)==0x18);
struct NamedAbility { void* Vtable; char Pad8[0x10]; game_stl::String Name; };
static_assert(offsetof(NamedAbility,Name)==0x18);
struct AbilityObject { char Pad0[0x100]; void* Abilities; };
static_assert(offsetof(AbilityObject,Abilities)==0x100);
struct Mode { char Pad0[0x18]; void* Registry; };
static_assert(offsetof(Mode,Registry)==0x18);
struct IdEntry { char Pad0[0x10]; std::uint32_t Id; };
static_assert(offsetof(IdEntry,Id)==0x10);
struct EntryList { IdEntry** First; std::uint64_t Count; };
static_assert(offsetof(EntryList,Count)==8);
struct TypeNode { void* Unused; TypeNode* Base; };
static_assert(offsetof(TypeNode,Base)==8);
struct EvaluationEvent { void* Vtable; std::uint32_t Mask; std::uint32_t PadC; void* Object; };
static_assert(offsetof(EvaluationEvent,Mask)==8); static_assert(offsetof(EvaluationEvent,Object)==0x10);
struct EvaluationListener { char Pad0[0x10]; std::uint8_t Active; char Pad11[7]; double Time; std::uint32_t Mask; };
static_assert(offsetof(EvaluationListener,Active)==0x10); static_assert(offsetof(EvaluationListener,Time)==0x18); static_assert(offsetof(EvaluationListener,Mask)==0x20);
struct DiagnosticOwner { char Pad0[0x68]; game_stl::Vector<void*> Items; };
static_assert(offsetof(DiagnosticOwner,Items)==0x68);
struct Curve { game_stl::Vector<std::uint64_t> Keys; std::uint64_t Setting18; std::uint64_t Setting20; std::uint32_t Setting28; float Samples[32]; };
static_assert(offsetof(Curve,Setting18)==0x18); static_assert(offsetof(Curve,Setting20)==0x20); static_assert(offsetof(Curve,Setting28)==0x28); static_assert(offsetof(Curve,Samples)==0x2c);
// Lazy diagnostics initialization and singleton registration, as in the original.
void* Diagnostics_Manager_WG() { return engine::ai::Get_Diagnostics_Manager(); }
}
namespace leaf {
std::uint32_t Evaluate_Weighted_Output_WG(void* self,void* input,double* output) { return Evaluate_Weighted_Group_WA(self,input,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d0c>(),output); }
REIMPL_REPLACE(0x1406db250,leaf::Evaluate_Weighted_Output_WG);
bool Average_Default_Entries_WG(void* self,void* source,double* output) { return Average_Owner_Entries_VZ(self,source,output,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d00>()); }
REIMPL_REPLACE(0x1406682b0,leaf::Average_Default_Entries_WG);
// Both tail targets return void. Registered as the callback by 0x14006ca10.
void Handle_Lobby_Membership_WG(void* self,void* event) {
 auto* s=static_cast<Lobby*>(self); auto* e=static_cast<LobbyEvent*>(event); s->Changed=1;
 if(e->Kind>1) { if(e->Id==reinterpret_cast<std::uint64_t>(s->LocalId)){s->State=2;return;} if(s->State==7)Remove_Lobby_Player_UP(s,reinterpret_cast<void*>(e->Id)); }
 else if(e->Kind==1 && s->State==7) Add_Steam_Lobby_Player_VY(s,e->Id);
}
REIMPL_REPLACE(0x1400726d0,leaf::Handle_Lobby_Membership_WG);
std::uintptr_t Destroy_AI_Diagnostics_WG(void* self,std::uintptr_t,std::uintptr_t,std::uintptr_t) {
 auto* s=static_cast<Diagnostics*>(self); engine::ai::Install_Diagnostics_Table(s); Remove_Diagnostics_Node_VX(Diagnostics_Manager_WG(),s);
 if(s->First) { // signature from call site 0x1405f6574: rcx receiver, edx=1.
  (*reinterpret_cast<void*(***)(void*,std::uint32_t)>(s->First))[1](s->First,1); s->First=nullptr;
 }
 if(s->Second) { // signature from call site 0x1405f6590: tail rax; rdx/r8/r9 volatile after preceding call, don't-care per rule 9.
  using Fn=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
  return (*reinterpret_cast<Fn**>(s->Second))[1](s->Second,0,0,0);
 }
 return 0;
}
REIMPL_REPLACE(0x1405f6540,leaf::Destroy_AI_Diagnostics_WG);
void Play_Music_Name_WG(const char* name) {
 game_stl::String text{}; text.Capacity=15; Assign_String_TA(&text,name,std::strlen(name));
 Play_Named_Music_Event_UR(audio::Music_Field<void,0x0>(),&text,0,0,0); game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x140105c90,leaf::Play_Music_Name_WG);
void Disable_Named_Ability_WG(void* self,void* object) {
 auto* s=static_cast<NamedAbility*>(self); auto* o=static_cast<AbilityObject*>(object); if(!o || !o->Abilities)return;
 auto* list=static_cast<EntryList*>(Find_Crc_Keyed_Entry(o->Abilities,*reinterpret_cast<const std::string*>(&s->Name)));
 void* target=nullptr;
 if(list->Count) target=collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode*,0x38>())->Registry,(*list->First)->Id);
 if(!Is_Unit_Ability_Enabled_VU(o,0x25,1)) { // signature from call site 0x1406f5d3a: rcx self, rdx object, r8 target; result ignored.
  using Fn=void(*)(void*,void*,void*); (*reinterpret_cast<Fn**>(s))[0xf8/8](s,o,target);
 }
}
REIMPL_REPLACE(0x1406f5cc0,leaf::Disable_Named_Ability_WG);
void Handle_Evaluation_Event_WG(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,void* event) {
 if(!event)return; auto* e=static_cast<EvaluationEvent*>(event); auto* s=static_cast<EvaluationListener*>(self);
 // signature from call site 0x140661a6f: rcx receiver; entry rdx/r8/r9 remain defined and are forwarded; full rax type chain.
 using Fn=TypeNode*(*)(void*,std::uintptr_t,std::uintptr_t,void*); auto* type=(*reinterpret_cast<Fn**>(e))[0](e,pass_rdx,pass_r8,event);
 for(;type;type=type->Base)if(type==engine::signals::Visibility_Data_Type()) {
  auto* owner=reinterpret_cast<char*>(s)-0xb0;
  if((e->Mask&s->Mask)==s->Mask){Refresh_Evaluation_Cache_VZ(owner,e->Object);s->Active=1;}
  else if(s->Active){Refresh_Evaluation_Cache_VZ(owner,e->Object);s->Active=0;s->Time=static_cast<double>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());} return;
 }
}
REIMPL_REPLACE(0x140661a50,leaf::Handle_Evaluation_Event_WG);
std::uintptr_t Open_Mouse_Preview_WG() {
 auto* open=reimpl::at<std::uint8_t>(0x140a6200c); if(*open==1)return 0;
 game_stl::String name{}; name.Pointer=static_cast<char*>(game_stl::Game_New(0x30));name.Size=0x20;name.Capacity=0x2f;
 std::memcpy(name.Pointer,"IDD_MOUSE_POINTER_PREVIEW_DIALOG",0x20); name.Pointer[0x20]=0;
 *reimpl::at<std::uint32_t>(0x140a118ec)=Create_Named_Dialog_UZ(engine::ui::Primary_GUI_Field<void,0>(),&name,reimpl::at<void>(0x1400c7000),0,1,::engine::constants::Scalar_One,1);
 game_stl::Tidy(&name); if(*reimpl::at<std::int32_t>(0x140a118ec)==-1){*open=0;return 0;}
 *open=1;*reimpl::at<std::int32_t>(0x140a118f0)=-1;Populate_Mouse_Pointer_List_UH();return Select_Cursor_PO(engine::input::Get_Cursor_Manager(),0,0);
}
REIMPL_REPLACE(0x1400c6e80,leaf::Open_Mouse_Preview_WG);
void Set_Revert_Countdown_WG(float seconds) {
 game_stl::WString text{};text.Capacity=7;auto* localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_REVERTING_IN_X_SECONDS"));
 Format_Wide_String_TZ(&text,localized->c_str(),_mm_cvtt_ss2si(_mm_set_ss(seconds+0.5f)));
 game_stl::String name{};name.Pointer=static_cast<char*>(game_stl::Game_New(0x20));name.Size=0x16;name.Capacity=0x1f;std::memcpy(name.Pointer,"IDC_USER_TEXT_STRING_2",0x16);name.Pointer[0x16]=0;
 Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Deferred_Dialog().Id,reinterpret_cast<const std::string*>(&name),&text);
 game_stl::Tidy(&name);game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x14012ad20,leaf::Set_Revert_Countdown_WG);
void Print_Owner_Diagnostics_WG(void* self) {
 auto* s=static_cast<Diagnostics*>(self);auto* owner=static_cast<DiagnosticOwner*>(s->Owner);
 if(static_cast<std::uint32_t>(owner->Items.size())==0)return;
 std::uint32_t index=0;do {
  void* item=index<static_cast<std::uint32_t>(owner->Items.size())?owner->Items.First[index]:nullptr;
  // signature from call sites 0x1405f6d54 / 0x1405f6de3: rcx only, acquire/release slots 0/1, no result read.
  using Fn=void(*)(void*);if(item)(*reinterpret_cast<Fn**>(item))[0](item);
  struct Item_Guard{void* Item;~Item_Guard(){if(Item)(*reinterpret_cast<Fn**>(Item))[1](Item);}} item_guard{item};
  void* node=item?static_cast<char*>(item)+0x38:nullptr;
  Print_Diagnostic_Node_WB(engine::ai::Get_Diagnostics_Manager(),node);if(item)(*reinterpret_cast<Fn**>(item))[1](item);item_guard.Item=nullptr;
  owner=static_cast<DiagnosticOwner*>(s->Owner);++index;
 }while(index<static_cast<std::uint32_t>(owner->Items.size()));
}
REIMPL_REPLACE(0x1405f6cf0,leaf::Print_Owner_Diagnostics_WG);
void* Merge_Curve_Keys_WG(void* self,void* output,void* source) {
 auto* s=static_cast<Curve*>(self);auto* src=static_cast<Curve*>(source);
 s->Setting18=src->Setting18;s->Setting20=src->Setting20;s->Setting28=src->Setting28;s->Keys.Last=s->Keys.First;Sample_Float_Curve_KV(s,s->Samples,32);
 if(src->Keys.size()!=0){std::uint32_t i=0;do {std::uint64_t value=src->Keys.First[static_cast<std::int32_t>(i)];if(s->Keys.Last==s->Keys.End)Insert_Qword_Reallocate_SS(s,s->Keys.Last,&value);else *s->Keys.Last++=value;
 Sort_Ascending_Key_Pairs_VQ(s->Keys.First,s->Keys.Last,static_cast<std::int64_t>(s->Keys.size()),0);Sample_Float_Curve_KV(s,s->Samples,32);++i;
 }while(i<src->Keys.size());}
 Copy_Double_Vector_Record(output,s);if(src->Keys.First)game_stl::Free_Storage(&src->Keys);return output;
}
REIMPL_REPLACE(0x14016f230,leaf::Merge_Curve_Keys_WG);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_jd/leaf_api_jd.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_api.hpp"
namespace {
struct Waypoints { char Pad0[0x50];game_stl::Vector<void*> Items; };
static_assert(offsetof(Waypoints,Items)==0x50);
struct ColliderType { char Pad0[0x54];std::uint8_t Static; };
static_assert(offsetof(ColliderType,Static)==0x54);
struct Collider {char Pad0[0x298];ColliderType* Type;};static_assert(offsetof(Collider,Type)==0x298);
struct ProposedOwner {char Pad0[0x190]; char DiagnosticsNode;};static_assert(offsetof(ProposedOwner,DiagnosticsNode)==0x190);
// AIProposedSetNodeClass at 0x1408bf610.
struct ProposedNode {void* Vtable;void* Owner;std::uint64_t Untouched;game_stl::Vector<void*> Items;};
static_assert(offsetof(ProposedNode,Owner)==8);static_assert(offsetof(ProposedNode,Items)==0x18);static_assert(sizeof(ProposedNode)==0x30);
struct ProposedSet {void* Vtable;game_stl::Vector<void*> Items;void* Diagnostic;ProposedOwner* Owner;};
static_assert(offsetof(ProposedSet,Items)==8);static_assert(offsetof(ProposedSet,Diagnostic)==0x20);static_assert(offsetof(ProposedSet,Owner)==0x28);
struct TargetData {char Pad0[0x28];void* Group;std::uint32_t Pad30;std::uint32_t Index;};
static_assert(offsetof(TargetData,Group)==0x28);static_assert(offsetof(TargetData,Index)==0x34);
struct TargetGroup {char Pad0[0x30];void* Entries;};static_assert(offsetof(TargetGroup,Entries)==0x30);
struct TargetOwner {char Pad0[0x28];TargetData* Data;};static_assert(offsetof(TargetOwner,Data)==0x28);
struct TargetSet {void* Vtable;TargetOwner* Owner;game_stl::Vector<void*> Items;};
static_assert(offsetof(TargetSet,Owner)==8);static_assert(offsetof(TargetSet,Items)==0x10);
// AITargetPerceptionNodeClass, two vptrs at 0 / 8 (RTTI confirms both).
struct TargetNode {void* Primary;void* Secondary;void* Zero10;void* Owner;void* Target;game_stl::Vector<void*> Items;};
static_assert(offsetof(TargetNode,Secondary)==8);static_assert(offsetof(TargetNode,Zero10)==0x10);static_assert(offsetof(TargetNode,Owner)==0x18);static_assert(offsetof(TargetNode,Target)==0x20);static_assert(offsetof(TargetNode,Items)==0x28);static_assert(sizeof(TargetNode)==0x40);
struct EvalHost {char Pad0[0x40];void* Evaluator;void* Condition;};static_assert(offsetof(EvalHost,Evaluator)==0x40);static_assert(offsetof(EvalHost,Condition)==0x48);
struct EvalRequest {char Pad0[0x58];EvalHost* Host;};static_assert(offsetof(EvalRequest,Host)==0x58);
struct EvalObject {void* Vtable;char Pad8[0x90];void* Enabled;};static_assert(offsetof(EvalObject,Enabled)==0x98);
// Stack frame rsp+40..b8: constructor's 0x58-byte bindings plus request and range.
struct EvalContext {char Bindings[0x58];void* Host;std::uint32_t* First;std::uint32_t* Last;std::uint64_t Zero;};
static_assert(offsetof(EvalContext,Host)==0x58);static_assert(offsetof(EvalContext,First)==0x60);static_assert(offsetof(EvalContext,Last)==0x68);static_assert(offsetof(EvalContext,Zero)==0x70);static_assert(sizeof(EvalContext)==0x78);
void Guard_WG(std::uintptr_t guard,std::uintptr_t destroy) {
 auto** tls=reinterpret_cast<char**>(__readgsqword(0x58));auto* epoch=reinterpret_cast<std::int32_t*>(tls[*reimpl::at<std::uint32_t>(0x140b3b9a0)]+0xd4);
 if(*reimpl::at<std::int32_t>(guard)>*epoch){reimpl::call<void>(0x14076a054,reimpl::at<void>(guard));if(*reimpl::at<std::int32_t>(guard)==-1){reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(destroy));reimpl::call<void>(0x140769ff4,reimpl::at<void>(guard));}}
}
void Append_Dword_WG(game_stl::Vector<std::uint32_t>* v,const std::uint32_t* value) {if(v->Last==v->End)leaf::Insert_Dword_Reallocate_TA(v,v->Last,value);else *v->Last++=*value;}
}
namespace leaf {
std::uint32_t Load_Waypoint_Collections_WG(void* self,void* input) {
 Clear_Waypoint_Collections_VV(self);auto* reader=static_cast<ChunkReaderClass*>(input);auto* s=static_cast<Waypoints*>(self);std::uint8_t ok=1;
 while(reader->Open_Chunk()) {
  switch(reader->Cur_Chunk_Id()) {
  case 0:{std::uint8_t inner=1;while(reader->Open_Chunk()) {if(reader->Cur_Chunk_Id()==1){void* storage=game_stl::Game_New(0x38);void* item=storage?reimpl::original<void*(*)(void*)>(0x1405d7970)(storage):nullptr;inner&=static_cast<std::uint8_t>(Load_Node_Collection_VY(item,input));if(inner){if(s->Items.Last==s->Items.End)Insert_Qword_SV(&s->Items,s->Items.Last,&item);else *s->Items.Last++=item;}}else inner=0;reader->Close_Chunk();}ok&=inner;break;}
  case 2:ok&=static_cast<std::uint8_t>(Load_Spline_Map_UY(s,input));break;
  case 6:while(reader->Open_Micro_Chunk()){if(reader->Cur_Micro_Chunk_Id()==7){std::uint64_t saved=0;ok&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(s));}reader->Close_Micro_Chunk();}break;
  default:ok=0;break;
  }reader->Close_Chunk();
 }return ok;
}
REIMPL_REPLACE(0x1405389d0,leaf::Load_Waypoint_Collections_WG);
void* Any_Static_Collider_WG(void*,void* script,void* arguments){
 auto& objects=collision::Static_Query_Objects(collision::Static_Query::AsteroidField);objects.Last=objects.First;
 Collect_Static_Colliders_WA(script,arguments,&objects);bool found=false;
 for(std::uint32_t i=0;i<objects.size();++i)if(static_cast<Collider*>(objects.First[i])->Type->Static){found=true;break;}
 return luascript::Return_Variable(nullptr,luascript::New_Bool(found));
}
REIMPL_REPLACE(0x1406a4980,leaf::Any_Static_Collider_WG);
void Print_Proposed_Set_WG(void* self) {
 auto* s=static_cast<ProposedSet*>(self);Print_Diagnostic_Node_WB(Diagnostics_Manager_WG(),&s->Owner->DiagnosticsNode);void* diagnostic=s->Diagnostic;
 if(!diagnostic){auto* node=static_cast<ProposedNode*>(game_stl::Game_New(0x30));if(node){reimpl::use_original_vtable(node,0x1408bf610);node->Owner=s->Owner;node->Items={nullptr,nullptr,nullptr};}void* storage=game_stl::Game_New(0x28);diagnostic=storage?Construct_AIDiagnostics_Two_Extras(storage,nullptr,node):nullptr;s->Diagnostic=diagnostic;}
 Print_Diagnostic_Node_WB(Diagnostics_Manager_WG(),diagnostic);if(s->Items.size()==0)Build_Category_Diagnostic_Children_CX(s);
 if(s->Items.size()){std::uint32_t i=0;do{void* item=s->Items.First[i];Print_Diagnostic_Node_WB(Diagnostics_Manager_WG(),item);++i;}while(i<s->Items.size());}
}
REIMPL_REPLACE(0x1406c7ff0,leaf::Print_Proposed_Set_WG);
void Print_Target_Perception_WG(void* self) {
 auto* s=static_cast<TargetSet*>(self);if(s->Items.size()==0){auto* data=s->Owner->Data;auto* group=static_cast<TargetGroup*>(data->Group);auto* items=static_cast<game_stl::Vector<void*>*>(Gated_Vector_Member_KM(group->Entries,data->Index));
  if(items->size()){std::uint32_t i=0;do{void* item=items->First[i];auto* node=static_cast<TargetNode*>(game_stl::Game_New(0x40));if(node){reimpl::use_original_vtable(&node->Secondary,0x140879718);node->Owner=s->Owner;node->Zero10=nullptr;reimpl::use_original_vtable(node,0x1408796e8);node->Target=item;node->Items={nullptr,nullptr,nullptr};}void* storage=game_stl::Game_New(0x28);void* diagnostic=storage?Construct_AIDiagnostics_Two_Extras(storage,nullptr,node):nullptr;if(s->Items.Last==s->Items.End)Insert_Qword_SV(&s->Items,s->Items.Last,&diagnostic);else *s->Items.Last++=diagnostic;++i;}while(i<items->size());}
 }
 if(s->Items.size()){std::uint32_t i=0;do{void** slot=s->Items.First+i;void* manager=Diagnostics_Manager_WG();Print_Diagnostic_Node_WB(manager,*slot);++i;}while(i<s->Items.size());}
}
REIMPL_REPLACE(0x1404db8d0,leaf::Print_Target_Perception_WG);
std::uint32_t Evaluate_Normalized_Tokens_WG(void* self,void* request,std::uint32_t key,double* output) {
 auto* s=static_cast<EvalObject*>(self);auto* q=static_cast<EvalRequest*>(request);if(!s->Enabled)return 0;auto* evaluator=q->Host->Evaluator;if(!evaluator)return 0;
 auto* tokens=(&engine::ai::Perception_Selector(0x140b3aa60));if(tokens->size())tokens->Last=tokens->First;
 Append_Dword_WG(tokens,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());
 // signature from call site 0x1406dca08: rcx self; eax is appended as a dword token.
 using Fn=std::uint32_t(*)(void*);std::uint32_t kind=(*reinterpret_cast<Fn**>(s))[0x68/8](s);Append_Dword_WG(tokens,&kind);Append_Dword_WG(tokens,&key);
 auto* host=q->Host;EvalContext context;Construct_Perception_Bindings_QF(&context);context.First=tokens->First;context.Last=tokens->Last;context.Host=host;context.Zero=0;double value=0;
 std::uint8_t result=0;if(static_cast<std::uint8_t>(Evaluate_Next_Token_OK(evaluator,&context,&value)))result=static_cast<std::uint8_t>(Evaluate_Normalized_WC(s,q,key,value,output));Destroy_Perception_Bindings_VT(&context);return result;
}
REIMPL_REPLACE(0x1406dc940,leaf::Evaluate_Normalized_Tokens_WG);
std::uint32_t Evaluate_Request_Ratio_WG(void*,void* request,double* output,std::uint8_t alternate) {
 auto* q=static_cast<EvalRequest*>(request);auto* denominator=(&engine::ai::Perception_Selector(0x140b3af28));if(denominator->size())denominator->Last=denominator->First;
 Append_Dword_WG(denominator,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c70>());Append_Dword_WG(denominator,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e10>());
 auto* numerator=(&engine::ai::Perception_Selector(0x140b3af48));if(numerator->size())numerator->Last=numerator->First;Append_Dword_WG(numerator,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());
 if(void* condition=q->Host->Condition){ // signature from call site 0x14072e694: rcx receiver only; full rax tested.
  using Fn=void*(*)(void*);if((*reinterpret_cast<Fn**>(condition))[6](condition))Append_Dword_WG(numerator,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e08>());
 }
 Append_Dword_WG(numerator,reinterpret_cast<std::uint32_t*>(&engine::ai::Perception_Token_Slot(alternate?0x140a43e58:0x140a43e54)));if(!q->Host->Evaluator)return 0;
 return Evaluate_Ratio_WB(q->Host->Evaluator,q,output,reinterpret_cast<const std::uint64_t*>(numerator),reinterpret_cast<const std::uint64_t*>(denominator));
}
REIMPL_REPLACE(0x14072e530,leaf::Evaluate_Request_Ratio_WG);
}

#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/core/debug.hpp"
namespace {
// EnumConversionClass<T> contains two 0x40-byte hash tables after its vptr.
struct EnumMap {std::uint8_t Traits;char Pad1[3];float Load;game_stl::ListNode* Head;std::uint64_t Size;game_stl::Vector<void*> Buckets;std::uint64_t Mask;std::uint64_t Count;};
static_assert(offsetof(EnumMap,Traits)==0);static_assert(offsetof(EnumMap,Load)==4);static_assert(offsetof(EnumMap,Head)==8);static_assert(offsetof(EnumMap,Size)==0x10);static_assert(offsetof(EnumMap,Buckets)==0x18);static_assert(offsetof(EnumMap,Mask)==0x30);static_assert(offsetof(EnumMap,Count)==0x38);static_assert(sizeof(EnumMap)==0x40);
struct EnumConversion {void* Vtable;EnumMap ByName;EnumMap ByValue;std::uint64_t Next;};
static_assert(offsetof(EnumConversion,ByName)==8);static_assert(offsetof(EnumConversion,ByValue)==0x48);static_assert(offsetof(EnumConversion,Next)==0x88);static_assert(sizeof(EnumConversion)==0x90);
void Construct_Enum_Map_WG(EnumMap& map){map.Load=0;map.Traits=0;map.Head=nullptr;map.Size=0;auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x38));head->Next=head;head->Prev=head;map.Head=head;map.Buckets={nullptr,nullptr,nullptr};map.Mask=7;map.Count=8;map.Load=1;leaf::Assign_Qword_Storage_KO(&map.Buckets,16,reinterpret_cast<std::uint64_t>(map.Head));}
void* New_Enum_WG(std::uintptr_t text,std::uint64_t length,std::uintptr_t vtable) {
 auto* object=static_cast<EnumConversion*>(game_stl::Game_New(0x90));if(object){game_stl::String name{};name.Pointer=static_cast<char*>(game_stl::Game_New(0x20));std::memcpy(name.Pointer,reimpl::at<const char>(text),length);name.Pointer[length]=0;name.Size=length;name.Capacity=31;
 leaf::Construct_UInt_Conversion_QP(object,&name);reimpl::use_original_vtable(object,vtable);Construct_Enum_Map_WG(object->ByName);Construct_Enum_Map_WG(object->ByValue);object->Next=0;game_stl::Tidy(&name);}return object;
}
void Enum_Entry_WG(void* object,std::int32_t id,const char* bytes,std::uint64_t count){game_stl::String value{};value.Capacity=15;value.Size=count;std::memcpy(value.Buffer,bytes,count);value.Buffer[count]=0;leaf::Register_Enum_Name_VU(object,id,&value);game_stl::Tidy(&value);}
std::int32_t campaign_parse_depth=0;
struct CampaignData {game_stl::String Name;std::uint32_t Crc;};static_assert(offsetof(CampaignData,Crc)==0x20);
struct PositionTriple {float X,Y,Z;};static_assert(sizeof(PositionTriple)==12);static_assert(offsetof(PositionTriple,X)==0);static_assert(offsetof(PositionTriple,Y)==4);static_assert(offsetof(PositionTriple,Z)==8);
struct PositionPair {char Pad0[8];PositionTriple Current;char Pad14[0x74];PositionTriple Previous;};
static_assert(offsetof(PositionPair,Current)==8);static_assert(offsetof(PositionPair,Previous)==0x88);
struct PositionHistory {char Pad0[0xa4];PositionTriple Current;PositionTriple Previous;};
static_assert(offsetof(PositionHistory,Current)==0xa4);static_assert(offsetof(PositionHistory,Previous)==0xb0);
struct MovingObject {void* Vtable;char Pad8[0xa0];PositionPair* Position;char PadB0[0x60];PositionHistory* History;char Pad118[0x198];void* Linked;};
static_assert(offsetof(MovingObject,Position)==0xa8);static_assert(offsetof(MovingObject,History)==0x110);static_assert(offsetof(MovingObject,Linked)==0x2b0);
struct PositionEvent {char Pad0[0x48];std::int32_t Id;PositionTriple Position;float Angle;};
static_assert(offsetof(PositionEvent,Id)==0x48);static_assert(offsetof(PositionEvent,Position)==0x4c);static_assert(offsetof(PositionEvent,Angle)==0x58);
}
namespace leaf {
void* Create_Difficulty_Conversion_WG(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Difficulty);}
REIMPL_REPLACE(0x1405de400,leaf::Create_Difficulty_Conversion_WG);
void* Create_Occupation_Conversion_WG(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Occupation);}
REIMPL_REPLACE(0x1405e1820,leaf::Create_Occupation_Conversion_WG);
void Parse_Campaign_Database_WG(void* self,void* cursor) {
 if(!cursor)return;auto* s=static_cast<CampaignData*>(self);auto& doc=*static_cast<engine_xml::Document*>(cursor);
 auto* saved=doc.Selected;const auto old_depth=campaign_parse_depth;
 struct Restore{engine_xml::Document& Doc;engine_xml::Node* Selected;int Depth;~Restore(){Doc.Selected=Selected;campaign_parse_depth=Depth;}}restore{doc,saved,old_depth};
 if(!campaign_parse_depth){std::string name;Lookup_Text_Attribute_BP(cursor,"Name",&name);Assign_String_TA(&s->Name,name.c_str(),name.size());s->Crc=crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(name.size()),0);}
 for(;;){
  std::string key,value;engine_xml::Name(cursor,&key);engine_xml::Text(cursor,&value);
  if(!value.empty()){
   if(value=="TBD"){Debug_Printf("Warning: CampaignDataClass::Parse_Database_Entry() - %s key %s value is TBD.\012",s->Name.c_str(),key.c_str());value.clear();}
   else if(!static_cast<std::uint8_t>(statics::Script_Dispatch_Thunk<0x140a3aa70,0x88,51>(foundation::Property_Indexes(),reinterpret_cast<std::uint64_t>(&key),reinterpret_cast<std::uint64_t>(&value),reinterpret_cast<std::uint64_t>(s),reinterpret_cast<std::uint64_t>(cursor),false)))Debug_Printf("Warning: CampaignDataClass::Parse_Database_Entry() - Unprocessed entry '%s' in object '%s'.\012",key.c_str(),s->Name.c_str());
  }
  if(engine_xml::Has_Children(cursor)==1){auto child=engine_xml::Enter(cursor);if(child>=0&&child!=1){++campaign_parse_depth;Parse_Campaign_Database_WG(s,cursor);engine_xml::Leave(cursor);--campaign_parse_depth;}}
  if(campaign_parse_depth<=0||Xml_Cursor_Next_Sibling(cursor)!=0)return;
 }
}
REIMPL_REPLACE(0x1404af4a0,leaf::Parse_Campaign_Database_WG);
void Apply_Quantized_Position_WG(void* self) {
 auto* s=static_cast<PositionEvent*>(self);auto* mode=*engine::modes::Manager_Field<Mode*,0x38>();if(s->Id==-1 || !mode)return;auto* object=static_cast<MovingObject*>(collision::Find_Object_By_Id(mode->Registry,static_cast<std::uint32_t>(s->Id)));if(!object)return;
 auto quantize=net::Quantize_Range;auto* grid=net::Event_Quantizers().data();s->Position.X=quantize(grid,s->Position.X,1);s->Position.Y=quantize(grid,s->Position.Y,2);s->Position.Z=quantize(grid,s->Position.Z,3);s->Angle=quantize(grid,s->Angle,6);Set_Ground_Position_TX(object,&s->Position.X,s->Angle);
 mode=*engine::modes::Manager_Field<Mode*,0x38>();std::int32_t kind;if(mode){ // signature from call site 0x1405aed4a: rcx mode; eax mode id.
 using Fn=std::int32_t(*)(void*);kind=(*reinterpret_cast<Fn**>(mode))[0xe0/8](mode);}else kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
 if(kind==2){object->Position->Current=s->Position;object->Position->Previous=s->Position;if(void* linked=object->Linked){ // signature from call site 0x1405aedb6: rcx linked, edx=22; full rax interface pointer.
  using Fn=void*(*)(void*,std::uint32_t);if(void* behavior=(*reinterpret_cast<Fn**>(linked))[2](linked,22)){PositionTriple position;Average_Contained_Position_CL(behavior,&position.X);Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(linked),&position.X,0);gameobject::Set_Team_Destination(behavior,&position.X);auto* other=static_cast<MovingObject*>(linked);other->Position->Current=position;other->History->Current=position;other->History->Previous=position;}
 }}
 void* manager=reinterpret_cast<void*>(::tiny::Get_Qword_Field<0x1f0>(*engine::modes::Manager_Field<void*,0x38>()));if(manager){reimpl::original<void(*)(void*,void*,std::uint8_t)>(0x1403bfb10)(manager,object,0);Set_Models_Disabled_VV(manager,object,0);}
}
REIMPL_REPLACE(0x1405aec70,leaf::Apply_Quantized_Position_WG);
}

#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/statics/singletons.hpp"
namespace {
struct GUIComponent {void* Unused;void* Widget;};static_assert(offsetof(GUIComponent,Widget)==8);
struct GUIColor {float R,G,B,A;};static_assert(sizeof(GUIColor)==16);
struct LandObject {char Pad0[0x38];char Signal;char Pad39[0x367];std::uint8_t Flags;};static_assert(offsetof(LandObject,Signal)==0x38);static_assert(offsetof(LandObject,Flags)==0x3a0);
struct LandType {char Pad0[0x66];std::uint8_t Enabled;};static_assert(offsetof(LandType,Enabled)==0x66);
struct IntegerNode {IntegerNode* Next;IntegerNode* Prev;std::int32_t Key;};static_assert(offsetof(IntegerNode,Prev)==8);static_assert(offsetof(IntegerNode,Key)==0x10);
struct IntegerBucket {IntegerNode* First;IntegerNode* Last;};static_assert(sizeof(IntegerBucket)==16);
struct Parent28 {char Pad0[0x28];void* Owner;};static_assert(offsetof(Parent28,Owner)==0x28);
struct LandEvaluator {char Pad0[0x10];void* Cached;char Pad18[0x10];Parent28* Parent;char Pad30[0x10];IntegerNode* Head;char Pad48[8];IntegerBucket* Buckets;char Pad58[0x10];std::uint64_t Mask;char Pad70[0x60];char Listener[0x10];game_stl::Vector<void*> Locations;};
static_assert(offsetof(LandEvaluator,Cached)==0x10);static_assert(offsetof(LandEvaluator,Parent)==0x28);static_assert(offsetof(LandEvaluator,Head)==0x40);static_assert(offsetof(LandEvaluator,Buckets)==0x50);static_assert(offsetof(LandEvaluator,Mask)==0x68);static_assert(offsetof(LandEvaluator,Listener)==0xd0);static_assert(offsetof(LandEvaluator,Locations)==0xe0);
std::uint64_t Hash_Integer_WG(std::uint32_t key){const auto value=(key^0xdeadbeefu)&0x7fffffffu;auto hash=static_cast<std::int32_t>((value%0x1f31du)*0x41a7u-(value/0x1f31du)*0xb14u);return static_cast<std::uint64_t>(static_cast<std::int64_t>(hash<0?static_cast<std::int32_t>(static_cast<std::uint32_t>(hash)+0x7fffffffu):hash));}
}
namespace leaf {
void* Set_GUI_Text_Color_WG(void*,void* script,void* arguments) {
 auto* args=static_cast<luascript::LuaTable*>(arguments);const auto count=args->Value.size();if(count!=5){Script_Error_VR(script,"GUI_Text_Color -- invalid number of parameters.  Expected 5, got %d.",count);return nullptr;}
 auto* name=static_cast<luascript::LuaString*>(args->Value.First[0]);if(!name || !luascript::Is_Kind_Of(name,0x140a157d0)){Script_Error_VR(script,"GUI_Text_Color -- invalid type for parameter 1.  Expected string.");return nullptr;}
 luascript::Add_Ref(name);auto* component=reimpl::original<GUIComponent*(*)(const char*)>(0x140347b70)(name->Value.c_str());
 if(!component || !component->Widget){Script_Error_VR(script,"GUI_Text_Color -- can't find component from name.");luascript::Release(name);return nullptr;}
 luascript::LuaNumber* numbers[4]{};float values[4];const std::uintptr_t errors[]={0x1408bc9e0,0x1408bca50,0x1408bcac0,0x1408bcb30};const std::uintptr_t ranges[]={0x1408bca28,0x1408bca98,0x1408bcb08,0x1408bcb78};std::uint32_t acquired=0;bool valid=true;
 for(std::uint32_t i=0;i<4;++i){auto* number=static_cast<luascript::LuaNumber*>(args->Value.First[i+1]);if(!number || !luascript::Is_Kind_Of(number,0x140a157c0)){Script_Error_VR(script,reimpl::at<const char>(errors[i]));valid=false;break;}luascript::Add_Ref(number);numbers[acquired++]=number;values[i]=static_cast<float>(number->Value);if(values[i]<0 || values[i]>1){Script_Error_VR(script,reimpl::at<const char>(ranges[i]));valid=false;break;}}
 if(valid){GUIColor color;engine::graphics::Color_Set<void*(*)(void*,float,float,float,float)>(&color,values[0],values[1],values[2],values[3]);
  const auto convert=[](float value){return _mm_cvtt_ss2si(_mm_set_ss(value*255.0f));};
  // signature from call site 0x1406a8a84: rcx widget, edx/r8d/r9d RGB, byte alpha and byte true on stack.
  using Fn=void(*)(void*,std::int32_t,std::int32_t,std::int32_t,std::uint8_t,std::uint8_t);(*reinterpret_cast<Fn**>(component->Widget))[0x128/8](component->Widget,convert(color.R),convert(color.G),convert(color.B),static_cast<std::uint8_t>(convert(color.A)),1);
 }
 while(acquired)luascript::Release(numbers[--acquired]);luascript::Release(name);return nullptr;
}
REIMPL_REPLACE(0x1406a8650,leaf::Set_GUI_Text_Color_WG);
void Add_Land_Unit_Evaluation_WG(void* self,void* object) {
 if(!object)return;auto* o=static_cast<LandObject*>(object);if(o->Flags&0xc0)return;auto* type=static_cast<LandType*>(GameObject_Get_Effective_Type_OV(o));if(!type->Enabled)return;
 auto* s=static_cast<LandEvaluator*>(self);game_stl::String key;Construct_Object_Key_TZ(&key,o);std::int32_t id=-1;auto* conversion=*reinterpret_cast<EnumConversion**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
 // signature from call site 0x1406b8ba7: rcx enum conversion, rdx string, r8 output id; al predicate.
 using Lookup=bool(*)(void*,const void*,std::int32_t*);if(!(*reinterpret_cast<Lookup**>(conversion))[4](conversion,&key,&id)){id=static_cast<std::int32_t>(conversion->Next)+1;Register_Enum_Name_VU(conversion,id,&key);}
 auto& bucket=s->Buckets[Hash_Integer_WG(static_cast<std::uint32_t>(id))&s->Mask];auto* node=bucket.Last;bool found=false;if(node!=s->Head){while(node->Key>id){if(node==bucket.First){node=s->Head;break;}node=node->Prev;}if(node!=s->Head && node->Key>=id){if(!node)node=s->Head;found=node!=s->Head;}}
 if(!found){void* evaluator=Create_Land_Unit_Evaluator_CX(s,o);Insert_Perception_Value_QQ(s,static_cast<std::uint32_t>(id),evaluator);Attach_Signal_If_Present_QP(statics::Signal_Generator(),&o->Signal,s->Listener,0x10);
  void* location=reimpl::original<void*(*)(void*,void*)>(0x140724c40)(s,o);if(location){ // signature from call sites 0x1406b8ccd, 0x1406b8ce8, 0x1406b8d0b: ref-count slots 0/1, rcx only.
   using Ref=void(*)(void*);auto acquire=[&](){(*reinterpret_cast<Ref**>(location))[0](location);};acquire();if(s->Locations.Last==s->Locations.End)Insert_Reference_SV(&s->Locations,s->Locations.Last,&location);else{*s->Locations.Last=location;acquire();++s->Locations.Last;}(*reinterpret_cast<Ref**>(location))[1](location);
   if(s->Cached){ // signature from call site 0x1406b8d1f: rcx cache, edx=1; return ignored.
    using Release=void*(*)(void*,std::uint32_t);(*reinterpret_cast<Release**>(s->Cached))[1](s->Cached,1);
   }s->Cached=nullptr;
  }
 }game_stl::Tidy(&key);
}
REIMPL_REPLACE(0x1406b8b40,leaf::Add_Land_Unit_Evaluation_WG);
}

#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_cy/leaf_api_cy.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include <windows.h>
namespace {
struct ContrastKey {char Pad0[0x4a];std::uint8_t Special;};static_assert(offsetof(ContrastKey,Special)==0x4a);
struct ContrastPolicy {char Pad0[0x10];std::int32_t Maximum;char Pad14[4];std::int32_t Unlimited;char Pad1C[4];game_stl::Vector<void*> Types;};
static_assert(offsetof(ContrastPolicy,Maximum)==0x10);static_assert(offsetof(ContrastPolicy,Unlimited)==0x18);static_assert(offsetof(ContrastPolicy,Types)==0x20);
struct ContrastRecord {ContrastKey* Target;ContrastPolicy* Policy;game_stl::Vector<std::uint32_t> Indices;float Cost;char Pad2C[4];std::uint64_t Mask;char Pad38[0x10];std::uint32_t Count;float Total;};
static_assert(offsetof(ContrastRecord,Policy)==8);static_assert(offsetof(ContrastRecord,Indices)==0x10);static_assert(offsetof(ContrastRecord,Cost)==0x28);static_assert(offsetof(ContrastRecord,Mask)==0x30);static_assert(offsetof(ContrastRecord,Count)==0x48);static_assert(offsetof(ContrastRecord,Total)==0x4c);static_assert(sizeof(ContrastRecord)==0x50);
struct ContrastOwner {char Pad0[0x58];game_stl::Vector<void*> Units;char Pad70[0x78];game_stl::Vector<ContrastRecord> Records;};
static_assert(offsetof(ContrastOwner,Units)==0x58);static_assert(offsetof(ContrastOwner,Records)==0xe8);
struct ContrastType {char Pad0[0x1648];std::uint64_t Mask;};static_assert(offsetof(ContrastType,Mask)==0x1648);
struct CombatObject {char Pad0[0x58];std::int32_t Owner;char Pad5C[0x1c];PositionTriple Position;};static_assert(offsetof(CombatObject,Owner)==0x58);static_assert(offsetof(CombatObject,Position)==0x78);
struct CombatPlayer {char Pad0[0x4c];std::int32_t Id;};static_assert(offsetof(CombatPlayer,Id)==0x4c);
struct RadiusSelector {void* Vtable;char Pad8[0x1e8];std::int32_t Maximum;float Radius;};
static_assert(offsetof(RadiusSelector,Maximum)==0x1f0);static_assert(offsetof(RadiusSelector,Radius)==0x1f4);
void Release_Dynamic_WG(DynamicVectorClass<void*>* vector) {
 if(vector->Vector){if(vector->IsAllocated){HeapFree(GetProcessHeap(),0,vector->Vector);}else game_stl::Game_Delete(vector->Vector,0);}
}
struct TypeHolder {char Pad0[0x298];void* Type;};static_assert(offsetof(TypeHolder,Type)==0x298);
}
namespace leaf {
std::uint32_t Assign_Contrast_Group_WG(void* self,void* owner,void* type,std::int32_t start,void* order) {
 if(start<0)return 0;auto* s=static_cast<ContrastOwner*>(owner);auto* indices=static_cast<game_stl::Vector<std::int32_t>*>(order);auto* first=indices->First;const auto count=static_cast<std::uint32_t>(indices->size());if(!count)return 0;auto* records=s->Records.First;std::int32_t index=start;std::int64_t position=start;const bool a=*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::SecondaryReady)!=0,b=*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::PrimaryReady)!=0;
 for(std::uint32_t phase=0;phase<2;++phase){for(std::uint32_t attempt=0;attempt<count;++attempt){auto* r=records+first[position];bool eligible=phase!=0 || (r->Target->Special?(!a||b):(!b||a));if(eligible){auto* policy=r->Policy;bool contains=false;for(auto** it=policy->Types.First;it!=policy->Types.Last;++it)if(*it==type){contains=true;break;}
  if(contains && (policy->Unlimited!=0 || static_cast<std::int32_t>(r->Indices.size())<policy->Maximum)){
   r->Cost=static_cast<float>(static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr)))+r->Cost;std::uint32_t value=static_cast<std::uint32_t>(s->Units.size())-1;Append_Dword_WG(&r->Indices,&value);r->Mask|=static_cast<ContrastType*>(type)->Mask;
   if(phase==0)Add_Matching_Contrast_Statistics_CY(self,s,type,r->Target);
   else if(auto* target=r->Target){std::uint32_t i=0;if(s->Records.size())do{auto* data=s->Records.First;if(data[i].Target==target){++data[i].Count;auto* captured=s->Records.First;float weight=Get_Type_Scaled_Value_MC(type);captured[i].Total=weight+captured[i].Total;}++i;}while(i<s->Records.size());}
   return 1;
  }
 }const auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(index)+1);if(next<static_cast<std::int32_t>(count)){index=next;++position;}else{index=0;position=0;}
 }}return 0;
}
REIMPL_REPLACE(0x140729830,leaf::Assign_Contrast_Group_WG);
std::int32_t Collect_Radius_Targets_WG(void* self,void* source,void* center,void* output) {
 auto* s=static_cast<RadiusSelector*>(self);auto* out=static_cast<DynamicVectorClass<void*>*>(output);if(!source || !center || s->Maximum<=0)return out->ActiveCount;if(0.0f>=s->Radius || out->ActiveCount>=s->Maximum)return out->ActiveCount;
 DynamicVectorClass<void*> players;engine::players::Install_Player_Vector(&players,0x1408159c8);players.IsAllocated=-1;using Heap=HANDLE(*)();using Alloc=LPVOID(*)(HANDLE,DWORD,SIZE_T);players.Vector=static_cast<void**>((*reimpl::at<Alloc>(reimpl::Import::KERNEL32_HeapAlloc))((*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,0x40));players.ActiveCount=0;players.VectorMax=8;
 Collect_Players_With_Flag_BT(::players::Primary_Field<void>(),static_cast<CombatObject*>(source)->Owner,&players);bool full=false;
 for(std::int32_t p=0;p<players.ActiveCount && !full;++p){PositionTriple point=static_cast<CombatObject*>(center)->Position;auto* player=static_cast<CombatPlayer*>(players.Vector[p]);auto* hits=static_cast<DynamicVectorClass<void*>*>(Query_Radius_Objects_VY((*engine::modes::Manager_Field<Mode*,0x38>())->Registry,-1,player->Id,&point.X,s->Radius,0x7fffffff,0));
  if(hits){const auto count=hits->ActiveCount;for(std::int64_t i=0;i<count;++i){void* object=hits->Vector[i];if(!object || object==center)continue;
   // signature from call site 0x1406fceee: rcx selector, rdx source, r8 candidate; al acceptance byte.
   using Accept=std::uint8_t(*)(void*,void*,void*);if((*reinterpret_cast<Accept**>(s))[5](s,source,object)!=1)continue;
   auto capacity=out->VectorMax;if(out->ActiveCount>=capacity){const auto grow=capacity/10<10?10:capacity/10;Resize_Pointer_Vector_BV(out,static_cast<std::uint32_t>(capacity+grow),0,1);}out->Vector[out->ActiveCount]=object;++out->ActiveCount;if(out->ActiveCount>=s->Maximum){full=true;break;}
  }}
 }const auto result=out->ActiveCount;engine::players::Install_Player_Vector(&players,0x1408159c8);Release_Dynamic_WG(&players);return result;
}
REIMPL_REPLACE(0x1406fcd60,leaf::Collect_Radius_Targets_WG);
std::uint32_t Evaluate_Relative_Unit_Value_WG(void* self,void* request,double* output) {
 auto* s=static_cast<EvalObject*>(self);auto* q=static_cast<EvalRequest*>(request);if(!s->Enabled || !q->Host->Evaluator)return 0;
 // signature from call site 0x14065b4ab: rcx evaluator; entry rdx request and r8 output still defined. Full rax vector.
 using GetList=game_stl::Vector<void*>*(*)(void*,void*,double*);auto* list=(*reinterpret_cast<GetList**>(q->Host->Evaluator))[8](q->Host->Evaluator,q,output);
 // signature from call site 0x14065b4c1: rcx unit, edx=3; full rax behavior.
 using Behavior=void*(*)(void*,std::uint32_t);void* behavior=(*reinterpret_cast<Behavior**>(s->Enabled))[2](s->Enabled,3);
 auto* tokens=(&engine::ai::Perception_Selector(0x140b39af0));if(tokens->size())tokens->Last=tokens->First;Append_Dword_WG(tokens,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43dc4>());
 auto* host=q->Host;EvalContext context;Construct_Perception_Bindings_QF(&context);context.Host=host;context.First=tokens->First;context.Last=tokens->Last;context.Zero=0;
 const auto selected=gameobject::Planetary_Index(behavior);
 // signature from call sites 0x14065b59a / 661: rcx entry, rax evaluator. Slots 5 and 6 return pointers.
 using Get=void*(*)(void*);using Eval=bool(*)(void*,void*,double*);auto evaluate=[&](void* entry,double* value){void* evaluator=(*reinterpret_cast<Get**>(entry))[5](entry);return (*reinterpret_cast<Eval**>(evaluator))[1](evaluator,&context,value);};
 double value=0;bool ok=evaluate(list->First[selected],&value);double result=0;
 if(ok){const auto category=_mm_cvttsd_si32(_mm_set_sd(value));double maximum=0;std::uint32_t i=0;if(list->size()){do{auto* currentHost=q->Host;EvalContext temporary;Construct_Perception_Bindings_QF(&temporary);temporary.Host=currentHost;temporary.First=tokens->First;temporary.Last=tokens->Last;temporary.Zero=0;Assign_Perception_Bindings_QF(&context,&temporary);context.Host=temporary.Host;context.First=temporary.First;context.Last=temporary.Last;context.Zero=temporary.Zero;Destroy_Perception_Bindings_VT(&temporary);
  if(!evaluate(list->First[i],&value)){ok=false;break;}if(_mm_cvttsd_si32(_mm_set_sd(value))==category){void* entry=list->First[i];void* first=(*reinterpret_cast<Get**>(entry))[6](entry);auto* second=static_cast<TypeHolder*>((*reinterpret_cast<Get**>(entry))[6](entry));double cost=static_cast<double>(Int_From_Owner_Or_Object_Sub(second->Type,first));if(!(maximum>cost))maximum=cost;}++i;
 }while(i<list->size());if(ok && maximum!=0){auto* unit=static_cast<TypeHolder*>(s->Enabled);double ratio=static_cast<double>(Int_From_Owner_Or_Object_Sub(unit->Type,unit))/maximum;if(!(0.0>ratio))result=(1.0<ratio)?1.0:ratio;}}
 if(ok)*output=result;
 }Destroy_Perception_Bindings_VT(&context);return ok?1u:0u;
}
REIMPL_REPLACE(0x14065b450,leaf::Evaluate_Relative_Unit_Value_WG);
}

#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
namespace {
struct SpatialBoundsWG {PositionTriple Center;PositionTriple Extents;};static_assert(sizeof(SpatialBoundsWG)==24);
struct SpatialNodeWG {void* Unused;void* ObjectMember;void* Unused10;SpatialNodeWG* Next;};static_assert(offsetof(SpatialNodeWG,ObjectMember)==8);static_assert(offsetof(SpatialNodeWG,Next)==0x18);
struct SpatialQueryWG {void* Unused;SpatialNodeWG* First;};static_assert(offsetof(SpatialQueryWG,First)==8);
struct OccupancyTypeWG {char Pad0[0x95];std::uint8_t OwnFallback;char Pad96[0x4a];std::uint8_t Eligible;char PadE1[0x1edf];float Radius;};
static_assert(offsetof(OccupancyTypeWG,OwnFallback)==0x95);static_assert(offsetof(OccupancyTypeWG,Eligible)==0xe0);static_assert(offsetof(OccupancyTypeWG,Radius)==0x1fc0);
struct OccupancyLinksWG {void* Unused;void* First;void* Second;};static_assert(offsetof(OccupancyLinksWG,First)==8);static_assert(offsetof(OccupancyLinksWG,Second)==0x10);
struct OccupancyContainedWG {char Pad0[0x20];CombatObject** Objects;std::int32_t Count;};static_assert(offsetof(OccupancyContainedWG,Objects)==0x20);static_assert(offsetof(OccupancyContainedWG,Count)==0x28);
struct OccupancyObjectWG {char Pad0[0x58];std::int32_t Owner;char Pad5C[0x1c];PositionTriple Position;char Pad84[0x74];OccupancyContainedWG* Contained;char Pad100[0x50];OccupancyLinksWG* Links;char Pad158[0x140];OccupancyTypeWG* Type;char Pad2A0[0x18];void* Spatial;char Pad2C0[0x9b];std::uint8_t LinkFlag;char Pad35C[0x1f];std::uint8_t OwnFlag;char Pad37C[6];std::uint8_t ContainedFlag;char Pad383[0x1d];std::uint8_t Flags;char Pad3A1[6];std::uint8_t Disabled;};
static_assert(offsetof(OccupancyObjectWG,Owner)==0x58);static_assert(offsetof(OccupancyObjectWG,Position)==0x78);static_assert(offsetof(OccupancyObjectWG,Contained)==0xf8);static_assert(offsetof(OccupancyObjectWG,Links)==0x150);static_assert(offsetof(OccupancyObjectWG,Type)==0x298);static_assert(offsetof(OccupancyObjectWG,Spatial)==0x2b8);static_assert(offsetof(OccupancyObjectWG,LinkFlag)==0x35b);static_assert(offsetof(OccupancyObjectWG,OwnFlag)==0x37b);static_assert(offsetof(OccupancyObjectWG,ContainedFlag)==0x382);static_assert(offsetof(OccupancyObjectWG,Flags)==0x3a0);static_assert(offsetof(OccupancyObjectWG,Disabled)==0x3a7);
struct OccupancyOwnerWG {char Pad0[0x28];OccupancyObjectWG* Object;};static_assert(offsetof(OccupancyOwnerWG,Object)==0x28);
struct PlayerFactionWG {char Pad0[0x68];void* Faction;};static_assert(offsetof(PlayerFactionWG,Faction)==0x68);
void* Player_WG(std::int32_t id){return ::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id);}
CombatPlayer* Neutral_WG(){return static_cast<CombatPlayer*>(::collision::Find_Flagged_Owner(::players::Primary_Field<void>()));}
struct VisibilityChildrenWG {char Pad0[0xc8];void** Children;std::int32_t Count;};static_assert(offsetof(VisibilityChildrenWG,Children)==0xc8);static_assert(offsetof(VisibilityChildrenWG,Count)==0xd0);
struct VisibilityRadiusWG {char Pad0[0x78];float Radius;};static_assert(offsetof(VisibilityRadiusWG,Radius)==0x78);
struct VisibilityTypeWG {char Pad0[0x1a00];float Radius;};static_assert(offsetof(VisibilityTypeWG,Radius)==0x1a00);
struct VisibilityObjectWG {char Pad0[0x58];std::int32_t Owner;char Pad5C[0x1c];PositionTriple Position;char Pad84[0x34];VisibilityChildrenWG* Container;VisibilityRadiusWG* Area;char PadC8[0x1d0];VisibilityTypeWG* Type;char Pad2A0[0x96];std::uint8_t Flag;};
static_assert(offsetof(VisibilityObjectWG,Owner)==0x58);static_assert(offsetof(VisibilityObjectWG,Position)==0x78);static_assert(offsetof(VisibilityObjectWG,Container)==0xb8);static_assert(offsetof(VisibilityObjectWG,Area)==0xc0);static_assert(offsetof(VisibilityObjectWG,Type)==0x298);static_assert(offsetof(VisibilityObjectWG,Flag)==0x336);
void Notify_Children_WG(VisibilityChildrenWG* container,VisibilityObjectWG* source){for(std::int32_t i=0;i<container->Count;++i)if(container->Children[i]){void* owner=Player_WG(source->Owner);leaf::Notify_Owner_Visibility_VR(container->Children[i],owner);}}
}
namespace leaf {
std::int32_t Find_Occupying_Owner_WG(void* self,std::uint8_t* contested,std::int32_t selector){
 *contested=0;auto* s=static_cast<OccupancyOwnerWG*>(self);auto* object=s->Object;
 if(object->LinkFlag!=0xff){if(!object->Links)return 0x650000;if(object->Links->First || object->Links->Second)return object->Owner;}
 if(object->ContainedFlag!=0xff && object->Contained && object->Contained->Count!=0 && object->Contained->Objects[0])return object->Contained->Objects[0]->Owner;
 auto* query=reinterpret_cast<SpatialQueryWG*>(::tiny::Get_Qword_Field<0xd8>(object->Spatial));object=s->Object;const auto position=object->Position;const float radius=object->Type->Radius;const float half=(0.5f);SpatialBoundsWG box;float* center=&box.Center.X;float* extents=&box.Extents.X;const float coords[]={position.X,position.Y,position.Z};for(int i=0;i<3;++i){const float low=coords[i]-radius,high=coords[i]+radius;center[i]=(low+high)*half;extents[i]=std::abs(high-low)*half;}Query_Spatial_Bounds_VW(query,&box);
 void* owner=Player_WG(s->Object->Owner);const bool neutral=owner==Neutral_WG();const float square=radius*radius;std::int32_t result=-1;
 for(auto* node=query->First;node;){void* member=node->ObjectMember;node=node->Next;auto* candidate=member?reinterpret_cast<OccupancyObjectWG*>(static_cast<char*>(member)-0x28):nullptr;if(!candidate)continue;
  if((selector==-1 || candidate->Owner!=selector) && !candidate->Type->Eligible)continue;if(candidate==s->Object)continue;auto* player=static_cast<PlayerFactionWG*>(Player_WG(candidate->Owner));if(!player || !player->Faction)continue;if(!List_Contains_Pointer(s->Object->Type,player->Faction))continue;if(candidate->Flags&0x42 || candidate->Disabled)continue;
  object=s->Object;const float dy=candidate->Position.Y-object->Position.Y,dx=candidate->Position.X-object->Position.X,dz=candidate->Position.Z-object->Position.Z;if((dy*dy+dx*dx)+dz*dz>square)continue;
  if(neutral){if(result==-1)result=candidate->Owner;else if(!Relate_Flag_Owner_Pair_Entry(candidate,static_cast<std::uintptr_t>(static_cast<std::uint32_t>(result)),0)){result=Neutral_WG()->Id;break;}}
  else{if(result==-1)result=object->Owner;if(!Relate_Flag_Owner_Pair_Entry(object,static_cast<std::uintptr_t>(static_cast<std::uint32_t>(candidate->Owner)),0)){result=Neutral_WG()->Id;*contested=1;break;}}
 }
 if(result!=-1)return result;object=s->Object;if(object->OwnFlag!=0xff || object->Type->OwnFallback)return object->Owner;return Neutral_WG()->Id;
}
REIMPL_REPLACE(0x140500a00,leaf::Find_Occupying_Owner_WG);
void Share_Contained_Visibility_WG(void*,void* source,void* target){
 auto* src=static_cast<VisibilityObjectWG*>(source);auto* dst=static_cast<VisibilityObjectWG*>(target);auto* container=dst->Container;
 // signature from call sites 0x1404309eb / 0x140430b7e: rcx object, edx=3; first call also forwards the unchanged entry r8 target; full rax behavior.
 using InitialBehavior=void*(*)(void*,std::uint32_t,void*);using Behavior=void*(*)(void*,std::uint32_t);void* behavior=(*reinterpret_cast<InitialBehavior**>(dst))[2](dst,3,dst);auto* area=src->Area;
 DynamicVectorClass<void*> collected;engine::modes::Install_Vector_Table(&collected,engine::modes::Vector_Kind::Object_Pointers);collected.Vector=nullptr;collected.ActiveCount=0;collected.VectorMax=0;collected.IsAllocated=-1;Append_Contained_Objects_CF(src,&collected,1);
 if(area->Radius>0){PositionTriple point=dst->Position;auto* mode=static_cast<Mode*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));auto* hits=static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX(mode->Registry,3,-1,-1,&point.X,area->Radius,0x7fffffff,-1));
  for(std::int32_t i=0;i<collected.ActiveCount;++i){auto* item=static_cast<VisibilityObjectWG*>(collected.Vector[i]);if(item->Flag!=0xff)continue;float radius=item->Type->Radius;if(radius==0)Append_Unteamed_Object_CC(behavior,item);else{double square=static_cast<double>(radius)*static_cast<double>(radius);for(std::int32_t j=0;j<hits->ActiveCount;++j){point=dst->Position;double distance=gameobject::Get_Squared_Distance_To_Point(static_cast<GameObjectClass*>(hits->Vector[j]),&point.X);if(square>distance){void* receiver=(*reinterpret_cast<Behavior**>(hits->Vector[j]))[2](hits->Vector[j],3);Append_Unteamed_Object_CC(receiver,collected.Vector[i]);}}}}
  for(std::int32_t i=0;i<hits->ActiveCount;++i){void* owner=Player_WG(src->Owner);Notify_Owner_Visibility_VR(hits->Vector[i],owner);auto* hit=static_cast<VisibilityObjectWG*>(hits->Vector[i]);Notify_Children_WG(hit->Container,src);}
 }else{for(std::int32_t i=0;i<collected.ActiveCount;++i)Append_Unteamed_Object_CC(behavior,collected.Vector[i]);void* owner=Player_WG(src->Owner);Notify_Owner_Visibility_VR(dst,owner);Notify_Children_WG(container,src);}
 engine::modes::Install_Vector_Table(&collected,engine::modes::Vector_Kind::Object_Pointers);Release_Dynamic_WG(&collected);
}
REIMPL_REPLACE(0x1404309a0,leaf::Share_Contained_Visibility_WG);
}

#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
namespace {
struct ScoredTokenWG {char Pad0[0x478];std::int32_t Token;};static_assert(offsetof(ScoredTokenWG,Token)==0x478);
struct ScoredParentWG {char Pad0[0x28];ScoredParentWG* Parent;};static_assert(offsetof(ScoredParentWG,Parent)==0x28);
struct ScoredParameterWG {char Pad0[0x20];std::uint32_t Parameter;};static_assert(offsetof(ScoredParameterWG,Parameter)==0x20);
struct ScoredDescriptorWG {ScoredParameterWG* First;void* Evaluator;};static_assert(offsetof(ScoredDescriptorWG,Evaluator)==8);
struct ScoredRecordWG {void* Unused;ScoredParentWG* Owner;void* Condition;ScoredDescriptorWG* Descriptor;double Score;};static_assert(offsetof(ScoredRecordWG,Owner)==8);static_assert(offsetof(ScoredRecordWG,Condition)==0x10);static_assert(offsetof(ScoredRecordWG,Descriptor)==0x18);static_assert(offsetof(ScoredRecordWG,Score)==0x20);
struct ScoredSetWG {char Pad0[0x28];game_stl::Vector<void*> Records;};static_assert(offsetof(ScoredSetWG,Records)==0x28);
struct ScoredContextWG {char Map[0x40];void* Owner;void* Condition;ScoredTokenWG* Token;};static_assert(offsetof(ScoredContextWG,Owner)==0x40);static_assert(offsetof(ScoredContextWG,Condition)==0x48);static_assert(offsetof(ScoredContextWG,Token)==0x50);static_assert(sizeof(ScoredContextWG)==0x58);
ScoredTokenWG* Scored_Token_WG(ScoredParentWG* owner){return reinterpret_cast<ScoredTokenWG*>(owner->Parent->Parent->Parent);}
struct DiagnosticPlayerWG {char Pad0[0x360];void* Node;};static_assert(offsetof(DiagnosticPlayerWG,Node)==0x360);
struct AllegianceEventWG {char Pad0[0x24];std::int32_t Player;char Pad28[0x20];std::int32_t Other;};static_assert(offsetof(AllegianceEventWG,Player)==0x24);static_assert(offsetof(AllegianceEventWG,Other)==0x48);
struct NamedPlayerWG {char Pad0[0x28];game_stl::WString Name;};static_assert(offsetof(NamedPlayerWG,Name)==0x28);
void Copy_Wide_WG(game_stl::WString* dest,const game_stl::WString* source){dest->Pointer=nullptr;dest->Size=0;dest->Capacity=0;const auto size=source->Size;if(size<8){std::memcpy(dest->Buffer,source->c_str(),16);dest->Capacity=7;}else{auto capacity=size|7;if(capacity>0x7ffffffffffffffeull)capacity=0x7ffffffffffffffeull;auto* data=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(dest,capacity+1));dest->Pointer=data;std::memcpy(data,source->c_str(),size*2+2);dest->Capacity=capacity;}dest->Size=size;}
}
namespace leaf {
void Print_Scored_Set_WG(void* self){
 auto* s=static_cast<ScoredSetWG*>(self);game_stl::String heading;
 // signature from call site 0x1404dc005: rcx self, rdx output string; rax string address.
 using Name=void*(*)(void*,void*);void* text=(*reinterpret_cast<Name**>(s))[4](s,&heading);Append_Console_Line_UT(Diagnostics_Manager_WG(),text);game_stl::Tidy(&heading);
 for(std::uint32_t i=0;i<s->Records.size();++i){auto* record=static_cast<ScoredRecordWG*>(s->Records.First[i]);if(record->Condition){
  // signature from call site 0x1404dc0e6: rcx condition, edx parameter, r8 parent; al predicate. r9 is vtable scratch.
  using Accept=bool(*)(void*,std::uint32_t,void*);if(!(*reinterpret_cast<Accept**>(record->Condition))[4](record->Condition,record->Descriptor->First->Parameter,record->Owner->Parent->Parent)){std::uint64_t bits=0xc3abc16d60000000ull;std::memcpy(&record->Score,&bits,8);continue;}}
  ScoredContextWG context;auto* owner=record->Owner;reimpl::original<void*(*)(void*)>(0x14040cfc0)(&context);context.Owner=owner;context.Condition=nullptr;context.Token=nullptr;
  Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c4c>(),Scored_Token_WG(record->Owner)->Token);
  if(Owner_Index_Lookup_Field30(record->Owner->Parent)){auto* token=static_cast<ScoredTokenWG*>(Owner_Index_Lookup_Field30(record->Owner->Parent));Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c50>(),token->Token);}
  if(auto* token=static_cast<ScoredTokenWG*>(First_Flagged62_Element_Entry(::players::Primary_Field<void>())))Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c5c>(),token->Token);
  if(record->Condition){ // signature from call site 0x1404dc1ae: rcx condition only; rax pointer.
   using Get=void*(*)(void*);void* value=(*reinterpret_cast<Get**>(record->Condition))[5](record->Condition);Lookup_Key_Ptr_Flag_Entry(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),value);context.Condition=record->Condition;}
  context.Token=Scored_Token_WG(record->Owner);record->Score=0;
  // IAT 0x1407fd668: PerceptionFunctionG!PerceptionFunctionClass::Evaluate(context,double&).
  using Evaluate=bool(*)(void*,const void*,double*);if(!engine::ai::Evaluate_Perception(record->Descriptor->Evaluator,&context,&record->Score)){std::uint64_t bits=0x43abc16d60000000ull;std::memcpy(&record->Score,&bits,8);}foundation::Destroy_Trivial_Hash_Map32(&context);
 }
 auto compare=reimpl::original<bool(*)(const void*,const void*)>(0x1404e0b40);Sort_Pointers_By_Callback_VP(s->Records.First,s->Records.Last,static_cast<std::int64_t>(s->Records.size()),compare);
 for(std::uint32_t i=0;i<s->Records.size();++i){void* record=s->Records.First[i];void* manager=Diagnostics_Manager_WG();game_stl::String line;void* formatted=Format_Scored_Record_UE(record,&line);Append_Console_Line_UT(manager,formatted);game_stl::Tidy(&line);}
}
REIMPL_REPLACE(0x1404dbff0,leaf::Print_Scored_Set_WG);
void Print_All_Player_Diagnostics_WG(){
 auto* players=::players::Primary_Field<game_stl::Vector<void*>>();const auto count=static_cast<std::int32_t>(players->size());for(std::int32_t i=0;i<count;++i){void* player=Player_WG(i);if(!player)continue;if( ::players::Control_Source_Present<bool, void*>(player)){void* node=static_cast<DiagnosticPlayerWG*>(player)->Node;if(node)Print_Diagnostic_Node_WB(Diagnostics_Manager_WG(),node);}else{
  game_stl::String kind{};kind.Capacity=15;kind.Size=5;std::memcpy(kind.Buffer,"Human",5);kind.Buffer[5]=0;void* manager=Diagnostics_Manager_WG();char buffer[0x58];Format_Narrow_Unbounded_Flagged_IY(buffer,"[ -- ] -- ");game_stl::String line{};line.Capacity=15;Assign_String_TA(&line,buffer,std::strlen(buffer));
  if(line.Capacity-line.Size>=5){char* dest=const_cast<char*>(line.c_str())+line.Size;line.Size+=5;std::memcpy(dest,kind.Buffer,5);dest[5]=0;}else Grow_String_Append_SW(&line,5,0,&kind,5);
  game_stl::String moved=line;line.Size=0;line.Capacity=15;line.Buffer[0]=0;Append_Console_Line_UT(manager,&moved);game_stl::Tidy(&moved);game_stl::Tidy(&line);game_stl::Tidy(&kind);
 }}
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();if(mode){ // signature from call sites 0x14047633a and 0x14047634f: rcx mode; rax optional diagnostics owner.
  using Get=void*(*)(void*);if((*reinterpret_cast<Get**>(mode))[0x230/8](mode)){mode=*engine::modes::Manager_Field<void*,0x38>();void* owner=(*reinterpret_cast<Get**>(mode))[0x230/8](mode);void* node=owner?static_cast<char*>(owner)+0x10:nullptr;Print_Diagnostic_Node_WB(Diagnostics_Manager_WG(),node);}}
}
REIMPL_REPLACE(0x140475f30,leaf::Print_All_Player_Diagnostics_WG);
void Toggle_Player_Allegiance_WG(void* self){
 auto* event=static_cast<AllegianceEventWG*>(self);if(event->Other==-1)return;void* player=Player_WG(event->Player);if(!player)return;auto state=Get_Table_Dword_SD(player,event->Other);std::uintptr_t message;if(state==1)message=0x1408b5828;else if(state==0)message=0x1408b5848;else return;Set_Indexed_Dword_SC(player,event->Other,state==0?1u:0u);
 PositionTriple zero{};auto* hits=static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX((*engine::modes::Manager_Field<Mode*,0x38>())->Registry,9,event->Player,-1,&zero.X,0,0x7fffffff,-1));for(std::int32_t i=0;i<hits->ActiveCount;++i){void* object=hits->Vector[i];if(auto* attached=static_cast<CombatObject*>(Find_Attached_Target_BQ(object,nullptr))){if(!leaf_f::Get_Flag_Is_One(static_cast<leaf_f::FlagTableOwner*>(player),attached->Owner))Dispatch_Attack_WB(object,nullptr,0,0,0,0xffffffffu,0);}}
 void* other=Player_WG(event->Other);auto* first=&static_cast<NamedPlayerWG*>(player)->Name;
 // signature from call sites 0x140689d5c and 0x140689dfb: rcx wstring; rdx is callback scratch; rax wstring.
 using Transform=const game_stl::WString*(*)(const game_stl::WString*);auto callback=*engine::simulation::Auto_Resolve_Field<Transform,0x8>();if(callback)first=const_cast<game_stl::WString*>(callback(first));game_stl::WString firstName;Copy_Wide_WG(&firstName,first);
 auto* second=&static_cast<NamedPlayerWG*>(other)->Name;callback=*engine::simulation::Auto_Resolve_Field<Transform,0x8>();if(callback)second=const_cast<game_stl::WString*>(callback(second));game_stl::WString secondName;Copy_Wide_WG(&secondName,second);game_stl::WString result{};result.Capacity=7;auto* localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char>(message)));Format_Wide_String_TZ(&result,localized->c_str(),firstName.c_str(),secondName.c_str());GUIColor color;auto* made=engine::graphics::Color_Constructor<float*(*)(void*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(&color,0xff,0x18,0x27,0xff);Queue_Text_Message_TI(engine::ui::Command_Bar_At<void,0x140b27f60>(),&result,made,1,nullptr);game_stl::Tidy(&result);game_stl::Tidy(&secondName);game_stl::Tidy(&firstName);
}
REIMPL_REPLACE(0x140689be0,leaf::Toggle_Player_Allegiance_WG);
}

#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ju/leaf_api_ju.hpp"
namespace {
struct PlacementRectWG {float AxisX[2];float AxisY[2];float CenterX,CenterY;float ExtentX,ExtentY;};static_assert(sizeof(PlacementRectWG)==32);static_assert(offsetof(PlacementRectWG,CenterX)==0x10);static_assert(offsetof(PlacementRectWG,ExtentX)==0x18);
struct PlacementTypeWG {char Pad0[0x3b];std::uint8_t IgnoreA;char Pad3C[2];std::uint8_t IgnoreB;char Pad3F[0x619];float Scale;char Pad65C[0x7a0];float Height;};static_assert(offsetof(PlacementTypeWG,IgnoreA)==0x3b);static_assert(offsetof(PlacementTypeWG,IgnoreB)==0x3e);static_assert(offsetof(PlacementTypeWG,Scale)==0x658);static_assert(offsetof(PlacementTypeWG,Height)==0xdfc);
struct PlacementObjectWG {char Pad0[0x58];std::int32_t Owner;char Pad5C[0x28];float AngleX,AngleY;char Pad8C[0x84];PositionHistory* History;char Pad118[0x180];PlacementTypeWG* Type;void* Model;char Pad2A8[8];PlacementObjectWG* Linked;char Pad2B8[0xb0];std::uint8_t Active;char Pad369[0x37];std::uint8_t Flags;};
static_assert(offsetof(PlacementObjectWG,Owner)==0x58);static_assert(offsetof(PlacementObjectWG,AngleX)==0x84);static_assert(offsetof(PlacementObjectWG,AngleY)==0x88);static_assert(offsetof(PlacementObjectWG,History)==0x110);static_assert(offsetof(PlacementObjectWG,Type)==0x298);static_assert(offsetof(PlacementObjectWG,Model)==0x2a0);static_assert(offsetof(PlacementObjectWG,Linked)==0x2b0);static_assert(offsetof(PlacementObjectWG,Active)==0x368);static_assert(offsetof(PlacementObjectWG,Flags)==0x3a0);
struct PlacementModeWG {char Pad0[0x18];void* Registry;char Pad20[0x318];void* Terrain;};static_assert(offsetof(PlacementModeWG,Registry)==0x18);static_assert(offsetof(PlacementModeWG,Terrain)==0x338);
struct PlacementNodeWG {PlacementNodeWG* Next;PlacementNodeWG* Prev;std::uintptr_t Key;std::int32_t Group;};static_assert(offsetof(PlacementNodeWG,Prev)==8);static_assert(offsetof(PlacementNodeWG,Key)==0x10);static_assert(offsetof(PlacementNodeWG,Group)==0x18);
struct PlacementBucketWG {PlacementNodeWG* First;PlacementNodeWG* Last;};static_assert(sizeof(PlacementBucketWG)==16);
struct PlacementOwnerWG {char Pad0[0x28];PlacementModeWG* Mode;char Pad30[0x48];PlacementNodeWG* Head;char Pad80[8];PlacementBucketWG* Buckets;char Pad90[0x10];std::uint64_t Mask;char PadA8[0x20];game_stl::Vector<void*> Models;};
static_assert(offsetof(PlacementOwnerWG,Mode)==0x28);static_assert(offsetof(PlacementOwnerWG,Head)==0x78);static_assert(offsetof(PlacementOwnerWG,Buckets)==0x88);static_assert(offsetof(PlacementOwnerWG,Mask)==0xa0);static_assert(offsetof(PlacementOwnerWG,Models)==0xc8);
PlacementNodeWG* Placement_Find_WG(PlacementOwnerWG* owner,void* object){auto key=reinterpret_cast<std::uintptr_t>(object);auto& bucket=owner->Buckets[Hash_Integer_WG(static_cast<std::uint32_t>(key))&owner->Mask];auto* node=bucket.Last;if(node==owner->Head)return owner->Head;while(node->Key>key){if(node==bucket.First)return owner->Head;node=node->Prev;}if(node->Key<key)return owner->Head;return node?node:owner->Head;}
std::int32_t Placement_Mode_WG(PlacementOwnerWG* owner){ // signature from call sites 0x1403c096c, 0x1403c0ab7, 0x1403c0bda: rcx mode only; eax id.
 using Get=std::int32_t(*)(void*);return (*reinterpret_cast<Get**>(owner->Mode))[0xe0/8](owner->Mode);}
}
namespace leaf {
bool Place_Grid_Object_WG(void* self,void* object,std::int32_t gridX,std::int32_t gridY,const float* matrix,float angle,std::uint8_t skipTerrain,std::uint8_t apply,float* output,std::int32_t index,std::uint8_t defer){
 auto* s=static_cast<PlacementOwnerWG*>(self);auto* obj=static_cast<PlacementObjectWG*>(object);SpatialBoundsWG bounds;
 // signature from call site 0x1403c0846: rcx model, rdx 24-byte bounds, r8d/gridX and r9d/gridY untouched entry parameters; return ignored.
 using GetBounds=void(*)(void*,void*,std::int32_t,std::int32_t);(*reinterpret_cast<GetBounds**>(obj->Model))[11](obj->Model,&bounds,gridX,gridY);PlacementRectWG rect;reimpl::original<void*(*)(void*,void*,void*)>(0x1403bdd90)(s,&rect,obj);
 const float width=(bounds.Extents.X+bounds.Center.X)-(bounds.Center.X-bounds.Extents.X),height=(bounds.Extents.Y+bounds.Center.Y)-(bounds.Center.Y-bounds.Extents.Y);const float margin=(0x1.333334p+0f);float spacing=(width>height?width:height)*margin;const float x=static_cast<float>(gridX)*spacing,y=static_cast<float>(gridY)*spacing;
 PositionTriple point;point.X=((y*matrix[1]+x*matrix[0])+matrix[2]*0.0f)+matrix[3];point.Y=((y*matrix[5]+x*matrix[4])+matrix[6]*0.0f)+matrix[7];point.Z=((y*matrix[9]+x*matrix[8])+matrix[10]*0.0f)+matrix[11];float ground=0;if(Placement_Mode_WG(s)==1)ground=Terrain_Bilinear_Height_CE(s->Mode->Terrain,point.X,point.Y)+0.0f;point.Z=ground+obj->Type->Height;output[0]=point.X;output[1]=point.Y;output[2]=point.Z;
 if(!apply && index<static_cast<std::int32_t>(s->Models.size())){PositionTriple angles{obj->AngleX,obj->AngleY,angle};Apply_Ground_Transform_TV(s,&point.X,&angles.X,s->Models.First[index],obj->Type);Set_Renderable_Scale_PB(s->Models.First[index],obj->Type->Scale);float radians=((0x1.921fb6p+1f) * (2.0f))/ (360.0f);Update_Projected_Position_BZ(s->Models.First[index],&point.X,radians*angle,*engine::simulation::Synchronizer_Field<std::int32_t,0x0>(),0);
  if(Placement_Mode_WG(s)==2){if(auto* linked=obj->Linked){ // signature from call site 0x1403c0ae1: rcx linked, edx=22; rax behavior.
   using Behavior=void*(*)(void*,std::uint32_t);if((*reinterpret_cast<Behavior**>(linked))[2](linked,22)){PositionTriple sum{};std::int32_t count=0;for(;count<static_cast<std::int32_t>(s->Models.size());++count){void* model=s->Models.First[count]; // signature from call site 0x1403c0b2e: rcx model only; rax 3x4 matrix.
    using GetMatrix=const float*(*)(void*);const float* transform=(*reinterpret_cast<GetMatrix**>(model))[7](model);sum.X+=transform[3];sum.Y+=transform[7];sum.Z+=transform[11];}if(count>1){float reciprocal=(1.0f)/static_cast<float>(count);sum.X*=reciprocal;sum.Y*=reciprocal;sum.Z*=reciprocal;}linked->History->Current=sum;linked->History->Previous=sum;}
  }}
 }
 if(Placement_Mode_WG(s)==1 && !Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),obj,&point.X,0))return false;
 if(!skipTerrain){void* grid=Indexed_Element_Or_Null_Entry(s->Mode,obj->Owner);if(Grid_Point_Is_Clear_KL(grid,&point.X))return false;}
 auto* query=reinterpret_cast<SpatialQueryWG*>(::tiny::Get_Qword_Field<0xd8>(s->Mode->Registry));rect.ExtentX*=margin;rect.ExtentY*=margin;rect.CenterX=point.X;rect.CenterY=point.Y;bounds.Center.X+=point.X;bounds.Center.Y+=point.Y;bounds.Center.Z+=point.Z;bounds.Extents.X*=margin;bounds.Extents.Y*=margin;bounds.Extents.Z*=margin;Query_Spatial_Bounds_VW(query,&bounds);
 auto* head=s->Head;auto* own=Placement_Find_WG(s,obj);std::int32_t group=own!=head?own->Group:-1;
 for(auto* node=query->First;node;node=node->Next){auto* candidate=node->ObjectMember?reinterpret_cast<PlacementObjectWG*>(static_cast<char*>(node->ObjectMember)-0x28):nullptr;if(candidate->Flags&2 || candidate->Type->IgnoreA || candidate->Type->IgnoreB || candidate->Active!=0xff)continue;if(own!=head){auto* found=Placement_Find_WG(s,candidate);if(found!=s->Head && found->Group==group)continue;}
  PlacementRectWG other;void* result=reimpl::original<void*(*)(void*,void*,void*)>(0x1403bdd90)(s,&other,candidate);if(reimpl::original<bool(*)(const void*,const void*)>(0x14020d690)(&rect,result))return false;
 }
 if(apply){if(defer){void* event=game_stl::Game_New(0x60);if(event)event=reimpl::original<void*(*)(void*)>(0x1405aea90)(event);reimpl::original<void(*)(void*,void*,const float*,float)>(0x1405aeec0)(event,obj,&point.X,angle);Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);}else Set_Ground_Position_TX(obj,&point.X,angle);}return true;
}
REIMPL_REPLACE(0x1403c0800,leaf::Place_Grid_Object_WG);
}

namespace engine::resources {std::int32_t Campaign_Parse_Depth() noexcept{return ::campaign_parse_depth;}}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65b450(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Relative_Unit_Value_WG(self,context,const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Planet_Callback_6db250(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Weighted_Output_WG(self,context,const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Galactic_Player_Callback_6682b0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Average_Default_Entries_WG(p,in,const_cast<double*>(out)))!=0;}
}
