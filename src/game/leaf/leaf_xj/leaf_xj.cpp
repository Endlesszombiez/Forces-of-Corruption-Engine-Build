#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_fb/leaf_api_fb.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/music_database.hpp"
#include "game/render/surface_fx_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/foundation/random_state.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_xj.hpp"
#include "core/hook.hpp"
#include "game/foundation/root_class.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kc/leaf_api_kc.hpp"
#include "game/collision/collision_common.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// Original names unknown unless noted. Fields follow the accesses in this group's disassembly.
struct Vec3_XJ { float X, Y, Z; };
static_assert(sizeof(Vec3_XJ)==12);
struct Sound_XJ {
    game_stl::String Name;
    std::uint8_t Pad20[9];
    std::uint8_t Is3D, Is2D;
    std::uint8_t Pad2b[0x91];
    float FadeIn, FadeOut;
    std::uint8_t Padc4[0x1c];
    std::uint8_t RemovePrevious;
};
static_assert(offsetof(Sound_XJ,Name)==0);
static_assert(offsetof(Sound_XJ,Is3D)==0x29);
static_assert(offsetof(Sound_XJ,Is2D)==0x2a);
static_assert(offsetof(Sound_XJ,FadeIn)==0xbc);
static_assert(offsetof(Sound_XJ,FadeOut)==0xc0);
static_assert(offsetof(Sound_XJ,RemovePrevious)==0xe0);
struct Type_XJ {
    std::uint8_t Pad00[0xf8]; game_stl::String Name;
    std::uint8_t Pad118[0xeb8];
    void* EscortSound; std::uint8_t Padfd8[8];
    void* ActionSound; std::uint8_t Padfe8[8];
    void* StopSound; std::uint8_t Padff8[0x48];
    void* GroupSound; std::uint8_t Pad1048[0x18];
    void* ReplySound; std::uint8_t Pad1068[0x398];
    Sound_XJ* IdleSound; std::uint8_t Pad1408[0x118];
    void* MovementSound;
};
static_assert(offsetof(Type_XJ,Name)==0xf8);
static_assert(offsetof(Type_XJ,EscortSound)==0xfd0);
static_assert(offsetof(Type_XJ,ActionSound)==0xfe0);
static_assert(offsetof(Type_XJ,StopSound)==0xff0);
static_assert(offsetof(Type_XJ,GroupSound)==0x1040);
static_assert(offsetof(Type_XJ,ReplySound)==0x1060);
static_assert(offsetof(Type_XJ,IdleSound)==0x1400);
static_assert(offsetof(Type_XJ,MovementSound)==0x1520);
struct Object_XJ {
    void** Vtable; std::uint8_t Pad08[0x48];
    std::uint32_t Id; std::uint8_t Pad54[4]; std::int32_t Owner;
    std::uint8_t Pad5c[0x1c]; Vec3_XJ Position, Angles;
    std::uint8_t Pad90[0x18]; void* Movement;
    std::uint8_t Padb0[0x60]; void* Team;
    std::uint8_t Pad118[0x48]; void* Teleport; void* FadeTeleport;
    std::uint8_t Pad170[0x128]; Type_XJ* Type;
    std::uint8_t Pad2a0[0x10]; Object_XJ* Linked;
    std::uint8_t Pad2b8[0x28]; Object_XJ* Parent;
    std::uint8_t Pad2e8[0x4b]; std::uint8_t SelectMarker;
    std::uint8_t Pad334[2]; std::uint8_t Marker336, Marker337;
    std::uint8_t Pad338[0x10]; std::uint8_t TeamMarker;
    std::uint8_t Pad349[0x57]; std::uint8_t Flags;
    std::uint8_t Pad3a1[0x15]; std::uint8_t IdlePlaying;
    std::uint8_t Pad3b7[2]; std::uint8_t AudioDisabled;
};
#define CHECK_XJ(t,f,o) static_assert(offsetof(t,f)==o)
CHECK_XJ(Object_XJ,Vtable,0); CHECK_XJ(Object_XJ,Id,0x50); CHECK_XJ(Object_XJ,Owner,0x58);
CHECK_XJ(Object_XJ,Position,0x78); CHECK_XJ(Object_XJ,Angles,0x84); CHECK_XJ(Object_XJ,Movement,0xa8);
CHECK_XJ(Object_XJ,Team,0x110); CHECK_XJ(Object_XJ,Teleport,0x160); CHECK_XJ(Object_XJ,FadeTeleport,0x168);
CHECK_XJ(Object_XJ,Type,0x298); CHECK_XJ(Object_XJ,Linked,0x2b0); CHECK_XJ(Object_XJ,Parent,0x2e0);
CHECK_XJ(Object_XJ,SelectMarker,0x333); CHECK_XJ(Object_XJ,Marker336,0x336); CHECK_XJ(Object_XJ,Marker337,0x337);
CHECK_XJ(Object_XJ,TeamMarker,0x348); CHECK_XJ(Object_XJ,Flags,0x3a0); CHECK_XJ(Object_XJ,IdlePlaying,0x3b6); CHECK_XJ(Object_XJ,AudioDisabled,0x3b9);
template<class T> struct Dynamic_XJ { void* Vtable; T* Data; std::int32_t Count; std::uint32_t Capacity; };
CHECK_XJ(Dynamic_XJ<void*>,Data,8); CHECK_XJ(Dynamic_XJ<void*>,Count,0x10); CHECK_XJ(Dynamic_XJ<void*>,Capacity,0x14);
static_assert(sizeof(Dynamic_XJ<void*>)==0x18);
struct Selection_XJ { std::uint8_t Pad00[0x40]; Dynamic_XJ<Object_XJ*> Objects; std::uint8_t Pad58[0x9c]; float DragX,DragY; };
CHECK_XJ(Selection_XJ,Objects,0x40); CHECK_XJ(Selection_XJ,DragX,0xf4); CHECK_XJ(Selection_XJ,DragY,0xf8);
struct Mode_XJ { void** Vtable; std::uint8_t Pad08[0x10]; void* Registry; std::uint8_t Pad20[0x10]; void* Session; std::uint8_t Pad38[0x58]; void* QueryContext; std::uint8_t Pad98[8]; std::uint8_t Story[1]; };
CHECK_XJ(Mode_XJ,Vtable,0); CHECK_XJ(Mode_XJ,Registry,0x18); CHECK_XJ(Mode_XJ,Session,0x30); CHECK_XJ(Mode_XJ,QueryContext,0x90); CHECK_XJ(Mode_XJ,Story,0xa0);
struct CommandData_XJ { std::uint8_t Pad00[0x20]; std::uint32_t Id; std::uint8_t Pad24[0x24]; std::uint32_t SoundIndex; };
CHECK_XJ(CommandData_XJ,Id,0x20); CHECK_XJ(CommandData_XJ,SoundIndex,0x48);
struct Command_XJ { std::uint8_t Pad00[0x20]; CommandData_XJ* Data; };
CHECK_XJ(Command_XJ,Data,0x20);
Mode_XJ* Get_Mode_XJ() { return *engine::modes::Manager_Field<Mode_XJ*,0x38>(); }
void* Sound_Manager_XJ() { return audio::Primary_Sound_Manager_Field<void,0x0>(); }
template<class Fn> Fn Slot_XJ(void* object,std::size_t slot) { return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]); }
Object_XJ* Selected_XJ(void* self) { return static_cast<Object_XJ*>(leaf::Select_Minimum_Ranked_OK(self,1)); }
void Play_XJ(void* sound,Object_XJ* object) { leaf::Play_Object_SFX_XJ(Sound_Manager_XJ(),sound,object,0.0f,0); }
bool In_Session_XJ(Object_XJ* object) { auto* mode=Get_Mode_XJ(); return mode->Session && collision::Session_Contains_Object_Id(mode->Session,static_cast<std::int32_t>(object->Id)); }
void Play_Select_XJ(void* self) {
    auto* object=Selected_XJ(self);
    if(!object || !Get_Mode_XJ() || In_Session_XJ(object)) return;
    if(void* sound=leaf::Select_Type_Sound_CI_Variant(object->Type,object)) Play_XJ(sound,object);
}
void* Command_Sound_XJ(Object_XJ* object,void* command) {
    if(!command) return nullptr;
    return reinterpret_cast<void*>(reimpl::original<std::uint64_t(*)(void*,std::uint32_t)>(0x140373800)(object->Type,static_cast<Command_XJ*>(command)->Data->SoundIndex));
}
// Duplicate check uses the count captured before the loop, as in both selection routines.
bool Append_Unique_XJ(Selection_XJ* self,Object_XJ* object) {
    auto& v=self->Objects;
    if(v.Data) for(std::int32_t i=0,n=v.Count;i<n;++i) if(v.Data[i]==object) return false;
    const auto cap=static_cast<std::int32_t>(v.Capacity<<1)>>1;
    if(v.Count>=cap) leaf::Resize_Pointer_Vector_BV(&v,static_cast<std::uint32_t>(cap)+static_cast<std::uint32_t>(cap/10<10?10:cap/10),0,1);
    v.Data[v.Count]=object; ++v.Count; return true;
}
void Post_Selection_XJ(Selection_XJ* self) {
    void* memory=game_stl::Game_New(0x248);
    void* event=memory?leaf::Construct_Select_Event_TA(memory):nullptr;
    leaf::Collect_Unique_Object_Ids(event,&self->Objects);
    leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
}

