#include "game/statics/tiny_templates.hpp"
#include "game/story/dialog_runtime.hpp"
#include <cstdio>
#include "game/application/development_session.hpp"
#include "game/players/control_source_query.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/game_callbacks.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_abj/leaf_api_abj.hpp"
#include "game/leaf/leaf_aan/leaf_api_aan.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/collision/collision_common.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
using I=std::int32_t;
using U=std::uint32_t;
using B=std::uint8_t;
using Q=std::uintptr_t;
using String=game_stl::String;
// GameObjectClass fields used by the fleet UI rewards; Get_Interface is slot 2.
struct Type_AAN { B Pad[0xf8]; String Name; };
static_assert(offsetof(Type_AAN,Name)==0xf8);
struct Object_AAN {
    void** Vtable;
    B Pad08[0xb0]; void* PlanetData;
    B PadC0[0x1d8]; Type_AAN* Type;
    B Pad2a0[0x10]; Object_AAN* Parent; void* Conflict;
    B Pad2c0[0x75]; B Planet; B Fleet; B Transport;
};
static_assert(offsetof(Object_AAN,PlanetData)==0xb8);
static_assert(offsetof(Object_AAN,Type)==0x298);
static_assert(offsetof(Object_AAN,Parent)==0x2b0);
static_assert(offsetof(Object_AAN,Conflict)==0x2b8);
static_assert(offsetof(Object_AAN,Planet)==0x335);
static_assert(offsetof(Object_AAN,Fleet)==0x336);
static_assert(offsetof(Object_AAN,Transport)==0x337);
struct Behavior_AAN { B Pad[0x28]; void* Owner; };
static_assert(offsetof(Behavior_AAN,Owner)==0x28);
struct Flash_Record_AAN { Object_AAN* Object; B Pad[0x180]; };
static_assert(sizeof(Flash_Record_AAN)==0x188);
struct Flash_Owner_AAN { B Pad[0xde0]; Flash_Record_AAN* Records; I Count; };
static_assert(offsetof(Flash_Owner_AAN,Records)==0xde0);
static_assert(offsetof(Flash_Owner_AAN,Count)==0xde8);
struct Link_AAN { Link_AAN* Previous; Link_AAN* Next; Q Unknown; void* ObjectMember; };
static_assert(offsetof(Link_AAN,Next)==8);
static_assert(offsetof(Link_AAN,ObjectMember)==0x18);
struct World_AAN { B Pad[0x40]; Link_AAN All; B Pad60[0x248]; Link_AAN Sentinel; };
static_assert(offsetof(World_AAN,All)==0x40);
static_assert(offsetof(World_AAN,Sentinel)==0x2a8);
struct Player_AAN { B Pad[0x4c]; I Id; B Pad50[0x12]; B Notify; B Pad63[0x2fd]; void* Controller; };
static_assert(offsetof(Player_AAN,Id)==0x4c);
static_assert(offsetof(Player_AAN,Notify)==0x62);
static_assert(offsetof(Player_AAN,Controller)==0x360);
struct Game_Mode_AAN { void** Vtable; B Pad08[8]; I Frame; B Pad14[4]; World_AAN* World; };
static_assert(offsetof(Game_Mode_AAN,Frame)==0x10);
static_assert(offsetof(Game_Mode_AAN,World)==0x18);
struct Story_Owner_AAN { B Pad[0x638]; Player_AAN* Player; };
static_assert(offsetof(Story_Owner_AAN,Player)==0x638);
struct Dependency_AAN;
// StoryEventClass partial layout: strings, trigger flags and dependency vectors.
struct Story_Event_AAN {
    void** Vtable; B Pad08[0x10]; String Name; I EventKind; I RewardKind;
    float Position[3]; B Triggered; B Active; B Pad4e; B Disabled;
    String Args[14]; B Pad210[0x18]; Story_Owner_AAN* Owner;
    String Dialog; U Chapter; U Pad254; String DialogText; String DialogTag;
    B Pad298[0x20]; B DialogOnly; B PlayVoice; B Pad2ba[6]; B DialogValue[0x18];
    float Activity; float Timer; String Group; B Repeat; B Pad301[3]; float Start; float Timeout;
    B Pad30c[0x24]; Dependency_AAN* Dependencies; I DependencyCount;
    B Pad33c[0xc]; Story_Event_AAN** Dependents; I DependentCount;
};
static_assert(offsetof(Story_Event_AAN,Name)==0x18);
static_assert(offsetof(Story_Event_AAN,EventKind)==0x38);
static_assert(offsetof(Story_Event_AAN,RewardKind)==0x3c);
static_assert(offsetof(Story_Event_AAN,Position)==0x40);
static_assert(offsetof(Story_Event_AAN,Triggered)==0x4c);
static_assert(offsetof(Story_Event_AAN,Active)==0x4d);
static_assert(offsetof(Story_Event_AAN,Disabled)==0x4f);
static_assert(offsetof(Story_Event_AAN,Args)==0x50);
static_assert(offsetof(Story_Event_AAN,Owner)==0x228);
static_assert(offsetof(Story_Event_AAN,Dialog)==0x230);
static_assert(offsetof(Story_Event_AAN,Chapter)==0x250);
static_assert(offsetof(Story_Event_AAN,DialogText)==0x258);
static_assert(offsetof(Story_Event_AAN,DialogTag)==0x278);
static_assert(offsetof(Story_Event_AAN,DialogOnly)==0x2b8);
static_assert(offsetof(Story_Event_AAN,PlayVoice)==0x2b9);
static_assert(offsetof(Story_Event_AAN,DialogValue)==0x2c0);
static_assert(offsetof(Story_Event_AAN,Activity)==0x2d8);
static_assert(offsetof(Story_Event_AAN,Timer)==0x2dc);
static_assert(offsetof(Story_Event_AAN,Group)==0x2e0);
static_assert(offsetof(Story_Event_AAN,Repeat)==0x300);
static_assert(offsetof(Story_Event_AAN,Start)==0x304);
static_assert(offsetof(Story_Event_AAN,Timeout)==0x308);
static_assert(offsetof(Story_Event_AAN,Dependencies)==0x330);
static_assert(offsetof(Story_Event_AAN,DependencyCount)==0x338);
static_assert(offsetof(Story_Event_AAN,Dependents)==0x348);
static_assert(offsetof(Story_Event_AAN,DependentCount)==0x350);
struct Dependency_AAN { Q Unknown; Story_Event_AAN** Events; I Count; U Padding; };
static_assert(offsetof(Dependency_AAN,Events)==8);
static_assert(offsetof(Dependency_AAN,Count)==0x10);
static_assert(sizeof(Dependency_AAN)==0x18);
struct Event_Node_AAN { Event_Node_AAN* Next; Q Unknown[2]; Story_Event_AAN* Event; };
static_assert(offsetof(Event_Node_AAN,Event)==0x18);
struct Event_List_AAN { B Pad[0x20]; Event_Node_AAN* Head; };
static_assert(offsetof(Event_List_AAN,Head)==0x20);
struct Object_List_AAN { B Pad[8]; Object_AAN** Objects; I Count; };
static_assert(offsetof(Object_List_AAN,Objects)==8);
static_assert(offsetof(Object_List_AAN,Count)==0x10);
struct Planet_Data_AAN { B Pad[0xc0]; Object_List_AAN Fleets; };
static_assert(offsetof(Planet_Data_AAN,Fleets)==0xc0);
struct Controller_Result_AAN { B Pad[0x50]; void* State; };
static_assert(offsetof(Controller_Result_AAN,State)==0x50);
struct Controller_State_AAN { B Pad[0x38]; void* Receiver; };
static_assert(offsetof(Controller_State_AAN,Receiver)==0x38);
struct Faction_AAN { B Pad[0x680]; void* Voice; B Pad688[0x28b0]; String DisplayName; };
static_assert(offsetof(Faction_AAN,Voice)==0x680);
static_assert(offsetof(Faction_AAN,DisplayName)==0x2f38);
struct Current_Player_AAN { B Pad[0x68]; Faction_AAN* Faction; };
static_assert(offsetof(Current_Player_AAN,Faction)==0x68);

