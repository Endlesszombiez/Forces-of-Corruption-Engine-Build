#include "game/events/fleet_runtime.hpp"
#include "game/gameobject/hardpoint_count.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/foundation/formation_member_count.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/leaf/leaf_an/leaf_api_an.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/leaf/leaf_v/configuration_flags.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/players/credit_queues.hpp"
#include "game/modes/fogged_models.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/players/required_players.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/action_settings.hpp"
#include "game/foundation/save_load_state.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/camera/random.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/dialog_query.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/text/font_manager.hpp"
#include "game/render/player_palette.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/foundation/scanning.hpp"
#include "game/profile/player_profile.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_aaz/leaf_api_aaz.hpp"
#include "game/leaf/leaf_aas/leaf_api_aas.hpp"
#include "game/leaf/leaf_aan/leaf_api_aan.hpp"
#include "game/leaf/leaf_aam/leaf_api_aam.hpp"
#include "game/leaf/leaf_aat/leaf_api_aat.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstring>
namespace {
// Story event fields, established by 140455590 and 14052e7b0.
struct StoryOwner_AAZ {std::uint8_t Pad[0x638];void* Player;};
static_assert(offsetof(StoryOwner_AAZ,Player)==0x638);
struct StoryPlayer_AAZ {std::uint8_t Pad[0x228];StoryOwner_AAZ* Owner;std::uint8_t Pad230[0x130];std::int32_t Mode;};
static_assert(offsetof(StoryPlayer_AAZ,Owner)==0x228);static_assert(offsetof(StoryPlayer_AAZ,Mode)==0x360);
struct Selection_AAZ {std::uint8_t Pad[0x38];void* Controller;std::uint8_t Pad40[0x190];void* Selected;std::uint8_t Flag;};
static_assert(offsetof(Selection_AAZ,Controller)==0x38);static_assert(offsetof(Selection_AAZ,Selected)==0x1d0);static_assert(offsetof(Selection_AAZ,Flag)==0x1d8);
struct StoryElapsed_AAZ {std::uint8_t Pad[0x18];game_stl::String Name;std::uint8_t Pad38[0x328];float Last;float Accumulated;float Threshold;std::uint8_t Started;};
static_assert(offsetof(StoryElapsed_AAZ,Name)==0x18);static_assert(offsetof(StoryElapsed_AAZ,Last)==0x360);static_assert(offsetof(StoryElapsed_AAZ,Accumulated)==0x364);static_assert(offsetof(StoryElapsed_AAZ,Threshold)==0x368);static_assert(offsetof(StoryElapsed_AAZ,Started)==0x36c);
struct InactiveStory_AAZ {std::uint8_t Pad[0x18];game_stl::String Name;std::uint8_t Pad38[0x14];std::uint8_t Triggered,Active,Multiplayer,Disabled;std::uint8_t Pad50[0x288];float Timeout;float Since;};
static_assert(offsetof(InactiveStory_AAZ,Name)==0x18);static_assert(offsetof(InactiveStory_AAZ,Triggered)==0x4c);static_assert(offsetof(InactiveStory_AAZ,Active)==0x4d);static_assert(offsetof(InactiveStory_AAZ,Multiplayer)==0x4e);static_assert(offsetof(InactiveStory_AAZ,Disabled)==0x4f);static_assert(offsetof(InactiveStory_AAZ,Timeout)==0x2d8);static_assert(offsetof(InactiveStory_AAZ,Since)==0x2dc);
struct StoryNode_AAZ {StoryNode_AAZ* Next;std::uint8_t Pad[0x10];InactiveStory_AAZ* Event;};
static_assert(offsetof(StoryNode_AAZ,Next)==0);static_assert(offsetof(StoryNode_AAZ,Event)==0x18);
struct StoryList_AAZ {std::uint8_t Pad[0x20];StoryNode_AAZ* Head;};static_assert(offsetof(StoryList_AAZ,Head)==0x20);
struct Proximity_AAZ {std::uint8_t Pad[0x378];game_stl::String* First;game_stl::String* Last;std::uint8_t Pad388[8];float Radius;};
static_assert(offsetof(Proximity_AAZ,First)==0x378);static_assert(offsetof(Proximity_AAZ,Last)==0x380);static_assert(offsetof(Proximity_AAZ,Radius)==0x390);
struct Position_AAZ {std::uint8_t Pad[0x78];float X,Y,Z;};static_assert(offsetof(Position_AAZ,X)==0x78);static_assert(offsetof(Position_AAZ,Y)==0x7c);static_assert(offsetof(Position_AAZ,Z)==0x80);
struct ObjectList_AAZ {std::uint8_t Pad[8];Position_AAZ** Data;std::int32_t Count;};static_assert(offsetof(ObjectList_AAZ,Data)==8);static_assert(offsetof(ObjectList_AAZ,Count)==0x10);
struct Manager_AAZ {std::uint8_t Pad[0x18];void* Objects;};static_assert(offsetof(Manager_AAZ,Objects)==0x18);
struct ReferencedType_AAZ {std::uint8_t Pad[0x1e28];const char* Name;void* Cached;};static_assert(offsetof(ReferencedType_AAZ,Name)==0x1e28);static_assert(offsetof(ReferencedType_AAZ,Cached)==0x1e30);
struct Confusion_AAZ {std::uint8_t Pad[0x33c];float Base,Residual;std::uint8_t Enabled;};static_assert(offsetof(Confusion_AAZ,Base)==0x33c);static_assert(offsetof(Confusion_AAZ,Residual)==0x340);static_assert(offsetof(Confusion_AAZ,Enabled)==0x344);
struct ConfusionSource_AAZ {std::uint8_t Pad[0x100];Confusion_AAZ* State;};static_assert(offsetof(ConfusionSource_AAZ,State)==0x100);
struct ConfusionBehavior_AAZ {std::uint8_t Pad[0x184];float Limit;};static_assert(offsetof(ConfusionBehavior_AAZ,Limit)==0x184);
}
namespace leaf {
void Measure_Fill_Rates_Forward_AAZ(double* output){Measure_Fill_Rates_AAS(output);}
REIMPL_REPLACE(0x14013f400,leaf::Measure_Fill_Rates_Forward_AAZ);
void Movie_Done_AAZ(void* self){Trigger_Story_Event_AAN(self,nullptr,0);*engine::simulation::Synchronizer_Field<std::uint8_t,0x34>()=0;}
REIMPL_REPLACE(0x140455320,leaf::Movie_Done_AAZ);
void Match_Story_Player_AAZ(void* self,void* player){
 if(!player)return;auto* s=static_cast<StoryPlayer_AAZ*>(self);
 if(s->Mode==1){if(player!=s->Owner->Player)return;}else if(s->Mode!=3||!collision::Owners_Related(player,s->Owner->Player))return;
 Trigger_Story_Event_AAN(self,nullptr,0);
}
REIMPL_REPLACE(0x140455590,leaf::Match_Story_Player_AAZ);
void Clear_Battle_Selection_AAZ(void* self){auto* s=static_cast<Selection_AAZ*>(self);if(!s->Controller||*engine::config::Game_Constants_Field<std::uint8_t,0x118a1>()!=1)return;
 // signature from call site 14028c6de: only RCX controller is defined; slot 79.
 using Fn=void(*)(void*);(*static_cast<Fn**>(s->Controller))[79](s->Controller);
 if(s->Selected)Select_Battle_Object_AAM(engine::ui::Command_Bar_At<void,0x140b27f60>(),s->Selected,0);s->Selected=nullptr;s->Flag=0;
}
REIMPL_REPLACE(0x14028c6c0,leaf::Clear_Battle_Selection_AAZ);
void Update_Elapsed_Story_AAZ(void* self,const float* elapsed,const std::uint8_t* paused){
 if(!elapsed||!paused)return;auto* s=static_cast<StoryElapsed_AAZ*>(self);const auto pause=*paused;const float now=*elapsed;
 if(!s->Started){s->Last=now;s->Started=1;return;}
 if(s->Last>now){Story_Log_Printf_NL("STORY_ELAPSED %s, LastTime %f > elapsed time %f\015\012",s->Name.c_str(),static_cast<double>(s->Last),static_cast<double>(now));s->Last=now;return;}
 if(!pause)s->Accumulated=(now-s->Last)+s->Accumulated;s->Last=now;
 if(s->Accumulated>=s->Threshold){Story_Log_Printf_NL("STORY_ELAPSED %s triggered at %f\015\012",s->Name.c_str(),static_cast<double>(now));Trigger_Story_Event_AAN(self,nullptr,0);}
}
REIMPL_REPLACE(0x140454980,leaf::Update_Elapsed_Story_AAZ);
void Update_Inactive_Stories_AAZ(void* self,float elapsed){auto* list=static_cast<StoryList_AAZ*>(self);
 for(auto* node=list->Head->Next;node!=list->Head;node=node->Next){auto* s=node->Event;if(!s||!(s->Timeout>0.0f)||!s->Active||s->Triggered||s->Disabled)continue;
 const auto mode=*engine::modes::Manager_Field<std::int32_t,0x18>();if(mode!=0&&mode!=3&&!s->Multiplayer)continue;
 if(s->Since==-1.0f)s->Since=elapsed;else {const float delta=elapsed-s->Since;if(delta>=s->Timeout){Story_Log_Printf_NL("STORY INACTIVE TRIGGER - Event %s triggered due to inactivity.  Total elapsed %f, elapsed %f\015\012",s->Name.c_str(),static_cast<double>(delta),static_cast<double>(elapsed));Trigger_Story_Event_AAN(s,nullptr,1);}}
 }
}
REIMPL_REPLACE(0x14052e7b0,leaf::Update_Inactive_Stories_AAZ);
void Check_Proximity_Story_AAZ(void* self,const float* position){auto* s=static_cast<Proximity_AAZ*>(self);std::uint32_t index=0;
 if(s->Last==s->First)return;do{void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),s->First[index].c_str());
 auto* list=static_cast<ObjectList_AAZ*>(Collect_Objects_Of_Type_BQ((*engine::modes::Manager_Field<Manager_AAZ*,0x38>())->Objects,type,nullptr));
 for(std::int32_t i=0;i<list->Count;++i){auto* obj=list->Data[i];const float x=obj->X-position[0],y=obj->Y-position[1],z=obj->Z-position[2];
 const float distance=foundation::Square_Root((x*x+y*y)+z*z);if(s->Radius>distance){Trigger_Story_Event_AAN(self,nullptr,0);return;}}
 ++index;}while(index<static_cast<std::uint64_t>(s->Last-s->First));
}
REIMPL_REPLACE(0x140452030,leaf::Check_Proximity_Story_AAZ);
bool Reparse_Referenced_Type_AAZ(void* self,void* type,void* cursor){if(!type)return false;auto* s=static_cast<ReferencedType_AAZ*>(type);void* source=s->Cached;
 if(!source&&s->Name){game_stl::String name;name.Size=0;name.Capacity=15;*reinterpret_cast<std::uint64_t*>(name.Buffer)=0;
 leaf::Assign_String_TA(&name,s->Name,std::strlen(s->Name));
 source=Find_Name_Record_String_BX(self,reinterpret_cast<const std::string*>(&name));if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);}
 if(!source)return false;Reparse_Type_Preserving_Identity_AAT(cursor,source,type);return true;
}
REIMPL_REPLACE(0x140408160,leaf::Reparse_Referenced_Type_AAZ);
void Update_Confusion_AAZ(void* self,void* source,void* /*r8: not read*/){if(!source)return;auto* s=static_cast<ConfusionSource_AAZ*>(source)->State;if(!s||s->Enabled!=1)return;
 auto* behavior=static_cast<ConfusionBehavior_AAZ*>(self);const float sum=s->Base+s->Residual;const float value=behavior->Limit<sum?behavior->Limit:sum;
 // 140717384: xmm2 = min(limit, base+residual) is 140716ef0's radius; r8 is not an argument.
 if((Confuse_Nearby_Objects_AAS(self,source,value)&0xff)==1&&!(value>=behavior->Limit)){s->Residual=value;return;}
 reimpl::original<void(*)(void*)>(0x14055e1c0)(s);
}
REIMPL_REPLACE(0x140717330,leaf::Update_Confusion_AAZ);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
namespace {
// Story class arrays, established by 140454190/140455130/140455870.
struct StoryArrays_AAZ {std::uint8_t Pad[0x360];game_stl::Vector<game_stl::String> Names;game_stl::Vector<game_stl::String> Types;std::int32_t Kind;};
static_assert(offsetof(StoryArrays_AAZ,Names)==0x360);static_assert(offsetof(StoryArrays_AAZ,Types)==0x378);static_assert(offsetof(StoryArrays_AAZ,Kind)==0x390);
struct NamedType_AAZ {std::uint8_t Pad[0xf8];game_stl::String Name;};static_assert(offsetof(NamedType_AAZ,Name)==0xf8);
struct LinkedObject_AAZ {std::uint8_t Pad[0x298];NamedType_AAZ* Type;std::uint8_t Pad2a0[0x10];LinkedObject_AAZ* Link;std::uint8_t Pad2b8[0x7d];std::int8_t Kind;};
static_assert(offsetof(LinkedObject_AAZ,Type)==0x298);static_assert(offsetof(LinkedObject_AAZ,Link)==0x2b0);static_assert(offsetof(LinkedObject_AAZ,Kind)==0x335);
struct Formations_AAZ {std::uint8_t Pad[0x10];game_stl::Vector<void*> Groups;};static_assert(offsetof(Formations_AAZ,Groups)==0x10);
struct EffectObject_AAZ {std::uint8_t Pad[0x170];void* Effect;};static_assert(offsetof(EffectObject_AAZ,Effect)==0x170);
struct EffectLink_AAZ {std::uint8_t Pad[8];void* Spawned;};static_assert(offsetof(EffectLink_AAZ,Spawned)==8);
struct ObjectId_AAZ {std::uint8_t Pad[0x50];std::uint32_t Id;};static_assert(offsetof(ObjectId_AAZ,Id)==0x50);
struct SpaceMode_AAZ {std::uint8_t Pad[0x320];void* Resource320;void* Resource328;std::uint8_t Pad330[0x50];void* Formations;void* Waypoints;std::uint8_t Pad390[0x30];void* Resource3c0;};
static_assert(offsetof(SpaceMode_AAZ,Resource320)==0x320);static_assert(offsetof(SpaceMode_AAZ,Resource328)==0x328);static_assert(offsetof(SpaceMode_AAZ,Formations)==0x380);static_assert(offsetof(SpaceMode_AAZ,Waypoints)==0x388);static_assert(offsetof(SpaceMode_AAZ,Resource3c0)==0x3c0);
bool Equal_String_AAZ(const game_stl::String& a,const game_stl::String& b){return a.Size==b.Size&&std::memcmp(a.c_str(),b.c_str(),a.Size)==0;}
}
namespace leaf {
void Match_Proximity_Story_AAZ(void* self,const void* name,const float* position){if(!name)return;auto* s=static_cast<StoryArrays_AAZ*>(self);const auto& value=*static_cast<const game_stl::String*>(name);std::uint32_t i=0;
 if(s->Names.First==s->Names.Last)return;do{if(Equal_String_AAZ(s->Names.First[i],value)){
 if(s->Types.First==s->Types.Last||static_cast<Proximity_AAZ*>(self)->Radius==0.0f){Trigger_Story_Event_AAN(self,nullptr,0);return;}
 std::uint32_t j=0;if(s->Types.First!=s->Types.Last)do{void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),s->Types.First[j].c_str());auto* list=static_cast<ObjectList_AAZ*>(Collect_Objects_Of_Type_BQ((*engine::modes::Manager_Field<Manager_AAZ*,0x38>())->Objects,type,nullptr));
 for(std::int32_t k=0;k<list->Count;++k){auto* o=list->Data[k];const float y=o->Y-position[1],x=o->X-position[0],z=o->Z-position[2];const float distance=foundation::Square_Root((y*y+x*x)+z*z);if(static_cast<Proximity_AAZ*>(self)->Radius>distance){Trigger_Story_Event_AAN(self,nullptr,0);return;}}
 ++j;}while(j<static_cast<std::uint64_t>(s->Types.Last-s->Types.First));}
 ++i;}while(i<static_cast<std::uint64_t>(s->Names.Last-s->Names.First));
}
REIMPL_REPLACE(0x140454190,leaf::Match_Proximity_Story_AAZ);
void Match_Linked_Story_AAZ(void* self,void* object,const std::int32_t* kind){if(!object||!kind)return;auto* s=static_cast<StoryArrays_AAZ*>(self);if(*kind!=s->Kind)return;
 auto* o=static_cast<LinkedObject_AAZ*>(object);const auto count=s->Types.Last-s->Types.First;auto* first=s->Types.First;const auto& name=o->Type->Name;
 for(std::uint32_t i=0;i<static_cast<std::uint64_t>(count);++i){if(!Equal_String_AAZ(first[i],name))continue;
 if(s->Names.First==s->Names.Last){Trigger_Story_Event_AAN(self,object,0);return;}
 std::uint32_t j=0;if(s->Names.First!=s->Names.Last)do{void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),s->Names.First[j].c_str());if(type){auto* list=static_cast<ObjectList_AAZ*>(Collect_Objects_Of_Type_BQ((*engine::modes::Manager_Field<Manager_AAZ*,0x38>())->Objects,type,nullptr));if(list->Count>0){auto* link=reinterpret_cast<LinkedObject_AAZ*>(list->Data[static_cast<std::int32_t>(j)])->Link;while(link&&link->Kind==-1)link=link->Link;if(link==object){Trigger_Story_Event_AAN(self,object,0);return;}}}
 ++j;}while(j<static_cast<std::uint64_t>(s->Names.Last-s->Names.First));return;}
}
REIMPL_REPLACE(0x140455130,leaf::Match_Linked_Story_AAZ);
void Match_String_Story_AAZ(void* self,const char* text){if(!text){Story_Log_Printf_NL("STORY EVENT STRING - missing parameter 1: string to trigger on.\015\012");return;}
 char upper[256];std::strcpy(upper,text);foundation::Uppercase(upper);
 game_stl::String name;name.Size=0;name.Capacity=15;*reinterpret_cast<std::uint64_t*>(name.Buffer)=0;leaf::Assign_String_TA(&name,upper,std::strlen(upper));
 const auto capacity=name.Capacity;char* const heap=name.Pointer;const auto size=name.Size;auto* s=static_cast<StoryArrays_AAZ*>(self);
 std::uint32_t i=0;if(s->Names.First!=s->Names.Last)do{const auto& candidate=s->Names.First[i];if(candidate.Size==size&&std::memcmp(candidate.c_str(),capacity>=16?heap:name.Buffer,size)==0)Trigger_Story_Event_AAN(self,nullptr,0);++i;}while(i<static_cast<std::uint64_t>(s->Names.Last-s->Names.First));
 if(capacity>=16)game_stl::Deallocate_Bytes(heap,capacity+1);
}
REIMPL_REPLACE(0x140455870,leaf::Match_String_Story_AAZ);
bool Update_Formations_AAZ(void* self){auto* s=static_cast<Formations_AAZ*>(self);game_stl::Vector<void*> removed{};std::uint32_t i=0;
 if(s->Groups.First!=s->Groups.Last)do{void* group=s->Groups.First[i];Update_Group_Movement_AAS(group);if(static_cast<std::int32_t>(foundation::Formation_Member_Count(group))==0){if(removed.Last!=removed.End)*removed.Last++=group;else Insert_Qword_SV(&removed,removed.Last,&group);}++i;}while(i<static_cast<std::uint64_t>(s->Groups.Last-s->Groups.First));
 const auto count=removed.Last-removed.First;for(std::uint32_t j=0;j<static_cast<std::uint64_t>(count);++j)Remove_Formation_UE(self,removed.First[j]);if(removed.First)game_stl::Deallocate_Bytes(removed.First,static_cast<std::uint64_t>(removed.End-removed.First)*8);return true;
}
REIMPL_REPLACE(0x1404f80c0,leaf::Update_Formations_AAZ);
void Resolve_Object_Effects_AAZ(void* self,void* target){auto* s=static_cast<EffectObject_AAZ*>(target);void* effect=s->Effect;if(!effect)return;
 const auto get_id=&::tiny::Get_Dword_Field<0x18>;if(get_id(effect)==0x3fffff)return;
 void* source=collision::Find_Object_By_Id((*engine::modes::Manager_Field<Manager_AAZ*,0x38>())->Objects,get_id(effect));if(source){Clear_Object_Effects_AAS(self,source,target);return;}
 ::tiny::Store_Dword_Field<0x18, 0x3fffff>(effect);
 for(std::uint32_t id:{9u,10u,11u,32u}){
 // signature from call sites 140502eb7/ed6/ef5/2f14: RCX target, EDX id; slot 2.
 using Query=void*(*)(void*,std::uint32_t);void* behavior=(*static_cast<Query**>(target))[2](target,id);
 if(behavior){ // signature from 140502ec5/ee4/2f03/2f22: RCX behavior only, RDX is vtable scratch; slot 23.
 using Reset=void(*)(void*);(*static_cast<Reset**>(behavior))[23](behavior);}}
 auto* link=static_cast<EffectLink_AAZ*>(s->Effect);if(link&&link->Spawned){Remove_Object_By_Id_AAG((*engine::modes::Manager_Field<Manager_AAZ*,0x38>())->Objects,static_cast<ObjectId_AAZ*>(link->Spawned)->Id);link->Spawned=nullptr;}
}
REIMPL_REPLACE(0x140502e30,leaf::Resolve_Object_Effects_AAZ);
void Clear_Space_Mode_AAZ(void* self){auto* s=static_cast<SpaceMode_AAZ*>(self);Reset_State_Block(engine::camera::Motion_Field<void,0x0>());Clear_Effect_VW(engine::pathfinding::Get_Space_Pathfinder());if(s->Waypoints)Clear_Waypoint_Collections_VV(s->Waypoints);
 engine::modes::Clear_Space_Player_Settings(self);(void)engine::modes::fighter_cells::Get();tiny::Do_Nothing();if(s->Formations)Clear_Formation_Vector_AAB(s->Formations);ModeClass_Clear_Resources_AAU(self);
 // signature from call sites 1404d9816/1404d982f: RCX smart-pointer member only; release slot 1.
 using Release=void(*)(void*);if(s->Resource328){(*static_cast<Release**>(s->Resource328))[1](s->Resource328);s->Resource328=nullptr;}if(s->Resource320){(*static_cast<Release**>(s->Resource320))[1](s->Resource320);s->Resource320=nullptr;}s->Resource3c0=nullptr;
}
REIMPL_REPLACE(0x1404d97a0,leaf::Clear_Space_Mode_AAZ);
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
namespace {
struct CollisionState_AAZ {std::uint8_t Pad[0x78];std::uint32_t Reason;std::int32_t First,Second;};
static_assert(offsetof(CollisionState_AAZ,Reason)==0x78);static_assert(offsetof(CollisionState_AAZ,First)==0x7c);static_assert(offsetof(CollisionState_AAZ,Second)==0x80);
}
namespace leaf {
void Refresh_Key_Binding_Controls_AAZ(){
 for(std::int32_t i=0x43;i<0x5a;++i){const char* key=reimpl::at<const char>(0x14080f470)+static_cast<std::int64_t>(i)*32;game_stl::String name;name.Size=0;name.Capacity=15;*reinterpret_cast<std::uint64_t*>(name.Buffer)=0;
 leaf::Assign_String_TA(&name,key,std::strlen(key));Dispatch_Gadget_Flag28_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11610),reinterpret_cast<const std::string*>(&name),1,1,1);if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);}
 game_stl::WString text;text.Size=0;text.Capacity=7;*reinterpret_cast<std::uint64_t*>(text.Buffer)=0;
 for(std::int32_t i=0x43;i<0x5a;++i){if(Format_Key_Binding_AAS(Pointer_Array_Element_RW(player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy),i),&text)){
 const char* key=reimpl::at<const char>(0x14080f470)+static_cast<std::int64_t>(i)*32;game_stl::String name;name.Size=0;name.Capacity=15;*reinterpret_cast<std::uint64_t*>(name.Buffer)=0;
 leaf::Assign_String_TA(&name,key,std::strlen(key));Set_Named_Control_Text_UC(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11610),&name,&text);if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);}}
 const bool changed=profile_keys::Prefix_Equal(player_profile::Global().KeySettingsCopy.Storage(),player_profile::Global().KeySettings.Storage());game_stl::String apply;apply.Size=9;apply.Capacity=15;std::memcpy(apply.Buffer,"IDC_APPLY",10);
 if(changed)Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11610),reinterpret_cast<const std::string*>(&apply));else Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11610),reinterpret_cast<const std::string*>(&apply));
 if(apply.Capacity>=16)game_stl::Deallocate_Bytes(apply.Pointer,apply.Capacity+1);if(text.Capacity>=8)game_stl::Deallocate_Bytes(text.Pointer,text.Capacity*2+2);
}
REIMPL_REPLACE(0x1400aefa0,leaf::Refresh_Key_Binding_Controls_AAZ);
std::uintptr_t Resolve_Moving_Collision_AAZ(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9){auto* s=static_cast<CollisionState_AAZ*>(self);
 // MovingVsMovingCollisionClass slot 3, implementation 1406814f0. Integer tail forward (rule 5/9).
 using Fn=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
 auto forward=[&](std::uintptr_t d,std::uintptr_t r8,std::uintptr_t r9){return (*static_cast<Fn**>(self))[3](self,d,r8,r9);};
 if(s->Reason)return forward(pass_rdx,pass_r8,pass_r9);std::uint8_t allow=1;std::uint32_t action=0;
 Resolve_Movement_Conflict_QT(self,&s->Reason,&s->First,&s->Second,&action,&allow);if(!s->Reason)return 0;
 if(action==0)return forward(0,0,0);
 if(action==1){if(!Build_Offset_Collision_Path_AAT(self)){reimpl::original<void(*)(void*)>(0x140680c00)(self);std::swap(s->First,s->Second);s->Reason=12;}return forward(0,0,0);}
 if(action!=2)return 0;if(Commit_Reversed_Collision_Path_AAT(self,0))return forward(0,0,0);
 if(!allow){s->Reason=7;return forward(0,0,0);}std::swap(s->First,s->Second);if(Commit_Reversed_Collision_Path_AAT(self,0))return forward(0,0,0);
 std::swap(s->First,s->Second);if(Commit_Reversed_Collision_Path_AAT(self,1))return forward(0,0,0);std::swap(s->First,s->Second);if(Commit_Reversed_Collision_Path_AAT(self,1))return forward(0,0,0);reimpl::original<void(*)(void*)>(0x140680c00)(self);return 0;
}
REIMPL_REPLACE(0x140682d00,leaf::Resolve_Moving_Collision_AAZ);
}