namespace leaf {
std::int32_t Play_Object_SFX_XJ(void* self,void* event,void* attached,float volume,std::uint8_t force) {
    if(!event) return 0;
    auto* sound=static_cast<Sound_XJ*>(event);
    if(sound->RemovePrevious==1) Remove_Object_Sfx_UA(self,attached);
    // Original rsp+0x40..0x4f is unwritten. Deliberately preserve its uninitialized position.
    struct Position_Local_XJ { float Value[3]; std::uint32_t Padding; } position;
    if(sound->Is3D==1) return Start_SFX_Event_XA(self,event,3,position.Value,attached,nullptr,volume,force);
    if(sound->Is2D==1) return Start_SFX_Event_XA(self,event,1,position.Value,attached,nullptr,volume,force);
    Debug_Printf("ERROR: SFXEvent '%s' not 2D or 3D specified, object = %s\012",sound->Name.c_str(),static_cast<Object_XJ*>(attached)->Type->Name.c_str());
    return -1;
}
REIMPL_REPLACE(0x1402d5320,leaf::Play_Object_SFX_XJ);

// No direct callers/xrefs; signatures follow the bodies. A missing event leaves
// the selected object in RAX; the call path zero-extends the 32-bit sound id.
std::uintptr_t Play_Stop_Selection_SFX_XJ(void* self) {
    auto* object=Selected_XJ(self); if(!object) return 0;
    void* sound=object->Type->StopSound;
    if(!sound) return reinterpret_cast<std::uintptr_t>(object);
    return static_cast<std::uint32_t>(Play_Object_SFX_XJ(Sound_Manager_XJ(),sound,object,0,0));
}
REIMPL_REPLACE(0x1400447a0,leaf::Play_Stop_Selection_SFX_XJ);
std::uintptr_t Play_Escort_Selection_SFX_XJ(void* self) {
    auto* object=Selected_XJ(self); if(!object) return 0;
    void* sound=object->Type->EscortSound; if(!sound) return reinterpret_cast<std::uintptr_t>(object);
    return static_cast<std::uint32_t>(Play_Object_SFX_XJ(Sound_Manager_XJ(),sound,object,0,0));
}
REIMPL_REPLACE(0x1400447f0,leaf::Play_Escort_Selection_SFX_XJ);
std::uintptr_t Play_Action_Selection_SFX_XJ(void* self) {
    auto* object=Selected_XJ(self); if(!object) return 0;
    void* sound=object->Type->ActionSound; if(!sound) return reinterpret_cast<std::uintptr_t>(object);
    return static_cast<std::uint32_t>(Play_Object_SFX_XJ(Sound_Manager_XJ(),sound,object,0,0));
}
REIMPL_REPLACE(0x140044840,leaf::Play_Action_Selection_SFX_XJ);

std::uintptr_t Play_Target_Command_SFX_XJ(void*,void* object_ptr,void* target_ptr,void* command) {
    auto* object=static_cast<Object_XJ*>(object_ptr); auto* target=static_cast<Object_XJ*>(target_ptr);
    if(!object || !target) return 0;
    const auto owner=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    if(object->Owner!=owner) return static_cast<std::uint32_t>(owner);
    void* sound=Command_Sound_XJ(object,command);
    if(!sound) sound=Select_Override_Sound_CQ(object->Type,target->Type,object);
    if(!sound) sound=Select_Type_Sound_CI(object->Type,object);
    if(sound) return static_cast<std::uint32_t>(Play_Object_SFX_XJ(Sound_Manager_XJ(),sound,object,0,0));
    return 0;
}
REIMPL_REPLACE(0x140044cd0,leaf::Play_Target_Command_SFX_XJ);

void Play_Selection_Command_SFX_XJ(void* self_ptr,void* target_ptr,void* command,void* selected) {
    auto* self=static_cast<Selection_XJ*>(self_ptr); auto* object=static_cast<Object_XJ*>(selected);
    auto* target=static_cast<Object_XJ*>(target_ptr);
    if(!object) object=Selected_XJ(self);
    if(!object) return;
    void* sound=Command_Sound_XJ(object,command);
    if(!sound) {
        std::int32_t independent=0;
        for(std::int32_t i=0,n=self->Objects.Count;i<n;++i) {
            auto* item=self->Objects.Data[i];
            if(item->TeamMarker==0xff && item->Marker336==0xff && item->Marker337==0xff) ++independent;
        }
        if(independent>1) sound=object->Type->GroupSound;
        if(!sound && target) sound=Select_Override_Sound_CQ(object->Type,target->Type,object);
        if(!sound) sound=Select_Type_Sound_CI(object->Type,object);
        if(!sound) return;
    }
    const auto id=Play_Object_SFX_XJ(Sound_Manager_XJ(),sound,object,0,0);
    const auto count=self->Objects.Count;
    if(id==-1 || count==0 || (count==1 && self->Objects.Data[0]==object)) return;
    Object_XJ* reply; std::int32_t attempts=0;
    do {
        const auto index=foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(),0,count-1);
        reply=self->Objects.Data[index];
        if(reply==object && ++attempts>50) return;
    } while(!reply || reply==object);
    if(reply->Type!=object->Type && !Has_Unit_Ability_VO(reply,0x2e) && reply->Type->ReplySound)
        Set_Notification_Target(Sound_Manager_XJ(),id,reply->Type->ReplySound,reply);
}
REIMPL_REPLACE(0x140044590,leaf::Play_Selection_Command_SFX_XJ);

