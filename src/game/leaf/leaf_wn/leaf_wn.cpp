#include "game/modes/land_collisions.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/ai/hint_sets.hpp"
#include "game/lua/script/weighted_type_list.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/ai/parameter_bindings.hpp"
#include "game/statics/static_templates.hpp"
#include "game/ai/goal_system.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/modes/waypoint_tracking.hpp"
#include "game/render/lens_flare_database.hpp"
#include "game/render/weather_system.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/xml/document.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/collision/collision_common.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/foundation/hardpoint_database.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/xml/document.hpp"
#include "game/ai/goal_manager.hpp"
#include <memory>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/lua/script/thread_command.hpp"
#include "game/lua/script/event_value.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/member_map.hpp"
#include "game/lua/lua_api.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/lua/script/find_commands.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/foundation/hardpoint_types.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/platform/steam_connection.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/xml/document.hpp"
#include "game/net/primary_network.hpp"
#include "game/timing/clock.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
// Recovered leaf_wn functions; descriptive names are original-name unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ao/leaf_api_ao.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_pd/leaf_api_pd.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include <bit>
#include <intrin.h>
#include <cstddef>
#include <cstring>
namespace {
// AIBudgetClass::BudgetedCategoryStruct vector, as read by 0x140610c50.
struct Category_WN { char Padding[0x68]; game_stl::Vector<void*> Items; };
static_assert(offsetof(Category_WN,Items)==0x68);
// AIBudgetClass (RTTI 0x1408ac3c0), map at +0x28.
struct Budget_WN { char Padding[0x28]; foundation::IdentityMap Categories; };
static_assert(offsetof(Budget_WN,Categories)==0x28);
// LuaMemberFunctionWrapper<T>, constructor stores at +0x28/+0x30/+0x38.
struct Wrapper_WN { char Base[0x28]; void* Function; void* Owner; std::uint8_t Flag; };
static_assert(offsetof(Wrapper_WN,Function)==0x28); static_assert(offsetof(Wrapper_WN,Owner)==0x30); static_assert(offsetof(Wrapper_WN,Flag)==0x38);
// The pointer chain used by TacticalBuildInstantiationMarshallerClass slot 5.
struct BuildResult_WN { char Pad[0x38]; void* Objects; };
struct BuildContext_WN { char Pad[0x50]; BuildResult_WN* Result; };
struct BuildOwner_WN { char Pad[0x28]; BuildContext_WN* Context; };
struct BuildMode_WN { char Pad[0x90]; BuildOwner_WN* Owner; };
struct BuildRequest_WN { char Pad[0x20]; BuildMode_WN* Mode; };
static_assert(offsetof(BuildResult_WN,Objects)==0x38); static_assert(offsetof(BuildContext_WN,Result)==0x50); static_assert(offsetof(BuildOwner_WN,Context)==0x28); static_assert(offsetof(BuildMode_WN,Owner)==0x90); static_assert(offsetof(BuildRequest_WN,Mode)==0x20);
struct Label_WN { char Pad[0x98]; game_stl::WString Text; std::uint64_t First[2]; std::uint64_t Second[2]; std::uint32_t Kind; char PadDC[4]; void* Control; };
static_assert(offsetof(Label_WN,Text)==0x98); static_assert(offsetof(Label_WN,First)==0xb8); static_assert(offsetof(Label_WN,Second)==0xc8); static_assert(offsetof(Label_WN,Kind)==0xd8); static_assert(offsetof(Label_WN,Control)==0xe0);

}
namespace leaf {
std::uint8_t Evaluate_Default_Copied_Context_WN(void* self,void* request,double* output) {
 const auto selector=*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d0c>();
 return Evaluate_Copied_Context_WE(self,request,selector,selector,output);
}
REIMPL_REPLACE(0x1406dbd20,leaf::Evaluate_Default_Copied_Context_WN);
bool Count_Default_Eligible_Evaluations_WN(void* self,void* request,double* output) { return Count_Eligible_Evaluations_WH(self,request,output,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e00>()); }
REIMPL_REPLACE(0x14066aa50,leaf::Count_Default_Eligible_Evaluations_WN);
std::uint32_t Evaluate_Default_Request_Ratio_WN(void* self,void* request,double* output) { return Evaluate_Request_Ratio_WG(self,request,output,0); }
REIMPL_REPLACE(0x14072d5e0,leaf::Evaluate_Default_Request_Ratio_WN);
void* Delete_Budget_Category_WN(void* self,std::uint32_t flags) {
 auto* category=static_cast<Category_WN*>(self);if(category->Items.First)game_stl::Free_Storage(&category->Items);
 Destroy_AI_Diagnostics_WG(self,0,0,0);if(flags&1)game_stl::Game_Delete(self,0x80);return self;
}
REIMPL_REPLACE(0x140610c50,leaf::Delete_Budget_Category_WN);
void* Delete_AI_Budget_WN(void* self,std::uint32_t flags) {
 auto* budget=static_cast<Budget_WN*>(self);engine::ai::Install_Budget_Table(self);
 for(auto* node=budget->Categories.sentinel->next;node!=budget->Categories.sentinel;node=node->next){
  auto* category=reinterpret_cast<Category_WN*>(node->value);
  for(auto** item=category->Items.First;item!=category->Items.Last;++item){
   if(*item){ // signature from call site 0x140610be0: rcx receiver, edx=1, scalar deleting destructor slot 0.
    using Fn=void*(*)(void*,std::uint32_t);(*reinterpret_cast<Fn**>(*item))[0](*item,1);
   }
   category=reinterpret_cast<Category_WN*>(node->value);
  }
  if(category){ // signature from call site 0x140610bfd: rcx category, edx=1, destructor slot 0.
   using Fn=void*(*)(void*,std::uint32_t);(*reinterpret_cast<Fn**>(category))[0](category,1);
  }
 }
 foundation::clear_identity_map(&budget->Categories);
 statics::Destroy_Hash_Map_Trivial<0x20>(reinterpret_cast<std::uint8_t*>(&budget->Categories));
 Destroy_AI_Diagnostics_WG(self,0,0,0);if(flags&1)game_stl::Game_Delete(self,0x90);return self;
}
REIMPL_REPLACE(0x140610b90,leaf::Delete_AI_Budget_WN);
void Collect_Tactical_Build_Objects_WN(void*,void* request) {
 auto* r=static_cast<BuildRequest_WN*>(request);auto* vector=engine::ai::Selection_Cache_Buffer<game_stl::Vector<void*>>(engine::ai::Selection_Buffer::BuildObjects);
 if(vector->size()!=0)vector->Last=vector->First;
 Collect_Movable_Objects_WF(r->Mode->Owner->Context->Result->Objects,vector);
}
REIMPL_REPLACE(0x140727fb0,leaf::Collect_Tactical_Build_Objects_WN);
void* Construct_Find_Planet_WN(void* self) {return engine::lua::Construct_Find_Command(self,engine::lua::Find_Command::Planet);}
REIMPL_REPLACE(0x140697010,leaf::Construct_Find_Planet_WN);
void Set_Label_Content_WN(void* self,void* text,std::uint32_t kind,void* first,void* second,std::uint32_t options,std::uint8_t save) {
 auto* label=static_cast<Label_WN*>(self);if(!label->Control)return;
 Forward_Nine_To_1401cb500(reinterpret_cast<std::uintptr_t>(label->Control),text,kind,first,second,options,0,1,0);
 if(save!=1)return;
 auto* source=static_cast<game_stl::WString*>(text);if(&label->Text!=source)Assign_Wide_Text_TC(&label->Text,source->c_str(),source->Size);
 label->Kind=kind;std::memcpy(label->First,first,16);std::memcpy(label->Second,second,16);Refresh_Label_Text_WH(self);
}
REIMPL_REPLACE(0x1401e7a60,leaf::Set_Label_Content_WN);
}

