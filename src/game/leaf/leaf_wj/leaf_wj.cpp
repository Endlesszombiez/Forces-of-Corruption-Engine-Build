#include "game/leaf/leaf_abd/leaf_api_abd.hpp"
#include "game/players/registry_access.hpp"
#include "game/ui/contained_widget_slots.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/modes/formation_altitude.hpp"
#include "game/leaf/leaf_ae/entry12_lookup.hpp"
#include "game/leaf/leaf_k/scaled_field_3a0.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/statics/static_templates.hpp"
#include "game/ai/goal_system.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/foundation/trade_route_database.hpp"
#include "game/collision/static_query_storage.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/goal_manager.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/xml/document.hpp"
#include "game/foundation/uint32_pointer_map.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include <stdexcept>
#include "game/factions/record_runtime.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/foundation/type_directory_lifetime.hpp"
#include "game/foundation/name_references.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/audio/music_event_reference.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/gameobject/type_lifetime.hpp"
#include "game/story/subplot_runtime.hpp"
#include "game/lua/script/weighted_type_list.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/startup_builtins.hpp"
#include "game/foundation/name_references.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/lua/lua_ai/leaf_api_lua_ai.hpp"
#include "game/lua/lua_ay/leaf_api_lua_ay.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/ability/registry.hpp"
#include "game/gameobject/attachment_transform.hpp"
#include "game/config/perception.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_reference_array.hpp"
#include "game/render/player_palette.hpp"
#include "game/render/color_conversion.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/localization/database.hpp"
#include "game/xml/document.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
// Original names unknown except where RTTI identifies the class.
#include "core/hook.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_kc/leaf_api_kc.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_oo/leaf_api_oo.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/identity_map.hpp"
#include <cstddef>
#include <cstring>
namespace {
struct Owned_Object_WJ { std::uint8_t Pad[0x58]; std::int32_t Owner; };
static_assert(offsetof(Owned_Object_WJ,Owner)==0x58);
struct Goal_Node_WJ { Goal_Node_WJ* Next; void* Previous; std::uint64_t Key; game_stl::Vector<void*>* Goals; };
static_assert(offsetof(Goal_Node_WJ,Goals)==0x18);
struct Goal_Collections_WJ { std::uint8_t Pad[0x48]; Goal_Node_WJ* Head; };
static_assert(offsetof(Goal_Collections_WJ,Head)==0x48);
// WeightedTypeListClass, constructor 14068d580; wrapper RTTI at 1408b6230.
struct Weighted_List_WJ { std::uint8_t Base[0x28]; void* First; void* Last; void* End; };
static_assert(offsetof(Weighted_List_WJ,First)==0x28);
static_assert(offsetof(Weighted_List_WJ,Last)==0x30);
static_assert(offsetof(Weighted_List_WJ,End)==0x38);
struct Lua_Member_WJ { std::uint8_t Base[0x28]; void* Method; void* Owner; std::uint8_t Flag; };
static_assert(offsetof(Lua_Member_WJ,Method)==0x28);
static_assert(offsetof(Lua_Member_WJ,Owner)==0x30);
static_assert(offsetof(Lua_Member_WJ,Flag)==0x38);
struct Corruption_Record_WJ { std::uint8_t Data[0x68]; };
static_assert(sizeof(Corruption_Record_WJ)==0x68);
struct Corruption_Dialog_WJ { std::uint8_t Pad[0x2b30]; Corruption_Record_WJ* Records; std::int32_t Count; std::uint8_t Pad3c[4]; std::int32_t Value; std::uint8_t Busy; std::uint8_t Pad45[3]; void* Info; std::uint8_t Pad50[8]; std::uint8_t Enabled; };
static_assert(offsetof(Corruption_Dialog_WJ,Records)==0x2b30);
static_assert(offsetof(Corruption_Dialog_WJ,Count)==0x2b38);
static_assert(offsetof(Corruption_Dialog_WJ,Value)==0x2b40);
static_assert(offsetof(Corruption_Dialog_WJ,Busy)==0x2b44);
static_assert(offsetof(Corruption_Dialog_WJ,Info)==0x2b48);
static_assert(offsetof(Corruption_Dialog_WJ,Enabled)==0x2b58);
struct Story_Manager_WJ { std::uint8_t Pad[0xa0]; std::uint8_t Trigger; };
static_assert(offsetof(Story_Manager_WJ,Trigger)==0xa0);
struct Position_WJ { std::uint8_t Pad[0x78]; float X,Y; };
static_assert(offsetof(Position_WJ,X)==0x78);
static_assert(offsetof(Position_WJ,Y)==0x7c);
struct Threat_Area_WJ { std::uint8_t Pad[0x98]; float Rectangle[4]; void* Object; std::uint8_t Cells[0x40]; void* UseCells; };
static_assert(offsetof(Threat_Area_WJ,Rectangle)==0x98);
static_assert(offsetof(Threat_Area_WJ,Object)==0xa8);
static_assert(offsetof(Threat_Area_WJ,Cells)==0xb0);
static_assert(offsetof(Threat_Area_WJ,UseCells)==0xf0);
struct Threat_Player_WJ { std::uint8_t Pad[0x50]; void* Player; };
static_assert(offsetof(Threat_Player_WJ,Player)==0x50);
struct Threat_Context_WJ { std::uint8_t Pad[0x58]; Threat_Player_WJ* Input; };
static_assert(offsetof(Threat_Context_WJ,Input)==0x58);
struct Budget_Record_WJ { std::uint8_t Pad[0x68]; void** First; void** Last; };
static_assert(offsetof(Budget_Record_WJ,First)==0x68);
static_assert(offsetof(Budget_Record_WJ,Last)==0x70);
struct AI_Budget_WJ { std::uint8_t Base[0x28]; foundation::IdentityMap Map; };
static_assert(offsetof(AI_Budget_WJ,Map)==0x28);
}
namespace leaf {
bool Evaluate_Default_Group_WJ(void* self,void* input,double* output) { return Evaluate_Group_Perception_VY(self,input,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d00>(),output); }
REIMPL_REPLACE(0x1406d9f60,leaf::Evaluate_Default_Group_WJ);
std::uint8_t Evaluate_Default_Normalized_Sum_WJ(void* self,void* input,double* output) { return Evaluate_Normalized_Sum_WI(self,input,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d0c>(),output); }
REIMPL_REPLACE(0x1406dbce0,leaf::Evaluate_Default_Normalized_Sum_WJ);
void Preload_Shader_Patterns_Forward_WJ() { Preload_Shader_Patterns_WD(); }
REIMPL_REPLACE(0x14013e180,leaf::Preload_Shader_Patterns_Forward_WJ);
bool Queue_Owner_Timed_Effect_WJ(void* self,void* object,void* target) {
    // signature from call site 14070f4bb: entry rcx/rdx/r8 are still defined.
    using Enabled=bool(*)(void*,void*,void*);
    if(!(*static_cast<Enabled**>(self))[5](self,object,target)) return false;
    void* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),static_cast<Owned_Object_WJ*>(object)->Owner);
    return Queue_Timed_Effect_WB(self,object,player,target);
}
REIMPL_REPLACE(0x14070f4a0,leaf::Queue_Owner_Timed_Effect_WJ);
bool Play_Next_Hero_Clash_WJ() {
    auto* manager=audio::Speech_Field<void,0x0>();
    Kill_All_Active_Speech_WD(manager,1);
    const auto index=*audio::Speech_Conversation_Field<std::int32_t,0x0>();
    *audio::Speech_Conversation_Field<void*,0x8>()=nullptr;
    if(index<0) return false;
    const char* name=audio::Speech_Conversation_Names()[index];
    if(name) {
        *audio::Speech_Conversation_Field<std::int32_t,0x0>()=index+1;
        game_stl::String text; game_stl::Construct_Empty(&text);
        Assign_String_TA(&text,name,std::strlen(name));
        void* event=Find_Name_Value_Sentinel10(manager,&text);
        game_stl::Tidy(&text);
        if(event) { Queue_Speech_Event_BQ(manager,event); *audio::Speech_Conversation_Field<void*,0x8>()=event; *reinterpret_cast<std::int32_t*>(&audio::Speech_Conversation_Phase())=1; return true; }
    }
    *reinterpret_cast<std::int32_t*>(&audio::Speech_Conversation_Phase())=0; *audio::Speech_Conversation_Field<std::int32_t,0x0>()=0; return false;
}
REIMPL_REPLACE(0x1403225a0,leaf::Play_Next_Hero_Clash_WJ);
void Sort_Goal_Collections_WJ(void* self) {
    auto* owner=static_cast<Goal_Collections_WJ*>(self);
    for(auto* node=owner->Head->Next;node!=owner->Head;node=node->Next) if(node->Goals) {
        auto* v=node->Goals;
        Sort_Instantiated_Goals_VQ(v->First,v->Last,v->Last-v->First,reimpl::original<bool(*)(void**,void**)>(0x1407220c0));
    }
}
REIMPL_REPLACE(0x1407229d0,leaf::Sort_Goal_Collections_WJ);
void* Construct_Weighted_Type_List_WJ(void* self) {
    return engine::lua::Construct_Weighted_Type_List(self);
}
REIMPL_REPLACE(0x14068d580,leaf::Construct_Weighted_Type_List_WJ);
void Choose_Corruption_Option_WJ(void* self,std::int32_t index) {
    auto* d=static_cast<Corruption_Dialog_WJ*>(self);
    if(!d->Enabled||d->Busy||!d->Info||!d->Records||index<0||index>=d->Count)return;
    if(!Corruption_Requirements_Met(&d->Records[index],Current_Pointer(::players::Primary_Field<void>())))return;
    void* event=game_stl::Game_New(0x158); if(event)event=SpecialAbilityEvent_Construct_QE(event);
    reimpl::original<void*(*)(void*,void*,std::int32_t,void*)>(0x1404b5450)(event,&d->Records[index],d->Value,d->Info);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event); Close_Corruption_Dialog_VV(self);
    auto* manager=*engine::modes::Manager_Field<Story_Manager_WJ*,0x38>();
    Post_Generic_Story_Trigger_UR(&manager->Trigger,"choose_corruption_option");
}
REIMPL_REPLACE(0x1403de390,leaf::Choose_Corruption_Option_WJ);
bool Evaluate_Area_Threat_WJ(void* self,void* context,double* output) {
    auto* s=static_cast<Threat_Area_WJ*>(self);
    if(s->Object&&!s->UseCells) {
        void* object=s->Object;
        s->Rectangle[2]=Get_Object_Scale_WI(GameObject_Get_Effective_Type_OV(object),object)*2.0f;
        object=s->Object;
        const float height=Get_Object_Scale_WI(GameObject_Get_Effective_Type_OV(object),object)*2.0f;
        s->Rectangle[3]=height;
        auto* position=static_cast<Position_WJ*>(s->Object);
        s->Rectangle[0]=position->X-s->Rectangle[2]/2.0f;
        s->Rectangle[1]=position->Y-height/2.0f;
    }
    void* player=static_cast<Threat_Context_WJ*>(context)->Input->Player;
    void* grid=*engine::modes::Tactical_Perception_Grid_Field<void*>();
    const float result=s->UseCells?Average_Threat_In_Cell_List_OO(grid,s->Cells,player):Average_Threat_In_Rectangle_OO(grid,s->Rectangle,player);
    *output=static_cast<double>(result); return true;
}
REIMPL_REPLACE(0x14072e410,leaf::Evaluate_Area_Threat_WJ);
std::uintptr_t Destroy_AI_Budget_WJ(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    engine::ai::Install_Budget_Table(self);
    auto* s=static_cast<AI_Budget_WJ*>(self);
    for(auto* node=s->Map.sentinel->next;node!=s->Map.sentinel;node=node->next) {
        auto* record=reinterpret_cast<Budget_Record_WJ*>(node->value);
        for(auto** item=record->First;item!=record->Last;++item) {
            // signature from call site 140610b30: rcx object, edx deleting flag 1.
            if(*item) { using Dtor=void*(*)(void*,std::uint32_t); (*static_cast<Dtor**>(*item))[0](*item,1); }
            record=reinterpret_cast<Budget_Record_WJ*>(node->value);
        }
        // AIBudgetClass-owned record's scalar deleting destructor, 140610b4d.
        if(record) { using Dtor=void*(*)(void*,std::uint32_t); (*reinterpret_cast<Dtor**>(record))[0](record,1); }
    }
    foundation::clear_identity_map(&s->Map);
    statics::Destroy_Hash_Map_Trivial<0x20>(reinterpret_cast<std::uint8_t*>(&s->Map));
    // Explicit pass-through positions preserve the tail-forward ABI (rule 9).
    return Destroy_AI_Diagnostics_WG(self,pass_rdx,pass_r8,pass_r9);
}
REIMPL_REPLACE(0x140610ae0,leaf::Destroy_AI_Budget_WJ);
}