void Select_Control_Group_XJ(void* self_ptr,std::int32_t group) {
    auto* self=static_cast<Selection_XJ*>(self_ptr);
    void* memory=game_stl::Game_New(0x50);
    void* event=memory?reimpl::original<void*(*)(void*)>(0x140436060)(memory):nullptr;
    Set_Options_RW(event,static_cast<std::uint32_t>(group),1,1);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    auto* owner=static_cast<Dynamic_XJ<std::uint32_t>*>(Current_Pointer(::players::Primary_Field<void>()));
    if(!owner) return;
    auto& ids=owner[static_cast<std::int64_t>(group)+6]; bool added=false;
    for(std::int32_t i=0;i<ids.Count;++i) {
        auto* object=static_cast<Object_XJ*>(collision::Find_Object_By_Id(Get_Mode_XJ()->Registry,ids.Data[i]));
        if(object && Append_Unique_XJ(self,object)) added=true;
    }
    Post_Selection_XJ(self);
    if(added) Play_Select_XJ(self);
}
REIMPL_REPLACE(0x140033b30,leaf::Select_Control_Group_XJ);

bool Drag_Select_Objects_XJ(void* self_ptr,const float* point,std::uint8_t additive,std::uint8_t audio) {
    auto* self=static_cast<Selection_XJ*>(self_ptr);
    float low[2]={point[0]>self->DragX?self->DragX:point[0], point[1]>self->DragY?self->DragY:point[1]};
    float high[2]={self->DragX>point[0]?self->DragX:point[0], self->DragY>point[1]?self->DragY:point[1]};
    Collect_Selection_Rect_SL(engine::ui::Command_Bar_At<void,0x140b27f60>(),&self->Objects,low,high);
    low[0]/=static_cast<float>(Read_First_Of_Zeroed_Pair()); high[0]/=static_cast<float>(Read_First_Of_Zeroed_Pair());
    low[1]/=static_cast<float>(Read_Second_Of_Zeroed_Pair()); high[1]/=static_cast<float>(Read_Second_Of_Zeroed_Pair());
    auto* mode=Get_Mode_XJ();
    // signature from call site 0x14003a425: RCX=mode, RAX pointer; other volatile registers undefined.
    void* query=Slot_XJ<void*(*)(void*)>(mode,32)(mode);
    float high_copy[2]={high[0],high[1]},low_copy[2]={low[0],low[1]};
    // signature from call site 0x14003a463: RCX=query, RDX/R8=two float pairs,
    // R9=context, stack argument 5=filter callback. RAX is a dynamic-vector pointer.
    using Filter = std::uint8_t (*)(void*);
    using RectangleQuery = void* (*)(void*,const float*,const float*,void*,Filter);
    const auto enabled = +[](void* model) -> std::uint8_t {
        return leaf::Is_Lookup_Object_Enabled_RC(model,0,0,0);
    };
    auto* results=static_cast<Dynamic_XJ<void*>*>(Slot_XJ<RectangleQuery>(query,14)(
        query,low_copy,high_copy,mode->QueryContext,enabled));
    bool added=false;
    for(std::int32_t i=0;i<results->Count;++i) {
        // R8/R9 are don't-care forward parameters after earlier calls (indirect rule 9).
        auto* object=static_cast<Object_XJ*>(Pick_Result_Object_QX(Get_Mode_XJ()->Registry,results->Data[i],0,0));
        if(!object || object->Owner!=Current_Pointer_Field_4C(::players::Primary_Field<void>()) ||
           !::gameobject::Is_Selection_Flag_Set(reinterpret_cast<GameObjectClass*>(object)) || object->SelectMarker==0xff) continue;
        if(!additive && !added) self->Objects.Count=0;
        if(Append_Unique_XJ(self,object)) added=true;
    }
    if(self->Objects.Count<=0) return false;
    Post_Generic_Story_Trigger_UR(Get_Mode_XJ()->Story,"drag_select");
    Post_Selection_XJ(self);
    if(audio==1) Play_Select_XJ(self);
    return true;
}
REIMPL_REPLACE(0x14003a310,leaf::Drag_Select_Objects_XJ);

