#include "game/production/cancellation.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/statics/static_templates.hpp"
#include "game/players/color_lookup.hpp"
#include "game/net/broadcaster.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/notifications.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/animation_database.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/simulation/random_state.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/pushbutton.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/foundation/pointer_vector_access.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/layout.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/hardware_capture.hpp"
#include "game/render/graphics_profiles.hpp"
#include "game/render/graphics_detail.hpp"
#include "game/render/terrain_track.hpp"
#include "game/render/terrain_spline.hpp"
#include "game/render/transform_state.hpp"
#include "game/localization/database.hpp"
#include "game/application/development_session.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_yf.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "core/hook.hpp"
#include "game/audio/audition_name.hpp"
#include "game/ui/listbox.hpp"
#include "game/ui/named_control.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include <cstddef>
#include <cstring>
#include <windows.h>
namespace {
// Original names unknown; layouts follow the member accesses in these routines.
struct Sound_Owner_YF { std::uint8_t Pad[0x600]; void* Sound; };
static_assert(offsetof(Sound_Owner_YF, Sound)==0x600);
struct Effect_Owner_YF { std::uint8_t Pad[0x18]; void* First; void* Second; };
static_assert(offsetof(Effect_Owner_YF,First)==0x18);
static_assert(offsetof(Effect_Owner_YF,Second)==0x20);
struct Spline_Owner_YF { std::uint8_t Pad[0x20]; std::uint8_t Spline[0xcc]; std::int32_t Index; };
static_assert(offsetof(Spline_Owner_YF,Spline)==0x20);
static_assert(offsetof(Spline_Owner_YF,Index)==0xec);
struct Difficulty_Event_YF { std::uint8_t Pad[0x24]; std::int32_t Player; std::uint8_t Gap[0x20]; std::uint32_t Tactical,Galactic; };
static_assert(offsetof(Difficulty_Event_YF,Player)==0x24);
static_assert(offsetof(Difficulty_Event_YF,Tactical)==0x48);
static_assert(offsetof(Difficulty_Event_YF,Galactic)==0x4c);
struct Retreat_Mode_YF { void* Vtable; std::uint8_t Pad[0x28]; void* Tactical; std::uint8_t Gap[0x68]; std::uint8_t Story[1]; };
static_assert(offsetof(Retreat_Mode_YF,Tactical)==0x30);
static_assert(offsetof(Retreat_Mode_YF,Story)==0xa0);
struct Player_YF { std::uint8_t Pad[0x68]; void* Type; };
static_assert(offsetof(Player_YF,Type)==0x68);
struct Retreat_Sounds_YF { std::uint8_t Pad[0x2130]; void* Default; std::uint8_t Gap0[8]; void* Three; std::uint8_t Gap1[8]; void* Four; std::uint8_t Gap2[8]; void* Six; };
static_assert(offsetof(Retreat_Sounds_YF,Default)==0x2130);
static_assert(offsetof(Retreat_Sounds_YF,Three)==0x2140);
static_assert(offsetof(Retreat_Sounds_YF,Four)==0x2150);
static_assert(offsetof(Retreat_Sounds_YF,Six)==0x2160);
struct Weapon_State_YF { std::uint8_t Pad[0x20]; std::uint32_t State; };
static_assert(offsetof(Weapon_State_YF,State)==0x20);
struct Weapon_Type_YF { std::uint8_t Pad[0x2150]; void* Sound; };
static_assert(offsetof(Weapon_Type_YF,Sound)==0x2150);
struct Weapon_Object_YF { std::uint8_t Pad[0x50]; std::uint32_t Id; std::uint8_t Gap[0xf4]; Weapon_State_YF* State; std::uint8_t Gap2[0x148]; Weapon_Type_YF* Type; };
static_assert(offsetof(Weapon_Object_YF,Id)==0x50);
static_assert(offsetof(Weapon_Object_YF,State)==0x148);
static_assert(offsetof(Weapon_Object_YF,Type)==0x298);
struct Weapon_Behavior_YF { std::uint8_t Pad[0x28]; Weapon_Object_YF* Object; };
static_assert(offsetof(Weapon_Behavior_YF,Object)==0x28);
template<class Fn> Fn Slot_YF(void* object,std::size_t slot) { return (*static_cast<Fn**>(object))[slot]; }
void Play_Name_YF(const char* name) {
    game_stl::String text; game_stl::Construct_Empty(&text);
    leaf::Assign_String_TA(&text,name,std::strlen(name));
    leaf::Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&text,0.0f,0,0);
    game_stl::Tidy(&text);
}
}
namespace leaf {
bool Restore_Global_Camera_YF(void*,std::uint8_t environment) {
    return Restore_Tactical_Camera_XT(engine::camera::Motion_Field<void,0x0>(),environment);
}
REIMPL_REPLACE(0x14044cd80,leaf::Restore_Global_Camera_YF);
void Play_Owner_Sound_YF(void* owner) {
    if(!owner)return;
    auto* object=static_cast<Sound_Owner_YF*>(Find_Owner_Named_Element_RV(owner));
    if(!object || !object->Sound)return;
    Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),object->Sound,0.0f,0,0);
    const auto now=engine::timing::Clock_Ticks();
    Update_SFX_Events_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),now-engine::timing::Clock_Origin(),*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>(),3);
}
REIMPL_REPLACE(0x1400c5870,leaf::Play_Owner_Sound_YF);
void Play_Notification_Name_YF(const char* name) { Play_Name_YF(name); }
REIMPL_REPLACE(0x140109790,leaf::Play_Notification_Name_YF);
bool Set_Selected_Spline_Point_YF(void* self,const float* point) {return engine::graphics::Set_Selected_Terrain_Track_Point(*static_cast<engine::graphics::Terrain_Spline*>(self),{point[0],point[1],point[2]});}
REIMPL_REPLACE(0x140156190,leaf::Set_Selected_Spline_Point_YF);
void Update_Mode_Components_YF(void* self,float delta) {
    auto* object=static_cast<Effect_Owner_YF*>(self);
    if(object->First)Notify_Enabled_Objects_UB(object->First);
    if(object->Second)Notify_Enabled_Objects_UB(object->Second);
    Update_Modal_Effects_XN(engine::ui::Modal_State(),delta);
    // Signatures from call sites 140362ca2/cbf/cdc/cf9: only rcx defined.
    // 140362cb6/cd3/cf0/d0d: rcx receiver and xmm1 delta; rdx is vtable scratch.
    for(std::size_t slot=32;slot!=36;++slot) {
        void* component=Slot_YF<void*(*)(void*)>(self,slot)(self);
        if(component)Slot_YF<void(*)(void*,float)>(component,7)(component,delta);
    }
}
REIMPL_REPLACE(0x140362c60,leaf::Update_Mode_Components_YF);
void Apply_Difficulty_Event_YF(void* self) {
    auto* event=static_cast<Difficulty_Event_YF*>(self);
    Set_Mode_Difficulty_NS(engine::simulation::Synchronizer_Field<void,0x0>(),event->Tactical,event->Galactic);
    if(!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>()))return;
    auto callback=engine::ui::Speed_Notification_Callback();
    if(!callback)return;
    // Signature from call site 14044d6b3: rcx=self, no other defined argument.
    callback(self);
    if(event->Player!=Current_Pointer_Field_4C(::players::Primary_Field<void>()))Play_Name_YF("GUI_Common_Chat_Receive");
}
REIMPL_REPLACE(0x14044d670,leaf::Apply_Difficulty_Event_YF);
void Request_Space_Retreat_YF(void*,void* object) {
    auto* mode=*engine::modes::Manager_Field<Retreat_Mode_YF*,0x38>();
    // Signature from call site 14030e1cc: rcx only, eax tested.
    if(!mode || Slot_YF<std::int32_t(*)(void*)>(mode,28)(mode)!=2)return;
    const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    mode=*engine::modes::Manager_Field<Retreat_Mode_YF*,0x38>();
    Post_Generic_Story_Trigger_UR(mode->Story,"retreat_clicked");
    mode=*engine::modes::Manager_Field<Retreat_Mode_YF*,0x38>();
    if(!mode->Tactical)return;
    const auto result=Request_Retreat_TE(mode->Tactical,player,1);
    if(result) {
        auto* current=static_cast<Player_YF*>(Current_Pointer(::players::Primary_Field<void>()));
        void* sound=static_cast<Retreat_Sounds_YF*>(current->Type)->Default;
        if(result==3 || result==4 || result==6) {
            current=static_cast<Player_YF*>(Current_Pointer(::players::Primary_Field<void>()));
            auto* sounds=static_cast<Retreat_Sounds_YF*>(current->Type);
            sound=result==3?sounds->Three:result==4?sounds->Four:sounds->Six;
        }
        if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
    }
    // Signature from call site 14030e2dc: rcx, edx=0, r8b=1, xmm3=.5, stack dword=3.
    Slot_YF<void(*)(void*,std::uint32_t,std::uint8_t,float,std::uint32_t)>(object,36)(object,0,1,0.5f,3);
}
REIMPL_REPLACE(0x14030e1b0,leaf::Request_Space_Retreat_YF);
bool Activate_Tactical_Super_Weapon_YF(void* self) {
    if(!Check_Global_Chain_Flags()) {
        Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);return false;
    }
    auto* behavior=static_cast<Weapon_Behavior_YF*>(self);
    const auto state=behavior->Object->State->State;
    std::uint32_t command;
    if(state==0) { if(!Nearest_Other_Faction_Object_QK(self))return false; command=1; }
    else if(state==4)command=2;else return false;
    void* event=game_stl::Game_New(0x50);
    if(event)event=Construct_Tactical_Super_Weapon_Event(event);
    Set_Dword_Pair_SA(event,behavior->Object->Id,command);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    if(auto* sound=behavior->Object->Type->Sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
    return true;
}
REIMPL_REPLACE(0x14042b8d0,leaf::Activate_Tactical_Super_Weapon_YF);
}