#include <windows.h>
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
namespace {
struct Cinematic_AAZ {std::uint8_t Pad[0x317];std::uint8_t Pending;std::uint8_t Pad318[0x30];std::uint8_t Locked;std::uint8_t Pad349;std::uint8_t Cycling;std::uint8_t Pad34b[0xd];void* Selected;void* Camera;std::uint8_t Pad368[8];void* Target;std::uint32_t Index;std::uint32_t State;std::uint8_t Pad380[0x10];float X,Y,OldX,OldY;std::uint8_t Pad3a0[8];std::uint8_t Flag;};
static_assert(offsetof(Cinematic_AAZ,Pending)==0x317);static_assert(offsetof(Cinematic_AAZ,Locked)==0x348);static_assert(offsetof(Cinematic_AAZ,Cycling)==0x34a);static_assert(offsetof(Cinematic_AAZ,Selected)==0x358);static_assert(offsetof(Cinematic_AAZ,Camera)==0x360);static_assert(offsetof(Cinematic_AAZ,Target)==0x370);static_assert(offsetof(Cinematic_AAZ,Index)==0x378);static_assert(offsetof(Cinematic_AAZ,State)==0x37c);static_assert(offsetof(Cinematic_AAZ,X)==0x390);static_assert(offsetof(Cinematic_AAZ,Y)==0x394);static_assert(offsetof(Cinematic_AAZ,OldX)==0x398);static_assert(offsetof(Cinematic_AAZ,OldY)==0x39c);static_assert(offsetof(Cinematic_AAZ,Flag)==0x3a8);
struct SelectionNode_AAZ {SelectionNode_AAZ* Next;void* Prev;void* Object;};static_assert(offsetof(SelectionNode_AAZ,Next)==0);static_assert(offsetof(SelectionNode_AAZ,Object)==0x10);
struct SelectedList_AAZ {void* Vtable;SelectionNode_AAZ* Head;std::uint64_t Size;};static_assert(offsetof(SelectedList_AAZ,Head)==8);static_assert(offsetof(SelectedList_AAZ,Size)==0x10);
SelectedList_AAZ* Selected_List_AAZ(void* mode){ // signature from 1402cc14d/1402cc340: RCX mode, slot 66, RAX pointer.
 using Fn=SelectedList_AAZ*(*)(void*);return (*static_cast<Fn**>(mode))[66](mode);}
struct CampaignMode_AAZ {std::uint8_t Pad[0x44];std::int32_t Kind;};static_assert(offsetof(CampaignMode_AAZ,Kind)==0x44);
struct CampaignButton_AAZ {std::uint8_t Pad[0xa8];std::uint32_t Type;};static_assert(offsetof(CampaignButton_AAZ,Type)==0xa8);
struct PlanetRecord_AAZ {void* Object;std::uint8_t Pad[0x180];};static_assert(sizeof(PlanetRecord_AAZ)==0x188);static_assert(offsetof(PlanetRecord_AAZ,Object)==0);
struct CampaignUI_AAZ {std::uint8_t Pad[0xde0];PlanetRecord_AAZ* Records;std::uint8_t Padee8[0x1c0];void* Model;std::uint8_t Padfb0[0x1080];LinkedObject_AAZ* Hover;std::uint8_t Pad2038[0x118];void* Selection;std::uint8_t Pad2158[0x48];CampaignButton_AAZ* Button;std::uint8_t CallbackPending;std::uint8_t Pad21a9[0x627];void(*Callback)();std::uint8_t Pad27d8[0x108];void* Dialog28e0;std::uint8_t Pad28e8[0x20];void* Dialog2908;std::uint8_t Pad2910[0x20];void* Dialog2930;std::uint8_t Pad2938[0xfb];std::uint8_t Flag2a33,Modal;std::uint8_t Pad2a35[0xd3];std::uint8_t Flag2b08;std::uint8_t Pad2b09[0x4f];std::uint8_t Flag2b58;std::uint8_t Pad2b59[0x17];std::uint8_t Flag2b70;};
static_assert(offsetof(CampaignUI_AAZ,Records)==0xde0);static_assert(offsetof(CampaignUI_AAZ,Model)==0xfa8);static_assert(offsetof(CampaignUI_AAZ,Hover)==0x2030);static_assert(offsetof(CampaignUI_AAZ,Selection)==0x2150);static_assert(offsetof(CampaignUI_AAZ,Button)==0x21a0);static_assert(offsetof(CampaignUI_AAZ,CallbackPending)==0x21a8);static_assert(offsetof(CampaignUI_AAZ,Callback)==0x27d0);static_assert(offsetof(CampaignUI_AAZ,Dialog28e0)==0x28e0);static_assert(offsetof(CampaignUI_AAZ,Dialog2908)==0x2908);static_assert(offsetof(CampaignUI_AAZ,Dialog2930)==0x2930);static_assert(offsetof(CampaignUI_AAZ,Flag2a33)==0x2a33);static_assert(offsetof(CampaignUI_AAZ,Modal)==0x2a34);static_assert(offsetof(CampaignUI_AAZ,Flag2b08)==0x2b08);static_assert(offsetof(CampaignUI_AAZ,Flag2b58)==0x2b58);static_assert(offsetof(CampaignUI_AAZ,Flag2b70)==0x2b70);
}
namespace leaf {
bool Begin_Or_Cycle_Cinematic_AAZ(void* self,std::int32_t key){auto* s=static_cast<Cinematic_AAZ*>(self);
 if(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()))return false;if(s->Locked)return true;if(!s->Cycling&&s->State)s->State=0;
 if(Find_Key_Binding_BZ(player_profile::Field<void>(&PlayerProfileClass::KeySettings),key)!=0x4e)return false;s->Pending=0;
 if(!*engine::modes::Manager_Field<void*,0x38>()||!*engine::tutorial::Field<std::uint8_t>(0x29c)||*engine::tutorial::Field<std::uint8_t>(0x42))return false;
 if(s->State!=3){s->Flag=0;CURSORINFO cursor;cursor.cbSize=0x18;cursor.flags=0;std::int32_t x=0,y=0;
 if((*reimpl::at<BOOL(WINAPI*)(PCURSORINFO)>(reimpl::Import::USER32_GetCursorInfo))(&cursor)){x=cursor.ptScreenPos.x;y=cursor.ptScreenPos.y;}s->X=static_cast<float>(x);s->Y=static_cast<float>(y);s->OldX=s->X;s->OldY=s->Y;
 if(s->State>1){Reset_State_Block(self);return true;}bool success=Start_Group_Cinematic_AAP(self);
 if(!success){Reset_State_Block(self);void* mode=*engine::modes::Manager_Field<void*,0x38>();if(mode){auto* list=Selected_List_AAZ(mode);if(list&&list->Size){void* selected=list->Head->Next->Object;if(selected){s->Selected=selected;success=Set_Selected_Object_Camera_XM(self,mode,selected);}}}
 if(!success)success=Initialize_Chase_Camera_XN(self,*engine::modes::Manager_Field<void*,0x38>());if(!success){Reset_State_Block(self);s->Camera=nullptr;s->Target=nullptr;s->Index=0;success=Start_Interesting_Object_Cinematic_AAP(self,1);}}
 if(!success)return false;s->State=3;s->Cycling=1;return true;}
 if(Start_Group_Cinematic_AAP(self))return true;
 if(s->Cycling&&s->State){void* mode=*engine::modes::Manager_Field<void*,0x38>();auto* list=Selected_List_AAZ(mode);if(list&&list->Size){auto* head=list->Head;auto* first=head->Next;auto* found=first;while(found!=head&&found->Object!=s->Selected)found=found->Next;
 void* selected=nullptr;if(found==head)selected=first->Object;else {auto* node=found->Next;while(node!=head&&!node->Object)node=node->Next;if(node!=head)selected=node->Object;else {node=first;while(node!=found&&!node->Object)node=node->Next;if(node!=found)selected=node->Object;}}
 if(selected){s->Selected=selected;if(Set_Selected_Object_Camera_XM(self,mode,selected))return true;}else s->Selected=nullptr;}}
 if(Initialize_Chase_Camera_XN(self,*engine::modes::Manager_Field<void*,0x38>()))return true;return s->Camera&&s->Cycling&&s->State&&Start_Interesting_Object_Cinematic_AAP(self,0);
}
REIMPL_REPLACE(0x1402cc080,leaf::Begin_Or_Cycle_Cinematic_AAZ);
void Process_Campaign_Selection_AAZ(void* self){auto* s=static_cast<CampaignUI_AAZ*>(self);game_stl::String name;name.Size=0;name.Capacity=15;*reinterpret_cast<std::uint64_t*>(name.Buffer)=0;
 if(Story_Event_Allowed_CF(engine::tutorial::Field<void>(0x0),4,&name,&name)){
 if((engine::graphics::Galactic_Camera<CampaignMode_AAZ>())->Kind==0&&!s->Flag2a33){bool select=true;void* hovered=s->Hover;if(!hovered||s->Hover->Kind==-1){auto* button=s->Button;if(!button||((button->Type-0x1f2u)&0xffffffeeu)||button->Type==0x203){hovered=nullptr;select=false;}
 else {const auto index=reimpl::original<std::int32_t(*)(void*,std::int32_t)>(0x14034c770)(button,0);hovered=s->Records[index].Object;}}
 if(select)Select_Campaign_Planet_AAO(self,hovered,0);}
 if(s->Selection){const auto mode=(engine::graphics::Galactic_Camera<CampaignMode_AAZ>())->Kind;
 if(mode==3){Stop_Planet_Zoom_CQ(engine::graphics::Galactic_Camera<void>());if(s->Model)Set_Model_Animation_State_RO(s->Model,5,0,0,0.0f,1.0f,static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()),0);if(s->Modal)Close_Campaign_Modal_AAC(self);}
 else if(!s->Flag2b58&&!s->Dialog2908&&!s->Flag2b08&&!s->Dialog28e0&&!s->Dialog2930&&!s->Modal&&!s->Flag2b70&&mode==0){Start_Planet_Zoom_YE(engine::graphics::Galactic_Camera<void>(),s->Selection,nullptr,0);Link_Owner_Matching_Objects_TC(self,s->Selection);
 if(!reimpl::original<bool(*)(void*)>(0x14030a6a0)(self)){Populate_Object_Tooltip_AAO(self,s->Selection,1);if(s->Model)Set_Model_Animation_State_RO(s->Model,2,0,0,0.0f,1.0f,static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()),0);}}
 Select_Component_UC(self,nullptr,0,0);
 if(s->CallbackPending&&s->Callback){ // signature from call site 1403e4c58: no argument register is defined after 1403def00.
 s->Callback();s->CallbackPending=0;}}
 }if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
}
REIMPL_REPLACE(0x1403e49f0,leaf::Process_Campaign_Selection_AAZ);
}