#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include <emmintrin.h>
namespace {
struct Enum_Map_WJ { std::uint8_t Flag; std::uint8_t Pad[3]; float MaxLoad; game_stl::ListNode* Head; std::uint64_t Size; game_stl::Vector<void*> Buckets; std::uint64_t Mask,MaxIndex; };
static_assert(sizeof(Enum_Map_WJ)==0x40);
static_assert(offsetof(Enum_Map_WJ,Flag)==0);
static_assert(offsetof(Enum_Map_WJ,MaxLoad)==4);
static_assert(offsetof(Enum_Map_WJ,Head)==8);
static_assert(offsetof(Enum_Map_WJ,Size)==0x10);
static_assert(offsetof(Enum_Map_WJ,Buckets)==0x18);
static_assert(offsetof(Enum_Map_WJ,Mask)==0x30);
static_assert(offsetof(Enum_Map_WJ,MaxIndex)==0x38);
struct Enum_Conversion_WJ { void* Vtable; Enum_Map_WJ Names,Values; std::uint64_t Tail; };
static_assert(offsetof(Enum_Conversion_WJ,Names)==8);
static_assert(offsetof(Enum_Conversion_WJ,Values)==0x48);
static_assert(offsetof(Enum_Conversion_WJ,Tail)==0x88);
static_assert(sizeof(Enum_Conversion_WJ)==0x90);
void Construct_Enum_Map_WJ(Enum_Map_WJ* m) {
    m->MaxLoad=0; m->Flag=0; m->Head=nullptr; m->Size=0;
    auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x38)); head->Next=head;head->Prev=head;m->Head=head;
    m->Buckets={};m->Mask=7;m->MaxIndex=8;m->MaxLoad=1.0f;
    leaf::Assign_Qword_Storage_KO(&m->Buckets,16,reinterpret_cast<std::uint64_t>(head));
}
Enum_Conversion_WJ* Create_Enum_Conversion_WJ(std::uintptr_t table,std::uintptr_t nameAddress,std::uint64_t length) {
    auto* result=static_cast<Enum_Conversion_WJ*>(game_stl::Game_New(0x90));
    if(result) {
        game_stl::String name;name.Pointer=static_cast<char*>(game_stl::Game_New(32));name.Size=length;name.Capacity=31;
        std::memcpy(name.Pointer,reimpl::at<char>(nameAddress),length);name.Pointer[length]=0;
        leaf::Construct_UInt_Conversion_QP(result,&name);reimpl::use_original_vtable(result,table);
        Construct_Enum_Map_WJ(&result->Names);Construct_Enum_Map_WJ(&result->Values);result->Tail=0;game_stl::Tidy(&name);
    }
    return result;
}
void Register_Inline_Enum_WJ(void* result,std::int32_t key,const char* text) {
    game_stl::String name;name.Size=std::strlen(text);name.Capacity=15;std::memcpy(name.Buffer,text,name.Size+1);
    leaf::Register_Enum_Name_VU(result,key,&name);game_stl::Tidy(&name);
}
struct Lua_Type_WJ { void* Unused; Lua_Type_WJ* Parent; };
static_assert(offsetof(Lua_Type_WJ,Parent)==8);
struct Lua_Value_WJ { void** Vtable; std::int32_t References; std::uint8_t Pad[4]; union { double Number; std::uint8_t Boolean; }; };
static_assert(offsetof(Lua_Value_WJ,Number)==0x10);
static_assert(offsetof(Lua_Value_WJ,Boolean)==0x10);
struct Lua_String_WJ { std::uint8_t Base[0x10]; game_stl::String Text; };
static_assert(offsetof(Lua_String_WJ,Text)==0x10);
struct Lua_Arguments_WJ { std::uint8_t Base[0x10]; game_stl::Vector<void*> Values; };
static_assert(offsetof(Lua_Arguments_WJ,Values)==0x10);
// LuaVar slots 0/1/4. Signatures from call sites 14057e5f5, 14057e6aa,
// 14057e681, 1406a8329 and 14069a91e: only rcx is defined after calls.
void AddRef_WJ(void* v) { using F=void(*)(void*);(*static_cast<F**>(v))[0](v); }
void Release_WJ(void* v) { using F=void(*)(void*);(*static_cast<F**>(v))[1](v); }
bool Is_Type_WJ(void* v,std::uintptr_t type) {
    if(!v)return false;using F=Lua_Type_WJ*(*)(void*);
    for(auto* t=(*static_cast<F**>(v))[4](v);t;t=t->Parent)if(engine::lua::Type_Matches(t,type))return true;
    return false;
}
struct Object_Wrapper_WJ { std::uint8_t Pad[0x60]; GameObjectClass* Object; };
static_assert(offsetof(Object_Wrapper_WJ,Object)==0x60);
struct GUI_Entry_WJ { std::uint8_t Pad[8]; void* Component; };
static_assert(offsetof(GUI_Entry_WJ,Component)==8);
struct Planet_Object_WJ { std::uint8_t Pad[0x335]; std::int8_t Planet; };
static_assert(offsetof(Planet_Object_WJ,Planet)==0x335);
struct Ground_Base_Block_WJ { std::uint8_t Pad[0x30]; void* Object; std::uint8_t Ready; std::uint8_t Pad39[3]; std::int32_t Level; };
static_assert(offsetof(Ground_Base_Block_WJ,Object)==0x30);
static_assert(offsetof(Ground_Base_Block_WJ,Ready)==0x38);
static_assert(offsetof(Ground_Base_Block_WJ,Level)==0x3c);
}
namespace leaf {
void* Create_Formation_Grouping_Enum_WJ(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Formation_Grouping);}
REIMPL_REPLACE(0x1405de0f0,leaf::Create_Formation_Grouping_Enum_WJ);
void* Create_Unit_Collision_Enum_WJ(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Unit_Collision);}
REIMPL_REPLACE(0x1405e1110,leaf::Create_Unit_Collision_Enum_WJ);
std::uint32_t Override_Max_Speed_WJ(void* self,void* script,void* arguments) {
    auto* s=static_cast<Object_Wrapper_WJ*>(self);if(!s->Object)return 0;
    auto* args=static_cast<Lua_Arguments_WJ*>(arguments);
    if(((reinterpret_cast<std::uintptr_t>(args->Values.Last)-reinterpret_cast<std::uintptr_t>(args->Values.First))&~std::uintptr_t{7})==0){Script_Error_VR(script,reimpl::at<char>(0x1408a0cb0));return 0;}
    void* boolean=args->Values.First[0];if(Is_Type_WJ(boolean,0x140a157b0))AddRef_WJ(boolean);else boolean=nullptr;
    void* number=args->Values.First[0];if(Is_Type_WJ(number,0x140a157c0))AddRef_WJ(number);else number=nullptr;
    if(boolean&&!static_cast<Lua_Value_WJ*>(boolean)->Boolean)gameobject::Reset_Locomotor_29C_2A0(s->Object);
    if(number){gameobject::Set_Locomotor_Value_2A0(s->Object,static_cast<float>(static_cast<Lua_Value_WJ*>(number)->Number));Release_WJ(number);}
    if(boolean)Release_WJ(boolean);return 0;
}
REIMPL_REPLACE(0x14057e590,leaf::Override_Max_Speed_WJ);
std::uint32_t Set_GUI_Component_Text_WJ(void*,void* script,void* arguments) {
    auto* args=static_cast<Lua_Arguments_WJ*>(arguments);const auto count=args->Values.Last-args->Values.First;
    if(count!=2){Script_Error_VR(script,reimpl::at<char>(0x1408bbd10),count);return 0;}
    void* name=args->Values.First[0];
    if(!Is_Type_WJ(name,0x140a157d0)){Script_Error_VR(script,reimpl::at<char>(0x1408bbd60));return 0;}
    AddRef_WJ(name);
    auto* entry=reimpl::original<GUI_Entry_WJ*(*)(const char*)>(0x140347b70)(static_cast<Lua_String_WJ*>(name)->Text.c_str());
    if(!entry||!entry->Component){Script_Error_VR(script,reimpl::at<char>(0x1408bbda8));Release_WJ(name);return 0;}
    void* id=args->Values.First[1];
    if(!Is_Type_WJ(id,0x140a157d0)){Script_Error_VR(script,reimpl::at<char>(0x1408bbde0));Release_WJ(name);return 0;}
    AddRef_WJ(id);game_stl::WString text;text.Buffer[0]=0;text.Size=0;text.Capacity=7;
    if(!Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),static_cast<Lua_String_WJ*>(id)->Text.c_str(),&text))Script_Error_VR(script,reimpl::at<char>(0x1408bbe30));
    else { // signature from call site 1406a8458: rcx component, rdx text, r8b 1, r9d 0.
        using Set=void(*)(void*,void*,std::uint8_t,std::uint32_t);(*static_cast<Set**>(entry->Component))[0x148/8](entry->Component,&text,1,0);
    }
    game_stl::Tidy(&text);Release_WJ(id);Release_WJ(name);return 0;
}
REIMPL_REPLACE(0x1406a82d0,leaf::Set_GUI_Component_Text_WJ);
void* Wait_For_Ground_Base_WJ(void* self,void* script,void* arguments) {
    auto* args=static_cast<Lua_Arguments_WJ*>(arguments);const auto count=args->Values.Last-args->Values.First;
    if(count!=2){Script_Error_VR(script,"WaitForGroundBase : Invalid number of parameters: %d should be 2.",count);return nullptr;}
    void* input=args->Values.First[0];void* planet=nullptr;
    if(input){AddRef_WJ(input);if(Is_Type_WJ(input,0x140a43b18)){AddRef_WJ(input);planet=input;}Release_WJ(input);}
    void* result=nullptr;
    auto error=[&](const char* message){Script_Error_VR(script,message);};
    if(!planet||static_cast<Planet_Object_WJ*>(::engine::lua::Wrapped_Object_Value<void*>(planet))->Planet==-1)error("WaitForStarbase : Invalid type for parameter 1.  Expected planet game object.");
    else {
        void* number=args->Values.First[1];
        if(!Is_Type_WJ(number,0x140a157c0))error("WaitForStarbase : Invalid type for parameter 2.  Expected number.");
        else {
            const double value=static_cast<Lua_Value_WJ*>(number)->Number;
            if(!(0.0>value)&&!(value>5.0)) {
                auto* block=reimpl::original<Ground_Base_Block_WJ*(*)(std::int32_t)>(0x14069a680)(0x812);
                const auto level=_mm_cvttsd_si32(_mm_set_sd(value));
                block->Object=::engine::lua::Wrapped_Object_Value<void*>(planet);block->Level=level;block->Ready=0;
                result=reimpl::original<void*(*)(void*,void*)>(0x140256d40)(self,block);
            }else Script_Error_VR(script,"WaitForStarBase : Invalid value %d for parameter 2.  Must be between %d and %d.",_mm_cvttsd_si32(_mm_set_sd(value)),0,5);
        }
    }
    if(planet)Release_WJ(planet);return result;
}
REIMPL_REPLACE(0x14069a8b0,leaf::Wait_For_Ground_Base_WJ);
}