#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/core/debug.hpp"
namespace {
struct Reference_Range_YF { void** First;void** Last;void** End; };
struct Selection_YF { std::uint8_t Pad[0x820];void* Current;void* Reference;Reference_Range_YF Objects; };
static_assert(offsetof(Selection_YF,Current)==0x820);
static_assert(offsetof(Selection_YF,Reference)==0x828);
static_assert(offsetof(Selection_YF,Objects)==0x830);
struct Mode_References_YF { std::uint8_t Pad[0x2cc];std::uint8_t Flag;std::uint8_t Gap[0x6b];void* Owner; };
static_assert(offsetof(Mode_References_YF,Flag)==0x2cc);
static_assert(offsetof(Mode_References_YF,Owner)==0x338);
struct Player_Type_Selection_YF { std::uint8_t Pad[0x2280];void* Sound; };
static_assert(offsetof(Player_Type_Selection_YF,Sound)==0x2280);
struct Task_Type_YF { std::uint8_t Pad[0x1470];void* Land_Sound;std::uint8_t Gap[0x38];void* Space_Sound;std::uint8_t Gap2[0x108];void* Speech; };
static_assert(offsetof(Task_Type_YF,Land_Sound)==0x1470);
static_assert(offsetof(Task_Type_YF,Space_Sound)==0x14b0);
static_assert(offsetof(Task_Type_YF,Speech)==0x15c0);
struct Neutralize_Record_YF { std::uint8_t Pad[0x61];std::uint8_t Enabled;std::uint8_t Tail[6]; };
static_assert(sizeof(Neutralize_Record_YF)==0x68);
static_assert(offsetof(Neutralize_Record_YF,Enabled)==0x61);
struct Credits_Player_YF { std::uint8_t Pad[0x70];float Credits; };
static_assert(offsetof(Credits_Player_YF,Credits)==0x70);
struct Sold_Type_YF { std::uint8_t Pad[0x1480];void* Sound; };
static_assert(offsetof(Sold_Type_YF,Sound)==0x1480);
struct Sold_Object_YF { std::uint8_t Pad[0x58];std::int32_t Owner;std::uint8_t Gap[0x23c];Sold_Type_YF* Type; };
static_assert(offsetof(Sold_Object_YF,Owner)==0x58);
static_assert(offsetof(Sold_Object_YF,Type)==0x298);
struct Id_Player_YF { std::uint8_t Pad[0x4c];std::int32_t Id; };
static_assert(offsetof(Id_Player_YF,Id)==0x4c);
struct Ability_Object_YF { void* Vtable;std::uint8_t Pad[0x108];void* Link;std::uint8_t Gap[0x260];std::uint8_t Disabled; };
static_assert(offsetof(Ability_Object_YF,Link)==0x110);
static_assert(offsetof(Ability_Object_YF,Disabled)==0x378);
struct Ability_Selection_YF { std::uint8_t Pad[0x1a10];void* Vector_Vtable;Ability_Object_YF** Objects;std::int32_t Count; };
static_assert(offsetof(Ability_Selection_YF,Vector_Vtable)==0x1a10);
static_assert(offsetof(Ability_Selection_YF,Objects)==0x1a18);
static_assert(offsetof(Ability_Selection_YF,Count)==0x1a20);
struct Named_Object_YF { std::uint8_t Pad[0x298];void* Type; };
static_assert(offsetof(Named_Object_YF,Type)==0x298);
struct Named_Type_YF { std::uint8_t Pad[0xf8];game_stl::String Name; };
static_assert(offsetof(Named_Type_YF,Name)==0xf8);
}
namespace leaf {
void Clear_Selection_References_YF(void* self,std::uint8_t play_sound) {
    auto* selection=static_cast<Selection_YF*>(self);
    if(selection->Current && play_sound==1) {
        auto* player=static_cast<Player_YF*>(Current_Pointer(::players::Primary_Field<void>()));
        if(auto* sound=static_cast<Player_Type_Selection_YF*>(player->Type)->Sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
    }
    selection->Current=nullptr;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signatures from 140034457/51e: rcx only, eax mode; 4af: rcx only, result ignored.
    auto kind=mode?Slot_YF<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    mode=*engine::modes::Manager_Field<void*,0x38>();
    bool clear=false;
    if(kind==1) {
        if(mode) {
            if(selection->Reference) {
                if(auto* owner=static_cast<Mode_References_YF*>(mode)->Owner)Remove_Reference_NT(owner,selection->Reference);
                if(selection->Reference) {Slot_YF<void(*)(void*)>(selection->Reference,1)(selection->Reference);selection->Reference=nullptr;}
            }
            clear=true;
        }
    } else {
        kind=mode?Slot_YF<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
        mode=*engine::modes::Manager_Field<void*,0x38>();clear=kind==2 && mode;
    }
    if(clear) {
        // Signatures from 1400344e6/556: rcx mode; 4f9/569: rcx component, rdx object, r8 vtable scratch.
        for(std::uint32_t i=0;i<static_cast<std::uint64_t>(selection->Objects.Last-selection->Objects.First);++i) {
            auto* component=Slot_YF<void*(*)(void*)>(mode,32)(mode);
            Slot_YF<void(*)(void*,void*)>(component,6)(component,selection->Objects.First[i]);
        }
        Resize_Reference_Vector_TX(&selection->Objects,0,0,0);
        mode=*engine::modes::Manager_Field<void*,0x38>();
    }
    // Original also dereferences a null mode on the early path.
    static_cast<Mode_References_YF*>(mode)->Flag=0;
}
REIMPL_REPLACE(0x1400343e0,leaf::Clear_Selection_References_YF);
bool Remove_Queued_Task_YF(void* self,void* object,std::int32_t category,void* type,void* player,std::int32_t index,std::uint8_t refund) {
    if(!engine::production::Cancel_Order(self,object,category,player,refund==1,
                                         engine::production::Cancel_Target::Slot,type,index))return false;
    auto* task_type=static_cast<Task_Type_YF*>(type);
    if(task_type->Speech) {Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),task_type->Speech);return true;}
    if(Current_Pointer(::players::Primary_Field<void>())!=player)return true;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    if(mode) {
        // Signatures from 140403881/8a3: rcx receiver only, AL compared to 1.
        void* sound;
        if(Slot_YF<std::uint8_t(*)(void*)>(mode,31)(mode)==1)sound=task_type->Land_Sound;
        else { mode=*engine::modes::Manager_Field<void*,0x38>();if(!mode || Slot_YF<std::uint8_t(*)(void*)>(mode,30)(mode)!=1)return true;sound=task_type->Space_Sound; }
        if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
    }
    return true;
}
REIMPL_REPLACE(0x140403770,leaf::Remove_Queued_Task_YF);
void Neutralize_Selected_Hero_YF() {
    if(*reimpl::at<std::int32_t>(0x140a11b6c)==0x3fffff)return;
    game_stl::String name;
    name.Pointer=static_cast<char*>(game_stl::Game_New(32));name.Size=27;name.Capacity=31;
    std::memcpy(name.Pointer,"IDC_NEUTRALIZE_HERO_LISTBOX\000",28);
    auto index=engine::ui::Selected_Named_Listbox_Row_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11b68),&name);
    game_stl::Tidy(&name);
    auto* first=*reimpl::at<Neutralize_Record_YF*>(0x140a620b0);
    auto* last=*reimpl::at<Neutralize_Record_YF*>(0x140a620b8);
    if(index<0 || index>=static_cast<std::int32_t>(last-first))return;
    auto* record=first+index;
    if(record->Enabled) {
        auto* player=static_cast<Credits_Player_YF*>(Current_Pointer(::players::Primary_Field<void>()));
        const auto cost=Sum_Clamped_Float_List_BX(record);
        // COMISS/JBE accepts unordered too.
        if(!(cost>player->Credits)) {
            void* event=game_stl::Game_New(0x158);if(event)event=SpecialAbilityEvent_Construct_QE(event);
            reimpl::original<void(*)(void*,void*,std::int32_t,void*)>(0x1404b5420)(event,record,*reimpl::at<std::int32_t>(0x140a11b6c),*reimpl::at<void*>(0x140a620a8));
            Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);Close_Neutralize_Hero_Dialog();return;
        }
    }
    Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);
}
REIMPL_REPLACE(0x1400d2cf0,leaf::Neutralize_Selected_Hero_YF);
void Sell_Selected_Structure_YF(void* self) {
    if(!self)return;
    auto* object=reinterpret_cast<Sold_Object_YF*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(self),0));
    if(!object)return;
    auto* player=static_cast<Id_Player_YF*>(Current_Pointer(::players::Primary_Field<void>()));
    if(object->Owner!=player->Id)return;
    Play_Name_YF("GUI_Structure_Sold");
    if(object->Type->Sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),object->Type->Sound,0.0f,0,0);
    void* event=game_stl::Game_New(0x50);if(event)event=reimpl::original<void*(*)(void*)>(0x140532690)(event);
    reimpl::original<void(*)(void*,void*)>(0x140532980)(event,object);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    Set_Pointer_Slot_RX(self,nullptr,0);
    leaf::Reset_Command_Counter_AA(engine::ui::Command_Bar_At<void,0x140b27f60>(),0,0);
}
REIMPL_REPLACE(0x1403471d0,leaf::Sell_Selected_Structure_YF);
extern "C" void* Owned_Named_Method_1403471d0() noexcept {return reinterpret_cast<void*>(&leaf::Sell_Selected_Structure_YF);}

