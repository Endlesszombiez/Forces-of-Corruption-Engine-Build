#include "game/events/ev_c/fleet_management_event.hpp"
#include "game/leaf/leaf_ad/leaf_api_ad.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/modes/formation_scratch.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/ui/story_summary.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/ui/contained_widget_slots.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/pathfinding/galactic_search_workspace.hpp"
#include "game/leaf/leaf_hg/leaf_api_hg.hpp"
#include "game/leaf/leaf_fm/leaf_api_fm.hpp"
#include "game/ui/advanced_video_options_text.hpp"
#include "game/ui/advanced_video_options.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/statics/static_templates.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/config/damage.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/leaf/leaf_o/model_index_flag.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/players/index_lookup.hpp"
#include "game/video/playback.hpp"
#include "game/video/hud_hint.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/terrain_effectiveness.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/audio/sfx_conversation.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/targeting_priority_manager.hpp"
#include "game/ai/data_manager.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/config/production.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/render/color_components.hpp"
#include "game/foundation/tokenization.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/asset_loading.hpp"
#include "game/render/renderable_mesh.hpp"
#include "game/localization/database.hpp"
#include "game/xml/document.hpp"
#include "game/io/content.hpp"
#include "game/io/archive_manager.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/io/file_class.hpp"
#include "game/core/debug.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstring>
#include <limits>
namespace {
// Original names unknown; layouts follow the stores in 0x140549d70.
struct Scale_Type_WS { std::uint8_t Pad[0x440]; std::uint32_t Scale; std::uint8_t Pad444[0x30]; std::uint32_t Category; };
static_assert(offsetof(Scale_Type_WS,Scale)==0x440);
static_assert(offsetof(Scale_Type_WS,Category)==0x474);
struct Scale_Object_WS { std::uint8_t Pad[0x298]; Scale_Type_WS* Type; };
static_assert(offsetof(Scale_Object_WS,Type)==0x298);
struct Scale_Record_WS { Scale_Object_WS* Object; std::uint8_t Unknown08[0x10]; std::uint64_t Index; std::uint64_t Value20; void* Value28; std::uint32_t Value30; std::int32_t Value34; void* Value38; std::uint32_t Category; std::uint32_t Scale; float Factor; std::uint16_t Flags; };
static_assert(offsetof(Scale_Record_WS,Object)==0);
static_assert(offsetof(Scale_Record_WS,Index)==0x18);
static_assert(offsetof(Scale_Record_WS,Value20)==0x20);
static_assert(offsetof(Scale_Record_WS,Value28)==0x28);
static_assert(offsetof(Scale_Record_WS,Value30)==0x30);
static_assert(offsetof(Scale_Record_WS,Value34)==0x34);
static_assert(offsetof(Scale_Record_WS,Value38)==0x38);
static_assert(offsetof(Scale_Record_WS,Category)==0x40);
static_assert(offsetof(Scale_Record_WS,Scale)==0x44);
static_assert(offsetof(Scale_Record_WS,Factor)==0x48);
static_assert(offsetof(Scale_Record_WS,Flags)==0x4c);
struct Environment_WS { std::uint8_t Pad[0x38]; void* Mode; std::uint8_t Pad40[0x1a4]; std::uint8_t Disabled; };
static_assert(offsetof(Environment_WS,Mode)==0x38);
static_assert(offsetof(Environment_WS,Disabled)==0x1e4);
struct Weather_WS { std::uint8_t Enabled; std::uint8_t Pad01[7]; std::uint64_t Timestamp; game_stl::String Filename; };
static_assert(offsetof(Weather_WS,Enabled)==0);
static_assert(offsetof(Weather_WS,Timestamp)==8);
static_assert(offsetof(Weather_WS,Filename)==0x10);
struct Fleet_Row_WS { void* Object; void* Children[48]; };
static_assert(sizeof(Fleet_Row_WS)==0x188);
static_assert(offsetof(Fleet_Row_WS,Object)==0);
static_assert(offsetof(Fleet_Row_WS,Children)==8);
struct Fleet_GUI_WS { std::uint8_t Pad[0xde0]; Fleet_Row_WS* Rows; std::uint8_t PadDE8[0x1378]; void* Source; std::uint8_t Pad2168[0x38]; void* Target; };
static_assert(offsetof(Fleet_GUI_WS,Rows)==0xde0);
static_assert(offsetof(Fleet_GUI_WS,Source)==0x2160);
static_assert(offsetof(Fleet_GUI_WS,Target)==0x21a0);
struct Object_Id_WS { std::uint8_t Pad[0x58]; std::int32_t Id; };
static_assert(offsetof(Object_Id_WS,Id)==0x58);
struct Weighted_WS { game_stl::String Name; void* List; std::uint8_t Member[0x20]; std::uint64_t Values[8]; };
static_assert(offsetof(Weighted_WS,Name)==0);
static_assert(offsetof(Weighted_WS,List)==0x20);
static_assert(offsetof(Weighted_WS,Member)==0x28);
static_assert(offsetof(Weighted_WS,Values)==0x48);
struct Weighted_List_WS { void** Vtable; std::uint8_t Pad08[0x18]; std::uint32_t Kind; };
static_assert(offsetof(Weighted_List_WS,Kind)==0x20);
}
namespace leaf {
std::uint8_t Evaluate_Default_Context_Ratio_WS(void* self,void* request,double* output){return Evaluate_Context_Ratio_WE(self,request,output,0);}
REIMPL_REPLACE(0x14072d5f0,leaf::Evaluate_Default_Context_Ratio_WS);
void* Delete_Task_Force_Adjusted_WS(void* self,std::uint32_t flags){return Delete_Task_Force_WK(static_cast<std::uint8_t*>(self)-0x28,flags);}
REIMPL_REPLACE(0x1405f96a0,leaf::Delete_Task_Force_Adjusted_WS);
std::uint8_t Evaluate_Default_Copied_Context_WS(void* self,void* request,double* output){return Evaluate_Copied_Context_WE(self,request,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d20>(),*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d0c>(),output);}
REIMPL_REPLACE(0x1406dbcf0,leaf::Evaluate_Default_Copied_Context_WS);
// Callback table 0x140a218a8; both recovered tail targets return void.
void Dispatch_Selected_Ability_WS(void* object){if(!object)return;if(*engine::ui::Command_Bar_At<void*,0x140b2a840>()){auto index=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(object),1);Commit_Slice_VT(engine::ui::Command_Bar_At<void,0x140b27f60>(),static_cast<std::int32_t>(index));}else if(*engine::ui::Command_Bar_At<void*,0x140b2a890>()){auto index=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(object),1);Send_Selected_Ability_WA(engine::ui::Command_Bar_At<void,0x140b27f60>(),static_cast<std::int32_t>(index));}}
REIMPL_REPLACE(0x1403476a0,leaf::Dispatch_Selected_Ability_WS);
extern "C" void* Owned_Named_Method_1403476a0() noexcept {return reinterpret_cast<void*>(&leaf::Dispatch_Selected_Ability_WS);}
void* Construct_Object_Scale_Record_WS(void* self,void* object){auto* s=static_cast<Scale_Record_WS*>(self);s->Object=static_cast<Scale_Object_WS*>(object);s->Value28=nullptr;s->Value30=0;s->Category=0;s->Index=~std::uint64_t{0};s->Value20=0;s->Value34=-1;s->Value38=nullptr;s->Scale=engine::config::Default_Damage_Hash();s->Factor=0;s->Flags=0;if(s->Object){s->Category=s->Object->Type->Category;s->Scale=s->Object->Type->Scale;s->Factor=Get_Object_Scale_WI(s->Object->Type,s->Object);}return self;}
REIMPL_REPLACE(0x140549d70,leaf::Construct_Object_Scale_Record_WS);
void Play_Environment_By_Mode_WS(void* self,std::uint8_t force){auto* s=static_cast<Environment_WS*>(self);if(!force){auto mode=*audio::Music_Field<std::uint32_t,0xc>();if(mode==8 || mode-11<=1 || s->Disabled==1)return;}void* mode=s->Mode;
 // Signature from call site 0x14028e83c: rcx receiver, dl original force; AL compared to 1; slot 31.
 if(mode && (*reinterpret_cast<std::uint8_t(***)(void*,std::uint8_t)>(mode))[31](mode,force)==1){Queue_Player_Playback_US(self,force);return;}
 mode=s->Mode;
 // Signature from call site 0x14028e868: rcx receiver; AL compared to 1; slot 30.
 if(mode && (*reinterpret_cast<std::uint8_t(***)(void*)>(mode))[30](mode)==1)Play_Tactical_Environment_UF(self,force);
}
REIMPL_REPLACE(0x14028e800,leaf::Play_Environment_By_Mode_WS);
bool Create_Load_Renderable_Mesh_WS(void*,void* input,void* output){
 auto* object=new engine::graphics::Renderable_Mesh;object->AddRef();
 struct Owner {engine::graphics::Renderable_Mesh* Value;~Owner(){Value->Release();}} owner{object};
 const bool loaded=Load_Renderable_Mesh_WK(object,input);engine::graphics::Add_Load_Renderable(output,loaded?object:nullptr);return loaded;
}
REIMPL_REPLACE(0x1401441d0,leaf::Create_Load_Renderable_Mesh_WS);
void Reload_Weather_If_Changed_WS(void* self){auto* s=static_cast<Weather_WS*>(self);if(!s->Enabled)return;FileClass file(s->Filename.c_str());if(file.FileClass::Open(0,false)){auto timestamp=file.FileClass::Get_Date_Time();file.FileClass::Close();if(timestamp!=s->Timestamp){Debug_Printf("Hot reloading TheWeatherAudioManager - %s\012",s->Filename.c_str());Load_Weather_Audio_WM(self,&s->Filename);Rebuild_Weather_Groups_NU(self);}else Debug_Printf("Skipping hot reloading TheWeatherAudioManager - %s (no changes in XML file)\012",s->Filename.c_str());}}
REIMPL_REPLACE(0x140323720,leaf::Reload_Weather_If_Changed_WS);
void Move_Selected_Fleet_WS(void* self){auto* s=static_cast<Fleet_GUI_WS*>(self);auto a=static_cast<std::int32_t>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(s->Target),0));auto b=static_cast<std::int32_t>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(s->Target),1));auto c=static_cast<std::int32_t>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(s->Source),0));void* destination=s->Rows[c].Children[b];void* source=s->Rows[c].Object;void* target=s->Rows[a].Object;if(destination){void* entry=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),static_cast<Object_Id_WS*>(destination)->Id);if(entry!=Current_Pointer(::players::Primary_Field<void>()))destination=nullptr;}if(target==source){target=nullptr;if(!*engine::tutorial::Field<std::uint8_t>(0x29b))return;}else destination=nullptr;Post_Fleet_Move_Commands_WI(self,destination,source,static_cast<std::uint32_t>(b),target,0,nullptr);}
REIMPL_REPLACE(0x1403d5530,leaf::Move_Selected_Fleet_WS);
bool Open_Terrain_Speech_WS(){game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;game_stl::String name;name.Pointer=static_cast<char*>(game_stl::Game_New(0x20));name.Size=0x12;name.Capacity=0x1f;std::memcpy(name.Pointer,reimpl::at<void>(0x140802b98),16);std::memcpy(name.Pointer+16,reimpl::at<void>(0x140802ba8),2);name.Pointer[18]=0;auto id=Read_Entry_Wide_Text_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a10b98),reinterpret_cast<const std::string*>(&name),&text,nullptr,nullptr,nullptr);game_stl::Tidy(&name);if(id!=0xffffffff){void* event=Pointer_Vector_48_Element_LK_Entry(audio::Speech_Field<void,0x0>(),static_cast<std::int32_t>(id));if(event){Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),1);Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),event);}}game_stl::Tidy(&text);return true;}
REIMPL_REPLACE(0x14005be30,leaf::Open_Terrain_Speech_WS);
void* Construct_Named_Weighted_List_WS(void* self,const void* name) { return engine::ai::Construct_Targeting_Priority_Record(self,name); }
REIMPL_REPLACE(0x14054da90,leaf::Construct_Named_Weighted_List_WS);
}