#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
namespace {
struct UIEvent_AAZ {std::int32_t Type;std::uint32_t Pad;game_stl::String Name;std::uint8_t Active;};static_assert(offsetof(UIEvent_AAZ,Type)==0);static_assert(offsetof(UIEvent_AAZ,Name)==8);static_assert(offsetof(UIEvent_AAZ,Active)==0x28);
struct InspectionRecord_AAZ {Position_AAZ* Object;std::uint8_t Pad[0x1a0];};static_assert(sizeof(InspectionRecord_AAZ)==0x1a8);static_assert(offsetof(InspectionRecord_AAZ,Object)==0);
std::int32_t Inspection_Max_AAZ(){return static_cast<std::int32_t>(*reimpl::at<InspectionRecord_AAZ*>(0x140a62540)-*reimpl::at<InspectionRecord_AAZ*>(0x140a62538))-6;}
}
namespace leaf {
void Handle_Planet_Inspection_Event_AAZ(void* event){auto* e=static_cast<UIEvent_AAZ*>(event);if(!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12230)))return;
 const auto close=reimpl::original<void(*)()>(0x140118390);auto matches=[&](const char* text,std::uint64_t length){return e->Name.Size==length&&std::memcmp(e->Name.c_str(),text,length)==0;};
 if(e->Type==0){close();return;}
 if(e->Type==1){
 if(matches("IDC_BUTTON_EXIT",15))close();
 if(matches("IDC_BUTTON_NEXT",15)){auto maximum=Inspection_Max_AAZ();if(maximum<0)maximum=0;auto& offset=*reimpl::at<std::int32_t>(0x140a62598);offset=static_cast<std::int32_t>(static_cast<std::uint32_t>(offset)+1);if(offset<0)offset=0;else if(offset>maximum)offset=maximum;Refresh_Planet_Slots_YM();}
 if(matches("IDC_BUTTON_BACK",15)){auto maximum=Inspection_Max_AAZ();if(maximum<0)maximum=0;auto& offset=*reimpl::at<std::int32_t>(0x140a62598);auto previous=static_cast<std::int32_t>(static_cast<std::uint32_t>(offset)-1);offset=0;if(previous>=0)offset=previous>maximum?maximum:previous;Refresh_Planet_Slots_YM();}
 if(matches("IDC_BUTTON_PLANETARY",20)){Sort_Inspection_By_Key_VU(1);Refresh_Planet_Slots_YM();}
 if(matches("IDC_BUTTON_TOTAL_INCOME",23)){Sort_Inspection_By_Key_VU(5);Refresh_Planet_Slots_YM();}
 if(matches("IDC_BUTTON_POP_CAP",18)){Sort_Inspection_By_Key_VU(6);Refresh_Planet_Slots_YM();}
 if(matches("IDC_BUTTON_PRODUCING",20)){Sort_Inspection_By_Key_VU(7);Refresh_Planet_Slots_YM();}
 if(matches("IDC_BUTTON_UPGRADES",19)){Sort_Inspection_By_Key_VU(8);Refresh_Planet_Slots_YM();}return;}
 if(e->Type==2){if(!e->Active)return;
 if(matches("IDC_DROID_LOG_RADIO",19)){close();Show_Droid_Log_Dialog_VG();}
 else if(matches("IDC_DATA_CHART_RADIO",20)){close();Show_Campaign_Chart_XK();}
 else if(matches("IDC_TECH_TREE_RADIO",19)){close();Initialize_Tech_Tree_Dialog_VB();}
 else if(matches("IDC_SUMMARY_SCREEN_RADIO",24)||matches("IDC_PRODUCTION_RADIO",20))return;
 else if(matches("IDC_FLEETS_RADIO",16)){close();Open_Fleet_Summary_YY(*engine::modes::Manager_Field<void*,0x38>());}
 else if(matches("IDC_ECONOMY_RADIO",17)){close();Open_Income_Summary_YZ(*engine::modes::Manager_Field<void*,0x38>(),0,0,0);}return;}
 if(e->Type==4){if(!matches("IDC_SCROLLBAR_SLIDER",20))return;game_stl::String name;name.Pointer=static_cast<char*>(game_stl::Game_New(32));name.Size=20;name.Capacity=31;std::memcpy(name.Pointer,"IDC_SCROLLBAR_SLIDER",21);
 const float value=Find_Float_Field_By_Id_And_Key(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12230),reinterpret_cast<const std::string*>(&name));if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
 const auto index=static_cast<std::int32_t>(static_cast<float>(Inspection_Max_AAZ())*value+0.5f);if(index!=*reimpl::at<std::int32_t>(0x140a62598)){*reimpl::at<std::int32_t>(0x140a62598)=index;Refresh_Planet_Slots_YM();}return;}
 if(e->Type==17&&e->Active==1&&std::strstr(e->Name.c_str(),"IDC_PLANET_ICON")&&!*engine::ui::Command_Bar_At<std::uint8_t,0x140b2a993>()){
 const auto character=static_cast<std::int8_t>(e->Name.c_str()[e->Name.Size-1]);const auto index=static_cast<std::int32_t>(static_cast<std::uint32_t>(*reimpl::at<std::int32_t>(0x140a62598))+character-0x30u);
 const auto count=(*reimpl::at<std::uintptr_t>(0x140a62378)-*reimpl::at<std::uintptr_t>(0x140a62370))>>3;
 if(index>=0&&index<static_cast<std::int32_t>(count)){auto* object=(*reimpl::at<InspectionRecord_AAZ*>(0x140a62538))[index].Object;Select_Campaign_Planet_AAO(engine::ui::Command_Bar_At<void,0x140b27f60>(),object,0);float position[3]{object->X,object->Y,object->Z};Set_Camera_Ray_Target_TB(engine::tutorial::Field<void>(0x0),position);close();}}
}
REIMPL_REPLACE(0x140118410,leaf::Handle_Planet_Inspection_Event_AAZ);
}