Game_Mode_AAN* Mode_AAN() { return *engine::modes::Manager_Field<Game_Mode_AAN*,0x38>(); }
void* UI_AAN() { return engine::ui::Command_Bar_At<void,0x140b27f60>(); }
void* Interface_AAN(Object_AAN* object,U id) {
    // signature from call site 0x1402f5518: rcx receiver, edx interface ID.
    using F=void*(*)(void*,U);
    return reinterpret_cast<F*>(object->Vtable)[2](object,id);
}
I Count_AAN(void* behavior,bool transport) {
    void* owner=static_cast<Behavior_AAN*>(behavior)->Owner;
    return transport?reimpl::original<I(*)(void*,void*)>(0x1404f3ba0)(behavior,owner):static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(behavior,owner));
}
Object_AAN* Member_AAN(void* behavior,Object_AAN* object,U index,bool transport) {
    return transport?reimpl::original<Object_AAN*(*)(void*,void*,U)>(0x1404f3b80)(behavior,object,index):reimpl::original<Object_AAN*(*)(void*,void*,U)>(0x140432710)(behavior,object,index);
}
void Guard_Nop_AAN(void* a,void* b,void* c=nullptr) { (void)a;(void)b;(void)c;tiny::Do_Nothing(); }
float Frame_Time_AAN() { auto* m=Mode_AAN();return static_cast<float>(m?m->Frame:0)* *engine::simulation::Synchronizer_Field<float,0x24>(); }
// Both dependency callers cache the outer count and traverse 24-byte records.
bool Dependencies_Met_AAN(Story_Event_AAN* event) {
    const I count=event->DependencyCount;
    for(I i=0;i<count;++i) {
        auto* d=event->Dependencies+i;
        bool met=true;
        for(I j=0;j<d->Count;++j) met=d->Events[j]->Triggered!=0 && met;
        if(met)return true;
    }
    return false;
}
void Activate_Time_AAN(Story_Event_AAN* e) {
    e->Active=1;
    const float time=Frame_Time_AAN(); e->Start=time;
    if(e->Timeout!= -1.0f) {
        leaf::Story_Log_Printf_NL("Adding timeout event %s, time %f, timeout %f\015\012",e->Name.c_str(),static_cast<double>(time),static_cast<double>(time+e->Timeout));
        Guard_Nop_AAN(e->Owner,e);
    }
}
}
namespace leaf {
// Original name unknown: flash the containing planet's fleet component.
void Flash_Containing_Fleet_AAN(void* self,void* object,const char* text,B arrow) {
    auto* ui=static_cast<Flash_Owner_AAN*>(self); auto* o=static_cast<Object_AAN*>(object);
    Object_AAN* planet=o->Parent;
    while(planet && planet->Planet==0xff)planet=planet->Parent;
    if(!planet)return;
    for(I i=0;i<ui->Count;++i) {
        if(ui->Records[i].Object!=planet)continue;
        void* behavior=Interface_AAN(o,4); if(!behavior)continue;
        I kind=reimpl::original<I(*)(void*,void*)>(0x1404327b0)(behavior,static_cast<Behavior_AAN*>(behavior)->Owner);
        if(kind>=0){Flash_Command_Component_AAJ(self,planet->Type->Name.c_str(),2,static_cast<U>(kind),text,arrow,0);return;}
    }
}
REIMPL_REPLACE(0x1402f5490,leaf::Flash_Containing_Fleet_AAN);

void Reward_Flash_Fleet_With_Unit_AAN(void* self) {
    auto* e=static_cast<Story_Event_AAN*>(self);
    if(!e->Args[0].Size){Story_Log_Printf_NL("STORY REWARD - ERROR!  FLASH_FLEET_WITH_UNIT failed due to incomplete parameters.\015\012");return;}
    void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),e->Args[0].c_str());
    if(!type){Story_Log_Printf_NL("STORY REWARD - ERROR!  FLASH_FLEET_WITH_UNIT failed due to invalid unit %s.\015\012",e->Args[0].c_str());return;}
    auto* world=Mode_AAN()->World; auto* head=&world->Sentinel;
    Object_AAN* selected=nullptr;
    for(auto* node=head->Next;node!=head;node=node->Next) {
        auto* object=node->ObjectMember?reinterpret_cast<Object_AAN*>(static_cast<B*>(node->ObjectMember)-0x18):nullptr;
        if((object->Type && object->Type==type) || GameObject_Get_Effective_Type_OV(object)==type){selected=object;break;}
        if(object->Transport!=0xff) {
            void* b=Interface_AAN(object,5);
            for(U i=0;static_cast<I>(i)<Count_AAN(b,true);++i){auto* child=Member_AAN(b,object,i,true);if(child->Type && child->Type==type){selected=child;break;}}
        }
        if(object->Fleet!=0xff) {
            void* b=Interface_AAN(object,4);
            for(U i=0;static_cast<I>(i)<Count_AAN(b,false);++i){auto* child=Member_AAN(b,object,i,false);if(child->Type && child->Type==type){selected=child;break;}}
        }
    }
    if(!selected){Story_Log_Printf_NL("STORY REWARD - ERROR!  FLASH_FLEET_WITH_UNIT failed due to non-existent unit %s.\015\012",e->Args[0].c_str());return;}
    auto* parent=selected->Parent;
    while(parent && parent->Fleet==0xff && parent->Planet==0xff)parent=parent->Parent;
    if(!parent)return;
    const char* text=e->Args[1].Size?e->Args[1].c_str():nullptr;
    if(parent->Fleet!=0xff)Flash_Containing_Fleet_AAN(UI_AAN(),parent,text,1);
    else Flash_Command_Component_AAJ(UI_AAN(),parent->Type->Name.c_str(),3,0xffffffff,text,1,0);
}
REIMPL_REPLACE(0x14045eed0,leaf::Reward_Flash_Fleet_With_Unit_AAN);