#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
namespace {
// EnumConversionClass<LocomotorStateType>, RTTI at vtable 0x1408a7830.
struct Enum_Table_WS { std::uint8_t Flag; std::uint8_t Pad[3]; float Load; game_stl::List List; game_stl::Vector<std::uint64_t> Buckets; std::uint64_t Mask; std::uint64_t Count; };
static_assert(sizeof(Enum_Table_WS)==0x40);
static_assert(offsetof(Enum_Table_WS,Flag)==0);
static_assert(offsetof(Enum_Table_WS,Load)==4);
static_assert(offsetof(Enum_Table_WS,List)==8);
static_assert(offsetof(Enum_Table_WS,Buckets)==0x18);
static_assert(offsetof(Enum_Table_WS,Mask)==0x30);
static_assert(offsetof(Enum_Table_WS,Count)==0x38);
struct Locomotor_Enum_WS { void* Vtable; Enum_Table_WS Names; Enum_Table_WS Values; std::uint64_t Unknown; };
static_assert(sizeof(Locomotor_Enum_WS)==0x90);
static_assert(offsetof(Locomotor_Enum_WS,Names)==8);
static_assert(offsetof(Locomotor_Enum_WS,Values)==0x48);
static_assert(offsetof(Locomotor_Enum_WS,Unknown)==0x88);
void Construct_Enum_Table_WS(Enum_Table_WS& table){table.Load=0;table.Flag=0;table.List.Head=nullptr;table.List.Size=0;auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x38));head->Next=head;head->Prev=head;table.List.Head=head;table.Buckets.First=nullptr;table.Buckets.Last=nullptr;table.Buckets.End=nullptr;table.Mask=7;table.Count=8;table.Load=1;leaf::Assign_Qword_Storage_KO(&table.Buckets,16,reinterpret_cast<std::uint64_t>(head));}
}
namespace leaf {
void* Construct_Locomotor_State_Enum_WS(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Locomotor_State);}
REIMPL_REPLACE(0x1405e2e30,leaf::Construct_Locomotor_State_Enum_WS);
}

#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_io/leaf_api_io.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include <intrin.h>
namespace {
struct Limit_Player_WS { std::uint8_t Pad[0x62]; std::uint8_t Enforce; std::uint8_t Pad63[5]; void* Affiliation; float Tech; };
static_assert(offsetof(Limit_Player_WS,Enforce)==0x62);
static_assert(offsetof(Limit_Player_WS,Affiliation)==0x68);
static_assert(offsetof(Limit_Player_WS,Tech)==0x70);
struct Dependency_WS { std::uint64_t Key; void* Type; };
static_assert(sizeof(Dependency_WS)==16);
static_assert(offsetof(Dependency_WS,Type)==8);
struct Limit_Type_WS { std::uint8_t Pad[0x21]; std::uint8_t Disabled; std::uint8_t Pad22[7]; std::uint8_t Flag29,Flag2A; std::uint8_t Pad2B[0x855]; std::int32_t ObjectLimit,AllObjectLimit,GroupLimit,AllGroupLimit; std::uint8_t Pad890[0x188]; Dependency_WS* Dependencies; std::int32_t DependencyCount; };
static_assert(offsetof(Limit_Type_WS,Disabled)==0x21);
static_assert(offsetof(Limit_Type_WS,Flag29)==0x29);
static_assert(offsetof(Limit_Type_WS,Flag2A)==0x2a);
static_assert(offsetof(Limit_Type_WS,ObjectLimit)==0x880);
static_assert(offsetof(Limit_Type_WS,AllObjectLimit)==0x884);
static_assert(offsetof(Limit_Type_WS,GroupLimit)==0x888);
static_assert(offsetof(Limit_Type_WS,AllGroupLimit)==0x88c);
static_assert(offsetof(Limit_Type_WS,Dependencies)==0xa18);
static_assert(offsetof(Limit_Type_WS,DependencyCount)==0xa20);
struct Movie_Screen_WS {std::uint8_t Pad[0x5c0];float Alpha;std::uint8_t Pad5C4[0x80c];void* ColorTarget;std::uint8_t PadDD8[0x18c8];std::int32_t Count;std::uint8_t Force;std::uint8_t Pad26A5[0xc];std::uint8_t Playing,FlagB2,FlagB3;std::uint8_t Pad26B4[4];game_stl::String Movie;std::uint8_t Pad26D8[0x358];std::uint8_t MinimumAlpha;};
static_assert(offsetof(Movie_Screen_WS,Alpha)==0x5c0);
static_assert(offsetof(Movie_Screen_WS,ColorTarget)==0xdd0);
static_assert(offsetof(Movie_Screen_WS,Count)==0x26a0);
static_assert(offsetof(Movie_Screen_WS,Force)==0x26a4);
static_assert(offsetof(Movie_Screen_WS,Playing)==0x26b1);
static_assert(offsetof(Movie_Screen_WS,FlagB2)==0x26b2);
static_assert(offsetof(Movie_Screen_WS,FlagB3)==0x26b3);
static_assert(offsetof(Movie_Screen_WS,Movie)==0x26b8);
static_assert(offsetof(Movie_Screen_WS,MinimumAlpha)==0x2a30);
template<class Fn> Fn Slot_WS(void* object,std::size_t slot){return (*static_cast<Fn**>(object))[slot];}
}
namespace leaf {
bool Can_Build_Type_WS(void* self,void* type,std::uint8_t enforce,std::uint32_t* reason,std::int64_t* limit){if(!type)return false;if(reason)*reason=0;auto* t=static_cast<Limit_Type_WS*>(type);auto* p=static_cast<Limit_Player_WS*>(self);if(t->Disabled==1)return false;auto level=Int32_9F8_Or_9FC_Entry(type);if(level<1)return false;if(enforce==1 && _mm_cvttss_si32(_mm_set_ss(p->Tech))<level && p->Enforce && !engine::config::Current_Production_Configuration().Pay_As_You_Go)return false;if(t->Flag2A || t->Flag29)return false;if(!List_Contains_Pointer(type,p->Affiliation))return false;for(std::int32_t i=0;i<t->DependencyCount;++i){void* dependency=t->Dependencies[i].Type;if(dependency && Count_Type_Objects_VS(self,dependency,1)<1)return false;}
auto count=t->GroupLimit;if(!count)return false;if(count>0 && static_cast<std::int32_t>(Count_Type_Dependencies_VL(self,type,0))>=count)return false;count=t->AllGroupLimit;if(!count)return false;if(count>0 && static_cast<std::int32_t>(Count_Type_Dependencies_VL(self,type,1))>=count)return false;count=t->ObjectLimit;if(!count)return false;if(count>0){auto a=Count_Type_Objects_VS(self,type,0);auto b=Count_Player_Groups_OK(self,type,0);if(static_cast<std::int32_t>(static_cast<std::uint32_t>(a)+b)>=count){if(reason){*reason=6;*limit=count;}return false;}}count=t->AllObjectLimit;if(!count)return false;if(count<1)return true;auto a=Count_Type_Objects_VS(self,type,1);auto b=Count_Player_Groups_OK(self,type,1);if(static_cast<std::int32_t>(static_cast<std::uint32_t>(a)+b)<count)return true;if(reason){*reason=6;*limit=count;}return false;}
REIMPL_REPLACE(0x140288d70,leaf::Can_Build_Type_WS);
void Update_Light_Loop_WS(void* self){auto* s=static_cast<Movie_Screen_WS*>(self);void* mode=*engine::modes::Manager_Field<void*,0x38>();auto& current=*engine::video::Field<game_stl::String,0x140a28ca0>();const char* light=engine::video::kLightLoopMovie;
auto clear=[&](){if(std::strcmp(current.c_str(),light)==0){Reset_Text_And_Flags_Entry(self);return;}if(std::strcmp(current.c_str(),s->Movie.c_str())==0)return;s->Playing=0;Resize_String_UA(&s->Movie,0,0);};
if(mode){
 // Signature from call sites 0x140305c6a and 0x140305d33: rcx mode only, AL predicate; slots 31 and 30.
 if(Slot_WS<std::uint8_t(*)(void*)>(mode,31)(mode) && !s->Force){if(s->Playing)clear();return;}
 mode=*engine::modes::Manager_Field<void*,0x38>();if(Slot_WS<std::uint8_t(*)(void*)>(mode,30)(mode) && s->Count>0){if(s->Playing)clear();return;}
}
if(!s->Playing && (s->FlagB2||s->FlagB3) && !*engine::video::Field<void*,0x140b30690>()){Play_Command_Bar_Hint_WL(self);return;}
if(!s->FlagB2 && !s->FlagB3){if(!s->Playing)return;if(s->Movie.Size==10 && std::memcmp(s->Movie.c_str(),"Light_Loop",10)==0){clear();return;}}else if(!s->Playing)return;
if(std::strcmp(current.c_str(),light)==0){auto alpha=static_cast<std::uint8_t>(_mm_cvttss_si32(_mm_set_ss(s->Alpha*255.0f)));float color[4];auto* source=static_cast<const float*>(::tiny::Field_Address<0x8>(s->ColorTarget));Copy_Float4(color,source);engine::graphics::Set_Color_Alpha(color,alpha>s->MinimumAlpha?alpha:s->MinimumAlpha);
 // Signature from call site 0x140305f89: rcx color target, rdx float4, result unused; slot 5.
 Slot_WS<void(*)(void*,const float*)>(s->ColorTarget,5)(s->ColorTarget,color);}}
REIMPL_REPLACE(0x140305c40,leaf::Update_Light_Loop_WS);
}