#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_api.hpp"
#include <intrin.h>
namespace {
struct Collider_TLS_WJ { std::uint8_t Pad[0xd4]; std::int32_t Epoch; };
static_assert(offsetof(Collider_TLS_WJ,Epoch)==0xd4);
struct Color_Object_WJ { void** Vtable; std::uint8_t Rest[0x88]; };
static_assert(sizeof(Color_Object_WJ)==0x90);
struct Label_WJ { std::uint8_t Pad[0x98]; game_stl::WString Text; std::uint8_t PadB8[0x20]; std::uint32_t Id; std::uint8_t PadDc[4]; void* Widget; std::uint8_t Open, PadE9[7]; Color_Object_WJ Colors[3]; };
static_assert(offsetof(Label_WJ,Text)==0x98);
static_assert(offsetof(Label_WJ,Id)==0xd8);
static_assert(offsetof(Label_WJ,Widget)==0xe0);
static_assert(offsetof(Label_WJ,Open)==0xe8);
static_assert(offsetof(Label_WJ,Colors)==0xf0);
struct Collision_Type_WJ { std::uint8_t Pad[0x56]; std::uint8_t Collidable; std::uint8_t Pad57[0x19a9]; float Radius; };
static_assert(offsetof(Collision_Type_WJ,Collidable)==0x56);
static_assert(offsetof(Collision_Type_WJ,Radius)==0x1a00);
struct Effect_Object_WJ { std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t Pad84[0x214]; Collision_Type_WJ* Type; };
static_assert(offsetof(Effect_Object_WJ,Position)==0x78);
static_assert(offsetof(Effect_Object_WJ,Type)==0x298);
struct Effect_Manager_WJ { std::uint8_t Pad[0x18]; void* Objects; };
static_assert(offsetof(Effect_Manager_WJ,Objects)==0x18);
struct Object_List_WJ { void* Vtable; void** Items; std::int32_t Count; };
static_assert(offsetof(Object_List_WJ,Items)==8);
static_assert(offsetof(Object_List_WJ,Count)==0x10);
struct Trade_Route_WJ { game_stl::String Name; std::uint32_t Crc; };
static_assert(offsetof(Trade_Route_WJ,Name)==0);
static_assert(offsetof(Trade_Route_WJ,Crc)==0x20);
}
namespace leaf {
void Set_Label_Visible_WJ(void* self,std::uint8_t visible) {
    auto* s=static_cast<Label_WJ*>(self);float color[4];
    for(auto& object:s->Colors) {
        auto** vtable=object.Vtable; // Loaded before the color constructor, as in the original.
        void* rgba=engine::graphics::Color_Constructor<void*(*)(void*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(color,255,255,255,visible?255:0);
        // signature from call sites 1401e98f6/1401e992d/1401e9964: rcx member, rdx color.
        reinterpret_cast<void(*)(void*,void*)>(vtable[5])(&object,rgba);

    }
    // Showing the combobox must not expand its popup. Hiding it cancels any open list.
    if(!visible) s->Open=0;
    if(s->Widget) {
        using SetVisible=void(*)(void*,std::uint8_t);
        (*static_cast<SetVisible**>(s->Widget))[10](s->Widget,s->Open);
    }
    if(!visible&&s->Widget){s->Text.Size=0;if(s->Text.Capacity>7)s->Text.Pointer[0]=0;else s->Text.Buffer[0]=0;s->Id=0xffffffff;Refresh_Label_Text_WH(self);}
}
REIMPL_REPLACE(0x1401e98a0,leaf::Set_Label_Visible_WJ);
std::uint8_t Apply_Area_Timed_Effect_WJ(void* self,void* source,void* target,void* removeOwner,void* addOwner) {
    if(!source||!target||source!=target)return 0;
    auto* object=static_cast<Effect_Object_WJ*>(source);std::uint8_t changed=0;
    if(object->Type->Radius>0.0f) {
        float point[3]={object->Position[0],object->Position[1],object->Position[2]};
        auto* manager=*engine::modes::Manager_Field<Effect_Manager_WJ*,0x38>();
        auto* list=static_cast<Object_List_WJ*>(Filter_Objects_KX(manager->Objects,3,-1,-1,point,object->Type->Radius,0x7fffffff,-1));
        if(list)for(std::int32_t i=0;i<list->Count;++i){void* item=list->Items[i];if(!item)continue;if(removeOwner)changed|=static_cast<std::uint8_t>(Remove_Effect_From_Player_VY(self,source,removeOwner,item));if(addOwner)changed|=static_cast<std::uint8_t>(Queue_Timed_Effect_WB(self,source,addOwner,item));}
    }else{if(removeOwner)changed=static_cast<std::uint8_t>(Remove_Effect_From_Player_VY(self,source,removeOwner,target));if(addOwner)changed|=static_cast<std::uint8_t>(Queue_Timed_Effect_WB(self,source,addOwner,target));}
    return changed;
}
REIMPL_REPLACE(0x14070f950,leaf::Apply_Area_Timed_Effect_WJ);
void* Any_Static_Collider_WJ(void*,void* script,void* arguments){
 auto& objects=collision::Static_Query_Objects(collision::Static_Query::IonStorm);objects.Last=objects.First;
 Collect_Static_Colliders_WA(script,arguments,&objects);bool found=false;
 for(std::uint32_t i=0;i<objects.size();++i)if(static_cast<Effect_Object_WJ*>(objects.First[i])->Type->Collidable){found=true;break;}
 return luascript::Return_Variable(nullptr,luascript::New_Bool(found));
}
REIMPL_REPLACE(0x1406a4b50,leaf::Any_Static_Collider_WJ);
void Parse_Trade_Route_WJ(void* self,void* cursor) {engine::resources::Parse_Trade_Route(self,cursor);}
REIMPL_REPLACE(0x1405c3840,leaf::Parse_Trade_Route_WJ);
}

#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
namespace {
struct Ability_Count_WJ { void* Vtable; std::int32_t Count; };
static_assert(offsetof(Ability_Count_WJ,Count)==8);
struct Ability_Pause_WJ { std::uint8_t Pad[0x28]; std::uint8_t Paused; };
static_assert(offsetof(Ability_Pause_WJ,Paused)==0x28);
struct Ability_Object_WJ { void** Vtable; std::uint8_t Pad8[0xe8]; void* Health; std::uint8_t PadF8[8]; Ability_Pause_WJ* Pause; std::uint8_t Pad108[0x108]; Ability_Count_WJ* Count; std::uint8_t Pad218[0x98]; Ability_Object_WJ* Parent; std::uint8_t Pad2b8[0x7b]; std::int8_t MovementSlot; std::uint8_t Pad334[0x14]; std::int8_t TeamSlot; std::uint8_t Pad349[0x2f]; std::int8_t AbilitySlot; std::uint8_t Pad379[0xa]; std::int8_t CountSlot; std::uint8_t Pad384[6]; std::int8_t BlockSlot; std::uint8_t Pad38b[0x1c]; std::uint8_t CountRequired; std::uint8_t Pad3a8[0xd8]; void* Ability; std::uint8_t Enabled; };
static_assert(offsetof(Ability_Object_WJ,Health)==0xf0);
static_assert(offsetof(Ability_Object_WJ,Pause)==0x100);
static_assert(offsetof(Ability_Object_WJ,Count)==0x210);
static_assert(offsetof(Ability_Object_WJ,Parent)==0x2b0);
static_assert(offsetof(Ability_Object_WJ,MovementSlot)==0x333);
static_assert(offsetof(Ability_Object_WJ,TeamSlot)==0x348);
static_assert(offsetof(Ability_Object_WJ,AbilitySlot)==0x378);
static_assert(offsetof(Ability_Object_WJ,CountSlot)==0x383);
static_assert(offsetof(Ability_Object_WJ,BlockSlot)==0x38a);
static_assert(offsetof(Ability_Object_WJ,CountRequired)==0x3a7);
static_assert(offsetof(Ability_Object_WJ,Ability)==0x480);
static_assert(offsetof(Ability_Object_WJ,Enabled)==0x488);
void* Query_Behavior_WJ(void* object,std::uint32_t kind) {
    // signature from call sites 1403a335e/1403a33a3/1403a3409/1403a34d0: rcx object, edx kind.
    using F=void*(*)(void*,std::uint32_t);return (*static_cast<F**>(object))[2](object,kind);
}
struct Radar_Map_WJ { std::uint8_t Pad[0xe8]; std::int32_t Width,Height; std::uint8_t PadF0[0x40]; std::uint32_t Color; std::uint8_t Pad134[0x32c]; void* Reference; };
static_assert(offsetof(Radar_Map_WJ,Width)==0xe8);
static_assert(offsetof(Radar_Map_WJ,Height)==0xec);
static_assert(offsetof(Radar_Map_WJ,Color)==0x130);
static_assert(offsetof(Radar_Map_WJ,Reference)==0x460);
struct Radar_Entry_WJ { std::uint8_t Data[0x20]; };
static_assert(sizeof(Radar_Entry_WJ)==0x20);
struct Radar_Controller_WJ { Radar_Map_WJ* Map; std::int32_t Mode; std::uint8_t PadC[0x4c]; Radar_Entry_WJ* Selected; Radar_Entry_WJ* Entries; void* Reference; std::uint8_t Pad70[4]; float BoundsA[2],BoundsB[2]; std::uint8_t Pad84[0x24]; void* TextureA; float ColorA[4]; std::uint8_t PadC0[0x24]; float BoundsC[2],BoundsD[2]; std::uint8_t PadF4[0x24]; void* TextureB; float ColorB[4]; std::uint8_t Pad130[4]; std::int32_t Index; std::uint8_t Pad138[0x3e0]; std::uint32_t State; };
static_assert(offsetof(Radar_Controller_WJ,Map)==0);
static_assert(offsetof(Radar_Controller_WJ,Mode)==8);
static_assert(offsetof(Radar_Controller_WJ,Selected)==0x58);
static_assert(offsetof(Radar_Controller_WJ,Entries)==0x60);
static_assert(offsetof(Radar_Controller_WJ,Reference)==0x68);
static_assert(offsetof(Radar_Controller_WJ,BoundsA)==0x74);
static_assert(offsetof(Radar_Controller_WJ,BoundsB)==0x7c);
static_assert(offsetof(Radar_Controller_WJ,TextureA)==0xa8);
static_assert(offsetof(Radar_Controller_WJ,ColorA)==0xb0);
static_assert(offsetof(Radar_Controller_WJ,BoundsC)==0xe4);
static_assert(offsetof(Radar_Controller_WJ,BoundsD)==0xec);
static_assert(offsetof(Radar_Controller_WJ,TextureB)==0x118);
static_assert(offsetof(Radar_Controller_WJ,ColorB)==0x120);
static_assert(offsetof(Radar_Controller_WJ,Index)==0x134);
static_assert(offsetof(Radar_Controller_WJ,State)==0x518);
}
namespace leaf {
bool Set_Object_Ability_11_WJ(void* self,std::uint8_t enabled) {
    auto* s=static_cast<Ability_Object_WJ*>(self);auto* globals=engine::ability::Table_As<void>();
    bool blocked=false;
    if(s->Health&&::leaf::Ratio_104_Below_Limit_Entry(s->Health))blocked=true;
    else if(s->Health&&::leaf::Ratio_110_At_Most_Limit_Entry(s->Health)&&engine::ability::Flag2c(globals,11))blocked=true;
    if(!blocked&&s->CountRequired){if(s->CountSlot==-1){auto* p=s->Parent;if(!p||p->CountSlot==-1||!p->Count||p->Count->Count==0)blocked=true;}else if(!s->Count||s->Count->Count==0)blocked=true;}
    if(!blocked){
        if((s->Pause&&s->Pause->Paused)||s->BlockSlot!=-1)blocked=true;
        else if(s->AbilitySlot!=-1){void* ability=Query_Behavior_WJ(self,0x46);if(ability&&!Slot_Value_Nonpositive(ability,11)&&Slot_Flag_Clear_Or_Value_Ordered(ability,11))blocked=true;}
        if(!blocked&&s->TeamSlot!=-1){void* team=Query_Behavior_WJ(self,0x16);for(std::int32_t i=0;i<collision::Interface_Member_Count(team);++i){void* item=collision::Interface_Member_At(team,i);if(item&&!Can_Perform_Object_Action_VN(item,11,1,1)){blocked=true;break;}}}
        if(!blocked&&s->MovementSlot!=-1){void* movement=Query_Behavior_WJ(self,1);if(movement){using F=bool(*)(void*);if((*static_cast<F**>(movement))[0x2b0/8](movement))blocked=true;}} // signature from 1403a3417, rcx only.
    }
    if(blocked&&enabled)return false;
    bool allowed=false;
    if(!engine::ability::Flag2a(globals,11)&&s->TeamSlot!=-1){void* team=Query_Behavior_WJ(self,0x16);for(std::int32_t i=0;i<collision::Interface_Member_Count(team);++i){void* item=collision::Interface_Member_At(team,i);if(item&&Has_Unit_Ability_VO(item,11)){allowed=true;break;}}}
    else allowed=s->Ability!=nullptr;
    if(!allowed)return false;s->Enabled=enabled;
    if(s->AbilitySlot!=-1){void* ability=Query_Behavior_WJ(self,0x46);if(ability){if(enabled)reimpl::original<void(*)(void*,std::int32_t)>(0x14042fde0)(ability,11);else Refresh_Recharge_Preserving_Fraction_VX(ability,11);}}
    return true;
}
REIMPL_REPLACE(0x1403a3260,leaf::Set_Object_Ability_11_WJ);
void Configure_Radar_Map_WJ(void* self,std::int32_t mode,std::int32_t index,void* reference) {
    auto* s=static_cast<Radar_Controller_WJ*>(self);s->Mode=mode;
    if(s->Reference!=reference){if(s->Reference)Release_WJ(s->Reference);s->Reference=reference;if(reference)AddRef_WJ(reference);}
    if(!s->Map)return;s->Map->Reference=reference;Ensure_Minimap_Textures_VU(s->Map,s->Map->Width,s->Map->Height,1);s->State=0;
    const float* color=s->ColorA;Radar_Entry_WJ* selected=nullptr;
    if(mode==1){Update_Radar_Bounds_QK(self,s->BoundsC,s->BoundsD);RadarMapClass_Set_Texture_OZ(s->Map,s->TextureB);color=s->ColorB;}
    else if(mode==2){Update_Radar_Bounds_QK(self,s->BoundsA,s->BoundsB);RadarMapClass_Set_Texture_OZ(s->Map,s->TextureA);}
    else RadarMapClass_Set_Texture_OZ(s->Map,nullptr);
    std::uint8_t red,green,blue,alpha;
    engine::graphics::Float_Color_To_Bytes(color,&red,&green,&blue,&alpha);
    s->Map->Color=((((static_cast<std::uint32_t>(alpha)<<8)|red)<<8|green)<<8)|blue;
    if(mode==1||mode==2){s->Index=index;if(index!=-1)selected=s->Entries+index;}else s->Index=-1;
    s->Selected=selected;
    if(s->Mode==1)Refresh_Minimap_Colors_WI(self);else Clear_Minimap_Pixels_WA(s->Map);
    Update_Minimap_Terrain_VU(s->Map);Update_Minimap_Overlay_VU(s->Map);
}
REIMPL_REPLACE(0x140358b00,leaf::Configure_Radar_Map_WJ);
}

#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pl/leaf_api_pl.hpp"
#include "game/leaf/leaf_ru/leaf_api_ru.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include <cmath>
namespace {
struct Movement_Type_WJ { std::uint8_t Pad[0x6a]; std::uint8_t Corner; std::uint8_t Pad6b[0x319]; float Acceleration; };
static_assert(offsetof(Movement_Type_WJ,Corner)==0x6a);
static_assert(offsetof(Movement_Type_WJ,Acceleration)==0x384);
struct Movement_Pack_WJ { std::uint8_t Pad[0x14]; float Velocity[3]; std::uint8_t Pad20[8]; float Target[3]; };
static_assert(offsetof(Movement_Pack_WJ,Velocity)==0x14);
static_assert(offsetof(Movement_Pack_WJ,Target)==0x28);
struct Moving_Object_WJ { std::uint8_t Pad[0x78]; float Position[3],Rotation[3]; std::uint8_t Pad90[0x18]; Movement_Pack_WJ* Pack; std::uint8_t PadB0[0x58]; Movement_Pack_WJ* TargetPack; void* FirstNode; std::uint8_t Pad118[0x180]; Movement_Type_WJ* Type; std::uint8_t Pad2a0[0x10]; Moving_Object_WJ* Parent; std::uint8_t Pad2b8[0x90]; std::int8_t TeamSlot; };
static_assert(offsetof(Moving_Object_WJ,Position)==0x78);
static_assert(offsetof(Moving_Object_WJ,Rotation)==0x84);
static_assert(offsetof(Moving_Object_WJ,Pack)==0xa8);
static_assert(offsetof(Moving_Object_WJ,TargetPack)==0x108);
static_assert(offsetof(Moving_Object_WJ,FirstNode)==0x110);
static_assert(offsetof(Moving_Object_WJ,Type)==0x298);
static_assert(offsetof(Moving_Object_WJ,Parent)==0x2b0);
static_assert(offsetof(Moving_Object_WJ,TeamSlot)==0x348);
struct Movement_Behavior_WJ { std::uint8_t Pad[0x28]; Moving_Object_WJ* Object; };
static_assert(offsetof(Movement_Behavior_WJ,Object)==0x28);
struct Bounds_WJ { std::uint8_t Pad[0xc]; float X,Y; };
static_assert(offsetof(Bounds_WJ,X)==0xc);
static_assert(offsetof(Bounds_WJ,Y)==0x10);
float Square_Root_WJ(float value){return foundation::Square_Root(value);}
void* Find_Player_WJ(void* object){return ::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),static_cast<Owned_Object_WJ*>(object)->Owner);}
}
namespace leaf {
void Pick_Low_Threat_Target_WJ(void* self,void* target,std::int32_t attachment) {
    auto* s=static_cast<Movement_Behavior_WJ*>(self);auto* object=s->Object;auto* targetPack=object->TargetPack;
    float point[3];if(attachment==-1)std::memcpy(point,static_cast<Moving_Object_WJ*>(target)->Position,12);else{float output[4];auto* p=static_cast<float*>(Get_Attachment_Position_BU(target,output,attachment));std::memcpy(point,p,12);object=s->Object;}
    if(object->TeamSlot!=-1)object=reimpl::original<Moving_Object_WJ*(*)(void*)>(0x140405870)(Query_Behavior_WJ(object,0x16));
    const float scale=Get_Object_Scale_WI(GameObject_Get_Effective_Type_OV(object),object);
    auto* bounds=static_cast<Bounds_WJ*>(GameObject_Get_Bounds_PA(target));float size=Square_Root_WJ(bounds->Y*bounds->Y+bounds->X*bounds->X);if(!(scale/2.0f>size))size=scale/2.0f;
    float x=point[0],y=point[1],width=size,height=size;float rect[4]={x,y,size,size};
    if(!*engine::modes::Tactical_Perception_Grid_Field<void*>())return;
    auto threat=[&](){void* player=Find_Player_WJ(s->Object);return Sum_Rectangle_Threats_RU(*engine::modes::Tactical_Perception_Grid_Field<void*>(),rect,~std::uint64_t{0},player,0,0.0f,nullptr,nullptr);};
    double best=static_cast<double>(threat());rect[0]=rect[0]-rect[2];
    auto consider=[&](){const double score=static_cast<double>(threat());if(best>score){best=score;x=rect[0];y=rect[1];width=rect[2];height=rect[3];}};
    consider();rect[1]=rect[1]-rect[3];consider();rect[0]=rect[0]+rect[2];consider();
    if(s->Object->Type->Corner){const float dy=targetPack->Target[1]-y,dx=targetPack->Target[0]-x,dz=targetPack->Target[2]-0.0f;if((scale*scale)/4.0f>(dy*dy+dx*dx)+dz*dz){y=y+height;x=x+width;}targetPack->Target[0]=x;targetPack->Target[1]=y;targetPack->Target[2]=0.0f;}
    else{targetPack->Target[2]=0;targetPack->Target[1]=height/2.0f+y;targetPack->Target[0]=width/2.0f+x;}
    Adjust_Target_Position_TM(self,point);
}
REIMPL_REPLACE(0x1404f5390,leaf::Pick_Low_Threat_Target_WJ);
void Advance_Team_Movement_WJ(void* self,float speed,float altitude) {
    auto* s=static_cast<Movement_Behavior_WJ*>(self);auto* leader=s->Object;auto* parent=leader->Parent;void* team=nullptr;
    auto fallback=[&](){auto* object=s->Object;float position[3]={object->Position[0]+object->Pack->Velocity[0],object->Position[1]+object->Pack->Velocity[1],object->Position[2]+object->Pack->Velocity[2]};Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(object),position,0);};
    if(parent){team=Query_Behavior_WJ(parent,0x16);if(!team||!parent->FirstNode){fallback();return;}leader=static_cast<Moving_Object_WJ*>(Get_First_Node_Link(parent->FirstNode));}
    if(!leader){fallback();return;}
    const float adjusted=Team_Adjust_Speed_PL(self,speed,speed*0.5f,speed*1.5f);
    float angular=Scaled_Field_38C_By_Mode(s->Object->Type);float linear=s->Object->Type->Acceleration;float yaw=::leaf::Scaled_Field_3A0_By_Mode(s->Object->Type);
    const float originalSpeed=collision::Collision_Type_Speed(s->Object->Type,s->Object);
    if(adjusted>originalSpeed){const float ratio=adjusted/originalSpeed;angular=angular*ratio;linear=linear*ratio;yaw=yaw*ratio;}
    const float angularValue=angular,linearValue=linear,yawValue=yaw;
    float direction[4]={leader->Pack->Velocity[0],leader->Pack->Velocity[1],leader->Pack->Velocity[2]};float pair[2];
    if(direction[0]==0.0f&&direction[1]==0.0f&&direction[2]==0.0f){auto* p=Degrees_To_Cos_Sin_LB_Entry(leader->Rotation,pair);direction[0]=p[0];direction[1]=p[1];direction[2]=0;}
    float dx=0,dy=0,dz=0;
    if(team){auto* first=static_cast<float*>(::leaf::Find_Entry12_For_Key(team,leader));dx=first[0];dy=first[1];dz=first[2];auto* second=static_cast<float*>(::leaf::Find_Entry12_For_Key(team,s->Object));dx=second[0]-dx;dy=second[1]-dy;dz=second[2]-dz;}
    if(engine::modes::Hold_Current_Altitude_Flag())altitude=s->Object->Position[2];
    auto* pack=s->Object->Pack;const float magnitude=Square_Root_WJ((pack->Velocity[0]*pack->Velocity[0]+pack->Velocity[1]*pack->Velocity[1])+pack->Velocity[2]*pack->Velocity[2]);
    float distance=_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(adjusted),_mm_set_ss(magnitude)));if(!parent)parent=s->Object;
    float output[4];if(!Get_Steering_Point_LA(self,parent,leader->Position,direction,s->Object==leader,distance,output)){fallback();return;}
    if(yawValue>0){const float angle=std::fabs(::Wrap_Degrees_180(s->Object->Rotation[1]));distance=(angle/yawValue)*distance;if(distance>0){auto* object=s->Object;const float deltaY=output[1]-object->Position[1],deltaX=output[0]-object->Position[0],deltaZ=altitude-object->Position[2];const float length=Square_Root_WJ(deltaY*deltaY+deltaX*deltaX);if(distance>length)altitude=(length*deltaZ)/distance+s->Object->Position[2];}}
    output[2]=dz+altitude;output[0]=output[0]+dx;output[1]=output[1]+dy;
    if(!Avoid_Collision_WD(self,output,angularValue,linearValue,yawValue))Advance_Movement_Toward_Point_UB(self,output,adjusted,&angular,&linear,&yaw);
}
REIMPL_REPLACE(0x1405c9e90,leaf::Advance_Team_Movement_WJ);
}