void Issue_Escort_Order_XJ(void* self,void* target_ptr,void* command,std::uint8_t audio) {
    auto* target=static_cast<Object_XJ*>(target_ptr);
    Clear_Selection_And_Release_Objects_BV(self);
    void* memory=game_stl::Game_New(0x50); void* event=memory?Construct_Escort_Event(memory):nullptr;
    const auto command_id=command?static_cast<Command_XJ*>(command)->Data->Id:0;
    Set_Dword_Pair_SA(event,target->Id,command_id);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    if(audio==1) {auto* object=Selected_XJ(self); if(object && object->Type->EscortSound) Play_XJ(object->Type->EscortSound,object);}
    *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc0>()=0;
    const auto owner=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    void* units=reimpl::original<void*(*)(void*,std::int32_t)>(0x1402ad080)(Get_Mode_XJ()->Registry,owner);
    Post_Guarding_Story_Event_TP(Get_Mode_XJ()->Story,units,target);
}
REIMPL_REPLACE(0x14003c100,leaf::Issue_Escort_Order_XJ);

void Play_Selected_Object_SFX_XJ(void* self,void* object_ptr) {
    auto* object=static_cast<Object_XJ*>(object_ptr);
    if(!object || object->Owner!=Current_Pointer_Field_4C(::players::Primary_Field<void>()) || !Get_Mode_XJ()) return;
    if(In_Session_XJ(object)) return;
    Play_Select_XJ(self);
    if(!reimpl::original<bool(*)()>(0x14020e290)() || !reimpl::original<bool(*)()>(0x14020e2d0)()) return;
    const char* name=object->Type->Name.c_str(); auto kind=*audio::Music_Field<std::int32_t,0xc>();
    auto compare=[&](std::uintptr_t va){return foundation::Compare_Case_Insensitive(name,reimpl::at<const char>(va));};
    void* music=nullptr;
    if(compare(0x140800698)==0 || compare(0x1408006b0)==0) {
        game_stl::String key; key.Pointer=static_cast<char*>(game_stl::Game_New(0x30));key.Size=0x21;key.Capacity=0x2f;
        std::memcpy(key.Pointer,"Structure_Hutt_Palace_Music_Event\000",0x22);
        music=Find_Name_Value_Sentinel18(audio::Music_Field<void,0x0>(),&key); game_stl::Tidy(&key);
    } else if(compare(0x1408006f0)==0 || compare(0x140800708)==0) {
        game_stl::String key; key.Pointer=static_cast<char*>(game_stl::Game_New(0x20));key.Size=0x1d;key.Capacity=0x1f;
        std::memcpy(key.Pointer,"Structure_Cantina_Music_Event\000",0x1e);
        music=Find_Name_Value_Sentinel18(audio::Music_Field<void,0x0>(),&key); game_stl::Tidy(&key);
    }
    if(kind==-1) kind=6;
    if(music) Queue_Playback_TX(audio::Music_Field<void,0x0>(),music,kind,0,1);
}
REIMPL_REPLACE(0x140044890,leaf::Play_Selected_Object_SFX_XJ);