#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cy/leaf_api_cy.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
namespace {
struct DynamicInts_AAZ {void* Vtable;std::int32_t* Data;std::int32_t Count;std::uint32_t Capacity;};static_assert(sizeof(DynamicInts_AAZ)==0x18);
struct FleetEvent_AAZ {std::uint8_t Pad[0x24];std::int32_t Player;std::uint8_t Pad28[8];DynamicInts_AAZ Ids;std::uint8_t Tail[0x20];};static_assert(sizeof(FleetEvent_AAZ)==0x68);static_assert(offsetof(FleetEvent_AAZ,Player)==0x24);static_assert(offsetof(FleetEvent_AAZ,Ids)==0x30);
struct OwnerChain_AAZ {std::uint8_t Pad[0x28];OwnerChain_AAZ* Parent;std::uint8_t Pad30[0x32];std::uint8_t Disabled;};static_assert(offsetof(OwnerChain_AAZ,Parent)==0x28);static_assert(offsetof(OwnerChain_AAZ,Disabled)==0x62);
struct FleetController_AAZ {std::uint8_t Pad[0x38];OwnerChain_AAZ* Parent;std::uint8_t Pad40[0xf8];game_stl::Vector<void*> Pending;};static_assert(offsetof(FleetController_AAZ,Parent)==0x38);static_assert(offsetof(FleetController_AAZ,Pending)==0x138);
struct FleetObject_AAZ {std::uint8_t Pad[0x50];std::uint32_t Id;std::uint8_t Pad54[4];std::int32_t Owner;std::uint8_t Pad5c[0x23c];void* Type;std::uint8_t Pad2a0[0x10];FleetObject_AAZ* Link;std::uint8_t Pad2b8[0x7d];std::int8_t Kind;std::uint8_t Pad336;std::int8_t FleetKind;};
static_assert(offsetof(FleetObject_AAZ,Id)==0x50);static_assert(offsetof(FleetObject_AAZ,Owner)==0x58);static_assert(offsetof(FleetObject_AAZ,Type)==0x298);static_assert(offsetof(FleetObject_AAZ,Link)==0x2b0);static_assert(offsetof(FleetObject_AAZ,Kind)==0x335);static_assert(offsetof(FleetObject_AAZ,FleetKind)==0x337);
void Smart_Slot_AAZ(void* object,std::size_t slot){using Fn=void(*)(void*);(*static_cast<Fn**>(object))[slot](object);}
void* Query_Behavior_AAZ(void* object,std::uint32_t id){using Fn=void*(*)(void*,std::uint32_t);return (*static_cast<Fn**>(object))[2](object,id);}
struct PlayerIndex_AAZ {std::uint8_t Pad[0x4c];std::int32_t Index;};static_assert(offsetof(PlayerIndex_AAZ,Index)==0x4c);
}
namespace leaf {
void Update_Fleet_Movement_AAZ(void* self,void* object){auto* s=static_cast<FleetController_AAZ*>(self);auto* current=s->Pending.First;
 while(current!=s->Pending.Last){if((Query_Movement_Complete_CY(*current)&0xff)==0){++current;continue;}
 auto* end=s->Pending.Last;for(auto* source=current+1;source!=end;++source){void*& destination=source[-1];if(destination!=*source){if(destination)Smart_Slot_AAZ(destination,1);destination=*source;if(destination)Smart_Slot_AAZ(destination,0);}}
 end=s->Pending.Last;if(end[-1])Smart_Slot_AAZ(end[-1],1);--s->Pending.Last;}
 // signature from 14068fe5b/fe6d/fe8e: RCX smart-pointer object; slots 1 release and 0 add-ref.
 auto* o=static_cast<FleetObject_AAZ*>(object);if(s->Parent->Parent->Parent->Parent->Disabled||!Linked_Container_Handled_OW(self,object)||Candidate_Already_Handled_NF(self,object)||o->FleetKind==-1||!o->Link||o->Link->Kind!=-1)return;
 // signature from call sites 14068ff51/14068ff90: RCX receiver and EDX behavior id; slot 2.
 void* behavior=Query_Behavior_AAZ(object,0x12);const bool allowed=!behavior||(Get_Nested_Byte_Flag_RX(behavior)&0xff)!=0;auto* outer=o->Link->Link;if(!outer||!allowed)return;
 if(Count_Entries_Without_Flag2_Entry(Query_Behavior_AAZ(outer,3),outer)>=*engine::config::Game_Constants_Field<std::int32_t,0x10c8>()||!(Flag_B9_Or_Linked_2C8_Entry(outer->Type,outer)&0xff))return;
 auto* player=static_cast<PlayerIndex_AAZ*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),o->Owner));
 if(player)events::Try_Land_From_Fleet(outer->Id,o->Link->Id,o->Id,player->Index);
}
REIMPL_REPLACE(0x14068fde0,leaf::Update_Fleet_Movement_AAZ);
}

#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include <limits>
namespace {
struct HighlightType_AAZ {std::uint8_t Pad[0x1fe8];std::int32_t Category;};static_assert(offsetof(HighlightType_AAZ,Category)==0x1fe8);
struct HighlightStatus_AAZ {std::uint8_t Pad[0x5c];float Value;};static_assert(offsetof(HighlightStatus_AAZ,Value)==0x5c);
struct HighlightState_AAZ {std::uint8_t Pad[0x320];float Position[3];std::uint8_t Pad32c[0xc];std::int32_t Bone;};static_assert(offsetof(HighlightState_AAZ,Position)==0x320);static_assert(offsetof(HighlightState_AAZ,Bone)==0x338);
struct HighlightObject_AAZ {std::uint8_t Pad[0x18];std::uint8_t Reference[0x40];std::int32_t Owner;std::uint8_t Pad5c[0x1c];float Position[3];std::uint8_t Pad84[0x64];HighlightStatus_AAZ* Status;std::uint8_t Padf0[0x10];HighlightState_AAZ* State;std::uint8_t Pad108[0x190];HighlightType_AAZ* Type;void* Render;std::uint8_t Pad2a8[0x92];std::int8_t Kind;};
static_assert(offsetof(HighlightObject_AAZ,Reference)==0x18);static_assert(offsetof(HighlightObject_AAZ,Owner)==0x58);static_assert(offsetof(HighlightObject_AAZ,Position)==0x78);static_assert(offsetof(HighlightObject_AAZ,Status)==0xe8);static_assert(offsetof(HighlightObject_AAZ,State)==0x100);static_assert(offsetof(HighlightObject_AAZ,Type)==0x298);static_assert(offsetof(HighlightObject_AAZ,Render)==0x2a0);static_assert(offsetof(HighlightObject_AAZ,Kind)==0x33a);
struct HighlightNode_AAZ {void* Prev;HighlightNode_AAZ* Next;void* Owner;std::uint8_t* Reference;};static_assert(offsetof(HighlightNode_AAZ,Next)==8);static_assert(offsetof(HighlightNode_AAZ,Reference)==0x18);
struct HighlightRegistry_AAZ {std::uint8_t Pad[0x40];HighlightNode_AAZ Head;};static_assert(offsetof(HighlightRegistry_AAZ,Head)==0x40);
struct HighlightBehavior_AAZ {std::uint8_t Pad[0x198];game_stl::String* Names;std::int32_t Count;std::uint8_t Pad1a4[4];game_stl::Vector<std::int32_t> Bones;game_stl::Vector<std::int32_t> Categories;float Radius;std::uint8_t Pad1dc[4];float Minimum;std::uint8_t Pad1e4[0x4c];void* Sound;};
static_assert(offsetof(HighlightBehavior_AAZ,Names)==0x198);static_assert(offsetof(HighlightBehavior_AAZ,Count)==0x1a0);static_assert(offsetof(HighlightBehavior_AAZ,Bones)==0x1a8);static_assert(offsetof(HighlightBehavior_AAZ,Categories)==0x1c0);static_assert(offsetof(HighlightBehavior_AAZ,Radius)==0x1d8);static_assert(offsetof(HighlightBehavior_AAZ,Minimum)==0x1e0);static_assert(offsetof(HighlightBehavior_AAZ,Sound)==0x230);
}
namespace leaf {
bool Select_Highlight_Target_AAZ(void* self,void* source){auto* s=static_cast<HighlightBehavior_AAZ*>(self);auto* owner=static_cast<HighlightObject_AAZ*>(source);auto* registry=static_cast<HighlightRegistry_AAZ*>((*engine::modes::Manager_Field<Manager_AAZ*,0x38>())->Objects);auto* head=&registry->Head;
 for(auto* node=head->Next;node!=head;node=node->Next){auto* target=node->Reference?reinterpret_cast<HighlightObject_AAZ*>(node->Reference-0x18):nullptr;if(!target||target->Kind==-1||target->Owner==owner->Owner||Relate_Flag_Owner_Pair_Entry(source,static_cast<std::uintptr_t>(static_cast<std::int64_t>(target->Owner)),0)==1)continue;
 const auto categories=static_cast<std::uint64_t>(s->Categories.Last-s->Categories.First);for(std::uint32_t i=0;i<categories;++i){if(target->Type->Category!=s->Categories.First[i]||!target->Status||!(target->Status->Value>s->Minimum))continue;
 const float x=target->Position[0]-owner->Position[0],y=target->Position[1]-owner->Position[1],z=target->Position[2]-owner->Position[2];if(!(s->Radius*s->Radius>=(x*x+y*y)+z*z))continue;
 if(s->Sound)Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),s->Sound,source,0.0f,0);
 auto* state=owner->State;if(state){std::int32_t best=-1;void* model=owner->Render?game::Get_Hierarchy_Model(owner->Render):nullptr;
 if(model){float distance=1e18f;const std::uint32_t invalid=0xffffffff;float px;std::memcpy(&px,&invalid,4);float py=px,pz=px;
 for(std::int32_t j=0;j<s->Count;++j){std::int32_t bone;if(static_cast<std::uint64_t>(s->Bones.Last-s->Bones.First)<static_cast<std::uint64_t>(static_cast<std::int64_t>(s->Count))){bone=Find_Owner_String_Index_RW(model,s->Names[j].c_str());if(s->Bones.Last!=s->Bones.End)*s->Bones.Last++=bone;else {const auto value=static_cast<std::uint32_t>(bone);Insert_Dword_Reallocate_TA(&s->Bones,s->Bones.Last,&value);}}else bone=s->Bones.First[j];
 if(bone>=0){float matrix[12];if(alHModel_Copy_Matrix_NF(model,bone,matrix)){px=matrix[3];py=matrix[7];pz=matrix[11];}const float dy=target->Position[1]-py,dx=target->Position[0]-px,dz=target->Position[2]-pz;const float d=(dy*dy+dx*dx)+dz*dz;if(distance>d){distance=d;best=bone;}}}}
 state->Bone=best;std::memcpy(state->Position,target->Position,12);Update_Object_Highlight_AAT(self,source);}
 if(target->Kind!=-1){ // signature from 1407165dc: RCX target, EDX 8, RAX pointer.
 reimpl::original<void(*)(void*)>(0x1404caea0)(Query_Behavior_AAZ(target,8));}Destroy_Object_ZI(target,1);return true;}}
 return false;
}
REIMPL_REPLACE(0x140716230,leaf::Select_Highlight_Target_AAZ);
}

#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
namespace {
struct ProjectileState_AAZ {std::uint8_t Pad[0x58];std::uint32_t Source;std::uint8_t Pad5c[8];float Damage;};static_assert(offsetof(ProjectileState_AAZ,Source)==0x58);static_assert(offsetof(ProjectileState_AAZ,Damage)==0x64);
struct ProjectileType_AAZ {std::uint8_t Pad[0x6c];std::uint8_t Disable,Repair,Distract,Capture;std::uint8_t Pad70;std::uint8_t Invulnerable;std::uint8_t Pad72[0x35];std::uint8_t Infect;std::uint8_t Pada8[3];std::uint8_t Ion;std::uint8_t Padac[0x3d0];float Radius,Area;std::uint8_t Pad484[0x54];float IonDuration;std::uint8_t Pad4dc[0xdd4];void* Sound;std::uint8_t Pad12b8[8];void* DeflectSound;std::uint8_t Pad12c8[0x1168];std::int32_t Modifier;};
static_assert(offsetof(ProjectileType_AAZ,Disable)==0x6c);static_assert(offsetof(ProjectileType_AAZ,Repair)==0x6d);static_assert(offsetof(ProjectileType_AAZ,Distract)==0x6e);static_assert(offsetof(ProjectileType_AAZ,Capture)==0x6f);static_assert(offsetof(ProjectileType_AAZ,Invulnerable)==0x71);static_assert(offsetof(ProjectileType_AAZ,Infect)==0xa7);static_assert(offsetof(ProjectileType_AAZ,Ion)==0xab);static_assert(offsetof(ProjectileType_AAZ,Radius)==0x47c);static_assert(offsetof(ProjectileType_AAZ,Area)==0x480);static_assert(offsetof(ProjectileType_AAZ,IonDuration)==0x4d8);static_assert(offsetof(ProjectileType_AAZ,Sound)==0x12b0);static_assert(offsetof(ProjectileType_AAZ,DeflectSound)==0x12c0);static_assert(offsetof(ProjectileType_AAZ,Modifier)==0x2430);
struct Projectile_AAZ {std::uint8_t Pad[0xe8];ProjectileState_AAZ* State;std::uint8_t Padf0[0x10];std::uint8_t* Special;std::uint8_t Pad108[0x190];ProjectileType_AAZ* Type;};static_assert(offsetof(Projectile_AAZ,State)==0xe8);static_assert(offsetof(Projectile_AAZ,Special)==0x100);static_assert(offsetof(Projectile_AAZ,Type)==0x298);
struct Impact_AAZ {std::uint8_t Pad[0xc];float Normal[3];float Position[3];};static_assert(offsetof(Impact_AAZ,Normal)==0xc);static_assert(offsetof(Impact_AAZ,Position)==0x18);
struct InfectionRecord_AAZ {std::uint8_t Pad[0x88];std::int32_t Id;};static_assert(offsetof(InfectionRecord_AAZ,Id)==0x88);
struct InfectionDefinition_AAZ {std::uint8_t Pad[0x1a8];std::uint32_t Flags;std::uint8_t Pad1ac[0x14];std::uint64_t Values;std::uint32_t ValueC8,ValueCC;float Duration;std::uint8_t Pad1d4[0xc];void* Type;};
static_assert(offsetof(InfectionDefinition_AAZ,Flags)==0x1a8);static_assert(offsetof(InfectionDefinition_AAZ,Values)==0x1c0);static_assert(offsetof(InfectionDefinition_AAZ,ValueC8)==0x1c8);static_assert(offsetof(InfectionDefinition_AAZ,ValueCC)==0x1cc);static_assert(offsetof(InfectionDefinition_AAZ,Duration)==0x1d0);static_assert(offsetof(InfectionDefinition_AAZ,Type)==0x1e0);
struct InfectionState_AAZ {std::uint8_t Pad[8];std::int32_t Frames;std::uint8_t Padc[4];std::uint64_t Values;std::uint32_t Value18,Flags;float Duration;std::uint8_t Pad24[4];void* Type;std::uint32_t Value30,ObjectId;};
static_assert(offsetof(InfectionState_AAZ,Frames)==8);static_assert(offsetof(InfectionState_AAZ,Values)==0x10);static_assert(offsetof(InfectionState_AAZ,Value18)==0x18);static_assert(offsetof(InfectionState_AAZ,Flags)==0x1c);static_assert(offsetof(InfectionState_AAZ,Duration)==0x20);static_assert(offsetof(InfectionState_AAZ,Type)==0x28);static_assert(offsetof(InfectionState_AAZ,Value30)==0x30);static_assert(offsetof(InfectionState_AAZ,ObjectId)==0x34);
struct InfectionTarget_AAZ {std::uint8_t Pad[0x218];InfectionState_AAZ* State;};static_assert(offsetof(InfectionTarget_AAZ,State)==0x218);
}
namespace leaf {
void Apply_Projectile_Impact_AAZ(void* self,void* projectile,void* impact,void* target,const char* name){auto* p=static_cast<Projectile_AAZ*>(projectile);auto* state=p->State;auto* type=p->Type;if(!state)return;auto* hit=static_cast<Impact_AAZ*>(impact);float damage=state->Damage;if(damage==0.0f&&type->Radius>0.0f&&type->Area>0.0f)damage=type->Radius;
 float fraction=1.0f;std::uint8_t output=0;game_stl::String bone;bone.Size=0;bone.Capacity=15;*reinterpret_cast<std::uint64_t*>(bone.Buffer)=0;
 Apply_Projectile_Damage_ZJ(self,projectile,target,damage,0,hit->Position,name,hit->Normal,&fraction,0.0f,&bone,&output);
 void* sound=(0.75f>=fraction&&type->DeflectSound)?type->DeflectSound:type->Sound;if(sound)Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,hit->Position,projectile,0.0f,0);
 if(type->Radius>0.0f&&type->Area>0.0f&&!output)Apply_Area_Damage_ZJ(self,projectile,hit->Position,target,bone.c_str());
 if(type->Disable==1)Apply_Radius_Behavior_Disable_AAT(self,type);if(type->Distract==1)Distract_Nearby_Objects_AAH(self,type);if(type->Repair==1)Repair_Nearby_Allies_AAI(self,type);if(type->Capture==1)Capture_Nearby_Units_AAS(self,type);if(type->Invulnerable==1)Apply_Invulnerability_WS(self,type);if(type->Modifier)Apply_Radius_Modifier_AAG(self,type);
 if(type->Ion==1){if(type->IonDuration==0.0f){void* ion=Query_Behavior_AAZ(target,0x45);if(ion)Apply_Ion_Stun_ZT(ion,target,type);}else Apply_Radial_Ion_Stun_AAB(self,type);}
 if(type->Infect==1){auto* source=static_cast<Projectile_AAZ*>(collision::Find_Object_By_Id((*engine::modes::Manager_Field<Manager_AAZ*,0x38>())->Objects,state->Source));if(source&&target){auto* record=static_cast<InfectionRecord_AAZ*>(Scan_Records_From_Index_Entry(source,0x42));if(record){auto* definition=static_cast<InfectionDefinition_AAZ*>(Find_Entry_By_Id_38(source->Special+8,record->Id));if(definition){void* behavior=Query_Behavior_AAZ(target,0x54);
 if(behavior){ // signature from 1404cb536: RCX behavior only; slot 23, RDX vtable scratch.
 Smart_Slot_AAZ(behavior,23);}else {game_stl::String key;key.Size=9;key.Capacity=15;std::memcpy(key.Buffer,"INFECTION",10);void* created=Create_Named_Behavior_NL(&key);if(key.Capacity>=16)game_stl::Deallocate_Bytes(key.Pointer,key.Capacity+1);key.Size=0;key.Capacity=15;key.Buffer[0]=0;if(created)Attach_Behavior_PU(target,created,0);}
 auto* infection=static_cast<InfectionTarget_AAZ*>(target)->State;if(infection){void* created=Create_Attached_Object_AAD(target,definition->Type);if(created)infection->ObjectId=static_cast<ObjectId_AAZ*>(created)->Id;infection->Frames=static_cast<std::int32_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*definition->Duration);infection->Flags=definition->Flags;infection->Values=definition->Values;infection->Value18=definition->ValueC8;infection->Duration=definition->Duration;infection->Type=definition->Type;infection->Value30=definition->ValueCC;}
 }}}}if(bone.Capacity>=16)game_stl::Deallocate_Bytes(bone.Pointer,bone.Capacity+1);
}
REIMPL_REPLACE(0x1404cb280,leaf::Apply_Projectile_Impact_AAZ);
}