namespace {
struct ScriptWrapper_WN { char Base[0x28]; void* SecondaryVtable; std::uint64_t Empty30; std::uint64_t Empty38; std::uint64_t Empty40; std::uint8_t Active; };
static_assert(offsetof(ScriptWrapper_WN,SecondaryVtable)==0x28);static_assert(offsetof(ScriptWrapper_WN,Empty30)==0x30);static_assert(offsetof(ScriptWrapper_WN,Empty38)==0x38);static_assert(offsetof(ScriptWrapper_WN,Empty40)==0x40);static_assert(offsetof(ScriptWrapper_WN,Active)==0x48);
struct ScriptMember_WN { char Base[0x28]; void* Function; std::uint32_t Adjustment; char Pad34[4]; void* Owner; std::uint8_t Flag; };
static_assert(offsetof(ScriptMember_WN,Function)==0x28);static_assert(offsetof(ScriptMember_WN,Adjustment)==0x30);static_assert(offsetof(ScriptMember_WN,Owner)==0x38);static_assert(offsetof(ScriptMember_WN,Flag)==0x40);
struct Event_WN { char Base[0x20]; std::uint32_t Kind; char Pad24[4]; std::uint64_t Fields[6]; };
static_assert(offsetof(Event_WN,Kind)==0x20);static_assert(offsetof(Event_WN,Fields)==0x28);
struct Type_WN { void* Unknown; Type_WN* Base; };
static_assert(offsetof(Type_WN,Base)==8);
struct LuaBoolean_WN { void* Vtable; char Pad8[8]; std::uint8_t Value; };
static_assert(offsetof(LuaBoolean_WN,Value)==0x10);
struct LuaArgs_WN { char Pad[0x10]; void** First; void** Last; };
static_assert(offsetof(LuaArgs_WN,First)==0x10);static_assert(offsetof(LuaArgs_WN,Last)==0x18);
struct ObjectType_WN { char Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(ObjectType_WN,Name)==0xf8);
struct CaptureObject_WN { char Pad[0x298]; ObjectType_WN* Type; };
static_assert(offsetof(CaptureObject_WN,Type)==0x298);
struct GameWrapper_WN { char Pad[0x60]; CaptureObject_WN* Object; };
static_assert(offsetof(GameWrapper_WN,Object)==0x60);
struct Collision_WN { void* Vtable; char Pad8[8]; char Diagnostics[0x20]; char Pad30[8]; std::uint32_t Id; char Pad3c[4]; game_stl::Vector<void*> Objects; };
static_assert(offsetof(Collision_WN,Diagnostics)==0x10);static_assert(offsetof(Collision_WN,Id)==0x38);static_assert(offsetof(Collision_WN,Objects)==0x40);
struct Personality_WN { char Pad[0x38]; game_stl::Vector<void*> Lists[6]; };
static_assert(offsetof(Personality_WN,Lists)==0x38);
}
namespace leaf {
void* Construct_Lua_Create_Thread_WN(void* self) {
 return engine::lua::Construct_Thread_Command(self);
}
REIMPL_REPLACE(0x1402545a0,leaf::Construct_Lua_Create_Thread_WN);
void* Construct_Lua_Script_Wrapper_WN(void* self) {return engine::lua::Construct_Script_Proxy(self);}
REIMPL_REPLACE(0x140257d00,leaf::Construct_Lua_Script_Wrapper_WN);
void* Create_Get_Event_WN(std::uint32_t kind) {
 auto* event=static_cast<Event_WN*>(game_stl::Game_New(0x58));
 try{engine::lua::Construct_Event_Value(event);}catch(...){game_stl::Game_Delete(event,0x58);throw;}
 event->Kind=kind;return event;
}
REIMPL_REPLACE(0x14025a050,leaf::Create_Get_Event_WN);
std::uint32_t Disable_Capture_WN(void* self,void* script,void* arguments) {
 auto* s=static_cast<GameWrapper_WN*>(self);if(!s->Object)return 0;auto* args=static_cast<LuaArgs_WN*>(arguments);
 const auto count=args->Last-args->First;
 if(count!=1){Script_Error_VR(script,"GameObjectWrapper::Disable_Capture -- invalid number of parameters.  Expected 1, got %d.",count);return 0;}
 auto* value=static_cast<LuaBoolean_WN*>(*args->First);
 if(value){ // signature from call site 0x140575620: rcx receiver; pointer result; slot 4.
  using GetType=Type_WN*(*)(void*);for(auto* type=(*reinterpret_cast<GetType**>(value))[4](value);type;type=type->Base){if(!engine::lua::Type_Matches(type,0x140a157b0))continue;
   // signature from call site 0x140575665: rcx value, result ignored; slot 0 add reference.
   using Ref=void(*)(void*);(*reinterpret_cast<Ref**>(value))[0](value);
   // signature from call site 0x140575673: rcx object, edx behavior=0x3d, pointer result, slot 2.
   using Get=void*(*)(void*,std::uint32_t);void* behavior=(*reinterpret_cast<Get**>(s->Object))[2](s->Object,0x3d);
   if(!behavior)Script_Error_VR(script,"GameObjectWrapper::Disable_Capture -- %s isn't captureable to begin with - no capture point behavior.",s->Object->Type->Name.c_str());
   else { // signature from call sites 0x1405756cd / 0x1405756ee: rcx behavior; rdx is vtable scratch; result ignored.
    using Fn=void(*)(void*);(*reinterpret_cast<Fn**>(behavior))[value->Value?24:23](behavior);
   }
   // signature from call sites 0x1405756ac/6d9/6fa: rcx value only, slot 1 release.
   (*reinterpret_cast<Ref**>(value))[1](value);return 0;
  }
 }
 Script_Error_VR(script,"GameObjectWrapper::Disable_Capture -- invalid type for parameter 1.  Expected boolean.");return 0;
}
REIMPL_REPLACE(0x1405755c0,leaf::Disable_Capture_WN);
void Destroy_Collision_WN(void* self) {
 auto* s=static_cast<Collision_WN*>(self);engine::modes::Install_Collision_Tables(s,engine::modes::Collision_Kind::Base);
 for(std::uint32_t i=0;i<s->Objects.size();++i){void* object=s->Objects.First[i];if(object){ // signature from call site 0x1405c6051: rcx receiver, edx=1; slot 2 returns pointer.
  using Get=void*(*)(void*,std::uint32_t);void* behavior=(*reinterpret_cast<Get**>(object))[2](object,1);
  if(behavior){ // signature from call site 0x1405c6062: rcx behavior, edx collision ID; r8 vtable scratch; slot 48.
   using Remove=void(*)(void*,std::uint32_t);(*reinterpret_cast<Remove**>(behavior))[48](behavior,s->Id);
  }
 }}
 if(s->Objects.First)game_stl::Free_Storage(&s->Objects);Destroy_AI_Diagnostics_WG(s->Diagnostics,0,0,0);engine::lua::Install_Script_Proxy_Listener_Base(s);reimpl::original<void(*)(void*)>(0x14020a820)(s);
}
REIMPL_REPLACE(0x1405c6000,leaf::Destroy_Collision_WN);
std::uint32_t Load_Personality_WN(void* self,void* cursor) {
 if(!self||!cursor)return 0;auto* p=static_cast<engine::ai::Personality*>(self);
 for(auto i:{0,2,4,1,3,5})p->Lists[i].Last=p->Lists[i].First;
 bool good=true;do{std::string name,text;
 if(static_cast<std::int32_t>(Xml_Cursor_Get_Name(cursor,&name))<0||static_cast<std::int32_t>(Xml_Cursor_Get_Text(cursor,&text))<0)good=false;
 else if(!Load_Personality_Field_UQ(self,&name,&text,cursor))good=false;
 }while(Xml_Cursor_Next_Sibling(cursor)==0);return good?1u:0u;
}

REIMPL_REPLACE(0x140610580,leaf::Load_Personality_WN);
}