void Set_Engine_Idle_Audio_XJ(void* object_ptr,std::uint8_t active) {
    auto* object=static_cast<Object_XJ*>(object_ptr);
    if((object->Flags&2) || object->AudioDisabled==1) return;
    auto* type=object->Type;
    if(object->TeamMarker!=0xff && object->Team) {
        auto* leader=static_cast<Object_XJ*>(Get_First_Node_Link(object->Team));
        if(leader) {type=leader->Type; if(!type) return;}
    }
    auto* sound=type->IdleSound;
    if(active==1 && object->IdlePlaying==0) {
        if(sound) { Debug_Printf("%s (%d): Starting engine audio idle loop w/ fade\012",type->Name.c_str(),object->Id); Play_Object_SFX_XJ(Sound_Manager_XJ(),sound,object,sound->FadeIn,0); }
        object->IdlePlaying=1;
    } else if(active==0 && object->IdlePlaying==1) {
        if(sound) { Debug_Printf("%s (%d): Stopping engine audio idle loop w/ fade\012",type->Name.c_str(),object->Id); Stop_Owner_Key_Sounds_TX(Sound_Manager_XJ(),sound,object,sound->FadeOut); }
        object->IdlePlaying=0;
    }
}
REIMPL_REPLACE(0x1403a7cf0,leaf::Set_Engine_Idle_Audio_XJ);
}