void Reward_Unique_Unit_AAN(void* self,void* planetArg) {
    auto* e=static_cast<Story_Event_AAN*>(self);auto* player=e->Owner->Player;
    void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),e->Args[0].c_str());
    if(!type){Story_Log_Printf_NL("Reward Unique Unit - Invalid object type specified\015\012");return;}
    auto* planet=static_cast<Object_AAN*>(planetArg);
    if(e->Args[1].Size) {
        void* planetType=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),e->Args[1].c_str());
        auto* list=static_cast<Object_List_AAN*>(Collect_Objects_Of_Type_BQ(Mode_AAN()->World,planetType,nullptr));
        if(!list->Count){float position[3]={0,0,0};list=static_cast<Object_List_AAN*>(Filter_Objects_KX(Mode_AAN()->World,3,player->Id,-1,position,0,0x7fffffff,-1));if(!list->Count){Story_Log_Printf_NL("STORY REWARD - Reward Unique Unit - can't find a planet!\015\012");return;}}
        planet=list->Objects[0];
    }
    if(!planet){Story_Log_Printf_NL("STORY REWARD - Reward Unique Unit - No planet specified\015\012");return;}
    void* planetary=Interface_AAN(planet,3);auto* chosen=planet;
    if(planetary)chosen=static_cast<Object_AAN*>(Find_Object_For_Owner_PJ(planetary,planet,player->Id));
    if(!chosen){Story_Log_Printf_NL("STORY REWARD - Reward Unique Unit - no eligible planet for player %d\015\012",player->Id);return;}
    void* b=Interface_AAN(chosen,3);
    if(b){void* owner=Planetary_Find_Owner_NF(b);if(owner && owner!=player){auto* alt=static_cast<Object_AAN*>(Find_Object_For_Owner_QK(planetary,planet,player->Id));if(alt)chosen=alt;}}
    Story_Log_Printf_NL("STORY CREATE - CREATING %s NEAR %s (chose %s)\015\012",e->Args[0].c_str(),planet->Type->Name.c_str(),chosen->Type->Name.c_str());
    void* construction=Interface_AAN(chosen,6);
    I count=e->Args[2].Size?foundation::Parse_Integer(e->Args[2].c_str()):1;
    for(std::int64_t i=0;i<count;++i){auto* unit=static_cast<Object_AAN*>(Create_Constructed_Object_AAC(construction,type,chosen,player->Id));if(!unit)continue;
        if( ::players::Control_Source_Present<bool, void*>(player)){
            auto* mode=Mode_AAN(); I id=*engine::modes::Manager_Field<I,0x1c>();
            if(mode){ // signature from call site 0x140462931: rcx mode; eax mode ID.
                using F=I(*)(void*);id=reinterpret_cast<F*>(mode->Vtable)[28](mode);
            }
            auto* result=static_cast<Controller_Result_AAN*>(Find_Current_Global_Child_ST(player->Controller,id));
            void* receiver=static_cast<Controller_State_AAN*>(result->State)->Receiver;
            if(receiver){ // signature from call site 0x140462958: rcx receiver, rdx new unit.
                using F=void(*)(void*,void*);(*static_cast<F**>(receiver))[19](receiver,unit);
            }
        }
        Enable_Matching_Render_Record_RH(UI_AAN(),chosen,unit);
        if(Current_Pointer(::players::Primary_Field<void>())==player){
            if(unit->Fleet!=0xff)Flash_Containing_Fleet_AAN(UI_AAN(),unit,nullptr,0);
            else if(auto* parent=unit->Parent){if(parent->Fleet!=0xff)Flash_Containing_Fleet_AAN(UI_AAN(),parent,nullptr,0);else if(parent->Planet!=0xff)Flash_Command_Component_AAJ(UI_AAN(),parent->Type->Name.c_str(),3,0xffffffff,nullptr,0,0);}
            Set_Matching_Component_Fade_OQ(UI_AAN(),chosen,1,(0x1.8p+0f));
        }
        void* behavior=Interface_AAN(chosen,3);if(player->Notify)Guard_Nop_AAN(behavior,chosen,player);
    }
    Current_Pointer(::players::Primary_Field<void>());
    auto* fleets=reinterpret_cast<Q>(chosen->PlanetData)==Q(0)-offsetof(Planet_Data_AAN,Fleets)?nullptr:&static_cast<Planet_Data_AAN*>(chosen->PlanetData)->Fleets;
    if(!fleets)return;
    for(I i=0;i<fleets->Count;++i){if(static_cast<B>(Get_Object_Gate(fleets->Objects[i])))continue;
        auto* fleet=fleets->Objects[i];if(!fleet)return;
        void* behavior=Interface_AAN(fleet,4);if(!behavior)return;
        auto* owner=static_cast<Behavior_AAN*>(behavior)->Owner;
        Detach_Fleet_At_Planet_ZE(behavior,owner,chosen);
        if(!Attach_Fleet_To_Planet_XL(behavior,static_cast<Behavior_AAN*>(behavior)->Owner,chosen,-2,0))return;
        void* movement=Interface_AAN(fleet,1);if(movement)Prepare_Nearby_Fleet_Conflict_YY(movement,fleet,chosen);
        Initiate_Space_Conflict_YE(fleet->Conflict,chosen,player->Id,-1,nullptr,0);return;
    }
}
REIMPL_REPLACE(0x1404626a0,leaf::Reward_Unique_Unit_AAN);