namespace {
// LuaVar reference and type slots; signatures from the call sites in 0x140540b20,
// 0x1406a6d80, 0x14069afd0 and 0x14024a8a0: rcx only, slot 4 pointer result,
// slots 0/1 ignored result. Each use preserves the original retain/release order.
void Retain_WN(void* value){using Fn=void(*)(void*);(*reinterpret_cast<Fn**>(value))[0](value);}
void Release_WN(void* value){using Fn=void(*)(void*);(*reinterpret_cast<Fn**>(value))[1](value);}
void* Cast_Lua_WN(void* value,std::uintptr_t expected){if(!value)return nullptr;using Fn=Type_WN*(*)(void*);for(auto* type=(*reinterpret_cast<Fn**>(value))[4](value);type;type=type->Base)if(engine::lua::Type_Matches(type,expected))return value;return nullptr;}
struct LuaString_WN { char Header[0x10]; game_stl::String Text; };static_assert(offsetof(LuaString_WN,Text)==0x10);
struct LuaNumber_WN {char Header[0x10];double Value;};static_assert(offsetof(LuaNumber_WN,Value)==0x10);
struct LuaList_WN {char Header[0x10];game_stl::Vector<void*> Values;};static_assert(offsetof(LuaList_WN,Values)==0x10);
struct LuaBool_WN {void* Vtable;std::uint32_t References;char PadC[4];std::uint8_t Value;char Pad11[7];};static_assert(offsetof(LuaBool_WN,References)==8);static_assert(offsetof(LuaBool_WN,Value)==0x10);static_assert(sizeof(LuaBool_WN)==0x18);
void Push_Lua_WN(LuaList_WN* list,void* value){if(list->Values.Last==list->Values.End)leaf::Insert_Ref_Vector_TB(&list->Values,list->Values.Last,&value);else{*list->Values.Last=value;if(value)Retain_WN(value);++list->Values.Last;}}
struct NameNode_WN {char Pad[0x30];void* Value;};static_assert(offsetof(NameNode_WN,Value)==0x30);
struct NameMap_WN {char Pad[8];NameNode_WN* Head;};static_assert(offsetof(NameMap_WN,Head)==8);
struct MapWrapper_WN {void* Vtable;char Pad[8];NameMap_WN* Map;};static_assert(offsetof(MapWrapper_WN,Map)==0x10);
struct FindPosition_WN {void* First;NameNode_WN* Node;};static_assert(offsetof(FindPosition_WN,Node)==8);
struct GridObject_WN {char Pad[0x78];float X,Y;};static_assert(offsetof(GridObject_WN,X)==0x78);static_assert(offsetof(GridObject_WN,Y)==0x7c);
struct GridEval_WN {char Pad[0x98];float Rectangle[4];GridObject_WN* Object;char Cells[0x40];void* UseCells;};static_assert(offsetof(GridEval_WN,Rectangle)==0x98);static_assert(offsetof(GridEval_WN,Object)==0xa8);static_assert(offsetof(GridEval_WN,Cells)==0xb0);static_assert(offsetof(GridEval_WN,UseCells)==0xf0);
struct RequestContext_WN {char Pad[0x50];void* Player;};static_assert(offsetof(RequestContext_WN,Player)==0x50);
struct GridRequest_WN {char Pad[0x58];RequestContext_WN* Context;};static_assert(offsetof(GridRequest_WN,Context)==0x58);
struct GUIEntry_WN {void* Unknown;void* Widget;};static_assert(offsetof(GUIEntry_WN,Widget)==8);
}
namespace leaf {
std::uint8_t Evaluate_Grid_Area_WN(void* self,void* request,double* output,std::uint8_t clear){auto* s=static_cast<GridEval_WN*>(self);if(s->Object&&!s->UseCells){auto* object=s->Object;float scale=Get_Object_Scale_WI(GameObject_Get_Effective_Type_OV(object),object);const float twice=(2.0f);s->Rectangle[2]=scale*twice;object=s->Object;scale=Get_Object_Scale_WI(GameObject_Get_Effective_Type_OV(object),object);s->Rectangle[3]=scale*twice;s->Rectangle[0]=s->Object->X-s->Rectangle[2]/twice;s->Rectangle[1]=s->Object->Y-s->Rectangle[3]/twice;}
 std::uint64_t categories=~std::uint64_t{};Lookup_Lua_Pointer_Bits_NL(request,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),&categories);void* player=static_cast<GridRequest_WN*>(request)->Context->Player;void* grid=*engine::modes::Tactical_Perception_Grid_Field<void*>();
 const float result=s->UseCells?Sum_List_Cell_Values_QF(grid,s->Cells,categories,player,clear):Sum_Grid_Rectangle_PD(grid,s->Rectangle,categories,player,clear);*output=static_cast<double>(result);return 1;
}
REIMPL_REPLACE(0x14072ea70,leaf::Evaluate_Grid_Area_WN);
std::uint32_t Lua_Lookup_Member_WN(void* state){
 auto* pointer=static_cast<MapWrapper_WN* const*>(lua_topointer(static_cast<lua50::lua_State*>(state),1));auto* wrapper=*pointer;
 if(!wrapper->Map){const char* name=lua_tostring(static_cast<lua50::lua_State*>(state),2);
 // signature from call site 0x14024aa70: rcx wrapper, rdx name; full rax result, slot 6.
 using Fn=void*(*)(void*,const char*);void* value=(*reinterpret_cast<Fn**>(wrapper))[6](wrapper,name);if(!value)return 0;Retain_WN(value);return engine::lua::With_Reference(value,[&]{Push_Script_Value_WF(state,value);return std::uint32_t{1};});}
 const auto length=lua_strlen(static_cast<lua50::lua_State*>(state),2);const char* name=lua_tostring(static_cast<lua50::lua_State*>(state),2);game_stl::String key{};key.Capacity=15;
 return engine::lua::With_Cleanup(&key,engine::lua::Tidy_String,[&]{Assign_String_TA(&key,name,length);
 std::uint32_t result=0;if(void* value=engine::lua::Find_Member(wrapper->Map,key)){Push_Script_Value_WF(state,value);result=1;}
 return result;});
}
REIMPL_REPLACE(0x14024a8a0,leaf::Lua_Lookup_Member_WN);
std::uint32_t Set_GUI_Button_Icon_WN(void*,void* script,void* parameters){auto* args=static_cast<LuaArgs_WN*>(parameters);auto count=args->Last-args->First;if(count!=6){Script_Error_VR(script,"GUI_Button_Icon -- invalid number of parameters.  Expected 6, got %d.",count);return 0;}
 auto* name=static_cast<LuaString_WN*>(Cast_Lua_WN(args->First[0],0x140a157d0));if(!name){Script_Error_VR(script,"GUI_Button_Icon -- invalid type for parameter 1.  Expected string.");return 0;}Retain_WN(name);
 auto* component=reimpl::original<GUIEntry_WN*(*)(const char*)>(0x140347b70)(name->Text.c_str());if(!component||!component->Widget){Script_Error_VR(script,"GUI_Button_Icon -- can't find component from name.");Release_WN(name);return 0;}
 auto* icon=static_cast<LuaString_WN*>(Cast_Lua_WN(args->First[1],0x140a157d0));if(!icon){Script_Error_VR(script,"GUI_Button_Icon -- invalid type for parameter 1.  Expected string.");Release_WN(name);return 0;}Retain_WN(icon);game_stl::String text;Copy_String_Construct(&text,&icon->Text);
 void* numbers[4]{};float values[4];bool valid=true;const std::uintptr_t typeErrors[]={0x1408bcc70,0x1408bcce0,0x1408bcd50,0x1408bcdc0};const std::uintptr_t rangeErrors[]={0x1408bccb8,0x1408bcd28,0x1408bcd98,0x1408bce08};unsigned retained=0;
 for(unsigned i=0;i<4;++i){auto* number=static_cast<LuaNumber_WN*>(Cast_Lua_WN(args->First[i+2],0x140a157c0));if(!number){Script_Error_VR(script,reimpl::at<const char>(typeErrors[i]));valid=false;break;}
 if(i==3){ // signature from call site 0x1406a71e8: rcx alpha, rdx red, r8 green, explicitly restored after type query.
 using Fn=void(*)(void*,void*,void*);(*reinterpret_cast<Fn**>(number))[0](number,numbers[0],numbers[1]);}else Retain_WN(number);numbers[retained++]=number;values[i]=static_cast<float>(number->Value);if(values[i]<0.0f||values[i]>1.0f){Script_Error_VR(script,reimpl::at<const char>(rangeErrors[i]));valid=false;break;}}
 if(valid){float color[4];engine::graphics::Color_Set<void*(*)(void*,float,float,float,float)>(color,values[0],values[1],values[2],values[3]);
 // signature from call site 0x1406a723c: rcx widget, rdx text, r8 color; ignored result, slot 20.
 using Fn=void(*)(void*,const char*,const float*);(*reinterpret_cast<Fn**>(component->Widget))[20](component->Widget,text.c_str(),color);}
 while(retained)Release_WN(numbers[--retained]);game_stl::Tidy(&text);Release_WN(icon);Release_WN(name);return 0;
}
REIMPL_REPLACE(0x1406a6d80,leaf::Set_GUI_Button_Icon_WN);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
namespace {
// Ordered speech-name tree, traversed in-order at 0x1400f6e2a.
struct SpeechNode_WN {SpeechNode_WN* Left;SpeechNode_WN* Parent;SpeechNode_WN* Right;std::uint8_t Color,Nil;char Pad1a[6];game_stl::String Name;};
static_assert(offsetof(SpeechNode_WN,Left)==0);static_assert(offsetof(SpeechNode_WN,Parent)==8);static_assert(offsetof(SpeechNode_WN,Right)==0x10);static_assert(offsetof(SpeechNode_WN,Nil)==0x19);static_assert(offsetof(SpeechNode_WN,Name)==0x20);
}
namespace leaf {
void Close_Speech_Tool_WN(){
 if(!*reimpl::at<std::uint8_t>(0x140a62258))return;
 void* file=reimpl::original<void*(*)(const char*,const char*)>(0x14078013c)(*reimpl::at<const char*>(0x140a11f38),reimpl::at<const char>(0x140816db0));
 if(file){auto* head=*reimpl::at<SpeechNode_WN*>(0x140a62270);auto* node=head->Left;
 while(node!=*reimpl::at<SpeechNode_WN*>(0x140a62270)){
 reimpl::original<int(*)(void*,const char*,...)>(0x1400e9400)(file,reimpl::at<const char>(0x140816db4),node->Name.c_str());
 if(node->Right->Nil){auto* parent=node->Parent;while(!parent->Nil&&node==parent->Right){node=parent;parent=parent->Parent;}node=parent;}
 else{node=node->Right;while(!node->Left->Nil)node=node->Left;}}
 reimpl::original<int(*)(void*)>(0x14077ff48)(file);}
 Clear_Active_Sfx_UA(audio::Primary_Sound_Manager_Field<void,0x0>());Clear_Stream_Entry_List(audio::Music_Field<void,0x0>());Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),1);
 *engine::ui::Primary_GUI_Field<std::uint8_t,0x12f1>()=1;Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11f28),1);
 *reimpl::at<std::uint32_t>(0x140a6225c)=0;*reimpl::at<std::int32_t>(0x140a11f28)=-1;*reimpl::at<std::int32_t>(0x140a11f2c)=-1;
 Clear_Owned_Text_Arrays_KW(*reimpl::at<void*>(0x140a62260));void* second=*reimpl::at<void*>(0x140a62268);*reimpl::at<void*>(0x140a62260)=nullptr;Clear_Owned_Text_Arrays_KW(second);*reimpl::at<void*>(0x140a62268)=nullptr;*reimpl::at<std::uint8_t>(0x140a62258)=0;
}
REIMPL_REPLACE(0x1400f6df0,leaf::Close_Speech_Tool_WN);
}

#include "game/collision/collision_common.hpp"
namespace {
struct FormationTarget_WN {char Pad[0x28];void* Object;};static_assert(offsetof(FormationTarget_WN,Object)==0x28);
struct FormationObject_WN {char Pad[0x250];float Radius;};static_assert(offsetof(FormationObject_WN,Radius)==0x250);
}
namespace leaf {
std::uint32_t Fit_Ring_Groups_WN(void* objects,void* target,float radius,const float* direction,float fraction,std::uint8_t apply,void* excluded){
 auto* input=static_cast<game_stl::Vector<void*>*>(objects);auto count=input->Last-input->First;
 if(static_cast<std::uint64_t>(count)>0x1fffffffffffffffull)Throw_Bad_Array_New_Length_Entry();
 auto bytes=static_cast<std::uint64_t>(count)*8;auto** first=static_cast<void**>(game_stl::Allocate_Bytes(bytes));if(bytes)std::memmove(first,input->First,bytes);auto** last=count?first+count:first;
 const float minimum=collision::Collision_Object_Radius(static_cast<FormationTarget_WN*>(target)->Object);float product=radius*fraction;const float threshold=minimum>product?minimum:product;
 float reverse[3];for(unsigned i=0;i<3;++i)reverse[i]=std::bit_cast<float>(std::bit_cast<std::uint32_t>(direction[i])^0x80000000u);
 const float angle=(1.0f-fraction)*90.0f;bool good=true;
 while(first!=last){auto** cursor=first;auto** candidate=first+1;float remaining=radius,accepted=radius;
 while(cursor!=last){float maximum=0.0f;for(auto** p=first;p!=candidate;++p){float value=static_cast<FormationObject_WN*>(*p)->Radius;maximum=value>maximum?value:maximum;}
 float budget=radius-maximum;remaining=budget-maximum;if(minimum>remaining)break;
 if(!Place_Ring_Formation_WD(first,candidate,target,reverse,budget,angle,0,excluded))break;
 ++cursor;++candidate;accepted=budget;}
 if(cursor==first){good=false;break;}if(apply)Place_Ring_Formation_WD(first,cursor,target,reverse,accepted,angle,1,excluded);
 auto left=last-cursor;std::memmove(first,cursor,static_cast<std::size_t>(left)*8);last=first+left;radius=remaining;
 if(threshold>remaining){good=left==0;break;}}
 if(first)game_stl::Deallocate_Bytes(first,bytes);return good?1u:0u;
}
REIMPL_REPLACE(0x14043d380,leaf::Fit_Ring_Groups_WN);
}

