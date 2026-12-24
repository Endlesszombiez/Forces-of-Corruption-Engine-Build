#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "event_runtime.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_abc/leaf_api_abc.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_re/leaf_api_re.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_rl/leaf_api_rl.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_qy/leaf_api_qy.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_rk/leaf_api_rk.hpp"
#include "game/leaf/leaf_ui/leaf_api_ui.hpp"
#include "game/leaf/leaf_rm/leaf_api_rm.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_rf/leaf_api_rf.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_qz/leaf_api_qz.hpp"
namespace leaf_dv {void StoryEventElapsedClass_Clear_Elapsed_State(void*);}
#include "game/leaf/leaf_abd/leaf_api_abd.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_qv/leaf_api_qv.hpp"
#include "era_parameter.hpp"
#include "game/leaf/leaf_aba/leaf_api_aba.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_qu/leaf_api_qu.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_aaz/leaf_api_aaz.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/foundation/string_records.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_abb/leaf_api_abb.hpp"
#include "subplot_runtime.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::story {
namespace {
void Empty(void*,void*,void*){}
void Empty1(void*){}
void EmptyParameter(void*,std::int32_t,void*){}
void EmptyName(void*,const void*){}
bool False(void*,void*,void*){return false;}
struct Table {
 void*(*Delete)(void*,std::uint32_t);
 void(*Clear)(void*);void(*Parameter)(void*,std::int32_t,void*);void(*Evaluate)(void*,void*,void*);
 void(*Reset)(void*);void(*Remove)(void*,const void*);void(*Replace)(void*,const void*,const void*);
 void(*Activate)(void*);std::uint32_t(*Load)(void*,void*);std::uint8_t(*Save)(void*,void*);
 bool(*Matches)(void*,void*,void*);bool(*Unknown11)(void*,void*,void*);bool(*Unknown12)(void*,void*,void*);
};
static_assert(sizeof(Table)==13*sizeof(void*));
const Table table{Delete_Event,Empty1,EmptyParameter,Empty,leaf::Reset_Story_Trigger_XL,EmptyName,leaf::Replace_Story_Parameters_Forward_UK,Empty1,leaf::Load_Story_Fields_TN,leaf::StoryEventClass_Save,False,False,False};
void Fog_Evaluate(void* p,void*,void*){leaf::Check_Story_Unfogged_ABA(p);}
const Table fog_table=[] {auto t=table;t.Delete=Delete_Objective_Timeout_Event;t.Parameter=leaf::Set_Story_Object_Parameter_UI;t.Evaluate=Fog_Evaluate;return t;}();
void Movie_Done_Evaluate(void* p,void*,void*){leaf::Movie_Done_AAZ(p);}
const Table movie_done_table=[] {auto t=table;t.Evaluate=Movie_Done_Evaluate;return t;}();
void Difficulty_Parameter(void* p,std::int32_t index,void* names){leaf::StoryEventDifficulty_Set_Parameter_NS(p,index,names);}
void Difficulty_Evaluate(void* p,void*,void*){leaf::Story_Difficulty_ABB(p);}
const Table difficulty_table=[] {auto t=table;t.Delete=Delete_Difficulty_Event;t.Parameter=Difficulty_Parameter;t.Evaluate=Difficulty_Evaluate;return t;}();
void Retreat_Parameter(void* p,std::int32_t index,void* names){leaf::StoryEventRetreatClass_Set_Parameter(p,index,static_cast<game_stl::String**>(names));}
void Retreat_Evaluate(void* p,void* player,void*){leaf::Match_Story_Player_AAZ(p,player);}
const Table retreat_table=[] {auto t=table;t.Delete=Delete_Difficulty_Event;t.Parameter=Retreat_Parameter;t.Evaluate=Retreat_Evaluate;return t;}();
void Era_Parameter(void* p,std::int32_t index,void* names){leaf_ej::StoryEventBeginEraClass_Parse_Name_Into_364(p,static_cast<std::uint32_t>(index),names);}
void Era_Evaluate(void* p,void* level,void*){leaf::Check_Story_Tech_Level_ABA(p,static_cast<const std::int32_t*>(level));}
std::uint32_t Era_Load(void* p,void* input){return leaf::Load_Widget_Texts_TR(p,input);}
const Table era_table=[] {auto t=table;t.Delete=Delete_Difficulty_Event;t.Parameter=Era_Parameter;t.Evaluate=Era_Evaluate;t.Load=Era_Load;t.Save=leaf::Save_Story_Value_QU;return t;}();
void Conquer_Count_Evaluate(void* p,void* context,void*){leaf::Increment_Conquer_Count_ABD(p,context);}
std::uint32_t Conquer_Count_Load(void* p,void* input){return leaf::Load_UI_Fields_TK(p,input);}
const Table conquer_count_table=[] {auto t=era_table;t.Evaluate=Conquer_Count_Evaluate;t.Load=Conquer_Count_Load;t.Save=leaf::StoryEventConquerCountClass_Save_QV;return t;}();
void Accumulate_Parameter(void* p,std::int32_t index,void* names){leaf::Set_Story_Number_Or_Name_RC(p,index,names);}
void Accumulate_Evaluate(void* p,void* value,void*){leaf::Story_Compare_Value_ABB(p,static_cast<const std::int32_t*>(value));}
const Table accumulate_table=[] {auto t=table;t.Delete=Delete_Difficulty_Event;t.Parameter=Accumulate_Parameter;t.Evaluate=Accumulate_Evaluate;return t;}();
void Elapsed_Parameter(void* p,std::int32_t index,void* names){leaf::Parse_Float_Setting_QX(p,index,static_cast<const void* const*>(names));}
void Elapsed_Evaluate(void* p,void* elapsed,void* paused){leaf::Update_Elapsed_Story_AAZ(p,static_cast<const float*>(elapsed),static_cast<const std::uint8_t*>(paused));}
void Elapsed_Activate(void* p){leaf::StoryEventElapsedClass_Activate_QV(p,0,0,0);}
const Table elapsed_table=[] {auto t=table;t.Delete=Delete_Elapsed_Event;t.Parameter=Elapsed_Parameter;t.Evaluate=Elapsed_Evaluate;t.Reset=leaf_dv::StoryEventElapsedClass_Clear_Elapsed_State;t.Activate=Elapsed_Activate;t.Load=leaf::Load_Story_Record_TL;t.Save=leaf::StoryEventElapsedClass_Save_QZ;return t;}();
void Objective_Timeout_Parameter(void* p,std::int32_t index,void* names){leaf::Parse_Effect_Setting_TY(p,index,names);}
void Objective_Timeout_Evaluate(void* p,void* elapsed,void* paused){leaf::Check_Story_Objective_Timeout_ABA(p,static_cast<const float*>(elapsed),static_cast<const std::uint8_t*>(paused));}
void Objective_Timeout_Activate(void* p){leaf::StoryEventObjectiveTimeoutClass_Activate_RB(p);}
const Table objective_timeout_table=[] {auto t=elapsed_table;t.Delete=Delete_Objective_Timeout_Event;t.Parameter=Objective_Timeout_Parameter;t.Evaluate=Objective_Timeout_Evaluate;t.Activate=Objective_Timeout_Activate;t.Load=leaf::Load_Story_Event_Fields_TM;t.Save=leaf::StoryEventObjectiveTimeoutClass_Save_RF;return t;}();
void Flag_Parameter(void* p,std::int32_t index,void* names){leaf::Parse_String_Configuration_UN(p,index,names);}
void Flag_Evaluate(void* p,void*,void*){leaf::Story_Variable_Comparison_ABB(p);}
const Table flag_table=[] {auto t=table;t.Delete=Delete_Flag_Event;t.Parameter=Flag_Parameter;t.Evaluate=Flag_Evaluate;return t;}();
void Construct_Level_Clear(void* p){leaf::StoryEventConstructLevelClass_Clear(p);}
void Construct_Level_Parameter(void* p,std::int32_t index,void* names){leaf::Set_Story_Planet_Parameters_UI(p,index,names);}
const Table construct_level_table=[] {auto t=table;t.Delete=Delete_Construct_Level_Event;t.Clear=Construct_Level_Clear;t.Parameter=Construct_Level_Parameter;t.Evaluate=leaf::Story_Credit_Threshold_ABB;t.Remove=leaf::StoryEventConstructLevelClass_Remove_Planet_RM;t.Replace=leaf::Replace_Story_Name_List_UG;t.Load=leaf::Load_Story_String_Values_UO;t.Save=leaf::StoryEventConstructLevelClass_Save_RF;return t;}();
void String_Clear(void* p){leaf::Clear_String_Settings_RH(p);}
void Object_Counts_Parameter(void* p,std::int32_t index,void* names){leaf::Set_Story_Object_Counts_UD(p,index,names);}
void Object_Counts_Evaluate(void* p,void* name,void* object){leaf::Count_Story_String_Object_AAY(p,name,object);}
const Table object_counts_table=[] {auto t=table;t.Delete=leaf::StoryEventSingleObjectNameClass_Delete_QZ;t.Clear=String_Clear;t.Parameter=Object_Counts_Parameter;t.Evaluate=Object_Counts_Evaluate;t.Reset=leaf::Restore_Story_Counts_XL;t.Replace=leaf::Replace_Story_Planet_Names_UL;t.Load=leaf::Load_Story_Lists_UK;t.Save=leaf::StoryEvent_Planets_Save_RK;return t;}();
void Destroy_Clear(void* p){leaf::StoryEventDestroyClass_Clear(p);}
void Destroy_Reset(void* p){leaf::Copy_Snapshot_XK(p);}
const Table destroy_table=[] {auto t=table;t.Delete=leaf::StoryEventDestroyClass_Delete_QZ;t.Clear=Destroy_Clear;t.Parameter=leaf::Set_Story_Count_Parameters_UM;t.Evaluate=leaf::Story_Count_Type_ABB;t.Reset=Destroy_Reset;t.Replace=leaf::Replace_Story_Object_Parameters_UH;t.Load=leaf::Load_Story_Indices_TS;t.Save=leaf::StoryEventDestroyClass_Save_QY;return t;}();
void Hero_Move_Evaluate(void* p,void* name,void* object){leaf::Match_Story_String_Object_AAY(p,name,object);}
const Table hero_move_table=[] {auto t=table;t.Delete=Delete_Hero_Move_Event;t.Clear=Destroy_Clear;t.Parameter=leaf::Set_Story_Hero_Planet_Names_UO;t.Evaluate=Hero_Move_Evaluate;t.Remove=leaf::Remove_Advancing_Planet_Matches_RL;t.Replace=leaf::Replace_Story_Object_Parameters_UH;t.Load=leaf::Load_Story_String_List_UO;t.Save=leaf::StoryEventHeroMoveClass_Save_QZ;t.Matches=leaf::StoryEventHeroMove_Matches_RE;t.Unknown11=leaf::Matches_Type_Filter_VW;t.Unknown12=leaf::StoryEventHeroMoveClass_Matches_RF;return t;}();
const Table enter_table=[] {auto t=table;t.Delete=leaf::StoryEventEnterClass_Delete_RC;t.Clear=String_Clear;t.Parameter=leaf::Set_Story_Spawn_Parameters_UI;t.Evaluate=leaf::Check_Story_Planet_ABA;t.Remove=leaf::StoryEvent_Remove_Planet_RK;t.Replace=leaf::Replace_Story_Planet_Names_UL;t.Load=leaf::Load_Story_Names_UF;t.Save=leaf::StoryEventEnter_Save_RE;t.Matches=leaf::StoryEventEnterClass_Matches;t.Unknown11=leaf::StoryEventEnterClass_Matches_QY;t.Unknown12=leaf::StoryEventEnter_Matches_RE;return t;}();
void Start_Tactical_Parameter(void* p,std::int32_t index,void* names){leaf::Set_Story_Planets_UF(p,index,names);}
const Table start_tactical_table=[] {auto t=table;t.Delete=leaf::Delete_Story_Event_RG;t.Clear=String_Clear;t.Parameter=Start_Tactical_Parameter;t.Evaluate=leaf::Check_Story_And_Load_Script_ABA;t.Remove=leaf::StoryEvent_Remove_Planet_RK;t.Replace=leaf::Replace_Story_Planet_Names_UL;return t;}();
void AI_Notification_Evaluate(void* p,void* name,void* context){leaf::Story_Match_Name_ABB(p,name,context);}
const Table ai_notification_table=[] {auto t=table;t.Delete=Delete_Hero_Move_Event;t.Parameter=leaf::Parse_Story_Planet_Lists_UE;t.Evaluate=AI_Notification_Evaluate;t.Remove=leaf::Remove_All_Planet_Matches_RL;t.Replace=leaf::Replace_Story_Object_Parameters_UH;t.Load=leaf::Load_Story_Name_Lists_UJ;t.Save=leaf::StoryEventAINotificationClass_Save_RF;return t;}();
void String_Parameter(void* p,std::int32_t index,void* names){leaf::Set_Uppercase_Story_Names_UG(p,index,names);}
void String_Evaluate(void* p,void* text,void*){leaf::Match_String_Story_AAZ(p,static_cast<const char*>(text));}
const Table string_table=[] {auto t=table;t.Delete=Delete_String_Event;t.Clear=String_Clear;t.Parameter=String_Parameter;t.Evaluate=String_Evaluate;t.Replace=leaf::Replace_Story_Planet_Names_UL;return t;}();
void Select_Planet_Evaluate(void* p,void* planet,void*){leaf::Story_Planet_ABB(p,planet);}
const Table select_planet_table=[] {auto t=table;t.Delete=Delete_Flag_Event;t.Clear=String_Clear;t.Parameter=leaf::Set_Planet_Event_Parameter_TP;t.Evaluate=Select_Planet_Evaluate;t.Replace=leaf::Replace_Story_Planet_Names_UL;return t;}();
const Table corruption_table=[] {auto t=table;t.Delete=Delete_Construct_Level_Event;t.Clear=Construct_Level_Clear;t.Parameter=leaf::Parse_Story_Planet_Selection_UE;t.Evaluate=[](void* p,void* object,void* kind){leaf::Match_Story_Object_Kind_AAY(p,object,static_cast<const std::int32_t*>(kind));};t.Replace=leaf::Replace_Story_Name_List_UG;return t;}();
const Table guard_unit_table=[] {auto t=table;t.Delete=Delete_Hero_Move_Event;t.Parameter=leaf::Set_Story_Object_Parameters_UH;t.Evaluate=[](void* p,void* first,void* second){leaf::Match_Story_String_Pair_AAY(p,first,second);};t.Replace=leaf::Replace_Story_List_Parameters_UM;return t;}();
void Paired_Name_Parameter(void* p,std::int32_t index,void* names){leaf::Set_Paired_Object_Names_UG(p,index,names);}
const Table command_unit_table=[] {auto t=table;t.Delete=Delete_Paired_Name_Event;t.Parameter=Paired_Name_Parameter;t.Evaluate=[](void* p,void* name,void* position){leaf::Match_Proximity_Story_AAZ(p,name,static_cast<const float*>(position));};t.Replace=leaf::Replace_Story_List_Parameters_UM;return t;}();
const Table proximity_table=[] {auto t=command_unit_table;t.Evaluate=[](void* p,void* object,void*){leaf::Check_Filtered_Proximity_ABC(p,object);};return t;}();
void Win_Battles_Reset(void* p){*reinterpret_cast<std::uint32_t*>(static_cast<char*>(p)+0x360)=0;}
const Table win_battles_table=[] {auto t=table;t.Delete=Delete_Win_Battles_Event;t.Parameter=leaf::Parse_Story_Parameter_UJ;t.Evaluate=[](void* p,void* kind,void* planet){leaf::Story_Battle_Won_ABB(p,static_cast<const std::int32_t*>(kind),planet);};t.Reset=Win_Battles_Reset;t.Load=Conquer_Count_Load;t.Save=leaf::StoryEventConquerCountClass_Save_QV;return t;}();
const Table destroy_base_table=[] {auto t=table;t.Delete=Delete_Destroy_Base_Event;t.Clear=Construct_Level_Clear;t.Parameter=[](void* p,std::int32_t index,void* names){leaf::Set_Planet_Name_Event_UG(p,index,names);};t.Evaluate=[](void* p,void* object,void* kind){leaf::Story_Base_Destruction_ABB(p,object,static_cast<const std::int32_t*>(kind));};t.Remove=leaf::StoryEventConstructLevelClass_Remove_Planet_RM;t.Replace=leaf::Replace_Story_Strings_TT;return t;}();
const Table victory_table=[] {auto t=table;t.Delete=Delete_Difficulty_Event;t.Parameter=[](void* p,std::int32_t index,void* names){leaf::Set_Story_Victory_Faction_TO(p,index,names);};t.Evaluate=[](void* p,void* player,void* context){leaf::Check_Story_Victory_ABA(p,player,reinterpret_cast<std::uintptr_t>(context),0);};return t;}();
const Table capture_table=[] {auto t=table;t.Delete=Delete_Flag_Event;t.Parameter=[](void* p,std::int32_t index,void* names){leaf::Set_Object_Name_Event_UG(p,index,names);};t.Evaluate=leaf::Check_Story_Type_And_Context_ABA;t.Replace=leaf::Replace_Story_Planet_Names_UL;return t;}();
const Table check_destroyed_table=[] {auto t=table;t.Delete=Delete_Check_Destroyed_Event;t.Parameter=[](void* p,std::int32_t index,void* names){leaf::Set_Story_Target_Parameter_TH(p,index,names);};t.Evaluate=[](void* p,void*,void*){leaf::Check_Story_Object_Availability_ABA(p);};return t;}();
const Table load_tactical_table=[] {auto t=table;t.Delete=Delete_Paired_Name_Event;t.Clear=Destroy_Clear;t.Parameter=leaf::Parse_Story_Hero_Planet_Lists_UE;t.Evaluate=[](void* p,void* object,void* kind){leaf::Match_Linked_Story_AAZ(p,object,static_cast<const std::int32_t*>(kind));};t.Remove=leaf::Remove_Advancing_Planet_Matches_RL;t.Replace=leaf::Replace_Story_Object_Parameters_UH;t.Matches=leaf::StoryEventLoadTacticalClass_Matches;return t;}();
using Delete=void*(*)(void*,std::uint32_t);
const Delete win_battles_enums_table[]{Delete_Win_Battles_Enums};
void* Delete_Nested(void* p,std::uint32_t flags,bool prerequisites){
 Install_Event_Nested_Vector(p,prerequisites);leaf::Destroy_Nested_String_Vector_OZ(p);
 if(flags&1)game_stl::Game_Delete(p,0x18);return p;
}
const Delete nested[][1]={{Delete_Event_Strings},{Delete_Event_Prerequisites}};
}
void* Construct_Faction_Event(void* p,std::uint32_t type){
 leaf::Construct_StoryEvent_KZ(p);auto* bytes=static_cast<char*>(p);
 if(type==47){*static_cast<const Table**>(p)=&victory_table;*reinterpret_cast<void**>(bytes+0x360)=nullptr;}
 else if(type==53){*static_cast<const Table**>(p)=&capture_table;*reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x360)={};} // Faction378 intentionally untouched.
 else{*static_cast<const Table**>(p)=&check_destroyed_table;*reinterpret_cast<void**>(bytes+0x360)=nullptr;*reinterpret_cast<std::uint32_t*>(bytes+0x368)=1;*reinterpret_cast<void**>(bytes+0x370)=nullptr;} // Padding36c untouched.
 *reinterpret_cast<std::uint32_t*>(bytes+0x38)=type;return p;
}
void* New_Trigger_Event(){auto* p=game_stl::Game_New(0x360);try{leaf::Construct_StoryEvent_KZ(p);}catch(...){game_stl::Game_Delete(p,0x360);throw;}*reinterpret_cast<std::uint32_t*>(static_cast<char*>(p)+0x38)=34;return p;}
void* Construct_Fog_Event(void* p,std::uint32_t type){
 leaf::Construct_StoryEvent_KZ(p);*static_cast<const Table**>(p)=&fog_table;auto* bytes=static_cast<char*>(p);
 auto* text=reinterpret_cast<game_stl::String*>(bytes+0x370);text->Pointer=nullptr;text->Size=0;text->Capacity=15;
 // Position360..368 and padding36c remain untouched until the native setter.
 *reinterpret_cast<std::uint32_t*>(bytes+0x38)=type;return p;
}
void* New_Fog_Event(std::uint32_t type){auto* p=game_stl::Game_New(0x390);try{return Construct_Fog_Event(p,type);}catch(...){game_stl::Game_Delete(p,0x390);throw;}}
void* Construct_Load_Tactical_Event(void* p){
 leaf::Construct_StoryEvent_KZ(p);*static_cast<const Table**>(p)=&load_tactical_table;auto* bytes=static_cast<char*>(p);
 *reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x360)={};*reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x378)={};
 *reinterpret_cast<std::uint32_t*>(bytes+0x390)=0;*reinterpret_cast<std::uint32_t*>(bytes+0x38)=45;return p;
}
void* New_Load_Tactical_Event(){auto* p=game_stl::Game_New(0x398);try{return Construct_Load_Tactical_Event(p);}catch(...){game_stl::Game_Delete(p,0x398);throw;}}
void* New_Movie_Done_Event(){auto* p=New_Trigger_Event();*static_cast<const Table**>(p)=&movie_done_table;*reinterpret_cast<std::uint32_t*>(static_cast<char*>(p)+0x38)=48;return p;}
void* New_Faction_Event(std::uint32_t type){const auto size=type==47?0x368:type==53?0x380:0x378;auto* p=game_stl::Game_New(size);try{return Construct_Faction_Event(p,type);}catch(...){game_stl::Game_Delete(p,size);throw;}}
void* Delete_Check_Destroyed_Event(void* p,std::uint32_t flags){leaf::StoryEventClass_Destroy_PH(p);if(flags&1)game_stl::Game_Delete(p,0x378);return p;}
REIMPL_REPLACE(0x140450af0,Delete_Check_Destroyed_Event);
void Install_Select_Planet_Table(void* p) noexcept{*static_cast<const Table**>(p)=&select_planet_table;}
void* New_Select_Planet_Event(std::uint32_t type){
 auto* p=game_stl::Game_New(0x380);
 try{leaf::Construct_Story_Select_Planet_QF(p);}catch(...){game_stl::Game_Delete(p,0x380);throw;}
 *reinterpret_cast<std::uint32_t*>(static_cast<char*>(p)+0x38)=type;return p;
}
void* New_Corruption_Event(std::uint32_t type){
 auto* p=game_stl::Game_New(0x380);
 try{leaf::Construct_StoryEvent_KZ(p);}catch(...){game_stl::Game_Delete(p,0x380);throw;}
 *static_cast<const Table**>(p)=&corruption_table;auto* bytes=static_cast<char*>(p);
 *reinterpret_cast<std::uint32_t*>(bytes+0x38)=type;
 *reinterpret_cast<std::uint32_t*>(bytes+0x360)=8;
 *reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x368)={};return p;
}
void* New_Guard_Unit_Event(){auto* p=New_Hero_Move_Event(41);*static_cast<const Table**>(p)=&guard_unit_table;return p;}
void* Construct_Paired_Name_Event(void* p,bool proximity){
 leaf::Construct_StoryEvent_KZ(p);*static_cast<const Table**>(p)=proximity?&proximity_table:&command_unit_table;
 auto* bytes=static_cast<char*>(p);*reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x360)={};
 *reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x378)={};*reinterpret_cast<float*>(bytes+0x390)=0;return p;
}
void* New_Paired_Name_Event(std::uint32_t type){
 auto* p=game_stl::Game_New(0x398);try{Construct_Paired_Name_Event(p,type==42);}catch(...){game_stl::Game_Delete(p,0x398);throw;}
 *reinterpret_cast<std::uint32_t*>(static_cast<char*>(p)+0x38)=type;return p;
}
void* Delete_Paired_Name_Event(void* p,std::uint32_t flags){foundation::Destroy_String_Records(static_cast<char*>(p)+0x378);foundation::Destroy_String_Records(static_cast<char*>(p)+0x360);leaf::StoryEventClass_Destroy_PH(p);if(flags&1)game_stl::Game_Delete(p,0x398);return p;}
void Destroy_Win_Battles_Enums(void* p){*static_cast<const Delete**>(p)=win_battles_enums_table;foundation::free_dynamic_vector_storage(p);}
void* Delete_Win_Battles_Enums(void* p,std::uint32_t flags){Destroy_Win_Battles_Enums(p);if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;}
void* Construct_Win_Battles_Event(void* p){
 leaf::Construct_StoryEvent_KZ(p);*static_cast<const Table**>(p)=&win_battles_table;auto* bytes=static_cast<char*>(p);
 *reinterpret_cast<std::uint32_t*>(bytes+0x360)=0; // Required count364 is intentionally untouched.
 *reinterpret_cast<std::uint32_t*>(bytes+0x368)=2;*reinterpret_cast<std::uint32_t*>(bytes+0x36c)=0;
 auto* enums=reinterpret_cast<DynamicVectorClass<std::uint32_t>*>(bytes+0x370);*enums={};enums->VTable=const_cast<Delete*>(win_battles_enums_table);
 *reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x388)={};return p;
}
void* New_Win_Battles_Event(std::uint32_t type){auto* p=game_stl::Game_New(0x3a0);try{Construct_Win_Battles_Event(p);}catch(...){game_stl::Game_Delete(p,0x3a0);throw;}*reinterpret_cast<std::uint32_t*>(static_cast<char*>(p)+0x38)=type;return p;}
void* Delete_Win_Battles_Event(void* p,std::uint32_t flags){foundation::Destroy_String_Records(static_cast<char*>(p)+0x388);Destroy_Win_Battles_Enums(static_cast<char*>(p)+0x370);leaf::StoryEventClass_Destroy_PH(p);if(flags&1)game_stl::Game_Delete(p,0x3a0);return p;}
void* Construct_Destroy_Base_Event(void* p){
 leaf::Construct_StoryEvent_KZ(p);*static_cast<const Table**>(p)=&destroy_base_table;auto* bytes=static_cast<char*>(p);
 *reinterpret_cast<std::uint32_t*>(bytes+0x360)=2;*reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x368)={};
 *reinterpret_cast<std::uint32_t*>(bytes+0x380)=3;return p;
}
void* New_Destroy_Base_Event(){auto* p=game_stl::Game_New(0x388);try{Construct_Destroy_Base_Event(p);}catch(...){game_stl::Game_Delete(p,0x388);throw;}*reinterpret_cast<std::uint32_t*>(static_cast<char*>(p)+0x38)=7;return p;}
void* Delete_Destroy_Base_Event(void* p,std::uint32_t flags){foundation::Destroy_String_Records(static_cast<char*>(p)+0x368);leaf::StoryEventClass_Destroy_PH(p);if(flags&1)game_stl::Game_Delete(p,0x388);return p;}
void* New_AI_Notification_Event(){
 auto* p=New_Hero_Move_Event(35);
 *static_cast<const Table**>(p)=&ai_notification_table;
 return p;
}
void* New_Start_Tactical_Event(std::uint32_t type){
 auto* p=game_stl::Game_New(0x398);
 try{leaf::Construct_StoryEvent_KZ(p);}catch(...){game_stl::Game_Delete(p,0x398);throw;}
 *static_cast<const Table**>(p)=&start_tactical_table;
 auto* bytes=static_cast<char*>(p);
 *reinterpret_cast<std::uint32_t*>(bytes+0x38)=type;
 *reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x360)={};
 // Native construction initializes only the first qword of the inline union.
 *reinterpret_cast<std::uint64_t*>(bytes+0x378)=0;
 auto* text=reinterpret_cast<game_stl::String*>(bytes+0x378);text->Size=0;text->Capacity=15;
 return p;
}
void* New_Enter_Event(std::uint32_t type){
 auto* p=game_stl::Game_New(0x3b0);
 try{leaf::Construct_StoryEvent_KZ(p);}catch(...){game_stl::Game_Delete(p,0x3b0);throw;}
 *static_cast<const Table**>(p)=&enter_table;
 auto* bytes=static_cast<char*>(p);
 *reinterpret_cast<std::uint32_t*>(bytes+0x38)=type;
 *reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x360)={};
 *reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x378)={};
 *reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x390)={};
 *reinterpret_cast<std::uint32_t*>(bytes+0x3a8)=0;
 *reinterpret_cast<std::uint16_t*>(bytes+0x3ac)=0;
 *reinterpret_cast<std::uint8_t*>(bytes+0x3ae)=0;
 return p;
}
void* Construct_Hero_Move_Event(void* p){
 leaf::Construct_StoryEvent_KZ(p);
 *static_cast<const Table**>(p)=&hero_move_table;
 auto* bytes=static_cast<char*>(p);
 *reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x360)={};
 *reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x378)={};
 return p;
}
void* New_Hero_Move_Event(std::uint32_t type){
 auto* p=game_stl::Game_New(0x390);
 try{Construct_Hero_Move_Event(p);}catch(...){game_stl::Game_Delete(p,0x390);throw;}
 *reinterpret_cast<std::uint32_t*>(static_cast<char*>(p)+0x38)=type;
 return p;
}
void* Delete_Hero_Move_Event(void* p,std::uint32_t flags){foundation::Destroy_String_Records(static_cast<char*>(p)+0x378);foundation::Destroy_String_Records(static_cast<char*>(p)+0x360);leaf::StoryEventClass_Destroy_PH(p);if(flags&1)game_stl::Game_Delete(p,0x390);return p;}
void* New_Destroy_Event(std::uint32_t type){
 auto* p=game_stl::Game_New(0x3c8);
 try{leaf::Construct_StoryEvent_KZ(p);}catch(...){game_stl::Game_Delete(p,0x3c8);throw;}
 *static_cast<const Table**>(p)=&destroy_table;
 auto* bytes=static_cast<char*>(p);
 *reinterpret_cast<std::uint32_t*>(bytes+0x38)=type;
 *reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x360)={};
 *reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x378)={};
 *reinterpret_cast<game_stl::Vector<std::uint32_t>*>(bytes+0x390)={};
 *reinterpret_cast<game_stl::Vector<std::uint32_t>*>(bytes+0x3a8)={};
 *reinterpret_cast<std::uint32_t*>(bytes+0x3c0)=0;
 return p;
}
void* New_Object_Counts_Event(std::uint32_t type){
 auto* p=game_stl::Game_New(0x3b0);
 try{leaf::Construct_StoryEvent_KZ(p);}catch(...){game_stl::Game_Delete(p,0x3b0);throw;}
 *static_cast<const Table**>(p)=&object_counts_table;
 auto* bytes=static_cast<char*>(p);
 *reinterpret_cast<std::uint32_t*>(bytes+0x38)=type;
 *reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x360)={};
 *reinterpret_cast<game_stl::Vector<std::uint32_t>*>(bytes+0x378)={};
 *reinterpret_cast<game_stl::Vector<std::uint32_t>*>(bytes+0x390)={};
 *reinterpret_cast<std::uint32_t*>(bytes+0x3a8)=1;
 return p;
}
void* New_String_Event(std::uint32_t type){
 auto* p=game_stl::Game_New(0x378);
 try{leaf::Construct_StoryEvent_KZ(p);}catch(...){game_stl::Game_Delete(p,0x378);throw;}
 *static_cast<const Table**>(p)=&string_table;
 *reinterpret_cast<std::uint32_t*>(static_cast<char*>(p)+0x38)=type;
 *reinterpret_cast<game_stl::Vector<game_stl::String>*>(static_cast<char*>(p)+0x360)={};
 return p;
}
void* Delete_String_Event(void* p,std::uint32_t flags){foundation::Destroy_String_Records(static_cast<char*>(p)+0x360);leaf::StoryEventClass_Destroy_PH(p);if(flags&1)game_stl::Game_Delete(p,0x378);return p;}
void* New_Objective_Timeout_Event(){
 auto* p=game_stl::Game_New(0x390);
 try{leaf::Construct_StoryEvent_KZ(p);}catch(...){game_stl::Game_Delete(p,0x390);throw;}
 *static_cast<const Table**>(p)=&objective_timeout_table;
 auto* bytes=static_cast<char*>(p);
 *reinterpret_cast<std::uint32_t*>(bytes+0x38)=52;
 *reinterpret_cast<std::uint64_t*>(bytes+0x360)=0;
 *reinterpret_cast<float*>(bytes+0x368)=-1.0f;
 *reinterpret_cast<std::uint8_t*>(bytes+0x36c)=0;
 // Match the constructor's first qword write without touching the upper union bytes.
 *reinterpret_cast<std::uint64_t*>(bytes+0x370)=0;
 auto* text=reinterpret_cast<game_stl::String*>(bytes+0x370);text->Size=0;text->Capacity=15;
 return p;
}
void* Delete_Objective_Timeout_Event(void* p,std::uint32_t flags){game_stl::Tidy(reinterpret_cast<game_stl::String*>(static_cast<char*>(p)+0x370));leaf::StoryEventClass_Destroy_PH(p);if(flags&1)game_stl::Game_Delete(p,0x390);return p;}
void* New_Construct_Level_Event(){
 auto* p=game_stl::Game_New(0x380);
 try{leaf::Construct_StoryEvent_KZ(p);}catch(...){game_stl::Game_Delete(p,0x380);throw;}
 *static_cast<const Table**>(p)=&construct_level_table;
 auto* bytes=static_cast<char*>(p);
 *reinterpret_cast<std::uint32_t*>(bytes+0x38)=5;
 // Native construction leaves required level+360 uninitialized until mutation.
 *reinterpret_cast<std::int32_t*>(bytes+0x364)=2;
 *reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x368)={};
 return p;
}
void* Delete_Construct_Level_Event(void* p,std::uint32_t flags){foundation::Destroy_String_Records(static_cast<char*>(p)+0x368);leaf::StoryEventClass_Destroy_PH(p);if(flags&1)game_stl::Game_Delete(p,0x380);return p;}
void* New_Flag_Event(){
 auto* p=game_stl::Game_New(0x380);
 try{leaf::Construct_StoryEvent_KZ(p);}catch(...){game_stl::Game_Delete(p,0x380);throw;}
 *static_cast<const Table**>(p)=&flag_table;
 auto* bytes=static_cast<char*>(p);
 *reinterpret_cast<std::uint32_t*>(bytes+0x38)=44;
 *reinterpret_cast<game_stl::Vector<game_stl::String>*>(bytes+0x360)={};
 *reinterpret_cast<std::int32_t*>(bytes+0x378)=0;
 *reinterpret_cast<std::int32_t*>(bytes+0x37c)=3;
 return p;
}
void* Delete_Flag_Event(void* p,std::uint32_t flags){foundation::Destroy_String_Records(static_cast<char*>(p)+0x360);leaf::StoryEventClass_Destroy_PH(p);if(flags&1)game_stl::Game_Delete(p,0x380);return p;}
void* New_Elapsed_Event(){
 auto* p=game_stl::Game_New(0x370);
 try{leaf::Construct_StoryEvent_KZ(p);}catch(...){game_stl::Game_Delete(p,0x370);throw;}
 *static_cast<const Table**>(p)=&elapsed_table;
 *reinterpret_cast<std::uint32_t*>(static_cast<char*>(p)+0x38)=16;
 *reinterpret_cast<std::uint64_t*>(static_cast<char*>(p)+0x360)=0;
 *reinterpret_cast<float*>(static_cast<char*>(p)+0x368)=-1.0f;
 *reinterpret_cast<std::uint8_t*>(static_cast<char*>(p)+0x36c)=0;
 return p;
}
void* Delete_Elapsed_Event(void* p,std::uint32_t flags){leaf::StoryEventClass_Destroy_PH(p);if(flags&1)game_stl::Game_Delete(p,0x370);return p;}
void* New_Conquer_Count_Event(){
 auto* p=game_stl::Game_New(0x368);
 try{leaf::Construct_StoryEvent_KZ(p);}catch(...){game_stl::Game_Delete(p,0x368);throw;}
 *static_cast<const Table**>(p)=&conquer_count_table;
 *reinterpret_cast<std::uint32_t*>(static_cast<char*>(p)+0x38)=15;
 *reinterpret_cast<std::uint32_t*>(static_cast<char*>(p)+0x360)=0;
 // The recovered constructor leaves threshold+364 uninitialized until mutation.
 return p;
}
void* New_Accumulate_Event(){
 auto* p=game_stl::Game_New(0x368);
 try{leaf::Construct_StoryEvent_KZ(p);}catch(...){game_stl::Game_Delete(p,0x368);throw;}
 *static_cast<const Table**>(p)=&accumulate_table;
 *reinterpret_cast<std::uint32_t*>(static_cast<char*>(p)+0x38)=14;
 *reinterpret_cast<std::uint64_t*>(static_cast<char*>(p)+0x360)=0;
 return p;
}
void* New_Era_Event(std::uint32_t type){
 auto* p=game_stl::Game_New(0x368);
 try{leaf::Construct_StoryEvent_KZ(p);}catch(...){game_stl::Game_Delete(p,0x368);throw;}
 *static_cast<const Table**>(p)=&era_table;
 *reinterpret_cast<std::uint32_t*>(static_cast<char*>(p)+0x38)=type;
 *reinterpret_cast<std::uint64_t*>(static_cast<char*>(p)+0x360)=~std::uint64_t{0};
 return p;
}
void* New_Retreat_Event(){
 auto* p=game_stl::Game_New(0x368);
 try{leaf::Construct_StoryEvent_KZ(p);}catch(...){game_stl::Game_Delete(p,0x368);throw;}
 *static_cast<const Table**>(p)=&retreat_table;
 *reinterpret_cast<std::uint32_t*>(static_cast<char*>(p)+0x38)=21;
 *reinterpret_cast<std::int32_t*>(static_cast<char*>(p)+0x360)=3;
 return p;
}
void* New_Difficulty_Event(){
 auto* p=game_stl::Game_New(0x368);
 try{leaf::Construct_StoryEvent_KZ(p);}catch(...){game_stl::Game_Delete(p,0x368);throw;}
 *static_cast<const Table**>(p)=&difficulty_table;
 *reinterpret_cast<std::uint32_t*>(static_cast<char*>(p)+0x38)=43;
 // The recovered constructor leaves the difficulty payload uninitialized.
 return p;
}
void* Delete_Difficulty_Event(void* p,std::uint32_t flags){leaf::StoryEventClass_Destroy_PH(p);if(flags&1)game_stl::Game_Delete(p,0x368);return p;}
void* Delete_Event_Strings(void* p,std::uint32_t flags){return Delete_Nested(p,flags,false);}
void* Delete_Event_Prerequisites(void* p,std::uint32_t flags){return Delete_Nested(p,flags,true);}
void Install_Event_Table(void* p) noexcept{*static_cast<const Table**>(p)=&table;}
void Install_Event_Nested_Vector(void* p,bool prerequisites) noexcept{*static_cast<const Delete**>(p)=nested[prerequisites?1:0];}
void* Delete_Event(void* p,std::uint32_t flags){leaf::StoryEventClass_Destroy_PH(p);if(flags&1)game_stl::Game_Delete(p,0x360);return p;}
}