#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/statics/singletons.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/collision/collision_common.hpp"
namespace {
#define WS_FIELD(T,F,O) static_assert(offsetof(T,F)==O)
struct Unit_Type_WS {std::uint8_t Pad[0xa1];std::uint8_t Reveal;};WS_FIELD(Unit_Type_WS,Reveal,0xa1);
struct Unit_Info_WS {std::uint8_t Pad[8];DynamicVectorClass<void*> Members;std::uint8_t Pad20[0x58];float Range;std::uint8_t Pad7C[0x19];std::uint8_t Mark;};WS_FIELD(Unit_Info_WS,Members,8);WS_FIELD(Unit_Info_WS,Range,0x78);WS_FIELD(Unit_Info_WS,Mark,0x95);
struct Unit_Model_WS {std::uint8_t Pad[0xec];float Cap;};WS_FIELD(Unit_Model_WS,Cap,0xec);
struct Unit_WS {std::uint8_t Pad[0x38];std::uint8_t Signals[0x18];std::uint8_t Pad50[0x28];float Position[3];float Angles[3];std::uint8_t Pad90[0x18];Unit_Model_WS* Model;std::uint8_t PadB0[0x10];Unit_Info_WS* Info;std::uint8_t PadC8[0x1d0];Unit_Type_WS* Type;std::uint8_t Pad2A0[0x10];Unit_WS* Parent;std::uint8_t Pad2B8[0x7e];std::uint8_t Team;std::uint8_t Pad337[0x69];std::uint8_t Flags;};
WS_FIELD(Unit_WS,Signals,0x38);WS_FIELD(Unit_WS,Position,0x78);WS_FIELD(Unit_WS,Angles,0x84);WS_FIELD(Unit_WS,Model,0xa8);WS_FIELD(Unit_WS,Info,0xc0);WS_FIELD(Unit_WS,Type,0x298);WS_FIELD(Unit_WS,Parent,0x2b0);WS_FIELD(Unit_WS,Team,0x336);WS_FIELD(Unit_WS,Flags,0x3a0);
struct Unit_Owner_WS {std::uint8_t Pad[0x18];std::uint8_t Listener[0x10];Unit_WS* Object;};WS_FIELD(Unit_Owner_WS,Listener,0x18);WS_FIELD(Unit_Owner_WS,Object,0x28);
struct Movement_Query_WS {std::uint8_t Pad[0x18];void* Registry;};WS_FIELD(Movement_Query_WS,Registry,0x18);
struct Movement_WS {std::uint8_t Pad[0x38];std::uint32_t Ticket;std::uint8_t Pad3C[0x3c];std::uint32_t State,SourceId,TargetId;float SourceSpeed,TargetSpeed;float FirstPoint[2],FirstNormal[2],SecondPoint[2],SecondNormal[2];std::uint8_t PadAC[0x12];std::uint8_t Stopped;};
WS_FIELD(Movement_WS,Ticket,0x38);WS_FIELD(Movement_WS,State,0x78);WS_FIELD(Movement_WS,SourceId,0x7c);WS_FIELD(Movement_WS,TargetId,0x80);WS_FIELD(Movement_WS,SourceSpeed,0x84);WS_FIELD(Movement_WS,TargetSpeed,0x88);WS_FIELD(Movement_WS,FirstPoint,0x8c);WS_FIELD(Movement_WS,FirstNormal,0x94);WS_FIELD(Movement_WS,SecondPoint,0x9c);WS_FIELD(Movement_WS,SecondNormal,0xa4);WS_FIELD(Movement_WS,Stopped,0xbe);
}
namespace leaf {
void Attach_Revealed_Unit_WS(void* self,void* object){auto* owner=static_cast<Unit_Owner_WS*>(self);auto* source=owner->Object;auto* target=static_cast<Unit_WS*>(object);if(!source||!target||(source->Flags&2))return;auto* info=source->Info;if(!info||(target->Flags&2))return;if(info->Members.Vector){for(std::int32_t i=0;i<info->Members.ActiveCount;++i)if(info->Members.Vector[i]==object)return;}Dynamic_Vector_Add_Pointer(&info->Members,&object);(+[](void* receiver, void* linked) -> void { ::gameobject::Set_Linked_Object(static_cast<GameObjectClass*>(receiver), static_cast<GameObjectClass*>(linked)); })(target,source);Reveal_Unit_And_Team_VX(self,target,info);for(auto* parent=source->Parent;parent && parent->Team!=0xff;parent=parent->Parent){source=parent;auto* previous=info;info=parent->Info;info->Range=previous->Range>info->Range?previous->Range:info->Range;}for(std::int32_t i=0;i<static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);++i){void* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i);if(player)Notify_Owner_Visibility_VR(source,player);}if(target->Type->Reveal)info->Mark=1;Attach_Signal_If_Present_QP(statics::Signal_Generator(),target->Signals,owner->Listener,0x28);}
REIMPL_REPLACE(0x140430f30,leaf::Attach_Revealed_Unit_WS);
bool Update_Movement_Collision_WS(void* self){auto* s=static_cast<Movement_WS*>(self);reimpl::original<void(*)(void*)>(0x14067f080)(self);if(Check_Object_Pair_WH(self,0,0,0))return true;if(s->SourceId==0x3fffff||s->TargetId==0x3fffff){s->State=0;return true;}auto registry=[](){return (*engine::modes::Manager_Field<Movement_Query_WS*,0x38>())->Registry;};auto* source=static_cast<Unit_WS*>(collision::Find_Object_By_Id(registry(),s->SourceId));auto* target=static_cast<Unit_WS*>(collision::Find_Object_By_Id(registry(),s->TargetId));if(!source||!target){s->State=0;return true;}s->SourceSpeed=collision::Collision_Type_Speed(source->Type,source);bool related=reimpl::original<bool(*)(void*,void*)>(0x1405c8900)(target,source);if(related || static_cast<double>((target->Position[1]-s->FirstPoint[1])*s->FirstNormal[1]+(target->Position[0]-s->FirstPoint[0])*s->FirstNormal[0]) < -0.001){s->TargetSpeed=collision::Collision_Type_Speed(target->Type,target);}else if(!(static_cast<double>((target->Position[1]-s->SecondPoint[1])*s->SecondNormal[1]+(target->Position[0]-s->SecondPoint[0])*s->SecondNormal[0]) < -0.001)){s->TargetSpeed=0;s->Stopped=1;}else{s->TargetSpeed=Movement_Collision_Speed_PH(self,target,source);if(source->Model && s->TargetSpeed>source->Model->Cap*0.5f)s->TargetSpeed=source->Model->Cap*0.5f;}
// Signature from call site 0x14068232c: rcx source, edx=1, pointer result; slot 2.
void* behavior=Slot_WS<void*(*)(void*,std::uint32_t)>(source,2)(source,1);if(!behavior){s->State=9;return true;}float record[4]={};if(Copy_Unused_Ticket_Record_KT(self,source,reinterpret_cast<std::uint32_t*>(record))){
 // Signature from call site 0x140682368: rcx behavior, edx ticket, AL predicate; slot 56.
 if(!Slot_WS<bool(*)(void*,std::uint32_t)>(behavior,56)(behavior,s->Ticket)){s->State=8;return true;}}
if(record[2]!=0||record[3]!=0){float projection=record[2]*(target->Position[0]-record[0])+record[3]*(target->Position[1]-record[1]);if(!(static_cast<double>(projection)<-0.001)&&!related){s->TargetSpeed=0;s->Stopped=1;}}
float sx=source->Position[0],sy=source->Position[1],tx=target->Position[0],ty=target->Position[1];float a=collision::Collision_Object_Radius(source),b=collision::Collision_Object_Radius(target);float angle[2];Degrees_To_Cos_Sin_LB_Entry(source->Angles,angle);float length=foundation::Square_Root(angle[1]*angle[1]+angle[0]*angle[0]);if(length>0){float inverse=1.0f/length;angle[0]=angle[0]*inverse;angle[1]=angle[1]*inverse;}if(!((tx-sx)*angle[0]+angle[1]*(ty-sy)>-(b+a)))s->State=8;return true;}
REIMPL_REPLACE(0x140682170,leaf::Update_Movement_Collision_WS);
}

#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
namespace leaf {
void Load_Terrain_Effectiveness_WS(){(void)engine::ai::Load_Terrain_Effectiveness();}
REIMPL_REPLACE(0x1405f3160,leaf::Load_Terrain_Effectiveness_WS);
}

#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
namespace {
struct Lua_Args_WS {std::uint8_t Pad[0x10];void** First;void** Last;};WS_FIELD(Lua_Args_WS,First,0x10);WS_FIELD(Lua_Args_WS,Last,0x18);
struct Lua_Descriptor_WS {void* Unused;Lua_Descriptor_WS* Parent;};WS_FIELD(Lua_Descriptor_WS,Parent,8);
struct Lua_String_WS {std::uint8_t Pad[0x10];game_stl::String Text;};WS_FIELD(Lua_String_WS,Text,0x10);
struct Lua_Number_WS {std::uint8_t Pad[0x10];double Number;};WS_FIELD(Lua_Number_WS,Number,0x10);
struct Lua_Bool_WS {std::uint8_t Pad[0x10];std::uint8_t Value;};WS_FIELD(Lua_Bool_WS,Value,0x10);
struct GUI_Model_WS {std::uint8_t Pad[0xa4];std::uint32_t Kind;std::uint8_t PadA8[0x20];void* Model;};WS_FIELD(GUI_Model_WS,Kind,0xa4);WS_FIELD(GUI_Model_WS,Model,0xc8);
struct GUI_Model_Result_WS {void* Unused;GUI_Model_WS* Component;};WS_FIELD(GUI_Model_Result_WS,Component,8);
// Signatures from call sites 0x1406a7dd5,0x1406a7e3a,0x1406a7e0e and analogous sites: rcx only, descriptor result for slot 4, unused result for slots 0/1.
bool Lua_Is_WS(void* value,std::uintptr_t descriptor){if(!value)return false;auto* chain=Slot_WS<Lua_Descriptor_WS*(*)(void*)>(value,4)(value);while(chain){if(engine::lua::Type_Matches(chain,descriptor))return true;chain=chain->Parent;}return false;}
void Lua_Add_WS(void* value){Slot_WS<void(*)(void*)>(value,0)(value);}
void Lua_Release_WS(void* value){Slot_WS<void(*)(void*)>(value,1)(value);}
float Animation_Time_WS(){return static_cast<float>(static_cast<std::uint64_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()))/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());}
}
namespace leaf {
void* GUI_Component_Play_Anim_WS(void*,void* script,void* arguments){auto* args=static_cast<Lua_Args_WS*>(arguments);auto count=args->Last-args->First;auto error=[&](std::uintptr_t address){Script_Error_VR(script,reimpl::at<const char>(address));};if(count!=4){Script_Error_VR(script,"GUI_Component_Play_Anim -- invalid number of parameters.  Expected 4, got %d.",count);return nullptr;}
 void* first=args->First[0];if(!Lua_Is_WS(first,0x140a157d0)){error(0x1408bbeb0);return nullptr;}Lua_Add_WS(first);
 auto* result=reimpl::original<GUI_Model_Result_WS*(*)(const char*)>(0x140347b70)(static_cast<Lua_String_WS*>(first)->Text.c_str());
 if(!result||!result->Component){error(0x1408bbf00);Lua_Release_WS(first);return nullptr;}auto* component=result->Component;if(component->Kind){error(0x1408bbf40);Lua_Release_WS(first);return nullptr;}void* model=component->Model;if(!model){error(0x1408bbf78);Lua_Release_WS(first);return nullptr;}
 void* second=args->First[1];if(!Lua_Is_WS(second,0x140a157d0)){error(0x1408bbfa0);Lua_Release_WS(first);return nullptr;}Lua_Add_WS(second);
 void* third=args->First[2];if(!Lua_Is_WS(third,0x140a157c0)){error(0x1408bc000);Lua_Release_WS(second);Lua_Release_WS(first);return nullptr;}Lua_Add_WS(third);auto index=_mm_cvttsd_si32(_mm_set_sd(static_cast<Lua_Number_WS*>(third)->Number));
 void* fourth=args->First[3];if(!Lua_Is_WS(fourth,0x140a157b0)){error(0x1408bc050);Lua_Release_WS(third);Lua_Release_WS(second);Lua_Release_WS(first);return nullptr;}Lua_Add_WS(fourth);auto mode=static_cast<Lua_Bool_WS*>(fourth)->Value;std::uint32_t animation;void* table=*(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Model_Animation));
 // Signature from call site 0x1406a7fdb: rcx enum, rdx string member, r8 output; slot 4 returns AL.
 if(!Slot_WS<bool(*)(void*,game_stl::String*,std::uint32_t*)>(table,4)(table,&static_cast<Lua_String_WS*>(second)->Text,&animation))error(0x1408bc0a0);
 else{Set_Model_Animation_State_RO(model,animation,index,mode,0,1,Animation_Time_WS(),0);Set_Animation_Frame_Integer_ML(model,0,Animation_Time_WS());Update_Model_Animations_RS(model,Animation_Time_WS(),1);}
 Lua_Release_WS(fourth);Lua_Release_WS(third);Lua_Release_WS(second);Lua_Release_WS(first);return nullptr;
}
REIMPL_REPLACE(0x1406a7d70,leaf::GUI_Component_Play_Anim_WS);
}

#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
namespace {
struct Ability_Selection_WS {std::uint8_t Pad[0xa8];std::uint32_t Kind;};WS_FIELD(Ability_Selection_WS,Kind,0xa8);
struct Ability_GUI_WS {std::uint8_t Pad[0x2150];void* Argument;std::uint8_t Pad2158[8];Ability_Selection_WS* Selection;std::uint8_t Pad2168[0x10];std::int32_t Count;};WS_FIELD(Ability_GUI_WS,Argument,0x2150);WS_FIELD(Ability_GUI_WS,Selection,0x2160);WS_FIELD(Ability_GUI_WS,Count,0x2178);
struct Ability_Type_WS {std::uint8_t Pad[0x13];std::uint8_t Flag13,Flag14;};WS_FIELD(Ability_Type_WS,Flag13,0x13);WS_FIELD(Ability_Type_WS,Flag14,0x14);
}
namespace leaf {
std::uintptr_t Update_Ability_Widget_WS(void* self){auto* gui=static_cast<Ability_GUI_WS*>(self);void* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x5f));
 // Signature from call sites 0x1403e8920/0x1403e8a6d: rcx widget, dl hide; tail RAX passthrough. r8/r9 are volatile after preceding direct calls (rule 9).
 auto hide=[&](){return Slot_WS<std::uintptr_t(*)(void*,std::uint8_t,std::uintptr_t,std::uintptr_t)>(widget,15)(widget,1,0,0);};
 if(!gui->Selection||gui->Count>1)return hide();if(gui->Selection->Kind-0x79u>0x67u)return 0;void* selected=reinterpret_cast<void*>(leaf_c::Root_Slot(reinterpret_cast<leaf_c::ParentSlotNode*>(gui->Selection),0));if(!selected)return 0;auto* type=static_cast<Ability_Type_WS*>(GameObject_Get_Effective_Type_OV(selected));if(!type->Flag13&&!type->Flag14)return hide();
 // Select_Ability_Command_WC only reads the list and resets its separate
 // output pointer. Keep the single borrowed input alive across that reset.
 void* input=selected;
 DynamicVectorClass<void*> objects{};
 engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);
 objects.Vector=&input;objects.ActiveCount=objects.VectorMax=1;
 const char* text;auto command=static_cast<std::int32_t>(Select_Ability_Command_WC(self,&objects,&selected,gui->Argument,&text));Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(static_cast<std::intptr_t>(command)),2);
 // Signature from call sites 0x1403e899e/0x1403e89a8: rcx widget, edx hide flag, no result consumed; slot 15.
 if(command==-1)Slot_WS<void(*)(void*,std::uint8_t)>(widget,15)(widget,1);
 else{Slot_WS<void(*)(void*,std::uint32_t)>(widget,15)(widget,0);Set_Pointer_Slot_RX(widget,selected,0);Set_Pointer_Slot_RX(widget,gui->Argument,1);void* localized=Find_Localized_Text_UP(localization::Master_As<void>(),text);game_stl::WString label;Copy_Construct_WString(&label,localized);
 // Signature from call site 0x1403e89ff: rcx widget, rdx wstring, r8b=1,r9d=0; slot 41.
 Slot_WS<void(*)(void*,game_stl::WString*,std::uint8_t,std::uint32_t)>(widget,41)(widget,&label,1,0);game_stl::Tidy(&label);}
 return 0;
}
REIMPL_REPLACE(0x1403e8890,leaf::Update_Ability_Widget_WS);
}