void Invoke_Force_Ability_YF(void* self,std::uint32_t ability) {
    auto* selection=static_cast<Ability_Selection_YF*>(self);
    if(ability-1>0x4b || ability!=14 || selection->Count<=0)return;
    auto* object=selection->Objects[0];
    // Signatures from 1402f942e/9494: rcx receiver and edx kind, RAX pointer.
    if(object->Disabled!=0xff) {
        auto* behavior=Slot_YF<void*(*)(void*,std::uint32_t)>(object,2)(object,0x46);
        if(!behavior)return;
        if(!Slot_Value_Nonpositive(behavior,14)) {Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);return;}
    }
    if(Slot_YF<void*(*)(void*,std::uint32_t)>(object,2)(object,0x16)) {
        if(!object->Link)return;object=static_cast<Ability_Object_YF*>(Get_First_Node_Link(object->Link));if(!object)return;
    }
    auto* named=static_cast<Named_Type_YF*>(reinterpret_cast<Named_Object_YF*>(object)->Type);
    Debug_Printf("CommandBarClass::Invoke_Instant_Area_Effect_Force_Whirlwind_Ability - %s (%d)\012",named->Name.c_str(),14);
    void* event=game_stl::Game_New(0x268);if(event)event=Construct_SetUnitAbilityModeEvent_Entry(event,1);
    float position[3]{0,0,0};
    auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    Initialize_Object_Command_BU(event,&selection->Vector_Vtable,14,static_cast<std::uint32_t>(player),position,1,0x3fffff);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
REIMPL_REPLACE(0x1402f93f0,leaf::Invoke_Force_Ability_YF);
}

