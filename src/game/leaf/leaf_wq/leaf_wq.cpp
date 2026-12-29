#include "game/ui/campaign_score.hpp"
#include "game/render/frame_lifecycle.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/gameobject/team_types.hpp"
#include <algorithm>
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_k/scaled_field_3a0.hpp"
#include "game/foundation/modifier_literals.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/players/index_lookup.hpp"
#include "game/net/broadcaster.hpp"
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/lua/script/fog_reveal.hpp"
#include "game/lua/script/game_commands.hpp"
#include "game/render/trade_routes.hpp"
#include "game/audio/sfx_conversation.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/render/terrain_decal_database.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ai/data_manager.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ai/perception_lifetime.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/signals/runtime.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/foundation/scanning.hpp"
#include "game/localization/database.hpp"
#include "game/io/content.hpp"
#include "game/io/archive_manager.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/packet_sender.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "leaf_api_wq.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_vh/leaf_api_vh.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/collision/collision_common.hpp"
#include <cstddef>
namespace {
// Original names unknown; fields established by 1406d5950.
struct Area_Link_WQ { std::uint8_t Pad[0x78]; game_stl::String Name; };
struct Area_Evaluator_WQ {
 void** Vtable; std::uint8_t Pad08[0xa0]; Area_Link_WQ* Link;
 std::uint8_t PadB0[0x40]; void* Area;
};
static_assert(offsetof(Area_Link_WQ,Name)==0x78);
static_assert(offsetof(Area_Evaluator_WQ,Link)==0xa8);
static_assert(offsetof(Area_Evaluator_WQ,Area)==0xf0);
// 1406f1ab0: player mode and object ownership/behavior link.
struct Weight_Evaluator_WQ { std::uint8_t Pad[0x198]; std::uint8_t AllPlayers; };
struct Weight_Object_WQ { std::uint8_t Pad[0x58]; std::int32_t Owner; std::uint8_t Pad5c[0x23c]; void* Behavior; };
struct Weight_Player_WQ { std::uint8_t Pad[0x4c]; std::uint32_t Id; };
static_assert(offsetof(Weight_Evaluator_WQ,AllPlayers)==0x198);
static_assert(offsetof(Weight_Object_WQ,Owner)==0x58);
static_assert(offsetof(Weight_Object_WQ,Behavior)==0x298);
static_assert(offsetof(Weight_Player_WQ,Id)==0x4c);
// LuaMemberFunctionWrapper<LuaFOWRevealCommandClass>, RTTI 1408bad40.
struct Reveal_Wrapper_WQ { void** Vtable; std::uint8_t Base[0x20]; void* Function; void* Owner; std::uint8_t Flag; std::uint8_t Tail[7]; };
static_assert(offsetof(Reveal_Wrapper_WQ,Function)==0x28);
static_assert(offsetof(Reveal_Wrapper_WQ,Owner)==0x30);
static_assert(offsetof(Reveal_Wrapper_WQ,Flag)==0x38);
static_assert(sizeof(Reveal_Wrapper_WQ)==0x40);
// TacticalAIManagerClass, RTTI 1408a8948. Teardown order is 40,48,50,38,58,60.
struct Tactical_Manager_WQ { void** Vtable; std::uint8_t Pad[0x30]; void* Managers[6]; };
static_assert(offsetof(Tactical_Manager_WQ,Managers)==0x38);
}
namespace leaf {
bool Average_Default_Matching_WQ(void* self,void* input,double* output) {
 return Average_Matching_Evaluations_WB(self,input,output,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c8c>());
}
REIMPL_REPLACE(0x140667110,leaf::Average_Default_Matching_WQ);
bool Average_Default_Owner_WQ(void* self,void* input,double* output) {
 return Average_Owner_Entries_VZ(self,input,output,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43cfc>());
}
REIMPL_REPLACE(0x14066b1b0,leaf::Average_Default_Owner_WQ);
// Callback installed by 1400942f0 and 140094340; preserve the registrar's AL.
bool Play_Credits_WQ() { return Play_Movie_WI(engine::video::Field<void,0x140b306dd>(),"Credits",1,nullptr,1,0); }
REIMPL_REPLACE(0x1400942b0,leaf::Play_Credits_WQ);
// End-movie callback installed at 140093cd4. Its caller ignores the result.
void Start_End_Movie_WQ() {
 Clear_Stream_Entry_List(audio::Music_Field<void,0x0>());
 Close_All_Audio_Streams_OE(audio::Primary_Audio_Field<void,0xf40>());
 if(!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
  const auto& presentation=engine::ui::Campaign_Score();
  auto callback=presentation.Movie_B.empty()
      ? +[] { Play_Credits_WQ(); }
      : +[] { Play_Startup_Movie_WO(); };
  Play_Movie_WI(engine::video::Field<void,0x140b306dd>(),presentation.Movie_A.c_str(),0,callback,1,0);
 }
}
REIMPL_REPLACE(0x140094340,leaf::Start_End_Movie_WQ);
bool Parse_Text_List_WQ(void* parser,void* list,void* output) {
 auto* values=static_cast<game_stl::List*>(list);
 if(!values->Size)return false;
 void* cursor=values->Head->Next;
 std::uint32_t count=0;
 while(Parse_Text_Group_VH(parser,&cursor,values->Head,output)==1) ++count;
 return static_cast<std::int32_t>(count)>=1;
}
REIMPL_REPLACE(0x1401dff70,leaf::Parse_Text_List_WQ);
bool Evaluate_Resolved_Area_WQ(void* object,void* context,double* output) {
 auto* self=static_cast<Area_Evaluator_WQ*>(object);
 if(self->Link) {
  void* mode=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),1);
  if(!mode)return false;
  // Signature from call site 1406d59a9: RCX receiver, RDX Link.Name; RAX pointer result, slot 48.
  using Find=void*(*)(void*,void*);
  void* area=(*static_cast<Find**>(mode))[48](mode,&self->Link->Name);
  if(area&&area!=self->Area) {
   // Signature from call site 1406d59c6: RCX self, RDX area; R8 is vtable scratch; slot 13.
   using Set=void(*)(void*,void*);
   reinterpret_cast<Set*>(self->Vtable)[13](self,area);
  }
  if(!self->Area){*output=0;return true;}
 }
 return Evaluate_Area_Threat_WJ(self,context,output);
}
REIMPL_REPLACE(0x1406d5950,leaf::Evaluate_Resolved_Area_WQ);
std::uint8_t Add_Object_Weights_WQ(void* evaluator,void* object,void* filter) {
 auto* self=static_cast<Weight_Evaluator_WQ*>(evaluator);
 auto* target=static_cast<Weight_Object_WQ*>(object);
 if(!target||!target->Behavior||filter)return 0;
 const auto owner=target->Owner;
 std::uint8_t changed=0;
 if(self->AllPlayers==1) {
  auto count=[] {return static_cast<std::int32_t>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3);};
  for(std::int32_t i=0;i<count();++i) {
   auto* player=static_cast<Weight_Player_WQ*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
   if(player&&Flag_Table_Is_Clear(player,owner)==1)changed|=Add_Weighted_Object_Keys_WI(self,target,player->Id);
  }
 } else changed=Add_Weighted_Object_Keys_WI(self,target,static_cast<std::uint32_t>(owner));
 if(changed==1)Apply_Effect_To_Two_Objects_CG(self,target,nullptr);
 return changed;
}
REIMPL_REPLACE(0x1406f1ab0,leaf::Add_Object_Weights_WQ);
void* Construct_FOW_Reveal_WQ(void* self) {return engine::lua::Construct_Game_Command(self,engine::lua::Game_Command::FogOfWar);}
REIMPL_REPLACE(0x1406a51b0,leaf::Construct_FOW_Reveal_WQ);
void* Delete_Tactical_AI_Manager_WQ(void* object,std::uint32_t flags) {
 auto* self=static_cast<Tactical_Manager_WQ*>(object);
 engine::ai::Install_Tactical_Manager_Table(self);
 for(unsigned i: {1u,2u,3u,0u,4u,5u}) {
  void*& manager=self->Managers[i];
  if(manager) {
   if(i==5)Clear_Target_List_QF(manager);
   else {
    // Signature from call sites 1405f4c5c/80/a6/cc and 1405f4cf2: RCX receiver only, slot 7.
    using Clear=void(*)(void*);(*static_cast<Clear**>(manager))[7](manager);
   }
   if(manager){using Destroy=void*(*)(void*,std::uint32_t);(*static_cast<Destroy**>(manager))[0](manager,1);}
   manager=nullptr;
  }
 }
 Destroy_AI_Diagnostics_WG(self,0,0,0);
 if(flags&1)game_stl::Game_Delete(self,0x70);
 return self;
}
REIMPL_REPLACE(0x1405f4c30,leaf::Delete_Tactical_AI_Manager_WQ);
}