namespace {
// TeleportDataPackClass and fade teleport pack: offsets verified in the four transition routines.
struct Teleport_XJ {
    void* Vtable; std::uint32_t State; Vec3_XJ Destination; Vec3_XJ DestinationAngles;
    float Time; Vec3_XJ Start; Vec3_XJ StartAngles;
    std::uint64_t Extra40; std::uint32_t Extra48, ResetId, RelatedId;
};
CHECK_XJ(Teleport_XJ,State,8); CHECK_XJ(Teleport_XJ,Destination,0xc); CHECK_XJ(Teleport_XJ,DestinationAngles,0x18);
CHECK_XJ(Teleport_XJ,Time,0x24); CHECK_XJ(Teleport_XJ,Start,0x28); CHECK_XJ(Teleport_XJ,StartAngles,0x34);
CHECK_XJ(Teleport_XJ,Extra40,0x40); CHECK_XJ(Teleport_XJ,Extra48,0x48); CHECK_XJ(Teleport_XJ,ResetId,0x4c); CHECK_XJ(Teleport_XJ,RelatedId,0x50);
struct Fade_Teleport_XJ {
    void* Vtable; std::uint32_t State; float Scale; Vec3_XJ Destination; float Time;
    std::uint64_t Frames; Vec3_XJ Start,Target; std::uint64_t Extra40;
    std::uint32_t Extra48,ResetId,RelatedId;
};
CHECK_XJ(Fade_Teleport_XJ,State,8); CHECK_XJ(Fade_Teleport_XJ,Scale,0xc); CHECK_XJ(Fade_Teleport_XJ,Destination,0x10);
CHECK_XJ(Fade_Teleport_XJ,Time,0x1c); CHECK_XJ(Fade_Teleport_XJ,Frames,0x20); CHECK_XJ(Fade_Teleport_XJ,Start,0x28);
CHECK_XJ(Fade_Teleport_XJ,Target,0x34); CHECK_XJ(Fade_Teleport_XJ,Extra40,0x40); CHECK_XJ(Fade_Teleport_XJ,Extra48,0x48);
CHECK_XJ(Fade_Teleport_XJ,ResetId,0x4c); CHECK_XJ(Fade_Teleport_XJ,RelatedId,0x50);
void* Interface_XJ(Object_XJ* object,std::int32_t id) {
    // GameObjectClass / IRootClass slot 2, declared in root_class.hpp.
    return reinterpret_cast<IRootClass*>(object)->Get_Interface(id);
}
void Suspend_Interfaces_XJ(Object_XJ* object) {
    // signature from call sites 0x140632f25/0x14063ec3d: RCX=interface only;
    // RDX holds the vtable scratch, all other argument registers volatile. Result ignored.
    if(void* iface=Interface_XJ(object,1)) Slot_XJ<void(*)(void*)>(iface,64)(iface);
    for(auto id:{9,10,11,7,32}) if(void* iface=Interface_XJ(object,id)) {
        // signature from call sites 0x140632f44..0x140632fc0 and 0x14063ec5c..0x14063ecd8:
        // RCX=interface, RDX=vtable scratch, no other defined argument, result ignored (slot 24).
        Slot_XJ<void(*)(void*)>(iface,24)(iface);
    }
}
void Resume_Secondary_XJ(Object_XJ* object) {
    for(auto id:{9,10,11,7,32}) if(void* iface=Interface_XJ(object,id)) {
        // signature from call sites 0x140633646..0x1406336c2 and 0x14063f663..0x14063f6df:
        // RCX=interface only; RDX=vtable scratch; result ignored (slot 23).
        Slot_XJ<void(*)(void*)>(iface,23)(iface);
    }
}
void Resume_Primary_XJ(void* iface) {
    // signature from call sites 0x140633627/0x14063f644: RCX=interface; result ignored (slot 65).
    Slot_XJ<void(*)(void*)>(iface,65)(iface);
}
float Time_XJ() { return static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()); }
void Related_Id_XJ(Object_XJ* object,void* type,std::uint32_t& id) {
    if(!type) return;
    auto* objects=static_cast<Dynamic_XJ<Object_XJ*>*>(leaf::Collect_Objects_Of_Type_BQ(Get_Mode_XJ()->Registry,type,nullptr));
    if(!objects) return;
    const auto count=objects->Count;
    for(std::int32_t i=0;i<count;++i) if(auto* item=objects->Data[i];item && item->Parent==object) {id=item->Id;return;}
}
struct Animation_Event_XJ {
    std::uint32_t Kind; float Frame; std::int32_t Bone; std::uint8_t Pad0c[4]; game_stl::String Name;
    union { void* Sound; std::int32_t Callback; } Value;
};
static_assert(sizeof(Animation_Event_XJ)==0x38);
CHECK_XJ(Animation_Event_XJ,Kind,0); CHECK_XJ(Animation_Event_XJ,Frame,4); CHECK_XJ(Animation_Event_XJ,Bone,8);
CHECK_XJ(Animation_Event_XJ,Name,0x10); CHECK_XJ(Animation_Event_XJ,Value,0x30);
struct Animation_Owner_XJ { std::uint8_t Pad00[0x30]; std::uint8_t Events[1]; };
CHECK_XJ(Animation_Owner_XJ,Events,0x30);
struct Locomotor_XJ { void** Vtable; std::uint8_t Pad08[0x20]; Object_XJ* Object; };
CHECK_XJ(Locomotor_XJ,Vtable,0); CHECK_XJ(Locomotor_XJ,Object,0x28);
struct Ticket_XJ {std::uint8_t Pad00[0x6d]; std::uint8_t Stopped;};
CHECK_XJ(Ticket_XJ,Stopped,0x6d);
struct Command_Selection_XJ {
    std::uint8_t Pad00[0x928]; std::uint8_t FlagA,FlagB,FlagC;
    std::uint8_t Pad92b[0xd]; Object_XJ** Objects; std::int32_t Count;
    std::uint8_t Pad944[4]; std::uint32_t Index;
};
CHECK_XJ(Command_Selection_XJ,FlagA,0x928); CHECK_XJ(Command_Selection_XJ,FlagB,0x929); CHECK_XJ(Command_Selection_XJ,FlagC,0x92a);
CHECK_XJ(Command_Selection_XJ,Objects,0x938); CHECK_XJ(Command_Selection_XJ,Count,0x940); CHECK_XJ(Command_Selection_XJ,Index,0x948);
struct Sound_Record_XJ {std::uint8_t Pad00[0x170];void* Sound;};
CHECK_XJ(Sound_Record_XJ,Sound,0x170);
}
namespace leaf {
void Begin_Fade_Teleport_XJ(void*,void* object_ptr,void* related_type) {
    auto* object=static_cast<Object_XJ*>(object_ptr);
    if(!object) return;
    auto* pack=static_cast<Fade_Teleport_XJ*>(object->FadeTeleport);
    if(!pack || pack->State==2) return;
    if(pack->State==0) {
        pack->Destination=object->Position; Suspend_Interfaces_XJ(object);
        if(void* sound=*audio::Audio_Constants_Field<void*,0x118>()) Play_XJ(sound,object);
    }
    pack->State=1; pack->Scale=0; pack->RelatedId=0x3fffff; pack->Time=Time_XJ();
    Related_Id_XJ(object,related_type,pack->RelatedId);
}
REIMPL_REPLACE(0x140632eb0,leaf::Begin_Fade_Teleport_XJ);

void Update_Fade_Teleport_XJ(void* pass_rcx,void* object_ptr,void* pack_ptr) {
    auto* object=static_cast<Object_XJ*>(object_ptr); auto* pack=static_cast<Fade_Teleport_XJ*>(pack_ptr);
    const float time=Time_XJ(); const float fraction=(time-pack->Time)/ *engine::config::Game_Constants_Field<float,0x2d8>();
    // MAXSS(0,fraction) returns its second operand on NaN; COMISS's unordered path completes.
    const float progress=fraction<0.0f?0.0f:fraction;
    if(1.0f>progress) {
        pack->Scale=1.0f-progress;
        reimpl::original<void(*)(void*,void*,void*)>(0x140633730)(pass_rcx,object,pack); return;
    }
    Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(object),&pack->Destination.X,0);
    pack->Time=time; pack->State=0; pack->Scale=0; pack->Destination={0,0,0};
    pack->Frames=0; pack->Start={0,0,0}; pack->Target={0,0,0}; pack->Extra40=0; pack->Extra48=0; pack->ResetId=0x3fffff;
    if(void* iface=Interface_XJ(object,1)) Resume_Primary_XJ(iface);
    Resume_Secondary_XJ(object);
    if(void* sound=*audio::Audio_Constants_Field<void*,0x138>()) Play_XJ(sound,object);
}
REIMPL_REPLACE(0x140633550,leaf::Update_Fade_Teleport_XJ);