#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
namespace {
// Attack-order state and owner fields used by 14062eeb0 (original class name unknown).
struct AttackType_AAZ {std::uint8_t Pad[0x9e];std::uint8_t Repeat;std::uint8_t Pad9f[5];std::uint8_t Timed;std::uint8_t Pada5[10];std::uint8_t Mobile;};
static_assert(offsetof(AttackType_AAZ,Repeat)==0x9e);static_assert(offsetof(AttackType_AAZ,Timed)==0xa4);static_assert(offsetof(AttackType_AAZ,Mobile)==0xaf);
struct AttackOrder_AAZ {std::uint8_t Pad[8];void* Target;void* Attachment;std::int32_t State;std::uint8_t Pad1c[0x12c];void* Previous;};
static_assert(offsetof(AttackOrder_AAZ,Target)==8);static_assert(offsetof(AttackOrder_AAZ,Attachment)==0x10);static_assert(offsetof(AttackOrder_AAZ,State)==0x18);static_assert(offsetof(AttackOrder_AAZ,Previous)==0x148);
struct AttackQueue_AAZ {std::uint8_t Pad[0x1f0];void* Queue;};static_assert(offsetof(AttackQueue_AAZ,Queue)==0x1f0);
struct AttackObject_AAZ {std::uint8_t Pad[0x58];std::int32_t Owner;std::uint8_t Pad5c[0x1c];float Position[3];std::uint8_t Pad84[0x24];AttackQueue_AAZ* Queue;std::uint8_t Padb0[0x40];AttackOrder_AAZ* Order;std::uint8_t Padf8[0x1a0];AttackType_AAZ* Type;std::uint8_t Pad2a0[0x93];std::int8_t Kind;std::uint8_t Pad334[0x14];std::int8_t Transport;std::uint8_t Pad349[0x57];std::uint8_t Flags;std::uint8_t Pad3a1[6];std::uint8_t Disabled;std::uint8_t Pad3a8[12];std::uint8_t Dead;};
static_assert(offsetof(AttackObject_AAZ,Owner)==0x58);static_assert(offsetof(AttackObject_AAZ,Position)==0x78);static_assert(offsetof(AttackObject_AAZ,Queue)==0xa8);static_assert(offsetof(AttackObject_AAZ,Order)==0xf0);static_assert(offsetof(AttackObject_AAZ,Type)==0x298);static_assert(offsetof(AttackObject_AAZ,Kind)==0x333);static_assert(offsetof(AttackObject_AAZ,Transport)==0x348);static_assert(offsetof(AttackObject_AAZ,Flags)==0x3a0);static_assert(offsetof(AttackObject_AAZ,Disabled)==0x3a7);static_assert(offsetof(AttackObject_AAZ,Dead)==0x3b4);
struct AttackBehavior_AAZ {std::uint8_t Pad[0x28];AttackObject_AAZ* Object;};static_assert(offsetof(AttackBehavior_AAZ,Object)==0x28);
template<class F> F Attack_Slot_AAZ(void* p,std::size_t slot){return (*static_cast<F**>(p))[slot];}
}
namespace leaf {
std::uint32_t Update_Attack_Order_AAZ(void* self,std::uint32_t frame){auto* s=static_cast<AttackBehavior_AAZ*>(self);auto* order=s->Object->Order;
 Clear_Pending_Record_Entry(self);auto* queue=s->Object->Queue;
 // Signatures from call sites 14062eee9/ef5a/ef71/ef90: RCX self, RDX target, R8 attachment, R9B and stack byte flags. R9 vtable scratch is excluded.
 using Predicate=bool(*)(void*);using Pair=bool(*)(void*,void*,void*);using GetState=std::int32_t(*)(void*);using SetState=void(*)(void*,std::uint32_t);using Target=void*(*)(void*);using Special=std::uint8_t(*)(void*,void*);
 if(!Attack_Slot_AAZ<Predicate>(self,33)(self)&&queue&&queue->Queue){std::int32_t index=-1;void* target=Find_Queued_Target_CF(queue->Queue,&index,0);if(target&&reimpl::original<bool(*)(void*)>(0x1405680b0)(target)){void* attachment=index>=0?reimpl::original<void*(*)(void*,std::int32_t)>(0x140396cb0)(target,index):nullptr;if(Attack_Slot_AAZ<Pair>(self,44)(self,target,attachment)&&!Attack_Slot_AAZ<Pair>(self,45)(self,target,attachment))Attack_Slot_AAZ<void(*)(void*,void*,void*,std::uint8_t,std::uint8_t)>(self,26)(self,target,attachment,1,1);}}
 if(!order->Target){if(Attack_Slot_AAZ<GetState>(self,30)(self))Attack_Slot_AAZ<void(*)(void*,std::uint8_t)>(self,27)(self,1);float rating=-1.0f;void* attachment=nullptr;std::uint8_t flag=0;void* target=Choose_Order_Target_AAS(self,frame,&attachment,&flag,&rating);if(target)Dispatch_Attack_WB(s->Object,target,0,0,0,0xffffffff,0);return 0x650000;}
 auto* target=static_cast<AttackObject_AAZ*>(order->Target);
 if(target->Disabled||target->Dead||(target->Flags&0x42)||(leaf::Timeout_Check_Field_2BC_Entry(target)&&!s->Object->Type->Timed)||Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),s->Object->Owner,order->Target,1)){Attack_Slot_AAZ<void(*)(void*,std::uint8_t)>(self,27)(self,order->Target==order->Previous);return 0x650000;}
 if(!Attack_Slot_AAZ<Predicate>(self,33)(self)&&(GameObject_Can_Move_OT(s->Object)||!Byte_D1_Of_Ptr_298_Or_Zero(s->Object)||s->Object->Type->Mobile)){void* current=order->Target;float range=1e18f;std::int32_t reason=0;const bool valid=Validate_Attack_Target_WL(self,current,&range,&reason);const bool cost=Recovery_Cost_Fits_PB(self,current);if(!valid||(!cost&&range!=1.0f)){float rating=-1.0f;void* attachment=nullptr;std::uint8_t flag=0;void* chosen=Choose_Order_Target_AAS(self,frame,&attachment,&flag,&rating);if(!chosen&&!valid){Attack_Slot_AAZ<SetState>(self,27)(self,0);return 0x650000;}if(chosen&&chosen!=current&&(!valid||Prefer_Target_AAG(self,chosen,rating,current,range)))Dispatch_Attack_WB(s->Object,chosen,0,0,0,0xffffffff,0);}}
 // Signatures from 14062f1c7/1dc: query RCX object, EDX 1; slot 76 RCX behavior, RDX target, R8D zero.
 if(s->Object->Kind!=-1){void* behavior=Query_Behavior_AAZ(s->Object,1);if(behavior)Attack_Slot_AAZ<void(*)(void*,void*,std::uint32_t)>(behavior,76)(behavior,order->Target,0);}
 const bool eligible=Attack_Slot_AAZ<Pair>(self,44)(self,order->Target,order->Attachment)&&!Attack_Slot_AAZ<Pair>(self,45)(self,order->Target,order->Attachment);
 if(eligible){if(!GameObjectClass_Has_Active_Orders_OI(s->Object)){
 // Signatures from 14062f239/251/331/343/34f: slot 48 RCX self,RDX target -> AL; slot 29 RCX -> RAX; slots 47/31 RCX,EDX -> void; slot 30 RCX -> EAX.
 const auto special=Attack_Slot_AAZ<Special>(self,48)(self,order->Target);if(!special){auto* facing=static_cast<AttackObject_AAZ*>(Attack_Slot_AAZ<Target>(self,29)(self));if(s->Object&&facing){if(facing->Transport!=-1){void* resolved=Resolve_Transport_Target_NY(self,facing);if(resolved)facing=static_cast<AttackObject_AAZ*>(resolved);}float position[3];std::memcpy(position,facing->Position,12);
 // Rule 14 at 14062f2b9: XMM1 was stored to position; EDX=0x16 is the query argument.
 void* members=Query_Behavior_AAZ(s->Object,0x16);if(members){const auto count=collision::Interface_Member_Count(members);for(std::int32_t i=0;i<count;++i){void* member=collision::Interface_Member_At(members,i);if(member)Face_Object_Toward_PG(member,position);}}}}else Attack_Slot_AAZ<SetState>(self,47)(self,0);
 Attack_Slot_AAZ<SetState>(self,31)(self,special?3:4);if(Attack_Slot_AAZ<GetState>(self,30)(self)==3){bool reset=true;if(special==1){void* behavior=Query_Behavior_AAZ(s->Object,1);if(!behavior)reset=false;else{auto notify=Attack_Slot_AAZ<void(*)(void*,void*)>(behavior,93);void* current=Attack_Slot_AAZ<Target>(self,29)(self);notify(behavior,current);
 // 14062f387/393/39f/3ab: slot 93 RCX behavior,RDX target; preserve the cached self vtable across slot 29.
 auto* table=*static_cast<std::uintptr_t**>(self);current=reinterpret_cast<Target>(table[29])(self);if(reinterpret_cast<Special>(table[48])(self,current))reset=false;}}if(reset)Attack_Slot_AAZ<SetState>(self,31)(self,4);}}
 else Attack_Slot_AAZ<SetState>(self,31)(self,Is_Unit_Ability_Enabled_VU(s->Object,7,1)?4:2);}
 if(Attack_Slot_AAZ<GetState>(self,30)(self)==4)Attack_Slot_AAZ<void(*)(void*,std::uint8_t)>(self,47)(self,1);
 if(!eligible&&order->Target&&Attack_Slot_AAZ<GetState>(self,30)(self)!=2)Attack_Slot_AAZ<SetState>(self,31)(self,2);
 if(order->State==4&&order->Target&&order->Target==order->Previous&&static_cast<AttackObject_AAZ*>(order->Target)->Type->Repeat)Attack_Slot_AAZ<SetState>(self,31)(self,2);return 0x650000;
}
REIMPL_REPLACE(0x14062eeb0,leaf::Update_Attack_Order_AAZ);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
namespace {
struct SurfaceBounds_AAZ {std::uint8_t Pad[0xc];float Extent[3];};static_assert(offsetof(SurfaceBounds_AAZ,Extent)==0xc);
struct SurfaceChildren_AAZ {std::uint8_t Pad[0x10];void** Objects;std::int32_t Count;};static_assert(offsetof(SurfaceChildren_AAZ,Objects)==0x10);static_assert(offsetof(SurfaceChildren_AAZ,Count)==0x18);
struct SurfaceType_AAZ {std::uint8_t Pad[0x21f4];float Range;};static_assert(offsetof(SurfaceType_AAZ,Range)==0x21f4);
struct SurfaceObject_AAZ {std::uint8_t Pad[0x18];std::uint8_t Reference[0x10];void* BoundsVtable;std::uint8_t Pad30[0x48];float Position[3];std::uint8_t Pad84[4];float Heading,Pitch;std::uint8_t Pad90[0x80];SurfaceChildren_AAZ* Children;std::uint8_t Pad118[0x180];SurfaceType_AAZ* Type;std::uint8_t Pad2a0[0x10];SurfaceObject_AAZ* Link;std::uint8_t Pad2b8[0x90];std::int8_t Kind;};
static_assert(offsetof(SurfaceObject_AAZ,Reference)==0x18);static_assert(offsetof(SurfaceObject_AAZ,BoundsVtable)==0x28);static_assert(offsetof(SurfaceObject_AAZ,Position)==0x78);static_assert(offsetof(SurfaceObject_AAZ,Heading)==0x88);static_assert(offsetof(SurfaceObject_AAZ,Pitch)==0x8c);static_assert(offsetof(SurfaceObject_AAZ,Children)==0x110);static_assert(offsetof(SurfaceObject_AAZ,Type)==0x298);static_assert(offsetof(SurfaceObject_AAZ,Link)==0x2b0);static_assert(offsetof(SurfaceObject_AAZ,Kind)==0x348);
struct SurfaceNode_AAZ {SurfaceNode_AAZ* Next;SurfaceNode_AAZ* Prev;void* Owner;std::uint8_t* Object;};
struct SurfaceList_AAZ {void* Vtable;SurfaceNode_AAZ Head;std::uint64_t Count;std::uint32_t Unknown,Enabled;std::int32_t Id;std::uint8_t Padding[4];void* Context;};
static_assert(sizeof(SurfaceList_AAZ)==0x48);static_assert(offsetof(SurfaceList_AAZ,Head)==8);static_assert(offsetof(SurfaceList_AAZ,Count)==0x28);static_assert(offsetof(SurfaceList_AAZ,Unknown)==0x30);static_assert(offsetof(SurfaceList_AAZ,Enabled)==0x34);static_assert(offsetof(SurfaceList_AAZ,Id)==0x38);static_assert(offsetof(SurfaceList_AAZ,Context)==0x40);static_assert(offsetof(SurfaceNode_AAZ,Object)==0x18);
struct SurfaceMove_AAZ {float Position[3];std::uint32_t Zero;std::uint64_t Zero10;float Invalid[3];std::uint32_t Enabled;std::uint64_t Zero28,Zero30,Zero38,Zero40;std::uint32_t Zero48;std::uint32_t Flags,Zero50;float Invalid54;std::uint32_t Zero58,Zero5c,Mode;};
static_assert(sizeof(SurfaceMove_AAZ)==0x68);static_assert(offsetof(SurfaceMove_AAZ,Invalid)==0x18);static_assert(offsetof(SurfaceMove_AAZ,Enabled)==0x24);static_assert(offsetof(SurfaceMove_AAZ,Flags)==0x4c);static_assert(offsetof(SurfaceMove_AAZ,Mode)==0x60);
float Surface_Sqrt_AAZ(float v){return foundation::Square_Root(v);}
float Surface_Sin_AAZ(float v){std::uint32_t bits;std::memcpy(&bits,&v,4);return (bits&0x7f800000)>0x1d000000?foundation::Sine(v):v;}
float Surface_Cos_AAZ(float v){std::uint32_t bits;std::memcpy(&bits,&v,4);return (bits&0x7f800000)>0x1d000000?foundation::Cosine(v):1.0f;}
SurfaceBounds_AAZ* Surface_Bounds_AAZ(SurfaceObject_AAZ* p){
 // Signature from 1405031ef/3517: RCX points to embedded bounds interface +0x28; slot 1 returns RAX.
 return Attack_Slot_AAZ<SurfaceBounds_AAZ*(*)(void*)>(&p->BoundsVtable,1)(&p->BoundsVtable);
}
}
namespace leaf {
bool Check_Surface_Range_AAZ(void* self,void* source,void* target){auto* a=static_cast<SurfaceObject_AAZ*>(source);auto* b=static_cast<SurfaceObject_AAZ*>(target);auto* bounds=Surface_Bounds_AAZ(b);const float radius=Surface_Sqrt_AAZ(bounds->Extent[1]*bounds->Extent[1]+bounds->Extent[0]*bounds->Extent[0]);const float x=b->Position[0]-a->Position[0],y=b->Position[1]-a->Position[1],z=b->Position[2]-a->Position[2];const float distance=Surface_Sqrt_AAZ((x*x+y*y)+z*z);const float range=a->Type->Range;
 // COMISS/JB rejects unordered comparisons too.
 if(!(range>=distance-radius)||!(distance+radius>=range)||!Update_Surface_Effect_AAS(self,source,target))return false;if(GameObjectClass_Has_Active_Orders_OI(target))return true;
 // Constants verified at 1408007dc/pi,1408007d4/2,1408007f4/360,140819100/1.25. Keep zero products for NaN behavior.
 const float radians=(3.1415927410125732f*2.0f)/360.0f;const float pitch=radians*b->Pitch;const float sp=Surface_Sin_AAZ(pitch),cp=Surface_Cos_AAZ(pitch);const float heading=radians*b->Heading;
 const float c0=cp-sp*0.0f,c1=cp*0.0f-sp,c2=cp*0.0f+sp,c3=sp*0.0f+cp,c4=cp*0.0f+sp*0.0f,c5=cp*0.0f-sp*0.0f;const float sh=Surface_Sin_AAZ(heading),ch=Surface_Cos_AAZ(heading);
 const float m0=c1*0.0f+(c3*ch-sh*0.0f)*1.0f+(c3*sh+ch*0.0f)*0.0f;
 const float m1=c0*0.0f+(c2*ch-sh*0.0f)*1.0f+(c2*sh+ch*0.0f)*0.0f;
 const float m2=c5*0.0f+(c4*ch-sh)*1.0f+(c4*sh+ch)*0.0f;
 auto* root=b->Link?b->Link:b;bounds=Surface_Bounds_AAZ(root);float extents[3];std::memcpy(extents,bounds->Extent,12);const float size=Surface_Sqrt_AAZ(extents[0]*extents[0]+extents[1]*extents[1]);float position[3]{(m0*size)*1.25f+b->Position[0],(m1*size)*1.25f+b->Position[1],(m2*size)*1.25f+b->Position[2]};
 SurfaceList_AAZ list;reimpl::use_original_vtable(&list,0x14085b948);list.Head.Next=&list.Head;list.Head.Prev=&list.Head;list.Head.Owner=nullptr;list.Head.Object=nullptr;list.Count=0;list.Unknown=0;list.Enabled=1;list.Id=-999;list.Context=nullptr;
 // Signatures from 1405036a5/3711 and 3815: RCX object only, add-ref slot 0 and release slot 1.
 if(Attach_Intrusive_Membership_BP(&list,b->Reference,1)==1)Smart_Slot_AAZ(b,0);root=b->Link?b->Link:b;
 if(root->Kind!=-1&&root->Children){auto* children=root->Children;const std::int32_t count=children->Count;for(std::int64_t i=0;i<count;++i){if(static_cast<std::int32_t>(i)<children->Count){auto* child=static_cast<SurfaceObject_AAZ*>(children->Objects[i]);if(child&&Attach_Intrusive_Membership_BP(&list,child->Reference,1)==1)Smart_Slot_AAZ(child,0);}}}
 SurfaceMove_AAZ move;std::memcpy(move.Position,position,12);move.Zero=0;move.Zero10=0;for(float& v:move.Invalid)std::memcpy(&v,reimpl::at<void>(0x140800858),4);move.Enabled=1;move.Zero28=0;move.Zero30=0;move.Zero38=0;move.Zero40=0;move.Zero48=0;move.Flags=0x3f;move.Zero50=0;std::memcpy(&move.Invalid54,reimpl::at<void>(0x140800858),4);move.Zero58=0;move.Zero5c=0;move.Mode=0x1000001;
 Move_Object_List_ZL((*engine::modes::Manager_Field<Manager_AAZ*,0x38>())->Objects,&list,position,&move,0,0);reimpl::use_original_vtable(&list,0x14085b948);
 while(list.Head.Prev!=&list.Head){auto* reference=list.Head.Prev->Object;if(!reference||reinterpret_cast<std::uintptr_t>(reference)==0x18)break;void* node;auto* removed=static_cast<std::uint8_t*>(Take_First_Membership(&list,&node));if(removed&&reinterpret_cast<std::uintptr_t>(removed)!=0x18)Smart_Slot_AAZ(removed-0x18,1);}Set_Generic_Multi_Linked_List_Vtable_RW(&list);return true;
}
REIMPL_REPLACE(0x1405031c0,leaf::Check_Surface_Range_AAZ);
}