#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_q/leaf_api_q.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include <cstring>
namespace {
// EnumConversionClass<T>: two 0x40-byte unordered maps and flags at +88.
struct Enum_Map_WQ {
 std::uint8_t Traits; std::uint8_t Pad1[3]; float LoadFactor;
 game_stl::ListNode* Head; std::uint64_t Size;
 game_stl::Vector<void*> Buckets; std::uint64_t Mask,MaxIndex;
};
struct Enum_Conversion_WQ { void** Vtable; Enum_Map_WQ ByName,ByValue; std::uint64_t Flags; };
static_assert(offsetof(Enum_Map_WQ,Traits)==0);
static_assert(offsetof(Enum_Map_WQ,LoadFactor)==4);
static_assert(offsetof(Enum_Map_WQ,Head)==8);
static_assert(offsetof(Enum_Map_WQ,Size)==0x10);
static_assert(offsetof(Enum_Map_WQ,Buckets)==0x18);
static_assert(offsetof(Enum_Map_WQ,Mask)==0x30);
static_assert(offsetof(Enum_Map_WQ,MaxIndex)==0x38);
static_assert(offsetof(Enum_Conversion_WQ,ByName)==8);
static_assert(offsetof(Enum_Conversion_WQ,ByValue)==0x48);
static_assert(offsetof(Enum_Conversion_WQ,Flags)==0x88);
static_assert(sizeof(Enum_Conversion_WQ)==0x90);
void Construct_Enum_Map_WQ(Enum_Map_WQ& map) {
 map.LoadFactor=0;map.Traits=0;map.Head=nullptr;map.Size=0;
 auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x38));
 head->Next=head;head->Prev=head;map.Head=head;
 map.Buckets={nullptr,nullptr,nullptr};map.Mask=7;map.MaxIndex=8;map.LoadFactor=1;
 leaf::Assign_Qword_Storage_KO(&map.Buckets,16,reinterpret_cast<std::uint64_t>(map.Head));
}
void Construct_Literal_WQ(game_stl::String& text,const char* value,std::size_t length,std::uint64_t capacity) {
 text.Size=length;text.Capacity=capacity;
 if(capacity>15){text.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1));std::memcpy(text.Pointer,value,length+1);}
 else std::memcpy(text.Buffer,value,length+1);
}
Enum_Conversion_WQ* Construct_Enum_WQ(const char* name,std::size_t length,std::uintptr_t vtable) {
 auto* result=static_cast<Enum_Conversion_WQ*>(game_stl::Game_New(0x90));
 if(result){game_stl::String text;Construct_Literal_WQ(text,name,length,31);
 leaf::Construct_UInt_Conversion_QP(result,&text);reimpl::use_original_vtable(result,vtable);
 Construct_Enum_Map_WQ(result->ByName);Construct_Enum_Map_WQ(result->ByValue);result->Flags=0;game_stl::Tidy(&text);}
 return result;
}
void Add_Enum_WQ(void* self,std::int32_t id,const char* name,std::size_t length,std::uint64_t capacity) {
 game_stl::String text;Construct_Literal_WQ(text,name,length,capacity);leaf::Register_Enum_Name_VU(self,id,&text);game_stl::Tidy(&text);
}
// 140057870: binary recording header, exact 0x2028-byte stack object.
struct Recording_Source_WQ { std::uint8_t Pad[0x20]; void* Data; std::uint32_t Bytes; };
struct Recording_Header_WQ {
 std::uint32_t Magic,Version;std::uint64_t HeaderBytes;std::uint32_t Reserved,DataBytes;
 std::uint32_t Guid[4];wchar_t GameName[1024],RecordingName[1024],ReservedName1[1024],ReservedName2[1024];
};
static_assert(offsetof(Recording_Source_WQ,Data)==0x20);
static_assert(offsetof(Recording_Source_WQ,Bytes)==0x28);
static_assert(offsetof(Recording_Header_WQ,Magic)==0);
static_assert(offsetof(Recording_Header_WQ,Version)==4);
static_assert(offsetof(Recording_Header_WQ,HeaderBytes)==8);
static_assert(offsetof(Recording_Header_WQ,Reserved)==0x10);
static_assert(offsetof(Recording_Header_WQ,DataBytes)==0x14);
static_assert(offsetof(Recording_Header_WQ,Guid)==0x18);
static_assert(offsetof(Recording_Header_WQ,GameName)==0x28);
static_assert(offsetof(Recording_Header_WQ,RecordingName)==0x828);
static_assert(offsetof(Recording_Header_WQ,ReservedName1)==0x1028);
static_assert(offsetof(Recording_Header_WQ,ReservedName2)==0x1828);
static_assert(sizeof(Recording_Header_WQ)==0x2028);
// Camera owner used by virtual 1403bac70 (slot 21).
struct Camera_Draw_WQ { std::uint8_t Pad[0x90];void* Camera;std::uint8_t Pad98[0x108];void* Grid;std::uint8_t Pad1a8[0x180];void* Model;void* Controller; };
struct Camera_Model_State_WQ { std::uint8_t Pad[0x210];std::uint16_t Enabled; };
static_assert(offsetof(Camera_Draw_WQ,Camera)==0x90);
static_assert(offsetof(Camera_Draw_WQ,Grid)==0x1a0);
static_assert(offsetof(Camera_Draw_WQ,Model)==0x328);
static_assert(offsetof(Camera_Draw_WQ,Controller)==0x330);
static_assert(offsetof(Camera_Model_State_WQ,Enabled)==0x210);
}
namespace leaf {
void* Create_Reachability_Enum_WQ() {return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Reachability);}
REIMPL_REPLACE(0x1405e70b0,leaf::Create_Reachability_Enum_WQ);
void* Create_Action_Relevance_Enum_WQ() {return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Action_Relevance);}
REIMPL_REPLACE(0x1405e94a0,leaf::Create_Action_Relevance_Enum_WQ);
std::uintptr_t Write_Recording_Header_WQ(void* source,void* stream,const void* name) {
 auto* self=static_cast<Recording_Source_WQ*>(source);Recording_Header_WQ header;
 std::memset(header.GameName,0,0x2000);
 header.Magic=0x484d4752;header.Version=1;header.HeaderBytes=0x2028;header.Reserved=0;header.DataBytes=self->Bytes;
 // Exact save/recording identity bytes from shipped .rdata 8026b8.
 constexpr std::uint8_t guid[16]={0x24,0xa0,0xac,0x61,0x70,0xf8,0x56,0x4a,0xab,0x23,0x94,0xc3,0xcd,0x04,0xa2,0x66};
 std::memcpy(header.Guid,guid,sizeof guid);
 auto* title=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_GAME_EXPANSION_FOC"));
 const wchar_t* input=title->c_str();auto* dest=header.GameName;do{*dest++=*input;}while(*input++);
 input=static_cast<const game_stl::WString*>(name)->c_str();dest=header.RecordingName;do{*dest++=*input;}while(*input++);
 header.ReservedName1[0]=0;header.ReservedName2[0]=0;
 // Signature from call sites 140057961/140057972: RCX stream, RDX bytes, R8D byte count; slot 6; final RAX forwarded under indirect rule 5.
 using Write=std::uintptr_t(*)(void*,const void*,std::uint32_t);
 (*static_cast<Write**>(stream))[6](stream,&header,0x2028);return (*static_cast<Write**>(stream))[6](stream,self->Data,self->Bytes);
}
REIMPL_REPLACE(0x140057870,leaf::Write_Recording_Header_WQ);
std::uintptr_t Draw_Tactical_Camera_WQ(void* object,float elapsed) {
 auto* self=static_cast<Camera_Draw_WQ*>(object);
 if(self->Grid)reimpl::original<void(*)(void*)>(0x1407dab30)(self->Grid);
 // Signature from call site 1403bac9c: RCX Model only; slot 15 returns pointer.
 using State=Camera_Model_State_WQ*(*)(void*);
 auto* state=(*static_cast<State**>(self->Model))[15](self->Model);if(state)state->Enabled=0x101;
 const auto* rgb=reimpl::original<const float*(*)(void*,std::int32_t)>(0x1402733e0)(self->Model,-1);
 Store_Packed_Rgb_Color_Components(rgb);
 if(!tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()))Apply_Tactical_Camera_RP(self->Controller,self->Camera);
 reimpl::original<void(*)(void*,std::uint8_t,std::uint8_t,std::uint8_t)>(0x140261870)(self->Camera,1,1,1);
 // Draw_Camera_Group_UP does not read XMM1.
 (void)elapsed;Draw_Camera_Group_UP(self);
 return Set_Cube_Texture_If_Compatible_MS(nullptr);
}
REIMPL_REPLACE(0x1403bac70,leaf::Draw_Tactical_Camera_WQ);
}

#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_jd/leaf_api_jd.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
namespace {
struct Request_Kind_WQ { std::uint8_t Pad[0x34];std::int32_t Kind; };
struct Request_Context_WQ {std::uint8_t Pad[0x28];Request_Kind_WQ* Descriptor;};
struct Request_Target_WQ {std::uint8_t Pad[0x10];Request_Context_WQ* Context;};
struct Target_Wrapper_WQ {std::uint8_t Pad[0x38];Request_Target_WQ* Target;};
static_assert(offsetof(Request_Kind_WQ,Kind)==0x34);
static_assert(offsetof(Request_Context_WQ,Descriptor)==0x28);
static_assert(offsetof(Request_Target_WQ,Context)==0x10);
static_assert(offsetof(Target_Wrapper_WQ,Target)==0x38);
// Original 14069ade0 retains/releases around every type-chain traversal.
void* Retained_Cast_WQ(luascript::LuaVar* value,std::uintptr_t type) {
 if(!value)return nullptr;value->AddRef();void* result=nullptr;
 for(auto* info=value->Get_Type_Info();info;info=info->Parent)if(engine::lua::Type_Matches(info,type)){result=value;break;}
 value->Release();return result;
}
struct Category_Node_WQ {void** Vtable;void* Owner;std::uint32_t Category;std::uint8_t Pad14[4];};
struct Category_Manager_WQ {std::uint8_t Pad[0x10];game_stl::List Categories;};
struct Category_Entry_WQ {game_stl::ListNode Links;std::uint32_t Id;};
struct Category_Diagnostics_WQ {void** Vtable;void* Owner;std::uint64_t Unknown10;game_stl::Vector<void*> Children;};
static_assert(offsetof(Category_Node_WQ,Owner)==8);
static_assert(offsetof(Category_Node_WQ,Category)==0x10);
static_assert(sizeof(Category_Node_WQ)==0x18);
static_assert(offsetof(Category_Manager_WQ,Categories)==0x10);
static_assert(offsetof(Category_Entry_WQ,Id)==0x10);
static_assert(offsetof(Category_Diagnostics_WQ,Owner)==8);
static_assert(offsetof(Category_Diagnostics_WQ,Children)==0x18);
void Append_Pointer_WQ(game_stl::Vector<void*>& vector,void* value) {
 if(vector.Last==vector.End)leaf::Insert_Qword_SV(&vector,vector.Last,&value);
 else {*vector.Last=value;++vector.Last;}
}
}
namespace leaf {
void* Evaluate_Type_List_WQ(void* self,void* script,void* arguments) {
 auto* params=static_cast<luascript::LuaTable*>(arguments);
 const auto count=params->Value.Last-params->Value.First;
 if(count!=3){Script_Error_VR(script,"Evaluate_Type_List: Invalid number of parameters.  Expected 3, got %d.",count);return nullptr;}
 void* player=Retained_Cast_WQ(params->Value.First[0],0x140a44260);
 if(!player){Script_Error_VR(script,"Evaluate_Type_List: Invalid parameter type for parameter 1. Expected Player Wrapper.");return nullptr;}
 auto* target=static_cast<Target_Wrapper_WQ*>(Retained_Cast_WQ(params->Value.First[1],0x140a44280));
 if(!target)return nullptr;
 if(!target->Target){Script_Error_VR(script,"Evaluate_Type_List: AI target location is defunct.");return nullptr;}
 void* list=Retained_Cast_WQ(params->Value.First[2],0x140a44448);
 if(!list){Script_Error_VR(script,"Evaluate_Type_List: Invalid parameter type for parameter 3. Expected weighted type list.");return nullptr;}
 if(!target->Target->Context->Descriptor->Kind)return Evaluate_Type_List_WN(self,script,player,target,list);
 return Evaluate_Lua_Bit_Results_WE(self,script,player,target,list);
}
REIMPL_REPLACE(0x14069ade0,leaf::Evaluate_Type_List_WQ);
// Callback has no direct callers. Void paths tail to void callees; movie/lobby result is ignored.
void Reset_Lobby_State_WQ() {
 net::Packet_Trace_Flag()=0;
 if(*reimpl::at<std::uint8_t>(0x140a62010)) {
 Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a118f8),1);
 *reimpl::at<std::int32_t>(0x140a118f8)=-1;*reimpl::at<std::uint8_t>(0x140a62010)=0;
 }
 const auto mode=*reimpl::at<std::int32_t>(0x140a118fc);
 if(mode==1){Initialize_Lan_Lobby_WE();return;}
 if(mode==4) {
 auto** lobby=reimpl::at<void*>(0x1409cf0b0);
 if(!*lobby){void* memory=game_stl::Game_New(0x10);*lobby=memory?reimpl::original<void*(*)(void*)>(0x140025b30)(memory):nullptr;
 foundation::Append_Singleton_Holder(reimpl::at<void>(0x1409cf0a8));}
 Open_Internet_Lobby_WN(*lobby);return;
 }
 Clear_Connections_QD(net::Primary_Connections());
}
REIMPL_REPLACE(0x1400cab70,leaf::Reset_Lobby_State_WQ);
void Populate_Goal_Category_Diagnostics_WQ(void* object) {
 auto* self=static_cast<Category_Diagnostics_WQ*>(object);
 if(self->Children.First==self->Children.Last) {
 auto* manager=*reinterpret_cast<Category_Manager_WQ**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Goal_Category));game_stl::Vector<std::uint32_t> categories{};
 for(auto* node=manager->Categories.Head->Next;node!=manager->Categories.Head;node=node->Next) {
 auto* id=&reinterpret_cast<Category_Entry_WQ*>(node)->Id;
 if(categories.Last==categories.End)Insert_Dword_SW(&categories,categories.Last,id);else *categories.Last++=*id;
 }
 const auto count=categories.Last-categories.First;
 for(std::uint32_t i=0;i<static_cast<std::uint64_t>(count);++i) {
 auto id=categories.First[i];auto* node=static_cast<Category_Node_WQ*>(game_stl::Game_New(0x18));
 if(node){node->Owner=self->Owner;reimpl::use_original_vtable(node,0x1408bf5d0);node->Category=id;}
 void* child=game_stl::Game_New(0x28);if(child)child=Construct_AIDiagnostics_Two_Extras(child,nullptr,node);
 Append_Pointer_WQ(self->Children,child);
 }
 if(categories.First)game_stl::Free_Storage(&categories);
 }
 for(std::uint32_t i=0;i<self->Children.size();++i) {
 void* child=self->Children.First[i];void* manager=engine::ai::Get_Diagnostics_Manager();
 Print_Diagnostic_Node_WB(manager,child);
 }
}
REIMPL_REPLACE(0x1406c8290,leaf::Populate_Goal_Category_Diagnostics_WQ);
}