#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/collision/collision_common.hpp"
namespace {
struct Animation_Type_YF { std::uint8_t Pad[0x1a98];void** First;void** Last; };
static_assert(offsetof(Animation_Type_YF,First)==0x1a98);
static_assert(offsetof(Animation_Type_YF,Last)==0x1aa0);
struct Animation_Override_YF { std::uint8_t Pad[0x20];Animation_Type_YF* Type;std::uint8_t Gap[0x2a4];std::int32_t Enabled; };
static_assert(offsetof(Animation_Override_YF,Type)==0x20);
static_assert(offsetof(Animation_Override_YF,Enabled)==0x2cc);
struct Animation_Object_YF { std::uint8_t Pad[0x78];float Position[3];std::uint8_t Gap[0x7c];Animation_Override_YF* Override;std::uint8_t Gap2[0x198];void* Model;std::uint8_t Gap3[0xf8];std::uint8_t Flags; };
static_assert(offsetof(Animation_Object_YF,Position)==0x78);
static_assert(offsetof(Animation_Object_YF,Override)==0x100);
static_assert(offsetof(Animation_Object_YF,Model)==0x2a0);
static_assert(offsetof(Animation_Object_YF,Flags)==0x3a0);
struct Animation_Request_YF { std::uint8_t Pad[0x1c];float Blend;std::uint8_t Tail[0x10]; };
static_assert(offsetof(Animation_Request_YF,Blend)==0x1c);
static_assert(sizeof(Animation_Request_YF)==0x30);
struct Warning_Player_Type_YF { std::uint8_t Pad[0x6f0];void* Sound; };
static_assert(offsetof(Warning_Player_Type_YF,Sound)==0x6f0);
struct Warning_Player_YF { std::uint8_t Pad[0x4c];std::int32_t Id;std::uint8_t Gap[0x18];Warning_Player_Type_YF* Type;std::uint8_t Gap2[0x348];std::uint32_t Last_Warning; };
static_assert(offsetof(Warning_Player_YF,Id)==0x4c);
static_assert(offsetof(Warning_Player_YF,Type)==0x68);
static_assert(offsetof(Warning_Player_YF,Last_Warning)==0x3b8);
struct Warning_Location_Type_YF { std::uint8_t Pad[0x140];game_stl::WString Name; };
static_assert(offsetof(Warning_Location_Type_YF,Name)==0x140);
struct Warning_Object_YF { std::uint8_t Pad[0x58];std::int32_t Owner;std::uint8_t Gap[0x23c];Warning_Location_Type_YF* Type; };
static_assert(offsetof(Warning_Object_YF,Owner)==0x58);
static_assert(offsetof(Warning_Object_YF,Type)==0x298);
struct Warning_Owner_YF { std::uint8_t Pad[4];std::int32_t Owner; };
static_assert(offsetof(Warning_Owner_YF,Owner)==4);
struct Relations_YF { std::uint8_t Pad[0x370];std::int32_t* Relation; };
static_assert(offsetof(Relations_YF,Relation)==0x370);
struct Path_Request_YF { std::uint32_t Start[3];std::uint32_t Finish[3];std::uint64_t Parameter;std::uint32_t Values[7];std::uint8_t Region,Grid,Flags[4]; };
static_assert(offsetof(Path_Request_YF,Finish)==0xc);
static_assert(offsetof(Path_Request_YF,Parameter)==0x18);
static_assert(offsetof(Path_Request_YF,Values)==0x20);
static_assert(offsetof(Path_Request_YF,Region)==0x3c);
static_assert(offsetof(Path_Request_YF,Grid)==0x3d);
static_assert(offsetof(Path_Request_YF,Flags)==0x3e);
struct Path_State_YF { std::uint8_t Pad[0x20];std::uint32_t Count20;std::uint8_t Gap[0x1c];std::uint32_t Count40;std::uint8_t Gap2[0x1c];std::uint32_t Count60;std::uint8_t Gap3[0x74];std::uint32_t Revision,CountDC;std::uint8_t Gap4[8];std::uint32_t CountE8;std::uint8_t Gap5[0x1c];Path_Request_YF Request;std::uint8_t Gap6[0x10];std::uint32_t Generation;std::uint8_t Initialized;std::uint8_t Gap7[0x1c];std::uint8_t Endpoints; };
static_assert(offsetof(Path_State_YF,Count20)==0x20);
static_assert(offsetof(Path_State_YF,Count40)==0x40);
static_assert(offsetof(Path_State_YF,Count60)==0x60);
static_assert(offsetof(Path_State_YF,Revision)==0xd8);
static_assert(offsetof(Path_State_YF,CountDC)==0xdc);
static_assert(offsetof(Path_State_YF,CountE8)==0xe8);
static_assert(offsetof(Path_State_YF,Request)==0x108);
static_assert(offsetof(Path_State_YF,Generation)==0x160);
static_assert(offsetof(Path_State_YF,Initialized)==0x164);
static_assert(offsetof(Path_State_YF,Endpoints)==0x181);
struct Path_Output_YF { game_stl::Vector<leaf_h::Record52> Records;std::uint8_t More[0x58]; };
static_assert(offsetof(Path_Output_YF,Records)==0);
struct Cursor_State_YF { std::uint8_t Pad[0xec];std::uint8_t EC,ED,EE,EF;std::uint8_t Gap[0x838];std::uint8_t Flags[3]; };
static_assert(offsetof(Cursor_State_YF,EC)==0xec);
static_assert(offsetof(Cursor_State_YF,ED)==0xed);
static_assert(offsetof(Cursor_State_YF,EF)==0xef);
static_assert(offsetof(Cursor_State_YF,Flags)==0x928);
struct Cursor_Object_YF { std::uint8_t Pad[0x38e];std::uint8_t Marker; };
static_assert(offsetof(Cursor_Object_YF,Marker)==0x38e);
}
namespace leaf {
std::uint8_t Change_Object_Animation_YF(void* self,std::int32_t group,std::uint32_t animation,std::uint8_t mode,float duration,float speed,std::int32_t repeats,std::int32_t transition,std::uint8_t force,std::uint8_t events) {
    auto* object=static_cast<Animation_Object_YF*>(self);
    if(!object->Model)return 0;
    if(object->Override && object->Override->Enabled && group!=0x68) {
        bool substitute=false;
        if(statics::Field_If_Attached_Or_Minus_One<0xc4>(static_cast<const std::uint8_t*>(object->Model))==0x68) {
            bool ready=false;
            if(object->Model) {
                Animation_Request_YF request;Init_Record30_Default(&request);
                Copy_Referenced_Member_SF(object->Model,&request);
                auto frame=Gated_Float_Or_Minus1(object->Model);
                auto count=Model_Get_Animation_Frame_Count_LX(object->Model);
                ready=frame>=((static_cast<float>(static_cast<std::int32_t>(count))-2.0f)-request.Blend);
                if(!ready && object->Model)ready=reimpl::original<std::int32_t(*)(void*)>(0x140264800)(object->Model)==2;
                Reset_Animation_Request_OS(&request);
            }
            if(!ready && (group==0 || static_cast<std::uint32_t>(group-5)<2))return 0;
            substitute=ready && (group==0 || group==5);
        } else substitute=group==0 || group==5;
        if(substitute || group==6) { speed=1.0f;group=0x68;repeats=1; }
        else {
            auto* type=object->Override->Type;
            for(auto** it=type->First;it!=type->Last;++it) {
                if(!*it)continue;
                if(reimpl::original<void*(*)(void*,std::int32_t,const void*,const void*,std::int32_t)>(0x14076d388)(*it,0,reimpl::at<void>(0x140a46410),reimpl::at<void>(0x140a46440),0)) {
                    // Signature from 1403a950d: rcx ability, rdx object, r8d=3.
                    Slot_YF<void(*)(void*,void*,std::uint32_t)>(*it,15)(*it,self,3);break;
                }
            }
        }
    }
    if(!force && (object->Flags&8))return 0;
    if(animation==0xffff) {
        auto count=group==-1?0:static_cast<std::int32_t>(Pointer_Range_Count_Of_Field_B0(object->Model,group));
        animation=count<1?0:static_cast<std::uint32_t>(foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,count-1));
    }
    auto rate=[] {return static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());};
    auto result=Set_Model_Animation_State_RO(object->Model,group,animation,mode,duration,speed,rate(),transition);
    if(repeats>0) {
        if(!(object->Flags&8) && object->Model)Set_Animation_Frame_Integer_ML(object->Model,repeats,rate());
        if(events==1 && object->Model) {
            void* model=object->Model;
            // Signature from 1403a95e4: rcx model only, result ignored (AddRef slot).
            Slot_YF<void(*)(void*)>(model,0)(model);
            Dispatch_Animation_Events_XJ(audio::Animation_Field<void,0x0>(),&model,0.0f,static_cast<float>(repeats),object->Position,self);
        }
    }
    object->Flags=static_cast<std::uint8_t>((object->Flags&0xf7)|(force<<3));return result;
}
REIMPL_REPLACE(0x1403a92f0,leaf::Change_Object_Animation_YF);
void Warn_Enemy_Fleet_YF(void* self,void* fleet,void* location,std::uint8_t enabled) {
    auto* player=static_cast<Warning_Player_YF*>(self);
    if(!fleet || !location || !enabled || player->Id!=Current_Pointer_Field_4C(::players::Primary_Field<void>()))return;
    auto now=engine::timing::Clock_Ticks();
    if(now-engine::timing::Clock_Origin()<player->Last_Warning+5000u)return;
    // Signatures from 14028552b/596: rcx receiver, edx kind, RAX pointer.
    void* behavior=Slot_YF<void*(*)(void*,std::uint32_t)>(fleet,2)(fleet,4);
    if(!behavior || All_Collected_Object_Gates_CA(reinterpret_cast<std::uintptr_t>(behavior),fleet)==1)return;
    if(static_cast<Warning_Owner_YF*>(Get_Cached_Owner_Value_KR(location))->Owner!=player->Id)return;
    auto* owner=static_cast<Relations_YF*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<Warning_Object_YF*>(fleet)->Owner));
    if(player->Id==-1 || owner->Relation[player->Id]!=1)return;
    behavior=Slot_YF<void*(*)(void*,std::uint32_t)>(location,2)(location,3);
    if(behavior && !reimpl::original<bool(*)(void*,void*)>(0x1403fa950)(behavior,location))return;
    auto* localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_ENEMY_FLEET_APPROACHING_LOCATION"));
    game_stl::WString text; text.Pointer=nullptr;text.Size=0;text.Capacity=0;
    const auto length=localized->Size;
    if(length<8) {std::memcpy(text.Buffer,localized->c_str(),16);text.Capacity=7;}
    else {
        text.Capacity=(length|7)>0x7ffffffffffffffe?0x7ffffffffffffffe:(length|7);
        text.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&text,text.Capacity+1));
        std::memmove(text.Pointer,localized->c_str(),length*2+2);
    }
    text.Size=length;
    const auto& name=static_cast<Warning_Object_YF*>(location)->Type->Name;
    const auto formatted=Replace_Format_Marker_UQ(&text,&name,0);
    float color[4];auto* rgba=engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,0,0xc1,0x5b,0xff);
    Queue_Text_Message_TI(engine::ui::Command_Bar_At<void,0x140b27f60>(),&text,rgba,1,nullptr);

    if(player->Type->Sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),player->Type->Sound,0.0f,0,0);
    now=engine::timing::Clock_Ticks();player->Last_Warning=now-engine::timing::Clock_Origin();
    if(engine::development::Background() && engine::development::Environment("EAW_FORK_REPLACE_WING")=="1") {
        static unsigned reports=0;
        if(reports<8) {
            ++reports;
            std::fprintf(stderr,"Fork enemy fleet warning: player=%d enemy=%d location=%ls formatted=%u length=%llu sound=%u tick=%u\n",
                player->Id,static_cast<Warning_Object_YF*>(fleet)->Owner,name.c_str(),formatted,
                static_cast<unsigned long long>(text.Size),unsigned(player->Type->Sound!=nullptr),player->Last_Warning);
            std::fflush(stderr);
        }
    }
    game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1402854c0,leaf::Warn_Enemy_Fleet_YF);