#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include <cwchar>
namespace {
void Copy_Load_String_AAZ(game_stl::String& out,const game_stl::String& in){const auto size=in.Size;if(size<16){std::memcpy(out.Buffer,in.c_str(),16);out.Capacity=15;}else{auto capacity=size|15;if(capacity>0x7fffffffffffffff)capacity=0x7fffffffffffffff;out.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));out.Capacity=capacity;std::memcpy(out.Pointer,in.c_str(),size+1);}out.Size=size;}
void Assign_Load_String_AAZ(game_stl::String& out,const char* text){game_stl::Construct_Empty(&out);*reinterpret_cast<std::uint64_t*>(out.Buffer)=0;leaf::Assign_String_TA(&out,text,std::strlen(text));}
}
namespace leaf {
std::uint32_t Quick_Load_Recording_AAZ(){Reset_Cursor_UU();game_stl::String fontName;fontName.Pointer=static_cast<char*>(game_stl::Game_New(32));fontName.Size=16;fontName.Capacity=31;std::memcpy(fontName.Pointer,reimpl::at<void>(0x140802df0),16);fontName.Pointer[16]=0;
 void* font=Find_Or_Load_Font_VS(engine::text::Font_Manager(),&fontName,16,1,0,0,1.0f);game_stl::Tidy(&fontName);
 const auto* configured=&engine::config::Splash_Name(engine::config::Game_Constants_Field<void,0x0>(),localization::Current_As<std::uint32_t>(),localization::Region_As<std::int32_t>());game_stl::String splash;Copy_Load_String_AAZ(splash,*configured);
 if(!splash.Size){const char* fallback="Splash.TGA";leaf::Assign_String_TA(&splash,fallback,std::strlen(fallback));}
 void* texture=Load_Texture_Wrapper_BT(splash.c_str(),1,0);
 engine::ui::Create_Splash_Rectangle(texture);
 char narrow[256];wchar_t wide[264];auto* recording=reimpl::at<game_stl::String>(0x140a10ce0);Format_Narrow_Unbounded_Flagged_IY(narrow,"  Quick Loading Recording %s...",recording->c_str());reimpl::original<std::size_t(*)(wchar_t*,const char*,std::size_t)>(0x140780628)(wide,narrow,256);
 float color[4];Copy_Float4(color,static_cast<float*>(engine::graphics::Palette_Color(10)));game_stl::WString text;text.Size=0;text.Capacity=7;*reinterpret_cast<std::uint64_t*>(text.Buffer)=0;reimpl::original<void*(*)(void*,const wchar_t*,std::uint64_t)>(0x1400228a0)(&text,wide,std::wcslen(wide));
 void* label=nullptr;if(void* storage=game_stl::Game_New(200)){float copy[4];Copy_Float4(copy,color);const float width=leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(&text),font,0);label=Construct_Positioned_Draw_Text_TZ(storage,&text,0.5f-width/2.0f,0.75f,copy,font,0,0);}
 engine::ui::Append_UI_Primitive(engine::ui::Primary_UI_Scene<void*>(),label);
 if(leaf::Begin_Render_Frame_ZO(nullptr,nullptr,1,1,1,0)) {
  Draw_All_Group_Members_UB(engine::ui::Primary_UI_Scene<void*>());
  End_Scene_Forward_RW();
  Advance_Frame_Time_AAK();
 }
 game_stl::String key;Assign_Load_String_AAZ(key,recording->c_str());auto* resolved=static_cast<game_stl::String*>(Get_Configuration_Result_VS(events::Scheduled_Field<void,0x0>(),&key));game_stl::String filename;Copy_Load_String_AAZ(filename,*resolved);game_stl::Tidy(&key);Assign_Load_String_AAZ(key,recording->c_str());const auto player=Resolve_Changed_Name_CB(events::Scheduled_Field<void,0x0>(),reinterpret_cast<const std::string*>(&key));game_stl::Tidy(&key);
 *engine::modes::Manager_Field<std::uint32_t,0xe0>()=player;*engine::modes::Manager_Field<std::uint32_t,0x80>()=1;Shutdown_Script_Globals_ZB();Reset_Lua_Debugger_RB();foundation::set_load_flag(1);const bool loaded=Load_Map_AAP(&filename,0,0xffffffff,3,1);foundation::set_load_flag(0);
 Assign_Load_String_AAZ(key,recording->c_str());leaf::Set_Flag_If_Ok_V_Entry(events::Scheduled_Field<void,0x0>(),&key,0);game_stl::Tidy(&key);
 engine::ui::Release_Splash_Rectangle();
 if(label){Remove_From_Six_Render_Lists_CE(engine::ui::Primary_UI_Scene<void*>(),label);Attack_Slot_AAZ<void*(*)(void*,std::uint32_t)>(label,0)(label,1);}if(font)Release_Cached_Raster_QJ(engine::text::Font_Manager(),font);if(loaded){engine::camera::Reset_Cinematic_Random();Start_Cinematic_AAP(engine::camera::Motion_Field<void,0x0>(),1);}
 game_stl::Tidy(&filename);game_stl::Tidy(&text);game_stl::Tidy(&splash);return loaded;
}
REIMPL_REPLACE(0x140069040,leaf::Quick_Load_Recording_AAZ);
}