#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/core/debug.hpp"
namespace {
struct FloatPair_WN {float Key,Payload;};static_assert(sizeof(FloatPair_WN)==8);
struct Partition_WN {FloatPair_WN* First;FloatPair_WN* Last;};
// Sift used by the two inlined min-heap loops at 0x1405aa9d0 / 0x1405aaab0.
void Sift_Pair_WN(FloatPair_WN* first,std::int64_t hole,std::int64_t count,std::int64_t top,FloatPair_WN value){
 const auto bottom=(count-1)>>1;auto child=hole;
 while(child<bottom){auto base=child*2;child=base+1+(!(first[base+2].Key>first[base+1].Key)?1:0);first[hole]=first[child];hole=child;}
 if(hole==bottom&&!(count&1)){first[hole]=first[count-1];hole=count-1;}
 while(top<hole){auto parent=(hole-1)>>1;if(!(first[parent].Key>value.Key))break;first[hole]=first[parent];hole=parent;}first[hole]=value;
}
struct XMLCursor_WN {void* Owner;void* Node;game_stl::String Text;void* Storage;char Tail[0x20];};
static_assert(offsetof(XMLCursor_WN,Owner)==0);static_assert(offsetof(XMLCursor_WN,Node)==8);static_assert(offsetof(XMLCursor_WN,Text)==0x10);static_assert(offsetof(XMLCursor_WN,Storage)==0x30);static_assert(sizeof(XMLCursor_WN)==0x58);
void Init_Cursor_WN(XMLCursor_WN* cursor){cursor->Owner=nullptr;cursor->Node=nullptr;cursor->Text.Pointer=nullptr;cursor->Text.Size=0;cursor->Text.Capacity=15;cursor->Storage=nullptr;}
void Tidy_Cursor_WN(XMLCursor_WN* cursor){if(cursor->Node)leaf::Delete_XML_Node_VN(cursor->Node,1);if(cursor->Storage)game_stl::Game_Delete(cursor->Storage,0);game_stl::Tidy(&cursor->Text);}
struct Weather_WN {char Pad[0x460];game_stl::String Filename;};static_assert(offsetof(Weather_WN,Filename)==0x460);
}
namespace leaf {
void Sort_Float_Pairs_WN(void* begin,void* end,std::int64_t depth,std::uint8_t comparator){
 auto* first=static_cast<FloatPair_WN*>(begin);auto* last=static_cast<FloatPair_WN*>(end);
 while(last-first>32){if(depth<=0){auto count=last-first;for(auto top=count/2;top>0;){--top;auto value=first[top];Sift_Pair_WN(first,top,count,top,value);}
 for(;count>=2;--count){auto value=first[count-1];first[count-1]=first[0];Sift_Pair_WN(first,0,count-1,0,value);}return;}
 Partition_WN split;Partition_First_Float_OF(&split,first,last);depth=(depth>>1)+(depth>>2);
 if(split.First-first<last-split.Last){Sort_Float_Pairs_WN(first,split.First,depth,comparator);first=split.Last;}else{Sort_Float_Pairs_WN(split.Last,last,depth,comparator);last=split.First;}}
 if(first==last)return;for(auto* item=first+1;item!=last;++item){auto value=*item;auto* hole=item;
 if(value.Key>first->Key){while(hole!=first){*hole=hole[-1];--hole;}*first=value;}
 else{auto* previous=item-1;while(value.Key>previous->Key){*hole=*previous;hole=previous;--previous;}*hole=value;}}
}
REIMPL_REPLACE(0x1405aa880,leaf::Sort_Float_Pairs_WN);
bool Load_Weather_Modifiers_WN(void* self,void* filename){return engine::graphics::Load_Weather_Modifiers(*static_cast<engine::graphics::Weather_Modifier_System*>(self),*static_cast<game_stl::String*>(filename));}
REIMPL_REPLACE(0x14046a350,leaf::Load_Weather_Modifiers_WN);
}

#include "game/leaf/leaf_qn/leaf_api_qn.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
namespace {
struct HintPlanet_WN {char Pad[0x48];std::int32_t Index;};static_assert(offsetof(HintPlanet_WN,Index)==0x48);
struct HintRecord_WN {char Data[0x40];};static_assert(sizeof(HintRecord_WN)==0x40);
}
namespace leaf {
void Load_Galactic_Hints_WN(void* filename,void* planet){if(!planet)return;auto index=static_cast<HintPlanet_WN*>(planet)->Index;
 auto* records=static_cast<game_stl::Vector<HintRecord_WN>*>(engine::ai::Player_Hint_Maps_Vector());auto* names=static_cast<game_stl::Vector<game_stl::String>*>(engine::ai::Player_Hint_Names_Vector());
 if(index>=static_cast<std::int32_t>(records->Last-records->First)||index>=static_cast<std::int32_t>(names->Last-names->First))return;
 XMLCursor_WN cursor;Init_Cursor_WN(&cursor);game_stl::String extension{};extension.Capacity=15;extension.Size=4;std::memcpy(extension.Buffer,".xml",5);
 game_stl::String prefix;prefix.Pointer=static_cast<char*>(game_stl::Game_New(32));prefix.Size=29;prefix.Capacity=31;std::memcpy(prefix.Pointer,".\\Data\\XML\\AI\\GalacticMarkup\\\000",30);
 auto* name=static_cast<game_stl::String*>(filename);game_stl::String* appended=&prefix;if(name->Size<=2){std::memmove(prefix.Pointer+29,name->c_str(),name->Size);prefix.Size+=name->Size;prefix.Pointer[prefix.Size]=0;}
 else appended=static_cast<game_stl::String*>(Grow_String_Append_SW(&prefix,name->Size,0,name->c_str(),name->Size));
 game_stl::String moved=*appended;appended->Size=0;appended->Capacity=15;appended->Buffer[0]=0;game_stl::String path;
 // 0x1404e3317 reads an uninitialized byte into edx, but 0x140058010 never reads rdx before replacing it.
 Concatenate_Moved_Strings_SV(&path,0,&moved,&extension);auto status=Parse_Xml_File_WI(&cursor,&path,1);game_stl::Tidy(&path);game_stl::Tidy(&moved);game_stl::Tidy(&prefix);game_stl::Tidy(&extension);
 if(static_cast<std::int32_t>(status)>=0){index=static_cast<HintPlanet_WN*>(planet)->Index;auto* record=records->First+index;auto* hintName=names->First+index;
 for(;;){game_stl::String tag{};tag.Capacity=15;auto got=static_cast<std::int32_t>(Xml_Cursor_Get_Name(&cursor,reinterpret_cast<std::string*>(&tag)));if(got<0){game_stl::Tidy(&tag);break;}
 if(foundation::Compare_Case_Insensitive(tag.c_str(),"planets")==0){if(!Lookup_Text_Attribute_BP(&cursor,"HintSet",hintName)||engine_xml::Enter(&cursor)<0){game_stl::Tidy(&tag);break;}Read_Perception_Name_Maps_QN(&cursor,record);}
 auto next=static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(&cursor));game_stl::Tidy(&tag);if(next<0)break;}}
 Tidy_Cursor_WN(&cursor);
}
REIMPL_REPLACE(0x1404e31d0,leaf::Load_Galactic_Hints_WN);
}

#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
namespace {
struct GoalMap_WN {char Flags[8];NameNode_WN* Head;char Tail[0x30];};static_assert(offsetof(GoalMap_WN,Head)==8);static_assert(sizeof(GoalMap_WN)==0x40);
struct GoalDatabase_WN {char Pad[8];GoalMap_WN Map;};static_assert(offsetof(GoalDatabase_WN,Map)==8);
struct GoalPair_WN {game_stl::String Name;void* Value;};static_assert(offsetof(GoalPair_WN,Value)==0x20);static_assert(sizeof(GoalPair_WN)==0x28);
NameNode_WN* Find_Goal_WN(GoalMap_WN* map,void* key){auto hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(map),reinterpret_cast<const std::string*>(key));FindPosition_WN position;auto* out=static_cast<FindPosition_WN*>(leaf::Find_String_Hash_Position_KO(map,&position,key,hash));return out->Node?out->Node:map->Head;}
}
namespace leaf {
std::uint32_t Load_Goal_Database_WN(void* self,void* filename,std::uint8_t update){
 engine_xml::Document cursor;
 struct CursorGuard{engine_xml::Document& Value;~CursorGuard(){engine_xml::Clear(Value);}} cursor_guard{cursor};
 struct Text{game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}} path;
 auto* name=static_cast<game_stl::String*>(filename);Assign_String_TA(&path.Value,name->c_str(),std::strlen(name->c_str()));
 auto status=static_cast<std::int32_t>(Parse_Xml_File_WI(&cursor,&path.Value,1));bool good=true;
 auto* map=&static_cast<GoalDatabase_WN*>(self)->Map;
 if(status<0)good=false;
 else if(status==0){do{
  std::string tag;bool process=static_cast<std::int32_t>(Xml_Cursor_Get_Name(&cursor,&tag))>=0;
  auto* key=reinterpret_cast<game_stl::String*>(&tag);void* existing=nullptr;
  if(process){auto* node=Find_Goal_WN(map,Uppercase_Thread_String_UB(key));if(node!=map->Head)existing=node->Value;if(existing&&!update)process=false;}
  if(process&&!engine_xml::Has_Children(&cursor))process=false;
  if(process&&engine_xml::Enter(&cursor)!=0)process=false;
  if(process){
   if(existing&&update)Parse_Goal_Type_SO(existing,&cursor);
   else{
    std::unique_ptr<void,void(*)(void*)> value(Parse_New_Goal_Type_TG(key,&cursor),[](void* p){engine::ai::Release_Goal_Record(nullptr,p);});
    if(!value)good=false;
    else{
     auto* node=Find_Goal_WN(map,Uppercase_Thread_String_UB(key));
     if(node==map->Head||!node->Value){if(engine::ai::Insert_Proposal_Value(self,key,value.get()))value.release();}
    }
   }
   if(engine_xml::Leave(&cursor)!=0)good=false;
  }else good=false;
 }while(Xml_Cursor_Next_Sibling(&cursor)==0);}
 return good?1u:0u;
}
REIMPL_REPLACE(0x1405e6890,leaf::Load_Goal_Database_WN);
}