std::uint8_t Begin_Path_Query_YF(void* self,const void* input,void* output) {
    auto* state=static_cast<Path_State_YF*>(self);const auto* request=static_cast<const Path_Request_YF*>(input);
    for(int i=0;i<3;++i)state->Request.Start[i]=request->Start[i];
    for(int i=0;i<3;++i)state->Request.Finish[i]=request->Finish[i];
    state->Request.Parameter=request->Parameter;
    for(int i=0;i<7;++i)state->Request.Values[i]=request->Values[i];
    state->Request.Region=request->Region;state->Request.Grid=request->Grid;
    for(int i=0;i<4;++i)state->Request.Flags[i]=request->Flags[i];
    reimpl::original<void(*)(void*)>(0x14054e720)(output);
    if(!state->Initialized)Reset_Grid_Storage_UL(self);
    if(++state->Generation==0) {Reset_Spatial_Index_TY(self);state->Generation=1;}
    ++state->Revision;state->Count20=0;state->Count40=0;state->CountE8=0;state->CountDC=0;state->Count60=0;
    Compute_Grid_Endpoints_OL(self);
    if(state->Endpoints) {
        auto* target=static_cast<Path_Output_YF*>(output);
        std::uint32_t zero[3]{0,0,0};leaf_h::Record52 record;
        auto append=[&](const std::uint32_t* point) {
            auto* value=leaf_h::Construct_Record52(&record,point,zero);
            if(target->Records.Last==target->Records.End)Insert_Record52_SZ(output,target->Records.Last,value);
            else {leaf_h::ToolTipInfo_Assign(reinterpret_cast<leaf_h::ToolTipInfo*>(target->Records.Last),reinterpret_cast<const leaf_h::ToolTipInfo*>(value));++target->Records.Last;}
        };
        append(state->Request.Start);zero[0]=zero[1]=zero[2]=0;append(state->Request.Finish);return 1;
    }
    if(state->Request.Region)return static_cast<std::uint8_t>(Search_Region_Path_XV(self,output));
    if(state->Request.Grid)return Find_Grid_Path_UG(self,output);
    return 0;
}
REIMPL_REPLACE(0x1405a2e00,leaf::Begin_Path_Query_YF);
std::uint32_t Cursor_For_Command_YF(void* self,std::uint32_t command,const float* point,std::uint8_t alternate) {
    auto* state=static_cast<Cursor_State_YF*>(self);
    if(command>34)return 0;if(state->EF==1)return 22;if(state->EC==1)return 23;if(state->ED==1)return 24;
    if(Hit_Test_Command_Position(engine::ui::Command_Bar_At<void,0x140b27f60>(),point,nullptr)==1) {
        if(!state->Flags[0] && !state->Flags[1] && !state->Flags[2]) {auto cursor=Choose_Mouse_Cursor_XW(engine::ui::Command_Bar_At<void,0x140b27f60>());if(cursor!=0xffffffff)return cursor;}
    } else {
        auto cursor=Choose_Mouse_Cursor_XW(engine::ui::Command_Bar_At<void,0x140b27f60>());if(cursor!=0xffffffff)return cursor;
        if(*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc1>()==1)return command==5?35:command==34?51:36;
        if(*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc2>()==1)return (command-6<2)+37;
    }
    auto damaged=[&](float threshold) {
        float position[2]{point[0],point[1]};
        auto* object=static_cast<Cursor_Object_YF*>(Pick_Object_At_Point_SO(self,position,nullptr));
        if(!object || object->Marker==0xff)return false;
        void* target=Hit_Test_Reticle_PO(self,point);if(!target || !(Clamp_Field_28_By_Value(target)<threshold))return false;
        auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());return Byte_6f_Or_Id_Contained_LH(target,player)==0;
    };
    // Jump table at 140038eec decoded from all 35 image-relative dwords.
    switch(command) {
    case 1:case 2:return damaged(0.99f)?52:2;
    case 3:return 30;
    case 4:
        if(reimpl::original<bool(*)()>(0x14020e290)()==1 || *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc4>())return 27;
        if(reimpl::original<bool(*)()>(0x14020e2b0)()==1 || *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc3>())return 16;
        return damaged(1.0f)?52:3;
    case 5:return alternate*2+15;
    case 6:case 7:return 10;
    case 8:return 34;
    case 9:return engine::graphics::Reduced_Graphics()?0:28;
    case 10: {auto* object=reinterpret_cast<leaf_c::FlagNode*>(leaf_c::Global_Table72_Value(0x217));return object && !leaf_c::Has_Flag2_In_Chain(object)?29:0;}
    case 12:return 18;case 13:return 19;case 14:return 20;case 15:return 21;case 16:return 2;case 18:return 3;
    case 19:return 41;case 20:return 42;case 21:return 39;case 22:return 40;case 23:return 43;case 24:return 44;case 25:return 45;case 26:return 46;case 27:return 49;case 28:return 50;case 30:return 32;case 31:return 27;case 32:return 47;case 33:return 48;case 34:return 51;default:return 0;
    }
}
REIMPL_REPLACE(0x140038b60,leaf::Cursor_For_Command_YF);
}

#include "game/leaf/leaf_ih/leaf_api_ih.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/ability/perceptual_evaluator.hpp"
namespace {
struct Bombing_Record_YF { std::uint8_t Enabled,Available;std::uint8_t Pad[2];std::uint32_t Ready_Time;std::uint8_t Gap[0x20];std::uint8_t Active;std::uint8_t Gap2[0xf];void** Units;std::int32_t Count;std::uint8_t Gap3[0xc];void** Targets;std::uint8_t Gap4[0x10];std::uint32_t* Stages;std::uint8_t Tail[8]; };
static_assert(sizeof(Bombing_Record_YF)==0x78);
static_assert(offsetof(Bombing_Record_YF,Enabled)==0);
static_assert(offsetof(Bombing_Record_YF,Available)==1);
static_assert(offsetof(Bombing_Record_YF,Ready_Time)==4);
static_assert(offsetof(Bombing_Record_YF,Active)==0x28);
static_assert(offsetof(Bombing_Record_YF,Units)==0x38);
static_assert(offsetof(Bombing_Record_YF,Count)==0x40);
static_assert(offsetof(Bombing_Record_YF,Targets)==0x50);
static_assert(offsetof(Bombing_Record_YF,Stages)==0x68);
struct Bombing_Manager_YF { std::uint8_t Enabled;std::uint8_t Pad[7];void* Mode;std::uint8_t Gap[0x10];Bombing_Record_YF* Records;std::int32_t Count; };
static_assert(offsetof(Bombing_Manager_YF,Enabled)==0);
static_assert(offsetof(Bombing_Manager_YF,Mode)==8);
static_assert(offsetof(Bombing_Manager_YF,Records)==0x20);
static_assert(offsetof(Bombing_Manager_YF,Count)==0x28);
struct Bombing_Sounds_YF { game_stl::String Name;std::uint8_t Pad[0x1fb0];void* Own;std::uint8_t Gap[8];void* Ally;std::uint8_t Gap2[8];void* Enemy; };
static_assert(offsetof(Bombing_Sounds_YF,Name)==0);
static_assert(offsetof(Bombing_Sounds_YF,Own)==0x1fd0);
static_assert(offsetof(Bombing_Sounds_YF,Ally)==0x1fe0);
static_assert(offsetof(Bombing_Sounds_YF,Enemy)==0x1ff0);
// VisiblePerceptualEvaluatorClass<TacticalPlayerPerceptualEvaluatorClass>,
// RTTI at vtables 1408ced40 / 1408ced90. Member-function record has don't-care padding.
struct Evaluator_YF { void* Vtable;std::uint8_t Pad[0x10];void* Secondary;std::uint8_t Gap[0x68];void* Callback;std::uint32_t Adjustment;std::uint32_t Padding;std::uint64_t Kind;void* Head;std::uint64_t Size; };
static_assert(sizeof(Evaluator_YF)==0xb0);
static_assert(offsetof(Evaluator_YF,Secondary)==0x18);
static_assert(offsetof(Evaluator_YF,Callback)==0x88);
static_assert(offsetof(Evaluator_YF,Adjustment)==0x90);
static_assert(offsetof(Evaluator_YF,Kind)==0x98);
static_assert(offsetof(Evaluator_YF,Head)==0xa0);
static_assert(offsetof(Evaluator_YF,Size)==0xa8);
struct Evaluator_Node_YF { Evaluator_Node_YF* Left;Evaluator_Node_YF* Parent;Evaluator_Node_YF* Right;std::uint16_t Flags;std::uint8_t Tail[0x66]; };
static_assert(sizeof(Evaluator_Node_YF)==0x80);
static_assert(offsetof(Evaluator_Node_YF,Left)==0);
static_assert(offsetof(Evaluator_Node_YF,Parent)==8);
static_assert(offsetof(Evaluator_Node_YF,Right)==0x10);
static_assert(offsetof(Evaluator_Node_YF,Flags)==0x18);
}
namespace leaf {
void Update_Bombing_Runs_YF(void* self,std::uint32_t time) {
    auto* manager=static_cast<Bombing_Manager_YF*>(self);
    if(!manager->Enabled || manager->Count<=0)return;
    auto count=static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);
    if(count<=0 || manager->Count!=count)return;
    void* current=Current_Pointer(::players::Primary_Field<void>());if(!current)return;
    bool played=false;
    for(std::int32_t i=0;i<manager->Count;++i) {
        auto* record=manager->Records+i;if(!record->Enabled)continue;
        if(!record->Active) {
            auto old=record->Available;
            // Signature from 140495ffd: rcx mode, edx player index, RAX object.
            auto* object=Slot_YF<void*(*)(void*,std::int32_t)>(manager->Mode,68)(manager->Mode,i);
            if(object) {
                if(!reimpl::original<bool(*)(void*)>(0x140527550)(object))record->Available=0;
                else if(reimpl::original<bool(*)(void*)>(0x14028af80)(engine::modes::Manager_Field<void,0x0>()) || leaf_f::Has_Kind3_Pointer_Not_Kind1(engine::modes::Manager_Field<leaf_f::KindOwner,0x0>()))record->Available=1;
                else record->Available=record->Ready_Time<=time;
            }
            if(old || record->Available!=1 || played || !Entry_Slot_Active_Entry(self,i))continue;
            auto* player=static_cast<Player_YF*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));if(!player)continue;
            auto* sounds=static_cast<Bombing_Sounds_YF*>(player->Type);
            Debug_Printf("BombingRunManagerClass: Bombing run now available for player %s\012",sounds->Name.c_str());
            if(static_cast<std::int32_t>(time)<=0)continue;
            void* sound;
            if(player==current)sound=sounds->Own;
            else if(Flag_Table_Is_Clear_For_Entry(current,player)==1)sound=sounds->Ally;
            else if(collision::Owners_Related(current,player)==1)sound=sounds->Enemy;
            else continue;
            if(sound) {Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);played=true;}
        } else {
            // Signatures from 140495ec1/ee8/f13/f2b/f5b/f6d:
            // rcx receiver; edx=9 for lookup; rdx target and r8d=0/r9d=0/stack byte=0 for set;
            // rcx only for getters; rdx target,r8d=0 for test; dl=1 for finish.
            for(std::int32_t j=0;j<record->Count;++j) {
                void* unit=record->Units[j];void* behavior=Slot_YF<void*(*)(void*,std::uint32_t)>(unit,2)(unit,9);
                if(!behavior)continue;void* target=record->Targets[j];if(!target)continue;
                if(Slot_YF<void*(*)(void*)>(behavior,29)(behavior)!=target && record->Stages[j]<=1)
                    Slot_YF<void(*)(void*,void*,std::uint32_t,std::uint32_t,std::uint8_t)>(behavior,26)(behavior,target,0,0,0);
                if(record->Stages[j]==0 && Slot_YF<std::int32_t(*)(void*)>(behavior,30)(behavior)==4)record->Stages[j]=1;
                if(record->Stages[j]==1 && !Slot_YF<bool(*)(void*,void*,std::uint32_t)>(behavior,44)(behavior,target,0)) {
                    Slot_YF<void(*)(void*,std::uint8_t)>(behavior,27)(behavior,1);record->Stages[j]=2;
                }
            }
        }
    }
}
REIMPL_REPLACE(0x140495dd0,leaf::Update_Bombing_Runs_YF);
bool Initialize_Tactical_Player_Evaluators_YF(void* self) {
    Initialize_Player_Evaluators_XV(self);
    struct Entry_YF {std::uintptr_t Key,Callback;std::uint64_t Kind;};
    const Entry_YF entries[]{
        {0x140a43e2c,0x140735290,1},{0x140a43e34,0x1407354c0,2},{0x140a43e10,0x1407347bc,1},{0x140a43e30,0x140735e10,0xffffffff},
        {0x140a43c78,0x1407357c0,3},{0x140a43e14,0x1406d4450,2},{0x140a43c7c,0x140735020,3},{0x140a43e18,0x140735030,2},
        {0x140a43e50,0x140734fc0,0},{0x140a43f54,0x1407347c4,0},{0x140a43f58,0x140735ea0,0},{0x140a43f2c,0x140735ef0,0},
        {0x140a43f30,0x1407364d0,0},{0x140a43f80,0x140736320,0},{0x140a43f84,0x140736700,0}
    };
    bool result=false;
    for(const auto& entry:entries) {
        auto* evaluator=engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::TacticalPlayer,entry.Callback,static_cast<std::int32_t>(static_cast<std::uint32_t>(entry.Kind)));
        result=engine::ai::Publish_New_Child_Evaluator(self,static_cast<std::uint32_t>(engine::ai::Perception_Token_Slot(entry.Key)),evaluator);
    }
    return result;
}
REIMPL_REPLACE(0x140736790,leaf::Initialize_Tactical_Player_Evaluators_YF);
}

