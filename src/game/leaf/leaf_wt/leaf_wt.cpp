#include "game/application/tactical_controls.hpp"
#include "game/ability/tactical_bribe_runtime.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/ai/task_force.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/ai/template_manager.hpp"
#include "game/xml/document.hpp"
#include <memory>
#include <cstdint>
#include <string>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
#include "game/simulation/auto_resolve.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/leaf/leaf_abx/leaf_api_abx.hpp"
#include "game/console/resources.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/text/font_manager.hpp"
#include "game/render/global_colors.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/cubic_spline.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/net/connection.hpp"
#include "game/timing/clock.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_a/float4_access.hpp"
#include "core/hook.hpp"
#include "leaf_api_wt.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <intrin.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
#define CHECK_WT(T,F,O) static_assert(offsetof(T,F)==O)
using U32=std::uint32_t;using I32=std::int32_t;using U64=std::uint64_t;
template<class F> F Slot_WT(void* object,std::size_t slot){return (*static_cast<F**>(object))[slot];}
// GalacticTaskForceClass, RTTI at each of 0x1408bfec0/0x1408c0058/0x1408c0078.
struct Galactic_Force_WT {void* Vtable;std::uint8_t Gap08[0x20];void* Secondary;std::uint8_t Gap30[8];void* Tertiary;std::uint8_t Gap40[0xe0];void* Reference;};
CHECK_WT(Galactic_Force_WT,Vtable,0);CHECK_WT(Galactic_Force_WT,Secondary,0x28);CHECK_WT(Galactic_Force_WT,Tertiary,0x38);CHECK_WT(Galactic_Force_WT,Reference,0x120);
struct Cached_Evaluator_WT {std::uint8_t Gap0[0x98];I32 Age;};CHECK_WT(Cached_Evaluator_WT,Age,0x98);
struct Curve_WT {std::uint8_t Gap0[0x70];float* Lengths;};CHECK_WT(Curve_WT,Lengths,0x70);
struct Pair_WT {float Time,Value;};static_assert(sizeof(Pair_WT)==8);CHECK_WT(Pair_WT,Time,0);CHECK_WT(Pair_WT,Value,4);
struct Pair_Curve_WT {std::uint8_t Gap0[8];std::uint8_t Sorted;std::uint8_t Gap9[7];Pair_WT* Begin;Pair_WT* End;};CHECK_WT(Pair_Curve_WT,Sorted,8);CHECK_WT(Pair_Curve_WT,Begin,0x10);CHECK_WT(Pair_Curve_WT,End,0x18);
struct Label_WT {std::uint8_t Gap0[0x98];game_stl::WString Text;float First[4],Second[4];I32 Id;std::uint8_t Gapdc[4];void* Source;};CHECK_WT(Label_WT,Text,0x98);CHECK_WT(Label_WT,First,0xb8);CHECK_WT(Label_WT,Second,0xc8);CHECK_WT(Label_WT,Id,0xd8);CHECK_WT(Label_WT,Source,0xe0);
struct Lua_Force_WT {std::uint8_t Gap0[0x120];void* Value;};CHECK_WT(Lua_Force_WT,Value,0x120);
struct Font_Node_WT {Font_Node_WT* Left;Font_Node_WT* Parent;Font_Node_WT* Right;};CHECK_WT(Font_Node_WT,Left,0);CHECK_WT(Font_Node_WT,Parent,8);CHECK_WT(Font_Node_WT,Right,0x10);
struct Font_Manager_WT {std::uint8_t Initialized;std::uint8_t Gap1[0x17];Font_Node_WT* Head;U64 Size;};CHECK_WT(Font_Manager_WT,Initialized,0);CHECK_WT(Font_Manager_WT,Head,0x18);CHECK_WT(Font_Manager_WT,Size,0x20);
}
namespace leaf {
bool Evaluate_Active_Player_Ability_Ratio_WT(void* self,void* input,double* result){return Evaluate_Player_Ability_Ratio_WF(self,input,result,true);}
REIMPL_REPLACE(0x14072de20,leaf::Evaluate_Active_Player_Ability_Ratio_WT);
void* Delete_Collision_Secondary_WT(void* self,U32 flags){return Delete_Collision_WK(static_cast<std::uint8_t*>(self)-0x10,flags);}
REIMPL_REPLACE(0x1405c6100,leaf::Delete_Collision_Secondary_WT);
bool Hero_Speed_Less_WT(void* first,void* second){return Compare_Hero_Speed_WO(first,second)<0;}
REIMPL_REPLACE(0x14041a060,leaf::Hero_Speed_Less_WT);
void* Delete_Galactic_Task_Force_WT(void* self,U32 flags){return engine::ai::Delete_Task_Force(self,flags);
}
REIMPL_REPLACE(0x1406cd110,leaf::Delete_Galactic_Task_Force_WT);
bool Evaluate_With_Recent_Cache_WT(void* self,void* input,void** output){
 U32 key=Sum_Weighted_Lua_Values_MP(input);I32 age=static_cast<Cached_Evaluator_WT*>(self)->Age;
 if(age&&Find_Recent_Lua_Map_WM(self,input,output,key,age))return true;
 return Cache_Callback_Evaluation_WF(self,input,reinterpret_cast<const double*>(output),key);
}
REIMPL_REPLACE(0x14065abc0,leaf::Evaluate_With_Recent_Cache_WT);
U32 Load_Galactic_Task_Force_WT(void* self,void* script,void* source){
 auto* reader=static_cast<ChunkReaderClass*>(source);std::uint8_t result=1;
 while(reader->Open_Chunk()) {switch(reader->Cur_Chunk_Id()){case 0:result &= Load_Goal_References_WH(self,script,source);break;case 1:result &= Load_Lua_Value_VO(source,&static_cast<Lua_Force_WT*>(self)->Value,script);break;default:break;}reader->Close_Chunk();}return result;
}
REIMPL_REPLACE(0x1406cebe0,leaf::Load_Galactic_Task_Force_WT);
float Invert_Spline_Arc_Length_WT(void* self,float distance){return engine::graphics::Invert_Cubic_Spline_Arc_Length(*static_cast<engine::graphics::Cubic_Spline*>(self),engine::graphics::Current_Cubic_Spline_Segment(),distance);}
REIMPL_REPLACE(0x1402312e0,leaf::Invert_Spline_Arc_Length_WT);
float Evaluate_Linear_Pair_Curve_WT(void* self,float time){
 auto* s=static_cast<Pair_Curve_WT*>(self);if(!s->Sorted){Sort_Float_Pairs_WH(s->Begin,s->End,s->End-s->Begin,0);s->Sorted=1;}
 auto* first=s->Begin;const auto count=s->End-first;if(static_cast<U64>(count)<2||first->Time>time||time>first[count-1].Time)return 0.0f;
 auto* bound=first;auto remaining=count;while(remaining>0){auto half=static_cast<U64>(remaining)>>1;auto* middle=bound+half;if(!(middle->Time>=time)){bound=middle+1;remaining-=static_cast<std::ptrdiff_t>(half)+1;}else remaining=static_cast<std::ptrdiff_t>(half);}
 if(bound==s->Begin)return bound->Value;
 float left=(bound->Time-time)/(bound->Time-bound[-1].Time);float right=(time-bound[-1].Time)/(bound->Time-bound[-1].Time);left=left*bound[-1].Value;right=right*bound->Value;return left+right;
}
REIMPL_REPLACE(0x1402c8660,leaf::Evaluate_Linear_Pair_Curve_WT);
void Set_Label_Id_Colors_WT(void* self,U32 id){
 auto* s=static_cast<Label_WT*>(self);if(!s->Source)return;game_stl::WString text{};text.Capacity=7;Copy_Mapped_Wide_Text_UA(s->Source,id,&text);
 if(text.Size){if(&s->Text!=&text)Assign_Wide_Text_TC(&s->Text,text.c_str(),text.Size);s->Id=static_cast<I32>(id);float color[4];std::memcpy(s->First,Lookup_First_Color_CU(s->Source,color,id),16);std::memcpy(s->Second,Lookup_Second_Color_CU(s->Source,color,id),16);Refresh_Label_Text_WH(self);}
 if(text.Capacity>=8)game_stl::Deallocate_Bytes(text.Pointer,text.Capacity*2+2);
}
REIMPL_REPLACE(0x1401e96e0,leaf::Set_Label_Id_Colors_WT);
// Native font ownership: game/text/font_manager.cpp and font_policy.cpp.
}
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
namespace {
struct Enum_Map_WT {std::uint8_t Flag;std::uint8_t Pad1[3];float LoadFactor;game_stl::List List;game_stl::Vector<void*> Buckets;U64 Mask,Count;};
CHECK_WT(Enum_Map_WT,Flag,0);CHECK_WT(Enum_Map_WT,LoadFactor,4);CHECK_WT(Enum_Map_WT,List,8);CHECK_WT(Enum_Map_WT,Buckets,0x18);CHECK_WT(Enum_Map_WT,Mask,0x30);CHECK_WT(Enum_Map_WT,Count,0x38);static_assert(sizeof(Enum_Map_WT)==0x40);
game_stl::String Heap_Text_WT(std::uintptr_t va,U64 size){game_stl::String s{};s.Pointer=static_cast<char*>(game_stl::Game_New(0x20));s.Size=size;s.Capacity=31;std::memcpy(s.Pointer,reimpl::at<const char>(va),static_cast<std::size_t>(size));s.Pointer[size]=0;return s;}
}
namespace leaf {
void* Create_Sellable_Conversion_WT(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Sellable);}
REIMPL_REPLACE(0x140370850,leaf::Create_Sellable_Conversion_WT);
void* Create_Production_Queue_Conversion_WT(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Production_Queue);}
REIMPL_REPLACE(0x1405e26b0,leaf::Create_Production_Queue_Conversion_WT);
void* Create_Ability_Activation_Conversion_WT(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Ability_Activation);}
REIMPL_REPLACE(0x1405e42e0,leaf::Create_Ability_Activation_Conversion_WT);
void* Create_Map_Environment_Conversion_WT(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Map_Environment);}
REIMPL_REPLACE(0x1405e8770,leaf::Create_Map_Environment_Conversion_WT);
}
#include "game/collision/collision_common.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
namespace {
struct Effect_WT {std::uint8_t Gap0[0x180];std::uint8_t Transfer;};CHECK_WT(Effect_WT,Transfer,0x180);
struct Effect_Object_WT {std::uint8_t Gap0[0x58];I32 Owner;};CHECK_WT(Effect_Object_WT,Owner,0x58);
struct Lua_Args_WT {std::uint8_t Gap0[0x10];void** First;void** Last;};CHECK_WT(Lua_Args_WT,First,0x10);CHECK_WT(Lua_Args_WT,Last,0x18);
struct Lua_Type_WT {void* Name;Lua_Type_WT* Parent;};CHECK_WT(Lua_Type_WT,Parent,8);
struct Lua_Number_WT {std::uint8_t Gap0[0x10];double Value;};CHECK_WT(Lua_Number_WT,Value,0x10);
struct Lua_String_WT {std::uint8_t Gap0[0x10];game_stl::String Text;};CHECK_WT(Lua_String_WT,Text,0x10);
struct Component_WT {const char* Name;void* Widget;};CHECK_WT(Component_WT,Widget,8);
bool Lua_Is_WT(void* value,std::uintptr_t type){
 if(!value)return false;
 // signature from call sites 0x1406a75c7/0x1406a76ac/0x1406a7742/0x1406a77d3/0x1406a7865: RCX only, RAX type descriptor.
 auto* info=Slot_WT<Lua_Type_WT*(*)(void*)>(value,4)(value);
 for(;info;info=info->Parent)if(engine::lua::Type_Matches(info,type))return true;return false;
}
void Lua_Add_WT(void* value){
 // signature from call sites 0x1406a7668/0x1406a76ff/0x1406a779b/0x1406a7827/0x1406a78c1: RCX only; result ignored.
 Slot_WT<void(*)(void*)>(value,0)(value);
}
void Lua_Release_WT(void* value){
 // signature from call sites 0x1406a78aa/0x1406a78b3/0x1406a7784/0x1406a778d/0x1406a7606: RCX only; result ignored.
 Slot_WT<void(*)(void*)>(value,1)(value);
}
}
namespace leaf {
bool Transfer_Object_Effects_WT(void* self,void* source,void* destination,void* removePlayer,void* applyPlayer){
 if(!source||!destination)return false;std::uint8_t result=0;
 if(source==destination){if(static_cast<Effect_WT*>(self)->Transfer!=1)return false;
  if(removePlayer){result=Remove_Player_Effects_WF(self,destination,removePlayer);Remove_Named_Object_Effect(self,destination,destination,1);}
  if(applyPlayer){result|=static_cast<std::uint8_t>(Apply_Player_Effects_WH(self,destination,applyPlayer));Apply_Named_Object_Effect(self,destination,destination,1,1);}return result!=0;
 }
 void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<Effect_Object_WT*>(source)->Owner);
 if(!player||gameobject::Find_Chain_Object_With_Marker(static_cast<GameObjectClass*>(source))!=destination)return false;
 // signature from call sites 0x14070b7c0/0x14070b7dc: RCX self, RDX source, R8 destination; AL consumed.
 if(player==removePlayer||!removePlayer)result=Slot_WT<std::uint8_t(*)(void*,void*,void*)>(self,31)(self,source,destination);
 if(player==applyPlayer)result|=Slot_WT<std::uint8_t(*)(void*,void*,void*)>(self,30)(self,source,destination);return result!=0;
}
REIMPL_REPLACE(0x14070b6e0,leaf::Transfer_Object_Effects_WT);
void* GUI_Component_Color_WT(void*,void* script,void* input){
 auto* args=static_cast<Lua_Args_WT*>(input);auto count=args->Last-args->First;
 if(count!=5){Script_Error_VR(script,"GUI_Component_Color -- invalid number of parameters.  Expected 5, got %d.",count);return nullptr;}
 void* held[5]{};int acquired=0;auto cleanup=[&](){while(acquired)Lua_Release_WT(held[--acquired]);};
 auto* name=args->First[0];if(!Lua_Is_WT(name,0x140a157d0)){Script_Error_VR(script,"GUI_Component_Color -- invalid type for parameter 1.  Expected string.");return nullptr;}
 Lua_Add_WT(name);held[acquired++]=name;
 auto* component=static_cast<Component_WT*>(reimpl::original<void*(*)(const char*)>(0x140347b70)(static_cast<Lua_String_WT*>(name)->Text.c_str()));
 if(!component||!component->Widget){Script_Error_VR(script,"GUI_Component_Color -- can't find component from name.");cleanup();return nullptr;}
 constexpr std::uintptr_t typeErrors[]={0x1408bc2f0,0x1408bc370,0x1408bc3f0,0x1408bc470};
 constexpr std::uintptr_t rangeErrors[]={0x1408bc338,0x1408bc3b8,0x1408bc438,0x1408bc4b8};float values[4];
 for(int i=0;i<4;++i){void* value=args->First[i+1];if(!Lua_Is_WT(value,0x140a157c0)){Script_Error_VR(script,reimpl::at<const char>(typeErrors[i]));cleanup();return nullptr;}
  Lua_Add_WT(value);held[acquired++]=value;values[i]=static_cast<float>(static_cast<Lua_Number_WT*>(value)->Value);
  if(0.0f>values[i]||values[i]>1.0f){Script_Error_VR(script,reimpl::at<const char>(rangeErrors[i]));cleanup();return nullptr;}}
 float color[4];::Float4_Set(color,values[0],values[1],values[2],values[3]);
 // signature from call site 0x1406a7903: RCX widget, RDX color; result ignored, slot 2.
 Slot_WT<void(*)(void*,const float*)>(component->Widget,2)(component->Widget,color);
 cleanup();return nullptr;
}
REIMPL_REPLACE(0x1406a7520,leaf::GUI_Component_Color_WT);
}
#include "game/core/debug.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
namespace {
// XML cursor storage follows 48f634 and 4e90cc; the final 0x20 bytes belong to the parser.
struct Xml_WT {void* Current;void* Root;game_stl::String Name;void* Buffer;std::uint8_t ParserState[0x20];};
CHECK_WT(Xml_WT,Current,0);CHECK_WT(Xml_WT,Root,8);CHECK_WT(Xml_WT,Name,0x10);CHECK_WT(Xml_WT,Buffer,0x30);static_assert(sizeof(Xml_WT)==0x58);
void Initialize_Xml_WT(Xml_WT* cursor){cursor->Current=nullptr;cursor->Root=nullptr;cursor->Name.Pointer=nullptr;cursor->Name.Size=0;cursor->Name.Capacity=15;cursor->Buffer=nullptr;}
void Destroy_Xml_WT(Xml_WT* cursor){if(cursor->Root)leaf::Delete_XML_Node_VN(cursor->Root,1);if(cursor->Buffer)game_stl::Game_Delete(cursor->Buffer,0);game_stl::Tidy(&cursor->Name);}
struct Template_Node_WT {std::uint8_t Gap0[0x30];void* Value;};CHECK_WT(Template_Node_WT,Value,0x30);
struct Template_Store_WT {void* Vtable;Enum_Map_WT Map;};CHECK_WT(Template_Store_WT,Map,8);
struct Lookup_WT {void* First;Template_Node_WT* Node;};CHECK_WT(Lookup_WT,Node,8);static_assert(sizeof(Lookup_WT)==16);
struct Template_Pair_WT {game_stl::String Key;void* Value;};CHECK_WT(Template_Pair_WT,Value,0x20);
void* Find_Template_WT(Template_Store_WT* self,const void* key){
 auto hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(&self->Map),reinterpret_cast<const std::string*>(key));Lookup_WT result;
 auto* found=static_cast<Lookup_WT*>(leaf::Find_String_Hash_Position_KO(&self->Map,&result,key,static_cast<U64>(hash)));
 auto* node=found->Node;if(!node)node=reinterpret_cast<Template_Node_WT*>(self->Map.List.Head);
 return node==reinterpret_cast<Template_Node_WT*>(self->Map.List.Head)?nullptr:node->Value;
}
}
namespace leaf {
bool Load_Black_Market_Items_WT(void* self,const void* filename){
    return engine::resources::Load_Black_Market_Items(*static_cast<engine::resources::Black_Market_List*>(self),*static_cast<const game_stl::String*>(filename));
}
REIMPL_REPLACE(0x14048f5b0,leaf::Load_Black_Market_Items_WT);
U32 Load_AI_Template_File_WT(void* self,const void* filename,std::uint8_t reload){
 auto* store=static_cast<Template_Store_WT*>(self);auto* file=static_cast<const game_stl::String*>(filename);
 engine_xml::Document cursor;struct Guard{engine_xml::Document& Value;~Guard(){engine_xml::Clear(Value);}}guard{cursor};
 struct Text{game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}}path;
 Assign_String_TA(&path.Value,file->c_str(),std::strlen(file->c_str()));
 I32 status=static_cast<I32>(Parse_Xml_File_WI(&cursor,&path.Value,1));
 if(status<0){Debug_Printf("Could not open AI template XML file %s.\012",file->c_str());return 0;}
 bool result=true;
 do{
  std::string name;bool fatal=false;
  auto* key=reinterpret_cast<game_stl::String*>(&name);
  if(static_cast<I32>(Xml_Cursor_Get_Name(&cursor,&name))<0){Debug_Printf("Error reading template name in AI template XML file %s.\012",file->c_str());result=false;}
  else{
   void* value=Find_Template_WT(store,Uppercase_Thread_String_UB(key));
   if(value){if(!reload){Debug_Printf("Template %s already exists when parsing AI template XML file %s.\012",name.c_str(),file->c_str());result=false;}else if(!Parse_AI_Template_Fields_UX(value,&cursor))fatal=true;}
   else{
    std::unique_ptr<void,void(*)(void*)> pending(Create_AI_Template_WL(key,&cursor),[](void* p){engine::ai::Release_Template_Record(nullptr,p);});
    if(!pending)fatal=true;
    else if(!Find_Template_WT(store,Uppercase_Thread_String_UB(key))){if(engine::ai::Insert_Proposal_Value(self,key,pending.get()))pending.release();}
   }
  }
  if(fatal){Debug_Printf("Failed to parse template %s in AI template XML file %s.\012",name.c_str(),file->c_str());Debug_Printf("Unable to continue parsing AI template XML file %s.\012",file->c_str());result=false;break;}
 }while(static_cast<I32>(Xml_Cursor_Next_Sibling(&cursor))>=0);
 return result;
}
REIMPL_REPLACE(0x1404e90b0,leaf::Load_AI_Template_File_WT);
}
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
namespace {
struct Console_WT {std::uint8_t Initialized;std::uint8_t Gap1[7];void* Font;std::uint8_t Visible;std::uint8_t Gap11[0x83];U32 Columns;I32 Lines;std::uint8_t Gap9c[4];game_stl::Vector<void*> Text;float LineHeight,CharacterWidth;void* Background;};
CHECK_WT(Console_WT,Initialized,0);CHECK_WT(Console_WT,Font,8);CHECK_WT(Console_WT,Visible,0x10);CHECK_WT(Console_WT,Columns,0x94);CHECK_WT(Console_WT,Lines,0x98);CHECK_WT(Console_WT,Text,0xa0);CHECK_WT(Console_WT,LineHeight,0xb8);CHECK_WT(Console_WT,CharacterWidth,0xbc);CHECK_WT(Console_WT,Background,0xc0);
}
namespace leaf {
bool Initialize_Console_WT(void* self){
 return engine::console::Initialize_Resources(self,Execute_Lazy_Console_Command_ABX);
}
REIMPL_REPLACE(0x14007d100,leaf::Initialize_Console_WT);
}
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/collision/static_query_storage.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
namespace {
struct Bounds_Type_WT {std::uint8_t Gap0[0x54];std::uint8_t Enabled;};CHECK_WT(Bounds_Type_WT,Enabled,0x54);
struct Bounds_Object_WT {std::uint8_t Gap0[0x78];float Position[2];std::uint8_t Gap80[0x70];void* Alternate;std::uint8_t Gapf8[0x1a0];Bounds_Type_WT* Type;std::uint8_t Gap2a0[0xa8];std::uint8_t Team;std::uint8_t Gap349[0x17];std::uint8_t AlternateFlag;};
CHECK_WT(Bounds_Object_WT,Position,0x78);CHECK_WT(Bounds_Object_WT,Alternate,0xf0);CHECK_WT(Bounds_Object_WT,Type,0x298);CHECK_WT(Bounds_Object_WT,Team,0x348);CHECK_WT(Bounds_Object_WT,AlternateFlag,0x360);
struct World_WT {std::uint8_t Gap0[0x18];void* Registry;};CHECK_WT(World_WT,Registry,0x18);
struct Epoch_WT {std::uint8_t Gap0[0xd4];I32 Epoch;};CHECK_WT(Epoch_WT,Epoch,0xd4);
}
namespace leaf {
bool Has_Overlapping_Mask_Object_WT(void* self){
 auto* object=static_cast<Bounds_Object_WT*>(self);
 if(object->Team!=0xff){
  // signature from call site 0x14039a63e: RCX self, EDX 0x16; RAX behavior, slot 2.
  void* behavior=Slot_WT<void*(*)(void*,U32)>(self,2)(self,0x16);if(!behavior)return false;
  for(I32 i=0;i<collision::Interface_Member_Count(behavior);++i){void* item=collision::Interface_Member_At(behavior,i);if(item&&Has_Overlapping_Mask_Object_WT(item))return true;}return false;
 }
 if(object->AlternateFlag!=0xff)return object->Alternate?Has_Nonnegative_Index_SC(object->Alternate):false;
 void* world=*engine::modes::Manager_Field<void*,0x38>();if(!world)return false;
 // signature from call sites 0x14039a6d0/0x14039a72f: RCX world only; RAX object, slot 71.
 using Get=void*(*)(void*);if(!Slot_WT<Get>(world,71)(world))return false;
 auto* ids=&collision::Overlapping_Mask_Ids();if(ids->Last!=ids->First)ids->Last=ids->First;
 void* provider=Slot_WT<Get>(world,71)(world);Collect_Matching_Mask_Ids_TZ(provider,8,ids);float point[2]={object->Position[0],object->Position[1]};
 for(U32 i=0;static_cast<U64>(i)<static_cast<U64>(ids->Last-ids->First);++i){auto* candidate=static_cast<Bounds_Object_WT*>(collision::Find_Object_By_Id(static_cast<World_WT*>(*engine::modes::Manager_Field<void*,0x38>())->Registry,ids->First[i]));
  if(candidate&&candidate->Type->Enabled){alignas(8) std::uint8_t rectangle[0x30];Construct_Rotated_Bounds_KR(candidate,rectangle);if(Oriented_Rect_Contains_Point_BV(rectangle,point))return true;}}
 return false;
}
REIMPL_REPLACE(0x14039a620,leaf::Has_Overlapping_Mask_Object_WT);
}
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_qw/leaf_api_qw.hpp"
namespace leaf {
void Create_Frame_Number_Text_WT(I32 number){
 Clear_Global_Render_Objects_QW();auto name=Heap_Text_WT(0x140802df0,16);*engine::video::Field<void*,0x140b306c0>()=Find_Or_Load_Font_VS(engine::text::Font_Manager(),&name,8,0,0,0,1.0f);game_stl::Tidy(&name);
 char narrow[0x100];wchar_t wide[0x100];Format_Narrow_Unbounded_Flagged_IY(narrow,"%d",number);reimpl::call<std::size_t>(0x140780628,wide,narrow,std::size_t{0x100});
 game_stl::WString text{};text.Capacity=7;Assign_Wide_Text_TC(&text,wide,std::wcslen(wide));void* object=nullptr;void* storage=game_stl::Game_New(0xc8);
 if(storage){float color[4];auto* rgba=engine::graphics::Color_Constructor<float*(*)(float*,I32,I32,I32,I32)>(color,255,255,255,255);object=Construct_Positioned_Draw_Text_TZ(storage,&text,(0x1.e66666p-1f),(0x1.99999ap-5f),rgba,*engine::video::Field<void*,0x140b306c0>(),0,0);}
 *engine::video::Field<void*,0x140b306b8>()=object;reimpl::original<void(*)(void*,void*)>(0x14025c220)(engine::ui::Movie_UI_Scene<void*>(),object);
 if(text.Capacity>=8)game_stl::Deallocate_Bytes(text.Pointer,text.Capacity*2+2);
}
REIMPL_REPLACE(0x14044f9e0,leaf::Create_Frame_Number_Text_WT);
}
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_fv/leaf_api_fv.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_ve/leaf_api_ve.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
namespace {
struct Connection_WT {I32 Kind;std::uint8_t Gap4[0x18];std::uint8_t Active;std::uint8_t Gap1d[0x23];std::uint8_t Address[8];};CHECK_WT(Connection_WT,Kind,0);CHECK_WT(Connection_WT,Active,0x1c);CHECK_WT(Connection_WT,Address,0x40);
struct Connection_Record_WT {std::uint8_t Address[8];Connection_WT* Connection;I32 State;std::uint8_t Active;std::uint8_t Gap15[3];I32 Index;std::uint8_t Gap1c[4];};
CHECK_WT(Connection_Record_WT,Address,0);CHECK_WT(Connection_Record_WT,Connection,8);CHECK_WT(Connection_Record_WT,State,0x10);CHECK_WT(Connection_Record_WT,Active,0x14);CHECK_WT(Connection_Record_WT,Index,0x18);static_assert(sizeof(Connection_Record_WT)==0x20);
struct Connection_Manager_WT {std::uint8_t Gap0[0x10];game_stl::Vector<Connection_Record_WT> Records;std::uint8_t Active;std::uint8_t Gap29[3];I32 Selected;};CHECK_WT(Connection_Manager_WT,Records,0x10);CHECK_WT(Connection_Manager_WT,Active,0x28);CHECK_WT(Connection_Manager_WT,Selected,0x2c);
void* Connection_Payload_WT(void* connection){return reinterpret_cast<void*>(leaf::Pop_Connection_Reliable_Value(connection,net::Packet_Filter(net::PacketFilterId::Kind13)));}
bool Packet_Matches_WT(void* packet){return leaf::Masked_Bits_Field_Matches_Stream_KQ_Entry(net::Packet_Filter(net::PacketFilterId::Kind13),static_cast<BitStreamClass*>(packet));}
void Remove_Packet_WT(void* packet){net::Return_Packet(net::Primary_Packet_Pool(),packet);}
U32 Connection_Time_WT(){return engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();}
}
namespace leaf {
void Service_Debug_Connections_WT(void* self){
 auto* manager=static_cast<Connection_Manager_WT*>(self);if(!manager->Active)return;Service_Global_Connection_Group_WB();
 for(I32 i=0;i<static_cast<I32>(manager->Records.Last-manager->Records.First);++i){if(manager->Records.First[i].State==1&&Find_Kind4_Entry_Matching_Key(net::Primary_Connections(),&manager->Records.First[i])){auto* record=&manager->Records.First[i];record->Connection=static_cast<Connection_WT*>(Find_Connection_By_Address(net::Primary_Connections(),record));Send_Connection_State_Packet_PT(self,&manager->Records.First[i]);}}
 for(I32 i=0;i<net::Primary_Connection_Count();++i){auto* connection=static_cast<Connection_WT*>(net::Manager_At<void>(net::Primary_Connections(),i));if(!connection->Active)continue;
  I32 n=static_cast<I32>(manager->Records.Last-manager->Records.First),j=0;while(j<n&&manager->Records.First[j].Connection!=connection)++j;if(j!=n)continue;void* packet=Connection_Payload_WT(connection);if(!packet)continue;
  auto& vector=manager->Records;U64 requested=static_cast<U64>(vector.Last-vector.First)+1;if(requested>static_cast<U64>(vector.End-vector.First))Grow_Connection_Records_SJ(&vector,requested);
  else {auto* record=vector.Last;leaf_f::Init_Int_Word_Record(reinterpret_cast<leaf_f::IntWordRecord*>(record),0,0);record->Connection=nullptr;record->State=0;record->Active=0;++vector.Last;}
  auto* record=vector.Last-1;record->Connection=connection;Copy_Word_RW(record,connection->Address);record->Active=1;record=vector.Last-1;record->Index=static_cast<I32>(vector.Last-vector.First)-1;(vector.Last-1)->State=2;manager->Selected=(vector.Last-1)->Index;
  if(Packet_Matches_WT(packet)){Process_Lua_Debug_Message_VE(self,vector.Last-1,packet);Remove_Packet_WT(packet);}
 }
 static U32 last_heartbeat=Connection_Time_WT();
 for(I32 i=0;i<static_cast<I32>(manager->Records.Last-manager->Records.First);){auto* record=&manager->Records.First[i];void* connection=record->Connection;
  if(connection&&record->Active&&(net::Connection_Timed_Out(connection)||manager->Records.First[i].Connection->Kind==7)){Remove_Connection_Record_SJ(self,i);continue;}
  connection=manager->Records.First[i].Connection;void* packet=connection?Connection_Payload_WT(connection):nullptr;
  if(packet){if(Packet_Matches_WT(packet)){Process_Lua_Debug_Message_VE(self,&manager->Records.First[i],packet);Remove_Packet_WT(packet);}continue;}++i;
 }
 if(Connection_Time_WT()-last_heartbeat>5000){for(I32 i=0;i<static_cast<I32>(manager->Records.Last-manager->Records.First);++i){auto* record=&manager->Records.First[i];if(!record->Connection||!record->Active||record->State!=7)continue;
   void* packet=Acquire_Packet_PO(net::Primary_Packet_Pool(),0);if(!packet)continue;
   // signature from call site 0x140250507: RCX packet only, vtable in RDX is scratch; slot 0 result ignored.
   Slot_WT<void(*)(void*)>(packet,0)(packet);net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind13),packet);static_cast<BitStreamClass*>(packet)->BitStreamClass::Write_Bits(13,32);
   leaf::Query_Connection_Reliable(manager->Records.First[i].Connection,packet,nullptr);
  }last_heartbeat=Connection_Time_WT();}
}
REIMPL_REPLACE(0x140250150,leaf::Service_Debug_Connections_WT);
}
#include "game/behaviors/behavior.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
namespace {
struct Tether_Target_WT {std::uint8_t Gap0[0x78];float Position[3];};CHECK_WT(Tether_Target_WT,Position,0x78);
struct Tether_WT {std::uint8_t Gap0[0x50];Tether_Target_WT* Target;std::uint8_t Gap58[8];float Distance;};CHECK_WT(Tether_WT,Target,0x50);CHECK_WT(Tether_WT,Distance,0x60);
struct Render_Object_WT {std::uint8_t Gap0[0x58];I32 Owner;std::uint8_t Gap5c[0x64];Tether_WT* Tether;std::uint8_t Gapc8[0x1d8];void* Model;std::uint8_t Gap2a8[8];void* Parent;std::uint8_t Gap2b8[0x7f];std::uint8_t Special;};
CHECK_WT(Render_Object_WT,Owner,0x58);CHECK_WT(Render_Object_WT,Tether,0xc0);CHECK_WT(Render_Object_WT,Model,0x2a0);CHECK_WT(Render_Object_WT,Parent,0x2b0);CHECK_WT(Render_Object_WT,Special,0x337);
struct Model_WT {std::uint8_t Gap0[0xc4];I32 Gate;};CHECK_WT(Model_WT,Gate,0xc4);
struct Player_Color_WT {std::uint8_t Gap0[0x68];void* Color;};CHECK_WT(Player_Color_WT,Color,0x68);
void Free_Dynamic_WT(DynamicVectorClass<void*>* vector){foundation::free_dynamic_vector_storage(vector);}
}
namespace leaf {
U32 Update_Tether_Model_WT(void* self,void* input,I32 frame){
 if(!input)return 0x650000;static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(input),frame);auto* object=static_cast<Render_Object_WT*>(input);auto* tether=object->Tether;
 if(tether){if(tether->Target){float point[3]={tether->Target->Position[0],tether->Target->Position[1],tether->Target->Position[2]};float distance=reimpl::original<float(*)(void*,const float*)>(0x140396520)(input,point);float delta=tether->Distance-distance;float magnitude=static_cast<float>(foundation::Absolute(static_cast<double>(delta)));if(magnitude>(0x1.99999ap-4f))Update_Tether_Render_SN(self,input);}
  if(!object->Parent){void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner);if(player!=Current_Pointer(::players::Primary_Field<void>()))Notify_Owner_Visibility_VR(input,Current_Pointer(::players::Primary_Field<void>()));}
  if(object->Model){auto* model=static_cast<Model_WT*>(game::Get_Hierarchy_Model(object->Model));if(model&&Max_Object_Field_C4(model)>0){DynamicVectorClass<void*> contents{}; // Private storage-only temporary.
    Append_Contained_Objects_CF(input,&contents,1);I32 enabled=0,total=0;
    for(I32 i=0;i<contents.ActiveCount;++i){auto* child=static_cast<Render_Object_WT*>(contents.Vector[i]);if(child->Special!=0xff)continue;if(gameobject::Has_Type_Flags_13_14(static_cast<GameObjectClass*>(contents.Vector[i]))&&static_cast<std::uint8_t>(Get_Object_Gate(child)))++enabled;else if(static_cast<std::uint8_t>(Get_Object_Gate(child)))++enabled;++total;}
    model->Gate=enabled>0&&enabled==total?1:0;Free_Dynamic_WT(&contents);}}
  if(object->Model){auto* player=static_cast<Player_Color_WT*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner));float color[4];::Float4_Copy(color,static_cast<const float*>(Select_Field_By_Current(player->Color,0)));float rgb[3]={color[0],color[1],color[2]};Set_Model_Color_WL(object->Model,rgb,0);}
 }return 0x650000;
}
REIMPL_REPLACE(0x1404352f0,leaf::Update_Tether_Model_WT);
}
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
namespace {
struct Selection_Source_WT {std::uint8_t Gap0[0x1188];DynamicVectorClass<void*> Groups[1];};CHECK_WT(Selection_Source_WT,Groups,0x1188);
struct Selection_Mode_WT {std::uint8_t Gap0[0x203c];I32 Mode;};CHECK_WT(Selection_Mode_WT,Mode,0x203c);
struct Selection_Node_WT {std::uint8_t Gap0[8];Selection_Node_WT* Next;std::uint8_t Gap10[8];std::uint8_t* Member;};CHECK_WT(Selection_Node_WT,Next,8);CHECK_WT(Selection_Node_WT,Member,0x18);
struct Selection_List_WT {std::uint8_t Gap0[8];Selection_Node_WT Sentinel;};CHECK_WT(Selection_List_WT,Sentinel,8);
void Append_Selection_WT(DynamicVectorClass<void*>& vector,void* item){I32 capacity=vector.VectorMax;if(vector.ActiveCount>=capacity){I32 growth=capacity/5;if(growth<10)growth=10;leaf::Resize_Pointer_Vector_BV(&vector,static_cast<U32>(capacity+growth),0,1);}vector.Vector[vector.ActiveCount++]=item;}
}
namespace leaf {
void Select_Related_Objects_WT(void* self,void* input){
 void* object=reinterpret_cast<void*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(input),0));
 // signature from call site 0x14030da70: RCX input only; EAX count, slot 60.
 I32 count=Slot_WT<I32(*)(void*)>(input,60)(input);DynamicVectorClass<void*> selected;reimpl::use_original_vtable(&selected,0x140800488);selected.Vector=nullptr;selected.ActiveCount=0;selected.VectorMax=0;selected.IsAllocated=0;
 if(count==1){if(static_cast<Selection_Mode_WT*>(self)->Mode==1){selected.Vector=static_cast<void**>(reimpl::call<void*>(0x140769c9c,U64{0x50}));selected.VectorMax=10;selected.Vector[0]=object;++selected.ActiveCount;}
  else if(object&&GameObject_Get_Effective_Type_OV(object)){I32 index=0;if(!Has_Restricted_Unit_VU(self,object))index=static_cast<I32>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(input),1));auto* source=&static_cast<Selection_Source_WT*>(self)->Groups[index];for(I32 i=0;i<source->ActiveCount;++i)Append_Selection_WT(selected,source->Vector[i]);}
  else Append_Selection_WT(selected,object);
 }else {void* type=object?GameObject_Get_Effective_Type_OV(object):nullptr;I32 player=Current_Pointer_Field_4C(::players::Primary_Field<void>());auto* world=static_cast<World_WT*>(*engine::modes::Manager_Field<void*,0x38>());auto* list=reinterpret_cast<Selection_List_WT*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(world->Registry),player));
  for(auto* node=list->Sentinel.Next;node!=&list->Sentinel;node=node->Next){void* candidate=node->Member?node->Member-0x18:nullptr;if((candidate?GameObject_Get_Effective_Type_OV(candidate):nullptr)==type)Append_Selection_WT(selected,candidate);}}
 void* storage=game_stl::Game_New(0x248);void* event=storage?Construct_Select_Event_TA(storage):nullptr;Collect_Unique_Object_Ids(event,&selected);Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
 // signature from call site 0x14030e148: RCX local vector, DL 1; result ignored.
 auto callback=*engine::simulation::Auto_Resolve_Field<void(*)(void*,std::uint8_t),0x20>();if(callback)callback(&selected,1);Free_Dynamic_WT(&selected);
}
REIMPL_REPLACE(0x14030da30,leaf::Select_Related_Objects_WT);
}
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/statics/static_templates.hpp"
namespace {
struct Cursor_Type_WT {std::uint8_t Gap0[0x27];std::uint8_t Allied;std::uint8_t Gap28[0x19];std::uint8_t Targetable;std::uint8_t Gap42[0xa5];std::uint8_t Disabled;std::uint8_t Gape8[0x1d00];I32 AbilityCursor;std::uint8_t Gap1dec[0x5c0];I32 Capacity;};
CHECK_WT(Cursor_Type_WT,Allied,0x27);CHECK_WT(Cursor_Type_WT,Targetable,0x41);CHECK_WT(Cursor_Type_WT,Disabled,0xe7);CHECK_WT(Cursor_Type_WT,AbilityCursor,0x1de8);CHECK_WT(Cursor_Type_WT,Capacity,0x23ac);
struct Cursor_Count_WT {std::uint8_t Gap0[0x28];I32 Count;};CHECK_WT(Cursor_Count_WT,Count,0x28);
struct Cursor_Ability_WT {std::uint8_t Gap0[8];std::uint8_t Entries[1];};CHECK_WT(Cursor_Ability_WT,Entries,8);
struct Cursor_State_WT {std::uint8_t Gap0[0x28];std::uint8_t Active;};CHECK_WT(Cursor_State_WT,Active,0x28);
struct Cursor_Object_WT {std::uint8_t Gap0[0x18];std::uint8_t ListMember[0x40];I32 Owner;std::uint8_t Gap5c[0x1c];float Position[3];std::uint8_t Gap84[0x74];Cursor_Count_WT* Count;Cursor_Ability_WT* Ability;std::uint8_t Gap108[8];void* Group;std::uint8_t Gap118[0x40];Cursor_State_WT* State;std::uint8_t Gap160[0x138];Cursor_Type_WT* Type;void* Model;std::uint8_t Gap2a8[8];Cursor_Object_WT* Parent;std::uint8_t Gap2b8[0x7b];std::uint8_t Move;std::uint8_t Gap334[1];std::uint8_t Target;std::uint8_t Gap336[0x12];std::uint8_t Team;std::uint8_t Gap349[0x12];std::uint8_t Build;std::uint8_t Gap35c[1];std::uint8_t OwnAction;std::uint8_t Gap35e[0x23];std::uint8_t Special1,Special2,CapacitySource;std::uint8_t Gap384[4];std::uint8_t Special3;std::uint8_t Gap389[5];std::uint8_t Special4;std::uint8_t Gap38f[0x11];std::uint8_t Flags,Flags2;};
CHECK_WT(Cursor_Object_WT,ListMember,0x18);CHECK_WT(Cursor_Object_WT,Owner,0x58);CHECK_WT(Cursor_Object_WT,Position,0x78);CHECK_WT(Cursor_Object_WT,Count,0xf8);CHECK_WT(Cursor_Object_WT,Ability,0x100);CHECK_WT(Cursor_Object_WT,Group,0x110);CHECK_WT(Cursor_Object_WT,State,0x158);CHECK_WT(Cursor_Object_WT,Type,0x298);CHECK_WT(Cursor_Object_WT,Model,0x2a0);CHECK_WT(Cursor_Object_WT,Parent,0x2b0);CHECK_WT(Cursor_Object_WT,Move,0x333);CHECK_WT(Cursor_Object_WT,Target,0x335);CHECK_WT(Cursor_Object_WT,Team,0x348);CHECK_WT(Cursor_Object_WT,Build,0x35b);CHECK_WT(Cursor_Object_WT,OwnAction,0x35d);CHECK_WT(Cursor_Object_WT,Special1,0x381);CHECK_WT(Cursor_Object_WT,Special2,0x382);CHECK_WT(Cursor_Object_WT,CapacitySource,0x383);CHECK_WT(Cursor_Object_WT,Special3,0x388);CHECK_WT(Cursor_Object_WT,Special4,0x38e);CHECK_WT(Cursor_Object_WT,Flags,0x3a0);CHECK_WT(Cursor_Object_WT,Flags2,0x3a1);
struct Cursor_Selection_WT {void* Vtable;Selection_Node_WT Sentinel;std::uint8_t Gap28[8];I32 Count;std::uint8_t Gap34[0x14];};CHECK_WT(Cursor_Selection_WT,Sentinel,8);CHECK_WT(Cursor_Selection_WT,Count,0x30);static_assert(sizeof(Cursor_Selection_WT)==0x48);
struct Cursor_Manager_WT {std::uint8_t Gap0[0x20];void* Mode;std::uint8_t Gap28[0x18];Selection_Node_WT Objects;std::uint8_t Gap60[0x160];Cursor_Selection_WT* Selections;std::uint8_t Gap1c8[0x288];DynamicVectorClass<void*> Scratch;};CHECK_WT(Cursor_Manager_WT,Mode,0x20);CHECK_WT(Cursor_Manager_WT,Objects,0x40);CHECK_WT(Cursor_Manager_WT,Selections,0x1c0);CHECK_WT(Cursor_Manager_WT,Scratch,0x450);
struct Cursor_Player_WT {std::uint8_t Gap0[0x4c];I32 Index;std::uint8_t Gap50[0x18];void* Faction;};CHECK_WT(Cursor_Player_WT,Index,0x4c);CHECK_WT(Cursor_Player_WT,Faction,0x68);
struct Cursor_Faction_WT {std::uint8_t Gap0[0x10b];std::uint8_t Special;};CHECK_WT(Cursor_Faction_WT,Special,0x10b);
struct Cursor_Timeout_WT {std::uint8_t Gap0[0x394];I32 Time;};CHECK_WT(Cursor_Timeout_WT,Time,0x394);
struct Cursor_Bounds_WT {float Center[3];float Extent[3];};CHECK_WT(Cursor_Bounds_WT,Center,0);CHECK_WT(Cursor_Bounds_WT,Extent,0xc);
struct Cursor_Hardpoint_WT {std::uint8_t Gap0[0xc0];void* Busy;};CHECK_WT(Cursor_Hardpoint_WT,Busy,0xc0);
Cursor_Object_WT* Cursor_Member_WT(Selection_Node_WT* node){return node->Member?reinterpret_cast<Cursor_Object_WT*>(node->Member-0x18):nullptr;}
bool Cursor_Special_WT(Cursor_Object_WT* object){return object->Special1!=0xff||object->Special2!=0xff||object->Special3!=0xff;}
void* Cursor_Player_WT_Get(){return leaf::Current_Pointer(::players::Primary_Field<void>());}
bool Cursor_Modifier_WT(){return (statics::Is_Key_Down<0x12>()&&statics::Is_Key_Down<0x11>())||*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc0>()!=0;}
bool Cursor_Selected_WT(void* object){return gameobject::Is_Selection_Flag_Set(static_cast<GameObjectClass*>(object));}
bool Cursor_Tactical_WT(void* mode){
 // signature from call sites 0x1402ad2c9/0x1402ad675/0x1402ad863: RCX mode; AL result, slot 30.
 return Slot_WT<bool(*)(void*)>(mode,30)(mode);
}
I32 Cursor_Mode_WT(void* mode){
 // signature from call sites 0x1402ad391/0x1402ad8a2/0x1402ad938/0x1402ade16/0x1402ade89: RCX mode; EAX result, slot 28.
 return Slot_WT<I32(*)(void*)>(mode,28)(mode);
}
void* Cursor_Behavior_WT(void* object,U32 id){
 // signature from call sites 0x1402ad5b6/0x1402adcae/0x1402adcdd/0x1402adc78/0x1402add70: RCX object, EDX id; RAX behavior, slot 2.
 return Slot_WT<void*(*)(void*,U32)>(object,2)(object,id);
}
bool Cursor_Bribe_WT(void* ability){
 if(!ability)return false;
 // signature from call sites 0x1402ad495/0x1402ad510: RCX ability; RAX name, slot 2.
 return Slot_WT<const char*(*)(void*)>(ability,2)(ability)==engine::abilities::Tactical_Bribe_Name(ability);
}
}
namespace leaf {
I32 Determine_Object_Cursor_WT(void* self,void* input,const float* point,void* buildType,std::uint8_t* out,void* abilities,I32 abilityId){
 auto* manager=static_cast<Cursor_Manager_WT*>(self);auto* target=static_cast<Cursor_Object_WT*>(input);if(out)*out=0;I32 player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
 if(Cursor_Tactical_WT(manager->Mode)){Show_UI_Component_339_LY();Cursor_Bounds_WT bounds;
  // signature from call site 0x1402ad2ef: RCX mode, RDX six-float out local; vtable in R8 is scratch; result ignored, slot 63.
  Slot_WT<void(*)(void*,void*)>(manager->Mode,63)(manager->Mode,&bounds);
  if(bounds.Center[0]-bounds.Extent[0]>point[0]||point[0]>bounds.Center[0]+bounds.Extent[0]||bounds.Center[1]-bounds.Extent[1]>point[1]||point[1]>bounds.Center[1]+bounds.Extent[1])return 7;}
 if(buildType){
  // signature from call site 0x1402ad37b: RCX mode, EDX player, R8 point, R9 type, stack bytes 0 and 1; AL result, slot 80.
  if(Slot_WT<bool(*)(void*,I32,const float*,void*,std::uint8_t,std::uint8_t)>(manager->Mode,80)(manager->Mode,player,point,buildType,0,1)){I32 cost=Field_Pair_By_Index(buildType,Cursor_Mode_WT(manager->Mode));float rounded=static_cast<float>(cost)+0.5f;I32 limit=Player_Population_Limit_PB(self,player);I32 used=Rounded_Group_Float_Sum_JL(self,player);if(limit-used>=static_cast<I32>(rounded))return 8;}return 7;}
 auto* list=static_cast<DynamicVectorClass<void*>*>(abilities);
 if(list&&abilityId&&list->ActiveCount>0){for(I32 i=0;i<list->ActiveCount;++i){auto* source=static_cast<Cursor_Object_WT*>(list->Vector[i]);if(!source->Ability)continue;void* entries=source->Ability->Entries;
   if(static_cast<std::uint8_t>(Invoke_Ability_UU(entries,abilityId,target))){if(!target)return 23;if(Relate_Related_Owner_Pair_Entry(source,static_cast<U32>(target->Owner),0)!=1)return Relate_Flag_Owner_Pair_Entry(source,static_cast<U32>(target->Owner),0)==1?19:0;
    if(Check_Mode_Grid_Points_PC(manager->Mode,player,target,0))return 22;if(Cursor_Bribe_WT(Find_Entry_By_Id_38(source->Ability->Entries,abilityId))){Update_Bribe_Display_UY(engine::ui::Command_Bar_At<void,0x140b27f60>(),source,target);return 27;}return 21;
   }if(Cursor_Bribe_WT(Find_Entry_By_Id_38(source->Ability->Entries,abilityId)))return 28;
  }return 22;}
 if(target){if(target->Build!=0xff&&Relate_Flag_Owner_Pair_Entry(target,static_cast<U32>(player),0)==1&&!Check_Mode_Grid_Points_PC(manager->Mode,player,target,0)){
   if(Can_Issue_Build_Request_WC(Cursor_Behavior_WT(target,0x29),target)==true){auto* current=static_cast<Cursor_Player_WT*>(Cursor_Player_WT_Get());if(static_cast<I32>(Production_Option_Count_BW(target->Type,current->Faction))>0)return 9;}}
  bool allied=true;if(target->Owner==player){if(target->OwnAction!=0xff)return Cursor_Modifier_WT()?3:10;}
  else {void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),target->Owner);void* current=Cursor_Player_WT_Get();allied=Flag_Table_Is_Clear_For_Entry(owner,current)&&target->Type->Allied!=0;}
  if(allied&&Cursor_Tactical_WT(manager->Mode)){auto* parent=target->Parent?target->Parent:target;auto* selection=&manager->Selections[player];if(selection){if(!Value_List_Contains(selection,parent?parent->ListMember:nullptr)){
      if(Cursor_Modifier_WT())return 3;if(selection->Count<=0)return Cursor_Selected_WT(target)?1:0;
      if(Cursor_Special_WT(target)&&!(target->Flags2&0x40)){if(Remaining_Capacity_BW(target)){for(auto* node=selection->Sentinel.Next;node!=&selection->Sentinel;node=node->Next){auto* source=Cursor_Member_WT(node);if(source->CapacitySource!=0xff&&Check_Byte_Flags_And_Child(source)&&Masks_Overlap_Or_Unset_Entry(target,source)&&static_cast<I32>(Remaining_Capacity_BW(target))>=source->Type->Capacity)return 32;}}
       if(selection->Count==1&&target->Count&&target->Count->Count&&Value_List_Contains(selection,target->ListMember))return 33;}return 4;
     }if(Cursor_Special_WT(target)&&selection->Count==1&&target->Count&&target->Count->Count&&Value_List_Contains(selection,target->ListMember))return 33;}
   if(Has_Any_Unit_Ability_VU(target)==true)return 11;
  }
 }
 if(Cursor_Tactical_WT(manager->Mode)){void* matching=leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),manager->Mode);auto* modeObject=static_cast<Cursor_Object_WT*>(Find_Next_Mode_Object_PE(engine::modes::Manager_Field<void,0x0>()));
  if((modeObject&&modeObject->Owner==player)||Cursor_Mode_WT(manager->Mode)!=2||!matching){
   for(I32 i=0;i<(+[](void*) -> std::int32_t { return static_cast<std::int32_t>(::tiny::Return_Constant<3>()); })(manager->Mode);++i){auto* source=static_cast<Cursor_Object_WT*>(reimpl::original<void*(*)(void*,I32,I32)>(0x14035e4d0)(manager->Mode,player,i));if(!source)continue;void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),source->Owner);if(owner==Cursor_Player_WT_Get()&&source->State&&source->State->Active==1){I32 cursor=12;if(source->Type->AbilityCursor>=0){I32 value=source->Type->AbilityCursor+12;cursor=value<14?value:14;}void* behavior=Cursor_Behavior_WT(source,0x2f);
      if(behavior)return reimpl::original<bool(*)(void*,void*,void*)>(0x140491f80)(behavior,source,target)==true?cursor:15;behavior=Cursor_Behavior_WT(source,0x37);if(!behavior)return 15;return reimpl::original<bool(*)(void*,const float*)>(0x1404ea660)(behavior,point)?cursor:15;}}
   if(Cursor_Mode_WT(manager->Mode)==2&&static_cast<Cursor_Faction_WT*>(static_cast<Cursor_Player_WT*>(Cursor_Player_WT_Get())->Faction)->Special==1){manager->Scratch.ActiveCount=0;
    for(auto* node=manager->Objects.Next;node!=&manager->Objects;node=node->Next){auto* source=Cursor_Member_WT(node);if(source->Owner==-1||source->Special4==0xff)continue;Append_Selection_WT(manager->Scratch,source);if(manager->Scratch.ActiveCount>=0x7fffffff)break;}
    for(I32 i=0;i<manager->Scratch.ActiveCount;++i){void* source=manager->Scratch.Vector[i];if(source&&Child_Id_Lookup_Then_Flag_Clear(source,Cursor_Player_WT_Get(),0)==true){void* hardpoint=gameobject::Find_First_Hard_Point_Flag_50(static_cast<GameObjectClass*>(source));if(hardpoint&&reimpl::original<std::uint8_t(*)(void*)>(0x140385ac0)(hardpoint)==1){if(static_cast<Cursor_Hardpoint_WT*>(hardpoint)->Busy)return 15;float fraction=Fraction_Of_Counter(hardpoint);if(1.0f>fraction)return 15;return Attachment_Covers_Object_US(hardpoint,target)==true?12:15;}break;}}
   }
  }
 }
 auto* selection=&manager->Selections[player];if(!selection)return 0;
 if(selection->Count==0){if(!target)return 0;if(target->Target!=0xff&&Cursor_Selected_WT(target))return 16;if(!Cursor_Selected_WT(target)||target->Type->Disabled)return 0;
  if(target->Owner!=player&&(!Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())||target->Type->Allied!=1||Relate_Flag_Owner_Pair_Entry(target,static_cast<U32>(player),0)!=1))return 0;return Cursor_Modifier_WT()?3:1;}
 if(target){if(target->Target!=0xff){for(auto* node=selection->Sentinel.Next;node!=&selection->Sentinel;node=node->Next){auto* source=Cursor_Member_WT(node);if(source->Move!=0xff&&Check_Byte_Flags_And_Child(source))return 18;}}
  auto* current=static_cast<Cursor_Player_WT*>(Cursor_Player_WT_Get());auto* owner=static_cast<Cursor_Player_WT*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),target->Owner));
  if(!leaf_f::Get_Flag_Is_One(reinterpret_cast<leaf_f::FlagTableOwner*>(current),owner->Index)){if(Cursor_Selected_WT(target))return Cursor_Modifier_WT()?3:2;}
  else if(!(target->Flags&0x40)&&target->Model&&!::leaf::Target48_Flag30_Or_True_J_Entry(target->Model)&&!leaf::Timeout_Check_Field_2BC_Entry(target)&&target->Type->Targetable==1){
   if(!out||!current)return 5;auto* own=&manager->Selections[current->Index];if(!own||own->Count<1)return 5;Cursor_Object_WT* closest=nullptr;float best=-1.0f;
   for(auto* node=own->Sentinel.Next;node!=&own->Sentinel;node=node->Next){auto* source=Cursor_Member_WT(node);if(source){float y=target->Position[1]-source->Position[1],x=target->Position[0]-source->Position[0],z=target->Position[2]-source->Position[2];float distance=y*y+x*x+z*z;if(!closest||best>distance){closest=source;best=distance;}}}
   if(!closest)return 5;void* behavior=nullptr;if(closest->Team==0xff)behavior=Cursor_Behavior_WT(closest,9);else if(closest->Group){void* first=Get_First_Node_Link(closest->Group);if(first)behavior=Cursor_Behavior_WT(first,9);}
   std::uint8_t result=1;if(behavior){
    // signature from call sites 0x1402add89/0x1402adda0: RCX behavior, RDX target, R8D 0; AL result, slots 44/45.
    if(Slot_WT<bool(*)(void*,void*,U32)>(behavior,44)(behavior,target,0)&&!Slot_WT<bool(*)(void*,void*,U32)>(behavior,45)(behavior,target,0))result=0;}
   *out=result;if(closest->Ability&&reinterpret_cast<Cursor_Timeout_WT*>(closest->Ability)->Time<0)return 34;return 5;
  }
 }
 if(Cursor_Mode_WT(manager->Mode)!=0){for(auto* node=selection->Sentinel.Next;node!=&selection->Sentinel;node=node->Next){auto* source=Cursor_Member_WT(node);if(source->Move==0xff||!Check_Byte_Flags_And_Child(source))continue;if(!source)return 0;
   if(Cursor_Mode_WT(manager->Mode)==1){float y=engine::modes::Terrain_Grid().Offset_Y+point[1];y/=engine::modes::Terrain_Grid().Cell_Height;float x=engine::modes::Terrain_Grid().Offset_X+point[0];x/=engine::modes::Terrain_Grid().Cell_Width;I32 index=static_cast<I32>(static_cast<U32>(static_cast<I32>(y))*static_cast<U32>(static_cast<I32>(engine::modes::Terrain_Grid().Width))+static_cast<U32>(static_cast<I32>(x)));auto* cell=reinterpret_cast<std::uint8_t*>(engine::modes::Terrain_Grid().Cells)+static_cast<std::int64_t>(index)*0x1c;U32 mask=0;
    auto* trace=engine::application::barrage_move_trace;
    if(trace && trace->query_point!=point)trace=nullptr;
    if(trace){trace->index=index;trace->cell=cell;}
    const bool matched=cell && Match_Faction_Mask_UB(cell,&mask,source);
    if(trace){trace->cell=nullptr;trace->matched=matched;}
    if(!matched)return 6;
   }
   return Cursor_Modifier_WT()?3:4;
  }}return 0;
}
REIMPL_REPLACE(0x1402ad280,leaf::Determine_Object_Cursor_WT);
}