#include <windows.h>
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/io/dynamic_vector.hpp"
namespace {
struct Binding_Node_WQ {game_stl::ListNode Links;std::int32_t Token;std::uint8_t Pad14[4];void* Value;};
struct Parameter_Bindings_WQ {std::uint8_t Pad[0x10];game_stl::List Bindings;std::uint8_t Pad20[0x28];double Value;std::int32_t Frame;};
static_assert(offsetof(Binding_Node_WQ,Token)==0x10);
static_assert(offsetof(Binding_Node_WQ,Value)==0x18);
static_assert(offsetof(Parameter_Bindings_WQ,Bindings)==0x10);
static_assert(offsetof(Parameter_Bindings_WQ,Value)==0x48);
static_assert(offsetof(Parameter_Bindings_WQ,Frame)==0x50);
void Print_Literal_WQ(const char* value,std::size_t length,std::uint64_t capacity) {
 game_stl::String text;Construct_Literal_WQ(text,value,length,capacity);
 auto* manager=engine::ai::Get_Diagnostics_Manager();leaf::Append_Console_Line_UT(manager,&text);game_stl::Tidy(&text);
}
// Internet player records: slot +a0, status bytes +c3/+c5, stride 1d8.
struct Lobby_Player_WQ {std::uint8_t Pad[0xa0];std::int32_t Slot;std::uint8_t PadA4[0x1f];std::uint8_t Locked;std::uint8_t PadC4;std::uint8_t Special;std::uint8_t Tail[0x112];};
static_assert(offsetof(Lobby_Player_WQ,Slot)==0xa0);
static_assert(offsetof(Lobby_Player_WQ,Locked)==0xc3);
static_assert(offsetof(Lobby_Player_WQ,Special)==0xc5);
static_assert(sizeof(Lobby_Player_WQ)==0x1d8);
// Object-type eligibility fields from 1400f0600.
struct Selectable_Type_WQ {std::uint8_t Pad[0x21];std::uint8_t Excluded;std::uint8_t Pad22[0x2a];std::uint8_t Land,Space;std::uint8_t Pad4e[0x29];std::uint8_t Always;};
static_assert(offsetof(Selectable_Type_WQ,Excluded)==0x21);
static_assert(offsetof(Selectable_Type_WQ,Land)==0x4c);
static_assert(offsetof(Selectable_Type_WQ,Space)==0x4d);
static_assert(offsetof(Selectable_Type_WQ,Always)==0x77);
using Heap_Get_WQ=HANDLE(WINAPI*)();using Heap_Free_WQ=BOOL(WINAPI*)(HANDLE,DWORD,LPVOID);
using Heap_Alloc_WQ=LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T);using Heap_Realloc_WQ=LPVOID(WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T);
void Clear_Dynamic_Pointers_WQ(DynamicVectorClass<void*>& vector) {
 if(vector.Vector){if(vector.IsAllocated){auto heap=(*reimpl::at<Heap_Get_WQ>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<Heap_Free_WQ>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector.Vector);}else game_stl::Game_Delete(vector.Vector,0);vector.VectorMax=0;vector.Vector=nullptr;vector.ActiveCount=0;}
}
void Resize_Dynamic_Pointers_WQ(DynamicVectorClass<void*>& vector,std::int32_t capacity) {
 if(!capacity){Clear_Dynamic_Pointers_WQ(vector);return;}
 const auto bytes=static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity))*8;
 if(!vector.Vector) {
  if(vector.IsAllocated){auto heap=(*reimpl::at<Heap_Get_WQ>(reimpl::Import::KERNEL32_GetProcessHeap))();vector.Vector=static_cast<void**>((*reimpl::at<Heap_Alloc_WQ>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes));}
  else vector.Vector=static_cast<void**>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(bytes));
  vector.VectorMax=capacity;vector.ActiveCount=0;
 } else {
  void** replacement;
  if(vector.IsAllocated){auto heap=(*reimpl::at<Heap_Get_WQ>(reimpl::Import::KERNEL32_GetProcessHeap))();replacement=static_cast<void**>((*reimpl::at<Heap_Realloc_WQ>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,vector.Vector,bytes));}
  else {replacement=static_cast<void**>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(bytes));const auto count=capacity<vector.VectorMax?capacity:vector.VectorMax;for(std::int32_t i=0;i<count;++i)replacement[i]=vector.Vector[i];game_stl::Game_Delete(vector.Vector,0);}
  vector.VectorMax=capacity;vector.Vector=replacement;if(vector.ActiveCount>capacity)vector.ActiveCount=capacity;
 }
}
}
namespace leaf {
void Print_Parameter_Bindings_WQ(void* self,void* object) {
 auto* bindings=static_cast<Parameter_Bindings_WQ*>(object);
 Print_Literal_WQ("--------------------",20,31);Print_Literal_WQ("Parameter bindings: ",20,31);
 if(!bindings->Bindings.Size)Print_Literal_WQ("No parameters",13,15);
 else for(auto* node=bindings->Bindings.Head->Next;node!=bindings->Bindings.Head;node=node->Next){auto* item=reinterpret_cast<Binding_Node_WQ*>(node);if(item->Value)Print_Lua_Value_A_VP(self,item->Token,item->Value);}
 char* buffer=reimpl::at<char>(0x140b3a990);
 const auto frames=static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>())-static_cast<std::uint32_t>(bindings->Frame);
 Format_Narrow_Unbounded_Flagged_IY(buffer,"%f",static_cast<double>(static_cast<float>(static_cast<std::int32_t>(frames))/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())));
 auto print_number=[&](const char* prefix,std::size_t length) {
  game_stl::String text;Construct_Literal_WQ(text,prefix,length,15);const auto size=std::strlen(buffer);
  if(size<=15-length){std::memmove(text.Buffer+length,buffer,size);text.Size+=size;text.Buffer[text.Size]=0;}
  else leaf::Grow_String_Append_SW(&text,size,0,buffer,size);
  game_stl::String moved=text;game_stl::Construct_Empty(&text);
  Append_Console_Line_UT(engine::ai::Get_Diagnostics_Manager(),&moved);game_stl::Tidy(&moved);game_stl::Tidy(&text);
 };
 print_number("Age: ",5);Format_Narrow_Unbounded_Flagged_IY(buffer,"%f",bindings->Value);print_number("Value: ",7);
 Print_Literal_WQ("--------------------",20,31);
}
REIMPL_REPLACE(0x1406d6900,leaf::Print_Parameter_Bindings_WQ);
void Reassign_Lobby_Player_Slots_WQ() {
 if(!*reimpl::at<std::uint8_t>(0x140a61f29))return;
 const auto limit=*engine::net::Broadcaster_Field<std::int32_t>(0xc0);game_stl::WString name;
 Copy_Construct_WString(&name,engine::net::Broadcaster_Field<void>(0x38));
 auto* players=static_cast<DynamicVectorClass<Lobby_Player_WQ>*>(Get_Players_In_Game_VT(engine::net::Broadcaster_Field<void>(0x0),&name));
 auto& known=*engine::net::Broadcaster_Field<DynamicVectorClass<Lobby_Player_WQ>>(0xe0);
 // The copied wide name is an original non-owning temporary here; the original has no tidy call.
 std::int32_t remaining=9;
 while(limit<static_cast<std::int32_t>(static_cast<std::uint32_t>(players->ActiveCount)+static_cast<std::uint32_t>(known.ActiveCount))&&known.ActiveCount) {
 const auto id=known.Vector[known.ActiveCount-1].Slot;if(id!=-1)Remove_Global_Configuration_UA(id);if(--remaining<1)break;
 }
 if(limit<players->ActiveCount){remaining=9;while(!known.ActiveCount){auto& last=players->Vector[players->ActiveCount-1];if(last.Slot!=-1){if(!last.Special)Select_Known_Broadcast_Player_VY(last.Slot);break;}if(--remaining<1)break;}}
 for(std::int32_t i=0;i<players->ActiveCount;++i){auto* player=&players->Vector[i];if(limit<=player->Slot&&!player->Special&&!player->Locked){auto slot=Find_Unused_Player_Slot_UV(players,&known);if(slot!=-1){player->Slot=slot;Broadcast_Record_Removal_UA(engine::net::Broadcaster_Field<void>(0x0),player);}}}
 for(std::int32_t i=0;i<known.ActiveCount;++i){auto* player=&known.Vector[i];if(limit<=player->Slot){auto slot=Find_Unused_Player_Slot_UV(players,&known);if(slot==-1)Remove_Global_Configuration_UA(player->Slot);else player->Slot=slot;}}
}
REIMPL_REPLACE(0x1400baa60,leaf::Reassign_Lobby_Player_Slots_WQ);
void Refresh_Selectable_Types_WQ() {
 auto& result=*reimpl::at<DynamicVectorClass<void*>>(0x140a11d90);Clear_Dynamic_Pointers_WQ(result);
 auto* manager=foundation::Type_Directory_Field<void,0x0>();
 const auto count=foundation::Type_Directory_Count(manager);
 for(std::int32_t i=0;i<count;++i) {
 auto* type=foundation::Type_Directory_Element_As<Selectable_Type_WQ>(manager,i);
 if(Get_Type_Cost_VS(type,0)<=0||!List_Contains_Pointer(type,*reimpl::at<void*>(0x140a62220)))continue;
 const auto mode=*reimpl::at<std::uint8_t>(0x140a62211);
 const bool enabled=mode==1?type->Space==1:mode==0&&type->Land==1;
 if((type->Always||enabled)&&!type->Excluded){if(result.ActiveCount>=result.VectorMax){const auto capacity=result.VectorMax;Resize_Dynamic_Pointers_WQ(result,static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(capacity/10<10?10:capacity/10)));}result.Vector[result.ActiveCount++]=type;}
 }
}
REIMPL_REPLACE(0x1400f0600,leaf::Refresh_Selectable_Types_WQ);
}