#include "game/io/file_class.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include <cwchar>
#include <immintrin.h>
namespace {
struct Text_Row_YF { game_stl::WString Text;float Normal[4];float Selected[4];float Position;std::uint32_t Padding;void* Object; };
static_assert(sizeof(Text_Row_YF)==0x50);
static_assert(offsetof(Text_Row_YF,Text)==0);
static_assert(offsetof(Text_Row_YF,Normal)==0x20);
static_assert(offsetof(Text_Row_YF,Selected)==0x30);
static_assert(offsetof(Text_Row_YF,Position)==0x40);
static_assert(offsetof(Text_Row_YF,Object)==0x48);
struct UI_Name_YF {
    game_stl::String Text;
    UI_Name_YF(std::uintptr_t address,std::uint64_t length,std::uint64_t capacity=31) {
        Text.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1));Text.Size=length;Text.Capacity=capacity;
        std::memcpy(Text.Pointer,reimpl::at<void>(address),length);Text.Pointer[length]=0;
    }
    ~UI_Name_YF(){game_stl::Tidy(&Text);}
    const std::string* get()const{return reinterpret_cast<const std::string*>(&Text);}
};
void Init_Row_YF(Text_Row_YF* row) { engine::ui::Construct_Listbox_Column(row); }
void Destroy_Row_YF(Text_Row_YF* row) { engine::ui::Destroy_Listbox_Column(row); }
void Append_Row_YF(game_stl::Vector<Text_Row_YF>* rows,const Text_Row_YF* value) {
    if(rows->Last==rows->End)leaf::Insert_Record80_SU(rows,rows->Last,value);
    else { engine::ui::Copy_Listbox_Column(rows->Last,value);++rows->Last; }
}
void Tidy_Rows_YF(game_stl::Vector<Text_Row_YF>* rows) {
    if(rows->First) {for(auto* row=rows->First;row!=rows->Last;++row)Destroy_Row_YF(row);game_stl::Free_Storage(rows);}
}
void Color_Row_YF(Text_Row_YF* row,std::int32_t color) {
    std::memcpy(row->Normal,engine::graphics::Palette_Color(color),16);
    std::memcpy(row->Selected,engine::graphics::Palette_Color(color),16);
}
void Clear_Control_YF(std::uintptr_t dialog,std::uintptr_t name,std::uint64_t length) {
    UI_Name_YF key(name,length);
    engine::ui::Clear_Named_Listbox_Rows(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(dialog),&key.Text,0);
}
void Add_Rows_YF(std::uintptr_t dialog,std::uintptr_t name,std::uint64_t length,game_stl::Vector<Text_Row_YF>* rows,std::uint32_t index,std::uint32_t sort) {
    UI_Name_YF key(name,length);
    engine::ui::Add_Named_Listbox_Row(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(dialog),&key.Text,rows,index,sort,0,0,nullptr);
}
void Sort_Control_YF(std::uintptr_t dialog,std::uintptr_t name,std::uint64_t length,std::uintptr_t comparator,std::uint8_t update) {
    UI_Name_YF key(name,length);leaf::Sort_Dialog_Control_Preserve_Selection_XV(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(dialog),key.get(),comparator==0x14005d800?reinterpret_cast<void*>(&statics::Compare_Wide_Names_No_Case):reimpl::at<void>(comparator),update);
}
void Control_Action_YF(engine::ui::Named_Control_Action action,std::uintptr_t dialog,std::uintptr_t name,std::uint64_t length) {
    UI_Name_YF key(name,length);action(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(dialog),&key.Text);
}
void Control_Value_YF(engine::ui::Named_Control_Value_Action action,std::uintptr_t dialog,std::uintptr_t name,std::uint64_t length,std::int32_t value) {
    UI_Name_YF key(name,length);action(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(dialog),&key.Text,value);
}
void Copy_Wide_YF(game_stl::WString* out,const game_stl::WString* source) {
    const auto size=source->Size;
    if(size<8) {std::memcpy(out->Buffer,source->c_str(),16);out->Capacity=7;}
    else {out->Capacity=(size|7)>0x7ffffffffffffffe?0x7ffffffffffffffe:(size|7);out->Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(out,out->Capacity+1));std::memmove(out->Pointer,source->c_str(),size*2+2);}
    out->Size=size;
}
void Assign_UTF8_YF(game_stl::WString* target,const char* source) {
    game_stl::String text;game_stl::Construct_Empty(&text);leaf::Assign_String_TA(&text,source,std::strlen(source));
    game_stl::WString wide;leaf::Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&text));
    game_stl::Tidy(target);*target=wide;wide.Size=0;wide.Capacity=7;wide.Buffer[0]=0;
    game_stl::Tidy(&wide);game_stl::Tidy(&text);
}
struct Slice_Entry_YF {void* Type;float Cost,Chance;};
static_assert(sizeof(Slice_Entry_YF)==16);
static_assert(offsetof(Slice_Entry_YF,Type)==0);
static_assert(offsetof(Slice_Entry_YF,Cost)==8);
static_assert(offsetof(Slice_Entry_YF,Chance)==12);
struct Localized_Type_YF {std::uint8_t Pad[0x120];game_stl::String Name;};
static_assert(offsetof(Localized_Type_YF,Name)==0x120);
game_stl::WString Localized_Type_Name_YF(void* type) {
    game_stl::String name;leaf::Copy_String_Construct(&name,&static_cast<Localized_Type_YF*>(type)->Name);
    auto* localized=static_cast<game_stl::WString*>(leaf::Find_Localized_Name_UQ(localization::Master_As<void>(),&name,1));
    game_stl::WString result;Copy_Wide_YF(&result,localized);game_stl::Tidy(&name);return result;
}
struct Buy_Type_YF {std::uint8_t Pad[0x13];std::uint8_t Restricted;std::uint8_t Gap[0x38];std::uint8_t Land,Space;std::uint8_t Gap2[0x29];std::uint8_t Always;};
static_assert(offsetof(Buy_Type_YF,Restricted)==0x13);
static_assert(offsetof(Buy_Type_YF,Land)==0x4c);
static_assert(offsetof(Buy_Type_YF,Space)==0x4d);
static_assert(offsetof(Buy_Type_YF,Always)==0x77);
struct Audition_Event_YF {game_stl::String Name;std::uint8_t Pad[8];std::uint8_t Disabled;std::uint8_t Gap[0x2f];game_stl::Vector<game_stl::String> First,Second,Third;};
static_assert(offsetof(Audition_Event_YF,Name)==0);
static_assert(offsetof(Audition_Event_YF,Disabled)==0x28);
static_assert(offsetof(Audition_Event_YF,First)==0x58);
static_assert(offsetof(Audition_Event_YF,Second)==0x70);
static_assert(offsetof(Audition_Event_YF,Third)==0x88);
}
namespace leaf {
void Populate_Slice_List_YF() {
    Clear_Control_YF(0x140a11f20,0x140817768,17);
    std::uint32_t index=0;
    auto* entry=*reimpl::at<Slice_Entry_YF*>(0x140a62240);
    if(entry!=*reimpl::at<Slice_Entry_YF*>(0x140a62248))do {
        if(entry->Type) {
            game_stl::WString name=Localized_Type_Name_YF(entry->Type);
            char cost[32];Format_Narrow_Unbounded_Flagged_IY(cost,"%g credits",static_cast<double>(entry->Cost));
            Text_Row_YF first,second;Init_Row_YF(&first);Init_Row_YF(&second);
            const float chance=entry->Chance;
            std::int32_t color;
            if(!(chance>=1.0f)) {if(!(chance>=0.6f)) {if(!(chance>=0.4f))color=chance>0.0f?2:9;else color=4;}else color=1;}else color=5;
            float rgba[4];leaf::Copy_Float4(rgba,static_cast<const float*>(engine::graphics::Palette_Color(color)));
            Assign_Wide_Text_TC(&first.Text,name.c_str(),name.Size);first.Position=0;std::memcpy(first.Normal,rgba,16);std::memcpy(first.Selected,rgba,16);
            Assign_UTF8_YF(&second.Text,cost);second.Position=0.7f;
            game_stl::Vector<Text_Row_YF> rows{nullptr,nullptr,nullptr};Append_Row_YF(&rows,&first);Append_Row_YF(&rows,&second);
            Add_Rows_YF(0x140a11f20,0x140817768,17,&rows,index,static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(entry->Chance*1000.0f))));
            Tidy_Rows_YF(&rows);Destroy_Row_YF(&second);Destroy_Row_YF(&first);game_stl::Tidy(&name);
        }
        ++entry;++index;
    }while(entry!=*reimpl::at<Slice_Entry_YF*>(0x140a62248));
    Sort_Control_YF(0x140a11f20,0x140817768,17,0x1400f5fd0,0);
    Control_Value_YF(&engine::ui::Select_Named_Listbox_Row,0x140a11f20,0x140817768,17,0);
}
REIMPL_REPLACE(0x1400f54c0,leaf::Populate_Slice_List_YF);
void Populate_Skirmish_Buy_List_YF() {
    std::int32_t selected;
    {UI_Name_YF key(0x1408172e0,31);selected=engine::ui::Selected_Named_Listbox_Row_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11d88),&key.Text);}
    Clear_Control_YF(0x140a11d88,0x1408172e0,31);
    for(std::int32_t index=0;index<*reimpl::at<std::int32_t>(0x140a11da0);++index) {
        void* type=(*reimpl::at<void**>(0x140a11d98))[index];
        auto cost=static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr));
        if(cost<=0 || List_Contains_Pointer(type,*reimpl::at<void*>(0x140a62220))!=1)continue;
        auto* flags=static_cast<Buy_Type_YF*>(type);auto mode=*reimpl::at<std::uint8_t>(0x140a62211);
        bool show=(mode==1 && flags->Space==1)||(mode==0 && flags->Land==1);
        if(flags->Always)show=true;if(flags->Restricted && !(*engine::modes::Manager_Field<std::uint8_t,0xdc>()&1))show=false;if(!show)continue;
        std::int32_t bought=0;
        const auto bought_count=*reimpl::at<std::int32_t>(0x140a11db8);auto** bought_types=*reimpl::at<void**>(0x140a11db0);
        for(std::int32_t i=0;i<bought_count;++i)if(bought_types[i]==type)++bought;
        game_stl::WString name=Localized_Type_Name_YF(type);game_stl::WString formatted;formatted.Size=0;formatted.Capacity=7;formatted.Buffer[0]=0;
        game_stl::Vector<Text_Row_YF> rows{nullptr,nullptr,nullptr};wchar_t buffer[128];
        Format_Wide_Counted_IY(buffer,128,L"%s",name.c_str());Assign_Wide_Text_TC(&formatted,buffer,std::wcslen(buffer));
        Text_Row_YF row;Init_Row_YF(&row);Assign_Wide_Text_TC(&row.Text,formatted.c_str(),formatted.Size);row.Position=0;
        Color_Row_YF(&row,bought?5:cost>*reimpl::at<std::int32_t>(0x140a62218)?9:1);Append_Row_YF(&rows,&row);
        if(bought>0) {
            Format_Wide_Counted_IY(buffer,128,L"x %d",bought);Assign_Wide_Text_TC(&formatted,buffer,std::wcslen(buffer));
            Text_Row_YF quantity;Init_Row_YF(&quantity);Assign_Wide_Text_TC(&quantity.Text,formatted.c_str(),formatted.Size);quantity.Position=0.5f;Color_Row_YF(&quantity,5);Append_Row_YF(&rows,&quantity);Destroy_Row_YF(&quantity);
        }
        Format_Localized_Integer_TG(cost,&formatted);Assign_Wide_Text_TC(&row.Text,formatted.c_str(),formatted.Size);row.Position=0.85f;
        if(bought)Color_Row_YF(&row,5);
        else {std::memcpy(row.Selected,engine::graphics::Palette_Color(cost>*reimpl::at<std::int32_t>(0x140a62218)?9:4),16);std::memcpy(row.Normal,row.Selected,16);}
        Append_Row_YF(&rows,&row);Add_Rows_YF(0x140a11d88,0x1408172e0,31,&rows,static_cast<std::uint32_t>(index),static_cast<std::uint32_t>(cost));
        Destroy_Row_YF(&row);game_stl::Tidy(&formatted);Tidy_Rows_YF(&rows);game_stl::Tidy(&name);
    }
    Sort_Control_YF(0x140a11d88,0x1408172e0,31,0x1400f0e80,1);
    if(selected!=-1)Control_Value_YF(&engine::ui::Select_Named_Listbox_Id,0x140a11d88,0x1408172e0,31,selected);
}
REIMPL_REPLACE(0x1400ef9f0,leaf::Populate_Skirmish_Buy_List_YF);
void Populate_Sound_Audition_List_YF() {
    Clear_Control_YF(0x140a10b98,0x140802b98,18);
    auto count=static_cast<std::int32_t>(foundation::Pointer_Vector_50_Size(audio::Primary_Sound_Manager_Field<void,0x0>()));
    for(std::int32_t index=0;index<count;++index) {
        auto* event=static_cast<Audition_Event_YF*>(foundation::Pointer_Vector_50_Element(audio::Primary_Sound_Manager_Field<void,0x0>(),static_cast<std::uint32_t>(index)));if(event->Disabled)continue;
        auto samples=[&] {return static_cast<std::int32_t>(event->Second.size())+static_cast<std::int32_t>(event->First.size())+static_cast<std::int32_t>(event->Third.size());};
        bool missing=samples()<1;
        auto check=[&](game_stl::Vector<game_stl::String>* names) {
            for(std::int32_t i=0;i<static_cast<std::int32_t>(names->size());++i) {
                char path[128];std::strcpy(path,names->First[i].c_str());
                audio::Localize_Audition_Name(path,localization::Current_As<std::int32_t>());
                FileClass file(path);if(file.FileClass::Open(0,false)==1)file.FileClass::Close();else missing=true;
            }
        };
        check(&event->Second);check(&event->First);check(&event->Third);
        game_stl::Vector<Text_Row_YF> rows{nullptr,nullptr,nullptr};Text_Row_YF name;Init_Row_YF(&name);
        game_stl::String copied;Copy_String_Construct(&copied,&event->Name);
        game_stl::WString wide;Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&copied));game_stl::Tidy(&name.Text);name.Text=wide;wide.Size=0;wide.Capacity=7;wide.Buffer[0]=0;game_stl::Tidy(&wide);
        name.Position=0;if(missing)Color_Row_YF(&name,10);Append_Row_YF(&rows,&name);
        char sample_text[128];Format_Narrow_Unbounded_Flagged_IY(sample_text,"%d sample",samples());if(samples()!=1)std::strcat(sample_text,"s");
        Text_Row_YF sample;Init_Row_YF(&sample);Assign_UTF8_YF(&sample.Text,sample_text);sample.Position=0.8f;if(missing)Color_Row_YF(&sample,10);Append_Row_YF(&rows,&sample);
        Add_Rows_YF(0x140a10b98,0x140802b98,18,&rows,static_cast<std::uint32_t>(index),0);
        Destroy_Row_YF(&sample);game_stl::Tidy(&copied);Destroy_Row_YF(&name);Tidy_Rows_YF(&rows);
    }
    Sort_Control_YF(0x140a10b98,0x140802b98,18,0x14005d800,0);
    Control_Action_YF(&engine::ui::Refresh_Named_Listbox,0x140a10b98,0x140802b98,18);
}
REIMPL_REPLACE(0x140059a80,leaf::Populate_Sound_Audition_List_YF);
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
namespace {
// Internet player and reinforcement records; original names unknown.
struct Chat_Player_YF {game_stl::WString Name;std::uint8_t Gap[0x70];std::int32_t Color;std::uint8_t Gap2[0x24];std::int32_t Hidden;};
static_assert(offsetof(Chat_Player_YF,Name)==0);
static_assert(offsetof(Chat_Player_YF,Color)==0x90);
static_assert(offsetof(Chat_Player_YF,Hidden)==0xb8);
struct Reinforcement_Battle_YF {std::uint8_t Pad[0x40];std::uint8_t Players[0x40];void* Invader;};
static_assert(offsetof(Reinforcement_Battle_YF,Players)==0x40);
static_assert(offsetof(Reinforcement_Battle_YF,Invader)==0x80);
struct Reinforcement_Insert_Result_YF {void* Node;std::uint8_t Inserted;std::uint8_t Padding[7];};
static_assert(sizeof(Reinforcement_Insert_Result_YF)==16);
static_assert(offsetof(Reinforcement_Insert_Result_YF,Node)==0);
static_assert(offsetof(Reinforcement_Insert_Result_YF,Inserted)==8);
struct Reinforcement_Ids_YF {std::uint8_t Pad[0x20];std::uint32_t* Values;std::int32_t Count;};
static_assert(offsetof(Reinforcement_Ids_YF,Values)==0x20);
static_assert(offsetof(Reinforcement_Ids_YF,Count)==0x28);
struct Reinforcement_Object_YF {std::uint8_t Pad[0x58];std::int32_t Owner;std::uint8_t Gap[0x23c];void* Type;std::uint8_t Gap2[0x97];std::uint8_t Squad;};
static_assert(offsetof(Reinforcement_Object_YF,Owner)==0x58);
static_assert(offsetof(Reinforcement_Object_YF,Type)==0x298);
static_assert(offsetof(Reinforcement_Object_YF,Squad)==0x337);
struct Reinforcement_Type_YF {std::uint8_t Pad[0x2d];std::uint8_t Hidden;};
static_assert(offsetof(Reinforcement_Type_YF,Hidden)==0x2d);
struct Reinforcement_Squad_YF {void* Vtable;Reinforcement_Object_YF** Values;std::int32_t Count;};
static_assert(offsetof(Reinforcement_Squad_YF,Values)==8);
static_assert(offsetof(Reinforcement_Squad_YF,Count)==0x10);
struct Reinforcement_Sound_YF {std::uint8_t Pad[0x2250];void* Event;};
static_assert(offsetof(Reinforcement_Sound_YF,Event)==0x2250);
}
namespace leaf {
void Receive_LAN_Chat_YF(void* player,const void* message) {
    auto* sender=static_cast<Chat_Player_YF*>(player);if(!sender || sender->Hidden!=0)return;
    wchar_t buffer[1024];std::wcscpy(buffer,sender->Name.c_str());std::wcscat(buffer,reimpl::at<const wchar_t>(0x1408008b4));std::wcscat(buffer,static_cast<const game_stl::WString*>(message)->c_str());
    game_stl::WString text;text.Size=0;text.Capacity=7;text.Buffer[0]=0;Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer));
    game_stl::Vector<game_stl::WString> lines{nullptr,nullptr,nullptr};
    {UI_Name_YF key(0x140815150,17);Wrap_Gadget_Text_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a116b0),key.get(),reinterpret_cast<const std::wstring*>(&text),reinterpret_cast<std::vector<std::wstring>*>(&lines));}
    if(lines.size()!=0) {
        float color[4];auto* source=static_cast<const float*>(players::Lookup_Color(sender->Color));
        leaf::Copy_Float4(color,source);
        for(auto* line=lines.First;line!=lines.Last;++line) {
            UI_Name_YF key(0x140815150,17);auto index=(*reimpl::at<std::uint32_t>(0x140a61f24))++;
            Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a116b0),key.get(),line,index,color,color,0,0,1,0);
        }
        if(Get_Local_Player_Locked_BQ(engine::net::Broadcaster_Field<void>(0x0))!=player) {UI_Name_YF sound(0x140800300,23);Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&sound.Text,0.0f,0,0);}

    }
    if(lines.First){for(auto* line=lines.First;line!=lines.Last;++line)game_stl::Tidy(line);game_stl::Free_Storage(&lines);}game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1400b3360,leaf::Receive_LAN_Chat_YF);