void Reset_Story_Group_AAN(void* self,const char* name) {
    auto* list=static_cast<Event_List_AAN*>(self);String group;game_stl::Construct_Empty(&group);Assign_String_TA(&group,name,std::strlen(name));
    auto* node=list->Head->Next;
    if(node!=list->Head){
        do {auto* e=node->Event;if(e && group.Size==e->Group.Size && std::memcmp(group.c_str(),e->Group.c_str(),group.Size)==0){e->Triggered=0;
            // StoryEventClass slot 4: 0x14045e480/4b0/550/5c0/660 read only self.
            using F=void(*)(void*);reinterpret_cast<F*>(e->Vtable)[4](e);
        }node=node->Next;}while(node!=list->Head);
        for(node=list->Head->Next;node!=list->Head;node=node->Next){auto* e=node->Event;if(e && group.Size==e->Group.Size && std::memcmp(group.c_str(),e->Group.c_str(),group.Size)==0)Recheck_Story_Dependencies_AAN(e);}
    }
    if(group.Capacity>=16)game_stl::Deallocate_Bytes(group.Pointer,group.Capacity+1);
}
REIMPL_REPLACE(0x14052fc70,leaf::Reset_Story_Group_AAN);

// Observe the same default list and exclusions as condition 11 without
// calling Filter_Objects_KX, which would overwrite the shared results.
static void Observe_Extraction_Opposition_AAN(const char* event) {
    auto* mode=Mode_AAN();
    auto* local=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),6);
    auto* rebel=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),0);
    if(!mode||!mode->World||!local||!rebel)return;
    auto* head=&mode->World->All;
    unsigned eligible=0,enemies=0,underworld=0;
    for(auto* link=head->Next;link!=head;link=link->Next){
        if(!link->ObjectMember)continue;
        auto* obj=reinterpret_cast<GameObjectClass*>(static_cast<B*>(link->ObjectMember)-0x18);
        if(obj->OwnerIndex==0||!obj->Type||!Type_Mode_Flag_O(obj->Type,-1)||(obj->Flags3A0&0x42))continue;
        ++eligible;
        const bool hostile=Relate_Related_Owner_Pair_Entry(obj,0,0)!=0;
        if(hostile)++enemies;
        if(obj->OwnerIndex!=6)continue;
        ++underworld;
        float hp;
        std::memcpy(&hp,&obj->Unknown5C,sizeof hp);
        std::fprintf(stderr,"Fork extraction candidate: event=%s id=%d type=%s hp=%.2f hostile=%u\n",
                     event,obj->Unknown50,static_cast<Type_AAN*>(obj->Type)->Name.c_str(),hp,unsigned(hostile));
    }
    std::fprintf(stderr,"Fork extraction opposition: event=%s frame=%d allied=%u,%u candidates=%u underworld=%u enemies=%u\n",
                 event,mode->Frame,unsigned(Flag_Table_Is_Clear_For_Entry(rebel,local)),
                 unsigned(Flag_Table_Is_Clear_For_Entry(local,rebel)),eligible,underworld,enemies);
}