#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/statics/singletons.hpp"
namespace {
struct WaypointResource_WN {char Pad[0x38];char Listener[0x18];std::uint32_t Mask;};static_assert(offsetof(WaypointResource_WN,Listener)==0x38);static_assert(offsetof(WaypointResource_WN,Mask)==0x50);
struct WaypointNode_WN {WaypointNode_WN* Next;WaypointNode_WN* Previous;std::int32_t Key;char Pad14[4];WaypointResource_WN* Value;};static_assert(offsetof(WaypointNode_WN,Next)==0);static_assert(offsetof(WaypointNode_WN,Previous)==8);static_assert(offsetof(WaypointNode_WN,Key)==0x10);static_assert(offsetof(WaypointNode_WN,Value)==0x18);static_assert(sizeof(WaypointNode_WN)==0x20);
struct WaypointBucket_WN {WaypointNode_WN* First;WaypointNode_WN* Last;};
struct WaypointMap_WN {char Pad[0x18];WaypointNode_WN* Head;std::uint64_t Size;WaypointBucket_WN* Buckets;char Pad30[0x10];std::uint64_t Mask;};static_assert(offsetof(WaypointMap_WN,Head)==0x18);static_assert(offsetof(WaypointMap_WN,Size)==0x20);static_assert(offsetof(WaypointMap_WN,Buckets)==0x28);static_assert(offsetof(WaypointMap_WN,Mask)==0x40);
std::uint64_t Waypoint_Hash_WN(std::int32_t key){auto seed=(static_cast<std::uint32_t>(key)^0xdeadbeefu)&0x7fffffffu;auto mixed=static_cast<std::int32_t>((seed%127773)*16807-(seed/127773)*2836);if(mixed<0)mixed=static_cast<std::int32_t>(static_cast<std::uint32_t>(mixed)+0x7fffffff);return static_cast<std::uint64_t>(static_cast<std::int64_t>(mixed));}
WaypointNode_WN* Find_Waypoint_WN(WaypointMap_WN* map,std::uint64_t hash,std::int32_t key){auto& bucket=map->Buckets[hash&map->Mask];auto* node=bucket.Last;if(node==map->Head)return map->Head;while(node->Key>key){if(node==bucket.First)return map->Head;node=node->Previous;}if(node->Key<key)return map->Head;return node?node:map->Head;}
}
namespace leaf {
void Remove_Waypoint_Path_WN(void* self,void* listener){engine::modes::tracking::Operation operation(self);auto* map=static_cast<WaypointMap_WN*>(self);if(listener){auto* resource=reinterpret_cast<WaypointResource_WN*>(static_cast<char*>(listener)-offsetof(WaypointResource_WN,Listener));auto key=static_cast<std::int32_t>(resource->Mask);auto hash=Waypoint_Hash_WN(key);std::uint32_t mask=0;auto* found=Find_Waypoint_WN(map,hash,key);if(found!=map->Head&&found->Value)mask=found->Value->Mask;auto* node=Find_Waypoint_WN(map,hash,key);
 if(node!=map->Head){if(node->Value)Destroy_Waypoints_VS(node->Value,1);auto& bucket=map->Buckets[Waypoint_Hash_WN(node->Key)&map->Mask];if(bucket.Last==node){if(bucket.First==node)bucket.First=bucket.Last=map->Head;else bucket.Last=node->Previous;}else if(bucket.First==node)bucket.First=node->Next;
 --map->Size;node->Previous->Next=node->Next;node->Next->Previous=node->Previous;foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(node),0x20);game_stl::Game_Delete(node,0x20);Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),resource->Listener,self,0x10);Mark_First_Entry_For_Each_Bit(self,mask);}}
 Update_Path_Displays_VT(self);
}
REIMPL_REPLACE(0x1405390a0,leaf::Remove_Waypoint_Path_WN);
}

#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
namespace {
struct FlareNode_WN {char Pad[0x18];void* Resource;};static_assert(offsetof(FlareNode_WN,Resource)==0x18);
struct FlareInsertion_WN {FlareNode_WN* Node;std::uint8_t Inserted;char Pad[7];};static_assert(offsetof(FlareInsertion_WN,Inserted)==8);static_assert(sizeof(FlareInsertion_WN)==16);
struct FlarePair_WN {const char* Name;void* Resource;};static_assert(offsetof(FlarePair_WN,Resource)==8);
}
namespace leaf {
bool Load_Lens_Flares_WN(const char* filename){return engine::graphics::Load_Lens_Flares(filename);}
REIMPL_REPLACE(0x140482d30,leaf::Load_Lens_Flares_WN);
}

#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/net/bit_stream.hpp"
namespace {
struct LobbyOwner_WN {char Pad[0x30];std::int32_t State;char Pad34[4];game_stl::WString Name;char Pad58[0x88];char CallbackData[0x118];std::int32_t(*Callback)(void*,void*);char Pad200[0x18];std::uint32_t Sequence,Code;};
static_assert(offsetof(LobbyOwner_WN,State)==0x30);static_assert(offsetof(LobbyOwner_WN,Name)==0x38);static_assert(offsetof(LobbyOwner_WN,CallbackData)==0xe0);static_assert(offsetof(LobbyOwner_WN,Callback)==0x1f8);static_assert(offsetof(LobbyOwner_WN,Sequence)==0x218);static_assert(offsetof(LobbyOwner_WN,Code)==0x21c);
struct LobbyPlayer_WN {char Pad[0x20];game_stl::WString Name;char Pad40[0x30];char Key[0x30];std::int32_t Result;char PadA4[0x20];std::uint8_t Disabled;};static_assert(offsetof(LobbyPlayer_WN,Name)==0x20);static_assert(offsetof(LobbyPlayer_WN,Key)==0x70);static_assert(offsetof(LobbyPlayer_WN,Result)==0xa0);static_assert(offsetof(LobbyPlayer_WN,Disabled)==0xc4);
struct LobbyPacket_WN {char Pad[0x78];std::uint32_t Kind;char Pad7c[4];std::uint32_t Sequence;};static_assert(offsetof(LobbyPacket_WN,Kind)==0x78);static_assert(offsetof(LobbyPacket_WN,Sequence)==0x80);
}
namespace leaf {
void Update_Lobby_Player_Result_WN(void* self,void* player){auto* s=static_cast<LobbyOwner_WN*>(self);auto* p=static_cast<LobbyPlayer_WN*>(player);if(s->State!=1||s->Name.Size!=p->Name.Size)return;for(std::uint64_t i=0;i<s->Name.Size;++i)if(s->Name.c_str()[i]!=p->Name.c_str()[i])return;if(p->Result>=1||p->Disabled||!s->Callback)return;
 game_stl::WString name;Copy_Construct_WString(&name,&s->Name);void* source=Get_Players_In_Game_VT(self,&name);char players[0x18];
 // 0x140332c30's two bit-copy sequences ultimately overwrite all capacity bits from source.
 Copy_Internet_Players_VY(players,source);
 // signature from call site 0x1403335b1: rcx players, rdx callback data; eax result.
 auto result=s->Callback(players,s->CallbackData);if(static_cast<std::uint32_t>(result)+1u>1u){p->Result=result;void* handler=net::Primary_Handler_As<void>();if(handler){void* packet=Acquire_Packet_PO(net::Primary_Packet_Pool(),0);if(packet){
 // BitStreamClass slot 0 Reset; signature from call site 0x140333603: rcx only.
 using Reset=void(*)(void*);(*reinterpret_cast<Reset**>(packet))[0](packet);auto* event=static_cast<LobbyPacket_WN*>(packet);event->Kind=1;auto sequence=s->Sequence;s->Sequence=sequence+1;event->Sequence=sequence;
 net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind4),packet);auto* stream=static_cast<BitStreamClass*>(packet);stream->Write_Bits(s->Code,32);stream->Write_Bits(10,8);stream->Write_Bits(Hash_Six_Byte_Key_RY(p->Key),32);stream->Write_Bits(static_cast<std::uint32_t>(p->Result),32);Broadcast_And_Remove_Packet_TC(self,packet,handler);}}}
 reimpl::original<void(*)(void*)>(0x14002c410)(players);
}
REIMPL_REPLACE(0x1403334f0,leaf::Update_Lobby_Player_Result_WN);
}

#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
namespace {
struct LobbyDialog_WN {std::uint32_t Timestamp;std::int32_t Dialog;std::uint32_t Counter;std::uint8_t Active;};static_assert(offsetof(LobbyDialog_WN,Timestamp)==0);static_assert(offsetof(LobbyDialog_WN,Dialog)==4);static_assert(offsetof(LobbyDialog_WN,Counter)==8);static_assert(offsetof(LobbyDialog_WN,Active)==12);
game_stl::String Allocated_Name_WN(std::uintptr_t address,std::uint64_t size,std::uint64_t capacity){game_stl::String name;name.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1));name.Size=size;name.Capacity=capacity;std::memcpy(name.Pointer,reimpl::at<const char>(address),size);name.Pointer[size]=0;return name;}
}
namespace leaf {
bool Open_Internet_Lobby_WN(void* self){auto* s=static_cast<LobbyDialog_WN*>(self);void* gui=engine::ui::Primary_GUI_Field<void,0>();if(s->Active==1&&engine::ui::Find_Visible_Dialog_By_Id(gui,s->Dialog))return false;
 Release_Connection_Pair_VW(engine::steam::Get_Connection(),0,0,0);if(*engine::ui::Primary_GUI_Field<std::uint64_t,0x98>()>0)engine::ui::Close_All_Dialogs(gui);
 auto name=Allocated_Name_WN(0x1407ffcd8,25,31);s->Dialog=static_cast<std::int32_t>(Create_Named_Dialog_UZ(gui,&name,reimpl::at<void>(0x1400270d0),0,1,1.0f,1));game_stl::Tidy(&name);engine::ui::Mark_Dialog_Flag_F2(gui,s->Dialog);
 game_stl::WString empty{};empty.Capacity=7;Assign_Wide_Text_TC(&empty,L"",0);name=Allocated_Name_WN(0x1407ffcf8,22,31);Set_Named_Control_Text_UC(gui,s->Dialog,&name,&empty);game_stl::Tidy(&name);game_stl::Tidy(&empty);
 name=Allocated_Name_WN(0x1407ffd10,22,31);engine::ui::Set_Named_Control_Active_By_Id(gui,s->Dialog,&name,0);game_stl::Tidy(&name);
 const std::uintptr_t addresses[]={0x1407ffb28,0x1407ffd28,0x1407ffd40,0x1407ffd60};const std::uint64_t lengths[]={23,21,31,32};for(unsigned i=0;i<4;++i){name=Allocated_Name_WN(addresses[i],lengths[i],i==3?47:31);Set_Gadget_Visible_NY(gui,s->Dialog,reinterpret_cast<const std::string*>(&name),0);game_stl::Tidy(&name);}
 name={};name.Capacity=15;Assign_String_TA(&name,"IDC_INTERNET_CHAT_EDIT",22);Select_Named_Gadget_PC(gui,s->Dialog,&name,1);game_stl::Tidy(&name);s->Counter=0;Reset_Game_List_View(4);Request_Lobby_List_PS(static_cast<void*>(engine::steam::Get_Lobby()));
 s->Timestamp=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();s->Active=1;return true;
}
REIMPL_REPLACE(0x140025b60,leaf::Open_Internet_Lobby_WN);
}