#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
namespace {
struct Goal_Bindings_WJ { std::uint8_t Pad[0x10]; foundation::IdentityNode* Head; std::uint64_t Count; std::uint8_t Pad20[0x28]; double Value; std::int32_t Started; };
static_assert(offsetof(Goal_Bindings_WJ,Head)==0x10);
static_assert(offsetof(Goal_Bindings_WJ,Count)==0x18);
static_assert(offsetof(Goal_Bindings_WJ,Value)==0x48);
static_assert(offsetof(Goal_Bindings_WJ,Started)==0x50);
void Print_Diagnostic_String_WJ(game_stl::String* text){void* manager=engine::ai::Get_Diagnostics_Manager();leaf::Append_Console_Line_UT(manager,text);}
void Print_Heap_Diagnostic_WJ(const char* text){game_stl::String value;value.Pointer=static_cast<char*>(game_stl::Game_New(32));value.Size=20;value.Capacity=31;std::memcpy(value.Pointer,text,21);Print_Diagnostic_String_WJ(&value);game_stl::Tidy(&value);}
void Print_Prefixed_Diagnostic_WJ(const char* prefix,std::uint64_t prefixSize){
    game_stl::String value;value.Size=prefixSize;value.Capacity=15;std::memcpy(value.Buffer,prefix,prefixSize+1);
    const char* buffer=reimpl::at<char>(0x140b3a950);const auto length=std::strlen(buffer);
    game_stl::String* result=&value;
    if(length<16-prefixSize){value.Size=prefixSize+length;std::memmove(value.Buffer+prefixSize,buffer,length);value.Buffer[value.Size]=0;}
    else result=static_cast<game_stl::String*>(leaf::Grow_String_Append_SW(&value,length,0,buffer,length));
    game_stl::String moved=*result;result->Size=0;result->Capacity=15;result->Buffer[0]=0;Print_Diagnostic_String_WJ(&moved);game_stl::Tidy(&moved);game_stl::Tidy(&value);
}
}
namespace leaf {
void Print_Goal_Bindings_WJ(void* self,void* input){
    auto* s=static_cast<Goal_Bindings_WJ*>(input);Print_Heap_Diagnostic_WJ(reimpl::at<char>(0x1408b4100));Print_Heap_Diagnostic_WJ(reimpl::at<char>(0x1408b4118));
    if(!s->Count){game_stl::String text;text.Size=13;text.Capacity=15;std::memcpy(text.Buffer,"No parameters",14);Print_Diagnostic_String_WJ(&text);game_stl::Tidy(&text);}
    else for(auto* node=s->Head->next;node!=s->Head;node=node->next)if(node->value)Print_Goal_Debug_Value_WF(self,static_cast<std::uint32_t>(node->key),reinterpret_cast<void*>(node->value));
    const auto age=static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>())-static_cast<std::uint32_t>(s->Started));
    const float seconds=static_cast<float>(age)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    Format_Narrow_Unbounded_Flagged_IY(reimpl::at<char>(0x140b3a950),"%f",static_cast<double>(seconds));Print_Prefixed_Diagnostic_WJ("Age: ",5);
    Format_Narrow_Unbounded_Flagged_IY(reimpl::at<char>(0x140b3a950),"%f",s->Value);Print_Prefixed_Diagnostic_WJ("Value: ",7);
    Print_Heap_Diagnostic_WJ(reimpl::at<char>(0x1408b4100));
}
REIMPL_REPLACE(0x1406d4e50,leaf::Print_Goal_Bindings_WJ);
}

#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
namespace {
static_assert(offsetof(Lua_Value_WJ,References)==8);
struct Desire_Player_WJ { std::uint8_t Pad[0x360]; void* Manager; };
static_assert(offsetof(Desire_Player_WJ,Manager)==0x360);
struct Desire_AI_WJ { std::uint8_t Pad[0x40]; void* Targets; };
static_assert(offsetof(Desire_AI_WJ,Targets)==0x40);
struct Desire_Location_WJ { std::uint8_t Pad[0x38]; void* Location; };
static_assert(offsetof(Desire_Location_WJ,Location)==0x38);
struct Desire_Type_WJ { std::uint8_t Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(Desire_Type_WJ,Name)==0xf8);
struct Desire_Object_WJ { std::uint8_t Pad[0x298]; Desire_Type_WJ* Type; };
static_assert(offsetof(Desire_Object_WJ,Type)==0x298);
struct Desire_Status_WJ { std::uint8_t Pad[0x30]; std::int32_t Expiration; std::uint8_t Pad34[4]; void* Targets; void* Goal; void* Location; float Bonus; };
static_assert(offsetof(Desire_Status_WJ,Expiration)==0x30);
static_assert(offsetof(Desire_Status_WJ,Targets)==0x38);
static_assert(offsetof(Desire_Status_WJ,Goal)==0x40);
static_assert(offsetof(Desire_Status_WJ,Location)==0x48);
static_assert(offsetof(Desire_Status_WJ,Bonus)==0x50);
void* Retain_Typed_Desire_WJ(void* value,std::uintptr_t type){if(!value)return nullptr;AddRef_WJ(value);void* result=nullptr;if(Is_Type_WJ(value,type)){AddRef_WJ(value);result=value;}Release_WJ(value);return result;}
}
namespace leaf {
void* Give_Desire_Bonus_WJ(void* self,void* script,void* arguments){
    auto* args=static_cast<Lua_Arguments_WJ*>(arguments);const auto count=args->Values.Last-args->Values.First;
    if(count!=5){Script_Error_VR(script,"Give_Desire_Bonus : invalid number of parameters.  Expected 4, got %d.",count);return nullptr;}
    // LuaVar slots 0,1,4: signature from call sites 140699b16/b50/b1e;
    // only rcx is defined. The temporary smart casts retain twice on success.
    void* player=Retain_Typed_Desire_WJ(args->Values.First[0],0x140a44260);
    if(!player){Script_Error_VR(script,"Give_Desire_Bonus : invalid type for parameter 1.  Expected player.");return nullptr;}
    void* location=nullptr;void* object=nullptr;void* result=nullptr;
    auto execute=[&](){
        void* name=args->Values.First[1];if(!Is_Type_WJ(name,0x140a157d0)){Script_Error_VR(script,"Give_Desire_Bonus : invalid type for parameter 2.  Expected string.");return;}
        location=Retain_Typed_Desire_WJ(args->Values.First[2],0x140a44280);
        if(!location){object=Retain_Typed_Desire_WJ(args->Values.First[2],0x140a43b18);if(!object){Script_Error_VR(script,"Give_Desire_Bonus : invalid type for parameter 2.  Expected AI target location or game object.");return;}}
        auto* bonus=static_cast<Lua_Value_WJ*>(args->Values.First[3]);if(!Is_Type_WJ(bonus,0x140a157c0)){Script_Error_VR(script,"Give_Desire_Bonus : invalid type for parameter 3.  Expected number.");return;}
        auto* duration=static_cast<Lua_Value_WJ*>(args->Values.First[4]);if(!Is_Type_WJ(duration,0x140a157c0)){Script_Error_VR(script,"Give_Desire_Bonus : invalid type for parameter 4.  Expected number.");return;}
        auto* text=&static_cast<Lua_String_WJ*>(name)->Text;void* goal=Find_Uppercase_Name_UU(static_cast<void*>(engine::ai::Goal_Registry_Slot()),text);
        if(!goal){Script_Error_VR(script,"Give_Desire_Bonus : unrecognised goal type %s.",text->c_str());return;}
        auto* playerObject=reinterpret_cast<Desire_Player_WJ*>(tiny::Get_Qword_Field<0x28>(player));void* manager=playerObject->Manager;
        void* modes=*engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 140699d8e: rcx only, eax consumed (slot 28).
        using Mode=std::uint32_t(*)(void*);const auto mode=(*static_cast<Mode**>(modes))[28](modes);
        auto* ai=static_cast<Desire_AI_WJ*>(Find_Current_Global_Child_ST(manager,static_cast<std::int32_t>(mode)));void* targets=ai->Targets;void* target;
        if(location)target=static_cast<Desire_Location_WJ*>(location)->Location;
        else{
            void* gameObject=::engine::lua::Wrapped_Object_Value<void*>(object);
            // Signature from call site 140699e21: rcx target system, rdx object,
            // full rax consumed, slot 8.
            using Find=void*(*)(void*,void*);target=(*static_cast<Find**>(targets))[8](targets,gameObject);
            if(!target){auto* value=::engine::lua::Wrapped_Object_Value<Desire_Object_WJ*>(object);Script_Error_VR(script,"Give_Desire_Bonus : No AI target location corresponds to game object of type %s.",value->Type->Name.c_str());return;}
        }
        auto* status=static_cast<Desire_Status_WJ*>(Create_Give_Desire_Status_QF(0x811));
        const float ticks=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*static_cast<float>(duration->Number);
        status->Expiration=static_cast<std::int32_t>(static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(ticks)))+static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>()));
        status->Bonus=static_cast<float>(bonus->Number);status->Targets=targets;status->Goal=goal;status->Location=target;
        result=reimpl::original<void*(*)(void*,void*)>(0x140256d40)(self,status);
    };
    execute();if(object)Release_WJ(object);if(location)Release_WJ(location);Release_WJ(player);return result;
}
REIMPL_REPLACE(0x140699ab0,leaf::Give_Desire_Bonus_WJ);
}