static void Trigger_Immediate_Chain_AAN(void* self,void* context,B force,void*& pendingVictory) {
    auto* e=static_cast<Story_Event_AAN*>(self);if(e->Disabled)return;
    if(e->Activity>0.0f && !force){Story_Log_Printf_NL("STORY EVENT INACTIVE - Event %s activity.  Resetting timer\015\012",e->Name.c_str());e->Timer=-1.0f;return;}
    Story_Log_Printf_NL("Story event %s triggered\015\012",e->Name.c_str());
    if(e->Owner){Story_Event_Trigger_ZF(e->Owner,&e->Name);if(e->Timeout!= -1.0f)Guard_Nop_AAN(e->Owner,e);}
    e->Triggered=1;
    static const bool trace=engine::development::Background()&&engine::development::Environment("EAW_FORK_UTAPAU_COMPOUND")=="1";
    constexpr char prefix[]="Utapau_Kidnapping_";
    static const bool bothawui=engine::development::Background()&&engine::development::Environment("EAW_FORK_BOTHAWUI")=="1";
    constexpr char intimidation[]="Bothawui_Intimidation_";
    const bool mission=bothawui&&!std::strncmp(e->Name.c_str(),intimidation,sizeof(intimidation)-1);
    if(mission||(trace&&!std::strncmp(e->Name.c_str(),prefix,sizeof(prefix)-1))){
        std::fprintf(stderr,"Fork %s event: name=%s reward=%d\n",mission?"Bothawui":"compound",e->Name.c_str(),e->RewardKind);
        if(!mission&&engine::development::Environment("EAW_FORK_UTAPAU_EXTRACT")=="1"){
            auto* name=e->Name.c_str()+sizeof(prefix)-1;
            if(!std::strcmp(name,"ADD_OBJECTIVE_Return_To_Shuttle")||
               !std::strcmp(name,"Player_Wins_AI_NOTIFICATION")||!std::strcmp(name,"Mission_RE_ENABLE_Victory"))
                Observe_Extraction_Opposition_AAN(name);
        }
        std::fflush(stderr);
    }
    leaf::Dispatch_Chained_Reward_ABJ(e,context,pendingVictory);
    if(e->Dialog.Size){String tag;Copy_String_Construct(&tag,&e->DialogTag);B generated=0;
        if(!tag.Size){char name[128];Format_Narrow_Unbounded_Flagged_IY(name,"%s_%d",e->Dialog.c_str(),e->Chapter);Assign_String_TA(&tag,name,std::strlen(name));generated=1;}
        std::fprintf(stderr,"Fork story summary begin: event=%s dialog=%s chapter=%d dialog_only=%u voice=%u\n",
            e->Name.c_str(),e->Dialog.c_str(),int(e->Chapter),unsigned(e->DialogOnly),unsigned(e->PlayVoice));std::fflush(stderr);
        Prepend_Story_Summary_TH(e->Dialog.c_str(),e->Chapter,&e->DialogText,&tag,&e->DialogValue,generated,0);
        using Predicate=bool(*)();auto predicate=*engine::ui::Game_Callback_Field<Predicate>(0x140b311e0);
        // signature from call site 0x140455f68: no arguments defined after Prepend_Story_Summary.
        if(predicate && predicate())Show_Story_Summary_LZ();
        else if(e->DialogOnly)Dispatch_Story_Dialog_OY(const_cast<char*>(e->Dialog.c_str()),e->Chapter);
        else {
            void* widget=engine::ui::Named_Binding(0x43);
            if(widget){ // signature from call site 0x140455fc8: rcx widget, edx 0, r8b 1, xmm3 0.5, stack dword 3.
                using F=void(*)(void*,U,B,float,U);(*static_cast<F**>(widget))[36](widget,0,1,(0x1p-1f),3);
            }
            auto* current=static_cast<Current_Player_AAN*>(Current_Pointer(::players::Primary_Field<void>()));
            if(current && current->Faction){float color[4];void* colorResult=engine::graphics::Color_Constructor<void*(*)(void*,I,I,I,I)>(color,255,255,255,255);
                void* text=Find_Localized_Name_UQ(localization::Master_As<void>(),&current->Faction->DisplayName,1);
                Queue_Text_Message_TI(UI_AAN(),text,static_cast<float*>(colorResult),1,nullptr);

                if(e->PlayVoice && current->Faction->Voice)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),current->Faction->Voice,0.0f,0,0);
            }
        }
        std::fprintf(stderr,"Fork story summary delivered: count=%d frame=%u\n",
            engine::story::Dialog_Records_State().Count,engine::story::Story_Summary_Frame());std::fflush(stderr);
        if(tag.Capacity>=16)game_stl::Deallocate_Bytes(tag.Pointer,tag.Capacity+1);
    }
    for(I i=0;i<e->DependentCount;++i){auto* next=e->Dependents[i];if(next->Active || next->Triggered || !Dependencies_Met_AAN(next))continue;Activate_Time_AAN(next);
        if(next->EventKind==0x22)Trigger_Immediate_Chain_AAN(next,nullptr,0,pendingVictory);
        else {
            // StoryEventClass slot 7: only self is read by 0x1404511f0 and
            // 0x140451290; all other event subclasses use the 0x14001fa90 stub.
            using F=void(*)(void*);reinterpret_cast<F*>(next->Vtable)[7](next);
        }
    }
    if(e->Repeat){e->Triggered=0; // StoryEventClass slot 4: 0x14045e480/4b0/550/5c0/660 read only self.
        using F=void(*)(void*);reinterpret_cast<F*>(e->Vtable)[4](e);
        if(e->EventKind!=0x22){e->Active=1;e->Start=Frame_Time_AAN();}
    }
}
void Trigger_Story_Event_AAN(void* self,void* context,B force) {
    void* pendingVictory=nullptr;
    Trigger_Immediate_Chain_AAN(self,context,force,pendingVictory);
    Flush_Story_Victory_ABJ(pendingVictory);
}
REIMPL_REPLACE(0x140455db0,leaf::Trigger_Story_Event_AAN);

void Recheck_Story_Dependencies_AAN(void* self) {
    auto* e=static_cast<Story_Event_AAN*>(self);if(e->Active || e->Triggered || !Dependencies_Met_AAN(e))return;
    Activate_Time_AAN(e);
    if(e->EventKind==0x22){Trigger_Story_Event_AAN(e,nullptr,0);return;}
    // StoryEventClass slot 7: 0x1404511f0 / 0x140451290 take only self;
    // the base and every other event subclass use 0x14001fa90.
    using F=void(*)(void*);reinterpret_cast<F*>(e->Vtable)[7](e);
}
REIMPL_REPLACE(0x14045c470,leaf::Recheck_Story_Dependencies_AAN);
}