#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
namespace {
struct FilterObject_WN {char Pad[0x18];char Identity[0x40];std::int32_t Owner;};static_assert(offsetof(FilterObject_WN,Identity)==0x18);static_assert(offsetof(FilterObject_WN,Owner)==0x58);
struct FilterType_WN {char Pad[0x1648];std::uint64_t Category,Type;};static_assert(offsetof(FilterType_WN,Category)==0x1648);static_assert(offsetof(FilterType_WN,Type)==0x1650);
struct ObjectLink_WN {ObjectLink_WN* Previous;ObjectLink_WN* Next;void* Unknown;void* Identity;};static_assert(offsetof(ObjectLink_WN,Next)==8);static_assert(offsetof(ObjectLink_WN,Identity)==0x18);
struct FilterRegistry_WN {char Pad[0x40];ObjectLink_WN Head;};static_assert(offsetof(FilterRegistry_WN,Head)==0x40);
struct ActiveMode_WN {char Pad[0x18];FilterRegistry_WN* Registry;};static_assert(offsetof(ActiveMode_WN,Registry)==0x18);
LuaList_WN* New_List_WN(){return reinterpret_cast<LuaList_WN*>(luascript::Alloc_Lua_Table());}
bool Resolve_Mask_WN(foundation::Object_Bitfield family,LuaString_WN* text,std::uint64_t* mask){
 game_stl::String copy{};copy.Capacity=15;
 return engine::lua::With_Cleanup(&copy,engine::lua::Tidy_String,[&]{
  leaf::Assign_String_TA(&copy,text->Text.c_str(),std::strlen(text->Text.c_str()));
  auto* registry=static_cast<game::EnumConversionClass<std::uint64_t>*>(foundation::Object_Bitfield_Slot(family));
  return registry->String_To_Enum(&copy,mask);
 });
}
struct Find_Filter_References_WN {void* Text;void* Type;void* Player;};
void Clear_Find_Filter_References_WN(void* p) noexcept {
 auto& r=*static_cast<Find_Filter_References_WN*>(p);
 engine::lua::Release_Reference_Slot<void>(&r.Player);
 engine::lua::Release_Reference_Slot<void>(&r.Type);
 engine::lua::Release_Reference_Slot<void>(&r.Text);
}
}
namespace leaf {
void* Find_All_Objects_Of_Type_WN(void*,void* script,void* arguments){
 auto* args=static_cast<LuaArgs_WN*>(arguments);
 if(static_cast<std::uint64_t>(args->Last-args->First)<1){Script_Error_VR(script,"FindAllObjectsOfType -- Expected a filter parameter.");return nullptr;}
 std::uint64_t typeMask=~std::uint64_t{},categoryMask=~std::uint64_t{};void* filterType=nullptr;void* filterPlayer=nullptr;
 for(std::uint32_t i=0;;){
  Find_Filter_References_WN refs{};
  const bool valid=engine::lua::With_Cleanup(&refs,Clear_Find_Filter_References_WN,[&]{
   refs.Text=Cast_Lua_WN(args->First[i],0x140a157d0);if(refs.Text)Retain_WN(refs.Text);
   refs.Type=Cast_Lua_WN(args->First[i],0x140a44270);if(refs.Type)Retain_WN(refs.Type);
   refs.Player=Cast_Lua_WN(args->First[i],0x140a44260);if(refs.Player)Retain_WN(refs.Player);
   auto* text=static_cast<LuaString_WN*>(refs.Text);bool recognized=false;
   if(text){if(typeMask==~std::uint64_t{})recognized=Resolve_Mask_WN(foundation::Object_Bitfield::Property,text,&typeMask);
    if(!recognized&&categoryMask==~std::uint64_t{})recognized=Resolve_Mask_WN(foundation::Object_Bitfield::Category,text,&categoryMask);}
   if(refs.Type&&!filterType){recognized=true;filterType=static_cast<luascript::GameObjectTypeWrapper*>(refs.Type)->Type;}
   else if(!recognized&&text&&!filterType){filterType=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(&text->Text));recognized=filterType!=nullptr;}
   ++i;
   if(refs.Player)filterPlayer=static_cast<luascript::PlayerWrapper*>(refs.Player)->Player;
   else if(!recognized){Script_Error_VR(script,"FindAllObjectsOfType -- unknown filter parameter %d.",i);return false;}
   return true;
  });
  if(!valid)return nullptr;
  if(static_cast<std::uint64_t>(i)>=static_cast<std::uint64_t>(args->Last-args->First))break;
 }
 if(!filterPlayer&&!filterType&&categoryMask==~std::uint64_t{}&&typeMask==~std::uint64_t{}){Script_Error_VR(script,"FindAllObjectsOfType -- Invalid parameters.  You must pass a filter.");return nullptr;}
 auto* list=New_List_WN();if(list)Retain_WN(list);
 return engine::lua::With_Reference(list,[&]()->void* {
  auto* registry=(*engine::modes::Manager_Field<ActiveMode_WN*,0x38>())->Registry;
  for(auto* link=registry->Head.Next;link!=&registry->Head;link=link->Next){
   auto* object=link->Identity?reinterpret_cast<FilterObject_WN*>(static_cast<char*>(link->Identity)-offsetof(FilterObject_WN,Identity)):nullptr;
   if(filterPlayer&&collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner)!=filterPlayer)continue;
   if(filterType&&GameObject_Get_Effective_Type_OV(object)!=filterType)continue;
   if(typeMask!=~std::uint64_t{}&&!(static_cast<FilterType_WN*>(GameObject_Get_Effective_Type_OV(object))->Type&typeMask))continue;
   if(categoryMask!=~std::uint64_t{}&&!(static_cast<FilterType_WN*>(GameObject_Get_Effective_Type_OV(object))->Category&categoryMask))continue;
   void* value=Wrap_Game_Object_RP(object,script,1);if(value)Retain_WN(value);
   engine::lua::With_Reference(value,[&]{Push_Lua_WN(list,value);});
  }
  return luascript::Return_Variable(nullptr,reinterpret_cast<luascript::LuaVar*>(list));
 });
}
REIMPL_REPLACE(0x140540b20,leaf::Find_All_Objects_Of_Type_WN);
}

#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
namespace {
struct Ability_WN {char Pad[0x1e8];float Radius;std::int32_t Count;};static_assert(offsetof(Ability_WN,Radius)==0x1e8);static_assert(offsetof(Ability_WN,Count)==0x1ec);
struct AbilityComponent_WN {char Pad[0x1c0];DynamicVectorClass<void*> Targets;};static_assert(offsetof(AbilityComponent_WN,Targets)==0x1c0);
struct AbilityOwner_WN {char Pad[0x58];std::uint32_t Owner;char Pad5c[0x1c];float Position[3];char Pad84[0x7c];AbilityComponent_WN* Component;};static_assert(offsetof(AbilityOwner_WN,Owner)==0x58);static_assert(offsetof(AbilityOwner_WN,Position)==0x78);static_assert(offsetof(AbilityOwner_WN,Component)==0x100);
struct AbilityPlayer_WN {char Pad[0x4c];std::int32_t Index;};static_assert(offsetof(AbilityPlayer_WN,Index)==0x4c);
struct AbilityTarget_WN {char Pad[0x2a0];void* Type;char Pad2a8[0x92];std::int8_t State;};static_assert(offsetof(AbilityTarget_WN,Type)==0x2a0);static_assert(offsetof(AbilityTarget_WN,State)==0x33a);
}
namespace leaf {
std::uint32_t Select_Ability_Targets_WN(void* self,void* object,void* explicitTarget){if(!object)return 0;auto* owner=static_cast<AbilityOwner_WN*>(object);auto* component=owner->Component;if(!component)return 0;auto* ability=static_cast<Ability_WN*>(self);auto remaining=ability->Count;bool selected=false;
 if(explicitTarget&&remaining>0){Dynamic_Vector_Add_Pointer(&component->Targets,&explicitTarget);--remaining;selected=true;}if(remaining<=0&&ability->Count>0)return selected?1u:0u;
 DynamicVectorClass<AbilityPlayer_WN*> players;engine::players::Install_Player_Vector(&players,0x1408159c8);players.IsAllocated=-1;auto heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();players.Vector=static_cast<AbilityPlayer_WN**>((*reimpl::at<void*(*)(void*,std::uint32_t,std::uint64_t)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,64));players.VectorMax=8;players.ActiveCount=0;
 Collect_Players_With_Flag_BT(::players::Primary_Field<void>(),static_cast<std::int32_t>(owner->Owner),&players);
 for(std::int32_t i=0;i<players.ActiveCount;++i){float position[3]={owner->Position[0],owner->Position[1],owner->Position[2]};auto* mode=*engine::modes::Manager_Field<ActiveMode_WN*,0x38>();auto* candidates=static_cast<DynamicVectorClass<AbilityTarget_WN*>*>(Query_Radius_Objects_VY(mode->Registry,-1,players.Vector[i]->Index,position,ability->Radius,0x7fffffff,0));auto count=candidates->ActiveCount;if(count<=0)continue;if(remaining!=-1&&count>remaining)count=remaining;
 for(std::int32_t j=0;j<count;++j){auto* target=candidates->Vector[j];if(target&&Relate_Related_Owner_Pair_Entry(target,owner->Owner,0)&&leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self),target)&&target->Type&&target->State==-1){Dynamic_Vector_Add_Pointer(&component->Targets,&target);selected=true;}}}
 engine::players::Install_Player_Vector(&players,0x1408159c8);if(players.Vector){if(players.IsAllocated){heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,players.Vector);}else game_stl::Game_Delete(players.Vector,0);}return selected?1u:0u;
}
REIMPL_REPLACE(0x14071b1d0,leaf::Select_Ability_Targets_WN);
}