#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
namespace {
struct Internet_Player_WJ { std::uint8_t Data[0x1d8]; };
static_assert(sizeof(Internet_Player_WJ)==0x1d8);
struct Internet_Player_Vector_WJ { void* Vtable; Internet_Player_WJ* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Internet_Player_Vector_WJ,Data)==8);
static_assert(offsetof(Internet_Player_Vector_WJ,Count)==0x10);
static_assert(offsetof(Internet_Player_Vector_WJ,Capacity)==0x14);
struct Internet_Lobby_WJ { std::uint8_t Pad[0xe0]; Internet_Player_Vector_WJ Extra; std::uint8_t PadF8[0x18]; Internet_Player_Vector_WJ Players; };
static_assert(offsetof(Internet_Lobby_WJ,Extra)==0xe0);
static_assert(offsetof(Internet_Lobby_WJ,Players)==0x110);
std::int32_t Player_Capacity_WJ(std::uint32_t value){return static_cast<std::int32_t>(value<<1)>>1;}
void Clear_Players_WJ(Internet_Player_Vector_WJ* value){
    if(!value->Data)return;
    if(value->Capacity&0x80000000){using Heap=void*(*)();using Free=std::int32_t(*)(void*,std::uint32_t,void*);void* heap=(*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))(heap,0,value->Data);}
    else leaf::Delete_Internet_Player_PC(value->Data,3);
    value->Capacity&=0x80000000;value->Data=nullptr;value->Count=0;
}
}
namespace leaf {
void* Collect_Internet_Players_WJ(void* self,void* name){
    auto* s=static_cast<Internet_Lobby_WJ*>(self);auto* target=&s->Players;Clear_Players_WJ(target);
    game_stl::WString copy;void* key=Copy_Construct_WString(&copy,name);auto* source=static_cast<Internet_Player_Vector_WJ*>(Get_Players_In_Game_VT(self,key));
    // Get_Players_In_Game consumes the copied name.
    if(target!=source){Clear_Players_WJ(target);target->Capacity=(target->Capacity&0x80000000)|(source->Capacity&0x7fffffff);target->Capacity=(target->Capacity&0x7fffffff)|(source->Capacity&0x80000000);
        const auto capacity=Player_Capacity_WJ(target->Capacity);
        if(capacity){Resize_Internet_Players_UP(target,static_cast<std::uint32_t>(capacity),0,1);std::int32_t count=source->Count;for(std::int32_t i=0;i<count;++i){Assign_Configuration_TR(target->Data+i,source->Data+i);count=source->Count;}target->Count=count;}
    }
    for(std::int32_t i=0;i<s->Extra.Count;++i){auto* entry=s->Extra.Data+i;auto count=target->Count;auto capacity=Player_Capacity_WJ(target->Capacity);
        if(count>=capacity){const auto increment=capacity/10<10?10:capacity/10;const auto next=static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(increment);Resize_Internet_Players_UP(target,next,0,1);count=target->Count;}
        target->Count=static_cast<std::int32_t>(static_cast<std::uint32_t>(count)+1);Assign_Configuration_TR(target->Data+count,entry);
    }
    Tidy_WString_Member_Entry(name);return target;
}
REIMPL_REPLACE(0x140335060,leaf::Collect_Internet_Players_WJ);
}

#include "game/ability/perceptual_evaluator.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
namespace {
struct Story_Node_WJ { Story_Node_WJ* Next;Story_Node_WJ* Previous;std::uint32_t Key;std::uint8_t Pad14[4];void* Event; };
static_assert(offsetof(Story_Node_WJ,Next)==0);
static_assert(offsetof(Story_Node_WJ,Previous)==8);
static_assert(offsetof(Story_Node_WJ,Key)==0x10);
static_assert(offsetof(Story_Node_WJ,Event)==0x18);
struct Story_Map_WJ { std::uint8_t Flag;std::uint8_t Pad[3];float Load;Story_Node_WJ* Head;std::uint64_t Count;game_stl::Vector<Story_Node_WJ*> Buckets;std::uint64_t Mask,MaxIndex; };
static_assert(offsetof(Story_Map_WJ,Flag)==0);
static_assert(offsetof(Story_Map_WJ,Load)==4);
static_assert(offsetof(Story_Map_WJ,Head)==8);
static_assert(offsetof(Story_Map_WJ,Count)==0x10);
static_assert(offsetof(Story_Map_WJ,Buckets)==0x18);
static_assert(offsetof(Story_Map_WJ,Mask)==0x30);
static_assert(offsetof(Story_Map_WJ,MaxIndex)==0x38);
struct Story_Vector_WJ {void* Vtable;void* Data;std::uint64_t CountCapacity;};
static_assert(offsetof(Story_Vector_WJ,Data)==8);
static_assert(offsetof(Story_Vector_WJ,CountCapacity)==0x10);
// StorySubPlotClass, RTTI 140890a60; initialization at 14052d430 onward.
struct Story_Subplot_WJ {std::uint8_t Base[0x18];Story_Map_WJ Events;Story_Vector_WJ Categories[61];void* Current;Story_Vector_WJ Pending;std::uint8_t Pad630[0x10];game_stl::String Name;std::uint8_t Enabled;};
static_assert(offsetof(Story_Subplot_WJ,Events)==0x18);
static_assert(offsetof(Story_Subplot_WJ,Categories)==0x58);
static_assert(offsetof(Story_Subplot_WJ,Current)==0x610);
static_assert(offsetof(Story_Subplot_WJ,Pending)==0x618);
static_assert(offsetof(Story_Subplot_WJ,Name)==0x640);
static_assert(offsetof(Story_Subplot_WJ,Enabled)==0x660);
struct Story_Cursor_WJ {void* Current;void* Root;game_stl::String Path;void* Storage;std::uint8_t Tail[0x20];};
static_assert(sizeof(Story_Cursor_WJ)==0x58);
static_assert(offsetof(Story_Cursor_WJ,Current)==0);
static_assert(offsetof(Story_Cursor_WJ,Root)==8);
static_assert(offsetof(Story_Cursor_WJ,Path)==0x10);
static_assert(offsetof(Story_Cursor_WJ,Storage)==0x30);
struct Story_Event_WJ {std::uint8_t Pad[0x228];void* Owner;std::uint8_t Pad230[0x128];std::int32_t Index;};
static_assert(offsetof(Story_Event_WJ,Owner)==0x228);
static_assert(offsetof(Story_Event_WJ,Index)==0x358);
void Delete_Story_Cursor_WJ(engine_xml::Document* value){if(value){engine_xml::Clear(*value);value->~Document();game_stl::Game_Delete(value,0x58);}}
}
namespace leaf {
void* Construct_Story_Subplot_WJ(void* self,const char* filename,std::uint8_t load){
    if(!load)return engine::story::Construct_Unloaded_Subplot(self,filename);
    engine::story::Initialize_Subplot(self);auto* s=static_cast<Story_Subplot_WJ*>(self);
    try{
        Story_Log_Printf_NL("Creating story %s\r\n",filename);
        char path[272];std::strcpy(path,".\\Data\\XML\\");std::strcat(path,filename);
        struct Cursor{engine_xml::Document* Value;Cursor():Value(new(game_stl::Game_New(0x58))engine_xml::Document){}~Cursor(){Delete_Story_Cursor_WJ(Value);}}cursor;
        // XML loader/getter outputs retain their host CRT std::string allocator.
        std::string text(path);const auto parsed=static_cast<std::int32_t>(Parse_Xml_File_WI(cursor.Value,&text,1));
        if(parsed<0){Story_Log_Printf_NL("Error: Can't create story %s\r\n",path);throw std::runtime_error("Unable to load story subplot");} // Native freed-cursor continuation has no defined behavior.
        std::int32_t index=0;
        do{
            std::string attribute;Lookup_Text_Attribute_BP(cursor.Value,"Name",&attribute);
            char name[256];std::strcpy(name,attribute.c_str());foundation::Uppercase(name);
            const auto crc=crc32_bytes_Entry(name,static_cast<std::uint32_t>(std::strlen(name)),0);
            Story_Log_Printf_NL("___________ Event %s, CRC %u\r\n",name,crc);
            auto* map=reinterpret_cast<foundation::UInt32PointerMap*>(&s->Events);
            if(foundation::Find_UInt32_Pointer_Map(map,crc))Story_Log_Printf_NL("\n!!!!!! Event %s, CRC %u already exists!\r\n",name,crc);
            struct Config{alignas(8)std::uint8_t Bytes[0x408];Config(){Construct_Config_OL(Bytes);}~Config(){Destroy_Story_Fields_SM(Bytes);}}config;
            Parse_Command_Bar_Group_Entries_VQ(config.Bytes,cursor.Value);
            auto* event=static_cast<Story_Event_WJ*>(Create_Defined_Story_Event_UW(config.Bytes));
            struct Event_Guard{void* Value;~Event_Guard(){if(Value)(*static_cast<void*(***)(void*,std::uint32_t)>(Value))[0](Value,1);}}guard{event};
            if(event){
                event->Owner=self;event->Index=index++;
                // Reuse the owned uint32-key map,including node/rehash failure cleanup.
                foundation::UInt32PointerResult inserted{};Insert_Unsigned_Default_Qword_NG(map,&inserted,&crc);
                void* previous=reinterpret_cast<void*>(inserted.Node->Value);inserted.Node->Value=reinterpret_cast<std::uint64_t>(event);guard.Value=nullptr;
                // Keep native last-wins publication without leaking a displaced owner.
                if(previous)(*static_cast<void*(***)(void*,std::uint32_t)>(previous))[0](previous,1);
            }
        }while(!Xml_Cursor_Next_Sibling(cursor.Value));
        Delete_Story_Cursor_WJ(cursor.Value);cursor.Value=nullptr;
        Rebuild_Event_Buckets_TB(self);
        Assign_String_TA(&s->Name,filename,std::strlen(filename));return self;
    }catch(...){engine::story::Delete_Subplot(self,0);throw;}
}
REIMPL_REPLACE(0x14052d400,leaf::Construct_Story_Subplot_WJ);
}

#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
namespace {
struct Fleet_GUI_WJ {std::uint8_t Pad[0x90];void* Owner;std::uint8_t Pad98[0x10];std::uint32_t Kind;};
static_assert(offsetof(Fleet_GUI_WJ,Owner)==0x90);
static_assert(offsetof(Fleet_GUI_WJ,Kind)==0xa8);
struct Fleet_Row_WJ {void* Owner;void* Fleets[48];};
static_assert(sizeof(Fleet_Row_WJ)==0x188);
static_assert(offsetof(Fleet_Row_WJ,Owner)==0);
static_assert(offsetof(Fleet_Row_WJ,Fleets)==8);
struct Fleet_Screen_WJ {std::uint8_t Pad[0xde0];Fleet_Row_WJ* Rows;std::uint8_t PadDE8[8];Fleet_Row_WJ* Current;std::uint8_t PadDF8[0x1358];void* Owner;std::uint8_t Pad2158[8];void* Selection;};
static_assert(offsetof(Fleet_Screen_WJ,Rows)==0xde0);
static_assert(offsetof(Fleet_Screen_WJ,Current)==0xdf0);
static_assert(offsetof(Fleet_Screen_WJ,Owner)==0x2150);
static_assert(offsetof(Fleet_Screen_WJ,Selection)==0x2160);
struct Fleet_Owner_WJ {std::uint32_t Unused;std::int32_t Index;};
static_assert(offsetof(Fleet_Owner_WJ,Index)==4);
struct Fleet_Identity_WJ {std::uint8_t Pad[0x50];std::uint32_t Id;};
static_assert(offsetof(Fleet_Identity_WJ,Id)==0x50);
struct Fleet_Unit_Owner_WJ {std::uint8_t Pad[8];std::int32_t Index;};
static_assert(offsetof(Fleet_Unit_Owner_WJ,Index)==8);
struct Fleet_Unit_WJ {std::uint8_t Pad[0x1b0];Fleet_Unit_Owner_WJ* Owner;};
static_assert(offsetof(Fleet_Unit_WJ,Owner)==0x1b0);
struct Fleet_Units_WJ {void* Vtable;Fleet_Unit_WJ** Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Fleet_Units_WJ,Data)==8);
static_assert(offsetof(Fleet_Units_WJ,Count)==0x10);
static_assert(offsetof(Fleet_Units_WJ,Capacity)==0x14);
std::uintptr_t Fleet_GUI_Value_WJ(void* self,std::int32_t index){return leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(self),index);}
}
namespace leaf {
void Transfer_GUI_Fleet_WJ(void* self,void* sourceGUI,void* destinationGUI){
    auto* s=static_cast<Fleet_Screen_WJ*>(self);auto* source=static_cast<Fleet_GUI_WJ*>(sourceGUI);auto* destination=static_cast<Fleet_GUI_WJ*>(destinationGUI);
    auto findSource=[&](void*& fleet,std::int32_t& index){for(std::int32_t i=0;i<3;++i){auto* gui=static_cast<Fleet_GUI_WJ*>(engine::ui::Named_Binding(engine::ui::Contained_Widget_Bases[i]));if(gui && gui->Owner==source->Owner){index=i;fleet=s->Current->Fleets[i];return true;}}return false;};
    auto ownerIndex=[](void* fleet){return static_cast<Fleet_Owner_WJ*>(Get_Cached_Owner_Value_KR(fleet))->Index;};
    if(destination->Kind==0x77){void* fleet=nullptr;std::int32_t index=0;if(source->Kind-0x74<3){fleet=reinterpret_cast<void*>(Fleet_GUI_Value_WJ(source,0));index=static_cast<std::int32_t>(source->Kind)-0x74;}else findSource(fleet,index);
        void* dest=reinterpret_cast<void*>(Fleet_GUI_Value_WJ(destination,0));if(!dest)return;
        if(fleet){const auto current=Current_Pointer_Field_4C(::players::Primary_Field<void>());Get_Cached_Owner_Value_KR(dest);if(ownerIndex(fleet)!=current)return;}
        Post_Fleet_Move_Commands_WI(self,fleet,s->Owner,index,0,0,0);return;
    }
    if(source->Kind==0x77){Issue_Transport_Orders_SS(self,reinterpret_cast<void*>(Fleet_GUI_Value_WJ(destination,0)),s->Owner);return;}
    void* dest;void* destOwner;
    if(destination->Kind==0x1f2){const auto row=static_cast<std::int32_t>(Fleet_GUI_Value_WJ(s->Selection,0));const auto column=static_cast<std::int32_t>(Fleet_GUI_Value_WJ(s->Selection,1));dest=s->Rows[row].Fleets[column];destOwner=s->Rows[row].Owner;}
    else{dest=reinterpret_cast<void*>(Fleet_GUI_Value_WJ(destination,0));destOwner=s->Owner;}
    if(!dest)return;const auto current=Current_Pointer_Field_4C(::players::Primary_Field<void>());if(ownerIndex(dest)!=current)return;
    void* fleet=nullptr;std::int32_t index=0;bool validate=false;
    if(source->Kind-0x74<3){fleet=reinterpret_cast<void*>(Fleet_GUI_Value_WJ(source,0));index=static_cast<std::int32_t>(source->Kind)-0x74;validate=true;}
    else if(source->Kind==0x1f2)index=static_cast<std::int32_t>(Fleet_GUI_Value_WJ(source,1));else validate=findSource(fleet,index);
    if(validate){if(fleet&&ownerIndex(fleet)!=current)return;if(fleet==dest)return;}
    if(destination->Kind==0x74)dest=Link_Owner_Matching_Objects_TC(self,destOwner);
    if(fleet){
        // Only direct members participate. Inspect the live list before clearing
        // any GUI indices, just as Append_Contained_Objects_CF(..., 0) does.
        const auto* units=static_cast<const Fleet_Units_WJ*>(::statics::Field_Subobject_Or_Null<0xc0,0x8>(fleet));
        const auto player=*engine::config::Game_Constants_Field<std::int32_t,0x120b0>();
        if(units && units->Data) for(std::int32_t i=0;i<units->Count;++i){
            auto* member=units->Data[i];
            if(!member)continue;
            auto* owner=member->Owner;
            if((owner?owner->Index:-1)==player){
                Clear_Contained_GUI_Indices_SX(self,dest);
                break;
            }
        }
    }
    void* event=game_stl::Game_New(0x68);if(event)event=Construct_FleetManagementEvent_Entry(event);
    Set_Object_Reference_Ids(event,static_cast<Fleet_Identity_WJ*>(destOwner)->Id,fleet?static_cast<Fleet_Identity_WJ*>(fleet)->Id:0x3fffff,static_cast<Fleet_Identity_WJ*>(dest)->Id,3,fleet?0:static_cast<std::uint32_t>(index),0x3fffff,0x3fffff);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    if(fleet)Post_Generic_Story_Trigger_UR(&static_cast<Story_Manager_WJ*>(*engine::modes::Manager_Field<void*,0x38>())->Trigger,"merge_fleets");
}
REIMPL_REPLACE(0x1403d02e0,leaf::Transfer_GUI_Fleet_WJ);
}