#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
namespace {
struct Find_Data_WS {std::uint8_t Properties[0x2c];char Name[276];};WS_FIELD(Find_Data_WS,Name,0x2c);static_assert(sizeof(Find_Data_WS)==0x140);
struct Cursor_State_WS {std::uint8_t Pad[0x10a8];std::int32_t Index;};WS_FIELD(Cursor_State_WS,Index,0x10a8);
void Make_String_WS(game_stl::String& value,const char* text,std::size_t length,std::size_t capacity){value.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1));value.Size=length;value.Capacity=capacity;std::memcpy(value.Pointer,text,length);value.Pointer[length]=0;}
}
namespace leaf {
std::uint32_t Load_Goal_Functions_WS(void* self,std::uint8_t merge){
 if(!self)return 0;
 const std::string directory=".\\Data\\XML\\AI\\GoalFunctions\\";
 auto* archive=The_Archive_Manager();WIN32_FIND_DATAA found{};
 void* handle=engine_io::Find_First(*archive,(directory+"*.XML").c_str(),&found);
 if(handle==INVALID_HANDLE_VALUE)return 0;
 struct Search{void* Owner;void* Handle;~Search(){engine_io::Close_Search(Owner,Handle);}} search{archive,handle};bool success=true;
 do{if(found.cFileName[0]=='.'&&(found.cFileName[1]==0||(found.cFileName[1]=='.'&&found.cFileName[2]==0)))continue;
  // Cache identity uses the complete filename,before native strtok mutates it.
  const std::string path=directory+found.cFileName;
  auto* registry=engine::ai::Get_Data_Manager();
  if(merge&&Registry_File_Date_Matches_KZ(registry,&path))continue;
  const char* token=foundation::Tokenize(found.cFileName,".");if(!token){success=false;continue;}
  const std::string goal=token;
  if(!static_cast<std::uint8_t>(Load_Proposal_Properties_WK(self,&path,&goal,merge)))success=false;
  else Cache_File_Timestamp_QQ(registry,&path);
 }while(engine_io::Find_Next(archive,handle,&found));
 return success?1u:0u;
}
REIMPL_REPLACE(0x1405e6190,leaf::Load_Goal_Functions_WS);
std::uintptr_t Apply_Graphics_Options_WS(){auto cursor=[](){return engine::input::Get_Cursor_Manager();};auto previous=static_cast<Cursor_State_WS*>(cursor())->Index;Select_Cursor_PO(cursor(),1,1);Clamp_Graphics_Sliders_QI();
 auto set=[](std::uint32_t index,std::int32_t value){leaf::Set_Int32_Slot_FM(static_cast<void*>(&player_profile::Global()),static_cast<std::int32_t>(index),value);};
 auto check=[](std::uintptr_t address,std::size_t length,bool heap){game_stl::String key;if(heap)Make_String_WS(key,engine::ui::Advanced_Video_Options_Text(address),length,0x1f);else{game_stl::Construct_Empty(&key);std::memcpy(key.Buffer,engine::ui::Advanced_Video_Options_Text(address),length);key.Buffer[length]=0;key.Size=length;}auto value=engine::ui::Named_Checkbox_State_Bool(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Advanced_Video_Options().Id,&key);game_stl::Tidy(&key);return value;};
 set(5,check(0x140804518,0x14,true));set(4,check(0x140804530,0x10,true));set(6,check(0x140804548,9,false));
 auto slider=[](std::uintptr_t address,std::size_t length,bool assign){game_stl::String key;if(assign){game_stl::Construct_Empty(&key);Assign_String_TA(&key,engine::ui::Advanced_Video_Options_Text(address),length);}else Make_String_WS(key,engine::ui::Advanced_Video_Options_Text(address),length,0x1f);float value=Find_Float_Field_By_Id_And_Key(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Advanced_Video_Options().Id,reinterpret_cast<std::string*>(&key));game_stl::Tidy(&key);return value;};
 auto truncate=[](float v){return _mm_cvttss_si32(_mm_set_ss(v));};auto rounded=[&](float v){float offset=(1.0f-0.0f)/(100.0f*2.0f);float scale=100.0f/(1.0f-0.0f);return static_cast<float>(truncate((offset+(v-0.0f))*scale))/scale;};
 float particle=rounded(slider(0x140804468,0x1a,false));set(7,truncate(((1.0f-0.4f)*particle+0.4f)*100.0f));set(8,truncate(rounded(slider(0x140804488,0x16,false))*100.0f));set(0,static_cast<std::int32_t>(2u-static_cast<std::uint32_t>(truncate(slider(0x140804448,0x1d,false)*2.0f+0.5f))));set(1,truncate(slider(0x1408044b8,0x18,false)*3.0f+0.5f));set(2,truncate(slider(0x1408044a0,0x17,true)*2.0f+0.5f));set(9,truncate(slider(0x1408044d8,0x18,true)*3.0f+0.5f));float environment=slider(0x1408044f8,0x1d,true);environment=leaf::Quantize_Between_Steps_HG(environment,0,1,100);set(10,truncate(environment*100.0f));player_profile::Global().PlayerProfileClass::Save();::tiny::Set_Dword_Field<0x1f0>(engine::modes::Manager_Field<void,0x0>(),2);Apply_Graphics_Detail_WB();Set_Video_Options_Dirty_CW(0);return Select_Cursor_PO(cursor(),previous,1);
}
REIMPL_REPLACE(0x140080950,leaf::Apply_Graphics_Options_WS);
}

#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
namespace {
struct Mode_Story_WS {std::uint8_t Pad[0xa0];std::uint8_t Story[8];};WS_FIELD(Mode_Story_WS,Story,0xa0);
}
namespace leaf {
void Close_Story_Dialog_WS(){if(!*reimpl::at<std::uint8_t>(0x140a62320))return;Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Story_Summary().Dialog,1);engine::ui::Story_Summary().Dialog=-1;auto& records=engine::story::Dialog_Records_State();
 for(auto i=records.Count-1;i>=0;--i) {
     if(records.Data[i].Flags[2]&&records.Data[i].Flags[1])engine::story::Remove_Dialog_Record(i);
 }
 engine::ui::Story_Summary()={};
 if(!audio::Speech_Completion_Flag()){Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),1);audio::Reset_Speech_Conversation();audio::Cancel_SFX_Conversation(audio::SFX_Conversation_Field<void,0x10>());}
 if(!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())){void* mode=*engine::modes::Manager_Field<void*,0x38>();auto kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
 // Signature from call site 0x140107b05: rcx mode only, EAX kind; slot 28.
 if(mode){kind=Slot_WS<std::int32_t(*)(void*)>(mode,28)(mode);mode=*engine::modes::Manager_Field<void*,0x38>();}if(!kind)Decrement_Pause_Count_BT(engine::modes::Manager_Field<void,0x0>(),1);else if(mode){
 // Signature from call site 0x140107b2e: rcx mode only, no result read; slot 8.
 Slot_WS<void(*)(void*)>(mode,8)(mode);}}
 Reset_Text_And_Flags_Entry(engine::ui::Command_Bar_At<void,0x140b27f60>());Post_Generic_Story_Trigger_UR((*engine::modes::Manager_Field<Mode_Story_WS*,0x38>())->Story,"close_story_dialog");*reimpl::at<std::uint8_t>(0x140a62320)=0;
}
REIMPL_REPLACE(0x140107900,leaf::Close_Story_Dialog_WS);
}

#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
namespace {
struct Path_Point_WS {float X,Y,Z;};static_assert(sizeof(Path_Point_WS)==12);
struct Formation_Unit_WS {std::uint8_t Pad[0x50];std::uint32_t Id;std::uint8_t Pad54[0x54];void* Model;};WS_FIELD(Formation_Unit_WS,Id,0x50);WS_FIELD(Formation_Unit_WS,Model,0xa8);
struct Formation_WS {game_stl::Vector<void*> Units;std::uint8_t Pad18[0x40];std::uint8_t Path[0x60];game_stl::Vector<Path_Point_WS> Points;game_stl::Vector<std::uint32_t> Indices;std::uint8_t PadE8[0x130];std::int32_t Status;};WS_FIELD(Formation_WS,Path,0x58);WS_FIELD(Formation_WS,Points,0xb8);WS_FIELD(Formation_WS,Indices,0xd0);WS_FIELD(Formation_WS,Status,0x218);
struct Unit_Delay_WS {std::uint32_t Id;float Delay;};static_assert(sizeof(Unit_Delay_WS)==8);
Path_Point_WS* Formation_Point_WS(Formation_WS* self,std::uint32_t index){return index<self->Points.size()?self->Points.First+index:reimpl::at<Path_Point_WS>(0x140b2f110);}
}
namespace leaf {
float Compute_Formation_Delays_WS(void* self,void* output){auto* s=static_cast<Formation_WS*>(self);auto pointCount=static_cast<std::uint32_t>(s->Points.size());if(s->Status!=1||!pointCount)return 0;auto count=s->Indices.size();if(!static_cast<std::int32_t>(count))return 0;auto last=static_cast<std::uint32_t>(count)-1;auto previous=last<count?s->Indices.First[last]:0;game_stl::Vector<void*> units;Copy_Construct_Pointer_Vector_JL(&units,self);
 std::uint32_t minimum=0,i=0;for(;pointCount>=4&&i<pointCount-3;i+=4){if(Formation_Point_WS(s,minimum)->X>Formation_Point_WS(s,i)->X)minimum=i;for(auto j=i+1;j<=i+3;++j)if(Formation_Point_WS(s,minimum)->X>Formation_Point_WS(s,j)->X)minimum=j;}for(;i<pointCount;++i)if(Formation_Point_WS(s,minimum)->X>Formation_Point_WS(s,i)->X)minimum=i;
 float span=(Formation_Point_WS(s,0)->X-Formation_Point_WS(s,minimum)->X)*0.5f;
 const auto unitCount=units.size();
 {
     engine::modes::Formation_Sample sample(minimum);
     Sort_Pointers_By_Callback_VP(units.First,units.Last,unitCount,
         reimpl::original<bool(*)(const void*,const void*)>(0x14041fc90));
 }
 float length=Compute_Path_Length_BU(s->Path),spacing=0,maximum=0;auto currentIndex=previous;
 for(std::uint32_t unitIndex=0;unitIndex<unitCount;++unitIndex){auto* unit=static_cast<Formation_Unit_WS*>(units.First[unitIndex]);Path_Point_WS record;Record12_Copy_At_Index_Or_Zero(unit->Model,&record,currentIndex);float position=(record.X+length)-span;float nonnegative=0.0f>position?0.0f:position;auto step=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(nonnegative/ engine::pathfinding::Path_Sample_Interval())));if(step>last)step=last;auto candidate=step<s->Indices.size()?s->Indices.First[step]:0;float delay=record.X;
 if(Formation_Point_WS(s,currentIndex)->X>Formation_Point_WS(s,candidate)->X){if(unitIndex){auto* prior=static_cast<Formation_Unit_WS*>(units.First[unitIndex-1]);Path_Point_WS before,after;Record12_Copy_At_Index_Or_Zero(prior->Model,&before,previous);Record12_Copy_At_Index_Or_Zero(unit->Model,&after,candidate);spacing=before.X-after.X;float a=GameObject_Get_Bounds_Radius_OV(prior);float b=GameObject_Get_Bounds_Radius_OV(unit);record=after;spacing=spacing-(a+b);spacing=spacing>0.0f?spacing:0.0f;delay=after.X;}currentIndex=candidate;previous=candidate;}
 delay=delay+spacing;auto absolute=foundation::Absolute;if(static_cast<float>(absolute(delay))>maximum)maximum=static_cast<float>(absolute(delay));Unit_Delay_WS value{unit->Id,delay};std::uint64_t result[2];Insert_Integer_Dword_QK(output,result,&value);
 }
 game_stl::Free_Storage(&units);return maximum;
}
REIMPL_REPLACE(0x140411c40,leaf::Compute_Formation_Delays_WS);
}