#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
namespace {
struct Mode_Stack_WQ {std::uint8_t Pad[0x1c];std::uint32_t Kind;std::uint8_t Pad20[0x18];void* Current;DynamicVectorClass<void*> Modes;std::uint8_t Pad58[0x18d];std::uint8_t Transition;};
static_assert(offsetof(Mode_Stack_WQ,Kind)==0x1c);
static_assert(offsetof(Mode_Stack_WQ,Current)==0x38);
static_assert(offsetof(Mode_Stack_WQ,Modes)==0x40);
static_assert(offsetof(Mode_Stack_WQ,Transition)==0x1e5);
struct Goal_Directory_WQ {std::uint8_t Pad[0x10];game_stl::List Goals;};
struct Goal_Node_WQ {game_stl::ListNode Links;std::uint8_t Pad[0x20];void* Goal;};
struct Archive_Find_Data_WQ {std::uint8_t Metadata[0x2c];char Filename[276];};
static_assert(offsetof(Goal_Directory_WQ,Goals)==0x10);
static_assert(offsetof(Goal_Node_WQ,Goal)==0x30);
static_assert(offsetof(Archive_Find_Data_WQ,Filename)==0x2c);
static_assert(sizeof(Archive_Find_Data_WQ)==0x140);
void Invoke_Mode_Slot_WQ(void* object,std::size_t slot) {using Fn=void(*)(void*);(*static_cast<Fn**>(object))[slot](object);}
}
namespace leaf {
void Pop_Active_Mode_WQ(void* object,std::uint8_t record) {
 auto* self=static_cast<Mode_Stack_WQ*>(object);if(!self->Current)return;
 engine::graphics::frames::End_Generation("mode_pop");
 audio::Reset_Speech_Conversation();
 audio::Cancel_SFX_Conversation(audio::SFX_Conversation_Field<void,0x10>());
 Clear_Active_Sfx_UA(audio::Primary_Sound_Manager_Field<void,0x0>());Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),1);Weather_Fade_Out_Active_Loop_BZ(static_cast<void*>(&audio::Weather_Audio()));
 void* dispatcher=engine::signals::Get_Dispatcher();
 Dispatch_Optional_Signal_UB(dispatcher,self,0x24,reinterpret_cast<std::uintptr_t>(self->Current));
 // Signature from call sites 14028f40d/417/4aa/4b4: RCX current mode only; slots 5,2,11,6; results ignored.
 Invoke_Mode_Slot_WQ(self->Current,5);Invoke_Mode_Slot_WQ(self->Current,2);
 if(self->Modes.Vector){const auto count=self->Modes.ActiveCount;for(std::int32_t i=0;i<count;++i)if(self->Modes.Vector[i]==self->Current){Move_Qword_Range_JK(&self->Modes,i,i+1,static_cast<std::uint32_t>(count-i-1));--self->Modes.ActiveCount;break;}}
 if(self->Current){using Delete=void*(*)(void*,std::uint32_t);(*static_cast<Delete**>(self->Current))[0](self->Current,1);}
 self->Current=nullptr;self->Transition=0;Reset_Interface_Resources_WL(engine::ui::Command_Bar_At<void,0x140b27f60>());
 if(self->Modes.ActiveCount){self->Current=self->Modes.Vector[0];Invoke_Mode_Slot_WQ(self->Current,11);Invoke_Mode_Slot_WQ(self->Current,6);
 // Signature from call site 14028f4be: RCX mode; EAX mode kind result, slot 28.
 using Kind=std::uint32_t(*)(void*);self->Kind=(*static_cast<Kind**>(self->Current))[28](self->Current);Select_Mode_Value_NA(engine::simulation::Synchronizer_Field<void,0x0>());return;}
 Clear_Named_Allocations_NJ();Clear_Global_Lua_Name_Table_SB();*engine::simulation::Synchronizer_Field<std::uint8_t,0x34>()=1;
 if(record)Write_Demo_Recording_TO(events::Scheduled_Field<void,0x0>(),*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>(),nullptr);
}
REIMPL_REPLACE(0x14028f320,leaf::Pop_Active_Mode_WQ);
std::uint8_t Load_Goal_Directory_WQ(void* object,std::uint8_t update) {
 auto* self=static_cast<Goal_Directory_WQ*>(object);std::uint8_t success=1;
 game_stl::String directory;Construct_Literal_WQ(directory,".\\Data\\XML\\AI\\Goals\\",20,31);
 game_stl::String pattern;Construct_Literal_WQ(pattern,".\\Data\\XML\\AI\\Goals\\*.XML",25,31);
 Archive_Find_Data_WQ data;void* manager=The_Archive_Manager();void* state=Find_First_Archive_File_UL(manager,pattern.c_str(),&data);
 if(state==reinterpret_cast<void*>(~std::uintptr_t{0}))success=0;
 else {
 do {
 const char* filename=data.Filename;
 if(std::strcmp(filename,".")&&std::strcmp(filename,"..")) {
 game_stl::String name;game_stl::Construct_Empty(&name);leaf::Assign_String_TA(&name,filename,std::strlen(filename));
 game_stl::String left;Construct_Literal_WQ(left,directory.c_str(),20,31);game_stl::String full;
 Concatenate_Moved_Strings_SV(&full,1,&left,&name);game_stl::Tidy(&left);game_stl::Tidy(&name);
 void* registry=nullptr;bool load=true;
 if(update){registry=engine::ai::Get_Data_Manager();load=!Registry_File_Date_Matches_KZ(registry,&full);}
 if(load){if(!Load_Goal_Database_WN(self,&full,update))success=0;else Cache_File_Timestamp_QQ(engine::ai::Get_Data_Manager(),&full);}
 game_stl::Tidy(&full);
 }
 }while(Find_Next_Archive_Or_Disk_File_UO(The_Archive_Manager(),state,&data));
 engine_io::Close_Search(The_Archive_Manager(),state);
 for(auto* node=self->Goals.Head->Next;node!=self->Goals.Head;node=node->Next)Link_Named_Dependencies_UN(reinterpret_cast<Goal_Node_WQ*>(node)->Goal);
 }
 game_stl::Tidy(&pattern);game_stl::Tidy(&directory);return success;
}
REIMPL_REPLACE(0x1405e6c10,leaf::Load_Goal_Directory_WQ);
}