#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
namespace {
struct Path_Position_WJ {std::uint8_t Pad[0x30];float Point[3];};
static_assert(offsetof(Path_Position_WJ,Point)==0x30);
struct Search_Path_WJ {Path_Position_WJ* Value;Search_Path_WJ* Previous;std::uint32_t Index;std::uint8_t Pad14[4];};
static_assert(sizeof(Search_Path_WJ)==0x18);
static_assert(offsetof(Search_Path_WJ,Value)==0);
static_assert(offsetof(Search_Path_WJ,Previous)==8);
static_assert(offsetof(Search_Path_WJ,Index)==0x10);
struct Search_Open_WJ {Search_Path_WJ* Path;float Cost,Estimate;std::uint32_t Length;std::uint8_t Pad14[4];};
static_assert(sizeof(Search_Open_WJ)==0x18);
static_assert(offsetof(Search_Open_WJ,Path)==0);
static_assert(offsetof(Search_Open_WJ,Cost)==8);
static_assert(offsetof(Search_Open_WJ,Estimate)==0xc);
static_assert(offsetof(Search_Open_WJ,Length)==0x10);
struct Search_Edge_WJ {std::uint32_t Index;std::uint8_t Pad[12];};
static_assert(sizeof(Search_Edge_WJ)==16);
static_assert(offsetof(Search_Edge_WJ,Index)==0);
struct Search_Node_WJ {Path_Position_WJ* Value;game_stl::Vector<Search_Edge_WJ> Edges;};
static_assert(offsetof(Search_Node_WJ,Value)==0);
static_assert(offsetof(Search_Node_WJ,Edges)==8);
struct Search_Context_WJ {std::uint8_t Data[0x58];};
struct Pathfinder_WJ {foundation::IdentityMap Identities;game_stl::Vector<Search_Node_WJ*> Nodes;game_stl::Vector<Search_Open_WJ> Records;std::uint32_t RecordUsed;std::uint8_t Pad74[4];game_stl::Vector<Search_Open_WJ*> Heap;std::uint32_t HeapUsed;std::uint8_t Pad94[4];game_stl::Vector<Search_Path_WJ> Paths;std::uint32_t PathUsed;std::uint8_t PadB4[4];game_stl::Vector<float> Costs;game_stl::Vector<std::uint32_t> Closed;std::uint8_t PadE8[8];game_stl::Vector<std::uint32_t> Visited;Search_Context_WJ Context;std::uint32_t Generation;std::uint8_t Initialized;};
static_assert(offsetof(Pathfinder_WJ,Identities)==0);
static_assert(offsetof(Pathfinder_WJ,Nodes)==0x40);
static_assert(offsetof(Pathfinder_WJ,Records)==0x58);
static_assert(offsetof(Pathfinder_WJ,RecordUsed)==0x70);
static_assert(offsetof(Pathfinder_WJ,Heap)==0x78);
static_assert(offsetof(Pathfinder_WJ,HeapUsed)==0x90);
static_assert(offsetof(Pathfinder_WJ,Paths)==0x98);
static_assert(offsetof(Pathfinder_WJ,PathUsed)==0xb0);
static_assert(offsetof(Pathfinder_WJ,Costs)==0xb8);
static_assert(offsetof(Pathfinder_WJ,Closed)==0xd0);
static_assert(offsetof(Pathfinder_WJ,Visited)==0xf0);
static_assert(offsetof(Pathfinder_WJ,Context)==0x108);
static_assert(offsetof(Pathfinder_WJ,Generation)==0x160);
static_assert(offsetof(Pathfinder_WJ,Initialized)==0x164);
struct Search_Endpoints_WJ {void* Binding;Path_Position_WJ* Start;Path_Position_WJ* Goal;};
static_assert(offsetof(Search_Endpoints_WJ,Start)==8);
static_assert(offsetof(Search_Endpoints_WJ,Goal)==0x10);
struct Search_Result_WJ {game_stl::Vector<void*> Path;float Cost;};
static_assert(offsetof(Search_Result_WJ,Path)==0);
static_assert(offsetof(Search_Result_WJ,Cost)==0x18);
// The context copy puts its start/goal at +8/+10 relative to +108.
void Append_Search_Result_WJ(Search_Result_WJ* out,void* value){if(out->Path.Last==out->Path.End)leaf::Insert_Qword_SV(&out->Path,out->Path.Last,&value);else *out->Path.Last++=value;}
}
namespace leaf {
bool Find_Graph_Path_WJ(void* self,void* input,void* output){
    auto* s=static_cast<Pathfinder_WJ*>(self);auto* endpoints=static_cast<Search_Endpoints_WJ*>(input);auto* out=static_cast<Search_Result_WJ*>(output);
    Copy_Composite_Vectors_SZ(&s->Context,input);if(!endpoints->Binding||!endpoints->Start||!endpoints->Goal)return false;
    if(!s->Initialized)Initialize_Graph_Adjacency_WH(self);if(++s->Generation==0){Reset_Parallel_Tracking_UA(self);s->Generation=1;}
    s->RecordUsed=0;s->HeapUsed=0;out->Path.Last=out->Path.First;s->PathUsed=0;
    auto* stored=reinterpret_cast<Search_Endpoints_WJ*>(&s->Context);
    if(stored->Start==stored->Goal){Append_Search_Result_WJ(out,stored->Start);return true;}
    auto* path=static_cast<Search_Path_WJ*>(engine::modes::Next_Galactic_Path_Record(self));auto* first=s->Records.First+s->RecordUsed++;path->Value=stored->Start;path->Previous=nullptr;
    foundation::IdentityNode* identity;foundation::find_identity(&s->Identities,&identity,reinterpret_cast<const std::uint64_t*>(&stored->Start));if(identity==s->Identities.sentinel)return false;
    path->Index=static_cast<std::uint32_t>(identity->value);s->Visited.First[path->Index]=s->Generation;first->Path=path;first->Cost=0;first->Estimate=0;first->Length=1;
    engine::pathfinding::Push_Search_Queue_Node(&s->Records,first);
    while(s->HeapUsed){
        auto* open=s->Heap.First[1];s->Heap.First[1]=s->Heap.First[s->HeapUsed];--s->HeapUsed;
        std::uint32_t parent=1;for(;;){const auto left=parent*2,right=parent*2+1;auto best=parent;if(left<=s->HeapUsed&&s->Heap.First[best]->Estimate>s->Heap.First[left]->Estimate)best=left;if(right<=s->HeapUsed&&s->Heap.First[best]->Estimate>s->Heap.First[right]->Estimate)best=right;if(best==parent)break;auto* value=s->Heap.First[parent];s->Heap.First[parent]=s->Heap.First[best];s->Heap.First[best]=value;parent=best;}
        if(!open||!open->Path)return false;auto* current=open->Path;
        if(current->Value==stored->Goal){game_stl::Vector<void*> reverse={nullptr,nullptr,nullptr};if(open->Length)Grow_Qwords_Zero_TA(&reverse,open->Length);std::uint32_t index=0;for(auto* p=open->Path;p;p=p->Previous)reverse.First[index++]=p->Value;out->Path.Last=out->Path.First;
            for(std::int64_t i=static_cast<std::int32_t>(open->Length-1);i>=0;--i)Append_Search_Result_WJ(out,reverse.First[i]);std::memcpy(&out->Cost,&open->Cost,4);game_stl::Free_Storage(&reverse);return true;}
        s->Closed.First[current->Index>>5]|=1U<<(current->Index&31);if(current->Index>=static_cast<std::uint64_t>(s->Nodes.Last-s->Nodes.First))return false;
        auto* node=s->Nodes.First[current->Index];if(!node)return false;const auto neighbors=static_cast<std::uint32_t>(node->Edges.Last-node->Edges.First);
        for(std::uint64_t i=0;i<neighbors;++i){const auto index=i<static_cast<std::uint64_t>(node->Edges.Last-node->Edges.First)?node->Edges.First[i].Index:0xffffffffU;const auto generation=s->Generation;const auto visited=s->Visited.First[index];
            if(visited==generation&&(s->Closed.First[index>>5]&(1U<<(index&31))))continue;
            auto* neighbor=index<static_cast<std::uint64_t>(s->Nodes.Last-s->Nodes.First)?s->Nodes.First[index]:nullptr;float cost=0;
            if(!Compute_Path_Edge_Cost_TS(self,reinterpret_cast<void* const*>(node),reinterpret_cast<void* const*>(neighbor),reinterpret_cast<std::uintptr_t>(open),&cost))continue;
            const float candidate=cost+open->Cost;
            // COMISS/JAE rejects >= and accepts unordered (NaN).
            if(visited==generation&&candidate>=s->Costs.First[index])continue;
            Search_Path_WJ* next=nullptr;if(s->PathUsed<static_cast<std::uint64_t>(s->Paths.Last-s->Paths.First))next=s->Paths.First+s->PathUsed++;
            auto* record=s->Records.First+s->RecordUsed++;next->Value=neighbor->Value;next->Previous=current;next->Index=index;record->Path=next;record->Cost=cost+open->Cost;
            const auto* a=neighbor->Value->Point;const auto* b=stored->Goal->Point;const float x=a[0]-b[0],y=a[1]-b[1],z=a[2]-b[2];record->Estimate=Square_Root_WJ((x*x+y*y)+z*z)+record->Cost;record->Length=open->Length+1;
            if(s->HeapUsed<static_cast<std::uint64_t>(s->Heap.Last-s->Heap.First)-1){auto position=++s->HeapUsed;while(position>1){auto* previous=s->Heap.First[position>>1];if(!(previous->Estimate>record->Estimate))break;s->Heap.First[position]=previous;position>>=1;}s->Heap.First[position]=record;}
            s->Visited.First[index]=s->Generation;s->Costs.First[index]=candidate;s->Closed.First[index>>5]&=~(1U<<(index&31));
        }
    }
    return false;
}
REIMPL_REPLACE(0x1405a6d00,leaf::Find_Graph_Path_WJ);
}