#include "game/leaf/leaf_ix/leaf_api_ix.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
namespace {
struct Neighbors_WS {game_stl::Vector<void*> Units;std::uint8_t Map[0x40];};WS_FIELD(Neighbors_WS,Map,0x18);
struct Neighbor_Model_WS {std::uint8_t Pad[0x12c];Path_Point_WS Position;};WS_FIELD(Neighbor_Model_WS,Position,0x12c);
struct Neighbor_Record_WS {std::uint32_t Id;std::uint32_t Pad;game_stl::Vector<std::uint64_t> Units;};WS_FIELD(Neighbor_Record_WS,Units,8);
}
namespace leaf {
void Build_Formation_Neighbors_WS(void* self){auto* s=static_cast<Neighbors_WS*>(self);Clear_Formation_Path_Map_KY(s->Map);game_stl::Vector<void*> units{};if(s->Units.First!=s->Units.Last){auto bytes=static_cast<std::uint64_t>(s->Units.Last-s->Units.First)*8;if(bytes/8>0x1fffffffffffffff)Throw_Bad_Array_New_Length_Entry();units.First=static_cast<void**>(game_stl::Allocate_Bytes(bytes));units.Last=units.End=units.First+bytes/8;std::memmove(units.First,s->Units.First,bytes);}
 std::uint32_t index=0;if(static_cast<std::int32_t>(s->Units.size()))do{if(index<s->Units.size()){auto* unit=static_cast<Formation_Unit_WS*>(s->Units.First[index]);if(unit&&unit->Model){Path_Point_WS record;auto* point=static_cast<Path_Point_WS*>(Record12_Copy_Current_Or_Default_Entry(unit->Model,&record));auto* model=static_cast<Neighbor_Model_WS*>(unit->Model);auto* center=foundation::Formation_Neighbor_Center();center[2]=point->Z+model->Position.Z;center[1]=point->Y+model->Position.Y;center[0]=point->X+model->Position.X;auto count=units.size();Sort_Pointers_By_Callback_VP(units.First,units.Last,count,foundation::Compare_Formation_Neighbor_Distance);game_stl::Vector<std::uint64_t> neighbors{};auto limit=static_cast<std::uint32_t>(count)-1;if(limit>8)limit=8;
 auto append=[&](void* object){std::uint64_t value=reinterpret_cast<std::uint64_t>(object);if(neighbors.Last==neighbors.End)Insert_Qword_Vector_TB(&neighbors,neighbors.Last,&value);else *neighbors.Last++=value;};
 if(count)for(std::uint32_t i=0;i<count;++i){if(units.First[i]!=unit)append(units.First[i]);if(neighbors.size()>=4)break;}
 for(auto i=count;i&&neighbors.size()<limit;){void* candidate=units.First[--i];if(candidate==unit)continue;bool seen=false;for(auto* p=neighbors.First;p!=neighbors.Last;++p)if(*p==reinterpret_cast<std::uintptr_t>(candidate)){seen=true;break;}if(!seen)append(candidate);}
 Neighbor_Record_WS value;value.Id=unit->Id;value.Units={};if(neighbors.First!=neighbors.Last){auto n=neighbors.size();value.Units.First=static_cast<std::uint64_t*>(Allocate_Count_Qwords_IY(&value.Units,n));value.Units.Last=value.Units.End=value.Units.First+n;std::memmove(value.Units.First,neighbors.First,n*8);}std::uint64_t result[2];Insert_Pointer_Vector_LS(s->Map,result,&value);game_stl::Free_Storage(&value.Units);game_stl::Free_Storage(&neighbors);
 }}++index;}while(index<static_cast<std::uint32_t>(s->Units.size()));game_stl::Free_Storage(&units);
}
REIMPL_REPLACE(0x1404149b0,leaf::Build_Formation_Neighbors_WS);
}

#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
namespace {
struct Evaluation_Bindings_WS {void* Vtable;std::uint8_t Map[0x40];void* Value;std::uint32_t Flags;std::uint32_t Pad54;void* Context;std::uint32_t* First;std::uint32_t* Last;std::uint64_t State;};WS_FIELD(Evaluation_Bindings_WS,Value,0x48);WS_FIELD(Evaluation_Bindings_WS,Flags,0x50);WS_FIELD(Evaluation_Bindings_WS,Context,0x58);WS_FIELD(Evaluation_Bindings_WS,First,0x60);WS_FIELD(Evaluation_Bindings_WS,Last,0x68);WS_FIELD(Evaluation_Bindings_WS,State,0x70);static_assert(sizeof(Evaluation_Bindings_WS)==0x78);
struct Evaluation_Type_WS {std::uint8_t Pad[0x98];void* Type;};WS_FIELD(Evaluation_Type_WS,Type,0x98);
struct Evaluation_Context_WS {std::uint8_t Pad[0x40];void* Source;};WS_FIELD(Evaluation_Context_WS,Source,0x40);
struct Evaluation_Request_WS {std::uint8_t Pad[0x58];Evaluation_Context_WS* Context;};WS_FIELD(Evaluation_Request_WS,Context,0x58);
struct TLS_Epoch_WS {std::uint8_t Pad[0xd4];std::int32_t Epoch;};WS_FIELD(TLS_Epoch_WS,Epoch,0xd4);
void Initialize_Selector_WS(std::uintptr_t vectorAddress,std::uintptr_t guardAddress,std::uintptr_t destructor,std::uintptr_t value,TLS_Epoch_WS* tls){auto* guard=reimpl::at<std::int32_t>(guardAddress);if(*guard>tls->Epoch){reimpl::call<void>(0x14076a054,guard);if(*guard==-1){reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(destructor));reimpl::call<void>(0x140769ff4,guard);}}auto* vector=reimpl::at<game_stl::Vector<std::uint32_t>>(vectorAddress);vector->Last=vector->First;if(vector->Last==vector->End)leaf::Insert_Dword_Reallocate_TA(vector,vector->Last,reinterpret_cast<std::uint32_t*>(&engine::ai::Perception_Token_Slot(value)));else *vector->Last++=*reinterpret_cast<std::uint32_t*>(&engine::ai::Perception_Token_Slot(value));}
}
namespace leaf {
std::uint8_t Evaluate_Normalized_By_Type_WS(void* self,void* context,double* output){auto* s=static_cast<Evaluation_Type_WS*>(self);if(!s->Type)return 0;auto* request=static_cast<Evaluation_Request_WS*>(context);if(!request->Context->Source)return 0;
 // Signatures from call sites 0x14065b053/0x14065b068: rcx source only -> pointer, rcx type and edx=3 -> pointer; slots 8/2.
 auto* items=Slot_WS<game_stl::Vector<void*>*(*)(void*)>(request->Context->Source,8)(request->Context->Source);void* token=Slot_WS<void*(*)(void*,std::uint32_t)>(s->Type,2)(s->Type,3);auto** slots=reinterpret_cast<TLS_Epoch_WS**>(__readgsqword(0x58));auto* tls=slots[*reimpl::at<std::uint32_t>(0x140b3b9a0)];Initialize_Selector_WS(0x140b39b10,0x140b39b28,0x1407f6500,0x140a43c88,tls);Initialize_Selector_WS(0x140b39b30,0x140b39b48,0x1407f68a0,0x140a43d10,tls);
 auto setup=[&](Evaluation_Bindings_WS& binding,std::uintptr_t selector){Construct_Perception_Bindings_QF(&binding);binding.Context=request->Context;auto* vector=reimpl::at<game_stl::Vector<std::uint32_t>>(selector);binding.First=vector->First;binding.Last=vector->Last;binding.State=0;};Evaluation_Bindings_WS first;setup(first,0x140b39b10);auto index=gameobject::Planetary_Index(token);
 // Signatures from call sites 0x14065b197/0x14065b2c1: rcx item -> evaluator, slot 5; evaluation sites 0x14065b1ba/0x14065b22a/0x14065b2d6: rcx evaluator,rdx bindings,r8 double output, AL, slot 1.
 auto evaluator=[](void* item){return Slot_WS<void*(*)(void*)>(item,5)(item);};auto evaluate=[](void* item,Evaluation_Bindings_WS* bindings,double* value){return Slot_WS<bool(*)(void*,void*,double*)>(item,1)(item,bindings,value);};void* selected=evaluator(items->First[index]);double value=0;if(!evaluate(selected,&first,&value)){Destroy_Perception_Bindings_VT(&first);return 0;}bool positive=value>0;Evaluation_Bindings_WS second;setup(second,0x140b39b30);bool success=evaluate(selected,&second,output);double maximum=0;
 if(success){for(std::uint32_t i=0;i<items->size();++i){Evaluation_Bindings_WS temporary;setup(temporary,0x140b39b10);Assign_Perception_Bindings_QF(&first,&temporary);first.Context=temporary.Context;first.First=temporary.First;first.Last=temporary.Last;first.State=temporary.State;Destroy_Perception_Bindings_VT(&temporary);if(!evaluate(evaluator(items->First[i]),&first,&value)){success=false;break;}if((value>0&&positive)||(value<=0&&!positive)){void* item=items->First[i];
 // Signature from call sites 0x14065b30d/0x14065b319: rcx item only, pointer result; slot 6.
 void* object=Slot_WS<void*(*)(void*)>(item,6)(item);auto* other=static_cast<Scale_Object_WS*>(Slot_WS<void*(*)(void*)>(item,6)(item));double number=Int_From_Owner_Or_Object_Sub(other->Type,object);if(!(maximum>number))maximum=number;}}
 if(success)*output=maximum!=0?*output/maximum:0;}
 Destroy_Perception_Bindings_VT(&second);Destroy_Perception_Bindings_VT(&first);return success?1:0;
}
REIMPL_REPLACE(0x14065b000,leaf::Evaluate_Normalized_By_Type_WS);
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_cz/leaf_api_cz.hpp"
namespace {
struct Invulnerable_Type_WS {std::uint8_t Pad[0xf8];game_stl::String Name;std::uint8_t Pad118[0x1530];std::uint64_t Categories;std::uint8_t Pad1650[0x8e0];std::int32_t Duration;float Radius;std::int32_t Limit;std::uint8_t Pad1F3C[0xc];void* Effect;std::uint64_t Mask;};WS_FIELD(Invulnerable_Type_WS,Name,0xf8);WS_FIELD(Invulnerable_Type_WS,Categories,0x1648);WS_FIELD(Invulnerable_Type_WS,Duration,0x1f30);WS_FIELD(Invulnerable_Type_WS,Radius,0x1f34);WS_FIELD(Invulnerable_Type_WS,Limit,0x1f38);WS_FIELD(Invulnerable_Type_WS,Effect,0x1f48);WS_FIELD(Invulnerable_Type_WS,Mask,0x1f50);
struct Invulnerable_Link_WS {void* Unused;void* Object;};WS_FIELD(Invulnerable_Link_WS,Object,8);
struct Invulnerable_Object_WS {std::uint8_t Pad[0x58];std::int32_t Owner;std::uint8_t Pad5C[0x1c];Path_Point_WS Position;std::uint8_t Pad84[0x64];Invulnerable_Link_WS* Link;std::uint8_t PadF0[0x1a8];Invulnerable_Type_WS* Type;std::uint8_t Pad2A0[0xdd];std::uint8_t Behavior;};WS_FIELD(Invulnerable_Object_WS,Owner,0x58);WS_FIELD(Invulnerable_Object_WS,Position,0x78);WS_FIELD(Invulnerable_Object_WS,Link,0xe8);WS_FIELD(Invulnerable_Object_WS,Type,0x298);WS_FIELD(Invulnerable_Object_WS,Behavior,0x37d);
struct Invulnerable_Owner_WS {std::uint8_t Pad[0x28];Invulnerable_Object_WS* Object;};WS_FIELD(Invulnerable_Owner_WS,Object,0x28);
struct Player_Index_WS {std::uint8_t Pad[0x4c];std::int32_t Index;};WS_FIELD(Player_Index_WS,Index,0x4c);
struct Radius_Mode_WS {std::uint8_t Pad[0x18];void* Tree;};WS_FIELD(Radius_Mode_WS,Tree,0x18);
void Free_Dynamic_WS(DynamicVectorClass<void*>& v){if(!v.Vector)return;if(v.IsAllocated){auto heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,v.Vector);}else game_stl::Game_Delete(v.Vector,0);}
}
namespace leaf {
void Apply_Invulnerability_WS(void* self,void* type){if(!type||!leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),8,-1))return;auto* owner=static_cast<Invulnerable_Owner_WS*>(self);auto* t=static_cast<Invulnerable_Type_WS*>(type);auto* source=owner->Object;if(!source||source->Type!=t||!source->Link||t->Limit<1)return;auto* linked=static_cast<Invulnerable_Object_WS*>(source->Link->Object);auto player=source->Owner;auto duration=t->Duration;Path_Point_WS position=source->Position;if(!linked)return;std::int32_t applied=0;
 auto apply=[&](Invulnerable_Object_WS* object){if(object->Behavior==0xff){game_stl::String name;game_stl::Construct_Empty(&name);std::memcpy(name.Buffer,"INVULNERABLE\000",13);name.Size=12;void* behavior=Create_Named_Behavior_NL(&name);game_stl::Tidy(&name);Attach_Behavior_PU(object,behavior,0);}
 // Signature from call sites 0x1404cc1ca/0x1404cc5ef: rcx object,edx=0x4b,pointer result; slot 2.
 void* behavior=Slot_WS<void*(*)(void*,std::uint32_t)>(object,2)(object,0x4b);if(behavior){Add_Positive_Delta_To_Child_Int(behavior,duration);if(t->Effect)reimpl::original<std::uintptr_t(*)(void*,void*,std::uintptr_t,std::uintptr_t)>(0x140630d90)(behavior,t->Effect,0,0);}Debug_Printf("%s is now invulnerable\012",object->Type->Name.c_str());};
 if(Relate_Flag_Owner_Pair_Entry(linked,static_cast<std::uint32_t>(player),0)==1){apply(linked);applied=1;}if(applied>=t->Limit)return;float radius=t->Radius;if(!(radius>0))return;DynamicVectorClass<void*> players;engine::players::Install_Player_Vector(&players,0x1408159c8);auto heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();players.Vector=static_cast<void**>((*reimpl::at<void*(*)(void*,std::uint32_t,std::uint64_t)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,0x40));players.ActiveCount=0;players.VectorMax=8;players.IsAllocated=-1;reimpl::original<void(*)(void*,std::int32_t,void*)>(0x140294750)(::players::Primary_Field<void>(),player,&players);void* ownPlayer=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),owner->Object->Owner);Dynamic_Vector_Add_Pointer(&players,&ownPlayer);
 bool complete=false;for(std::int32_t i=0;i<players.ActiveCount&&!complete;++i){Path_Point_WS query=position;void* result=Query_Radius_Objects_VY((*engine::modes::Manager_Field<Radius_Mode_WS*,0x38>())->Tree,-1,static_cast<Player_Index_WS*>(players.Vector[i])->Index,&query.X,radius,1000,1);if(!result)continue;DynamicVectorClass<void*> objects;Copy_Pointer_Vector_BS(&objects,result);for(std::int32_t j=0;j<objects.ActiveCount;++j){auto* object=static_cast<Invulnerable_Object_WS*>(objects.Vector[j]);if(!object||object==linked||!(object->Type->Categories&owner->Object->Type->Mask))continue;apply(object);if(++applied>=t->Limit){complete=true;break;}}Free_Dynamic_WS(objects);}engine::players::Install_Player_Vector(&players,0x1408159c8);Free_Dynamic_WS(players);
}
REIMPL_REPLACE(0x1404cc010,leaf::Apply_Invulnerability_WS);
}