void Begin_Teleport_XJ(void*,void* object_ptr,void* related_type) {
    auto* object=static_cast<Object_XJ*>(object_ptr); if(!object) return;
    auto* pack=static_cast<Teleport_XJ*>(object->Teleport); if(!pack || pack->State==2) return;
    if(pack->State==0) {
        pack->Destination=object->Position; pack->DestinationAngles=object->Angles;
        if(!(object->Flags&2)) Suspend_Interfaces_XJ(object);
        if(void* sound=*audio::Audio_Constants_Field<void*,0x118>()) Play_XJ(sound,object);
    }
    pack->State=1;pack->Time=Time_XJ(); pack->Start=object->Position; pack->StartAngles=object->Angles;
    pack->StartAngles.X=Wrap_Degrees_To_0_360(pack->StartAngles.X);
    pack->StartAngles.Y=Wrap_Degrees_To_0_360(pack->StartAngles.Y);
    pack->StartAngles.Z=Wrap_Degrees_To_0_360(pack->StartAngles.Z);
    Set_Object_Position_Pair(object,&pack->StartAngles.X);
    pack->RelatedId=0x3fffff; Related_Id_XJ(object,related_type,pack->RelatedId);
}
REIMPL_REPLACE(0x14063eba0,leaf::Begin_Teleport_XJ);

void Update_Teleport_XJ(void*,void* object_ptr,void* pack_ptr) {
    auto* object=static_cast<Object_XJ*>(object_ptr);auto* pack=static_cast<Teleport_XJ*>(pack_ptr);
    const float time=Time_XJ(); const float fraction=(time-pack->Time)/ *engine::config::Game_Constants_Field<float,0x2c4>();
    const float progress=fraction<0.0f?0.0f:fraction;
    if(1.0f>progress) {
        Vec3_XJ position={pack->Destination.X,pack->Destination.Y,(pack->Destination.Z-pack->Start.Z)*progress+pack->Start.Z};
        Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(object),&position.X,0);
        Vec3_XJ destination=pack->DestinationAngles, start=pack->StartAngles;
        // Original output local rsp+0x60..0x6f has 16 bytes before saved XMM7.
        float output[4]; Interpolate_Wrapped_Angles_CM(output,&start.X,&destination.X,progress);
        Set_Object_Position_Pair(object,output); return;
    }
    Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(object),&pack->Destination.X,0);
    Set_Object_Position_Pair(object,&pack->DestinationAngles.X);
    pack->Time=time;pack->State=0;pack->Start={0,0,0};pack->StartAngles={0,0,0};
    pack->Destination={0,0,0};pack->DestinationAngles={0,0,0};pack->Extra40=0;pack->Extra48=0;pack->ResetId=0x3fffff;
    if(object && !(object->Flags&2)) {
        if(void* iface=Interface_XJ(object,1)) {
            // GameObjectClass linked-object predicate 0x14039b1a0 reads only RCX.
            auto* receiver=gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(object))?object->Linked:object;
            void* special=Interface_XJ(receiver,0x51);
            if(!special || !Child_Sub210_Is_Type7(special)) Resume_Primary_XJ(iface);
        }
        Resume_Secondary_XJ(object);
    }
    if(void* sound=*audio::Audio_Constants_Field<void*,0x138>()) Play_XJ(sound,object);
}
REIMPL_REPLACE(0x14063f470,leaf::Update_Teleport_XJ);

