#include "game/ai/player_restore.hpp"
#include "game/application/development_session.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/render/mesh_additive.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/foundation/record_vector_cleanup.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/leaf/leaf_k/scaled_field_3a0.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_jc/owner_kind_query.hpp"
#include "game/leaf/leaf_ac/leaf_api_ac.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/ai/potential_plan.hpp"
#include "game/ability/callbacks.hpp"
#include "game/ability/sabotage_notice.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/control_notification.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/random_state.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/render/player_palette.hpp"
#include "game/render/lazy_colors.hpp"
#include "game/render/global_colors.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_track.hpp"
#include "game/render/dynamic_buffers.hpp"
#include "game/foundation/array_storage.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_yg/leaf_api_yg.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include <cstddef>
#include <cstdint>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
struct Virtual_YO { void** VTable; };
// Original names unknown. Fields follow the accesses in the assigned routines.
struct Index_Buffer_YO { Virtual_YO* Buffer; std::int32_t Count; };
FIELD(Index_Buffer_YO,Buffer,0); FIELD(Index_Buffer_YO,Count,8);
struct Object_YO {
    void** VTable; std::uint8_t Pad08[0x50]; std::int32_t Owner;
    std::uint8_t Pad5c[0x23c]; void* Type; void* Model;
};
FIELD(Object_YO,Owner,0x58); FIELD(Object_YO,Type,0x298); FIELD(Object_YO,Model,0x2a0);
struct Render_Owner_YO { std::uint8_t Pad[0x28]; Object_YO* Object; };
FIELD(Render_Owner_YO,Object,0x28);
struct Player_YO { std::uint8_t Pad[0x68]; void* Faction; };
FIELD(Player_YO,Faction,0x68);
struct Cached_Owner_YO { std::uint32_t Unused; std::int32_t Index; };
FIELD(Cached_Owner_YO,Index,4);
struct Task_YO { std::uint8_t Pad[0x30]; Virtual_YO Reference; std::uint8_t Gap[0x70]; std::uint8_t Active; std::uint8_t GapA9[0x30]; std::uint8_t NoRefund; };
FIELD(Task_YO,Reference,0x30); FIELD(Task_YO,Active,0xa8); FIELD(Task_YO,NoRefund,0xd9);
struct Task_Owner_YO { std::uint8_t Pad[0x18]; Task_YO* Task; std::int32_t Index; std::uint8_t Gap[4]; Virtual_YO* Object; std::uint8_t Gap30[0x24]; std::int32_t Queue; };
FIELD(Task_Owner_YO,Task,0x18); FIELD(Task_Owner_YO,Index,0x20); FIELD(Task_Owner_YO,Object,0x28); FIELD(Task_Owner_YO,Queue,0x54);
struct Bit_Vector_YO { const std::uint8_t* Data; std::uint64_t Size; };
struct Perception_YO { std::uint8_t Pad[0x10]; Virtual_YO* Object; std::uint8_t Gap[0x110]; Bit_Vector_YO Masks[6]; };
FIELD(Perception_YO,Object,0x10); FIELD(Perception_YO,Masks,0x128);
struct Toggle_State_YO { std::uint8_t Pad[0x28]; std::uint8_t Enabled; };
FIELD(Toggle_State_YO,Enabled,0x28);
struct Toggle_Object_YO { void** VTable; std::uint8_t Pad[0x150]; Toggle_State_YO* State; std::uint8_t Gap[0x201]; std::uint8_t Weapon; std::uint8_t Gap362[7]; std::uint8_t Toggle; std::uint8_t Gap36a[0x24]; std::uint8_t Hardpoint; };
FIELD(Toggle_Object_YO,State,0x158); FIELD(Toggle_Object_YO,Weapon,0x361); FIELD(Toggle_Object_YO,Toggle,0x369); FIELD(Toggle_Object_YO,Hardpoint,0x38e);
struct Toggle_Manager_YO { std::uint8_t Pad[0x20b3]; std::uint8_t Flag; std::uint8_t Gap[0x34]; std::uint8_t OtherFlag; std::uint8_t Gap20e9[0x78f]; void (*Callback)(std::uint8_t); };
FIELD(Toggle_Manager_YO,Flag,0x20b3); FIELD(Toggle_Manager_YO,OtherFlag,0x20e8); FIELD(Toggle_Manager_YO,Callback,0x2878);
void Reset_Toggle_YO(Toggle_Manager_YO* s) {
    // Signature from call sites 0x14031f7a7/7fb/841: cl=1, target in rdx/rax.
    if(s->Callback) s->Callback(1);
    s->Flag=0; s->OtherFlag=0;
}
}
namespace leaf {
void Request_Indexed_Space_Retreat_YO() {
    const auto value=leaf_c::Global_Table72_Value(0xe8);
    Request_Space_Retreat_YF(engine::ui::Command_Bar_At<void,0x140b27f60>(),reinterpret_cast<void*>(value));
}
REIMPL_REPLACE(0x1400dca40,leaf::Request_Indexed_Space_Retreat_YO);
bool Recreate_Dynamic_Index_Buffer_YO(void* self,std::int32_t count) {return engine::graphics::Recreate_Dynamic_Index_Buffer(self,count);}
void Refund_Active_Task_YO(void* self) {
    auto* s=static_cast<Task_Owner_YO*>(self);
    if(!s->Task || !s->Task->Active) return;
    auto* cached=static_cast<Cached_Owner_YO*>(Get_Cached_Owner_Value_KR(s->Object));
    auto* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),cached->Index);
    if(Flag62_Zero_Or_Global_Byte(player) && !s->Task->NoRefund) {
        // Signature from call site 0x14053bac8: rcx object, edx=6; r8 addresses vtable.
        auto* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>(s->Object->VTable[2])(s->Object,6);
        const bool trace = engine::development::Background() &&
            engine::development::Environment("EAW_FORK_BOTHAWUI_LAND_REPLAY")=="1";
        if(trace) {
            std::uint32_t id;
            std::memcpy(&id, reinterpret_cast<const std::uint8_t*>(s->Object)+0x50, sizeof id);
            std::fprintf(stderr,"Fork AI refund request: planet=%u queue=%d index=%d\n",id,s->Queue,s->Index);
            std::fflush(stderr);
        }
        const bool cancelled=Cancel_First_Task_YA(behavior,s->Object,s->Queue,player,1);
        s->Index=-1;
        if(trace) {
            std::fprintf(stderr,"Fork AI refund result: cancelled=%u\n",unsigned(cancelled));
            std::fflush(stderr);
        }
    }
    if(s->Task) {
        auto* reference=&s->Task->Reference;
        // Signature from call site 0x14053bb01: rcx member +0x30, slot 1, return ignored.
        reinterpret_cast<void(*)(void*)>(reference->VTable[1])(reference); s->Task=nullptr;
    }
}
REIMPL_REPLACE(0x14053ba60,leaf::Refund_Active_Task_YO);
bool Is_Perception_Member_YO(void* self,void* object,std::uint32_t category,std::uint8_t cached) {
    auto* s=static_cast<Perception_YO*>(self); if(category>=6) return false;
    auto* input=static_cast<Virtual_YO*>(object);
    // Signatures from call sites 0x140664589/59b: slot 6, rcx receiver, rax result.
    // First call also preserves entry rdx/r8/r9; later call defines only rcx.
    auto* actual=static_cast<Virtual_YO*>(reinterpret_cast<void*(*)(void*,void*,std::uint32_t,std::uint8_t)>(input->VTable[6])(input,object,category,cached));
    if(!actual) return false;
    if(actual==reinterpret_cast<void*(*)(void*)>(s->Object->VTable[6])(s->Object)) return true;
    if(!cached) Refresh_Perception_Cache_YA(self,static_cast<std::int32_t>(category),0);
    // Signature from call site 0x1406645c4: rcx receiver, edx=3, rax behavior.
    auto* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>(actual->VTable[2])(actual,3);
    const auto index=gameobject::Planetary_Index(behavior);
    return (s->Masks[category].Data[static_cast<std::int64_t>(index)>>3] & (1u<<(index&7)))!=0;
}
REIMPL_REPLACE(0x140664560,leaf::Is_Perception_Member_YO);
void Finish_Special_Animation_YO(void*,void* object) {
    if(!object) return; auto* mode=*engine::modes::Manager_Field<Virtual_YO*,0x38>();
    // Signature from call site 0x1406f77cb: rcx mode, entry rdx object, eax mode id.
    if(reinterpret_cast<std::int32_t(*)(void*,void*)>(mode->VTable[28])(mode,object)!=1) return;
    auto* gameObject=static_cast<GameObjectClass*>(object);
    auto group=gameobject::Get_Unknown2A0_Int_Or_Minus_One(gameObject);
    if(group!=0x25 && group!=0x27) return;
    if( ::gameobject::Object_Animation_State_Raw(object,0,0,0)!=2) return;
    if(group==0x27) Set_Object_Behavior_Counters_PT(object,0,1);
    Change_Object_Animation_YF(object,group==0x25?0x26:0,0xffff,1,group==0x25?0.1f:0.2f,1.0f,0,0,0,0);
}
REIMPL_REPLACE(0x1406f77b0,leaf::Finish_Special_Animation_YO);
void Apply_Owner_Render_Color_YO(void* self) {
    auto* s=static_cast<Render_Owner_YO*>(self);
    auto* player=static_cast<Player_YO*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),s->Object->Owner));
    const auto animation=reimpl::original<std::uint32_t(*)(void*,void*)>(0x140371070)(s->Object->Type,player?player->Faction:nullptr);
    Change_Object_Animation_YF(s->Object,0,animation,1,0,1,0,0,0,0);
    // Original local rsp+0x70 occupies 16 bytes; helper writes all four floats.
    float color[4]; Compute_Owner_Color_UA(self,color);
    float adjusted[3]={color[0],color[1],color[2]};
    if(s->Object->Model) Set_Model_Color_WL(s->Object->Model,adjusted,0);
    float additive[4]={adjusted[0],adjusted[1],adjusted[2],engine::graphics::Mesh_Additive_Alpha};
    Set_Mesh_Additive_PH(self,additive);

}
REIMPL_REPLACE(0x140501860,leaf::Apply_Owner_Render_Color_YO);
void Activate_Object_Toggle_YO(void* self,void* object) {
    if(!object) return; auto* s=static_cast<Toggle_Manager_YO*>(self); auto* o=static_cast<Toggle_Object_YO*>(object);
    if(o->Weapon!=0xff) {
        // Signature from call site 0x14031f78e: rcx object, edx=0x2f, rax behavior.
        auto* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>(o->VTable[2])(o,0x2f);
        if(behavior) { Reset_Toggle_YO(s); Toggle_Weapon_Activation_YA(behavior,object); }
    } else if(o->Toggle!=0xff) {
        if(o->State && !o->State->Enabled) { Reset_Toggle_YO(s); o->State->Enabled=1; }
    } else if(o->Hardpoint!=0xff) {
        auto* hardpoint=gameobject::Find_First_Hard_Point_Flag_50(static_cast<GameObjectClass*>(object));
        if(hardpoint) { Reset_Toggle_YO(s); reimpl::original<void(*)(void*,std::uint8_t)>(0x140387d20)(hardpoint,1); }
    }
}
REIMPL_REPLACE(0x14031f760,leaf::Activate_Object_Toggle_YO);
}
#include "game/statics/msvc_stl.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
namespace {
// alTerrainTrack, RTTI at 0x1408198d0 and 0x1408198f8; destructor accesses.
struct Terrain_Track_YO {
    void* VTable; std::uint8_t Gap08[8]; MultiLinkedListMember Links;
    std::uint8_t Spline[0xe8]; std::uint8_t AnimationTables[0xa8];
    game_stl::Vector<std::uint32_t> Vertices,Indices;
    std::uint8_t Gap1e0[0x40]; Virtual_YO* Reference;
    game_stl::String Name; std::uint8_t Gap248[8]; game_stl::Vector<std::uint32_t> LastVector;
};
FIELD(Terrain_Track_YO,VTable,0); FIELD(Terrain_Track_YO,Links,0x10); FIELD(Terrain_Track_YO,Spline,0x20);
FIELD(Terrain_Track_YO,AnimationTables,0x108); FIELD(Terrain_Track_YO,Vertices,0x1b0); FIELD(Terrain_Track_YO,Indices,0x1c8);
FIELD(Terrain_Track_YO,Reference,0x220); FIELD(Terrain_Track_YO,Name,0x228); FIELD(Terrain_Track_YO,LastVector,0x250);
// PotentialPlanClass, RTTI at 0x1408bf440 / 460. Fields named by stored element widths.
struct Potential_Plan_YO {
    void* VTable; std::uint8_t Gap08[8]; void* ReferenceVTable; std::uint8_t Gap18[0x40];
    game_stl::Vector<void*> Objects58; game_stl::Vector<std::uint32_t> Values70;
    game_stl::Vector<void*> Objects88; game_stl::Vector<std::uint32_t> ValuesA0,ValuesB8;
    game_stl::Vector<void*> ObjectsD0; std::uint8_t RecordsE8[0x20];
    game_stl::Vector<void*> Objects108; game_stl::Vector<std::uint32_t> Values120;
    game_stl::Vector<void*> Objects138,Objects150; game_stl::Vector<std::uint32_t> Values168;
    game_stl::Vector<void*> Objects180; std::uint8_t Gap198[0x18];
    std::uint8_t Records1B0[0x18],Records1C8[0x18],Records1E0[0x18],Records1F8[0x18];
};
FIELD(Potential_Plan_YO,VTable,0); FIELD(Potential_Plan_YO,ReferenceVTable,0x10);
FIELD(Potential_Plan_YO,Objects58,0x58); FIELD(Potential_Plan_YO,Values70,0x70); FIELD(Potential_Plan_YO,Objects88,0x88);
FIELD(Potential_Plan_YO,ValuesA0,0xa0); FIELD(Potential_Plan_YO,ValuesB8,0xb8); FIELD(Potential_Plan_YO,ObjectsD0,0xd0);
FIELD(Potential_Plan_YO,RecordsE8,0xe8); FIELD(Potential_Plan_YO,Objects108,0x108); FIELD(Potential_Plan_YO,Values120,0x120);
FIELD(Potential_Plan_YO,Objects138,0x138); FIELD(Potential_Plan_YO,Objects150,0x150); FIELD(Potential_Plan_YO,Values168,0x168);
FIELD(Potential_Plan_YO,Objects180,0x180); FIELD(Potential_Plan_YO,Records1B0,0x1b0); FIELD(Potential_Plan_YO,Records1C8,0x1c8);
FIELD(Potential_Plan_YO,Records1E0,0x1e0); FIELD(Potential_Plan_YO,Records1F8,0x1f8);
template<class T> void Free_Vector_YO(game_stl::Vector<T>& vector) { if(vector.First) game_stl::Free_Storage(&vector); }
// VisiblePerceptualEvaluatorClass<LandPlayerPerceptualEvaluatorClass>, RTTI confirmed.

}
namespace leaf {
void Destroy_Terrain_Track_YO(void* self) {engine::graphics::Destroy_Terrain_Track(self);}
REIMPL_REPLACE(0x140153cd0,leaf::Destroy_Terrain_Track_YO);
void Destroy_Potential_Plan_YO(void* self) {
    auto* s=static_cast<Potential_Plan_YO*>(self);
    engine::ai::Install_Potential_Plan_Tables(self);
    if (!engine::ai::Player_Restore::Retire_Plan(self)) {
        Clear_Potential_Plan_References_LB(self,nullptr);
        Clear_Reference_Ownership_YD(self);
    }
    foundation::Tidy_Trivial_Vector24(s->Records1F8);
    foundation::Tidy_Trivial_Vector24(s->Records1E0);
    foundation::Tidy_Trivial_Vector24(s->Records1C8);
    foundation::Tidy_Trivial_Vector24(s->Records1B0);
    Free_Vector_YO(s->Objects180); Free_Vector_YO(s->Values168); Free_Vector_YO(s->Objects150); Free_Vector_YO(s->Objects138);
    Free_Vector_YO(s->Values120); Free_Vector_YO(s->Objects108);
    foundation::Destroy_Reference_Record_Vector80(s->RecordsE8);
    Free_Vector_YO(s->ObjectsD0); Free_Vector_YO(s->ValuesB8); Free_Vector_YO(s->ValuesA0); Free_Vector_YO(s->Objects88);
    Free_Vector_YO(s->Values70); Free_Vector_YO(s->Objects58);
    engine::ai::Install_Potential_Plan_Bases(self);
    static_cast<MultiLinkedListMember*>(self)->MultiLinkedListMember::Unlink_All();
}
REIMPL_REPLACE(0x1406bec20,leaf::Destroy_Potential_Plan_YO);
bool Register_Land_Visibility_Evaluators_YO(void* self) {
    Initialize_Tactical_Player_Evaluators_YF(self);
    const std::uintptr_t predicates[]={0x1406d4350,0x1406d4450,0x1406d43d0};
    const std::uintptr_t keys[]={0x140a43ee8,0x140a43eec,0x140a43fbc};
    bool result=false;
    for(int i=0;i<3;++i) {
        const auto token = engine::ai::Perception_Token_Slot(keys[i]);
        if (token == -1) continue; // Not defined by this title.
        auto* evaluator=engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::TacticalPlayer,
                                                       predicates[i],i==1?1:0);
        result=Insert_Evaluator_Record_QR(self,static_cast<std::uint32_t>(token),evaluator);
    }
    return result;
}
REIMPL_REPLACE(0x1406d4460,leaf::Register_Land_Visibility_Evaluators_YO);
}
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include <cstring>
namespace {
struct Vector3_YO { float X,Y,Z; };
struct Target_Record_YO { std::uint8_t Pad[0x2d8]; Vector3_YO Position; std::uint32_t Id; };
FIELD(Target_Record_YO,Position,0x2d8); FIELD(Target_Record_YO,Id,0x2e4);
struct Interaction_Object_YO { void** VTable; std::uint8_t Pad[0x30]; std::uint8_t Signal[0x18]; std::uint32_t Id; std::uint8_t Gap54[0x24]; Vector3_YO Position; std::uint8_t Gap84[0x6c]; void* Data; std::uint8_t GapF8[8]; Target_Record_YO* Target; };
FIELD(Interaction_Object_YO,Signal,0x38); FIELD(Interaction_Object_YO,Id,0x50); FIELD(Interaction_Object_YO,Position,0x78); FIELD(Interaction_Object_YO,Data,0xf0); FIELD(Interaction_Object_YO,Target,0x100);
struct Dialog_Event_YO { std::int32_t Type; std::uint32_t Padding; game_stl::String Name; std::uint8_t Gap[0xc]; std::uint32_t Tick; };
FIELD(Dialog_Event_YO,Type,0); FIELD(Dialog_Event_YO,Name,8); FIELD(Dialog_Event_YO,Tick,0x34);
struct Timed_State_YO { std::uint8_t Pad[0x50]; std::uint32_t State; std::uint8_t Gap54[4]; void* Target; std::uint8_t Gap60[4]; std::int32_t Deadline; };
FIELD(Timed_State_YO,State,0x50); FIELD(Timed_State_YO,Target,0x58); FIELD(Timed_State_YO,Deadline,0x64);
struct Timed_Type_YO { std::uint8_t Pad[0xa98]; float Duration; }; FIELD(Timed_Type_YO,Duration,0xa98);
struct Timed_Object_YO { std::uint8_t Pad[0x118]; Timed_State_YO* State; std::uint8_t Gap120[0x178]; Timed_Type_YO* Type; };
FIELD(Timed_Object_YO,State,0x118); FIELD(Timed_Object_YO,Type,0x298);
struct Timed_Listener_YO { std::uint8_t Pad[0x10]; Timed_Object_YO* Object; }; FIELD(Timed_Listener_YO,Object,0x10);
struct Frame_YO { std::uint8_t Pad[0x10]; std::int32_t Frame; }; FIELD(Frame_YO,Frame,0x10);
}
#include "game/story/dialog_runtime.hpp"
namespace leaf {
void Handle_Story_Dialog_Event_YO(void* event) {
    auto* e=static_cast<Dialog_Event_YO*>(event);
    if(!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a121f0))) return;
    if(e->Type==0xc) { Process_Tutorial_Commands_YC(e->Tick); return; }
    auto close=[] { Clear_Active_Mode_Pending_MG(); reimpl::original<void(*)()>(0x140105190)(); };
    auto accept=[] { engine::story::Accept_Random_Plot(&engine::story::Random_Plot_Generator()); };
    if(e->Type==0) { close(); if(*reimpl::at<std::uint8_t>(0x140a622e1)) accept(); return; }
    if(e->Type!=1) return;
    if(e->Name.Size==0x1d && std::memcmp(e->Name.c_str(),"IDC_STORY_DIALOG_CLOSE_BUTTON",0x1d)==0) {
        close(); if(*reimpl::at<std::uint8_t>(0x140a622e1)) accept();
    } else if(e->Name.Size==0x17 && std::memcmp(e->Name.c_str(),"IDC_STORY_DIALOG_ACCEPT",0x17)==0) { close(); accept(); }
    else if(e->Name.Size==0x17 && std::memcmp(e->Name.c_str(),"IDC_STORY_DIALOG_CANCEL",0x17)==0) {
        close(); engine::story::Cancel_Random_Plot(&engine::story::Random_Plot_Generator());
    }
}
REIMPL_REPLACE(0x140105270,leaf::Handle_Story_Dialog_Event_YO);
bool Start_Target_Interaction_YO(void* self,void* object,void* target) {
    auto* s=static_cast<Virtual_YO*>(self); auto* o=static_cast<Interaction_Object_YO*>(object); auto* t=static_cast<Interaction_Object_YO*>(target);
    // Signature from call site 0x14071400b: rcx self, entry rdx object/r8 target, al predicate.
    if(!reinterpret_cast<bool(*)(void*,void*,void*)>(s->VTable[5])(self,object,target)) return false;
    if(!Check_Target_With_Script_Override(self,object,target,nullptr) || Check_Target_Exclusion_With_Script_Override(self,object,target,nullptr)) return false;
    if(o->Data && ::leaf::Ratio_110_At_Most_Limit_Entry(o->Data)) return false;
    auto* record=o->Target; if(!record) return false;
    Vector3_YO direction; Direction_To_Euler_BV(&direction,&o->Position,&t->Position);
    direction.X=0; direction.Y=0; Set_Object_Position_Pair(object,&direction.X);
    record->Id=t->Id; float position[4]; auto* source=gameobject::Get_Position_With_Type_Offset(static_cast<GameObjectClass*>(target),position);
    record->Position={source[0],source[1],source[2]}; Set_Interface_46_Value(static_cast<GameObjectClass*>(object),0x35);
    Count_Selected_Behaviors_PU(object,1,1); Change_Object_Animation_YF(object,0x6c,0xffff,0,0.1f,3.0f,0,0,0,0); return true;
}
REIMPL_REPLACE(0x140713ff0,leaf::Start_Target_Interaction_YO);
bool Start_Special_Target_Animation_YO(void* self,void* object,void* target) {
    if(!object || !target) return false;
    Change_Object_Animation_YF(object,0x27,0xffff,0,0.2f,1,0,0,0,0); Remove_Named_Object_Effect(self,object,target,0);
    auto* t=static_cast<Virtual_YO*>(target);
    // Signature from call site 0x1406f76ec: rcx target, edx=0x31; rax behavior.
    auto* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>(t->VTable[2])(target,0x31);
    if(behavior) {
        reimpl::original<void(*)(void*,void*)>(0x1406330f0)(behavior,target);
        void* dispatcher=engine::signals::Get_Dispatcher();
        Dispatch_Optional_Signal_UB(dispatcher,static_cast<Interaction_Object_YO*>(object)->Signal,0x29,0);
    }
    return true;
}
REIMPL_REPLACE(0x1406f7660,leaf::Start_Special_Target_Animation_YO);
void Receive_Timed_Ability_Signal_YO(void* self,void* generator,std::int32_t signal,std::uintptr_t data) {
    if(signal!=10) { reimpl::original<void(*)(void*,void*,std::int32_t,std::uintptr_t)>(0x1404c30c0)(self,generator,signal,data); return; }
    auto* s=static_cast<Timed_Listener_YO*>(self); auto* state=s->Object->State;
    auto* manager=engine::signals::Get_Dispatcher();
    Find_Dword_Key_Or_Return_Self_JZ(manager,generator,reinterpret_cast<std::uintptr_t>(self)==0x18?nullptr:self,10);
    state->Target=nullptr;
    if(Change_Object_Animation_YF(s->Object,0x46,0xffff,0,0,1,0,0,0,0)) state->State=3;
    else {
        state->State=0; auto* frame=*engine::modes::Manager_Field<Frame_YO*,0x38>();
        state->Deadline=static_cast<std::int32_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*s->Object->Type->Duration+static_cast<float>(frame?frame->Frame:0));
    }
}
REIMPL_REPLACE(0x1405944f0,leaf::Receive_Timed_Ability_Signal_YO);
}
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/foundation/random_hash.hpp"
namespace {
struct Audio_Record_YO { game_stl::String Name; std::uint8_t Gap20[0x38]; game_stl::Vector<game_stl::String> Sounds[3]; };
FIELD(Audio_Record_YO,Name,0); FIELD(Audio_Record_YO,Sounds,0x58);
struct Weather_Choice_YO { Audio_Record_YO* Event; float Minimum,Maximum; };
FIELD(Weather_Choice_YO,Event,0); FIELD(Weather_Choice_YO,Minimum,8); FIELD(Weather_Choice_YO,Maximum,0xc);
struct Weather_YO { std::uint8_t Pad[0x30]; std::uint8_t Active; std::uint8_t Gap31[3]; std::uint32_t Weather; float Intensity; std::uint8_t Gap3c[4]; Audio_Record_YO *Loop,*Event; float Minimum,Maximum; std::int32_t Frame; std::uint8_t Gap5c[0x13c]; Weather_Choice_YO Choices[8]; };
FIELD(Weather_YO,Active,0x30); FIELD(Weather_YO,Weather,0x34); FIELD(Weather_YO,Intensity,0x38); FIELD(Weather_YO,Loop,0x40); FIELD(Weather_YO,Event,0x48); FIELD(Weather_YO,Minimum,0x50); FIELD(Weather_YO,Maximum,0x54); FIELD(Weather_YO,Frame,0x58); FIELD(Weather_YO,Choices,0x198);
std::int32_t Audio_Count_YO(Audio_Record_YO* r) { return static_cast<std::int32_t>(r->Sounds[0].size())+static_cast<std::int32_t>(r->Sounds[2].size())+static_cast<std::int32_t>(r->Sounds[1].size()); }
struct Animation_State_YO { std::uint8_t Pad[0x48]; std::uint32_t State; std::uint8_t Gap4c[0x267]; std::uint8_t Busy; };
FIELD(Animation_State_YO,State,0x48); FIELD(Animation_State_YO,Busy,0x2b3);
struct Animation_Type_YO { std::uint8_t Pad[0x5b4]; float Angles[2]; std::uint8_t Gap5bc[0x10ac]; float Speed; };
FIELD(Animation_Type_YO,Angles,0x5b4); FIELD(Animation_Type_YO,Speed,0x1668);
struct Animation_Data_YO { std::uint8_t Pad[0x48]; float Angles[2]; }; FIELD(Animation_Data_YO,Angles,0x48);
struct Animation_Object_YO { void** VTable; std::uint8_t Pad[0x30]; std::uint8_t Signal[0x18]; std::uint8_t Gap50[0x58]; Animation_State_YO* State; std::uint8_t GapB0[0x40]; Animation_Data_YO* Data; std::uint8_t GapF8[0x1a0]; Animation_Type_YO* Type; std::uint8_t Gap2a0[0x9d]; std::uint8_t AngleIndex; std::uint8_t Gap33e[0x1d]; std::uint8_t CargoIndex; std::uint8_t Gap35c[0x45]; std::uint8_t Flags; };
FIELD(Animation_Object_YO,Signal,0x38); FIELD(Animation_Object_YO,State,0xa8); FIELD(Animation_Object_YO,Data,0xf0); FIELD(Animation_Object_YO,Type,0x298); FIELD(Animation_Object_YO,AngleIndex,0x33d); FIELD(Animation_Object_YO,CargoIndex,0x35b); FIELD(Animation_Object_YO,Flags,0x3a1);
struct Animation_Behavior_YO { void** VTable; std::uint8_t Pad[0x20]; Animation_Object_YO* Object; }; FIELD(Animation_Behavior_YO,Object,0x28);
struct Production_Type_YO { std::uint8_t Pad[0x86c]; std::int32_t Count; std::uint8_t Gap[0x69c]; std::uint32_t Flag; };
FIELD(Production_Type_YO,Count,0x86c); FIELD(Production_Type_YO,Flag,0xf0c);
struct Production_Object_YO { void** VTable; std::uint8_t Pad[0xc8]; void* Production; }; FIELD(Production_Object_YO,Production,0xd0);
struct Production_Context_YO { std::uint8_t Pad[0x28]; void* Player; }; FIELD(Production_Context_YO,Player,0x28);
struct Production_Perception_YO { std::uint8_t Pad[0x18]; game_stl::Vector<Virtual_YO*> Objects[6]; std::uint8_t GapA8[0x128]; Production_Context_YO* Context; };
FIELD(Production_Perception_YO,Objects,0x18); FIELD(Production_Perception_YO,Context,0x1d0);
}
namespace leaf {
void Start_Weather_Audio_YO(void* self,std::uint32_t weather,float intensity,std::uint32_t choice) {
    if(weather>4 || 0.0f>intensity || intensity>1.0f || choice>7) return;
    auto* s=static_cast<Weather_YO*>(self);
    if(s->Active==1) {
        if(weather==s->Weather) { if(intensity!=s->Intensity) Weather_Fade_To_YD(self,intensity); return; }
        if(s->Loop) { Fade_Out_Weather_Loop(self,s->Loop); s->Loop=nullptr; }
    }
    auto* loop=static_cast<Audio_Record_YO*>(Find_Weather_Audio_Loop_CV(self,weather,intensity));
    if(loop && Audio_Count_YO(loop)>0) {
        Debug_Printf_RZ("WeatherAudioManagerClass::Fade_In_New_Loop(): %s\n",loop->Name.c_str());
        Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),loop,3.0f,0,0);
    }
    std::uint32_t first=0,second=0;
    auto* event=static_cast<Audio_Record_YO*>(Find_Weather_Audio_Event_CV(self,weather,intensity,&first,&second));
    if(event && Audio_Count_YO(event)<0) event=nullptr;
    float low,high; std::memcpy(&low,&first,4); std::memcpy(&high,&second,4);
    if(weather==0 || intensity==0) {
        event=s->Choices[choice].Event;
        if(event) { low=s->Choices[choice].Minimum; high=s->Choices[choice].Maximum; }
        else { low=0; high=0; }
    }
    s->Intensity=intensity; s->Minimum=low; s->Maximum=high; s->Active=1; s->Weather=weather; s->Loop=loop; s->Event=event;
    const auto delay=foundation::random_range(foundation::Free_Random_State_Field<std::uint32_t>(),low,high);
    s->Frame=static_cast<std::int32_t>(delay*static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()));
}
REIMPL_REPLACE(0x140323110,leaf::Start_Weather_Audio_YO);
void Update_Animation_Transition_YO(void* self,std::uint8_t enabled) {
    auto* s=static_cast<Animation_Behavior_YO*>(self); auto* o=s->Object; auto* state=o->State; if(!state) return;
    if(!enabled) {
        if(o->CargoIndex!=0xff) {
            // Signature from call site 0x14061d4a7: rcx object, edx=0x29, rax behavior.
            auto* cargo=reinterpret_cast<void*(*)(void*,std::uint32_t)>(o->VTable[2])(o,0x29);
            if(gameobject::Tactical_Build_Reference(cargo,s->Object)) return;
            if(gameobject::Tactical_Object_Reference(cargo,s->Object)) return;
        }
        if(state->State-0x18u<2 || state->Busy) tiny::Set_Dword_Field<0x48>(state,0x1a);
        return;
    }
    if(state->State==0x18 || state->State==0x19) return;
    std::int32_t repeats=0;
    if(state->State==0x1a) {
        const auto frame=gameobject::Get_Unknown2A0_Float_Or_Minus_One(reinterpret_cast<GameObjectClass*>(o));
        const auto count=reimpl::original<std::int32_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(0x140395570)(s->Object,0,0,0);
        const auto remaining=count+~static_cast<std::int32_t>(frame); if(remaining>=0) repeats=remaining;
        o=s->Object;
        if(o->AngleIndex!=0xff && !Angles_Equal_Within_Tolerance_BZ(o->Type->Angles,o->Data->Angles)) {
            tiny::Set_Dword_Field<0x48>(state,0x19);
            // Signature from call site 0x14061d3c8: rcx object, edx=11.
            auto* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>(s->Object->VTable[2])(s->Object,11);
            reimpl::original<void(*)(void*,std::uint8_t)>(0x1406319d0)(behavior,0);
            auto* signal=s->Object?s->Object->Signal:nullptr;
            auto* manager=engine::signals::Get_Dispatcher(); Dispatch_Optional_Signal_UB(manager,signal,0x29,0); return;
        }
    }
    if((o->Flags&0x40) || state->Busy) return;
    // Signature from call site 0x14061d42f: rcx self, edx=0, slot 40, return ignored.
    reinterpret_cast<void(*)(void*,std::uint32_t)>(s->VTable[40])(self,0);
    tiny::Set_Dword_Field<0x48>(state,0x18);
    Change_Object_Animation_YF(s->Object,0x19,0xffff,0,(0x1.110a14p-5f),s->Object->Type->Speed,repeats,0,0,0);
}
REIMPL_REPLACE(0x14061d300,leaf::Update_Animation_Transition_YO);
float Average_Production_Time_YO(void* self,void* type,std::uint32_t category,std::uint8_t queue) {
    if(category>=6) return (0x1.bc16d6p+59f);
    auto* s=static_cast<Production_Perception_YO*>(self); auto* t=static_cast<Production_Type_YO*>(type);
    Refresh_Perception_Cache_YA(self,static_cast<std::int32_t>(category),0);
    std::int32_t matched=0; float sum=0;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Objects[category].size());++i) {
        auto* receiver=s->Objects[category].First[i];
        // Signatures from call sites 0x140664297/2a8/31d: slot 6 rcx only, slot 2 rcx + edx kind.
        auto* object=static_cast<Production_Object_YO*>(reinterpret_cast<void*(*)(void*)>(receiver->VTable[6])(receiver));
        auto* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->VTable[2])(object,3);
        if(!Global_Kind_Or_Owner_Flag_Entry(reinterpret_cast<std::uintptr_t>(behavior),object)) continue;
        const float base=Slot2_Child_Or_Scaled_890(type,object);
        if(!object->Production || !Can_Produce_Type_WC(s->Context->Player,type,object,0,1,nullptr,nullptr)) continue;
        float time;
        if(queue) {
            auto* production=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->VTable[2])(object,6);
            const bool ordinary=t->Count<=0 || (t->Flag==0 && !leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x5f,-1));
            time=Sum_Production_Intervals_CA(reinterpret_cast<std::uintptr_t>(production),object,ordinary?1:0);
        } else {
            const bool ordinary=t->Count<=0 || (t->Flag==0 && !leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x5f,-1));
            auto* production=Pointer_Pair_At_38(object->Production,ordinary?1:0); time=Sum_Production_Timing_TC(production,1,nullptr);
        }
        ++matched; sum=sum+(base+time);
    }
    return matched?sum/static_cast<float>(matched):(0x1.bc16d6p+59f);
}
REIMPL_REPLACE(0x140664210,leaf::Average_Production_Time_YO);
}
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include <intrin.h>
#include <cmath>
namespace {
struct Movement_State_YO { std::uint8_t Pad[0x48]; std::uint32_t State; std::uint8_t Gap[0x9c]; float Turn,Remaining,Previous,Frame; std::uint8_t GapF8[0xf8]; void* Command; std::uint8_t Gap1f8[0xbb]; std::uint8_t Busy; };
FIELD(Movement_State_YO,State,0x48); FIELD(Movement_State_YO,Turn,0xe8); FIELD(Movement_State_YO,Remaining,0xec); FIELD(Movement_State_YO,Previous,0xf0); FIELD(Movement_State_YO,Frame,0xf4); FIELD(Movement_State_YO,Command,0x1f0); FIELD(Movement_State_YO,Busy,0x2b3);
struct Movement_Type_YO { std::uint8_t Pad[0x30]; std::uint8_t AnimationMode; std::uint8_t Gap31[4]; std::uint8_t Segmented; };
FIELD(Movement_Type_YO,AnimationMode,0x30); FIELD(Movement_Type_YO,Segmented,0x35);
struct Movement_Object_YO { void** VTable; std::uint8_t Pad[0x70]; Vector3_YO Position,Angles; std::uint8_t Gap90[0x18]; Movement_State_YO* State; std::uint8_t GapB0[0x1e8]; Movement_Type_YO* Type; std::uint8_t Gap2a0[0x101]; std::uint8_t Flags; };
FIELD(Movement_Object_YO,Position,0x78); FIELD(Movement_Object_YO,Angles,0x84); FIELD(Movement_Object_YO,State,0xa8); FIELD(Movement_Object_YO,Type,0x298); FIELD(Movement_Object_YO,Flags,0x3a1);
struct Movement_Behavior_YO { void** VTable; std::uint8_t Pad[0x20]; Movement_Object_YO* Object; }; FIELD(Movement_Behavior_YO,Object,0x28);
struct Terrain_Mode_YO { void** VTable; std::uint8_t Pad[0x330]; void* Terrain; }; FIELD(Terrain_Mode_YO,Terrain,0x338);
struct Animation_Request_YO { std::uint8_t Pad[0x1c]; float Duration; std::uint8_t Tail[0x10]; }; FIELD(Animation_Request_YO,Duration,0x1c); static_assert(sizeof(Animation_Request_YO)==0x30);
struct Fade_State_YO { std::uint8_t Pad[0x290]; float Value,Target,Velocity; std::uint8_t Gap29c[4]; float Frequency; std::uint8_t Gap2a4[4]; float Color[4]; std::int32_t Countdown; };
FIELD(Fade_State_YO,Value,0x290); FIELD(Fade_State_YO,Target,0x294); FIELD(Fade_State_YO,Velocity,0x298); FIELD(Fade_State_YO,Frequency,0x2a0); FIELD(Fade_State_YO,Color,0x2a8); FIELD(Fade_State_YO,Countdown,0x2b8);
struct Fade_Object_YO { std::uint8_t Pad[0x100]; Fade_State_YO* Fade; std::uint8_t Gap108[0x190]; void* Type; void* Model; };
FIELD(Fade_Object_YO,Fade,0x100); FIELD(Fade_Object_YO,Type,0x298); FIELD(Fade_Object_YO,Model,0x2a0);
struct Fade_Behavior_YO { void** VTable; std::uint8_t Pad[0x170]; float Color[4]; }; FIELD(Fade_Behavior_YO,Color,0x178);
struct Visibility_YO { std::uint8_t Pad[0x31]; std::uint8_t Flags; }; FIELD(Visibility_YO,Flags,0x31);
}
namespace leaf {
bool Update_Landing_Animation_YO(void* self) {
    auto* s=static_cast<Movement_Behavior_YO*>(self);
    const auto group=gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(s->Object));
    const auto status= ::gameobject::Object_Animation_State_Raw(s->Object,0,0,0);
    auto animate=[&](int g,std::uint8_t mode) { Change_Object_Animation_YF(s->Object,g,0xffff,mode,(0.03333f*3.0f),1,0,0,0,0); };
    if(group==0x31) { animate(0x32,0); Set_Engine_Moving_Audio_BU(s->Object,0); }
    else if(group==0x32) animate(0x33,1);
    else if(group==0x33) {
        auto position=s->Object->Position; auto* mode=*engine::modes::Manager_Field<Terrain_Mode_YO*,0x38>();
        // Signature from call site 0x140641f09: rcx mode, eax id.
        if(reinterpret_cast<std::int32_t(*)(void*)>(mode->VTable[28])(mode)==1) {
            mode=*engine::modes::Manager_Field<Terrain_Mode_YO*,0x38>(); if(!mode->Terrain) return true;
            const auto height=Terrain_Bilinear_Height_CE(mode->Terrain,position.X,position.Y);
            if(position.Z>height) {
                auto delta=position.Z-height; const auto speed=::leaf::Scaled_Field_3A0_By_Mode(s->Object->Type);
                delta=delta<speed?delta:speed; position.Z=position.Z-delta;
            } else position.Z=height;
            const auto distance=foundation::Absolute(static_cast<double>(position.Z-height));
            // COMISS epsilon,distance; JB excludes unordered too.
            if(0.01f>=static_cast<float>(distance)) animate(0x34,0);
            Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(s->Object),&position.X,0);
        }
    } else if(group==0x34 && static_cast<std::uint32_t>(status)==2 && s->Object->State) {
        tiny::Set_Dword_Field<0x48>(s->Object->State,0x16);
        auto* type=s->Object->Type; const auto g=Get_Dominant_Relation_WC(s->Object);
        Change_Object_Animation_YF(s->Object,g,0,type->AnimationMode,(0.03333f*3.0f),1,0,0,0,0);
        // Signature from call site 0x140641ebe: rcx self, rdx position, slot 95.
        reinterpret_cast<void(*)(void*,void*)>(s->VTable[95])(self,&s->Object->Position); return false;
    }
    return true;
}
REIMPL_REPLACE(0x140641df0,leaf::Update_Landing_Animation_YO);
bool Update_Movement_Animation_YO(void* self,std::uint32_t* error) {
    auto* s=static_cast<Movement_Behavior_YO*>(self); auto* state=s->Object->State; auto* type=s->Object->Type;
    if(!state || !type) { *error=0x80650001; return true; }
    if(state->Command) Copy_Global_Frame_RZ(state->Command);
    if(!type->Segmented) {
        const float remaining=state->Remaining;
        // Signature from call site 0x14061f76d: rcx self, xmm0 speed, slot 92.
        const auto speed=reinterpret_cast<float(*)(void*)>(s->VTable[92])(self);
        if(speed>0 && (0.03333f*15.0f)>(remaining/speed)*0.03333f) {
            const auto group=gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(s->Object));
            if(!reimpl::original<bool(*)(std::int32_t)>(0x14027b5e0)(group) && !(s->Object->Flags&2) && !state->Busy) {
                auto* current=s->Object->Type; auto g=Get_Dominant_Relation_WC(s->Object);
                Change_Object_Animation_YF(s->Object,g,0,current->AnimationMode,*engine::config::Game_Constants_Field<float,0x1510>(),1,0,0,0,0);
            }
        }
        if(speed>=remaining || std::isnan(speed) || std::isnan(remaining)) { tiny::Set_Dword_Field<0x48>(state,0x15); return false; }
    } else {
        Get_Dominant_Relation_WC(s->Object); auto desired=Get_Dominant_Relation_WC(s->Object);
        const auto group=gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(s->Object));
        if(((static_cast<std::uint32_t>(group)-2)&0xffffffbeu)==0 && group!=3) {
            const auto segments=reimpl::original<std::uint32_t(*)(void*)>(0x14061d220)(self);
            if(segments) {
                const auto frames=reimpl::original<std::uint32_t(*)(void*,std::int32_t)>(0x14038f9e0)(s->Object,2);
                const auto perSegment=static_cast<float>(frames/segments);
                const auto frame=gameobject::Get_Unknown2A0_Float_Or_Minus_One(reinterpret_cast<GameObjectClass*>(s->Object));
                Animation_Request_YO request; Init_Record30_Default(&request); Copy_Animation_Request_SX(s->Object,&request);
                const auto quotient=frame/perSegment;
                desired=static_cast<std::int32_t>(static_cast<std::uint32_t>(static_cast<std::int64_t>(quotient))%segments)+0x11;
                const auto residual=frame-static_cast<float>(static_cast<std::int32_t>(quotient)*static_cast<std::int32_t>(perSegment));
                if(!(request.Duration>=residual)) { Reset_Animation_Request_OS(&request); Advance_Movement_Along_Path_VG(self); return true; }
                s->Object->State->Frame=residual; Reset_Animation_Request_OS(&request);
            }
        } else desired=group==0x10?0x11:group;
        if(gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(s->Object))==desired) {
            if(reimpl::original<bool(*)(void*)>(0x14039a180)(s->Object)) { tiny::Set_Dword_Field<0x48>(state,0x15); return false; }
        } else {
            const auto old=state->Remaining; const auto factor=Movement_Time_Factor_PT(type,s->Object);
            Change_Object_Animation_YF(s->Object,desired,0,0,0,factor,0,0,0,0);
            reimpl::original<void(*)(void*,float,std::uint8_t)>(0x1403a7b30)(s->Object,factor+state->Frame,0); state->Previous=old;
        }
    }
    Advance_Movement_Along_Path_VG(self); return true;
}
REIMPL_REPLACE(0x14061f510,leaf::Update_Movement_Animation_YO);
void Update_Object_Fade_YO(void* self,void* object,std::int32_t revealer) {
    if(!object) return; auto* o=static_cast<Fade_Object_YO*>(object); auto* f=o->Fade; if(!f) return;
    auto* s=static_cast<Fade_Behavior_YO*>(self);
    (void)engine::graphics::Lazy_Color_Data(engine::graphics::Lazy_Color::Object_Fade);
    const bool wasZero=0.01f>f->Value-0.0f && 0.01f>0.0f-f->Value;
    const auto frequency=f->Frequency*2.0f; const auto x=frequency*(*engine::simulation::Synchronizer_Field<float,0x24>());
    const auto damping=1.0f/((x*0.48f*x+(x+1.0f))+x*0.235f*x*x);
    const auto difference=f->Value-f->Target; const auto step=(difference*frequency+f->Velocity)*(*engine::simulation::Synchronizer_Field<float,0x24>());
    const auto value=(step+difference)*damping+f->Target;
    f->Velocity=(f->Velocity-step*frequency)*damping; f->Value=value;
    const bool isZero=0.01f>value-0.0f && 0.01f>0.0f-value;
    engine::graphics::Blend_From_Lazy_Color(f->Color,s->Color,value,engine::graphics::Lazy_Color::Object_Fade);
    if(f->Countdown) {
        --f->Countdown;
        if(f->Countdown<=0) {
            // Signature from call site 0x1405930c5: rcx self, rdx object, r8d=3, slot 15.
            reinterpret_cast<void(*)(void*,void*,std::uint32_t)>(s->VTable[15])(self,object,3);
        } else {
            Update_Stealth_Reveal_YA(object,revealer);
            if(o->Model) { auto* visibility=static_cast<Visibility_YO*>(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(o->Model))); if(visibility) visibility->Flags&=0xfe; }
        }
    }
    if(f->Target==0 && wasZero && !isZero && o->Model && leaf::Classify_Model_Shadow_AC(o->Type)==2) {
        auto* visibility=static_cast<Visibility_YO*>(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(o->Model))); if(visibility) visibility->Flags|=1;
    }
}
REIMPL_REPLACE(0x140592e80,leaf::Update_Object_Fade_YO);
}
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
namespace {
struct Override_Record_YO { std::uint8_t Record[0x68]; }; static_assert(sizeof(Override_Record_YO)==0x68);
// Original inlined strings allocate 32 bytes even where the named text includes its terminator in Size.
game_stl::String Heap_Text_YO(std::uintptr_t address,std::uint64_t size) {
    game_stl::String text; text.Pointer=static_cast<char*>(game_stl::Game_New(0x20)); text.Size=size; text.Capacity=0x1f;
    std::memcpy(text.Pointer,reimpl::at<char>(address),size); text.Pointer[size]=0; return text;
}
struct Named_Type_YO { std::uint8_t Pad[0x140]; game_stl::WString Name; }; FIELD(Named_Type_YO,Name,0x140);
struct Named_Object_YO { void** VTable; std::uint8_t Pad[0x50]; std::int32_t Owner; std::uint8_t Gap5c[0x23c]; Named_Type_YO* Type; };
FIELD(Named_Object_YO,Owner,0x58); FIELD(Named_Object_YO,Type,0x298);
}
namespace leaf {
void Show_Neutralize_Hero_Dialog_YO(void* records,std::uint32_t mode,void* context) {
    if(*reimpl::at<std::uint8_t>(0x140a620a0)) return;
    auto* dst=reimpl::at<game_stl::Vector<Override_Record_YO>>(0x140a620b0); auto* src=static_cast<game_stl::Vector<Override_Record_YO>*>(records);
    if(src!=dst) {
        auto* first=src->First; auto* end=src->Last; const auto count=src->size(); auto old=dst->size();
        if(old<count) {
            if(dst->capacity()<count) { Reset_Record104_Capacity_SK(dst,count); old=0; }
            auto* middle=first+old; auto* out=dst->First;
            while(first!=middle) { Assign_Override_Record_UC(out,first); ++out; ++first; }
            out=dst->Last;
            while(middle!=end) { Construct_Key_List_Copy_TZ(out,middle); ++out; ++middle; }
            dst->Last=out;
        } else {
            auto* newEnd=dst->First+count; auto* out=dst->First;
            while(first!=end) { Assign_Override_Record_UC(out,first); ++out; ++first; }
            auto* oldEnd=dst->Last; for(auto* p=newEnd;p!=oldEnd;++p) Destroy_List_Record_KL(p); dst->Last=newEnd;
        }
    }
    *reimpl::at<std::uint32_t>(0x140a11b6c)=mode; *reimpl::at<void*>(0x140a620a8)=context;
    auto name=Heap_Text_YO(0x1408162a8,0x1a);
    *reimpl::at<std::uint32_t>(0x140a11b68)=Create_Named_Dialog_UZ(engine::ui::Primary_GUI_Field<void,0>(),&name,reimpl::at<void>(0x1400d2250),0,1,1,1);
    game_stl::Tidy(&name);
    if(*reimpl::at<std::int32_t>(0x140a11b68)==-1) { *reimpl::at<std::uint8_t>(0x140a620a0)=0; return; }
    *reimpl::at<std::uint8_t>(0x140a620a0)=1; Fill_Neutralize_Hero_List_YC();
}
REIMPL_REPLACE(0x1400d1f00,leaf::Show_Neutralize_Hero_Dialog_YO);
bool Sabotage_Production_YO(void*,void* source,void* target,std::int32_t index) {
    if(!source || !target) return false; auto* t=static_cast<Named_Object_YO*>(target); auto* s=static_cast<Named_Object_YO*>(source);
    // Signature from call site 0x1405b2f9d: rcx target, edx=6, entry r8 target/r9 index.
    auto* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t,void*,std::int32_t)>(t->VTable[2])(target,6,target,index);
    if(!behavior) return false; std::int32_t owner=-1;
    auto* item=static_cast<Named_Type_YO*>(Get_First_Recharge_Entry_BU(behavior,target,index,nullptr,nullptr,&owner)); if(!item) return false;
    void* player=nullptr; if(owner!=-1) player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),owner);
    const bool result=Cancel_First_Task_YA(behavior,target,index,player,0); if(!result) return false;
    bool friendly=s->Owner==Current_Pointer_Field_4C(::players::Primary_Field<void>());
    if(!friendly) { auto* cached=static_cast<Cached_Owner_YO*>(Get_Cached_Owner_Value_KR(target)); if(cached->Index!=Current_Pointer_Field_4C(::players::Primary_Field<void>())) return true; }
    engine::abilities::Notify_Sabotage(
        friendly ? L"%ls sabotaged production of %ls on %ls."
                 : L"Enemy agent %ls sabotaged production of %ls on %ls.",
        s->Type->Name.c_str(), item->Name.c_str(), t->Type->Name.c_str());
    return true;
}
REIMPL_REPLACE(0x1405b2f50,leaf::Sabotage_Production_YO);
}
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
namespace {
struct Path_Record_YO { Vector3_YO Position; std::uint8_t Rest[0x28]; }; static_assert(sizeof(Path_Record_YO)==0x34); FIELD(Path_Record_YO,Position,0);
struct Path_Query_YO { Vector3_YO Start,End; std::uint32_t Values[8]; float Clearance; std::uint8_t Flags[6]; };
FIELD(Path_Query_YO,Start,0); FIELD(Path_Query_YO,End,0xc); FIELD(Path_Query_YO,Values,0x18); FIELD(Path_Query_YO,Clearance,0x38); FIELD(Path_Query_YO,Flags,0x3c);
struct Path_Owner_YO { std::uint8_t Pad[0x140]; float Clearance; std::uint8_t Gap[3]; std::uint8_t Flag3; std::uint8_t Gap148; std::uint8_t Flag5; };
FIELD(Path_Owner_YO,Clearance,0x140); FIELD(Path_Owner_YO,Flag3,0x147); FIELD(Path_Owner_YO,Flag5,0x149);
struct Path_Storage_YO { game_stl::Vector<Path_Record_YO> Records; std::uint8_t Tail[0x30]; }; static_assert(sizeof(Path_Storage_YO)==0x48); FIELD(Path_Storage_YO,Records,0);
void Append_Triple_YO(game_stl::Vector<Vector3_YO>& v,const Vector3_YO& value) { if(v.Last==v.End) leaf::Insert_Triple_Vector_TB(&v,v.Last,&value); else { *v.Last=value; ++v.Last; } }
}
namespace leaf {
std::uint32_t Refine_Path_Clearance_YO(void* self,const void* input,void* output) {
    auto* source=static_cast<const Path_Query_YO*>(input); auto* path=static_cast<game_stl::Vector<Path_Record_YO>*>(output); auto* s=static_cast<Path_Owner_YO*>(self);
    Path_Query_YO query; query.Start=source->Start; query.End=source->End;
    for(int i=0;i<8;++i) query.Values[i]=source->Values[i];
    query.Clearance=0; for(int i=0;i<6;++i) query.Flags[i]=source->Flags[i];
    const float clearance=source->Clearance; const auto flag3=source->Flags[3],flag5=source->Flags[5];
    if(clearance>0) { query.Flags[3]=0; query.Flags[5]=0; }
    if(!Begin_Path_Query_YF(self,&query,output)) return 0;
    if(!(clearance>0)) return 1;
    s->Clearance=clearance; query.Clearance=clearance;
    Path_Storage_YO temporary; Init_Default_Record(&temporary); game_stl::Vector<Vector3_YO> triples{};
    bool pending=false,result=true; std::int32_t start=0;
    if(static_cast<std::uint32_t>(path->size())>1) {
        std::uint32_t next=1;
        do {
            const auto previous=next-1;
            auto from=static_cast<Path_Record_YO*>(Get_Entry_Clamped(path,previous))->Position;
            auto to=static_cast<Path_Record_YO*>(Get_Entry_Clamped(path,next))->Position; ++next;
            const bool flush=next==static_cast<std::uint32_t>(path->size()) && pending;
            const auto available=Sample_Minimum_Path_Clearance_CM(self,&from.X,&to.X);
            if(available>=clearance-0.1f || flush) {
                if(pending) {
                    pending=false; query.Start=static_cast<Path_Record_YO*>(Get_Entry_Clamped(path,static_cast<std::uint32_t>(start)))->Position;
                    query.End=flush?to:from;
                    if(!Begin_Path_Query_YF(self,&query,&temporary)) { result=false; break; }
                    if(static_cast<std::uint32_t>(temporary.Records.size())!=0) {
                        std::uint32_t j=0; do { auto* r=static_cast<Path_Record_YO*>(Get_Entry_Clamped(&temporary,j)); Append_Triple_YO(triples,r->Position); ++j; } while(j<static_cast<std::uint32_t>(temporary.Records.size()));
                    }
                } else Append_Triple_YO(triples,from);
            } else if(!pending) { pending=true; start=static_cast<std::int32_t>(previous); }
        } while(next<static_cast<std::uint32_t>(path->size()));
    }
    if(result) {
        if(triples.size()!=0 && static_cast<std::int32_t>(path->size())!=0) {
            const auto last=static_cast<Path_Record_YO*>(Get_Entry_Clamped(path,static_cast<std::uint32_t>(path->size())-1))->Position;
            auto& old=triples.Last[-1]; if(old.X!=last.X || old.Y!=last.Y || old.Z!=last.Z) Append_Triple_YO(triples,last);
        }
        s->Clearance=clearance; s->Flag5=flag5; s->Flag3=flag3; Build_Path_Records_VV(self,&triples,output);
    }
    Free_Vector_YO(triples); reinterpret_cast<LocomotorSubObject*>(&temporary)->~LocomotorSubObject(); return result?1u:0u;
}
REIMPL_REPLACE(0x1405a2830,leaf::Refine_Path_Clearance_YO);
}
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
namespace {
struct Turn_Type_YO { std::uint8_t Pad[0x36]; std::uint8_t Segmented; }; FIELD(Turn_Type_YO,Segmented,0x36);
struct Turn_Path_YO { std::uint8_t Pad[0x6d]; std::uint8_t Flag; }; FIELD(Turn_Path_YO,Flag,0x6d);
float Wrap_Angle_YO(float value) { return ::Wrap_Degrees_180(value); }
}
namespace leaf {
bool Update_Turn_Animation_YO(void* self) {
    auto* s=static_cast<Movement_Behavior_YO*>(self); auto* state=s->Object->State; if(!state) return true;
    auto amount=state->Turn; if(!(amount>0)) amount=Scaled_Field_38C_By_Mode(s->Object->Type);
    const auto old=s->Object->Angles;
    auto* path=collision::Collision_Last_Ticket(s->Object->State);
    float desired[4]; Compute_Path_Angles_UC(self,desired,path);
    auto current=s->Object->Angles; float difference[4]; Subtract_Euler_Once_CE(desired,difference,&current.X);
    const auto delta=Wrap_Angle_YO(difference[2]); auto angle=Wrap_Angle_YO(current.Z);
    if(delta>0) {
        if(delta>amount) { angle=angle+amount; amount=0; } else { angle=angle+delta; amount=amount-delta; }
    } else {
        if(-delta>amount) { angle=angle-amount; amount=0; } else { angle=angle+delta; amount=delta+amount; }
    }
    float rotation[3]={0,0,Wrap_Degrees_To_0_360(angle)}; Set_Object_Position_Pair(s->Object,rotation);
    // Signature from call site 0x1406428b9: rcx self, rdx object position, slot 95.
    reinterpret_cast<void(*)(void*,void*)>(s->VTable[95])(self,&s->Object->Position);
    const bool more=amount>0;
    auto* active=static_cast<Turn_Path_YO*>(collision::Collision_Last_Ticket(state));
    const auto group=gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(s->Object));
    const auto finished=Is_Animation_At_End_ST(s->Object);
    if(!more || finished || active) {
        // Original two-level jump table 0x140642bd0/bd8 selects cases 3,4,21..24.
        switch(group) { case 3: case 4: case 21: case 22: case 23: case 24: if(!finished) return true; }
        if((!active || active->Flag) && !more) {
            auto* type=static_cast<Turn_Type_YO*>(static_cast<void*>(s->Object->Type));
            if(!type->Segmented) {
                if(!reimpl::original<std::uint32_t(*)(void*,std::int32_t)>(0x14038f9e0)(s->Object,3)) return true;
                if(reimpl::original<bool(*)(void*,std::int32_t)>(0x14061df80)(self,group)) return true;
                Subtract_Euler_Once_CE(desired,difference,&old.X);
                const auto absolute=foundation::Absolute(static_cast<double>(difference[2]));
                const auto rate=reimpl::original<float(*)(void*)>(0x140640af0)(self);
                auto duration=(static_cast<float>(absolute)/rate)*0.03333f;
                const auto maximum=*engine::config::Game_Constants_Field<float,0x1528>(); duration=duration<maximum?duration:maximum;
                const auto wrapped=Wrap_Angle_YO(difference[2]);
                Change_Object_Animation_YF(s->Object,(wrapped<0 || std::isnan(wrapped))?4:3,0xffff,0,duration,1,0,0,0,0);
            } else {
                auto* last=collision::Collision_Last_Ticket(s->Object->State);
                float nextAngles[4]; Compute_Path_Angles_UC(self,nextAngles,last);
                Subtract_Euler_Once_CE(nextAngles,rotation,&s->Object->Angles.X);
                Get_Dominant_Relation_WC(s->Object);
                auto turn=rotation[2]; auto speed=Scaled_Field_38C_By_Mode(s->Object->Type);
                if(!(turn<180.0f) && !std::isnan(turn)) turn=-(360.0f-turn);
                std::int32_t animation=0;
                if(turn<0) {
                    if(!(turn>-speed)) {
                        if(!(turn<=-22.5f)) { speed=(speed*0.25f)*(turn/-11.25f); animation=24; }
                        else if(!(turn<=-45.0f)) { speed=speed*0.5f; animation=23; } else animation=4;
                    }
                } else {
                    if(!(speed>turn)) {
                        if(22.5f>turn) { speed=(speed*0.25f)*(turn/11.25f); animation=22; }
                        else if(45.0f>turn) { speed=speed*0.5f; animation=21; } else animation=3;
                    }
                }
                s->Object->State->Turn=speed;
                if(reimpl::original<bool(*)(std::int32_t)>(0x14027b5e0)(animation)) goto stop;
                const auto factor=reimpl::original<float(*)(void*)>(0x1403736a0)(type);
                Change_Object_Animation_YF(s->Object,animation,0xffff,0,(0.03333f*6.0f),factor,0,0,0,0);
            }
            return true;
        }
    }
stop:
    tiny::Set_Dword_Field<0x48>(state,0x11); return false;
}
REIMPL_REPLACE(0x140642740,leaf::Update_Turn_Animation_YO);
}
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_lv/leaf_api_lv.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include <d3d9.h>
#include "game/render/terrain_water.hpp"
namespace leaf {
bool Build_Terrain_Overlay_Mesh_YO(void* self,void* terrain) {
    return engine::graphics::Build_Terrain_Water_Mesh(self,terrain);
}
}
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
namespace {
struct Rect_YO { float X,Y,Width,Height; };
struct Pixel_Rect_YO { std::uint32_t X,Y,Width,Height; };
// GUIGadgetTrackbarSliderClass, vtable 0x14084f2b0, slot 14.
struct Slider_YO {
    void** VTable; std::uint8_t Pad08[8]; game_stl::String Name; std::int32_t Kind;
    std::uint8_t Pad34[0x44]; std::uint8_t Enabled; std::uint8_t Pad79[7]; void** Callbacks;
    std::uint8_t Pad88[8]; std::uint8_t Dragging; std::uint8_t Pad91[0xb]; float Progress,Steps;
    std::uint8_t Hover; std::uint8_t PadA5[3]; std::int32_t Selected; std::uint8_t PadAC[4];
    Rect_YO Region,Left,Right; std::uint8_t PadE0[0x18];
    Virtual_YO Thumb; std::uint8_t Pad100[0x88]; Virtual_YO RightImage; std::uint8_t Pad190[0x88];
    Virtual_YO LeftImage; std::uint8_t Pad220[0x1a8];
    Pixel_Rect_YO RightNormal,RightHover,RightPressed,LeftNormal,LeftHover,LeftPressed;
};
FIELD(Slider_YO,Name,0x10); FIELD(Slider_YO,Kind,0x30); FIELD(Slider_YO,Enabled,0x78); FIELD(Slider_YO,Callbacks,0x80);
FIELD(Slider_YO,Dragging,0x90); FIELD(Slider_YO,Progress,0x9c); FIELD(Slider_YO,Steps,0xa0); FIELD(Slider_YO,Hover,0xa4); FIELD(Slider_YO,Selected,0xa8);
FIELD(Slider_YO,Region,0xb0); FIELD(Slider_YO,Left,0xc0); FIELD(Slider_YO,Right,0xd0); FIELD(Slider_YO,Thumb,0xf8); FIELD(Slider_YO,RightImage,0x188); FIELD(Slider_YO,LeftImage,0x218);
FIELD(Slider_YO,RightNormal,0x3c8); FIELD(Slider_YO,RightHover,0x3d8); FIELD(Slider_YO,RightPressed,0x3e8); FIELD(Slider_YO,LeftNormal,0x3f8); FIELD(Slider_YO,LeftHover,0x408); FIELD(Slider_YO,LeftPressed,0x418);
struct Slider_Input_YO { std::int32_t Type; float Point[2]; std::uint8_t Pad0c[0xc]; float Progress; };
FIELD(Slider_Input_YO,Type,0); FIELD(Slider_Input_YO,Point,4); FIELD(Slider_Input_YO,Progress,0x18);
struct Slider_Event_YO {
    std::int32_t Type; std::uint8_t Pad04[4]; game_stl::String Name; std::uint8_t Flag; std::uint8_t Pad29[3];
    std::uint32_t Data[3]; float Progress; std::uint8_t Pad3c[4]; game_stl::WString Text; std::uint64_t Tail[2];
};
FIELD(Slider_Event_YO,Type,0); FIELD(Slider_Event_YO,Name,8); FIELD(Slider_Event_YO,Flag,0x28); FIELD(Slider_Event_YO,Data,0x2c); FIELD(Slider_Event_YO,Progress,0x38); FIELD(Slider_Event_YO,Text,0x40); FIELD(Slider_Event_YO,Tail,0x60); static_assert(sizeof(Slider_Event_YO)==0x70);
float Slider_Clamp_YO(float x) { x=x>0.0f?x:0.0f; return x<1.0f?x:1.0f; }
void Slider_Texture_YO(Virtual_YO* image,const Pixel_Rect_YO& r) { leaf::Set_Texture_Pixel_Rect_BQ(image,r.X,r.Y,r.Width,r.Height); }
bool Slider_Hit_YO(Slider_YO* s,const float* point,const Rect_YO* rect) { return leaf::Point_In_Rect_Inclusive_U(s,point,reinterpret_cast<const float*>(rect)); }
void Slider_Event_Init_YO(Slider_Event_YO& e,Slider_YO* s,std::uint8_t flag) {
    e.Name.Pointer=nullptr; e.Name.Size=0; e.Name.Capacity=15; e.Text.Pointer=nullptr; e.Text.Size=0; e.Text.Capacity=7;
    e.Flag=0; e.Data[0]=e.Data[1]=e.Data[2]=0; e.Progress=0; e.Tail[0]=e.Tail[1]=0; e.Type=4;
    leaf::Assign_String_TA(&e.Name,s->Name.c_str(),s->Name.Size); e.Progress=s->Progress; e.Flag=flag;
}
void Slider_Notify_YO(Slider_YO* s,Slider_Event_YO& e) {
    // Signature from call sites 0x1401d6538, 0x1401d6770, 0x1401d6988/6a1e: rcx=&event; table slot 29 has no receiver.
    engine::ui::Notify_Control(s->Callbacks,&e);
}
void Slider_Event_Tidy_YO(Slider_Event_YO& e) {
    e.Type=-1; e.Name.Size=0; const_cast<char*>(e.Name.c_str())[0]=0; e.Flag=0; e.Data[0]=e.Data[1]=e.Data[2]=0; e.Progress=0;
    e.Tail[0]=e.Tail[1]=0; e.Text.Size=0; const_cast<wchar_t*>(e.Text.c_str())[0]=0; game_stl::Tidy(&e.Text); game_stl::Tidy(&e.Name);
}
}
namespace leaf {
void Handle_Slider_Event_YO(void* self,void* event) {
    auto* s=static_cast<Slider_YO*>(self); auto* input=static_cast<Slider_Input_YO*>(event);
    if(s->Kind!=6) { Handle_Scroll_Event_YE(self,event); return; }
    auto normal=[&]() { Slider_Texture_YO(&s->LeftImage,s->LeftNormal); Slider_Texture_YO(&s->RightImage,s->RightNormal); };
    auto update=[&](bool entry) {
        auto** table=s->Thumb.VTable;
        // Signature from call sites: slot 15 returns xmm0; first call preserves entry rdx. Slot 2 takes xmm1/xmm2.
        const float y=entry?reinterpret_cast<float(*)(void*,void*)>(table[15])(&s->Thumb,event):reinterpret_cast<float(*)(void*)>(table[15])(&s->Thumb);
        const float x=Scaled_Clamped_Offset_A(s); reinterpret_cast<void(*)(void*,float,float)>(table[2])(&s->Thumb,x,y);
    };
    auto white=[&]() {
        if(s->Enabled) { auto** table=s->Thumb.VTable; float color[4];
            auto* value=engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,255,255,255);
            // Signature from call site 0x1401d6b85: rcx thumb, rdx color, slot 5.
            reinterpret_cast<void(*)(void*,const float*)>(table[5])(&s->Thumb,value);
        }
    };
    switch(input->Type) {
    case 0x17: s->Progress=Slider_Clamp_YO(input->Progress); update(true); break;
    case 0:
        if(s->Enabled!=1) { white(); break; } if(s->Dragging) break; s->Selected=0;
        if(Slider_Hit_YO(s,input->Point,&s->Region)) { normal(); break; }
        if(Slider_Hit_YO(s,input->Point,&s->Left)==1) {
            Slider_Texture_YO(&s->LeftImage,s->LeftPressed); Slider_Texture_YO(&s->RightImage,s->RightNormal);
            s->Progress=Slider_Clamp_YO(s->Progress-1.0f/(s->Steps-1.0f));
        } else if(Slider_Hit_YO(s,input->Point,&s->Right)==1) {
            Slider_Texture_YO(&s->RightImage,s->RightPressed); Slider_Texture_YO(&s->LeftImage,s->LeftNormal);
            s->Progress=Slider_Clamp_YO(1.0f/(s->Steps-1.0f)+s->Progress);
        } else { Slider_Texture_YO(&s->RightImage,s->RightNormal); Slider_Texture_YO(&s->LeftImage,s->LeftNormal); break; }
        update(false); { Slider_Event_YO e; engine::ui::Control_Message_Guard owned(e.Name,e.Text); Slider_Event_Init_YO(e,s,1); Slider_Notify_YO(s,e); } break;
    case 1: case 0x10: {
        if(input->Type==0x10 && s->Enabled!=1) { white(); break; } s->Selected=-1;
        // Signature from call site 0x1401d68ba: slot 14 returns xmm0; first call retains incoming rdx.
        const float thumbX=reinterpret_cast<float(*)(void*,void*)>(s->Thumb.VTable[14])(&s->Thumb,event);
        const float leftX=reinterpret_cast<float(*)(void*)>(s->LeftImage.VTable[14])(&s->LeftImage);
        const float x=thumbX-leftX;
        const float width=reinterpret_cast<float(*)(void*)>(s->Thumb.VTable[16])(&s->Thumb);
        const float height=reinterpret_cast<float(*)(void*)>(s->Thumb.VTable[17])(&s->Thumb);
        auto inside=[&]() { return input->Point[0]>=x && input->Point[1]>=0.0f && !(input->Point[0]>x+width) && !(input->Point[1]>height); };
        if(s->Dragging==1) {
            s->Progress=Scroll_Progress_PT(s); Slider_Event_YO e; engine::ui::Control_Message_Guard owned(e.Name,e.Text); Slider_Event_Init_YO(e,s,0); Slider_Notify_YO(s,e);
            if(inside()) normal(); if(input->Type==0x10) { e.Type=5; Slider_Notify_YO(s,e); }
        } else if(!inside()) {
            if(Slider_Hit_YO(s,input->Point,&s->Left)==1) { Slider_Texture_YO(&s->LeftImage,s->LeftHover); Slider_Texture_YO(&s->RightImage,s->RightNormal); }
            else if(Slider_Hit_YO(s,input->Point,&s->Right)==1) { Slider_Texture_YO(&s->RightImage,s->RightHover); Slider_Texture_YO(&s->LeftImage,s->LeftNormal); }
        } else normal(); break;
    }
    case 0x14: if(s->Enabled!=1) white(); else { s->Hover=0; if(!s->Dragging) normal(); } break;
    case 0x13: if(s->Enabled==1) s->Hover=1; else white(); break;
    case 0x11: break;
    default: white(); break;
    }
    if(input->Type==0 && s->Enabled==1 && (Slider_Hit_YO(s,input->Point,&s->Left) || Slider_Hit_YO(s,input->Point,&s->Right)==1)) {
        engine::ui::Play_Control_Sound("GUI_Common_Dialog_Button_Press");
    }
}
REIMPL_REPLACE(0x1401d6290,leaf::Handle_Slider_Event_YO);
}
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kc/leaf_api_kc.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
namespace {
struct Speech_Node_YO { Speech_Node_YO *Left,*Parent,*Right; std::uint16_t Flags; std::uint8_t Pad1a[6]; game_stl::String Name; };
FIELD(Speech_Node_YO,Left,0); FIELD(Speech_Node_YO,Parent,8); FIELD(Speech_Node_YO,Right,0x10); FIELD(Speech_Node_YO,Flags,0x18); FIELD(Speech_Node_YO,Name,0x20); static_assert(sizeof(Speech_Node_YO)==0x40);
struct Speech_Map_YO { Speech_Node_YO* Head; std::uint64_t Size; };
FIELD(Speech_Map_YO,Head,0); FIELD(Speech_Map_YO,Size,8);
struct Speech_Hint_YO { std::uint64_t Position[2]; std::uint8_t Exists; std::uint8_t Padding[7]; };
FIELD(Speech_Hint_YO,Position,0); FIELD(Speech_Hint_YO,Exists,0x10); static_assert(sizeof(Speech_Hint_YO)==0x18);
}
namespace leaf {
void Initialize_Speech_Validation_YO() {
    if(*reimpl::at<std::uint8_t>(0x140a62258)==1) return;
    *engine::ui::Primary_GUI_Field<std::uint8_t,0x12f1>()=0;
    auto* gui=engine::ui::Primary_GUI_Field<void,0>(); auto* id=reimpl::at<std::int32_t>(0x140a11f28);
    auto name=Heap_Text_YO(0x1408177c8,0x1c);
    *id=static_cast<std::int32_t>(Create_Named_Dialog_UZ(gui,&name,reimpl::at<void>(0x1400f6f60),0,1,1.0f,1)); game_stl::Tidy(&name);
    name=Heap_Text_YO(0x1407ffb28,0x17); Set_Gadget_Visible_NY(gui,*id,reinterpret_cast<const std::string*>(&name),0); game_stl::Tidy(&name);
    auto radio=[&](std::uintptr_t address,std::uint64_t size,std::uint8_t value,bool heap) {
        game_stl::String key; if(heap) key=Heap_Text_YO(address,size); else { key.Pointer=nullptr; key.Size=0; key.Capacity=15; Assign_String_TA(&key,reimpl::at<char>(address),size); }
        Dispatch_Gadget_Flag21_BS(gui,*id,reinterpret_cast<const std::string*>(&key),value); game_stl::Tidy(&key);
    };
    radio(0x140816cf0,0x19,0,true); radio(0x140816d10,0x1d,0,true);
    for(int i=0;i<2;++i) {
        auto key=Heap_Text_YO(i?0x140816d10:0x140816cf0,i?0x1d:0x19);
        engine::ui::Set_Named_Listbox_Visible_Count(gui,*id,&key,0); game_stl::Tidy(&key);
    }
    auto label=[&](std::uintptr_t textAddress,std::uint64_t textSize,std::uintptr_t keyAddress,std::uint64_t keySize,bool heap) {
        game_stl::WString text; text.Pointer=nullptr; text.Size=0; text.Capacity=7; Assign_Wide_Text_TC(&text,reimpl::at<wchar_t>(textAddress),textSize);
        game_stl::String key; if(heap) key=Heap_Text_YO(keyAddress,keySize); else { key.Pointer=nullptr; key.Size=0; key.Capacity=15; Assign_String_TA(&key,reimpl::at<char>(keyAddress),keySize); }
        auto* color=engine::graphics::Palette_Color(1);
        Set_Gadget_Text_Color_By_Name_BS(gui,*id,reinterpret_cast<const std::string*>(&key),reinterpret_cast<const std::wstring*>(&text),static_cast<const float*>(color));
        game_stl::Tidy(&key); game_stl::Tidy(&text);
    };
    label(0x140816d30,6,0x140816d40,0x16,true); label(0x1408177e8,6,0x1408177f8,0x16,false); label(0x140817810,0xc,0x140817830,0x1b,false);
    for(auto address:{std::uintptr_t{0x140a62260},std::uintptr_t{0x140a62268}}) {
        auto* block=game_stl::Game_New(0x30); *reimpl::at<void*>(address)=block?Init_Tree_Header(block):nullptr;
    }
    localization::Load_File(*reimpl::at<void*>(0x140a62260),0,reimpl::at<char>(0x140800a50));
    localization::Load_File(*reimpl::at<void*>(0x140a62268),0,reimpl::at<char>(0x140800a50));
    *reimpl::at<std::uint8_t>(0x140a11f30)=0; *reimpl::at<std::uint8_t>(0x140a62259)=1;
    radio(0x140816cf0,0x19,0,false); radio(0x140816d10,0x1d,1,false);
    auto* map=reimpl::at<Speech_Map_YO>(0x140a62270); auto* head=map->Head;
    Erase_String_Tree40_VL(reinterpret_cast<std::uintptr_t>(map),reinterpret_cast<std::uintptr_t>(map),head->Parent);
    head->Parent=head; head->Left=head; head->Right=head; map->Size=0;
    auto* file=reimpl::original<void*(*)(const char*,const char*)>(0x14078013c)(*reimpl::at<char*>(0x140a11f38),reimpl::at<char>(0x140816dac));
    if(file) {
        char buffer[272];
        while(reimpl::original<char*(*)(char*,std::int32_t,void*)>(0x140780078)(buffer,256,file)) {
            game_stl::String key; key.Pointer=nullptr; key.Size=0; key.Capacity=15;
            for(std::int32_t i=0;i<256;++i) if(buffer[i]=='\n'||!buffer[i]) { buffer[i]=0; break; }
            Assign_String_TA(&key,buffer,std::strlen(buffer));
            if(Find_Name_Value_Sentinel10(audio::Speech_Field<void,0x0>(),&key)) {
                Speech_Hint_YO output; auto* result=static_cast<Speech_Hint_YO*>(Find_Tree_Hint_QI(map,&output,map->Head->Left,&key));
                const auto first=result->Position[0],second=result->Position[1]; const auto exists=result->Exists;
                if(!exists) {
                    if(map->Size==0x3ffffffffffffffull) leaf::Throw_Vector_Too_Long_RZ();
                    auto* sentinel=map->Head; auto* node=static_cast<Speech_Node_YO*>(game_stl::Game_New(0x40)); Copy_String_Construct(&node->Name,&key);
                    node->Left=sentinel; node->Parent=sentinel; node->Right=sentinel; node->Flags=0;
                    const std::uint64_t position[2]={first,second}; Insert_Tree_Node_QI(map,position,node);
                }
            }
            game_stl::Tidy(&key);
        }
        reimpl::original<std::int32_t(*)(void*)>(0x14077ff48)(file);
    }
    Populate_Language_Options_TP(); Populate_Speech_List_YE(); *reimpl::at<std::uint8_t>(0x140a62258)=1;
    *reimpl::at<std::int32_t>(0x140a6225c)=0; *reimpl::at<std::int32_t>(0x140a11f2c)=-1; Refresh_Selected_Speech_VF();
}
REIMPL_REPLACE(0x1400f6240,leaf::Initialize_Speech_Validation_YO);
}