#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
namespace {
struct Galactic_Player_WS {std::uint8_t Pad[0x360];void* AI;std::uint8_t Pad368[0x110];std::int32_t PerceptionId;};WS_FIELD(Galactic_Player_WS,AI,0x360);WS_FIELD(Galactic_Player_WS,PerceptionId,0x478);
struct AI_Name_WS {std::uint8_t Pad[0x30];game_stl::String* Name;};WS_FIELD(AI_Name_WS,Name,0x30);
struct AI_Context_WS {std::uint8_t Pad[0x28];void* Owner;};WS_FIELD(AI_Context_WS,Owner,0x28);
struct AI_Child_WS {
    std::uint8_t Pad[0x38];
    AI_Context_WS* Context;
    std::uint8_t Pad40[0x29];
    std::uint8_t Initialized;
};
WS_FIELD(AI_Child_WS,Context,0x38);
WS_FIELD(AI_Child_WS,Initialized,0x69);
struct Campaign_Mode_WS {std::uint8_t Pad[0xb8];void* Planet;};WS_FIELD(Campaign_Mode_WS,Planet,0xb8);
struct Campaign_Planet_WS {std::uint8_t Pad[0x354];std::int32_t Id;};WS_FIELD(Campaign_Planet_WS,Id,0x354);
struct Context_Map_WS {std::uint8_t Flags;std::uint8_t Pad1[3];float Load;game_stl::ListNode* Head;std::uint64_t Size;game_stl::Vector<game_stl::ListNode*> Buckets;std::uint64_t Mask,Count;};WS_FIELD(Context_Map_WS,Head,8);WS_FIELD(Context_Map_WS,Buckets,0x18);WS_FIELD(Context_Map_WS,Mask,0x30);static_assert(sizeof(Context_Map_WS)==0x40);
struct Galactic_Context_WS {Context_Map_WS Map;void* Context;std::uint64_t Reserved;void* Player;};WS_FIELD(Galactic_Context_WS,Context,0x40);WS_FIELD(Galactic_Context_WS,Player,0x50);static_assert(sizeof(Galactic_Context_WS)==0x58);
struct Perception_Function_WS {std::uint8_t Pad[0x20];game_stl::String Name;};WS_FIELD(Perception_Function_WS,Name,0x20);
struct Lua_Result_WS {std::uint8_t Pad[0x10];game_stl::Vector<void*> Values;};WS_FIELD(Lua_Result_WS,Values,0x10);
struct Lua_Number_Result_WS {void* Vtable;std::uint32_t References;std::uint32_t PadC;double Value;};WS_FIELD(Lua_Number_Result_WS,References,8);WS_FIELD(Lua_Number_Result_WS,Value,0x10);
}
namespace leaf {
void* Evaluate_In_Galactic_Context_WS(void*,void* script,void* arguments){if(!leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),*engine::modes::Manager_Field<void*,0x38>())){Lua_Warning_WA(script,"Evaluate_In_Galactic_Context: This function may only be used in tactical games spawned from campaign mode.");return nullptr;}auto* args=static_cast<Lua_Args_WS*>(arguments);auto count=args->Last-args->First;if(count!=2){Script_Error_VR(script,"Evaluate_In_Galactic_Context: Invalid number of parameters.  Expected 2, got %d.",count);return nullptr;}void* first=args->First[0];if(!Lua_Is_WS(first,0x140a157d0)){Script_Error_VR(script,"Evaluate_In_Galactic_Context: Invalid parameter type for parameter 1. Expected string.");return nullptr;}
 // Signature from call site 0x14069e28d: imported Get_Managed_Object, rcx manager dereferenced through import 0x1407fd688 (ThePerceptionFunctionManagerPtr), rdx string, pointer result.
 auto* function=static_cast<Perception_Function_WS*>(engine::ai::Get_Perception_Function(engine::ai::Perception_Manager_Slot(),&static_cast<Lua_String_WS*>(first)->Text));if(!function){Script_Error_VR(script,"Evaluate_In_Galactic_Context: Unrecognised perception function %s.",static_cast<Lua_String_WS*>(first)->Text.c_str());return nullptr;}
 void* value=args->First[1];void* wrapper=nullptr;if(value){Lua_Add_WS(value);if(Lua_Is_WS(value,0x140a44260)){Lua_Add_WS(value);wrapper=value;}Lua_Release_WS(value);}if(!wrapper){Script_Error_VR(script,"Evaluate_In_Galactic_Context: Invalid parameter type for parameter 2.  Expected player object.");return nullptr;}
 auto getPlayer=[&](){return static_cast<Galactic_Player_WS*>(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(wrapper)));};
 auto* player=getPlayer();
 if(!player || !player->AI) {Lua_Release_WS(wrapper);return nullptr;}
 void* ai=player->AI;
 auto* child=static_cast<AI_Child_WS*>(Find_Current_Global_Child_ST(ai,0));
 if(!child){auto* name=static_cast<AI_Name_WS*>(ai)->Name;game_stl::String copy;if(name->Size<16){std::memcpy(copy.Buffer,name->c_str(),16);copy.Size=name->Size;copy.Capacity=15;}else{copy.Capacity=name->Size|15;if(copy.Capacity>0x7fffffffffffffff)copy.Capacity=0x7fffffffffffffff;copy.Size=name->Size;copy.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(copy.Capacity+1));std::memmove(copy.Pointer,name->c_str(),name->Size+1);}Script_Error_VR(script,"Evaluate_In_Galactic_Context: AI player %s has no galactic AI.",copy.c_str());game_stl::Tidy(&copy);Lua_Release_WS(wrapper);return nullptr;}
 // Tactical-only players may have a galactic manager but no evaluators.
 // As in Lua_Evaluate_Perception_WW, leave the result absent until it is ready.
 if(!child->Initialized || !child->Context) {Lua_Release_WS(wrapper);return nullptr;}
 auto* context=child->Context;Galactic_Context_WS binding;binding.Map.Flags=0;binding.Map.Size=0;auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x20));head->Next=head;head->Prev=head;binding.Map.Head=head;binding.Map.Mask=7;binding.Map.Count=8;binding.Map.Load=1;binding.Map.Buckets.First=static_cast<game_stl::ListNode**>(game_stl::Game_New(0x80));binding.Map.Buckets.Last=binding.Map.Buckets.End=binding.Map.Buckets.First+16;for(auto* p=binding.Map.Buckets.First;p!=binding.Map.Buckets.Last;++p)*p=head;binding.Context=context;binding.Reserved=0;binding.Player=nullptr;
 Insert_Evaluator_Alias_QQ(&binding,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c4c>(),getPlayer()->PerceptionId);if(Owner_Index_Lookup_Field30(context->Owner)){auto* player=static_cast<Galactic_Player_WS*>(Owner_Index_Lookup_Field30(context->Owner));Insert_Evaluator_Alias_QQ(&binding,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c50>(),player->PerceptionId);}if(auto* player=static_cast<Galactic_Player_WS*>(First_Flagged62_Element_Entry(::players::Primary_Field<void>())))Insert_Evaluator_Alias_QQ(&binding,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c5c>(),player->PerceptionId);
 void* result=nullptr;if(auto* next=static_cast<std::int32_t*>(Next_Mode_Record_PA(engine::modes::Manager_Field<void,0x0>()))){auto* campaign=static_cast<Campaign_Mode_WS*>(reimpl::original<void*(*)(void*,void*,std::int32_t)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),*engine::modes::Manager_Field<void*,0x38>(),*next));Insert_Evaluator_Alias_QQ(&binding,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),static_cast<Campaign_Planet_WS*>(campaign->Planet)->Id);binding.Player=getPlayer();double number=0;
 // Signature from call site 0x14069e5e1: imported PerceptionFunctionClass::Evaluate(rcx function,rdx context,r8 double output), AL.
 if(!engine::ai::Evaluate_Perception(function,&binding,&number))Script_Error_VR(script,"Evaluate_Perception: Error evaluating perception function %s.",function->Name.c_str());else{auto* numberValue=static_cast<Lua_Number_Result_WS*>(game_stl::Game_New(0x18));if(numberValue){numberValue->References=0;engine::lua::Initialize_Number_Header(numberValue);numberValue->Value=number;result=reinterpret_cast<void*>(luascript::Alloc_Lua_Table());Lua_Add_WS(numberValue);auto* table=static_cast<Lua_Result_WS*>(result);if(table->Values.Last==table->Values.End)Insert_Ref_Vector_TB(&table->Values,table->Values.Last,&numberValue);else{*table->Values.Last=numberValue;Lua_Add_WS(numberValue);++table->Values.Last;}Lua_Release_WS(numberValue);}}}
 foundation::Destroy_Trivial_Hash_Map32(&binding);Lua_Release_WS(wrapper);return result;
}
REIMPL_REPLACE(0x14069e1b0,leaf::Evaluate_In_Galactic_Context_WS);
}