#include <cmath>
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_b/go_b.hpp"
namespace {
struct Grid_Placement_WQ {std::uint8_t Pad[0x32];std::uint8_t Directed;std::uint8_t Pad33;std::uint8_t Applied;std::uint8_t Pad35[0xbb];float From[3];float Offset[3];std::uint8_t Pad108[8];float Angle;std::uint8_t Pad114[0xc];float To[3];};
static_assert(offsetof(Grid_Placement_WQ,Directed)==0x32);
static_assert(offsetof(Grid_Placement_WQ,Applied)==0x34);
static_assert(offsetof(Grid_Placement_WQ,From)==0xf0);
static_assert(offsetof(Grid_Placement_WQ,Offset)==0xfc);
static_assert(offsetof(Grid_Placement_WQ,Angle)==0x110);
static_assert(offsetof(Grid_Placement_WQ,To)==0x120);
struct Formation_Key_WQ {std::int32_t Id;std::uint32_t Pad04;std::uint64_t Type,Value;std::int32_t Detail;std::uint8_t Tail[0x2c];};
static_assert(offsetof(Formation_Key_WQ,Id)==0);static_assert(offsetof(Formation_Key_WQ,Type)==8);static_assert(offsetof(Formation_Key_WQ,Value)==0x10);static_assert(offsetof(Formation_Key_WQ,Detail)==0x18);static_assert(sizeof(Formation_Key_WQ)==0x48);
struct Formation_Pack_WQ {std::uint8_t Pad[0x14];float Velocity[3];std::uint8_t Pad20[0x18];float Angles[3];};
struct Formation_Type_WQ {std::uint8_t Pad[0x384];float Acceleration;std::uint8_t Pad388[0x628];float AngleLimit;std::uint8_t Pad9b4[0x42c];std::uint32_t Modifier;std::uint8_t PadDe4[0x18];float Altitude;};
struct Formation_Modifiers_WQ {std::uint8_t Pad[0x138];void* Modifiers;};
struct Formation_Object_WQ {void** Vtable;std::uint8_t Pad08[0x70];float Position[3];std::uint8_t Pad84[0x10];float Heading[2];std::uint8_t Pad9c[0xc];Formation_Pack_WQ* Pack;std::uint8_t PadB0[0x40];Formation_Modifiers_WQ* ModifierData;std::uint8_t PadF8[0x18];void* Nodes;std::uint8_t Pad118[0x180];Formation_Type_WQ* Type;std::uint8_t Pad2a0[0x10];Formation_Object_WQ* Parent;std::uint8_t Pad2b8[0x90];std::int8_t Team;};
struct Formation_Behavior_WQ {std::uint8_t Pad[0x28];Formation_Object_WQ* Object;};
struct Formation_Bounds_WQ {std::uint8_t Pad[0xc];float Dimensions[3];};
static_assert(offsetof(Formation_Pack_WQ,Velocity)==0x14);
static_assert(offsetof(Formation_Pack_WQ,Angles)==0x38);
static_assert(offsetof(Formation_Type_WQ,Acceleration)==0x384);
static_assert(offsetof(Formation_Type_WQ,AngleLimit)==0x9b0);
static_assert(offsetof(Formation_Type_WQ,Modifier)==0xde0);
static_assert(offsetof(Formation_Type_WQ,Altitude)==0xdfc);
static_assert(offsetof(Formation_Modifiers_WQ,Modifiers)==0x138);
static_assert(offsetof(Formation_Object_WQ,Position)==0x78);
static_assert(offsetof(Formation_Object_WQ,Heading)==0x94);
static_assert(offsetof(Formation_Object_WQ,Pack)==0xa8);
static_assert(offsetof(Formation_Object_WQ,ModifierData)==0xf0);
static_assert(offsetof(Formation_Object_WQ,Nodes)==0x110);
static_assert(offsetof(Formation_Object_WQ,Type)==0x298);
static_assert(offsetof(Formation_Object_WQ,Parent)==0x2b0);
static_assert(offsetof(Formation_Object_WQ,Team)==0x348);
static_assert(offsetof(Formation_Behavior_WQ,Object)==0x28);
static_assert(offsetof(Formation_Bounds_WQ,Dimensions)==0xc);
}
namespace leaf {
std::uint8_t Place_Objects_On_Grid_WQ(void* object,void* input,std::uint8_t terrain,std::uint8_t apply,std::uint8_t single,std::uint8_t defer,std::uint8_t effects) {
 auto* self=static_cast<Grid_Placement_WQ*>(object);auto* objects=static_cast<game_stl::Vector<void*>*>(input);
 const auto initial=static_cast<std::uint32_t>(objects->Last-objects->First);if(!initial)return 0;
 float x=0,y=0,z=0;if(!self->Directed){x=self->To[0]-self->From[0];y=self->To[1]-self->From[1];z=self->To[2]-self->From[2];}
 x=x+self->Offset[0];y=y+self->Offset[1];z=z+self->Offset[2];
 float matrix[12]={1,0,0,((y*0.0f+x)+z*0.0f)+0.0f,0,1,0,((x*0.0f+y)+z*0.0f)+0.0f,0,0,1,((y*0.0f+x*0.0f)+z)+0.0f};
 float angle;if(!self->Directed)angle=self->Angle+0.0f;else{float direction[3];Direction_To_Euler_BV(direction,self->From,self->To);angle=direction[2];}
 const float factor=((0x1.921fb6p+1f)* (2.0f))/ (360.0f);
 Rotate_Matrix_Z_BP(matrix,factor*(angle+(0x1.0ep+7f)));Clear_Setup_Attachments_PN(self);
 std::uint8_t success=1;std::int32_t gridX=0,gridY=0,extent=0,index=0;bool forward=true;
 if(initial*initial)for(;;) {
 const auto count=static_cast<std::int32_t>(objects->Last-objects->First);void* item=objects->First[index<count?index:0];float output[4];
 const auto applied=static_cast<std::uint8_t>(index<count&&apply&&self->Applied);
 if(Place_Grid_Object_WG(self,item,gridX,gridY,matrix,angle,terrain,applied,output,index,defer)) {
 gameobject::Set_Light_Effect_State(static_cast<GameObjectClass*>(item),0);if(!single)++index;
 }else {
 if(single&&!apply&&effects){gameobject::Set_Light_Effect_State(static_cast<GameObjectClass*>(item),1);float color[4];Copy_Float4(color,engine::config::Game_Constants_Field<float,0x114c>());std::int32_t values[3];std::memcpy(values,color,12);gameobject::Set_Light_Effect_Chunk1(static_cast<GameObjectClass*>(item),values);gameobject::Set_Light_Effect_Float_24(static_cast<GameObjectClass*>(item),(0x1.bc16d6p+59f));Ensure_Holder_And_Set_Ratio_Entry(item);}
 success=0;
 }
 if(single)++index;const auto updated=static_cast<std::int32_t>(objects->Last-objects->First);
 if(index>=updated&&(single||gridX==gridY))break;
 if(gridY+1==extent&&!forward){gridX=0;forward=true;gridY=extent;}
 else if(gridX==gridY){gridX=++extent;forward=false;gridY=0;}
 else if(forward)++gridX;else ++gridY;
 if(gridX==updated)break;
 }
 self->Applied=success;return success;
}
REIMPL_REPLACE(0x1403bded0,leaf::Place_Objects_On_Grid_WQ);
void Advance_Formation_Movement_WQ(void* object) {
 auto* self=static_cast<Formation_Behavior_WQ*>(object);auto* unit=self->Object;
 if(unit->ModifierData){auto* type=static_cast<Formation_Type_WQ*>(GameObject_Get_Effective_Type_OV(unit));const auto value=type->Modifier;
 // Original local occupies rsp+0x40..0x88; key constructor writes 0x1c bytes.
 Formation_Key_WQ key;Key_Init_From_Source(&key,self->Object,~std::uint64_t{0},0);
 Set_Keyed_Modifier_UA(unit->ModifierData->Modifiers,&value,&engine::modifiers::Formation_Category_Key,&key,engine::modifiers::Empty_Label,(-0x1p+0f));Clear_Object_Key_Record(&key);unit=self->Object;}
 auto* pack=unit->Pack;float angular=Scaled_Field_38C_By_Mode(unit->Type);float linear=self->Object->Type->Acceleration;float yaw=::leaf::Scaled_Field_3A0_By_Mode(self->Object->Type);
 unit=self->Object;bool straight=true;
 if(unit->Parent&&unit->Parent->Team!=-1) {
 void* leader=Get_First_Node_Link(unit->Parent->Nodes);
 // Signature from call site 1405cbfe3: RCX parent, EDX 0x16; R8 vtable scratch; slot 2 returns pointer.
 using Query=void*(*)(void*,std::uint32_t);void* team=(*reinterpret_cast<Query**>(self->Object->Parent))[2](self->Object->Parent,0x16);
 const float speed=Object_Type_Mode_Scale_OQ(self->Object->Type,self->Object);
 float angle=std::fabs(gameobject::Team_Formation_Residual(team));
 auto* type=static_cast<Formation_Type_WQ*>(GameObject_Get_Effective_Type_OV(self->Object->Parent));
 if(!(angle>type->AngleLimit)) {
 auto* bounds=static_cast<Formation_Bounds_WQ*>(Object_Bounds_Or_Zero_CR(team));float length=foundation::Square_Root((bounds->Dimensions[0]*bounds->Dimensions[0]+bounds->Dimensions[1]*bounds->Dimensions[1])+bounds->Dimensions[2]*bounds->Dimensions[2]);
 const float radius=Path_Bounding_Radius_KY(team)* (0x1.547ae2p+0f);straight=!(length>radius);
 }else straight=false;
 if(!straight){if(self->Object==leader){const float distance=speed* (2.0f);float pair[2];auto* direction=Degrees_To_Cos_Sin_LB_Entry(pack->Angles,pair);float point[3]={distance*direction[0]+self->Object->Position[0],distance*direction[1]+self->Object->Position[1],distance*0.0f+self->Object->Position[2]};if(!Avoid_Collision_WD(self,point,angular,linear,yaw))Advance_Movement_Toward_Point_UB(self,point,speed,&angular,&linear,&yaw);}else Advance_Team_Movement_WJ(self,speed,self->Object->Type->Altitude);}
 }
 if(straight){float delta=::Wrap_Degrees_180(pack->Angles[2]-self->Object->Heading[1]);Advance_Pitch_Yaw_LA(self,delta,&angular);delta=::Wrap_Degrees_180(pack->Angles[1]-self->Object->Heading[0]);Advance_Angle_Residual_JN(self,delta,&yaw);Advance_Velocity_LA(self,0,&linear);}
 unit=self->Object;float position[3]={pack->Velocity[0]+unit->Position[0],pack->Velocity[1]+unit->Position[1],pack->Velocity[2]+unit->Position[2]};Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(unit),position,0);
}
REIMPL_REPLACE(0x1405cbea0,leaf::Advance_Formation_Movement_WQ);
}

#include "game/io/file_class.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
namespace {
struct Database_Cursor_WQ {void* Current;void* Root;game_stl::String Filename;void* Buffer;std::uint8_t Rest[0x20];};
static_assert(offsetof(Database_Cursor_WQ,Current)==0);
static_assert(offsetof(Database_Cursor_WQ,Root)==8);
static_assert(offsetof(Database_Cursor_WQ,Filename)==0x10);
static_assert(offsetof(Database_Cursor_WQ,Buffer)==0x30);
static_assert(sizeof(Database_Cursor_WQ)==0x58);
struct Database_Tree_Node_WQ {Database_Tree_Node_WQ* Left;Database_Tree_Node_WQ* Parent;Database_Tree_Node_WQ* Right;std::uint8_t Color,Nil;std::uint8_t Pad1a[6];std::uint32_t Key;std::uint8_t Pad24[4];void* Value;};
struct Database_Tree_WQ {Database_Tree_Node_WQ* Head;std::uint64_t Size;};
struct Database_Owner_WQ {std::uint8_t Loaded;std::uint8_t Pad[7];game_stl::String Filename;std::uint64_t Timestamp;Database_Tree_WQ Objects;};
struct Tree_Location_WQ {Database_Tree_Node_WQ* Parent;std::uint32_t Left;std::uint8_t Pad[4];};
static_assert(offsetof(Database_Tree_Node_WQ,Left)==0);
static_assert(offsetof(Database_Tree_Node_WQ,Parent)==8);
static_assert(offsetof(Database_Tree_Node_WQ,Right)==0x10);
static_assert(offsetof(Database_Tree_Node_WQ,Color)==0x18);
static_assert(offsetof(Database_Tree_Node_WQ,Nil)==0x19);
static_assert(offsetof(Database_Tree_Node_WQ,Key)==0x20);
static_assert(offsetof(Database_Tree_Node_WQ,Value)==0x28);
static_assert(sizeof(Database_Tree_Node_WQ)==0x30);
static_assert(offsetof(Database_Owner_WQ,Loaded)==0);
static_assert(offsetof(Database_Owner_WQ,Filename)==8);
static_assert(offsetof(Database_Owner_WQ,Timestamp)==0x28);
static_assert(offsetof(Database_Owner_WQ,Objects)==0x30);
static_assert(offsetof(Tree_Location_WQ,Parent)==0);
static_assert(offsetof(Tree_Location_WQ,Left)==8);
void Assign_Text_WQ(game_stl::String* output,const char* input,std::uint64_t length) {leaf::Assign_String_TA(output,input,length);}
void Assign_Text_WQ(game_stl::String* output,const game_stl::String* input) {if(output!=input)Assign_Text_WQ(output,input->c_str(),input->Size);}
Database_Cursor_WQ* New_Cursor_WQ() {auto* result=static_cast<Database_Cursor_WQ*>(game_stl::Game_New(0x58));if(result){result->Current=nullptr;result->Root=nullptr;result->Filename.Pointer=nullptr;result->Filename.Size=0;result->Filename.Capacity=15;result->Buffer=nullptr;}return result;}
void Delete_Cursor_WQ(Database_Cursor_WQ* cursor) {if(!cursor)return;if(cursor->Root)leaf::Delete_XML_Node_VN(cursor->Root,1);if(cursor->Buffer)game_stl::Game_Delete(cursor->Buffer,0);game_stl::Tidy(&cursor->Filename);game_stl::Game_Delete(cursor,0x58);}
std::int32_t Open_Cursor_Path_WQ(Database_Cursor_WQ* cursor,const char* path) {game_stl::String text;game_stl::Construct_Empty(&text);Assign_Text_WQ(&text,path,std::strlen(path));const auto status=leaf::Parse_Xml_File_WI(cursor,&text,1);game_stl::Tidy(&text);return static_cast<std::int32_t>(status);}
Database_Tree_Node_WQ* Find_Or_Insert_Database_WQ(Database_Tree_WQ& tree,std::uint32_t key,void* value) {
 auto* parent=tree.Head->Parent;auto* lower=tree.Head;Tree_Location_WQ location{parent,0,{}};
 while(!parent->Nil){location.Parent=parent;location.Left=key<=parent->Key;if(location.Left){lower=parent;parent=parent->Left;}else parent=parent->Right;}
 if(lower->Nil||key<lower->Key){if(tree.Size==0x555555555555555)leaf::Throw_Vector_Too_Long_RZ();auto* node=static_cast<Database_Tree_Node_WQ*>(game_stl::Game_New(0x30));node->Key=key;node->Value=value;node->Left=tree.Head;node->Parent=tree.Head;node->Right=tree.Head;node->Color=0;node->Nil=0;return static_cast<Database_Tree_Node_WQ*>(leaf::Insert_Tree_Node_QI(&tree,&location,node));}
 return lower;
}
struct Trade_Route_Segment_WQ {std::uint32_t Scalars[10];game_stl::String Name;std::uint32_t Mode;std::uint8_t Pad4c[4];game_stl::String Text50,Text70;};
struct Trade_Route_Line_WQ {Trade_Route_Segment_WQ Segments[6];game_stl::String Name;std::uint8_t Flag380,Flag381;std::uint8_t Pad382[6];game_stl::String Text388;std::uint32_t Kind;std::uint8_t Pad3ac[4];std::uint64_t Value3b0,Value3b8;std::uint32_t Value3c0;std::uint8_t Flag3c4;std::uint8_t Tail[3];};
static_assert(offsetof(Trade_Route_Segment_WQ,Scalars)==0);
static_assert(offsetof(Trade_Route_Segment_WQ,Name)==0x28);
static_assert(offsetof(Trade_Route_Segment_WQ,Mode)==0x48);
static_assert(offsetof(Trade_Route_Segment_WQ,Text50)==0x50);
static_assert(offsetof(Trade_Route_Segment_WQ,Text70)==0x70);
static_assert(sizeof(Trade_Route_Segment_WQ)==0x90);
static_assert(offsetof(Trade_Route_Line_WQ,Segments)==0);
static_assert(offsetof(Trade_Route_Line_WQ,Name)==0x360);
static_assert(offsetof(Trade_Route_Line_WQ,Flag380)==0x380);
static_assert(offsetof(Trade_Route_Line_WQ,Flag381)==0x381);
static_assert(offsetof(Trade_Route_Line_WQ,Text388)==0x388);
static_assert(offsetof(Trade_Route_Line_WQ,Kind)==0x3a8);
static_assert(offsetof(Trade_Route_Line_WQ,Value3b0)==0x3b0);
static_assert(offsetof(Trade_Route_Line_WQ,Value3b8)==0x3b8);
static_assert(offsetof(Trade_Route_Line_WQ,Value3c0)==0x3c0);
static_assert(offsetof(Trade_Route_Line_WQ,Flag3c4)==0x3c4);
static_assert(sizeof(Trade_Route_Line_WQ)==0x3c8);
void Copy_Trade_Route_Line_WQ(Trade_Route_Line_WQ* output,const Trade_Route_Line_WQ* input) {
 for(unsigned i=0;i<6;++i){auto& dst=output->Segments[i];const auto& src=input->Segments[i];std::memcpy(dst.Scalars,src.Scalars,0x28);Assign_Text_WQ(&dst.Name,&src.Name);dst.Mode=src.Mode;Assign_Text_WQ(&dst.Text70,&src.Text70);Assign_Text_WQ(&dst.Text50,&src.Text50);}
 Assign_Text_WQ(&output->Name,&input->Name);output->Flag380=input->Flag380;output->Flag381=input->Flag381;Assign_Text_WQ(&output->Text388,&input->Text388);output->Kind=input->Kind;output->Value3b0=input->Value3b0;output->Value3b8=input->Value3b8;output->Value3c0=input->Value3c0;output->Flag3c4=input->Flag3c4;
}
}
namespace leaf {
std::uint8_t Load_Decal_Database_WQ(void* self,const void* name){return engine::graphics::Load_Decal_FX_Database(*static_cast<engine::graphics::Decal_FX_Manager*>(self),*static_cast<const game_stl::String*>(name));}
REIMPL_REPLACE(0x140470ef0,leaf::Load_Decal_Database_WQ);
std::uint8_t Load_Trade_Route_Database_WQ(void* object,const void* filename,std::uint8_t update) {
 return engine::graphics::Load_Trade_Line_Database(*static_cast<engine::graphics::Trade_Line_Manager*>(object),*static_cast<const game_stl::String*>(filename),update!=0);
}
REIMPL_REPLACE(0x140467740,leaf::Load_Trade_Route_Database_WQ);
}