#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include <new>
namespace {
struct Faction_Color_WJ {float Values[4];};
static_assert(sizeof(Faction_Color_WJ)==16);
static_assert(offsetof(Faction_Color_WJ,Values)==0);
struct Faction_Sound_WJ {void* Event;char* Name;};
static_assert(sizeof(Faction_Sound_WJ)==16);
struct Faction_Named_Audio_WJ {game_stl::String Name;void* Event;};
static_assert(sizeof(Faction_Named_Audio_WJ)==40);
struct Faction_Name_Reference_WJ {Story_Vector_WJ Values;std::uint8_t Registered;std::uint8_t Pad[7];};
static_assert(sizeof(Faction_Name_Reference_WJ)==32);
struct Faction_Named_Record_WJ {void* Key;game_stl::String Name;};
static_assert(offsetof(Faction_Named_Record_WJ,Name)==8);
struct Faction_Interpolator_WJ {void* Vtable;std::uint8_t Enabled;std::uint8_t Pad[7];std::uint64_t Values[3];};
static_assert(sizeof(Faction_Interpolator_WJ)==40);
static_assert(offsetof(Faction_Interpolator_WJ,Enabled)==8);
static_assert(offsetof(Faction_Interpolator_WJ,Values)==0x10);
// FactionClass configuration, original name established by 14033e9a0 parser.
// Audio/vector member RTTI checked at 140802d68,14085ecf0..14085ed20.
struct Faction_WJ {
    game_stl::String Name;
    std::uint8_t Padding20[0x8];
    game_stl::String NameKey;
    game_stl::String PluralKey;
    game_stl::WString DisplayName;
    game_stl::WString DisplayPlural;
    Faction_Color_WJ Colors[6];
    std::uint32_t Flags;
    std::uint8_t Playable;
    std::uint8_t Padding10d[0x3];
    std::int32_t Index;
    std::uint8_t Padding114[0x4];
    game_stl::String AssetNames[15];
    game_stl::Vector<void*> ObjectCollections[4];
    game_stl::String ParentName;
    game_stl::String CampaignName;
    std::uint8_t Padding398[0x10];
    std::uint64_t ScaleAndFlags;
    float Scale;
    std::uint8_t Padding3b4[0x4];
    game_stl::String Identifier;
    std::uint64_t IdentifierHash;
    Story_Vector_WJ StringLists[2];
    Faction_Named_Audio_WJ Music[10];
    Story_Vector_WJ FactionMusic[4];
    Faction_Sound_WJ Sounds[26];
    Faction_Sound_WJ CategorySounds[308];
    Faction_Sound_WJ ModeSounds[10];
    Faction_Named_Audio_WJ Speech[20];
    Story_Vector_WJ ObjectSpeech[8];
    Faction_Sound_WJ AdditionalSounds[2];
    Faction_Named_Audio_WJ AdditionalMusic[2];
    Faction_Sound_WJ ActionSounds[12];
    Story_Vector_WJ SoundLists;
    std::uint8_t Padding20a8[0x1];
    std::uint8_t CameraEnabled;
    std::uint8_t Padding20aa[0x2];
    std::uint32_t CameraFlags;
    float CameraValues[4];
    std::uint32_t CameraMode;
    float CameraDistance;
    std::uint64_t CameraFarAndFlags;
    Faction_Color_WJ CameraColor;
    game_stl::String CameraName;
    Faction_Sound_WJ CameraSounds[9];
    float AlternateCameraValues[3];
    Faction_Color_WJ AlternateCameraColor;
    std::uint8_t Padding21ac[0x4];
    game_stl::String AlternateCameraName;
    Faction_Sound_WJ AlternateCameraSounds[14];
    game_stl::Vector<void*> BehaviorCollections[4];
    Faction_Sound_WJ BehaviorSound;
    game_stl::Vector<void*> TextRecords;
    Faction_Sound_WJ EventSounds[26];
    Story_Vector_WJ EventSoundLists[6];
    Faction_Sound_WJ InterfaceSounds[17];
    game_stl::String InterfaceNames[4];
    float InterfaceScale;
    std::uint8_t Padding26fc[0x4];
    game_stl::String InterfaceAsset;
    std::uint8_t Padding2720[0x8];
    Story_Vector_WJ InterfaceStringLists[3];
    Story_Vector_WJ ObjectTypeLists[3];
    std::uint8_t Padding27b8[0x18];
    Story_Vector_WJ Positions;
    Story_Vector_WJ Weights[2];
    game_stl::String PrimaryIcon;
    std::int32_t PrimaryIconIndex;
    std::uint8_t Padding283c[0x4];
    game_stl::String SecondaryIcon;
    std::int32_t SecondaryIconIndex;
    std::uint8_t Padding2864[0x4];
    game_stl::String TertiaryIcon;
    std::int32_t TertiaryIconIndex;
    std::uint8_t Padding288c[0x4];
    game_stl::String IconTexture;
    std::uint8_t Padding28b0[0x4];
    Faction_Color_WJ IconColor;
    std::uint8_t Padding28c4[0x4];
    std::uint32_t IconFlags;
    std::uint8_t Padding28cc[0x4];
    Story_Vector_WJ IconStringLists[2];
    Story_Vector_WJ BuildableTypes[2];
    game_stl::String TechnologyNames[11];
    Faction_Name_Reference_WJ TechnologyReferences;
    Faction_Sound_WJ TechnologyPairs[7];
    game_stl::Vector<Faction_Named_Record_WJ> NamedCollections[2];
    Story_Vector_WJ MusicLists[16];
    std::uint32_t InterpolationRate;
    std::uint8_t Padding2cd4[0x4];
    Faction_Interpolator_WJ Interpolator;
    game_stl::String InterpolationName;
    Faction_Color_WJ PrimaryTint;
    std::uint32_t PrimaryTintFlags;
    std::uint8_t Padding2d34[0x4];
    game_stl::String PrimaryTintName;
    Faction_Color_WJ SecondaryTint;
    std::uint32_t SecondaryTintFlags;
    std::uint8_t Padding2d6c[0x4];
    game_stl::String SecondaryTintName;
    game_stl::String TintAssets[10];
    Faction_Sound_WJ TintPair;
    std::uint8_t TintEnabled;
    std::uint8_t Padding2ee1[0x3];
    std::uint32_t TintValues[2];
    std::uint8_t Padding2eec[0x4];
    game_stl::Vector<void*> TintCollections[3];
    game_stl::String TintName;
    Faction_Sound_WJ TintSounds[3];
    std::uint8_t EffectsEnabled;
    std::uint8_t Padding2f89[0x7];
    game_stl::String EffectsName;
    std::uint32_t EffectsFlags;
    std::uint8_t Padding2fb4[0x4];
    Faction_Name_Reference_WJ EffectReferences;
    Story_Vector_WJ EffectCurves[6];
    Faction_Name_Reference_WJ FinalReferences;
    Faction_Color_WJ FinalColor;
    game_stl::String FinalName;
};
static_assert(offsetof(Faction_WJ,Name)==0x0);
static_assert(offsetof(Faction_WJ,NameKey)==0x28);
static_assert(offsetof(Faction_WJ,PluralKey)==0x48);
static_assert(offsetof(Faction_WJ,DisplayName)==0x68);
static_assert(offsetof(Faction_WJ,DisplayPlural)==0x88);
static_assert(offsetof(Faction_WJ,Colors)==0xa8);
static_assert(offsetof(Faction_WJ,Flags)==0x108);
static_assert(offsetof(Faction_WJ,Playable)==0x10c);
static_assert(offsetof(Faction_WJ,Index)==0x110);
static_assert(offsetof(Faction_WJ,AssetNames)==0x118);
static_assert(offsetof(Faction_WJ,ObjectCollections)==0x2f8);
static_assert(offsetof(Faction_WJ,ParentName)==0x358);
static_assert(offsetof(Faction_WJ,CampaignName)==0x378);
static_assert(offsetof(Faction_WJ,ScaleAndFlags)==0x3a8);
static_assert(offsetof(Faction_WJ,Scale)==0x3b0);
static_assert(offsetof(Faction_WJ,Identifier)==0x3b8);
static_assert(offsetof(Faction_WJ,IdentifierHash)==0x3d8);
static_assert(offsetof(Faction_WJ,StringLists)==0x3e0);
static_assert(offsetof(Faction_WJ,Music)==0x410);
static_assert(offsetof(Faction_WJ,FactionMusic)==0x5a0);
static_assert(offsetof(Faction_WJ,Sounds)==0x600);
static_assert(offsetof(Faction_WJ,CategorySounds)==0x7a0);
static_assert(offsetof(Faction_WJ,ModeSounds)==0x1ae0);
static_assert(offsetof(Faction_WJ,Speech)==0x1b80);
static_assert(offsetof(Faction_WJ,ObjectSpeech)==0x1ea0);
static_assert(offsetof(Faction_WJ,AdditionalSounds)==0x1f60);
static_assert(offsetof(Faction_WJ,AdditionalMusic)==0x1f80);
static_assert(offsetof(Faction_WJ,ActionSounds)==0x1fd0);
static_assert(offsetof(Faction_WJ,SoundLists)==0x2090);
static_assert(offsetof(Faction_WJ,CameraEnabled)==0x20a9);
static_assert(offsetof(Faction_WJ,CameraFlags)==0x20ac);
static_assert(offsetof(Faction_WJ,CameraValues)==0x20b0);
static_assert(offsetof(Faction_WJ,CameraMode)==0x20c0);
static_assert(offsetof(Faction_WJ,CameraDistance)==0x20c4);
static_assert(offsetof(Faction_WJ,CameraFarAndFlags)==0x20c8);
static_assert(offsetof(Faction_WJ,CameraColor)==0x20d0);
static_assert(offsetof(Faction_WJ,CameraName)==0x20e0);
static_assert(offsetof(Faction_WJ,CameraSounds)==0x2100);
static_assert(offsetof(Faction_WJ,AlternateCameraValues)==0x2190);
static_assert(offsetof(Faction_WJ,AlternateCameraColor)==0x219c);
static_assert(offsetof(Faction_WJ,AlternateCameraName)==0x21b0);
static_assert(offsetof(Faction_WJ,AlternateCameraSounds)==0x21d0);
static_assert(offsetof(Faction_WJ,BehaviorCollections)==0x22b0);
static_assert(offsetof(Faction_WJ,BehaviorSound)==0x2310);
static_assert(offsetof(Faction_WJ,TextRecords)==0x2320);
static_assert(offsetof(Faction_WJ,EventSounds)==0x2338);
static_assert(offsetof(Faction_WJ,EventSoundLists)==0x24d8);
static_assert(offsetof(Faction_WJ,InterfaceSounds)==0x2568);
static_assert(offsetof(Faction_WJ,InterfaceNames)==0x2678);
static_assert(offsetof(Faction_WJ,InterfaceScale)==0x26f8);
static_assert(offsetof(Faction_WJ,InterfaceAsset)==0x2700);
static_assert(offsetof(Faction_WJ,InterfaceStringLists)==0x2728);
static_assert(offsetof(Faction_WJ,ObjectTypeLists)==0x2770);
static_assert(offsetof(Faction_WJ,Positions)==0x27d0);
static_assert(offsetof(Faction_WJ,Weights)==0x27e8);
static_assert(offsetof(Faction_WJ,PrimaryIcon)==0x2818);
static_assert(offsetof(Faction_WJ,PrimaryIconIndex)==0x2838);
static_assert(offsetof(Faction_WJ,SecondaryIcon)==0x2840);
static_assert(offsetof(Faction_WJ,SecondaryIconIndex)==0x2860);
static_assert(offsetof(Faction_WJ,TertiaryIcon)==0x2868);
static_assert(offsetof(Faction_WJ,TertiaryIconIndex)==0x2888);
static_assert(offsetof(Faction_WJ,IconTexture)==0x2890);
static_assert(offsetof(Faction_WJ,IconColor)==0x28b4);
static_assert(offsetof(Faction_WJ,IconFlags)==0x28c8);
static_assert(offsetof(Faction_WJ,IconStringLists)==0x28d0);
static_assert(offsetof(Faction_WJ,BuildableTypes)==0x2900);
static_assert(offsetof(Faction_WJ,TechnologyNames)==0x2930);
static_assert(offsetof(Faction_WJ,TechnologyReferences)==0x2a90);
static_assert(offsetof(Faction_WJ,TechnologyPairs)==0x2ab0);
static_assert(offsetof(Faction_WJ,NamedCollections)==0x2b20);
static_assert(offsetof(Faction_WJ,MusicLists)==0x2b50);
static_assert(offsetof(Faction_WJ,InterpolationRate)==0x2cd0);
static_assert(offsetof(Faction_WJ,Interpolator)==0x2cd8);
static_assert(offsetof(Faction_WJ,InterpolationName)==0x2d00);
static_assert(offsetof(Faction_WJ,PrimaryTint)==0x2d20);
static_assert(offsetof(Faction_WJ,PrimaryTintFlags)==0x2d30);
static_assert(offsetof(Faction_WJ,PrimaryTintName)==0x2d38);
static_assert(offsetof(Faction_WJ,SecondaryTint)==0x2d58);
static_assert(offsetof(Faction_WJ,SecondaryTintFlags)==0x2d68);
static_assert(offsetof(Faction_WJ,SecondaryTintName)==0x2d70);
static_assert(offsetof(Faction_WJ,TintAssets)==0x2d90);
static_assert(offsetof(Faction_WJ,TintPair)==0x2ed0);
static_assert(offsetof(Faction_WJ,TintEnabled)==0x2ee0);
static_assert(offsetof(Faction_WJ,TintValues)==0x2ee4);
static_assert(offsetof(Faction_WJ,TintCollections)==0x2ef0);
static_assert(offsetof(Faction_WJ,TintName)==0x2f38);
static_assert(offsetof(Faction_WJ,TintSounds)==0x2f58);
static_assert(offsetof(Faction_WJ,EffectsEnabled)==0x2f88);
static_assert(offsetof(Faction_WJ,EffectsName)==0x2f90);
static_assert(offsetof(Faction_WJ,EffectsFlags)==0x2fb0);
static_assert(offsetof(Faction_WJ,EffectReferences)==0x2fb8);
static_assert(offsetof(Faction_WJ,EffectCurves)==0x2fd8);
static_assert(offsetof(Faction_WJ,FinalReferences)==0x3068);
static_assert(offsetof(Faction_WJ,FinalColor)==0x3088);
static_assert(offsetof(Faction_WJ,FinalName)==0x3098);

void Initialize_Faction_String_WJ(game_stl::String& value){value.Pointer=nullptr;value.Size=0;value.Capacity=15;}
void Initialize_Faction_Wide_WJ(game_stl::WString& value){value.Pointer=nullptr;value.Size=0;value.Capacity=7;}
void Initialize_Faction_Vector_WJ(Story_Vector_WJ& value,std::uintptr_t table){
 switch(table){
 case 0x140802d68:engine::modes::Install_Vector_Table(&value,engine::modes::Vector_Kind::Strings);break;
 case 0x1408159d8:foundation::Install_Type_Pointer_Vector_Table(&value);break;
 case 0x14081bde0:engine::modes::Install_Vector_Table(&value,engine::modes::Vector_Kind::Positions);break;
 case 0x1407ff8f0:gameobject::Install_Type_Vector_Table(&value,gameobject::Type_Vector_Kind::Floats);break;
 case 0x14085ecf0:engine::factions::Install_Vector_Table(&value,engine::factions::Vector_Kind::Faction_Music);break;
 case 0x14085ed00:engine::factions::Install_Vector_Table(&value,engine::factions::Vector_Kind::Object_Speech);break;
 case 0x14085ed20:engine::factions::Install_Vector_Table(&value,engine::factions::Vector_Kind::Music_Pointers);break;
 }
 value.Data=nullptr;value.CountCapacity=0;
}
// The native constructor unwinds completed member constructors in reverse order.
// Empty strings/containers do not allocate;record registration only after success.
struct Faction_Construction_WJ {
 struct Member{void* Address;void(*Destroy)(void*);};Member Members[512];unsigned Count=0;void* Owner;bool Full=false,Released=false;
 explicit Faction_Construction_WJ(void* p):Owner(p){}
 ~Faction_Construction_WJ(){if(Released)return;if(Full){leaf::Destroy_Type_Record_RN(Owner);return;}while(Count){const auto m=Members[--Count];m.Destroy(m.Address);}}
 void Sound(void* p){audio::Construct_SFX_Reference(p);Members[Count++]={p,audio::Destroy_SFX_Reference};}
 void Music(void* p){audio::Construct_Music_Reference(p);Members[Count++]={p,audio::Destroy_Music_Reference};}
 static void Destroy_Speech(void* p){foundation::Destroy_Named_Reference(p,foundation::Named_Reference_Kind::Speech);}
 void Speech(void* p){foundation::Construct_Named_Reference(p,foundation::Named_Reference_Kind::Speech);Members[Count++]={p,Destroy_Speech};}
 void Names(void* p){foundation::Construct_Name_Reference_Vector(p,nullptr,false);Members[Count++]={p,foundation::Unregister_Name_Reference_Vector};}
};
void Initialize_Faction_Sound_WJ(Faction_Sound_WJ& value){new (&value) SFXEventReferenceClass();}
void Set_Faction_Color_WJ(Faction_Color_WJ& value,float a,float b,float c,float d){engine::graphics::Color_Set<float*(*)(float*,float,float,float,float)>(value.Values,a,b,c,d);}
void Set_Faction_Byte_Color_WJ(Faction_Color_WJ& value){engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(value.Values,255,255,255,255);}

void Clear_Faction_String_WJ(game_stl::String& value){value.Size=0;const_cast<char*>(value.c_str())[0]=0;}
void Clear_Faction_Music_List_WJ(Story_Vector_WJ& value){if(!value.Data)return;if(value.CountCapacity&0x8000000000000000ULL){HeapFree(GetProcessHeap(),0,value.Data);}else game_stl::Game_Delete(value.Data,0);value.CountCapacity&=0x8000000000000000ULL;value.Data=nullptr;}
}
namespace leaf {
void* Construct_Faction_WJ(void* self,void* cursor){
    auto* s=static_cast<Faction_WJ*>(self);Faction_Construction_WJ construction(self);
    Initialize_Faction_String_WJ(s->Name);Initialize_Faction_String_WJ(s->NameKey);Initialize_Faction_String_WJ(s->PluralKey);Initialize_Faction_Wide_WJ(s->DisplayName);Initialize_Faction_Wide_WJ(s->DisplayPlural);
    for(unsigned i=0;i<3;++i)Float4_Set_One(s->Colors[i].Values);Set_Faction_Color_WJ(s->Colors[3],0.7f,0.7f,0.8f,1.0f);Float4_Set_One(s->Colors[4].Values);Float4_Set_One(s->Colors[5].Values);
    s->Flags=0;s->Playable=0;s->Index=-1;for(auto& text:s->AssetNames)Initialize_Faction_String_WJ(text);for(auto& v:s->ObjectCollections)v={nullptr,nullptr,nullptr};Initialize_Faction_String_WJ(s->ParentName);Initialize_Faction_String_WJ(s->CampaignName);s->ScaleAndFlags=0x3f800000;s->Scale=1.0f;Initialize_Faction_String_WJ(s->Identifier);
    for(auto& v:s->StringLists)Initialize_Faction_Vector_WJ(v,0x140802d68);for(auto& v:s->Music)construction.Music(&v);for(auto& v:s->FactionMusic)Initialize_Faction_Vector_WJ(v,0x14085ecf0);
    for(auto& v:s->Sounds)construction.Sound(&v);for(auto& v:s->CategorySounds)construction.Sound(&v);for(auto& v:s->ModeSounds)construction.Sound(&v);
    for(auto& v:s->Speech)construction.Speech(&v);for(auto& v:s->ObjectSpeech)Initialize_Faction_Vector_WJ(v,0x14085ed00);for(auto& v:s->AdditionalSounds)construction.Sound(&v);for(auto& v:s->AdditionalMusic)construction.Music(&v);for(auto& v:s->ActionSounds)construction.Sound(&v);
    audio::Initialize_SFX_Reference_Array(&s->SoundLists);s->CameraEnabled=0;s->CameraFlags=0;s->CameraValues[0]=15.99f;s->CameraValues[1]=1.0f;s->CameraValues[2]=1.0f;s->CameraValues[3]=250.0f;s->CameraMode=2;s->CameraDistance=12000.0f;s->CameraFarAndFlags=0x463b8000;Set_Faction_Byte_Color_WJ(s->CameraColor);Initialize_Faction_String_WJ(s->CameraName);for(auto& v:s->CameraSounds)construction.Sound(&v);
    s->AlternateCameraValues[0]=15.99f;s->AlternateCameraValues[1]=1.0f;s->AlternateCameraValues[2]=1.0f;Set_Faction_Byte_Color_WJ(s->AlternateCameraColor);Initialize_Faction_String_WJ(s->AlternateCameraName);for(auto& v:s->AlternateCameraSounds)construction.Sound(&v);
    for(auto& v:s->BehaviorCollections)v={nullptr,nullptr,nullptr};construction.Sound(&s->BehaviorSound);s->TextRecords={nullptr,nullptr,nullptr};for(auto& v:s->EventSounds)construction.Sound(&v);for(auto& v:s->EventSoundLists)audio::Initialize_SFX_Reference_Array(&v);for(auto& v:s->InterfaceSounds)construction.Sound(&v);
    for(auto& v:s->InterfaceNames)Initialize_Faction_String_WJ(v);Initialize_Faction_String_WJ(s->InterfaceAsset);for(auto& v:s->InterfaceStringLists)Initialize_Faction_Vector_WJ(v,0x140802d68);for(auto& v:s->ObjectTypeLists)Initialize_Faction_Vector_WJ(v,0x1408159d8);Initialize_Faction_Vector_WJ(s->Positions,0x14081bde0);for(auto& v:s->Weights)Initialize_Faction_Vector_WJ(v,0x1407ff8f0);
    Initialize_Faction_String_WJ(s->PrimaryIcon);Initialize_Faction_String_WJ(s->SecondaryIcon);Initialize_Faction_String_WJ(s->TertiaryIcon);Initialize_Faction_String_WJ(s->IconTexture);Float4_Set_One(s->IconColor.Values);s->IconFlags=0;for(auto& v:s->IconStringLists)Initialize_Faction_Vector_WJ(v,0x140802d68);
    for(auto& v:s->BuildableTypes)gameobject::Construct_Type_Pointers(&v,false,0);
    for(auto& v:s->TechnologyNames)Initialize_Faction_String_WJ(v);construction.Names(&s->TechnologyReferences);for(auto& v:s->TechnologyPairs)Clear_Pair16_Base(&v);for(auto& v:s->NamedCollections)v={nullptr,nullptr,nullptr};for(auto& v:s->MusicLists)Initialize_Faction_Vector_WJ(v,0x14085ed20);
    s->InterpolationRate=40;engine::factions::Install_Interpolator_Table(&s->Interpolator);s->Interpolator.Enabled=0;for(auto& v:s->Interpolator.Values)v=0;Initialize_Faction_String_WJ(s->InterpolationName);Float4_Set_One(s->PrimaryTint.Values);s->PrimaryTintFlags=0;Initialize_Faction_String_WJ(s->PrimaryTintName);Float4_Set_One(s->SecondaryTint.Values);s->SecondaryTintFlags=0;Initialize_Faction_String_WJ(s->SecondaryTintName);for(auto& v:s->TintAssets)Initialize_Faction_String_WJ(v);Clear_Pair16_Base(&s->TintPair);s->TintEnabled=0;s->TintValues[0]=0;s->TintValues[1]=0;for(auto& v:s->TintCollections)v={nullptr,nullptr,nullptr};Initialize_Faction_String_WJ(s->TintName);for(auto& v:s->TintSounds)construction.Sound(&v);s->EffectsEnabled=0;Initialize_Faction_String_WJ(s->EffectsName);s->EffectsFlags=0;construction.Names(&s->EffectReferences);
    for(auto& v:s->EffectCurves)gameobject::Construct_Type_Floats(&v,true,0);construction.Names(&s->FinalReferences);Float4_Set_One(s->FinalColor.Values);Initialize_Faction_String_WJ(s->FinalName);
    Clear_Faction_String_WJ(s->Name);s->DisplayName.Size=0;const_cast<wchar_t*>(s->DisplayName.c_str())[0]=0;Clear_Faction_String_WJ(s->NameKey);s->DisplayPlural.Size=0;const_cast<wchar_t*>(s->DisplayPlural.c_str())[0]=0;Clear_Faction_String_WJ(s->PluralKey);
    for(unsigned i=0;i<3;++i){auto* value=reinterpret_cast<Faction_Color_WJ*>(engine::graphics::Palette_Color(1));s->Colors[i]=*value;}s->FinalColor=*reinterpret_cast<Faction_Color_WJ*>(engine::graphics::Palette_Color(20));
    Clear_Faction_String_WJ(s->Identifier);s->IdentifierHash=0;Clear_Faction_String_WJ(s->InterfaceNames[0]);Clear_Faction_String_WJ(s->InterfaceNames[3]);s->InterfaceScale=10.0f;Clear_Faction_String_WJ(s->PrimaryIcon);s->PrimaryIconIndex=-1;Clear_Faction_String_WJ(s->TertiaryIcon);s->TertiaryIconIndex=-1;Clear_Faction_String_WJ(s->SecondaryIcon);s->SecondaryIconIndex=-1;
    Faction_Color_WJ color;Set_Faction_Color_WJ(color,1.0f,1.0f,1.0f,1.0f);s->IconColor=color;
    // These vectors are empty after construction, but calls that register members
    // can observe them; retain the original clearing order.
    for(auto& v:s->IconStringLists){if(v.Data){if(v.CountCapacity&0x8000000000000000ULL)Clear_Faction_Music_List_WJ(v);else{leaf::Delete_Strings_KO(v.Data,3);v.Data=nullptr;v.CountCapacity&=0x8000000000000000ULL;}}}
    for(auto& v:s->BuildableTypes)foundation::free_dynamic_vector_storage(&v);
    for(auto& v:s->NamedCollections){auto* last=v.Last;auto* first=v.First;for(auto* n=first;n!=last;++n)game_stl::Tidy(&n->Name);v.Last=v.First;}
    Destroy_Two_String_Records80_KK(&s->TextRecords,s->TextRecords.First,s->TextRecords.Last);s->TextRecords.Last=s->TextRecords.First;
    for(unsigned i=0;i<8;++i){Clear_Faction_Music_List_WJ(s->MusicLists[i]);Clear_Faction_Music_List_WJ(s->MusicLists[i+8]);}Clear_Faction_String_WJ(s->ParentName);
    construction.Full=true;
    if(cursor){Parse_Faction_Database_WH(self,cursor);auto* display=static_cast<game_stl::WString*>(Find_Localized_Name_UQ(localization::Master_As<void>(),&s->NameKey,1));if(&s->DisplayName!=display)Assign_Wide_Text_TC(&s->DisplayName,display->c_str(),display->Size);auto* plural=static_cast<game_stl::WString*>(Find_Localized_Name_UQ(localization::Master_As<void>(),s->PluralKey.Size?&s->PluralKey:&s->NameKey,1));if(&s->DisplayPlural!=plural)Assign_Wide_Text_TC(&s->DisplayPlural,plural->c_str(),plural->Size);}
    Copy_Float4(color.Values,engine::factions::Configuration_Color(false));s->Colors[4]=color;Copy_Float4(color.Values,engine::factions::Configuration_Color(true));s->Colors[5]=color;construction.Released=true;return self;
}
REIMPL_REPLACE(0x14033a580,leaf::Construct_Faction_WJ);
}