void Dispatch_Animation_Events_XJ(void* self,void** animation,float first,float last,void* position,void* attached) {
    const auto id=leaf::Get_Field_C0_If_B8_FB(*animation);
    auto* events=static_cast<game_stl::Vector<Animation_Event_XJ>*>(Tree_Vector_Value_TB(static_cast<Animation_Owner_XJ*>(self)->Events,&id));
    const bool populated=events && static_cast<std::int32_t>(events->Last-events->First)!=0;
    if(populated) {
        const bool forward=last>first,reverse=first>last;
        if(forward || reverse) for(auto* event=events->First;event!=events->Last;++event) {
            // Forward: first < frame <= last. Wrapped: frame > first OR frame <= last.
            const bool hit=forward?(event->Frame>first && last>=event->Frame):(event->Frame>first || last>=event->Frame);
            if(!hit) continue;
            if(event->Kind==0) {
                if(event->Value.Sound) {
                    if(attached) Play_Object_SFX_XJ(Sound_Manager_XJ(),event->Value.Sound,attached,0,0);
                    else Forward_To_1402d5440(Sound_Manager_XJ(),event->Value.Sound,position,nullptr,0,0);
                }
            } else if(event->Kind==1) {
                auto bone=event->Bone;
                if(forward) {
                    void* model=game::Get_Hierarchy_Model(*animation);
                    if(bone==-1) {bone=Find_Owner_String_Index_RW(model,event->Name.c_str());event->Bone=bone;}
                } else if(bone==-1) {
                    void* model=reinterpret_cast<void*>(::tiny::Get_Qword_Field<0xb8>(*animation));
                    // signature from call site 0x1404777ec: RCX=model, RDX=name;
                    // R8 is the vtable scratch, R9 undefined; EAX is a bone index.
                    bone=Slot_XJ<std::int32_t(*)(void*,const char*)>(model,10)(model,event->Name.c_str())+1;
                    event->Bone=bone;
                }
                void* model=game::Get_Hierarchy_Model(*animation);
                // rsp+0x30..0x5f: 48-byte matrix, confirmed by 0x14012d2c0's highest store +0x2c.
                float matrix[12]; alHModel_Copy_Matrix_NF(model,bone,matrix);
                Forward_Slot_Or_Null(&engine::graphics::Surface_FX_Database(),event->Value.Callback,reinterpret_cast<std::uint64_t>(matrix));
            }
        }
        if(*animation) {
            // signature from call site 0x140477899: RCX=reference, all other args volatile;
            // release slot 1 return ignored. Clear only on the populated path.
            Slot_XJ<void(*)(void*)>(*animation,1)(*animation); *animation=nullptr;
        }
    } else if(*animation) {
        // signature from call site 0x14047762b: RCX=reference, return ignored (slot 1).
        Slot_XJ<void(*)(void*)>(*animation,1)(*animation);
    }
}
REIMPL_REPLACE(0x1404775d0,leaf::Dispatch_Animation_Events_XJ);

void Stop_Locomotor_With_Audio_XJ(void* self,std::uint32_t owner) {
    // LocomotorCommonClass slots 46/42. Every subclass sharing this method uses
    // 0x14042cba0 (reads RCX/EDX, returns AL) and 0x14042c890 (RCX, returns AL).
    if(!Slot_XJ<bool(*)(void*,std::uint32_t)>(self,46)(self,owner) || !Slot_XJ<bool(*)(void*)>(self,42)(self)) return;
    auto* object=static_cast<Locomotor_XJ*>(self)->Object;
    void* movement=object->Movement; if(!movement) return;
    auto* ticket=static_cast<Ticket_XJ*>(collision::Collision_Last_Ticket(movement)); if(!ticket) return;
    ticket->Stopped=1;
    tiny::Set_Dword_Field<0x48>(movement,0);
    if(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())) return;
    object=static_cast<Locomotor_XJ*>(self)->Object;
    if(object->TeamMarker==0xff) {if(object->Linked) return;}
    else {if(!object->Team) return; object=static_cast<Object_XJ*>(Get_First_Node_Link(object->Team));if(!object) return;}
    if(object->Type->MovementSound) Play_XJ(object->Type->MovementSound,object);
}
REIMPL_REPLACE(0x14042ced0,leaf::Stop_Locomotor_With_Audio_XJ);

void Play_Command_Feedback_XJ(void* self_ptr,std::uint32_t command) {
    auto* self=static_cast<Command_Selection_XJ*>(self_ptr);
    if(command-1>0x21 || command-0x13>9 || (!self->FlagA && !self->FlagB && !self->FlagC) || self->Count<1 || self->Index-1>0x4b) return;
    auto* object=self->Objects[0];if(!object) return;
    auto* record=static_cast<Sound_Record_XJ*>(Scan_Records_From_Index_Entry(object,static_cast<std::int32_t>(self->Index)));if(!record) return;
    // Ten image-relative table entries at 0x140044e5c alternate 0x44e28 / 0x44e1f.
    void* sound=nullptr;
    switch(command) {
        case 0x13:case 0x15:case 0x17:case 0x19:case 0x1b:sound=record->Sound;break;
        case 0x14:case 0x16:case 0x18:case 0x1a:case 0x1c:sound=*audio::Audio_Constants_Field<void*,0x68>();break;
        default:return;
    }
    if(sound) Play_XJ(sound,object);
}
REIMPL_REPLACE(0x140044d90,leaf::Play_Command_Feedback_XJ);
}