#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_f/masked_logging.hpp"
#include <algorithm>
#include <vector>

namespace leaf {
void* Find_Best_Local_Threat_Center_WQ(void* self, void* script, void* arguments) {
    namespace ls = luascript;
    auto* args = static_cast<ls::LuaTable*>(arguments);
    const auto count = args ? ls::Param_Count(args) : 0;
    if (count != 2) {
        Script_Error_VR(script, "Find_Best_Local_Threat_Center -- invalid number of parameters. Expected 2, got %d.", static_cast<int>(count));
        return nullptr;
    }
    auto* input = ls::Param(args, 0);
    if (!input || !ls::Is_Kind_Of(input, ls::type_info::kLuaTable)) {
        Script_Error_VR(script, "Find_Best_Local_Threat_Center -- invalid type for parameter 1. Expected table.");
        return nullptr;
    }
    auto* radius = ls::Param(args, 1);
    if (!radius || !ls::Is_Kind_Of(radius, ls::type_info::kLuaNumber)) {
        Script_Error_VR(script, "Find_Best_Local_Threat_Center -- invalid type for parameter 2. Expected number.");
        return nullptr;
    }
    const double range = static_cast<ls::LuaNumber*>(radius)->Value;
    auto* table = static_cast<ls::LuaTable*>(input);
    auto* context = static_cast<ls::LuaScriptClass*>(script);
    // The argument table owns its wrappers. Keep scratch storage private to each call.
    std::vector<GameObjectClass*> objects;
    objects.reserve(ls::Param_Count(table));
    for (std::uint64_t i = 0; i < ls::Param_Count(table); ++i) {
        auto* wrapper = ls::Param(table, i);
        if (!wrapper || !ls::Is_Kind_Of(wrapper, ls::type_info::kGameObjectWrapper)) {
            ls::Script_Message(context, "Find_Best_Local_Threat_Center -- invalid type for entry at index %d in object table.", static_cast<int>(i));
            continue;
        }
        if (auto* object = engine::lua::Wrapped_Object_Value<GameObjectClass*>(wrapper)) {
            objects.push_back(object);
            leaf_f::Log_Masked_Formatted(8, "Threat object %d\n", object->Unknown50);
        }
    }
    if (objects.empty()) {
        ls::Script_Message(context, "Find_Best_Local_Threat_Center -- no valid objects.");
        return nullptr;
    }
    // Object ID order determines both centroid rounding and the score sum.
    std::stable_sort(objects.begin(), objects.end(), [](const auto* a, const auto* b) {
        return a->Unknown50 < b->Unknown50;
    });
    auto* end = objects.data() + objects.size();
    game_stl::Vector<GameObjectClass*> view{objects.data(), end, end};
    Threat_Center storage[Max_Threat_Centers];
    game_stl::Vector<Threat_Center> centers{storage, storage, storage + Max_Threat_Centers};
    Find_Threat_Clusters_TI(self, &centers, &view);
    const double squared = range * range;
    float best = 0;
    Threat_Center selected{};
    for (auto* center = centers.First; center != centers.Last; ++center) {
        float score = 0;
        for (auto* object : objects) {
            const float dy = object->PositionY - center->Y, dx = object->PositionX - center->X;
            if (squared >= static_cast<double>(dy * dy + dx * dx)) {
                if (auto* type = Query_Slot2_Then_Forward(object))
                    score += Get_Type_Scaled_Value_MC(type);
            }
        }
        if (score >= best) {
            best = score;
            selected = *center;
        }
    }
    leaf_f::Log_Masked_Formatted(8, "Find_Best_Local_Threat_Center: %zu objects, range %f, score %f\n", objects.size(), range, best);
    if (!(best > 0)) return nullptr;
    float position[3]{selected.X, selected.Y, 0};
    auto* result = ls::Alloc_Lua_Table();
    ls::Push(result, static_cast<ls::LuaVar*>(Create_Record820_From_Triple_Entry(position)));
    ls::Push(result, ls::New_Number(best));
    return result;
}
REIMPL_REPLACE(0x1406a95e0,leaf::Find_Best_Local_Threat_Center_WQ);
}

#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
namespace {
struct Grid_Point_WQ {std::uint32_t X,Y;};
struct World_Point_WQ {float X,Y,Z;};
struct Path_Node_WQ {void* Unknown;std::uint32_t Region;std::uint32_t Pad;Path_Node_WQ* Next;};
struct Path_Rectangle_WQ {std::uint32_t X,Y,Width,Height;std::uint8_t Pad[12];};
struct Path_Regions_WQ {std::uint8_t Pad[0x10];Path_Rectangle_WQ* Rectangles;};
struct Path_Owner_WQ {std::uint8_t Pad[0x108];float StartX,StartY;std::uint32_t Pad110;float EndX,EndY;std::uint8_t Pad11c[0x10];std::int32_t Layer;std::uint8_t Pad130[0x20];Grid_Point_WQ Start,End;};
static_assert(sizeof(Grid_Point_WQ)==8);static_assert(sizeof(World_Point_WQ)==12);
static_assert(offsetof(Path_Node_WQ,Region)==8);static_assert(offsetof(Path_Node_WQ,Next)==0x10);
static_assert(sizeof(Path_Rectangle_WQ)==0x1c);static_assert(offsetof(Path_Rectangle_WQ,X)==0);static_assert(offsetof(Path_Rectangle_WQ,Y)==4);static_assert(offsetof(Path_Rectangle_WQ,Width)==8);static_assert(offsetof(Path_Rectangle_WQ,Height)==12);
static_assert(offsetof(Path_Regions_WQ,Rectangles)==0x10);
static_assert(offsetof(Path_Owner_WQ,StartX)==0x108);static_assert(offsetof(Path_Owner_WQ,StartY)==0x10c);static_assert(offsetof(Path_Owner_WQ,EndX)==0x114);static_assert(offsetof(Path_Owner_WQ,EndY)==0x118);static_assert(offsetof(Path_Owner_WQ,Layer)==0x12c);static_assert(offsetof(Path_Owner_WQ,Start)==0x150);static_assert(offsetof(Path_Owner_WQ,End)==0x158);
void Push_Grid_WQ(game_stl::Vector<Grid_Point_WQ>& v,const Grid_Point_WQ& p){if(v.Last==v.End)leaf::Insert_Pair32_Reallocate_SS(&v,v.Last,&p);else *v.Last++=p;}
void Insert_World_WQ(game_stl::Vector<World_Point_WQ>& v,World_Point_WQ* at,const World_Point_WQ& p){if(v.Last==v.End)leaf::Insert_Triple_Vector_TB(&v,at,&p);else{if(at!=v.Last)std::memmove(at+1,at,static_cast<std::size_t>(v.Last-at)*sizeof(p));*at=p;++v.Last;}}
std::uint32_t Clamp_Grid_WQ(std::uint32_t value,std::uint32_t lo,std::uint32_t hi){if(static_cast<std::int32_t>(lo)>static_cast<std::int32_t>(value))return lo;if(static_cast<std::int32_t>(hi)<static_cast<std::int32_t>(value))return hi;return value;}
}
namespace leaf {
std::uint64_t Build_Region_Path_WQ(void* object,void* linked,void* output){
 auto* self=static_cast<Path_Owner_WQ*>(object);auto* regions=reimpl::original<Path_Regions_WQ*(*)(void*,std::int32_t)>(0x14050e7d0)(&engine::modes::Collision_Grid(),self->Layer);if(!regions)return 0;
 const auto offsetX=static_cast<std::uint32_t>(engine::modes::Collision_Grid().Active_Tiles[0]),offsetY=static_cast<std::uint32_t>(engine::modes::Collision_Grid().Active_Tiles[1]);
 game_stl::Vector<std::uint32_t> ids{};for(auto* node=*static_cast<Path_Node_WQ**>(linked);node;node=node->Next){if(ids.Last==ids.End)Insert_Dword_Reallocate_TA(&ids,ids.Last,&node->Region);else *ids.Last++=node->Region;}
 std::reverse(ids.First,ids.Last);
 game_stl::Vector<Grid_Point_WQ> grid{};Push_Grid_WQ(grid,self->Start);
 for(std::uint32_t i=1;i<ids.size();++i){const auto& a=regions->Rectangles[ids.First[i-1]];const auto& b=regions->Rectangles[ids.First[i]];auto last=grid.Last[-1];auto ax=a.X+offsetX,ay=a.Y+offsetY,bx=b.X+offsetX,by=b.Y+offsetY,ar=ax+a.Width,br=bx+b.Width;Grid_Point_WQ first,second;
 if(ax==br||ar==bx){auto lo=ay<by?by:ay,hi=ay+a.Height;if(by-1+b.Height<hi-1)hi=by+b.Height;second.X=bx<=ax?br-1:bx;second.Y=Clamp_Grid_WQ(last.Y,lo,hi-1);}else{auto lo=ax<bx?bx:ax,hi=br;if(ar-1<=br-1)hi=ar;second.X=Clamp_Grid_WQ(last.X,lo,hi-1);second.Y=by<=ay?by+b.Height-1:by;}
 if(bx==ar||br==ax){auto lo=by<ay?ay:by,hi=ay+a.Height;if(by+b.Height-1<=ay+a.Height-1)hi=by+b.Height;first.X=ax<=bx?ar-1:ax;first.Y=Clamp_Grid_WQ(second.Y,lo,hi-1);}else{auto lo=bx<ax?ax:bx,hi=br;if(ar-1<br-1)hi=ar;first.X=Clamp_Grid_WQ(second.X,lo,hi-1);first.Y=ay<=by?ay+a.Height-1:ay;}
 if(first.X!=last.X||first.Y!=last.Y)Push_Grid_WQ(grid,first);Push_Grid_WQ(grid,second);
 }
 if(grid.Last[-1].X!=self->End.X||grid.Last[-1].Y!=self->End.Y)Push_Grid_WQ(grid,self->End);
 game_stl::Vector<World_Point_WQ> world{};const float offset=engine::modes::Terrain_Grid().Offset_Y*0.0f;
 for(std::uint32_t i=0;i<grid.size();++i){World_Point_WQ p{static_cast<float>(static_cast<std::int32_t>(grid.First[i].X))* engine::modes::Terrain_Grid().Cell_Width+offset,static_cast<float>(static_cast<std::int32_t>(grid.First[i].Y))* engine::modes::Terrain_Grid().Cell_Height+offset,0};Insert_World_WQ(world,world.Last,p);}
 World_Point_WQ start{self->StartX,self->StartY,0},end{self->EndX,self->EndY,0};if(start.X!=world.First->X||start.Y!=world.First->Y||world.First->Z!=0)Insert_World_WQ(world,world.First,start);if(end.X!=world.Last[-1].X||end.Y!=world.Last[-1].Y||world.Last[-1].Z!=0)Insert_World_WQ(world,world.Last,end);
 Build_Path_Records_VV(self,&world,output);game_stl::Free_Storage(&world);game_stl::Free_Storage(&grid);game_stl::Free_Storage(&ids);return 1;
}
REIMPL_REPLACE(0x1405a0550,leaf::Build_Region_Path_WQ);
}