namespace {
// HardPointClass data initialized by 0x14053e3b0; embedded DynamicVector<string>
// Native vector table is 0x140802d68;use the shared owned Strings table.
using Hardpoint_WN=engine::resources::Hardpoint_Record;
static_assert(offsetof(Hardpoint_WN,Name)==0x0);
static_assert(offsetof(Hardpoint_WN,NameFlags)==0x20);
static_assert(offsetof(Hardpoint_WN,TypeName)==0x28);
static_assert(offsetof(Hardpoint_WN,Type)==0x48);
static_assert(offsetof(Hardpoint_WN,Flags)==0x4c);
static_assert(offsetof(Hardpoint_WN,Enabled)==0x50);
static_assert(offsetof(Hardpoint_WN,Empty54)==0x54);
static_assert(offsetof(Hardpoint_WN,Names)==0x60);
static_assert(offsetof(Hardpoint_WN,Empty200)==0x200);
static_assert(offsetof(Hardpoint_WN,Pair208)==0x208);
static_assert(offsetof(Hardpoint_WN,Pair218)==0x218);
static_assert(offsetof(Hardpoint_WN,Scale)==0x228);
static_assert(offsetof(Hardpoint_WN,Health)==0x22c);
static_assert(offsetof(Hardpoint_WN,One230)==0x230);
static_assert(offsetof(Hardpoint_WN,Empty238)==0x238);
static_assert(offsetof(Hardpoint_WN,Resources)==0x240);
static_assert(offsetof(Hardpoint_WN,Modifiers)==0x250);
static_assert(offsetof(Hardpoint_WN,ModifierFlags)==0x384);
static_assert(offsetof(Hardpoint_WN,Options)==0x3d1);
static_assert(offsetof(Hardpoint_WN,Entries)==0x3e0);
static_assert(offsetof(Hardpoint_WN,Categories)==0x3f0);
static_assert(offsetof(Hardpoint_WN,CategoryMask)==0x408);
static_assert(offsetof(Hardpoint_WN,CategoryName)==0x410);
static_assert(offsetof(Hardpoint_WN,Empty430)==0x430);
static_assert(offsetof(Hardpoint_WN,Pair438)==0x438);
static_assert(offsetof(Hardpoint_WN,Weight)==0x448);
static_assert(offsetof(Hardpoint_WN,Text450)==0x450);
static_assert(offsetof(Hardpoint_WN,Factor)==0x470);
static_assert(offsetof(Hardpoint_WN,Limit)==0x474);
static_assert(offsetof(Hardpoint_WN,Empty478)==0x478);
static_assert(offsetof(Hardpoint_WN,Text480)==0x480);
static_assert(offsetof(Hardpoint_WN,Empty4a0)==0x4a0);
static_assert(offsetof(Hardpoint_WN,FinalScale)==0x4c0);
static_assert(offsetof(Hardpoint_WN,Angle)==0x4c4);
static_assert(offsetof(Hardpoint_WN,Arc)==0x4c8);

void Init_String_Fields_WN(game_stl::String& text){text.Pointer=nullptr;text.Size=0;text.Capacity=15;}
void Clear_String_WN(game_stl::String& text){text.Size=0;if(text.Capacity>=16)text.Pointer[0]=0;else text.Buffer[0]=0;}
}
namespace leaf {
void* Construct_Hardpoint_WN(void* self,void* cursor){auto* s=static_cast<Hardpoint_WN*>(self);*s={};
 game_stl::Construct_Empty(&s->Name);game_stl::Construct_Empty(&s->TypeName);for(auto& name:s->Names)game_stl::Construct_Empty(&name);
 game_stl::Construct_Empty(&s->CategoryName);game_stl::Construct_Empty(&s->Text450);game_stl::Construct_Empty(&s->Text480);
 engine::modes::Install_Vector_Table(&s->Categories,engine::modes::Vector_Kind::Strings);
 s->Type=-1;s->Flags=0x1000000;s->Scale=s->Health=1;s->One230=1;for(unsigned i=0;i<7;++i)s->Options[i]=1;
 for(auto& modifier:s->Modifiers)modifier=1;for(auto& flag:s->ModifierFlags)flag=1;
 s->Weight=s->Factor=s->FinalScale=1;s->Limit=3;s->Angle=180;s->Arc=90;
 try{auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x20));head->Next=head;head->Prev=head;s->Entries.Head=head;
  if(cursor)Parse_Hardpoint_XML_WF(self,cursor);s->Type=foundation::Find_Hardpoint_Type(s->TypeName.c_str());
  if(s->Names[7].Size)s->Resources[0]=Find_Name_Value_Sentinel18_Pointer_Entry(audio::Primary_Sound_Manager_Field<void,0x0>(),&s->Names[7]);
  if(s->Names[8].Size)s->Resources[1]=Find_Name_Value_Sentinel18_Pointer_Entry(audio::Primary_Sound_Manager_Field<void,0x0>(),&s->Names[8]);
  for(int i=0;i<s->Categories.ActiveCount;++i){void* registry=foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category);std::uint64_t mask=0;using Fn=std::uint8_t(*)(void*,const void*,std::uint64_t*);if((*reinterpret_cast<Fn**>(registry))[4](registry,&s->Categories.Vector[i],&mask)==1&&mask)s->CategoryMask|=mask;}
 }catch(...){engine::resources::Destroy_Hardpoint_Record(*s);throw;}return self;
}
REIMPL_REPLACE(0x14053e3b0,leaf::Construct_Hardpoint_WN);
}

namespace {
struct BindingMap_WN {std::uint8_t Flags[4];float Load;game_stl::ListNode* Head;std::uint64_t Size;game_stl::Vector<std::uint64_t> Buckets;std::uint64_t Mask,Count;};static_assert(sizeof(BindingMap_WN)==0x40);
struct EvaluationFrame_WN {BindingMap_WN Map;void* Source;void* Item;void* Extra;};static_assert(offsetof(EvaluationFrame_WN,Source)==0x40);static_assert(offsetof(EvaluationFrame_WN,Item)==0x48);static_assert(offsetof(EvaluationFrame_WN,Extra)==0x50);static_assert(sizeof(EvaluationFrame_WN)==0x58);
struct Bindings_WN {void* Vtable;BindingMap_WN Map;double Value;std::uint32_t State;char Pad54[4];EvaluationFrame_WN* Context;std::uint32_t* First;std::uint32_t* Last;std::uint64_t Cursor;};
static_assert(offsetof(BindingMap_WN,Flags)==0x0);
static_assert(offsetof(BindingMap_WN,Load)==0x4);
static_assert(offsetof(BindingMap_WN,Head)==0x8);
static_assert(offsetof(BindingMap_WN,Size)==0x10);
static_assert(offsetof(BindingMap_WN,Buckets)==0x18);
static_assert(offsetof(BindingMap_WN,Mask)==0x30);
static_assert(offsetof(BindingMap_WN,Count)==0x38);
static_assert(offsetof(Bindings_WN,Map)==0x8);
static_assert(offsetof(Bindings_WN,Value)==0x48);
static_assert(offsetof(Bindings_WN,State)==0x50);
static_assert(offsetof(Bindings_WN,Context)==0x58);
static_assert(offsetof(Bindings_WN,First)==0x60);
static_assert(offsetof(Bindings_WN,Last)==0x68);
static_assert(offsetof(Bindings_WN,Cursor)==0x70);

struct EvaluationContext_WN {void* Vtable;char Pad8[8];void* Allocator;};static_assert(offsetof(EvaluationContext_WN,Allocator)==0x10);
struct EvaluationRequest_WN {char Pad[0x38];EvaluationContext_WN* Context;};static_assert(offsetof(EvaluationRequest_WN,Context)==0x38);
void Init_Bindings_WN(Bindings_WN& b,EvaluationFrame_WN& frame,std::uint32_t* first,std::uint32_t* last){engine::ai::Install_Parameter_Bindings_Table(&b);b.Map.Flags[0]=0;b.Map.Load=1;b.Map.Size=0;b.Map.Head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x20));b.Map.Head->Next=b.Map.Head;b.Map.Head->Prev=b.Map.Head;b.Map.Buckets={};b.Map.Mask=7;b.Map.Count=8;leaf::Assign_Qword_Storage_KO(&b.Map.Buckets,16,reinterpret_cast<std::uint64_t>(b.Map.Head));b.Value=0;b.State=0;b.Context=&frame;b.First=first;b.Last=last;b.Cursor=0;}
std::int32_t Type_List_Count_WN(void* args){return static_cast<std::int32_t>(statics::Vector_Size_Divided<0x28,0x28>(static_cast<const std::uint8_t*>(args)));}
bool Type_List_Special_WN(void* args,std::int32_t i){return engine::lua::Weighted_Type_List_Is_Special(args,i);}
std::uint32_t Populate_Type_Bindings_WN(Bindings_WN& bindings,void* args){std::uint32_t normal=0;for(std::int32_t i=0;i<Type_List_Count_WN(args);++i){std::uintptr_t payload;std::uint32_t key;if(Type_List_Special_WN(args,i)){payload=reinterpret_cast<std::uintptr_t>(statics::Record28_Field<0x8>(static_cast<const std::uint8_t*>(args),i));key=*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>();}else{auto* object=static_cast<ObjectType_WN*>(statics::Record28_Field<0x18>(static_cast<const std::uint8_t*>(args),i));payload=reinterpret_cast<std::uintptr_t>(&object->Name);key=*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c68>();++normal;}leaf::Add_Weighted_Lua_Value_TO(&bindings,key,std::bit_cast<double>(payload));}return normal;}
void Append_Selector_WN(game_stl::Vector<std::uint32_t>& selectors,const std::uint32_t* value){if(selectors.Last==selectors.End)leaf::Insert_Dword_Reallocate_TA(&selectors,selectors.Last,value);else *selectors.Last++=*value;}
}
namespace leaf {
void* Evaluate_Type_List_WN(void*,void* script,void* wrapper,void* request,void* arguments){auto* r=static_cast<EvaluationRequest_WN*>(request);auto* context=r->Context;
 if(context){ // signature from call site 0x14069affd: rcx context, untouched entry rdx/r8/r9; pointer result, slot 6.
 using Fn=void*(*)(void*,void*,void*,void*);if(!(*reinterpret_cast<Fn**>(context))[6](context,script,wrapper,request))context=nullptr;}
 if(!context){Script_Error_VR(script,"Evaluate_Type_List: parameter 2 should be a planet target.");return nullptr;}context=r->Context;void* allocator=context->Allocator;EvaluationFrame_WN frame;Construct_Hash_Map_U32_JL(&frame,reinterpret_cast<std::uint64_t>(allocator));
 // signature from call site 0x14069b051: rcx context only; pointer result, slot 5.
 using Get=void*(*)(void*);void* value=(*reinterpret_cast<Get**>(r->Context))[5](r->Context);Lookup_Key_Ptr_Flag_Entry(&frame,static_cast<std::int32_t>(*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>()),value);frame.Item=r->Context;frame.Extra=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(wrapper));
 game_stl::Vector<std::uint32_t> selectors{};Insert_Dword_Reallocate_TA(&selectors,nullptr,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());Append_Selector_WN(selectors,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c7c>());auto* end=selectors.Last;if(end!=selectors.End)*end++=*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43dc0>();else{Insert_Dword_Reallocate_TA(&selectors,end,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43dc0>());end=selectors.Last;}
 Bindings_WN first;Init_Bindings_WN(first,frame,selectors.First,end);auto normal=Populate_Type_Bindings_WN(first,arguments);double evaluation=0;Evaluate_Next_Token_OK(allocator,&first,&evaluation);auto bits=static_cast<std::uint32_t>(_mm_cvttsd_si64(_mm_set_sd(evaluation)));auto* list=New_List_WN();std::uint32_t normalIndex=0;
 for(std::int32_t i=0;i<Type_List_Count_WN(arguments);++i){auto index=Type_List_Special_WN(arguments,i)?normal++:normalIndex++;bool bit=((bits>>(index&31))&1)!=0;auto* boolean=static_cast<LuaBool_WN*>(game_stl::Game_New(0x18));if(boolean){boolean->References=0;boolean->Value=static_cast<std::uint8_t>(bit);engine::lua::Initialize_Bool_Header(boolean);Retain_WN(boolean);}Push_Lua_WN(list,boolean);if(boolean)Release_WN(boolean);}
 selectors.Last=end-1;if(selectors.Last!=selectors.End)*selectors.Last=*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43dbc>();else{Insert_Dword_Reallocate_TA(&selectors,selectors.Last,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43dbc>());end=selectors.Last;}
 Bindings_WN second;Init_Bindings_WN(second,frame,selectors.First,end);normal=Populate_Type_Bindings_WN(second,arguments);evaluation=0;Evaluate_Next_Token_OK(allocator,&second,&evaluation);bits=static_cast<std::uint32_t>(_mm_cvttsd_si64(_mm_set_sd(evaluation)));std::uint32_t mask=1;
 for(std::int32_t i=0;i<Type_List_Count_WN(arguments);++i){bool bit;if(Type_List_Special_WN(arguments,i))bit=((bits>>(normal++&31))&1)!=0;else{bit=(bits&mask)!=0;mask=_rotl(mask,1);}auto* boolean=static_cast<LuaBool_WN*>(Cast_Lua_WN(list->Values.First[i],0x140a157b0));boolean->Value=static_cast<std::uint8_t>(boolean->Value||bit);}
 LuaList_WN* result=nullptr;if(list){result=New_List_WN();Retain_WN(list);Push_Lua_WN(result,list);Release_WN(list);}Destroy_Perception_Bindings_VT(&second);Destroy_Perception_Bindings_VT(&first);if(selectors.First)game_stl::Free_Storage(&selectors);foundation::Destroy_Trivial_Hash_Map32(&frame);return result;
}
REIMPL_REPLACE(0x14069afd0,leaf::Evaluate_Type_List_WN);
}