#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/statics/singletons.hpp"
#include <intrin.h>
namespace {
struct FleetWeight_AAZ {std::uint32_t Index;float Cumulative;};static_assert(sizeof(FleetWeight_AAZ)==8);
struct FleetTLS_AAZ {std::uint8_t Pad[0xd4];std::int32_t Epoch;};static_assert(offsetof(FleetTLS_AAZ,Epoch)==0xd4);
struct FleetGoal_AAZ {std::uint8_t Pad[0x38];void* Manager;};static_assert(offsetof(FleetGoal_AAZ,Manager)==0x38);
struct FleetGoalOwner_AAZ {std::uint8_t Pad[0x50];FleetGoal_AAZ* Goal;};static_assert(offsetof(FleetGoalOwner_AAZ,Goal)==0x50);
struct FleetTarget_AAZ {std::uint8_t Pad[0x28];FleetGoalOwner_AAZ* Owner;};static_assert(offsetof(FleetTarget_AAZ,Owner)==0x28);
struct FleetContext_AAZ {std::uint8_t Pad[0x88];void* Budget;};static_assert(offsetof(FleetContext_AAZ,Budget)==0x88);
struct FleetPlan_AAZ {std::uint8_t Pad[0x28];std::uint8_t Listener[0x38];game_stl::Vector<void*> Types;game_stl::Vector<void*> Objects;game_stl::Vector<std::int32_t> Counts;std::uint8_t Pada8[0x40];void* Table;FleetContext_AAZ* Context;std::uint8_t Padf8[0x28];void* Container;};
static_assert(offsetof(FleetPlan_AAZ,Listener)==0x28);static_assert(offsetof(FleetPlan_AAZ,Types)==0x60);static_assert(offsetof(FleetPlan_AAZ,Objects)==0x78);static_assert(offsetof(FleetPlan_AAZ,Counts)==0x90);static_assert(offsetof(FleetPlan_AAZ,Table)==0xe8);static_assert(offsetof(FleetPlan_AAZ,Context)==0xf0);static_assert(offsetof(FleetPlan_AAZ,Container)==0x120);
struct FleetSignalObject_AAZ {std::uint8_t Pad[0x38];std::uint8_t Signals[0x18];std::uint32_t Id;std::uint8_t Pad54[0x25c];FleetSignalObject_AAZ* Link;};static_assert(offsetof(FleetSignalObject_AAZ,Signals)==0x38);static_assert(offsetof(FleetSignalObject_AAZ,Id)==0x50);static_assert(offsetof(FleetSignalObject_AAZ,Link)==0x2b0);
FleetSignalObject_AAZ* Fleet_Resolve_AAZ(void* reference){return ::engine::lua::Wrapped_Object_Value<FleetSignalObject_AAZ*>(reference);}
void Erase_Fleet_Reference_AAZ(game_stl::Vector<void*>& vector,std::uint64_t index){auto* end=vector.Last;for(auto* from=vector.First+index+1;from!=end;++from){void*& destination=from[-1];if(destination!=*from){if(destination)Smart_Slot_AAZ(destination,1);destination=*from;if(destination)Smart_Slot_AAZ(destination,0);}}end=vector.Last;if(end[-1]){Smart_Slot_AAZ(end[-1],1);end=vector.Last;}vector.Last=end-1;}
}
namespace leaf {
void Select_Fleets_For_Budget_AAZ(void* self,float budget,void* destination,void* inputs,float rate,std::int32_t multiplier){auto* s=static_cast<FleetPlan_AAZ*>(self);auto* values=static_cast<game_stl::Vector<std::int32_t>*>(inputs);auto* tls=reinterpret_cast<FleetTLS_AAZ**>(__readgsqword(0x58))[*reimpl::at<std::uint32_t>(0x140b3b9a0)];auto* guard=reimpl::at<std::int32_t>(0x140b3a888);
 if(*guard>tls->Epoch){reimpl::original<void(*)(std::int32_t*)>(0x14076a054)(guard);if(*guard==-1){reimpl::original<std::int32_t(*)(void(*)())>(0x140769ee4)(reinterpret_cast<void(*)()>(reimpl::at<void>(0x1407f9920)));reimpl::original<void(*)(std::int32_t*)>(0x140769ff4)(guard);}}
 auto* weights=reimpl::at<game_stl::Vector<FleetWeight_AAZ>>(0x140b3a870);if(weights->Last!=weights->First)weights->Last=weights->First;auto* target=static_cast<FleetTarget_AAZ*>(Get_Target_Child_Value_UB(s->Context));auto* goal=target->Owner->Goal;
 for(std::uint32_t i=0;i<static_cast<std::uint64_t>(values->Last-values->First);++i){const auto count=Pointer_Table_Item_Field_18_Entry(s->Table,static_cast<std::int32_t>(i));const auto denominator=static_cast<std::int32_t>((static_cast<float>(count)/rate)*static_cast<float>(multiplier));const float weight=static_cast<float>(values->First[i])/static_cast<float>(denominator);if(!(weight<=0.0f)){const auto size=static_cast<std::int32_t>(weights->Last-weights->First);FleetWeight_AAZ item{i,(size?weights->First[static_cast<std::uint32_t>(size-1)].Cumulative:0.0f)+weight};if(weights->Last==weights->End)Insert_Qword_SU(weights,weights->Last,&item);else *weights->Last++=item;}}
 while(budget<0.0f){std::uint32_t selected=0;const auto count=weights->Last-weights->First;if(static_cast<std::int32_t>(count)!=0&&!(weights->First[static_cast<std::uint32_t>(count-1)].Cumulative<=0.0f)&&count){const float random=leaf_h::Random_Float_Between(0.0f,weights->First[static_cast<std::uint32_t>(count-1)].Cumulative);const auto last=static_cast<std::uint32_t>(weights->Last-weights->First)-1;std::uint32_t low=0,high=last;for(;;){const auto middle=(high+low)>>1;const float previous=middle?weights->First[middle-1].Cumulative:0.0f;if(static_cast<double>(previous)>=static_cast<double>(random)){if(!middle){selected=weights->First[0].Index;break;}high=middle-1;}else{if(!(static_cast<double>(random)>static_cast<double>(weights->First[middle].Cumulative))){selected=weights->First[middle].Index;break;}if(middle>=last){selected=weights->First[last].Index;break;}low=middle+1;}}}
 if(selected>=static_cast<std::uint64_t>(s->Types.Last-s->Types.First))return;void* type=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(s->Types.First[selected]));std::uint32_t index=0;if(s->Objects.First==s->Objects.Last)return;FleetSignalObject_AAZ* container=nullptr;
 for(;;){container=Fleet_Resolve_AAZ(s->Objects.First[index])->Link;if(container==destination||(s->Container&&container==Fleet_Resolve_AAZ(s->Container)&&container->Link==destination)){if(Resolve_Object_Type_BX(Fleet_Resolve_AAZ(s->Objects.First[index]))==type)break;}++index;if(index>=static_cast<std::uint64_t>(s->Objects.Last-s->Objects.First))return;}
 if(container!=destination){FleetEvent_AAZ event;Construct_FleetManagementEvent_Entry(&event);auto* object=Fleet_Resolve_AAZ(s->Objects.First[index]);auto* parent=Fleet_Resolve_AAZ(s->Container);Set_Object_Reference_Ids(&event,static_cast<ObjectId_AAZ*>(destination)->Id,parent->Id,object->Id,2,0,0x3fffff,0x3fffff);event.Player=reimpl::original<PlayerIndex_AAZ*(*)(void*)>(0x1405f7020)(s->Context)->Index;FleetManagementEvent_Execute_AAU(&event);
 FleetEvent_AAZ empty;Record100_Copy_Entry(&event,Construct_FleetManagementEvent_Entry(&empty));reimpl::original<void(*)(void*)>(0x14001e870)(&empty.Ids);object=Fleet_Resolve_AAZ(s->Objects.First[index]);Set_Object_Reference_Ids(&event,static_cast<ObjectId_AAZ*>(destination)->Id,0x3fffff,object->Id,0,0,0x3fffff,0x3fffff);event.Player=reimpl::original<PlayerIndex_AAZ*(*)(void*)>(0x1405f7020)(s->Context)->Index;FleetManagementEvent_Execute_AAU(&event);reimpl::original<void(*)(void*)>(0x14001e870)(&event.Ids);}
 const auto cost=Get_Type_Cost_VS(type,nullptr);budget=budget+static_cast<float>(cost);void* manager=goal->Manager;auto notify=Attack_Slot_AAZ<void(*)(void*,void*)>(manager,19);auto* object=Fleet_Resolve_AAZ(s->Objects.First[index]);
 // Signature from 1406d183a: RCX goal manager, RDX resolved object; slot 19. Reference slots at 19c7/19d9/19fa/1a47/1a59/1a77 take RCX only.
 notify(manager,object);void* listener=self?s->Listener:nullptr;object=Fleet_Resolve_AAZ(s->Objects.First[index]);void* signals=object?object->Signals:nullptr;Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),signals,listener,0x1b);object=Fleet_Resolve_AAZ(s->Objects.First[index]);signals=object?object->Signals:nullptr;Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),signals,listener,0x10);
 Erase_Fleet_Reference_AAZ(s->Objects,index);Erase_Fleet_Reference_AAZ(s->Types,selected);auto* erased=s->Counts.First+selected;std::memmove(erased,erased+1,static_cast<std::size_t>(s->Counts.Last-(erased+1))*4);--s->Counts.Last;const auto restored=Get_Type_Cost_VS(type,nullptr);reimpl::original<void(*)(void*,float)>(0x140691930)(s->Context->Budget,static_cast<float>(restored));}
}
REIMPL_REPLACE(0x1406d1100,leaf::Select_Fleets_For_Budget_AAZ);
}

#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_fw/leaf_api_fw.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/core/debug.hpp"
#include <windows.h>
namespace {
// PlayerClass/faction/type layouts from 140295cf0. DynamicVector vtables verified by RTTI.
struct RemapFaction_AAZ {game_stl::String Name;std::uint8_t Pad20[0xe8];std::uint8_t Neutral;std::uint8_t Pad109[0x26f];std::uint8_t AIName[0x20];std::uint8_t Pad398[0x1d10];std::uint8_t Playable;};
static_assert(offsetof(RemapFaction_AAZ,Name)==0);static_assert(offsetof(RemapFaction_AAZ,Neutral)==0x108);static_assert(offsetof(RemapFaction_AAZ,AIName)==0x378);static_assert(offsetof(RemapFaction_AAZ,Playable)==0x20a8);
struct RemapPlayer_AAZ {std::uint8_t Pad[0x18];void* RefVtable;std::uint8_t Pad20[8];game_stl::WString Name;std::uint8_t Pad48[4];std::int32_t Id;std::uint8_t Pad50[4];std::int32_t Team;std::uint8_t Pad58[0x10];RemapFaction_AAZ* Faction;std::uint8_t Pad70[0x112];std::uint8_t AI;std::uint8_t Pad183[0x1dd];void* Adjustment;std::uint8_t Pad368[0x38];void* Statistics;std::uint8_t Pad3a8[0x14];std::int32_t AdjustmentValue;};
static_assert(offsetof(RemapPlayer_AAZ,RefVtable)==0x18);static_assert(offsetof(RemapPlayer_AAZ,Name)==0x28);static_assert(offsetof(RemapPlayer_AAZ,Id)==0x4c);static_assert(offsetof(RemapPlayer_AAZ,Team)==0x54);static_assert(offsetof(RemapPlayer_AAZ,Faction)==0x68);static_assert(offsetof(RemapPlayer_AAZ,AI)==0x182);static_assert(offsetof(RemapPlayer_AAZ,Adjustment)==0x360);static_assert(offsetof(RemapPlayer_AAZ,Statistics)==0x3a0);static_assert(offsetof(RemapPlayer_AAZ,AdjustmentValue)==0x3bc);
struct RemapPlayers_AAZ {game_stl::Vector<RemapPlayer_AAZ*> Owned;void* Vtable;RemapPlayer_AAZ** Indexed;std::int32_t Count;std::uint32_t Capacity;std::int32_t Current;};
static_assert(offsetof(RemapPlayers_AAZ,Owned)==0);static_assert(offsetof(RemapPlayers_AAZ,Vtable)==0x18);static_assert(offsetof(RemapPlayers_AAZ,Indexed)==0x20);static_assert(offsetof(RemapPlayers_AAZ,Count)==0x28);static_assert(offsetof(RemapPlayers_AAZ,Capacity)==0x2c);static_assert(offsetof(RemapPlayers_AAZ,Current)==0x30);
struct RemapType_AAZ {std::uint8_t Pad[0x3b];std::uint8_t Special,Excluded;std::uint8_t Pad3d[0xbb];game_stl::String Name;std::uint8_t Pad118[0x1ff0];std::int32_t VariantCount;};static_assert(offsetof(RemapType_AAZ,Special)==0x3b);static_assert(offsetof(RemapType_AAZ,Excluded)==0x3c);static_assert(offsetof(RemapType_AAZ,Name)==0xf8);static_assert(offsetof(RemapType_AAZ,VariantCount)==0x2108);
struct RemapProduction_AAZ {std::uint8_t Pad[0x18];void* Option;};static_assert(offsetof(RemapProduction_AAZ,Option)==0x18);
struct RemapObject_AAZ {std::uint8_t Pad[0x50];std::uint32_t Id;std::uint8_t Pad54[4];std::int32_t Owner;std::uint8_t Pad5c[0x1c];float Position[3];float Orientation[3];std::uint8_t Pad90[0x70];std::uint8_t* Abilities;std::uint8_t Pad108[0x48];RemapProduction_AAZ* Production;std::uint8_t Pad158[0x140];RemapType_AAZ* Type;std::uint8_t Pad2a0[0xbb];std::int8_t ProductionKind;std::uint8_t Pad35c[0x47];std::uint8_t Flags;std::uint8_t Pad3a4[0x27];std::uint8_t Created;};
static_assert(offsetof(RemapObject_AAZ,Id)==0x50);static_assert(offsetof(RemapObject_AAZ,Owner)==0x58);static_assert(offsetof(RemapObject_AAZ,Position)==0x78);static_assert(offsetof(RemapObject_AAZ,Orientation)==0x84);static_assert(offsetof(RemapObject_AAZ,Abilities)==0x100);static_assert(offsetof(RemapObject_AAZ,Production)==0x150);static_assert(offsetof(RemapObject_AAZ,Type)==0x298);static_assert(offsetof(RemapObject_AAZ,ProductionKind)==0x35b);static_assert(offsetof(RemapObject_AAZ,Flags)==0x3a3);static_assert(offsetof(RemapObject_AAZ,Created)==0x3cb);
struct RemapRegistry_AAZ {std::uint8_t Pad[0x68];std::int32_t Count;};static_assert(offsetof(RemapRegistry_AAZ,Count)==0x68);
struct RemapMode_AAZ {std::uint8_t Pad[0x18];RemapRegistry_AAZ* Objects;std::uint8_t Pad20[0x280];void* Fog;};static_assert(offsetof(RemapMode_AAZ,Objects)==0x18);static_assert(offsetof(RemapMode_AAZ,Fog)==0x2a0);
struct RemapDynamic_AAZ {void* Vtable;void** Data;std::int32_t Count;std::uint32_t Capacity;};static_assert(sizeof(RemapDynamic_AAZ)==0x18);static_assert(offsetof(RemapDynamic_AAZ,Data)==8);static_assert(offsetof(RemapDynamic_AAZ,Count)==0x10);static_assert(offsetof(RemapDynamic_AAZ,Capacity)==0x14);
struct RemapRecord_AAZ {RemapObject_AAZ* Object;std::int32_t Owner;std::uint8_t Neutral;std::uint8_t Padding[3];};static_assert(sizeof(RemapRecord_AAZ)==0x10);static_assert(offsetof(RemapRecord_AAZ,Owner)==8);static_assert(offsetof(RemapRecord_AAZ,Neutral)==0xc);
RemapMode_AAZ* Remap_Mode_AAZ(){return *engine::modes::Manager_Field<RemapMode_AAZ*,0x38>();}
void* Remap_Allocate_AAZ(std::uint64_t bytes,bool heap){if(heap){using Get=HANDLE(WINAPI*)();using Alloc=LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T);return HeapAlloc(GetProcessHeap(),0,bytes);}return reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(bytes);}
void Remap_Free_AAZ(void* data,bool heap){if(!data)return;if(heap){using Get=HANDLE(WINAPI*)();using Free=BOOL(WINAPI*)(HANDLE,DWORD,LPVOID);HeapFree(GetProcessHeap(),0,data);}else game_stl::Game_Delete(data,0);}
void Initialize_Remap_Players_AAZ(RemapPlayers_AAZ& players){players.Owned={nullptr,nullptr,nullptr};engine::players::Install_Player_Vector(&players.Vtable,0x1408159c8);players.Indexed=nullptr;players.Count=0;players.Capacity=0;players.Current=0;}
void Destroy_Remap_Players_AAZ(RemapPlayers_AAZ& players){engine::players::Install_Player_Vector(&players.Vtable,0x1408159c8);Remap_Free_AAZ(players.Indexed,(players.Capacity&0x80000000)!=0);if(players.Owned.First){auto* last=players.Owned.Last;for(auto* p=players.Owned.First;p!=last;++p)if(*p){
 // Signatures from 1402971b0/7280: RCX PlayerClass embedded reference +0x18 only, release slot 1.
 Smart_Slot_AAZ(&(*p)->RefVtable,1);}game_stl::Deallocate_Bytes(players.Owned.First,static_cast<std::uint64_t>(players.Owned.End-players.Owned.First)*8);}}