#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
namespace {
struct Database_Stamp_WQ {game_stl::String Name;std::uint64_t Time;};
struct Stamp_Node_WQ {Stamp_Node_WQ* Left;Stamp_Node_WQ* Parent;Stamp_Node_WQ* Right;std::uint8_t Color,Nil;std::uint8_t Pad1a[6];std::uint32_t Key;std::uint8_t Pad24[4];Database_Stamp_WQ Stamp;};
struct Stamp_Tree_WQ {Stamp_Node_WQ* Head;std::uint64_t Size;};
struct Mouse_Database_WQ {std::uint8_t Loaded;std::uint8_t Pad[7];game_stl::String Filename;std::uint8_t Lookup[0x40];game_stl::Vector<void*> Objects;Stamp_Tree_WQ Stamps;};
struct Database_Entry_WQ {game_stl::String Name;std::uint32_t Crc;};
struct Mouse_Map_Node_WQ {void* Next;void* Previous;std::uint32_t Key;std::uint32_t Pad;void* Value;};
struct Faction_Entry_WQ {game_stl::String Name;std::uint32_t Crc;std::uint8_t Pad24[0x394];game_stl::String ParentName;Faction_Entry_WQ* Parent;};
struct Faction_Database_WQ {std::uint8_t Loaded;std::uint8_t Pad[7];DynamicVectorClass<void*> Objects;game_stl::String Filename;game_stl::Vector<Database_Stamp_WQ> Stamps;};
static_assert(sizeof(Database_Stamp_WQ)==0x28);static_assert(offsetof(Database_Stamp_WQ,Time)==0x20);
static_assert(offsetof(Stamp_Node_WQ,Key)==0x20);static_assert(offsetof(Stamp_Node_WQ,Stamp)==0x28);static_assert(sizeof(Stamp_Node_WQ)==0x50);
static_assert(offsetof(Mouse_Database_WQ,Filename)==8);static_assert(offsetof(Mouse_Database_WQ,Lookup)==0x28);static_assert(offsetof(Mouse_Database_WQ,Objects)==0x68);static_assert(offsetof(Mouse_Database_WQ,Stamps)==0x80);
static_assert(offsetof(Database_Entry_WQ,Name)==0);static_assert(offsetof(Database_Entry_WQ,Crc)==0x20);static_assert(offsetof(Mouse_Map_Node_WQ,Value)==0x18);
static_assert(offsetof(Faction_Entry_WQ,Name)==0);static_assert(offsetof(Faction_Entry_WQ,Crc)==0x20);static_assert(offsetof(Faction_Entry_WQ,ParentName)==0x3b8);static_assert(offsetof(Faction_Entry_WQ,Parent)==0x3d8);
static_assert(offsetof(Faction_Database_WQ,Objects)==8);static_assert(offsetof(Faction_Database_WQ,Filename)==0x20);static_assert(offsetof(Faction_Database_WQ,Stamps)==0x40);
void Construct_Path_WQ(game_stl::String& path,const char* prefix,const game_stl::String& name){
 auto prefixSize=std::strlen(prefix);if(0x7fffffffffffffffULL-name.Size<prefixSize)reimpl::original<void(*)()>(0x140022610)();path.Size=name.Size+prefixSize;path.Capacity=15;
 char* dest=path.Buffer;if(path.Size>15){path.Capacity=path.Size|15;if(path.Capacity>0x7fffffffffffffffULL)path.Capacity=0x7fffffffffffffffULL;else if(path.Capacity<22)path.Capacity=22;path.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(path.Capacity+1));dest=path.Pointer;}
 std::memcpy(dest,prefix,prefixSize);std::memcpy(dest+prefixSize,name.c_str(),name.Size);dest[path.Size]=0;
}
void Store_Stamp_WQ(Stamp_Tree_WQ& tree,std::uint32_t crc,const Database_Stamp_WQ& stamp){
 auto* parent=tree.Head->Parent;auto* lower=tree.Head;Tree_Location_WQ location{reinterpret_cast<Database_Tree_Node_WQ*>(parent),0,{}};
 while(!parent->Nil){location.Parent=reinterpret_cast<Database_Tree_Node_WQ*>(parent);location.Left=crc<=parent->Key;if(location.Left){lower=parent;parent=parent->Left;}else parent=parent->Right;}
 if(lower->Nil||crc<lower->Key){if(tree.Size==0x333333333333333ULL)reimpl::original<void(*)()>(0x1400501c0)();auto* node=static_cast<Stamp_Node_WQ*>(game_stl::Game_New(0x50));node->Key=crc;node->Stamp.Name.Pointer=nullptr;node->Stamp.Name.Size=0;node->Stamp.Name.Capacity=15;node->Stamp.Time=0;node->Left=tree.Head;node->Parent=tree.Head;node->Right=tree.Head;node->Color=0;node->Nil=0;lower=static_cast<Stamp_Node_WQ*>(leaf::Insert_Tree_Node_QI(&tree,&location,node));}
 Assign_Text_WQ(&lower->Stamp.Name,&stamp.Name);lower->Stamp.Time=stamp.Time;
}
Stamp_Node_WQ* Next_Stamp_WQ(Stamp_Node_WQ* node){if(!node->Right->Nil){node=node->Right;while(!node->Left->Nil)node=node->Left;}else{auto* parent=node->Parent;while(!parent->Nil&&node==parent->Right){node=parent;parent=parent->Parent;}node=parent;}return node;}
// Read the list in order. FileClass's calls are qualified direct base calls.
void Read_Database_List_WQ(Database_Cursor_WQ* cursor,std::uintptr_t prefix,Stamp_Tree_WQ* tree,game_stl::Vector<Database_Stamp_WQ>* stamps){
 for(;;){game_stl::String tag,name,path;game_stl::Construct_Empty(&tag);game_stl::Construct_Empty(&name);leaf::Xml_Cursor_Get_Name(cursor,reinterpret_cast<std::string*>(&tag));leaf::Xml_Cursor_Get_Text(cursor,reinterpret_cast<std::string*>(&name));Construct_Path_WQ(path,*reimpl::at<const char*>(prefix),name);
 std::int32_t next;{
 FileClass file(*reinterpret_cast<const std::string*>(&path));if(!file.FileClass::Open(0,false))Debug_Printf("Error: Unable to open listed XML file '%s'\012",path.c_str());else{Database_Stamp_WQ stamp;leaf::Copy_String_Construct(&stamp.Name,&name);stamp.Time=file.FileClass::Get_Date_Time();if(tree){auto crc=leaf::crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(std::strlen(name.c_str())),0);Store_Stamp_WQ(*tree,crc,stamp);}else if(stamps->Last==stamps->End)leaf::Insert_Name_Qword_SI(stamps,stamps->Last,&stamp);else{auto* dest=stamps->Last;leaf::Copy_String_Construct(&dest->Name,&stamp.Name);dest->Time=stamp.Time;++stamps->Last;}file.FileClass::Close();game_stl::Tidy(&stamp.Name);}next=leaf::Xml_Cursor_Next_Sibling(cursor);
 }game_stl::Tidy(&path);game_stl::Tidy(&name);game_stl::Tidy(&tag);if(next)break;
 }
}
}
namespace leaf {
std::uint64_t Load_Faction_Database_WQ(void* object,const void* filename){return engine::factions::Load_Database(*static_cast<engine::factions::Database*>(object),*static_cast<const game_stl::String*>(filename));}
REIMPL_REPLACE(0x140331d70,leaf::Load_Faction_Database_WQ);
}