#include "game/anim/animation_bits.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
namespace {
struct GraphObject_WN {char Pad[0x90];char Cells[0xc0];};static_assert(offsetof(GraphObject_WN,Cells)==0x90);
struct GraphEdge_WN {std::uint32_t Index;char Pad4[12];};static_assert(offsetof(GraphEdge_WN,Index)==0);static_assert(sizeof(GraphEdge_WN)==16);
struct GraphNode_WN {GraphObject_WN* Object;GraphEdge_WN* First;GraphEdge_WN* Last;};static_assert(offsetof(GraphNode_WN,Object)==0);static_assert(offsetof(GraphNode_WN,First)==8);static_assert(offsetof(GraphNode_WN,Last)==0x10);
struct SearchInput_WN {std::uint64_t First[3];game_stl::Vector<std::uint8_t> Named,Pairs;std::uint32_t Values[3];};static_assert(offsetof(SearchInput_WN,First)==0);static_assert(offsetof(SearchInput_WN,Named)==0x18);static_assert(offsetof(SearchInput_WN,Pairs)==0x30);static_assert(offsetof(SearchInput_WN,Values)==0x48);
struct GraphSearch_WN {foundation::IdentityMap Map;game_stl::Vector<GraphNode_WN*> Nodes;char Pad58[0x78];std::uint32_t* Visited;char PadD8[0x18];std::uint32_t* Stamps;char PadF8[0x10];SearchInput_WN Filter;std::uint32_t Epoch;std::uint8_t Initialized;};
static_assert(offsetof(GraphSearch_WN,Map)==0x0);
static_assert(offsetof(GraphSearch_WN,Nodes)==0x40);
static_assert(offsetof(GraphSearch_WN,Visited)==0xd0);
static_assert(offsetof(GraphSearch_WN,Stamps)==0xf0);
static_assert(offsetof(GraphSearch_WN,Filter)==0x108);
static_assert(offsetof(GraphSearch_WN,Epoch)==0x160);
static_assert(offsetof(GraphSearch_WN,Initialized)==0x164);

void Init_Search_Globals_WN(){auto** tls=reinterpret_cast<std::uint8_t**>(__readgsqword(0x58));auto* thread=tls[*reimpl::at<std::uint32_t>(0x140b3b9a0)];
 struct Epoch_TLS_WN {char Pad[0xd4];std::int32_t Epoch;};static_assert(offsetof(Epoch_TLS_WN,Epoch)==0xd4);auto* epoch=reinterpret_cast<Epoch_TLS_WN*>(thread);
 auto* vectorGuard=reimpl::at<std::int32_t>(0x140b39508);if(*vectorGuard>epoch->Epoch){reimpl::original<void(*)(std::int32_t*)>(0x14076a054)(vectorGuard);if(*vectorGuard==-1){auto* vectors=reimpl::at<game_stl::Vector<void*>>(0x140b394d8);vectors[0]={};vectors[1]={};reimpl::original<std::int32_t(*)(void(*)())>(0x140769ee4)(reinterpret_cast<void(*)()>(reimpl::at<void>(0x1407f55d0)));reimpl::original<void(*)(std::int32_t*)>(0x140769ff4)(vectorGuard);}}
 auto* bitGuard=reimpl::at<std::int32_t>(0x140b39530);if(*bitGuard>epoch->Epoch){reimpl::original<void(*)(std::int32_t*)>(0x14076a054)(bitGuard);if(*bitGuard==-1){auto* bits=reimpl::at<AnimationBits>(0x140b39510);for(unsigned i=0;i<2;++i)construct_animation_bits(bits+i,0);reimpl::original<std::int32_t(*)(void(*)())>(0x140769ee4)(reinterpret_cast<void(*)()>(reimpl::at<void>(0x1407f5590)));reimpl::original<void(*)(std::int32_t*)>(0x140769ff4)(bitGuard);}}
}
}
namespace leaf {
std::uint32_t Find_Largest_Graph_Region_WN(void* self,const void* query,void* output,void* outputBits){Init_Search_Globals_WN();auto* vectors=reimpl::at<game_stl::Vector<void*>>(0x140b394d8);auto* bits=reimpl::at<AnimationBits>(0x140b39510);if(vectors[0].Last!=vectors[0].First)vectors[0].Last=vectors[0].First;Resize_Qwords_Zero_TY(vectors+1,0);Fill_Bit_Array_KK(bits,0);Fill_Bit_Array_KK(bits+1,0);auto* s=static_cast<GraphSearch_WN*>(self);auto* input=static_cast<const SearchInput_WN*>(query);Copy_Composite_Vectors_SZ(&s->Filter,input);if(!input->First[0]||!input->First[2])return 0;
 if(!s->Initialized)Initialize_Graph_Adjacency_WH(self);resize_animation_bits(bits,static_cast<std::int32_t>(s->Map.count));resize_animation_bits(bits+1,static_cast<std::int32_t>(s->Map.count));if(++s->Epoch==0){Reset_Parallel_Tracking_UA(self);s->Epoch=1;}
 foundation::IdentityNode* found;foundation::find_identity(&s->Map,&found,&input->First[2]);if(found==s->Map.sentinel)return 0;void* grid=*engine::modes::Tactical_Perception_Grid_Field<void*>();auto* object=reinterpret_cast<GraphObject_WN*>(input->First[2]);bool complex=false;if(grid){float threat=Sum_Threat_Cells_PF(grid,object->Cells,reinterpret_cast<void*>(s->Filter.First[0]));complex=threat!=0.0f&&threat>std::bit_cast<float>(s->Filter.Values[0]);}
 auto index=static_cast<std::uint32_t>(found->value);auto getNode=[&](std::uint32_t i)->GraphNode_WN*{return static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(s->Nodes.Last-s->Nodes.First)?s->Nodes.First[i]:nullptr;};
 if(!complex){auto count=Flood_Graph_UF(self,getNode(index),index,vectors,bits);if(output)reimpl::original<void(*)(void*,void*)>(0x1403f2e60)(output,vectors);if(outputBits)assign_animation_bits(static_cast<AnimationBits*>(outputBits),bits);return count;}
 auto* start=getNode(index);auto count=static_cast<std::uint32_t>(start->Last-start->First);std::int32_t bestCount=0;std::uint32_t best=0;
 if(count)for(std::uint64_t i=0;i<count;++i){auto id=i<static_cast<std::uint64_t>(start->Last-start->First)?start->First[i].Index:0xffffffffu;auto* node=getNode(id);if(s->Stamps[id]==s->Epoch&&(s->Visited[id>>5]&(1u<<(id&31))))continue;
 grid=*engine::modes::Tactical_Perception_Grid_Field<void*>();bool exclude=false;if(grid){float threat=Sum_Threat_Cells_PF(grid,node->Object->Cells,reinterpret_cast<void*>(s->Filter.First[0]));exclude=threat!=0.0f&&threat>std::bit_cast<float>(s->Filter.Values[0]);}
 if(exclude){s->Visited[id>>5]|=1u<<(id&31);s->Stamps[id]=s->Epoch;}else{auto alternate=best^1u;auto result=static_cast<std::int32_t>(Flood_Graph_UF(self,node,id,vectors+alternate,bits+alternate));if(result>bestCount){best=alternate;bestCount=result;}}}
 if(output)reimpl::original<void(*)(void*,void*)>(0x1403f2e60)(output,vectors+best);if(outputBits)assign_animation_bits(static_cast<AnimationBits*>(outputBits),bits+best);return static_cast<std::uint32_t>(bestCount);
}
REIMPL_REPLACE(0x1405a7880,leaf::Find_Largest_Graph_Region_WN);
}

namespace engine::ai {
bool Planet_Callback_6dbd20(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Default_Copied_Context_WN(self,context,const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Galactic_Player_Callback_66aa50(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Count_Default_Eligible_Evaluations_WN(p,in,const_cast<double*>(out)))!=0;}
}