#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
namespace {
struct Search_Edge_WS {std::uint32_t Index;std::uint32_t Padding;void* Scale;};WS_FIELD(Search_Edge_WS,Scale,8);static_assert(sizeof(Search_Edge_WS)==16);
struct Search_Node_WS {Unit_WS* Object;Search_Edge_WS* First;Search_Edge_WS* Last;};WS_FIELD(Search_Node_WS,First,8);WS_FIELD(Search_Node_WS,Last,0x10);
struct Search_Path_WS {Unit_WS* Object;Search_Path_WS* Parent;std::uint32_t Index;std::uint32_t Pad;};WS_FIELD(Search_Path_WS,Parent,8);WS_FIELD(Search_Path_WS,Index,0x10);static_assert(sizeof(Search_Path_WS)==24);
struct Search_Queue_Record_WS {Search_Path_WS* Path;float Distance,Estimate;std::uint32_t Depth;std::uint32_t Pad;};WS_FIELD(Search_Queue_Record_WS,Distance,8);WS_FIELD(Search_Queue_Record_WS,Estimate,0xc);WS_FIELD(Search_Queue_Record_WS,Depth,0x10);static_assert(sizeof(Search_Queue_Record_WS)==24);
struct Search_Parameters_WS {void* Context;Unit_WS* Source;Unit_WS* Target;std::uint64_t Other;};static_assert(sizeof(Search_Parameters_WS)==32);
struct Search_WS {foundation::IdentityMap Map;game_stl::Vector<Search_Node_WS*> Nodes;game_stl::Vector<Search_Queue_Record_WS> QueueRecords;std::uint32_t QueueUsed,Pad74;game_stl::Vector<Search_Queue_Record_WS*> Heap;std::uint32_t HeapUsed,Pad94;game_stl::Vector<Search_Path_WS> Paths;std::uint32_t PathUsed,PadB4;game_stl::Vector<float> Distances;game_stl::Vector<std::uint32_t> Closed;std::uint8_t PadE8[8];game_stl::Vector<std::uint32_t> Epochs;Search_Parameters_WS Parameters;std::uint32_t Epoch;std::uint8_t Initialized;std::uint8_t Pad12D[3];float Speed;};
WS_FIELD(Search_WS,Nodes,0x40);WS_FIELD(Search_WS,QueueRecords,0x58);WS_FIELD(Search_WS,QueueUsed,0x70);WS_FIELD(Search_WS,Heap,0x78);WS_FIELD(Search_WS,HeapUsed,0x90);WS_FIELD(Search_WS,Paths,0x98);WS_FIELD(Search_WS,PathUsed,0xb0);WS_FIELD(Search_WS,Distances,0xb8);WS_FIELD(Search_WS,Closed,0xd0);WS_FIELD(Search_WS,Epochs,0xf0);WS_FIELD(Search_WS,Parameters,0x108);WS_FIELD(Search_WS,Epoch,0x128);WS_FIELD(Search_WS,Initialized,0x12c);WS_FIELD(Search_WS,Speed,0x130);
}
namespace leaf {
bool Find_Object_Path_WS(void* self,const void* parameters,void* result){auto* s=static_cast<Search_WS*>(self);auto* input=static_cast<const Search_Parameters_WS*>(parameters);s->Parameters=*input;if(!input->Context||!input->Source||!input->Target)return false;auto* output=static_cast<game_stl::Vector<std::uint64_t>*>(result);if(!s->Initialized)Build_Object_Connection_Graph_UH(self);if(++s->Epoch==0){Reset_Parallel_Tracking_UA(self);s->Epoch=1;}output->Last=output->First;
 engine::pathfinding::Galactic_Search_Workspace<Search_Path_WS,Search_Queue_Record_WS,&Search_Queue_Record_WS::Estimate>
     workspace(s->Paths,s->PathUsed,s->QueueRecords,s->QueueUsed,s->Heap,s->HeapUsed);
 auto append=[&](Unit_WS* object){std::uint64_t value=reinterpret_cast<std::uint64_t>(object);if(output->Last==output->End)Insert_Qword_Vector_TB(output,output->Last,&value);else *output->Last++=value;};if(s->Parameters.Source==s->Parameters.Target){append(s->Parameters.Source);return true;}
 auto [path,start]=workspace.Acquire();path->Object=s->Parameters.Source;path->Parent=nullptr;foundation::IdentityNode* found;foundation::find_identity(&s->Map,&found,reinterpret_cast<const std::uint64_t*>(&s->Parameters.Source));if(found==s->Map.sentinel)return false;path->Index=static_cast<std::uint32_t>(found->value);s->Epochs.First[path->Index]=s->Epoch;start->Path=path;start->Distance=0;start->Estimate=0;start->Depth=1;workspace.Push(start);
 while(auto* current=workspace.Pop()){
 if(!current->Path)return false;
 auto* previous=current->Path;
 if(previous->Object==s->Parameters.Target){game_stl::Vector<std::uint64_t> reverse{};if(current->Depth)Grow_Qwords_Zero_TA(&reverse,current->Depth);std::uint32_t i=0;for(auto* p=previous;p;p=p->Parent)reverse.First[i++]=reinterpret_cast<std::uintptr_t>(p->Object);output->Last=output->First;for(std::int64_t j=static_cast<std::int32_t>(current->Depth)-1;j>=0;--j)append(reinterpret_cast<Unit_WS*>(reverse.First[j]));game_stl::Free_Storage(&reverse);return true;}
 auto previousIndex=previous->Index;s->Closed.First[previousIndex>>5]|=std::uint32_t{1}<<(previousIndex&31);if(previousIndex>=s->Nodes.size())return false;auto* source=s->Nodes.First[previousIndex];if(!source)return false;auto edgeCount=static_cast<std::uint32_t>(source->Last-source->First);
 for(std::uint64_t i=0;i<edgeCount;++i){auto liveCount=static_cast<std::uint64_t>(source->Last-source->First);auto index=i<liveCount?source->First[i].Index:0xffffffffu;auto oldEpoch=s->Epochs.First[index];auto epoch=s->Epoch;if(oldEpoch==epoch&&(s->Closed.First[index>>5]&(std::uint32_t{1}<<(index&31))))continue;auto* target=index<s->Nodes.size()?s->Nodes.First[index]:nullptr;float distance=0;void* scale=i<liveCount?source->First[i].Scale:engine::modes::Galactic_Search_Fallback_Scale();if(!Filter_Target_Distance_WL(self,reinterpret_cast<void**>(source),reinterpret_cast<void**>(target),reinterpret_cast<std::uintptr_t>(current),scale,&distance))continue;float total=distance+current->Distance;if(oldEpoch==epoch&&total>=s->Distances.First[index])continue;
 auto [next,queued]=workspace.Acquire();next->Object=target->Object;next->Parent=previous;next->Index=index;queued->Path=next;queued->Distance=distance+current->Distance;float dx=target->Object->Position[0]-s->Parameters.Target->Position[0],dy=target->Object->Position[1]-s->Parameters.Target->Position[1],dz=target->Object->Position[2]-s->Parameters.Target->Position[2];float magnitude=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);queued->Estimate=magnitude/s->Speed+queued->Distance;queued->Depth=current->Depth+1;
 workspace.Push(queued);
 s->Epochs.First[index]=s->Epoch;s->Distances.First[index]=total;s->Closed.First[index>>5]&=~(std::uint32_t{1}<<(index&31));
 }
 }
 return false;
}
REIMPL_REPLACE(0x1403f0010,leaf::Find_Object_Path_WS);
}