#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_pr/leaf_api_pr.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
namespace {
struct Battle_Record_WQ {std::uint32_t ObjectId;std::int32_t FirstPlayer,SecondPlayer;std::uint32_t Pad;DynamicVectorClass<std::int32_t> Indices;std::uint32_t OtherId;std::uint32_t Pad2c;game_stl::String Name;std::uint8_t Flag;std::uint8_t Tail[7];};
struct Battle_State_WQ {std::uint8_t Pad[0x478];std::int32_t SpaceCount;std::uint8_t Pad47c[0x14];std::int32_t LandCount;};
struct Battle_Mode_WQ {void** Vtable;std::uint8_t Pad[0x10];Battle_State_WQ* State;};
struct Battle_Object_WQ {std::uint8_t Pad[0x58];std::int32_t Owner;std::uint8_t Pad5c[0x5c];void* Behavior;std::uint8_t Padc0[0x277];std::int8_t GroundCategory;};
struct Battle_Faction_WQ {std::uint8_t Pad[0x238];game_stl::String LandName;std::uint8_t Pad258[0x80];game_stl::String SpaceName;};
struct Battle_Player_WQ {std::uint8_t Pad[0x68];Battle_Faction_WQ* Faction;};
struct Battle_Unit_Type_WQ {std::uint8_t Pad[0x1820];game_stl::String Name;};
struct Battle_Planet_WQ {std::uint8_t Pad[0x140];Battle_Unit_Type_WQ* DefenderData;std::int32_t DefenderCount;};
struct Battle_Image_Data_WQ {std::uint8_t Pad[0x58];game_stl::Vector<game_stl::String> Images;};
struct Battle_Component_WQ {std::uint8_t Pad[0x80];Battle_Image_Data_WQ* Data;};
static_assert(sizeof(Battle_Record_WQ)==0x58);static_assert(offsetof(Battle_Record_WQ,ObjectId)==0);static_assert(offsetof(Battle_Record_WQ,FirstPlayer)==4);static_assert(offsetof(Battle_Record_WQ,SecondPlayer)==8);
static_assert(offsetof(Battle_State_WQ,SpaceCount)==0x478);static_assert(offsetof(Battle_State_WQ,LandCount)==0x490);static_assert(offsetof(Battle_Mode_WQ,State)==0x18);
static_assert(offsetof(Battle_Object_WQ,Owner)==0x58);static_assert(offsetof(Battle_Object_WQ,Behavior)==0xb8);static_assert(offsetof(Battle_Object_WQ,GroundCategory)==0x337);
static_assert(offsetof(Battle_Faction_WQ,LandName)==0x238);static_assert(offsetof(Battle_Faction_WQ,SpaceName)==0x2d8);static_assert(offsetof(Battle_Player_WQ,Faction)==0x68);
static_assert(offsetof(Battle_Unit_Type_WQ,Name)==0x1820);static_assert(offsetof(Battle_Planet_WQ,DefenderData)==0x140);static_assert(offsetof(Battle_Planet_WQ,DefenderCount)==0x148);static_assert(offsetof(Battle_Component_WQ,Data)==0x80);static_assert(offsetof(Battle_Image_Data_WQ,Images)==0x58);
void Initialize_Battle_Vector_WQ(DynamicVectorClass<void*>& v){v.Vector=nullptr;v.ActiveCount=0;v.VectorMax=0;v.IsAllocated=0;engine::modes::Install_Vector_Table(&v,engine::modes::Vector_Kind::Object_Pointers);}
void Add_Battle_Object_WQ(DynamicVectorClass<void*>& v,void* object){if(v.ActiveCount>=v.VectorMax){auto extra=v.VectorMax/10;if(extra<10)extra=10;Resize_Dynamic_Pointers_WQ(v,static_cast<std::int32_t>(static_cast<std::uint32_t>(v.VectorMax)+extra));}v.Vector[v.ActiveCount++]=object;}
void Copy_Battle_Name_WQ(game_stl::String& name,const game_stl::String& source){game_stl::String copy;leaf::Copy_String_Construct(&copy,&source);Assign_Text_WQ(&name,&copy);game_stl::Tidy(&copy);}
void Fallback_Battle_Name_WQ(game_stl::String& name,std::int32_t id,bool space){auto* player=::players::Native_Index_Lookup<Battle_Player_WQ*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id);if(player&&player->Faction)Copy_Battle_Name_WQ(name,space?player->Faction->SpaceName:player->Faction->LandName);}
}
namespace leaf {
void Refresh_Battle_Panels_WQ(void* self){
 auto* mode=*engine::modes::Manager_Field<Battle_Mode_WQ*,0x38>();if(!mode)return;
 // Signature from call site 1403df8e1: rcx=mode, no other defined argument; eax is tested. Slot 28.
 using Mode_Kind_WQ=std::int32_t(*)(void*);if(reinterpret_cast<Mode_Kind_WQ>(mode->Vtable[28])(mode)!=0)return;
 Battle_Record_WQ temporary;Construct_Selection_Record_LU(&temporary);auto* state=mode->State;Battle_Record_WQ* battle;Battle_Object_WQ* planet;bool space;
 if(state->SpaceCount){space=true;battle=static_cast<Battle_Record_WQ*>(Get_Item_470_If_Count_Positive_Entry(state));planet=static_cast<Battle_Object_WQ*>(collision::Find_Object_By_Id(state,battle->ObjectId));}
 else if(state->LandCount){space=false;battle=static_cast<Battle_Record_WQ*>(Get_Head_If_Count_Entry(state));planet=static_cast<Battle_Object_WQ*>(collision::Find_Object_By_Id(state,battle->ObjectId));}
 else{if(!*engine::modes::Manager_Field<std::uint8_t,0xf0>()){Destroy_Selection_Record_LU(&temporary);return;}temporary.ObjectId=*engine::modes::Manager_Field<std::uint32_t,0xfc>();temporary.FirstPlayer=*engine::modes::Manager_Field<std::int32_t,0xf8>();battle=&temporary;planet=static_cast<Battle_Object_WQ*>(collision::Find_Object_By_Id(state,battle->ObjectId));temporary.SecondPlayer=planet->Owner;space=*engine::modes::Manager_Field<std::int32_t,0xf4>()==2;}
 if(!planet||!battle){Destroy_Selection_Record_LU(&temporary);return;}
 const bool firstLocal=battle->FirstPlayer==Current_Pointer_Field_4C(::players::Primary_Field<void>());if(!firstLocal&&battle->SecondPlayer!=Current_Pointer_Field_4C(::players::Primary_Field<void>())){Destroy_Selection_Record_LU(&temporary);return;}
 auto* fleets=static_cast<DynamicVectorClass<void*>*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(planet));DynamicVectorClass<void*> secondUnits,firstUnits;Initialize_Battle_Vector_WQ(secondUnits);Initialize_Battle_Vector_WQ(firstUnits);game_stl::String firstName,secondName;game_stl::Construct_Empty(&firstName);game_stl::Construct_Empty(&secondName);
 if(fleets)for(std::int64_t i=0;i<fleets->ActiveCount;++i){auto* fleet=static_cast<Battle_Object_WQ*>(fleets->Vector[i]);DynamicVectorClass<void*>* destination=nullptr;if(fleet->Owner==battle->SecondPlayer)destination=&secondUnits;else if(fleet->Owner==battle->FirstPlayer)destination=&firstUnits;if(destination){DynamicVectorClass<void*> units;Initialize_Battle_Vector_WQ(units);Append_Contained_Objects_CF(fleet,&units,0);Resize_Dynamic_Pointers_WQ(*destination,static_cast<std::int32_t>(static_cast<std::uint32_t>(units.ActiveCount)+destination->ActiveCount));for(std::int32_t j=0;j<units.ActiveCount;++j)Add_Battle_Object_WQ(*destination,units.Vector[j]);engine::modes::Install_Vector_Table(&units,engine::modes::Vector_Kind::Object_Pointers);Clear_Dynamic_Pointers_WQ(units);}}
 if(!space){auto* ground=static_cast<DynamicVectorClass<void*>*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(planet));auto* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),battle->SecondPlayer);for(std::int32_t i=0;i<ground->ActiveCount;++i){auto* unit=ground->Vector[i];if(Child_Id_Lookup_Then_Flag_Clear(unit,player,0))Add_Battle_Object_WQ(secondUnits,unit);else Add_Battle_Object_WQ(firstUnits,unit);}for(std::int32_t i=firstUnits.ActiveCount-1;i>=0;--i)if(static_cast<Battle_Object_WQ*>(firstUnits.Vector[i])->GroundCategory==-1)Erase_Pointer_Vector_BP(&firstUnits,i);}
 const auto fleetOnly=static_cast<std::uint8_t>(space^true);Select_Unit_Type_Name_VU(self,&firstUnits,&firstName,fleetOnly);if(!firstName.Size)Fallback_Battle_Name_WQ(firstName,battle->FirstPlayer,space);
 Select_Unit_Type_Name_VU(self,&secondUnits,&secondName,fleetOnly);if(!secondName.Size){if(space&&planet->Behavior){auto* behavior=static_cast<Battle_Planet_WQ*>(planet->Behavior);if(behavior->DefenderCount>0&&reinterpret_cast<std::uintptr_t>(behavior)!=static_cast<std::uintptr_t>(-0x138LL)&&behavior->DefenderData)Copy_Battle_Name_WQ(secondName,behavior->DefenderData->Name);}if(!secondName.Size)Fallback_Battle_Name_WQ(secondName,battle->SecondPlayer,space);}
 auto* firstComponent=reinterpret_cast<Battle_Component_WQ*>(leaf_c::Global_Table72_Value(0x237));auto* secondComponent=reinterpret_cast<Battle_Component_WQ*>(leaf_c::Global_Table72_Value(0x238));auto* images=firstComponent->Data;const auto perImage=*engine::config::Game_Constants_Field<std::int32_t,0x1398>();auto maxImage=static_cast<std::int32_t>(images->Images.size())-1;
 auto imageIndex=[&](std::int32_t count){auto numerator=static_cast<std::int32_t>(static_cast<std::uint32_t>(count)-1+static_cast<std::uint32_t>(perImage));auto value=numerator/perImage;return value<=maxImage?value:maxImage;};
 const auto firstIndex=imageIndex(firstLocal?firstUnits.ActiveCount:secondUnits.ActiveCount),secondIndex=imageIndex(firstLocal?secondUnits.ActiveCount:firstUnits.ActiveCount);
 game_stl::String localName,enemyName;leaf::Copy_String_Construct(&localName,firstLocal?&firstName:&secondName);game_stl::Construct_Empty(&enemyName);if(firstLocal)leaf::Copy_String_Construct(&enemyName,&secondName);else Assign_Text_WQ(&enemyName,&firstName);
 game_stl::String enemyCopy,localCopy;leaf::Copy_String_Construct(&enemyCopy,&enemyName);leaf::Copy_String_Construct(&localCopy,&localName);Configure_Paired_Components_PR(self,firstComponent,secondComponent,firstIndex,secondIndex,&localCopy,&enemyCopy);
 game_stl::Tidy(&enemyName);game_stl::Tidy(&localName);Clear_Dynamic_Pointers_WQ(firstUnits);Clear_Dynamic_Pointers_WQ(secondUnits);game_stl::Tidy(&secondName);game_stl::Tidy(&firstName);Destroy_Selection_Record_LU(&temporary);
}
REIMPL_REPLACE(0x1403df8b0,leaf::Refresh_Battle_Panels_WQ);
}

#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
namespace leaf {
void* Load_Category_Bitfield_WQ(const void* directory,const void* name){return foundation::Load_UInt64_Enum(static_cast<const game_stl::String*>(directory),static_cast<const game_stl::String*>(name));}
REIMPL_REPLACE(0x14046ad50,leaf::Load_Category_Bitfield_WQ);
}

namespace engine::ai {
bool Galactic_Player_Callback_667110(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Average_Default_Matching_WQ(p,in,const_cast<double*>(out)))!=0;}
bool Galactic_Player_Callback_66b1b0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Average_Default_Owner_WQ(p,in,const_cast<double*>(out)))!=0;}
}