void Remap_Structure_Markers_AAZ(RemapPlayers_AAZ& actual,RemapDynamic_AAZ& types){for(std::int32_t i=0;i<types.Count;++i){auto* type=static_cast<RemapType_AAZ*>(types.Data[i]);const char* key=reimpl::original<const char*(*)(void*)>(0x1403712e0)(type);if(foundation::Compare_Case_Insensitive(key,"MultiplayerStructureMarker"))continue;auto* objects=static_cast<RemapDynamic_AAZ*>(leaf::Collect_Objects_Of_Type_BQ(Remap_Mode_AAZ()->Objects,type,nullptr));if(!objects||!objects->Count)continue;const auto flags=objects->Capacity;const auto capacity=static_cast<std::int32_t>(flags<<1)>>1;RemapObject_AAZ** copy=nullptr;std::int32_t count=0;
 if(capacity){copy=static_cast<RemapObject_AAZ**>(Remap_Allocate_AAZ(static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity))*8,(flags&0x80000000)!=0));count=objects->Count;for(std::int32_t j=0;j<count;++j){copy[j]=static_cast<RemapObject_AAZ*>(objects->Data[j]);count=objects->Count;}}
 for(std::int32_t j=0;j<count;++j){auto* marker=copy[j];if(!marker)continue;game_stl::String name;Copy_Load_String_AAZ(name,type->Name);std::int32_t team=-1;const auto parsed=foundation::scanning::Narrow(name.c_str(),"TEAM_%02d_",&team);
 if(parsed>=1&&team!=-1){RemapPlayer_AAZ* player=nullptr;const auto size=static_cast<std::int32_t>(actual.Owned.Last-actual.Owned.First);for(std::int64_t k=0;k<size;++k){auto* candidate=actual.Indexed[k];if(candidate&&candidate->Team==team){player=candidate;break;}}
 if(!player||!player->Faction)leaf::Remove_Object_By_Id_AAG(Remap_Mode_AAZ()->Objects,marker->Id);else{void* variant=nullptr;auto* faction=player->Faction;const auto variants=type->VariantCount;for(std::int32_t k=0;k<variants;++k){void* candidate=reimpl::original<void*(*)(void*,std::int32_t)>(0x1403722f0)(type,k);if(candidate&&leaf::List_Contains_Pointer(candidate,faction)){variant=candidate;break;}}
 float position[3],orientation[3];std::memcpy(position,marker->Position,12);std::memcpy(orientation,marker->Orientation,12);leaf::Remove_Object_By_Id_AAG(Remap_Mode_AAZ()->Objects,marker->Id);if(variant&&team>=0){player=nullptr;const auto currentSize=static_cast<std::int32_t>(actual.Owned.Last-actual.Owned.First);for(std::int64_t k=0;k<currentSize;++k){auto* candidate=actual.Indexed[k];if(candidate&&candidate->Team==team){player=candidate;break;}}if(player){auto* created=static_cast<RemapObject_AAZ*>(leaf::Create_Object_ZI(Remap_Mode_AAZ()->Objects,variant,player->Id,position,orientation,1,0));if(created){created->Flags|=1;created->Created=0;leaf::Update_Damage_Animation_YE(created);if(created->ProductionKind!=-1){void* option=leaf::Production_Option_At_BW(variant,player->Faction,0);if(created->Production){created->Production->Option=option;void* behavior=Query_Behavior_AAZ(created,0x29);if(behavior){
 // Signature from 140296373: RCX production behavior, RDX created GameObject, slot 13; R8 vtable scratch excluded.
 Attack_Slot_AAZ<void(*)(void*,void*)>(behavior,13)(behavior,created);gameobject::Tactical_Build_Reference(behavior,created);}}}}}}}}
 game_stl::Tidy(&name);}
 Remap_Free_AAZ(copy,(flags&0x80000000)!=0);}}
}

namespace {
void Append_Removal_AAZ(std::uint32_t*& data,std::int32_t& count,std::uint32_t& flags,std::uint32_t id){const auto capacity=static_cast<std::int32_t>(flags<<1)>>1;if(count>=capacity){auto grow=capacity/10;if(grow<10)grow=10;const auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(grow));const auto bytes=static_cast<std::uint64_t>(static_cast<std::int64_t>(next))*4;const bool heap=(flags&0x80000000)!=0;if(data){if(heap){using Get=HANDLE(WINAPI*)();using Realloc=LPVOID(WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T);data=static_cast<std::uint32_t*>(HeapReAlloc(GetProcessHeap(),0,data,bytes));}else{auto* replacement=static_cast<std::uint32_t*>(Remap_Allocate_AAZ(bytes,false));auto copied=capacity<next?capacity:next;for(std::int32_t i=0;i<copied;++i)replacement[i]=data[i];Remap_Free_AAZ(data,false);data=replacement;}if(count>next)count=next;}else{data=static_cast<std::uint32_t*>(Remap_Allocate_AAZ(bytes,heap));count=0;}flags=(flags&0x80000000)|(static_cast<std::uint32_t>(next)&0x7fffffff);}data[count++]=id;}
}
namespace leaf {
void Remap_Players_And_Objects_AAZ(void* self,void* source){auto* output=static_cast<RemapPlayers_AAZ*>(self);RemapPlayers_AAZ defaults;Initialize_Remap_Players_AAZ(defaults);{::players::Required_Players_Override selection(nullptr);Create_Default_Players_AAP(&defaults,0);}
 const auto defaultCount=static_cast<std::int32_t>(defaults.Owned.Last-defaults.Owned.First);RemapFaction_AAZ** factions=nullptr;if(defaultCount)factions=static_cast<RemapFaction_AAZ**>(Remap_Allocate_AAZ(static_cast<std::uint64_t>(static_cast<std::int64_t>(defaultCount))*8,false));for(std::int64_t i=0;i<defaultCount;++i){auto* player=i<defaults.Count?defaults.Indexed[i]:nullptr;
 // The original dereferences PlayerClass::Id even on its invalid null-player path.
 factions[player->Id]=player?player->Faction:nullptr;}
 RemapPlayers_AAZ actual;Initialize_Remap_Players_AAZ(actual);if(source)Copy_Reference_Collections_ST(&actual,source);else Rebuild_Lobby_Players_UZ(&actual);auto count=Remap_Mode_AAZ()->Objects->Count;for(std::int32_t i=0;i<count;++i){auto* object=static_cast<RemapObject_AAZ*>(Cached_List_Element_At_Entry(Remap_Mode_AAZ()->Objects,i));if(object)object->Flags&=0xfe;}
 RemapDynamic_AAZ types;engine::players::Install_Player_Vector(&types,0x1408159d8);types.Data=nullptr;types.Count=0;types.Capacity=0;Append_Filtered_Type_Pointers_KL(foundation::Type_Directory_Field<void,0x0>(),&types,17);Remap_Structure_Markers_AAZ(actual,types);
 const auto objectCapacity=Remap_Mode_AAZ()->Objects->Count;auto* records=static_cast<RemapRecord_AAZ*>(Remap_Allocate_AAZ(static_cast<std::uint64_t>(static_cast<std::int64_t>(objectCapacity))*16,false));if(records)for(std::int64_t i=0;i<objectCapacity;++i){records[i].Object=nullptr;records[i].Owner=0;}
 std::int32_t remapped=0,removedCount=0;std::uint32_t* removed=nullptr;std::uint32_t removedFlags=0x80000000;count=Remap_Mode_AAZ()->Objects->Count;
 for(std::int32_t i=0;i<count;++i){auto* object=static_cast<RemapObject_AAZ*>(Cached_List_Element_At_Entry(Remap_Mode_AAZ()->Objects,i));if(!object||(object->Flags&1))continue;auto owner=object->Owner;bool neutral=false;if(owner>=defaultCount){const auto size=static_cast<std::int32_t>(defaults.Owned.Last-defaults.Owned.First);for(std::int64_t j=0;j<size;++j){auto* player=defaults.Owned.First[j];if(player->Faction&&player->Faction->Neutral){if(player){owner=player->Id;neutral=true;}break;}}}
 auto* player=owner>=0&&owner<defaults.Count?defaults.Indexed[owner]:nullptr;auto* currentFaction=player->Faction;for(std::int32_t j=0;j<gameobject::Hardpoint_Count(object);++j){void* hardpoint=reimpl::original<void*(*)(void*,std::int32_t)>(0x140396cb0)(object,j);if(hardpoint)Set_Hardpoint_Special_Ability_ZM(hardpoint,0);}
 if(!currentFaction){Debug_Printf("Obj %d (%s) being removed. It belongs to a non-existent faction.\012",object->Id,object->Type->Name.c_str());Append_Removal_AAZ(removed,removedCount,removedFlags,object->Id);continue;}
 auto* faction=factions[owner];if(!faction){Debug_Printf("Obj %d (%s) being removed. It belongs to a non-existent faction.\012",object->Id,object->Type->Name.c_str());Append_Removal_AAZ(removed,removedCount,removedFlags,object->Id);continue;}
 if(faction->Playable){Append_Removal_AAZ(removed,removedCount,removedFlags,object->Id);Debug_Printf("Obj %d (%s) being removed. It belongs to a playable faction (%s).\012",object->Id,object->Type->Name.c_str(),faction->Name.c_str());continue;}
 RemapPlayer_AAZ* newPlayer=nullptr;for(std::int32_t j=0;j<actual.Count;++j){auto* candidate=actual.Indexed[j];if(candidate->Faction==faction){newPlayer=candidate;break;}}
 if(!newPlayer&&object->Type->Special&&!object->Type->Excluded){const auto size=static_cast<std::int32_t>(actual.Owned.Last-actual.Owned.First);for(std::int64_t j=0;j<size;++j){auto* candidate=actual.Owned.First[j];if(candidate->Faction&&candidate->Faction->Neutral){if(candidate){newPlayer=candidate;faction=static_cast<RemapFaction_AAZ*>(First_Element_With_Flag_108((&engine::factions::Primary())));}break;}}}
 if(!newPlayer){Append_Removal_AAZ(removed,removedCount,removedFlags,object->Id);Debug_Printf("Obj %d (%s) being removed. There is no player of the required faction (%s) to own this object.\012",object->Id,object->Type->Name.c_str(),faction->Name.c_str());continue;}
 if(object->Abilities)Detach_Object_Abilities_NM(object->Abilities+8);const auto newOwner=newPlayer->Id;if(owner==newOwner&&!neutral)Debug_Printf("Obj %d (%s) is already owned by the correct player (ID: %d Faction: %s Name: %S)\012",object->Id,object->Type->Name.c_str(),owner,faction->Name.c_str(),newPlayer->Name.c_str());else{records[remapped].Object=object;records[remapped].Owner=newOwner;records[remapped].Neutral=static_cast<std::uint8_t>(neutral);++remapped;Debug_Printf("Obj %d (%s) remapped from default player ID %d to actual player ID %d (%s)\012",object->Id,object->Type->Name.c_str(),owner,newPlayer->Id,newPlayer->Faction->Name.c_str());}}
 for(std::int64_t i=0;i<removedCount;++i)Remove_Object_By_Id_AAG(Remap_Mode_AAZ()->Objects,removed[i]);Copy_Reference_Collections_ST(output,&actual);Reset_Players_And_Colors_AAP(&actual,0);Update_Player_Relations_SZ(output);
 for(std::int32_t i=0;i<static_cast<std::int32_t>(output->Owned.Last-output->Owned.First);++i){auto* player=output->Owned.First[i];if(player->AI){Set_AI_Player_Name_AAB(player,player->Faction->AIName);player=output->Owned.First[i];if(player->Adjustment)Change_Player_Adjustment_AAA(player->Adjustment,player->AdjustmentValue);}player=output->Owned.First[i];if(!player->Statistics){output->Owned.First[i]->Statistics=engine::players::credits::Create(output->Owned.First[i]->Id);}}
 for(std::int64_t i=0;i<remapped;++i)Change_Object_Owner_ZH(records[i].Object,records[i].Owner,records[i].Neutral?nullptr:&defaults);game_stl::Game_Delete(records,0);
 count=Remap_Mode_AAZ()->Objects->Count;for(std::int32_t i=0;i<count;++i){void* object=Cached_List_Element_At_Entry(Remap_Mode_AAZ()->Objects,i);if(object)Forward_Child_Then_Slot(object);}if(Remap_Mode_AAZ()->Fog){engine::modes::fog::Release(Remap_Mode_AAZ()->Fog);Capture_Active_Mode_Object_MM(Remap_Mode_AAZ()->Fog);}Notify_Global_Items_For_Nodes(Remap_Mode_AAZ()->Objects);
 count=Remap_Mode_AAZ()->Objects->Count;for(std::int32_t i=0;i<count;++i){auto* object=static_cast<RemapObject_AAZ*>(Cached_List_Element_At_Entry(Remap_Mode_AAZ()->Objects,i));if(!object||(object->Flags&1))continue;if(object->Abilities)Initialize_Special_Abilities_ZM(object->Abilities+8,object,0,1,Remap_Mode_AAZ());for(std::int32_t j=0;j<gameobject::Hardpoint_Count(object);++j){void* hardpoint=reimpl::original<void*(*)(void*,std::int32_t)>(0x140396cb0)(object,j);if(hardpoint)Set_Hardpoint_Special_Ability_ZM(hardpoint,1);}}
 Create_Player_Space_Weapons_ZV(output);for(std::int32_t i=0;i<static_cast<std::int32_t>(output->Owned.Last-output->Owned.First);++i){auto* player=output->Owned.First[i];if(player){Set_Technology_Level_YD(player,1,0,0);Update_Player_Population_QD(player);}}
 Remap_Free_AAZ(removed,(removedFlags&0x80000000)!=0);engine::players::Install_Player_Vector(&types,0x1408159d8);Remap_Free_AAZ(types.Data,(types.Capacity&0x80000000)!=0);Destroy_Remap_Players_AAZ(actual);Remap_Free_AAZ(factions,false);Destroy_Remap_Players_AAZ(defaults);
}
REIMPL_REPLACE(0x140295cf0,leaf::Remap_Players_And_Objects_AAZ);
}