#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
namespace {
struct Ability_Groups_WS {std::uint8_t Pad[0xbb*0x18];DynamicVectorClass<void*> Groups[0x4d];};WS_FIELD(Ability_Groups_WS,Groups,0x1188);
struct Ability_Unit_WS {std::uint8_t Pad[0xf0];void* Resource;std::uint8_t PadF8[0x2af];std::uint8_t Unavailable;};WS_FIELD(Ability_Unit_WS,Resource,0xf0);WS_FIELD(Ability_Unit_WS,Unavailable,0x3a7);
struct Ability_Widget_WS {std::uint8_t Pad[0x88];void* Model;std::uint8_t Pad90[0x10];std::int32_t Index;};WS_FIELD(Ability_Widget_WS,Model,0x88);WS_FIELD(Ability_Widget_WS,Index,0xa0);
struct Ability_Player_WS {std::uint8_t Pad[0x44c];std::int32_t Count;};WS_FIELD(Ability_Player_WS,Count,0x44c);
struct Ability_Recharge_WS {std::uint32_t State;std::uint8_t Other[12];};static_assert(sizeof(Ability_Recharge_WS)==16);
struct Ability_Matrix_WS {float Values[12];};static_assert(sizeof(Ability_Matrix_WS)==0x30);
// Signatures from call sites in 0x14030e660: slots 15/16 take rcx widget, edx/dl flag; slot 20 rcx widget,rdx text,r8d=0; slot 30 rcx widget,xmm1 scale,r8d=0 (rdx is the target scratch, rule 6); slot 95 rcx widget returns AL; slot 93 rcx widget,dl=1,r8d=0; slot 94 rcx only; slot 27 rcx widget,edx=0. No other results are consumed.
void Hide_Ability_WS(void* widget,std::uint8_t flag){Slot_WS<void(*)(void*,std::uint8_t)>(widget,15)(widget,flag);}
void Configure_Ability_WS(void* widget,float scale,std::uint8_t animate,std::uint8_t state){Slot_WS<void(*)(void*,std::uint32_t)>(widget,16)(widget,state);if(scale==0)scale=1;Slot_WS<void(*)(void*,float,std::uint32_t)>(widget,30)(widget,scale,0);if(!animate){Slot_WS<void(*)(void*)>(widget,94)(widget);Slot_WS<void(*)(void*,std::uint32_t)>(widget,27)(widget,0);}else if(!Slot_WS<bool(*)(void*)>(widget,95)(widget))Slot_WS<void(*)(void*,std::uint8_t,std::uint32_t)>(widget,93)(widget,1,0);}
void Set_Ability_Matrix_WS(void* model,std::int32_t index,Ability_Matrix_WS& matrix){leaf::Forward_Index_Flag_To_Sub_C8_Entry(model,index,1);leaf::Store_Record_Via_Field_C8_R(model,index,&matrix);}
}
namespace leaf {
void Update_Ability_Buttons_WS(void* self,std::int32_t button,std::int32_t ability,std::uint32_t secondary,float firstScale,float secondScale,std::uint8_t firstAnimate,std::uint8_t secondAnimate){void* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(button+0x1a5));void* type=nullptr;std::uint8_t allReady=1;std::uintptr_t special=0;auto* groups=static_cast<Ability_Groups_WS*>(self);auto& group=groups->Groups[ability];
 auto status=[&](void* object,std::int32_t action,std::uint8_t& ready,std::uint32_t& state){state=0;if(!GameObject_Get_Effective_Type_OV(object)||!Has_Unit_Ability_VO(object,action)){ready=0;return true;}Ability_Recharge_WS recharge;recharge.State=0;if(Get_Ability_Recharge_PB(self,object,action,&recharge))state=recharge.State;else{if(!Can_Perform_Object_Action_VN(object,action,0,1))return false;bool enabled=Is_Unit_Ability_Enabled_VU(object,action,1);Is_Ability_Available_VR(object,action);state=enabled?2:1;}if(state!=4)ready=0;return true;};
 bool hidden=ability==0||ability==0x4c;if(!hidden){for(std::int32_t i=0;i<group.ActiveCount;++i){void* object=group.Vector[i];if(static_cast<Ability_Unit_WS*>(object)->Unavailable){hidden=true;break;}type=GameObject_Get_Effective_Type_OV(object);std::uint32_t state;if(status(object,ability,allReady,state)){if(state==1){special=1;break;}if(!state){hidden=true;break;}}}}
 if(hidden)Hide_Ability_WS(widget,1);else{game_stl::String name;auto* text=Construct_Behavior_Name_BX(engine::ability::Table_As<void>(),reinterpret_cast<std::string*>(&name),0,type);Slot_WS<void(*)(void*,const char*,std::uint32_t)>(widget,20)(widget,reinterpret_cast<game_stl::String*>(text)->c_str(),0);game_stl::Tidy(&name);Hide_Ability_WS(widget,0);Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(static_cast<std::intptr_t>(ability)),0);Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(special),1);Set_Pointer_Slot_RX(widget,type,2);Set_Pointer_Slot_RX(widget,nullptr,3);Configure_Ability_WS(widget,firstScale,firstAnimate,allReady);}
 auto* first=static_cast<Ability_Widget_WS*>(widget);if(!secondary){Ability_Matrix_WS matrix{{1,0,0,0,0,1,0,0,0,0,1,1}};if(first->Model&&first->Index>=0)Set_Ability_Matrix_WS(first->Model,first->Index,matrix);return;}
 allReady=1;special=0;for(std::int32_t i=0;i<group.ActiveCount;++i){auto* object=static_cast<Ability_Unit_WS*>(group.Vector[i]);if(object->Unavailable){Hide_Ability_WS(widget,1);return;}type=GameObject_Get_Effective_Type_OV(object);std::uint32_t action;if(object->Unavailable)action=0x4c;else{action=static_cast<std::uint32_t>(collision::Type_Behavior_Index(type,static_cast<std::int32_t>(1)));if(!action)continue;void* resource=object->Resource;if(resource&&Has_Unit_Ability_VO(object,action)&&((::leaf::Ratio_104_Below_Limit_Entry(resource)&&engine::ability::Flag28(engine::ability::Table_As<void>(),action))||(::leaf::Ratio_110_At_Most_Limit_Entry(resource)&&engine::ability::Flag2c(engine::ability::Table_As<void>(),action))))action=0;else if(action==1&&resource&&(Ratio_108_Below_Limit(resource)||Ratio_100_Below_Limit(resource)))action=0;if(!Object_Owner_Permitted_NF(object,action))action=0;else if(action==0x41&&static_cast<Ability_Player_WS*>(Current_Pointer(::players::Primary_Field<void>()))->Count<=0)action=0;}
 if(action==secondary){std::uint32_t state;if(status(object,static_cast<std::int32_t>(secondary),allReady,state)){if(state==1){special=1;break;}if(!state){Hide_Ability_WS(widget,1);return;}}}}
 Ability_Matrix_WS matrix{{1,0,0,0,0,1,0,0,0,0,1,0}};void* model=first->Model;if(model&&first->Index>=0){leaf::Forward_Index_Flag_To_Sub_C8_Entry(model,first->Index,1);matrix.Values[3]=-14;matrix.Values[11]=1;leaf::Store_Record_Via_Field_C8_R(model,first->Index,&matrix);}
 widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(button+0x1a6));game_stl::String name;auto* text=Construct_Behavior_Name_BX(engine::ability::Table_As<void>(),reinterpret_cast<std::string*>(&name),1,type);Slot_WS<void(*)(void*,const char*,std::uint32_t)>(widget,20)(widget,reinterpret_cast<game_stl::String*>(text)->c_str(),0);game_stl::Tidy(&name);Hide_Ability_WS(widget,0);Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(static_cast<std::intptr_t>(static_cast<std::int32_t>(secondary))),0);Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(special),1);Set_Pointer_Slot_RX(widget,type,2);Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(1),3);Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(static_cast<std::intptr_t>(ability)),4);Configure_Ability_WS(widget,secondScale,secondAnimate,allReady);auto* second=static_cast<Ability_Widget_WS*>(widget);if(model&&second->Index>=0){leaf::Forward_Index_Flag_To_Sub_C8_Entry(model,second->Index,1);matrix.Values[3]=-14;matrix.Values[7]=0;matrix.Values[11]=1;leaf::Store_Record_Via_Field_C8_R(model,second->Index,&matrix);}
}
REIMPL_REPLACE(0x14030e660,leaf::Update_Ability_Buttons_WS);
}

#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
namespace {
struct Drag_Info_WS {std::uint8_t Pad[0x30];std::uint8_t Changed;std::uint8_t Pad31;std::uint8_t Update;};WS_FIELD(Drag_Info_WS,Changed,0x30);WS_FIELD(Drag_Info_WS,Update,0x32);
struct Drag_Object_WS {std::uint8_t Pad[0x50];std::uint32_t Id;std::uint8_t Pad54[0x15c];Drag_Info_WS* Info;std::uint8_t Pad1B8[0xf8];Drag_Object_WS* Parent;std::uint8_t Pad2B8[0x7d];std::uint8_t ParentKind,Team,ChildKind;};WS_FIELD(Drag_Object_WS,Id,0x50);WS_FIELD(Drag_Object_WS,Info,0x1b0);WS_FIELD(Drag_Object_WS,Parent,0x2b0);WS_FIELD(Drag_Object_WS,ParentKind,0x335);WS_FIELD(Drag_Object_WS,Team,0x336);WS_FIELD(Drag_Object_WS,ChildKind,0x337);
struct Drag_Container_WS {void* Unused;Drag_Object_WS* Entries[3];};WS_FIELD(Drag_Container_WS,Entries,8);
struct Drag_GUI_WS {std::uint8_t Pad[0xdf0];Drag_Container_WS* Containers;std::uint8_t PadDF8[0x1358];Drag_Object_WS* Source;std::uint8_t Pad2158[0x51];std::uint8_t Galactic;};WS_FIELD(Drag_GUI_WS,Containers,0xdf0);WS_FIELD(Drag_GUI_WS,Source,0x2150);WS_FIELD(Drag_GUI_WS,Galactic,0x21a9);
struct Drag_Widget_WS {std::uint8_t Pad[0x90];void* Owner;std::uint8_t Pad98[0x10];std::int32_t Kind;};WS_FIELD(Drag_Widget_WS,Owner,0x90);WS_FIELD(Drag_Widget_WS,Kind,0xa8);
}
namespace leaf {
bool Try_Drop_Fleet_Unit_WS(void* self,void* target,void* item,void* destination,bool clear_item) {
    auto* gui = static_cast<Drag_GUI_WS*>(self);
    if (!gui || !gui->Source || !gui->Containers || !target || !item || target==item) return false;
    auto root = [](void* widget) {
        return reinterpret_cast<Drag_Object_WS*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0));
    };
    auto* object = root(item);
    if (!object) return false;

    // qN_0000 is the special pad immediately before the regular slots.
    // Resolve the physical pane before modifying either pad. An unbound
    // pane is different from a bound pane whose fleet entry is empty.
    const auto& bases = engine::ui::Contained_Widget_Bases;
    constexpr auto stride = engine::ui::Contained_Widget_Bases[1]-engine::ui::Contained_Widget_Bases[0];
    auto* pad = static_cast<Drag_Widget_WS*>(target);
    if (pad->Kind<bases[0]-1 || pad->Kind>=bases[2]+stride-1) return false;
    const auto kind = (pad->Kind-(bases[0]-1))/stride;
    const auto offset = pad->Kind-bases[kind];
    auto* first = static_cast<Drag_Widget_WS*>(engine::ui::Named_Binding(bases[kind]));
    if (!first || !first->Owner || !pad->Owner) return false;
    if (offset==-1) {
        if (engine::ui::Named_Binding(pad->Kind)!=target) return false;
    } else if (first->Owner!=pad->Owner) return false;

    auto* selected = gui->Containers->Entries[kind];
    auto* parent = object->Parent;
    const bool fleet = object->Team!=0xff && (!parent || parent->Team==0xff);
    auto* mode = *engine::modes::Manager_Field<Mode_Story_WS*,0x38>();
    void* stack = nullptr;
    if (selected && !fleet) {
        if (!parent || !mode || (parent->Team==0xff && parent->ParentKind==0xff)) return false;
        const auto player = Current_Pointer_Field_4C(::players::Primary_Field<void>());
        if (player<0 || !Relate_Flag_Owner_Pair_Entry(selected,static_cast<std::uint32_t>(player),0)) return false;
        if (parent->Team==0xff && object->ChildKind!=0xff && gui->Galactic &&
            ::statics::Record_Bit_Or_Zero<0x3e1,4>(static_cast<const std::uint8_t*>(item))) {
            stack = ::statics::Field_Subobject_Or_Null<0xb8,0xd8>(gui->Source);
            if (!stack) return false;
        }
    } else if (!selected && !parent) return false;

    if (clear_item) gameobject::Set_GUI_Index(reinterpret_cast<GameObjectClass*>(object),-1);
    if (offset==-1) {
        if (auto* previous = root(target)) Dispatch_GUI_Index_AD(previous,-1);
    }
    const char* label = Text_CStr_Or_Null_Entry(item);
    Debug_Printf("Item %s dropped in slot %d\n",label ? label : "",offset);
    auto send = [&](Drag_Object_WS* unit,Drag_Object_WS* owner,std::int32_t operation) {
        auto* event = events::Create_Fleet_Management_Event();
        Set_Object_Reference_Ids(event,gui->Source->Id,owner->Id,unit->Id,operation,0,0x3fffff,0x3fffff);
        Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    };
    auto assign = [&](std::int32_t index) {
        if (!gui->Galactic) Dispatch_GUI_Index_AD(object,index);
        else Dispatch_Contained_GUI_Index_SS(self,parent,Tail_To_1403973b0_If_Nonnull(self,object),index);
    };
    if (!selected) {
        assign(offset);
        Process_Fleet_Drag_UY(self,object,kind,destination ? root(destination) : nullptr);
        return true;
    }
    if (fleet) {
        send(object,selected,3);
        return true;
    }

    Post_Generic_Story_Trigger_UR(mode->Story,"drag_unit");
    const auto slot = Assign_Gui_Slot_VQ(self,object,kind,offset,0);
    const bool launch = parent->Team==0xff;
    foundation::OwnedTrivialVector<Drag_Object_WS*> units;
    if (launch) {
        assign(slot);
        if (object->ChildKind==0xff) return true;
        if (stack) Collect_Same_Parent_And_Base_CQ(self,units.Storage(),object,stack,0);
        else units.Append(object);
    } else if (parent==selected) {
        return true;
    } else if (!gui->Galactic) {
        units.Append(object);
    } else {
        foundation::OwnedTrivialVector<Drag_Object_WS*> members;
        Append_Contained_Objects_CF(parent,members.Storage(),1);
        void* type = Tail_To_1403973b0_If_Nonnull(self,object);
        for (int i=0; i<members.Count(); ++i) {
            auto* unit = members[i];
            if (unit && unit->Parent==parent && Tail_To_1403973b0_If_Nonnull(self,unit)==type)
                units.Append(unit);
        }
    }
    // All detachments precede any attachment, including stacked drops.
    for (int i=0; i<units.Count(); ++i) send(units[i],parent,launch ? 4 : 2);
    for (int i=0; i<units.Count(); ++i) {
        auto* unit = units[i];
        Dispatch_GUI_Index_AD(unit,slot);
        if (unit->Info) unit->Info->Changed=1;
        send(unit,selected,0);
    }
    if (launch) Post_Generic_Story_Trigger_UR(mode->Story,"drag_land_to_space");
    return true;
}
void Drop_Fleet_Unit_WS(void* self,void* target,void* item,void* destination) {
    Try_Drop_Fleet_Unit_WS(self,target,item,destination,false);
}
REIMPL_REPLACE(0x1403d0790,leaf::Drop_Fleet_Unit_WS);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65b000(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Normalized_By_Type_WS(self,context,const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Planet_Callback_6dbcf0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Default_Copied_Context_WS(self,context,const_cast<double*>(output)))!=0;}
}