namespace {
static_assert(offsetof(Goal_Node_WJ,Next)==0);
static_assert(offsetof(Lua_Value_WJ,Vtable)==0);
static_assert(offsetof(Color_Object_WJ,Vtable)==0);
static_assert(offsetof(Search_Endpoints_WJ,Binding)==0);
static_assert(offsetof(Ability_Object_WJ,Vtable)==0);
}

namespace engine::lua {
const void* Weighted_Type_List_Type() noexcept {struct Type{std::uint64_t Unused;const void* Parent;};static const Type type{0,User_Type()};return &type;}
namespace {
const void* Weighted_Descriptor(void*){return Weighted_Type_List_Type();}
struct Weighted_Table {User_Method_Table Base;User_Call Create,Parse;};
static_assert(sizeof(Weighted_Table)==21*8);
template<unsigned Slot>std::uintptr_t Weighted_Dispatch(void* p,std::uintptr_t s,std::uintptr_t a,std::uintptr_t r){return (*static_cast<User_Call**>(p))[Slot](p,s,a,r);}
const Weighted_Table& Weighted_Methods(){static const auto table=[] {Weighted_Table t{User_Table(),reinterpret_cast<User_Call>(leaf::WeightedTypeListClass_Create),reinterpret_cast<User_Call>(leaf::WeightedTypeListClass_Parse)};t.Base.Delete=Delete_Weighted_Type_List;t.Base.Descriptor=Weighted_Descriptor;t.Base.B=leaf::Save_Named_Records_TK;t.Base.C=leaf::Load_Named_Records_TU;return t;}();return table;}
}
void* Delete_Weighted_Type_List(void* p,std::uint32_t flags){
 *static_cast<const Weighted_Table**>(p)=&Weighted_Methods();
 foundation::Destroy_Name_Entry_Record_Vector(static_cast<std::uint8_t*>(p)+0x28);
 Destroy_User_Base(p);if(flags&1)game_stl::Game_Delete(p,0x40);return p;
}
void* Construct_Weighted_Type_List(void* p){
 leaf::Construct_Lua_User_WI(p,0,1);auto* list=static_cast<Weighted_List_WJ*>(p);list->First=list->Last=list->End=nullptr;
 *static_cast<const Weighted_Table**>(p)=&Weighted_Methods();
 try{Bind_Adjusted_Script_Member(p,"Create",Weighted_Dispatch<19>,0);Bind_Adjusted_Script_Member(p,"Parse",Weighted_Dispatch<20>,0);}
 catch(...){Delete_Weighted_Type_List(p,0);throw;}return p;
}
void* New_Weighted_Type_List(std::uint32_t kind){void* p=game_stl::Game_New(0x40);try{Construct_Weighted_Type_List(p);*reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(p)+0x20)=kind;return p;}catch(...){game_stl::Game_Delete(p,0x40);throw;}}
void Publish_Weighted_Type_List(void* script){Publish_Startup_Builtin(script,New_Weighted_Type_List(),"WeightedTypeList");}
}

namespace engine::ai {
bool Planet_Callback_6d9f60(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Default_Group_WJ(self,context,const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Planet_Callback_6dbce0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Default_Normalized_Sum_WJ(self,context,const_cast<double*>(output)))!=0;}
}