void Show_Reinforcement_Dialog_YF() {
    if(*reimpl::at<std::uint8_t>(0x140a62150)==1)return;
    auto mode=[] {return *engine::modes::Manager_Field<Retreat_Mode_YF*,0x38>();};
    if(::collision::Session_Has_Owner(mode()->Tactical)==1)return;
    auto* battle=static_cast<Reinforcement_Battle_YF*>(Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0x0>(),mode()));if(!battle)return;
    auto* invader=static_cast<Reinforcement_Object_YF*>(battle->Invader);
    auto owner=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    Reinforcement_Insert_Result_YF result;auto* inserted=static_cast<Reinforcement_Insert_Result_YF*>(Insert_Persistent_Units_QP(battle->Players,&result,&owner));auto* ids=static_cast<Reinforcement_Ids_YF*>(inserted->Node);
    if(ids->Count<=0)return;std::int32_t first=0;while(first<ids->Count && ids->Values[first]==0x3fffff)++first;if(first==ids->Count)return;
    auto find=[&](std::uint32_t id){return reimpl::original<Reinforcement_Object_YF*(*)(void*,void*,std::uint32_t)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),mode(),id);};
    auto* object=find(ids->Values[first]);if(object && Current_Pointer_Field_4C(::players::Primary_Field<void>())!=object->Owner)return;
    {UI_Name_YF key(0x1408168a0,24);*reimpl::at<std::uint32_t>(0x140a11bc0)=Create_Named_Dialog_UZ(engine::ui::Primary_GUI_Field<void,0>(),&key.Text,reimpl::at<void>(0x1400dc0e0),0,1,1.0f,1);}
    float warning[4],normal[4];leaf::Copy_Float4(warning,static_cast<const float*>(engine::graphics::Palette_Color(9)));
    ::Float4_Set_One(normal);
    if(Current_Pointer(::players::Primary_Field<void>()) && static_cast<Player_YF*>(Current_Pointer(::players::Primary_Field<void>()))->Type) {
        auto* current=static_cast<Player_YF*>(Current_Pointer(::players::Primary_Field<void>()));std::memcpy(normal,Select_Field_By_Current(current->Type,0),16);
    }
    std::memcpy(normal,engine::graphics::Palette_Color(1),16);
    for(std::int32_t i=0;i<ids->Count;++i) {
        if(ids->Values[i]==0x3fffff)continue;object=find(ids->Values[i]);if(!object || !object->Type || static_cast<Reinforcement_Type_YF*>(object->Type)->Hidden)continue;
        bool hidden=false;
        if(object->Squad!=0xff) {
            auto* squad=static_cast<Reinforcement_Squad_YF*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object))));
            if(squad){const auto count=squad->Count;for(std::int32_t j=0;j<count;++j)if(static_cast<Reinforcement_Type_YF*>(squad->Values[j]->Type)->Hidden){hidden=true;break;}}
        }
        if(hidden)continue;
        bool warn=invader && Flags_Mask_Test_Or_Call_810(invader->Type,GameObject_Get_Effective_Type_OV(object))==1;
        UI_Name_YF key(0x140804800,24);void* name=Get_Display_Name_TX(object);float* color=warn?warning:normal;
        Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11bc0),key.get(),name,static_cast<std::uint32_t>(i),color,color,0,0,0,0);
    }
    Control_Action_YF(&engine::ui::Refresh_Named_Listbox,0x140a11bc0,0x140804800,24);
    auto* current=static_cast<Player_YF*>(Current_Pointer(::players::Primary_Field<void>()));void* sound=static_cast<Reinforcement_Sound_YF*>(current->Type)->Event;
    if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
    *reimpl::at<std::uint8_t>(0x140a62150)=1;
}
REIMPL_REPLACE(0x1400dbab0,leaf::Show_Reinforcement_Dialog_YF);
}

namespace leaf {
void Handle_Button_Event_YF(void* self,const std::int32_t* event) {
    engine::ui::Handle_Pushbutton_Event(self,event);
}
REIMPL_REPLACE(0x1401ef5d0,leaf::Handle_Button_Event_YF);
}
