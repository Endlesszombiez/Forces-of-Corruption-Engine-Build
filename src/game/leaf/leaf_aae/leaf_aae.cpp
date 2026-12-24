#include "game/saves/command_callbacks.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/render/weather_system.hpp"
#include "game/ai/scoring_manager.hpp"
#include "game/ai/contrast_settings.hpp"
#include "game/lua/script/callback_names.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/datapack/dp_b/hint_data_pack.hpp"
#include "game/lua/cleanup.hpp"
namespace leaf_ei {void Set_Config_Block_Fields(void*,int,float,float,unsigned char);}
namespace leaf {bool Attach_If_Id_Valid_Owned(void*,void*);}
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/save_load_state.hpp"
#include "game/foundation/saved_pointer_diagnostics.hpp"
#include "game/foundation/reference_fixup_runtime.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/render/player_palette.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/texture_quality.hpp"
#include "game/render/texture_loading.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/net/float_quantizer.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_ix/leaf_api_ix.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include <intrin.h>
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_vj/leaf_api_vj.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_oa/leaf_api_oa.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/dword_pair_chunk.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/datapack/dp_c/light_effect_data_pack.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_xc/leaf_api_xc.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include <cstring>
#include <intrin.h>
#include <cstddef>
namespace {
// Production update input: 140594415/41c follow the type pointer and enabled byte.
struct Production_Type_AAE { std::uint8_t Pad[0xa0]; std::uint8_t Enabled; };
struct Production_Input_AAE { std::uint8_t Pad[0x298]; Production_Type_AAE* Type; };
static_assert(offsetof(Production_Type_AAE,Enabled)==0xa0);
static_assert(offsetof(Production_Input_AAE,Type)==0x298);
struct Damage_Owner_AAE { std::uint8_t Pad[0x28]; void* Owner; };
static_assert(offsetof(Damage_Owner_AAE,Owner)==0x28);
struct Audio_Record_AAE { std::uint8_t Pad[0x1a0]; void* Event; };
static_assert(offsetof(Audio_Record_AAE,Event)==0x1a0);
// MovementCoordinatorClass, RTTI 14087b278, vector destruction at 1404f69ac..6a36.
struct Movement_Coordinator_AAE { void* Vtable; std::uint64_t Unknown; game_stl::Vector<void*> First; game_stl::Vector<void*> Second; };
static_assert(offsetof(Movement_Coordinator_AAE,First)==0x10);
static_assert(offsetof(Movement_Coordinator_AAE,Second)==0x28);
}
namespace leaf {
void Update_Enabled_Production_AAE(void* self,void* object) {
    // 14001fa90 is the empty guard-check routine.
    if(static_cast<Production_Input_AAE*>(object)->Type->Enabled) Update_Production_Spawns_ZY(self,object);
}
REIMPL_REPLACE(0x140594400,leaf::Update_Enabled_Production_AAE);
void Apply_Owner_Damage_AAE(void* self,std::uint32_t cause,float amount,void* source) {
    auto* holder=static_cast<Damage_Owner_AAE*>(self);
    if(!holder->Owner) return;
    void* object=nullptr;
    if(source) {
        // Signature from call site 140638ea8: RCX source, integer RAX used; RDX/XMM2/R9 are untouched entry arguments.
        using Get=void*(*)(void*,std::uint32_t,float,void*);
        object=(*reinterpret_cast<Get* const*>(source))[0x170/8](source,cause,amount,source);
    }
    Take_Damage_ZT(holder->Owner,cause,amount,object,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);
}
REIMPL_REPLACE(0x140638e70,leaf::Apply_Owner_Damage_AAE);
bool Reinitialize_Render_Resources_AAE() {
    if(Recreate_Render_Device_ZO()<0) return false;
    if(!Initialize_Vertex_Declarations_NR()) return false;
    engine::graphics::Render_Readiness().Resources_Initialized=1;
    (void)engine::graphics::Fallback_Texture();
    return true;
}
REIMPL_REPLACE(0x14013ee40,leaf::Reinitialize_Render_Resources_AAE);
bool Remove_Modifier_And_Audio_AAE(void* self,void* source,void* target) {
    if(!Named_List_Contains_Object_UB(self,source,target)) return false;
    Remove_Planetary_Modifier_ZS(self,source,target);
    // 14013b7d0 is the folded return-false routine, with its result ignored.
    auto* record=static_cast<Audio_Record_AAE*>(Scan_Records_From_Index_Entry(source,0x1e));
    if(record && record->Event) {
        Set_Object_Loop_Audio_BU(source,0,record->Event);
        if(target) Set_Object_Loop_Audio_BU(target,0,record->Event);
    }
    return true;
}
REIMPL_REPLACE(0x140710670,leaf::Remove_Modifier_And_Audio_AAE);
void Destroy_Movement_Coordinator_AAE(void* self) {
    auto* coordinator=static_cast<Movement_Coordinator_AAE*>(self);
    engine::modes::Install_Movement_Coordinator_Table(self,engine::modes::Coordinator_Kind::Base);
    Clear_Formation_Orders_ZV(self);
    if(coordinator->Second.First) game_stl::Free_Storage(&coordinator->Second);
    if(coordinator->First.First) game_stl::Free_Storage(&coordinator->First);
    engine::lua::Install_Script_Proxy_Listener_Base(self);
    reinterpret_cast<MultiLinkedListMember*>(self)->Unlink_All();
}
REIMPL_REPLACE(0x1404f6990,leaf::Destroy_Movement_Coordinator_AAE);
}

namespace {
struct Weather_AAE { std::uint8_t Pad0[0x420]; void* Active; std::uint8_t Pad428[0x10]; std::int32_t Index; std::uint8_t Pad43c[0x10]; std::int32_t Frames[2]; };
static_assert(offsetof(Weather_AAE,Active)==0x420);
static_assert(offsetof(Weather_AAE,Index)==0x438);
static_assert(offsetof(Weather_AAE,Frames)==0x44c);
struct Movement_Order_AAE { std::uint8_t Pad[0x28]; void* Target; std::uint8_t Tail[0x38]; };
static_assert(offsetof(Movement_Order_AAE,Target)==0x28);
static_assert(sizeof(Movement_Order_AAE)==0x68);
struct Movement_State_AAE {
    std::uint8_t Pad0[0x10]; std::uint8_t Orders[0xe8];
    Movement_Order_AAE* First; Movement_Order_AAE* Last;
    std::uint8_t Pad108[0xc8]; std::uint32_t State;
    std::uint8_t Pad1d4[4]; std::int32_t NextFrame;
    std::uint8_t Pad1dc[0x40]; float Timeout;
};
static_assert(offsetof(Movement_State_AAE,Orders)==0x10);
static_assert(offsetof(Movement_State_AAE,First)==0xf8);
static_assert(offsetof(Movement_State_AAE,Last)==0x100);
static_assert(offsetof(Movement_State_AAE,State)==0x1d0);
static_assert(offsetof(Movement_State_AAE,NextFrame)==0x1d8);
static_assert(offsetof(Movement_State_AAE,Timeout)==0x21c);
struct Highlight_Object_AAE {
    std::uint8_t Pad0[0x78]; float Position[3]; float Orientation[3];
    std::uint8_t Pad90[0x118]; LightEffectDataPackClass* Light;
    std::uint8_t Pad1b0[0xf0]; void* Parent; std::uint8_t Pad2a8[0x10]; void* Registry;
};
static_assert(offsetof(Highlight_Object_AAE,Position)==0x78);
static_assert(offsetof(Highlight_Object_AAE,Orientation)==0x84);
static_assert(offsetof(Highlight_Object_AAE,Light)==0x1a8);
static_assert(offsetof(Highlight_Object_AAE,Parent)==0x2a0);
static_assert(offsetof(Highlight_Object_AAE,Registry)==0x2b8);
}
namespace leaf {
std::uint32_t Load_Weather_State_AAE(void* self,void* input) {
    if(!input) return 0;
    auto* reader=static_cast<ChunkReaderClass*>(input);
    game_stl::String text; game_stl::Construct_Empty(&text);
    std::int32_t index=0; std::int32_t frames[2]={0,0}; std::uint8_t success=1;
    while(reader->Open_Micro_Chunk()) {
        switch(reader->Cur_Micro_Chunk_Id()) {
        case 0: reader->Read(&index,4,nullptr); break;
        case 1: success &= static_cast<std::uint8_t>(foundation::load_dword_pair(frames,reader)); break;
        case 2: reader->Read_String(reinterpret_cast<std::string*>(&text),nullptr); break;
        }
        reader->Close_Micro_Chunk();
    }
    auto* weather=static_cast<Weather_AAE*>(self);
    if(weather->Active) {
        Refresh_Weather_ZP(self,1);
        weather->Index=index-1;
        Advance_Weather_ZQ(self);
        weather->Frames[0]=frames[0]; weather->Frames[1]=frames[1];
    }
    game_stl::Tidy(&text);
    return success;
}
REIMPL_REPLACE(0x140468f80,leaf::Load_Weather_State_AAE);
bool Check_Movement_Completion_AAE(void* self) {
    auto* state=static_cast<Movement_State_AAE*>(self);
    const auto frame=*engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
    if(frame<state->NextFrame) return false;
    // CVTTSS2SI, including its indefinite result for out-of-range values.
    state->NextFrame=static_cast<std::int32_t>(static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())+0.5f)))+static_cast<std::uint32_t>(frame));
    const bool within=Is_Movement_Within_Range_TU(self);
    const bool reachable=Can_Formation_Reach_Target_XA(state->Orders);
    if(!within) {
        bool pop=!reachable;
        if(reachable) {
            const auto count=(reinterpret_cast<std::intptr_t>(state->Last)-reinterpret_cast<std::intptr_t>(state->First))/0x68;
            const auto count32=static_cast<std::uint32_t>(count);
            if(count32>1) {
                const auto index=static_cast<std::uint64_t>(count32-2);
                const auto* order=index<static_cast<std::uint64_t>(count)?state->First+index:static_cast<Movement_Order_AAE*>(foundation::Movement_Order_Fallback());
                pop=order->Target!=nullptr;
            }
        }
        if(pop) { Pop_Movement_Order_ZL(state->Orders); return true; }
    } else if(!reachable) { state->Timeout=-1.0f; state->State=0; return true; }
    return false;
}
REIMPL_REPLACE(0x140410a60,leaf::Check_Movement_Completion_AAE);
void Create_Object_Highlight_AAE(void* self,const float* translation,std::uint8_t small) {
    auto* object=static_cast<Highlight_Object_AAE*>(self);
    void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),small?"Object_Highlight_Small":"Object_Highlight");
    if(!type) return;
    void* player=First_Element_With_Flag_108((&engine::factions::Primary()));
    auto* record=leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),player);
    float position[3]={object->Position[0],object->Position[1],object->Position[2]};
    if(!object->Parent) for(int i=0;i<3;++i) position[i]+=translation[i];
    void* highlight=Create_Object_ZI(object->Registry,type,reinterpret_cast<leaf_c::IntAt4cObject*>(record)->Field_4c,position,object->Orientation,1,0);
    if(!highlight) return;
    if(object->Parent) Attach_To_Parent_XN(highlight,self,0,translation);
    if(!object->Light) {
        void* memory=game_stl::Game_New(0x40);
        object->Light=memory?new(memory) LightEffectDataPackClass():nullptr;
    }
    object->Light->Value30=reinterpret_cast<std::uint64_t>(highlight);
}
REIMPL_REPLACE(0x140398860,leaf::Create_Object_Highlight_AAE);
}

namespace {
struct Ability_State_AAE { std::uint8_t Pad[0x270]; std::uint8_t Ready[0x4d]; };
static_assert(offsetof(Ability_State_AAE,Ready)==0x270);
struct Ability_Object_AAE {
    std::uint8_t Pad0[0x38]; std::uint8_t SignalMember[0x20]; std::int32_t Player;
    std::uint8_t Pad5c[0xa4]; void* State; std::uint8_t Pad108[8]; void* TeamLink;
    std::uint8_t Pad118[0xd0]; Ability_State_AAE* Abilities;
    std::uint8_t Pad1f0[0x158]; std::uint8_t InTeam;
};
static_assert(offsetof(Ability_Object_AAE,SignalMember)==0x38);
static_assert(offsetof(Ability_Object_AAE,Player)==0x58);
static_assert(offsetof(Ability_Object_AAE,State)==0x100);
static_assert(offsetof(Ability_Object_AAE,TeamLink)==0x110);
static_assert(offsetof(Ability_Object_AAE,Abilities)==0x1e8);
static_assert(offsetof(Ability_Object_AAE,InTeam)==0x348);
struct Cancel_State_AAE { std::uint8_t Pad[0x280]; void* Target; std::int32_t Index; std::uint8_t Active; };
static_assert(offsetof(Cancel_State_AAE,Target)==0x280);
static_assert(offsetof(Cancel_State_AAE,Index)==0x288);
static_assert(offsetof(Cancel_State_AAE,Active)==0x28c);
struct Ability_Holder_AAE { std::uint8_t Pad[0x28]; Ability_Object_AAE* Owner; };
static_assert(offsetof(Ability_Holder_AAE,Owner)==0x28);
struct Player_Sounds_AAE { void* Ability[0x4d][2]; };
struct Player_AAE { std::uint8_t Pad[0x68]; Player_Sounds_AAE* Sounds; };
static_assert(offsetof(Player_AAE,Sounds)==0x68);
// These two sound tables start at indexed qwords 0x18e and 0x2c2 in the type.
struct Ability_Sound_Type_AAE { std::uint8_t Pad[0xc70]; void* Activate[0x4d][2]; std::uint8_t Gap[0x4d0]; void* Local[0x4d][2]; };
static_assert(offsetof(Ability_Sound_Type_AAE,Activate)==0xc70);
static_assert(offsetof(Ability_Sound_Type_AAE,Local)==0x1610);
struct Spawn_Type_AAE { std::uint8_t Pad0[0x13]; std::uint8_t Flag13; std::uint8_t Flag14; std::uint8_t Pad15[0x1b3b]; void* Main; };
static_assert(offsetof(Spawn_Type_AAE,Flag13)==0x13);
static_assert(offsetof(Spawn_Type_AAE,Flag14)==0x14);
static_assert(offsetof(Spawn_Type_AAE,Main)==0x1b50);
struct Spawn_Type_Record_AAE { std::uint64_t Unknown; Spawn_Type_AAE* Type; };
static_assert(offsetof(Spawn_Type_Record_AAE,Type)==8);
struct Composite_Type_AAE {
    std::uint8_t Pad0[0x938]; Spawn_Type_Record_AAE* Base; std::int32_t BaseCount;
    std::uint8_t Pad944[0x14]; Spawn_Type_Record_AAE* Parts; std::int32_t PartCount;
};
static_assert(offsetof(Composite_Type_AAE,Base)==0x938);
static_assert(offsetof(Composite_Type_AAE,BaseCount)==0x940);
static_assert(offsetof(Composite_Type_AAE,Parts)==0x958);
static_assert(offsetof(Composite_Type_AAE,PartCount)==0x960);
struct Spawn_Object_AAE {
    std::uint8_t Pad0[0x58]; std::int32_t Player; std::uint8_t Pad5c[0x1c]; float Position[3]; float Orientation[3];
    std::uint8_t Pad90[0x220]; void* Replacement;
};
static_assert(offsetof(Spawn_Object_AAE,Player)==0x58);
static_assert(offsetof(Spawn_Object_AAE,Position)==0x78);
static_assert(offsetof(Spawn_Object_AAE,Orientation)==0x84);
static_assert(offsetof(Spawn_Object_AAE,Replacement)==0x2b0);
struct Child_Container_AAE { std::uint8_t Pad[0x30]; std::uint8_t Preserve; };
static_assert(offsetof(Child_Container_AAE,Preserve)==0x30);
}
namespace leaf {
void Cancel_Ability_Effect_AAE(void* self,void* source,void* target) {
    Remove_Named_Object_Effect(self,source,target,0);
    float position[3]={0,0,0};
    Perform_Ability_ZH(source,0x22,0,position,-1,0x3fffff);
    auto* object=static_cast<Ability_Object_AAE*>(source);
    void* member=object?object->SignalMember:nullptr;
    // Exact lazy-singleton initialization and registration precede the signal.
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(),member,0x29,0);
    auto* state=static_cast<Cancel_State_AAE*>(object->State);
    if(state) {
        if(state->Active) Set_Interface_46_Value(reinterpret_cast<GameObjectClass*>(source),0x22);
        state->Target=nullptr; state->Index=-1; state->Active=0;
    }
}
REIMPL_REPLACE(0x1407069e0,leaf::Cancel_Ability_Effect_AAE);
void* Create_Composite_Object_AAE(void* registry,void* input,std::int32_t player,const void* position,const void* orientation) {
    auto* type=static_cast<Composite_Type_AAE*>(input);
    Spawn_Type_AAE* base=type->BaseCount>0?type->Base[0].Type:nullptr;
    bool composite=false;
    Spawn_Type_AAE* main=nullptr;
    const std::int32_t count=type->PartCount;
    for(std::int32_t i=0;i<count;++i) {
        auto* part=type->Parts[i].Type;
        if((part->Flag14 || part->Flag13) && (!base || base->Flag13!=1)) { main=static_cast<Spawn_Type_AAE*>(part->Main); composite=true; break; }
    }
    if(main) base=main;
    if(!base) return nullptr;
    auto* object=static_cast<Spawn_Object_AAE*>(Create_Object_ZI(registry,base,player,position,orientation,1,0));
    if(composite) {
        auto* children=reimpl::original<Child_Container_AAE*(*)(void*)>(0x140390740)(object);
        if(children) {
            children->Preserve=0;
            for(std::int32_t i=0;i<type->PartCount;++i) {
                auto* part=type->Parts[i].Type;
                if(part->Flag14 || part->Flag13) {
                    void* child=Create_Object_ZI(registry,part,object->Player,object->Position,object->Orientation,1,0);
                    if(child) Attach_And_Detach_Object_RS(children,object,child,0);
                }
            }
        }
    }
    return object->Replacement?object->Replacement:object;
}
REIMPL_REPLACE(0x1402bfdd0,leaf::Create_Composite_Object_AAE);
}

namespace {
struct Income_Node_AAE { Income_Node_AAE* Next; Income_Node_AAE* Prev; std::uint64_t Mask; };
static_assert(offsetof(Income_Node_AAE,Mask)==0x10);
struct Income_Type_AAE { std::uint8_t Pad0[0x68]; Income_Node_AAE* Head; std::uint8_t Pad70[0x34]; float Base; std::uint8_t Pada8[0x2c]; float PerEmpty; };
static_assert(offsetof(Income_Type_AAE,Head)==0x68);
static_assert(offsetof(Income_Type_AAE,Base)==0xa4);
static_assert(offsetof(Income_Type_AAE,PerEmpty)==0xd4);
struct Income_Child_AAE { std::uint8_t Pad[0x58]; void* Entries; };
static_assert(offsetof(Income_Child_AAE,Entries)==0x58);
struct Income_Adjustment_AAE { std::uint8_t Pad[0x34]; float Multiplier; };
static_assert(offsetof(Income_Adjustment_AAE,Multiplier)==0x34);
struct Income_Record_AAE { std::uint64_t Mask; double Value; std::uint8_t All; std::uint8_t Padding[7]; };
static_assert(sizeof(Income_Record_AAE)==0x18);
static_assert(offsetof(Income_Record_AAE,Mask)==0);
static_assert(offsetof(Income_Record_AAE,Value)==8);
static_assert(offsetof(Income_Record_AAE,All)==0x10);
void Append_Income_AAE(game_stl::Vector<Income_Record_AAE>* vector,const Income_Record_AAE* record) {
    if(vector->Last==vector->End) leaf::Insert_Record24_SX(vector,vector->Last,record);
    else { vector->Last->Mask=record->Mask; vector->Last->Value=record->Value; vector->Last->All=record->All; ++vector->Last; }
}
}
namespace leaf {
void Build_Income_Records_AAE(void* self,void* item,void* input,void* output) {
    if(!*engine::ai::Contrast_Field<std::uint64_t,0x140b396c0>()) Load_Contrast_Definitions_ZW(engine::ai::Contrast_Field<std::uint64_t,0x140b396a0>(),engine::ai::Contrast_Field<std::uint64_t,0x140b396a8>(),engine::ai::Contrast_Field<void,0x140b396b0>());
    double scale=*engine::ai::Contrast_Field<double,0x140b396a8>();
    Income_Node_AAE** head=engine::ai::Contrast_Field<Income_Node_AAE*,0x140b396b8>();
    if(input) {
        auto* type=static_cast<Income_Type_AAE*>(input);
        const double base=static_cast<double>(type->Base);
        void* mode=*engine::modes::Manager_Field<void*,0x38>();
        std::int32_t id;
        if(mode) {
            // GameModeClass slot 28 is the self-only mode discriminator (EAX result).
            using Get=std::int32_t(*)(void*);
            id=(*reinterpret_cast<Get* const*>(mode))[0xe0/8](mode);
        } else id=*engine::modes::Manager_Field<std::int32_t,0x1c>();
        auto* child=static_cast<Income_Child_AAE*>(Find_Current_Global_Child_ST(self,id));
        const auto count=static_cast<std::int32_t>(Count_Empty_Low_Target_Entries_OV(child->Entries,reinterpret_cast<std::uintptr_t>(input),item));
        const double value=base+static_cast<double>(static_cast<float>(count)*type->PerEmpty);
        auto* adjustment=static_cast<Income_Adjustment_AAE*>(Get_Adjustment_KZ(self));
        scale=value*static_cast<double>(adjustment->Multiplier);
        head=&type->Head;
    }
    Resize_Zero_Records24_UC(output,0);
    const double all=Evaluate_Income_WC(self,item,0,1);
    const double selected=Evaluate_Income_WC(self,item,0,0);
    auto* vector=static_cast<game_stl::Vector<Income_Record_AAE>*>(output);
    Income_Record_AAE record;
    record.Mask=0;record.Value=all;record.All=1;Append_Income_AAE(vector,&record);
    record.Mask=0;record.Value=selected;record.All=0;Append_Income_AAE(vector,&record);
    for(auto* node=(*head)->Next;node!=*head;node=node->Next) {
        double value=0;
        if(all>0.0) value=Evaluate_Income_WC(self,item,node->Mask,1)*scale;
        record.Mask=node->Mask;record.Value=value;record.All=1;Append_Income_AAE(vector,&record);
    }
    for(auto* node=(*head)->Next;node!=*head;node=node->Next) {
        double value=0;
        if(selected>0.0) value=Evaluate_Income_WC(self,item,node->Mask,0)*scale;
        record.Mask=node->Mask;record.Value=value;record.All=0;Append_Income_AAE(vector,&record);
    }
}
REIMPL_REPLACE(0x1405f1990,leaf::Build_Income_Records_AAE);
}

namespace {
struct Movement_Command_AAE {
    float Position[3], Facing[3]; std::uint32_t Offsets[3],Kind;
    void* Target; std::uint64_t Reserved30,Reserved38,Reserved40;
    std::uint32_t Flags48,Mask4c,Reserved50,Weight54,Reserved58,Flags5c,Flags60;
};
static_assert(offsetof(Movement_Command_AAE,Position)==0);
static_assert(offsetof(Movement_Command_AAE,Facing)==0xc);
static_assert(offsetof(Movement_Command_AAE,Offsets)==0x18);
static_assert(offsetof(Movement_Command_AAE,Kind)==0x24);
static_assert(offsetof(Movement_Command_AAE,Target)==0x28);
static_assert(offsetof(Movement_Command_AAE,Reserved30)==0x30);
static_assert(offsetof(Movement_Command_AAE,Reserved38)==0x38);
static_assert(offsetof(Movement_Command_AAE,Reserved40)==0x40);
static_assert(offsetof(Movement_Command_AAE,Flags48)==0x48);
static_assert(offsetof(Movement_Command_AAE,Mask4c)==0x4c);
static_assert(offsetof(Movement_Command_AAE,Reserved50)==0x50);
static_assert(offsetof(Movement_Command_AAE,Weight54)==0x54);
static_assert(offsetof(Movement_Command_AAE,Reserved58)==0x58);
static_assert(offsetof(Movement_Command_AAE,Flags5c)==0x5c);
static_assert(offsetof(Movement_Command_AAE,Flags60)==0x60);
struct Move_Event_AAE { std::uint8_t Pad0[0x24]; std::int32_t Player; std::uint8_t Pad28[0x20]; float Facing[3]; float Position[3]; std::uint32_t Flags; };
static_assert(offsetof(Move_Event_AAE,Player)==0x24);
static_assert(offsetof(Move_Event_AAE,Facing)==0x48);
static_assert(offsetof(Move_Event_AAE,Position)==0x54);
static_assert(offsetof(Move_Event_AAE,Flags)==0x60);
struct Mode_Members_AAE { std::uint8_t Pad0[0x18]; void* Registry; std::uint8_t Pad20[0x80]; std::uint8_t Events[8]; };
static_assert(offsetof(Mode_Members_AAE,Registry)==0x18);
static_assert(offsetof(Mode_Members_AAE,Events)==0xa0);
}
namespace leaf {
void Execute_Move_Event_AAE(void* self) {
    auto* event=static_cast<Move_Event_AAE*>(self);
    for(std::int32_t i=0;i<3;++i) event->Facing[i]=net::Quantize_Range(net::Event_Quantizers().data(),event->Facing[i],i+1);
    for(std::int32_t i=0;i<3;++i) event->Position[i]=net::Quantize_Range(net::Event_Quantizers().data(),event->Position[i],i+1);
    auto* mode=*engine::modes::Manager_Field<Mode_Members_AAE*,0x38>();
    void* units=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(mode->Registry),event->Player);
    if(!units) return;
    Movement_Command_AAE order;
    for(int i=0;i<3;++i) { order.Position[i]=event->Position[i]; order.Facing[i]=event->Facing[i]; order.Offsets[i]=0x5d5e0b6b; }
    order.Kind=2; order.Target=nullptr; order.Reserved30=order.Reserved38=order.Reserved40=0;
    order.Flags48=event->Flags;order.Mask4c=0x3f;order.Reserved50=0;order.Weight54=0x5d5e0b6b;order.Reserved58=0;
    order.Flags5c=((event->Flags>>7)&1)<<8;order.Flags60=0x1000001;
    mode=*engine::modes::Manager_Field<Mode_Members_AAE*,0x38>();
    if(event->Flags&8) Dispatch_Movement_Order_ZY(mode->Registry,units,event->Position,&order,1,0);
    else Move_Object_List_ZL(mode->Registry,units,event->Position,&order,1,0);
    mode=*engine::modes::Manager_Field<Mode_Members_AAE*,0x38>();
    Post_Unit_Moved_Events_NZ(mode->Events,units,event->Position);
}
REIMPL_REPLACE(0x1403ae6c0,leaf::Execute_Move_Event_AAE);
void Trigger_Ability_Command_AAE(void* self,std::int32_t ability) {
    auto* holder=static_cast<Ability_Holder_AAE*>(self);
    auto* object=holder->Owner;
    auto* state=object->Abilities;
    if(!state || static_cast<std::uint32_t>(ability-1)>0x4b) return;
    void* source=object;
    if(object->InTeam!=0xff) source=Get_First_Node_Link(object->TeamLink);
    if(!Has_Unit_Ability_VO(holder->Owner,ability)) return;
    if(statics::Record_Flag_Or_Zero<0x29>(engine::ability::Table_As<std::uint8_t>(),ability)) {
        float position[3]={0,0,0};Perform_Ability_ZH(source,ability,0,position,-1,0x3fffff);
        auto* player=static_cast<Player_AAE*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),holder->Owner->Player));
        auto* type=player?reinterpret_cast<Ability_Sound_Type_AAE*>(player->Sounds):nullptr;
        if(type->Activate[ability][0] && !*engine::modes::Manager_Field<std::uint8_t,0x1e4>()) {
            const auto id=holder->Owner->Player;
            if(Current_Pointer_Field_4C(::players::Primary_Field<void>())==id) {
                player=static_cast<Player_AAE*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id));
                type=player?reinterpret_cast<Ability_Sound_Type_AAE*>(player->Sounds):nullptr;
                Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),type->Local[ability][0],0.0f,0,0);
            }
        }
        state->Ready[ability]=0;
        Arm_Modified_Recharge_VV(self,ability);
    }
    object=holder->Owner;
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object?object->SignalMember:nullptr,0x29,0);
}
REIMPL_REPLACE(0x14042f460,leaf::Trigger_Ability_Command_AAE);
}

namespace {
struct Script_Holder_AAE { std::uint8_t Pad[0x10]; void* Script; };
static_assert(offsetof(Script_Holder_AAE,Script)==0x10);
struct Script_State_AAE { std::uint8_t Pad[0x122]; std::uint8_t Definitions; };
static_assert(offsetof(Script_State_AAE,Definitions)==0x122);
// Signature from call sites 140485577,589,60c,61e,62d,6bb:
// reference slots 0/1 take RCX. The RDX vtable loads are scratch; RAX is ignored.
void Script_Reference_AAE(void* object,std::size_t slot) {
    using Ref=void(*)(void*);(*reinterpret_cast<Ref* const*>(object))[slot](object);
}
}
namespace leaf {
bool Attach_Scoring_Script_AAE(void* self,const char* name,std::uint8_t fresh,std::uint8_t discard) {return engine::ai::Attach_Scoring_Script(self,name,fresh,discard);}
REIMPL_REPLACE(0x1404854e0,leaf::Attach_Scoring_Script_AAE);
}

namespace {
struct Death_Pack_AAE { std::uint8_t Pad0[8]; std::uint32_t Attacker; float Damage; std::uint32_t Cause,Frame; };
static_assert(offsetof(Death_Pack_AAE,Attacker)==8);
static_assert(offsetof(Death_Pack_AAE,Damage)==0xc);
static_assert(offsetof(Death_Pack_AAE,Cause)==0x10);
static_assert(offsetof(Death_Pack_AAE,Frame)==0x14);
struct Damage_Type_AAE { std::uint8_t Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(Damage_Type_AAE,Name)==0xf8);
struct Damaged_Object_AAE {
    std::uint8_t Pad0[0x5c]; float Health; std::uint8_t Pad60[0x18]; float Position[3];
    std::uint8_t Pad84[0xe4]; void* Fade;
    std::uint8_t Pad170[0x20]; Death_Pack_AAE* Death;
    std::uint8_t Pad198[0x100]; Damage_Type_AAE* Type; void* Model;
    std::uint8_t Pad2a8[0x38]; void* Attached;
    std::uint8_t Pad2e8[0x52]; std::uint8_t Projectile;
};
static_assert(offsetof(Damaged_Object_AAE,Health)==0x5c);
static_assert(offsetof(Damaged_Object_AAE,Position)==0x78);
static_assert(offsetof(Damaged_Object_AAE,Fade)==0x168);
static_assert(offsetof(Damaged_Object_AAE,Death)==0x190);
static_assert(offsetof(Damaged_Object_AAE,Type)==0x298);
static_assert(offsetof(Damaged_Object_AAE,Model)==0x2a0);
static_assert(offsetof(Damaged_Object_AAE,Attached)==0x2e0);
static_assert(offsetof(Damaged_Object_AAE,Projectile)==0x33a);
struct Render_Matrix_AAE { float Values[12]; };
struct Fade_Pack_AAE { std::uint8_t Pad0[8]; std::uint32_t State; float Scale; std::uint8_t Pad10[0xc]; float Start; std::uint8_t Pad20[0x20]; float Damage,Interval,Next; std::uint32_t Source; };
static_assert(offsetof(Fade_Pack_AAE,State)==8);
static_assert(offsetof(Fade_Pack_AAE,Scale)==0xc);
static_assert(offsetof(Fade_Pack_AAE,Start)==0x1c);
static_assert(offsetof(Fade_Pack_AAE,Damage)==0x40);
static_assert(offsetof(Fade_Pack_AAE,Interval)==0x44);
static_assert(offsetof(Fade_Pack_AAE,Next)==0x48);
static_assert(offsetof(Fade_Pack_AAE,Source)==0x4c);
}
namespace leaf {
std::uint32_t Update_Death_Behavior_AAE(void* self,void* input,std::uint32_t frame) {
    static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(input), static_cast<std::int32_t>(frame));
    auto* object=static_cast<Damaged_Object_AAE*>(input);auto* pack=object->Death;
    if(!pack) return 0x80650001;
    if(object->Attached && object->Model && reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(object->Model))) {
        void* model=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(object->Model));
        // Signature from call site 14058f275: RCX model; RDX vtable scratch, RAX matrix pointer.
        using Matrix=Render_Matrix_AAE*(*)(void*);
        auto* matrix=(*reinterpret_cast<Matrix* const*>(model))[0x60/8](model);
        float position[3]={matrix->Values[3],matrix->Values[7],matrix->Values[11]};
        Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(input),position,0);
    }
    if(!pack->Frame || frame<pack->Frame) return 0x650000;
    game_stl::String name;game_stl::Construct_Empty(&name);
    std::memcpy(name.Buffer,"DEATH",5);name.Buffer[5]=0;name.Size=5;
    void* behavior=Create_Named_Behavior_NL(&name);game_stl::Tidy(&name);
    if(behavior) Attach_Behavior_PU(input,behavior,0);else Destroy_Object_ZI(input,1);
    if(object->Projectile!=0xff) {
        // GameObjectClass slot 2, behavior key in EDX, 14058f3a8.
        using Get=void*(*)(void*,std::uint32_t);
        void* projectile=(*reinterpret_cast<Get* const*>(input))[2](input,8);
        Apply_Area_Damage_ZJ(projectile,input,object->Position,nullptr,nullptr);
        Destroy_Object_ZI(input,1);
    } else if(pack->Attacker!=0x3fffff) {
        auto* mode=*engine::modes::Manager_Field<Mode_Members_AAE*,0x38>();
        void* attacker=collision::Find_Object_By_Id(mode->Registry,pack->Attacker);
        if(attacker) Take_Damage_ZT(attacker,pack->Cause,pack->Damage,input,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);
    }
    Reset_Reference_RZ(pack);return 0x650000;
}
REIMPL_REPLACE(0x14058f210,leaf::Update_Death_Behavior_AAE);
std::uint32_t Update_Fade_Behavior_AAE(void* self,void* input,std::uint32_t frame) {
    static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(input), static_cast<std::int32_t>(frame));
    auto* object=static_cast<Damaged_Object_AAE*>(input);auto* pack=static_cast<Fade_Pack_AAE*>(object->Fade);
    if(!pack) return 0x80650001;
    if(pack->State==3) Update_Fade_Teleport_XJ(self,input,pack);
    else if(pack->State==2) {
        const float now=static_cast<float>(static_cast<std::uint64_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()))/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
        reimpl::original<void(*)(void*,void*,void*)>(0x140633730)(self,input,pack);
        if(now>=pack->Next && pack->Next!=0.0f) {
            auto* mode=*engine::modes::Manager_Field<Mode_Members_AAE*,0x38>();
            void* source=collision::Find_Object_By_Id(mode->Registry,pack->Source);
            Take_Damage_ZT(input,3,pack->Damage,source,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);
            pack->Next=pack->Interval+pack->Next;
            Debug_Printf("Damaged %s for %f points of damage. %f remaning health.\012",object->Type->Name.c_str(),static_cast<double>(pack->Damage),static_cast<double>(object->Health));
            void* sound=*audio::Audio_Constants_Field<void*,0x128>();
            if(sound) Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,input,0.0f,0);
        }
    } else if(pack->State==1) {
        const float now=static_cast<float>(static_cast<std::uint64_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()))/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
        const float fraction=(now-pack->Start)/ *engine::config::Game_Constants_Field<float,0x2d8>();
        const float scale=_mm_cvtss_f32(_mm_max_ss(_mm_setzero_ps(),_mm_set_ss(fraction)));
        if(1.0f>scale) {pack->Scale=scale;reimpl::original<void(*)(void*,void*,void*)>(0x140633730)(self,input,pack);}
        else {pack->State=2;pack->Scale=1.0f;pack->Start=now;if(pack->Damage>0.0f)pack->Next=now;}
    }
    return 0x650000;
}
REIMPL_REPLACE(0x140633330,leaf::Update_Fade_Behavior_AAE);
}

namespace {
struct Transport_Type_AAE { std::uint8_t Pad0[0x65]; std::uint8_t Disabled; std::uint8_t Pad66[0x1b02]; float Altitude; };
static_assert(offsetof(Transport_Type_AAE,Disabled)==0x65);
static_assert(offsetof(Transport_Type_AAE,Altitude)==0x1b68);
struct Transport_Mode_AAE { std::uint8_t Pad0[0x18]; void* Registry; std::uint8_t Pad20[0x318]; void* Terrain; };
static_assert(offsetof(Transport_Mode_AAE,Registry)==0x18);
static_assert(offsetof(Transport_Mode_AAE,Terrain)==0x338);
struct Transport_State_AAE { std::uint8_t Pad[0xbd]; std::uint8_t Landing; };
static_assert(offsetof(Transport_State_AAE,Landing)==0xbd);
struct Transport_Object_AAE { std::uint8_t Pad0[0xc8]; Transport_State_AAE* Landing; std::uint8_t Padd0[0xf0]; void* Hint; std::uint8_t Pad1c8[0x1a0]; std::uint8_t HasLanding; };
static_assert(offsetof(Transport_Object_AAE,Landing)==0xc8);
static_assert(offsetof(Transport_Object_AAE,Hint)==0x1c0);
static_assert(offsetof(Transport_Object_AAE,HasLanding)==0x368);
}
namespace leaf {
void* Spawn_Landing_Transport_AAE(void*,void* input,std::int32_t player,const float* point,float facing,std::int32_t value,float first,float second,std::uint8_t flag,const char* hint) {
    auto* mode=*engine::modes::Manager_Field<Transport_Mode_AAE*,0x38>();
    if(!mode) return nullptr;
    // GameModeClass slot 28: EAX mode kind; signature from call site 1402cb7e2.
    using Kind=std::int32_t(*)(void*,void*,std::int32_t,const float*);
    if((*reinterpret_cast<Kind* const*>(mode))[0xe0/8](mode,input,player,point)!=1 || !input) return nullptr;
    if(!leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(input),5,-1)) return nullptr;
    auto* type=static_cast<Transport_Type_AAE*>(input);if(type->Disabled) return nullptr;
    float position[3]={point[0],point[1],point[2]};float orientation[3]={0,0,facing};
    if(mode->Terrain) {
        float height=Terrain_Bilinear_Height_CE(mode->Terrain,position[0],position[1]);
        if(!(position[2]>height))position[2]=height;
        height=*reinterpret_cast<float*>(static_cast<unsigned char*>(mode->Terrain)+0x200);
        if(!(position[2]>height))position[2]=height;
    }
    position[2]+=type->Altitude;
    auto* object=static_cast<Transport_Object_AAE*>(Create_Object_ZI(mode->Registry,input,player,position,orientation,1,0));
    game_stl::String name;game_stl::Construct_Empty(&name);
    return engine::lua::With_Cleanup(&name,engine::lua::Tidy_String,[&]()->void* {
    if(object->HasLanding==0xff) {
        auto* buffer=static_cast<char*>(game_stl::Game_New(0x20));name.Pointer=buffer;name.Size=0x11;name.Capacity=0x1f;
        std::memcpy(name.Pointer,"TRANSPORT_LANDING\000",0x12);
        void* behavior=Create_Named_Behavior_NL(&name);game_stl::Tidy(&name);
        if(behavior)Attach_Behavior_PU(object,behavior,0);
    }
    if(!object->Landing)return nullptr;
    object->Landing->Landing=1;
    leaf_ei::Set_Config_Block_Fields(object->Landing,value,first,second,flag);
    if(!hint)return object;
    game_stl::Construct_Empty(&name);std::memcpy(name.Buffer,"HINT",5);name.Size=4;
    void* behavior=Create_Named_Behavior_NL(&name);game_stl::Tidy(&name);
    Attach_Behavior_PU(object,behavior,0);
    void* state=object->Hint;
    game_stl::Construct_Empty(&name);
    Assign_String_TA(&name,hint,std::strlen(hint));
    static_cast<HintDataPackClass*>(state)->Name.assign(name.c_str(),name.Size);
    game_stl::Tidy(&name);
    Attach_If_Id_Valid_Owned(mode->Registry,object);
    return object;
    });
}
REIMPL_REPLACE(0x1402cb7a0,leaf::Spawn_Landing_Transport_AAE);
}

namespace {
struct Base_Map_Mode_AAE { void* Vtable; std::uint32_t Version; std::uint8_t Padc[0x44]; game_stl::String Filename; std::uint8_t Pad70[0x2a]; std::uint8_t Loaded; };
static_assert(offsetof(Base_Map_Mode_AAE,Version)==8);
static_assert(offsetof(Base_Map_Mode_AAE,Filename)==0x50);
static_assert(offsetof(Base_Map_Mode_AAE,Loaded)==0x9a);
}
namespace leaf {
std::uint32_t Load_Base_Map_AAE(void* self) {
    auto* mode=static_cast<Base_Map_Mode_AAE*>(self);
    std::uint32_t version=0xffffffff;
    if(!mode->Filename.Size)return 0;
    FileClass file(mode->Filename.c_str());
    if(!file.FileClass::Open(0,false)) {
        char path[0x110];
        std::strcpy(path,engine::modes::Manager_Field<game_stl::String,0x60>()->c_str());
        game_stl::String extension;game_stl::Construct_Empty(&extension);std::memcpy(extension.Buffer,".ted",5);extension.Size=4;
        game_stl::String stem;game_stl::Construct_Empty(&stem);
        const char* name=Thread_Path_Stem_UC(mode->Filename.c_str());
        Assign_String_TA(&stem,name,std::strlen(name));
        game_stl::String combined;
        Concatenate_Moved_Strings_SV(&combined,0xff,&stem,&extension);
        std::strcat(path,combined.c_str());
        game_stl::Tidy(&combined);game_stl::Tidy(&stem);game_stl::Tidy(&extension);
        if(!file.FileClass::Open_Name(path,0,false,false))return 0;
    }
    foundation::set_reference_fixup_mode(true);
    Debug_Printf("Loading base map '%s' \012",file.FileClass::Get_Filename());
    void* memory=game_stl::Game_New(0x38);
    auto* reader=memory?new(memory) ChunkReaderClass(&file):nullptr;
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if(id==0) {
            while(reader->Open_Micro_Chunk()) {
                if(reader->Cur_Micro_Chunk_Id()==6)reader->Read(&version,4,nullptr);
                reader->Close_Micro_Chunk();
            }
        } else if(id==1 || id==0x201) {
            // Signature from call sites 140360c27/46: RCX mode, RDX reader, R8B true, R9D zero, stack version -1.
            using Load=void(*)(void*,void*,std::uint8_t,std::uint32_t,std::int32_t);
            (*reinterpret_cast<Load* const*>(self))[0x78/8](self,reader,1,0,-1);
            if(id==1) {
                if(version<8) {mode->Version=version;if(version!=7)Start_Weather_Audio_YO(static_cast<void*>(&audio::Weather_Audio()),0,0.0f,version);}
                // GameModeClass slot 28, mode kind in EAX; slot 32 returns weather source in RAX.
                using Kind=std::int32_t(*)(void*);using Source=void*(*)(void*);
                if((*reinterpret_cast<Kind* const*>(self))[0xe0/8](self)==1) {
                    void* source=(*reinterpret_cast<Source* const*>(self))[0x100/8](self);
                    Set_Weather_Source_ZT(static_cast<void*>(&engine::graphics::Weather_System()),source);
                }
            }
        }
        reader->Close_Chunk();
    }
    if(reader) {
        // ChunkReaderClass scalar deleting destructor, slot 0, 140360d06.
        using Destroy=void*(*)(void*,std::uint32_t);(*reinterpret_cast<Destroy* const*>(reader))[0](reader,1);
    }
    file.FileClass::Close();
    foundation::set_reference_fixup_mode(false);mode->Loaded=1;return 1;
}
REIMPL_REPLACE(0x140360970,leaf::Load_Base_Map_AAE);
}

namespace {
struct Garrison_Pack_AAE { std::uint8_t Pad0[8]; std::uint32_t State,Target; float Position[3]; };
static_assert(offsetof(Garrison_Pack_AAE,State)==8);
static_assert(offsetof(Garrison_Pack_AAE,Target)==0xc);
static_assert(offsetof(Garrison_Pack_AAE,Position)==0x10);
struct Garrison_Type_AAE { std::uint8_t Pad[0x23ac]; std::int32_t Minimum; };
static_assert(offsetof(Garrison_Type_AAE,Minimum)==0x23ac);
struct Garrison_Object_AAE { std::uint8_t Pad0[0x78];float Position[3];std::uint8_t Pad84[0x18c];Garrison_Pack_AAE* Pack;std::uint8_t Pad218[0x80];Garrison_Type_AAE* Type;std::uint8_t Pad2a0[0xe1];std::uint8_t Slot4f,Slot50;std::uint8_t Pad383[5];std::uint8_t Slot56; };
static_assert(offsetof(Garrison_Object_AAE,Position)==0x78);
static_assert(offsetof(Garrison_Object_AAE,Pack)==0x210);
static_assert(offsetof(Garrison_Object_AAE,Type)==0x298);
static_assert(offsetof(Garrison_Object_AAE,Slot4f)==0x381);
static_assert(offsetof(Garrison_Object_AAE,Slot50)==0x382);
static_assert(offsetof(Garrison_Object_AAE,Slot56)==0x388);
struct Garrison_Listener_AAE { std::uint8_t Pad0[0x10];Garrison_Object_AAE* Owner;std::uint8_t Pad18[0x10];std::int32_t Stalled;float Last[3]; };
static_assert(offsetof(Garrison_Listener_AAE,Owner)==0x10);
static_assert(offsetof(Garrison_Listener_AAE,Stalled)==0x28);
static_assert(offsetof(Garrison_Listener_AAE,Last)==0x2c);
struct Bounds_AAE { std::uint8_t Pad[0xc];float Extent[3]; };
static_assert(offsetof(Bounds_AAE,Extent)==0xc);
}
namespace leaf {
void Handle_Garrison_Signal_AAE(void* self,void* source,std::int32_t signal,std::uintptr_t data) {
    auto* listener=static_cast<Garrison_Listener_AAE*>(self);auto* pack=listener->Owner->Pack;
    if(!pack)return;
    auto* mode=*engine::modes::Manager_Field<Mode_Members_AAE*,0x38>();
    auto* target=static_cast<Garrison_Object_AAE*>(collision::Find_Object_By_Id(mode->Registry,pack->Target));
    void* owner=static_cast<std::uint8_t*>(self)-0x18;
    auto disconnect=[&] { Disconnect_Garrison_Target_PB(owner); };
    if(target && static_cast<std::int32_t>(Remaining_Capacity_BW(target))<listener->Owner->Type->Minimum) {disconnect();return;}
    if(signal!=10) {
        if(signal==16)disconnect();
        else reimpl::original<void(*)(void*,void*,std::int32_t,std::uintptr_t)>(0x1404c30c0)(self,source,signal,data);
        return;
    }
    if(pack->State!=1) {
        if(pack->State==2) {reimpl::original<void(*)(void*)>(0x140444440)(owner);return;}
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),source,reinterpret_cast<std::uintptr_t>(owner)==0?nullptr:self,10);
        if(target) {
            std::uint32_t key=target->Slot50!=0xff?0x50:target->Slot4f!=0xff?0x4f:target->Slot56!=0xff?0x56:0;
            if(key) {
                // GameObjectClass slot 2 receives EDX key at 140443fc3.
                using Get=void*(*)(void*,std::uint32_t);void* behavior=(*reinterpret_cast<Get* const*>(target))[2](target,key);
                // Signature from call site 140443fd1: RCX behavior only, RAX ignored.
                if(behavior) {using Notify=void(*)(void*);(*reinterpret_cast<Notify* const*>(behavior))[0xf8/8](behavior);}
            }
        }
        pack->State=0;pack->Target=0x3fffff;return;
    }
    if(!target)return;
    float point[3];Get_Offset_Bone_Position_CM(owner,point,target);
    auto* bounds=static_cast<Bounds_AAE*>(GameObject_Get_Bounds_PA(listener->Owner));
    const float radius=foundation::Vector_Length3(bounds->Extent);
    const float x=point[0]-listener->Owner->Position[0],y=point[1]-listener->Owner->Position[1],z=point[2]-listener->Owner->Position[2];
    const float distance=foundation::Square_Root((x*x+y*y)+z*z)-radius;
    if(point[0]==listener->Last[0] && point[1]==listener->Last[1] && point[2]==listener->Last[2]) {
        ++listener->Stalled;if(listener->Stalled>=10){listener->Stalled=10;disconnect();return;}
    } else {for(int i=0;i<3;++i)listener->Last[i]=point[i];listener->Stalled=0;}
    if(!(distance>*reimpl::at<float>(0x140a28bcc))) {
        pack->State=2;for(int i=0;i<3;++i)pack->Position[i]=listener->Owner->Position[i];Approach_Garrison_ZW(owner);return;
    }
    if(GameObjectClass_Has_Active_Orders_OI(target)) {disconnect();return;}
    void* memory=game_stl::Game_New(0x68);void* event=memory?Construct_Move_To_Garrison_Event_Entry(memory):nullptr;
    Select_Approach_Point_PI(event,target,listener->Owner,4);Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
REIMPL_REPLACE(0x140443d10,leaf::Handle_Garrison_Signal_AAE);
}

namespace {
struct Sequence_Pack_AAE { std::uint8_t Pad[0xc];std::uint32_t Frame; };
static_assert(offsetof(Sequence_Pack_AAE,Frame)==0xc);
struct Sequence_Type_AAE { std::uint8_t Pad0[0x1240];void* Effect;std::uint8_t Pad1248[0xc8];void* Sound;std::uint8_t Pad1318[0xad0];std::int32_t SoundIndex; };
static_assert(offsetof(Sequence_Type_AAE,Effect)==0x1240);
static_assert(offsetof(Sequence_Type_AAE,Sound)==0x1310);
static_assert(offsetof(Sequence_Type_AAE,SoundIndex)==0x1de8);
struct Sequence_Object_AAE { std::uint8_t Pad0[0x38];std::uint8_t Signals[0x20];std::int32_t Player;std::uint8_t Pad5c[0x1c];float Position[3];std::uint8_t Pad84[0xd4];Sequence_Pack_AAE* Pack;std::uint8_t Pad160[0x138];Sequence_Type_AAE* Type; };
static_assert(offsetof(Sequence_Object_AAE,Signals)==0x38);
static_assert(offsetof(Sequence_Object_AAE,Player)==0x58);
static_assert(offsetof(Sequence_Object_AAE,Position)==0x78);
static_assert(offsetof(Sequence_Object_AAE,Pack)==0x158);
static_assert(offsetof(Sequence_Object_AAE,Type)==0x298);
struct Mode_Frame_AAE {void* Vtable;std::uint8_t Pad8[8];std::uint32_t Frame;};
static_assert(offsetof(Mode_Frame_AAE,Frame)==0x10);
struct Scale_Request_AAE {std::uint8_t Prefix[0x20];void* Target;std::uint8_t Tail[0x28];};
static_assert(offsetof(Scale_Request_AAE,Target)==0x20);
static_assert(sizeof(Scale_Request_AAE)==0x50);
struct Sounds_Type_AAE {std::uint8_t Pad0[0x24e8];std::int32_t PrimaryCount;std::uint8_t Pad24ec[0x44];std::int32_t AlliedCount;};
static_assert(offsetof(Sounds_Type_AAE,PrimaryCount)==0x24e8);
static_assert(offsetof(Sounds_Type_AAE,AlliedCount)==0x2530);
struct Sound_Player_AAE {std::uint8_t Pad0[0x4c];std::int32_t Id;std::uint8_t Pad50[0x18];Sounds_Type_AAE* Type;};
static_assert(offsetof(Sound_Player_AAE,Id)==0x4c);
static_assert(offsetof(Sound_Player_AAE,Type)==0x68);
struct Persist_Pack_AAE {std::uint8_t Pad0[8];void* Pending;void* Created;void* Type;};
static_assert(offsetof(Persist_Pack_AAE,Pending)==8);
static_assert(offsetof(Persist_Pack_AAE,Created)==0x10);
static_assert(offsetof(Persist_Pack_AAE,Type)==0x18);
struct Persist_Type_AAE {std::uint8_t Pad0[0xe5];std::uint8_t Enabled;std::uint8_t Pade6[0x90a];void* Alternate;};
static_assert(offsetof(Persist_Type_AAE,Enabled)==0xe5);
static_assert(offsetof(Persist_Type_AAE,Alternate)==0x9f0);
struct Persist_Object_AAE {std::uint8_t Pad0[0x18];std::uint8_t Listener[0x20];std::uint8_t Signals[0x20];std::int32_t Player;std::uint8_t Pad5c[0x28];float Orientation[3];std::uint8_t Pad90[0xc0];Persist_Pack_AAE* Pack;std::uint8_t Pad158[0x140];Persist_Type_AAE* Type;std::uint8_t Pad2a0[0x18];void* Registry;std::uint8_t Pad2c0[0x9d];std::uint8_t Behavior2b;std::uint8_t Pad35e[0xd];std::uint8_t AddGlobal;std::uint8_t Pad36c[0x5f];std::uint8_t Flag;};
static_assert(offsetof(Persist_Object_AAE,Listener)==0x18);
static_assert(offsetof(Persist_Object_AAE,Signals)==0x38);
static_assert(offsetof(Persist_Object_AAE,Player)==0x58);
static_assert(offsetof(Persist_Object_AAE,Orientation)==0x84);
static_assert(offsetof(Persist_Object_AAE,Pack)==0x150);
static_assert(offsetof(Persist_Object_AAE,Type)==0x298);
static_assert(offsetof(Persist_Object_AAE,Registry)==0x2b8);
static_assert(offsetof(Persist_Object_AAE,Behavior2b)==0x35d);
static_assert(offsetof(Persist_Object_AAE,AddGlobal)==0x36b);
static_assert(offsetof(Persist_Object_AAE,Flag)==0x3cb);
}
namespace leaf {
std::uint32_t Update_Sequence_Behavior_AAE(void* self,void* input,std::uint32_t frame) {
    static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(input), static_cast<std::int32_t>(frame));
    auto* object=static_cast<Sequence_Object_AAE*>(input);auto* pack=object->Pack;if(!pack)return 0x650000;
    if(reimpl::original<bool(*)(void*)>(0x140491aa0)(pack)) {
        void* target=reimpl::original<void*(*)(void*)>(0x1404914c0)(pack);
        if(target) {
            if(input==target || !object->Type) reimpl::original<void(*)(void*)>(0x1404914a0)(pack);
            else {
                Scale_Request_AAE request;Construct_Object_Scale_Record_WS(&request,input);request.Target=target;Spawn_Projectile_ZU(&request);
                if(object->Type->Effect)Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<void,0x0>(),object->Type->Effect,object->Position,input,0.0f,0);
                reimpl::original<void(*)(void*)>(0x140491750)(pack);
            }
        }
    }
    auto* mode=*engine::modes::Manager_Field<Mode_Frame_AAE*,0x38>();
    if((mode?mode->Frame:0)<pack->Frame || !pack->Frame || !mode)return 0x650000;
    // Signature from call site 140492107: RCX mode, EDX player; pointer RAX.
    using Get=void*(*)(void*,std::int32_t);void* system=(*reinterpret_cast<Get* const*>(mode))[0x220/8](mode,object->Player);
    if(!system || !Singleton_Gate_Check_Entry(system))return 0x650000;
    auto* current=static_cast<Sound_Player_AAE*>(leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>()));
    if(current) {
        const auto index=object->Type->SoundIndex;
        if(index>=0) {
            bool same=current->Id==object->Player;
            if(!same) {
                void* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),object->Player);
                same=Flag_Table_Is_Clear_For_Entry(current,player);
            }
            void* sound=nullptr;
            if(same) {sound=object->Type->Sound;if(!sound && index<current->Type->PrimaryCount)sound=reimpl::original<void*(*)(void*,std::int32_t)>(0x14033e690)(current->Type,index);}
            else {
                void* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),object->Player);
                if(collision::Owners_Related(current,player) && index<current->Type->AlliedCount)sound=reimpl::original<void*(*)(void*,std::int32_t)>(0x14033e630)(current->Type,index);
            }
            if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
        }
    }
    pack->Frame=0;Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object->Signals,0x1f,0);return 0x650000;
}
REIMPL_REPLACE(0x140492010,leaf::Update_Sequence_Behavior_AAE);
void Update_Persisted_Object_AAE(void* self,void* input) {
    if(*engine::modes::Manager_Field<std::uint8_t,0xb0>())return;
    const bool blocked=Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>());
    if(!blocked && !foundation::load_flag())Create_Persisted_Tactical_Object_ZW(self,input);
    auto* object=static_cast<Persist_Object_AAE*>(input);auto* pack=object->Pack;
    if(!pack || !pack->Type || pack->Created || pack->Pending)return;
    if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()) && !((*engine::modes::Manager_Field<std::uint8_t,0xdc>()&8) && object->Type && object->Type->Enabled)) {
        Change_Object_Animation_YF(input,0x75,0xffff,0,0.0f,1.0f,0,0,0,0);return;
    }
    void* type=pack->Type;
    if(leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),0x2a,-1))type=static_cast<Persist_Type_AAE*>(type)->Alternate;
    float position[4];void* result=Object_Bone_Position_TD(self,position,input);
    pack->Created=Create_Object_ZI(object->Registry,type,object->Player,result,object->Orientation,1,0);
    if(!pack->Created)return;
    (+[](void* receiver, void* linked) -> void { ::gameobject::Set_Linked_Object(static_cast<GameObjectClass*>(receiver), static_cast<GameObjectClass*>(linked)); })(pack->Created,input);
    auto* created=static_cast<Persist_Object_AAE*>(pack->Created);
    if(created->Behavior2b!=0xff) {
        // GameObjectClass slot 2, EDX 0x2b, pointer result (14042e10d).
        using Get=void*(*)(void*,std::uint32_t);void* behavior=(*reinterpret_cast<Get* const*>(created))[2](created,0x2b);
        if(!behavior)return;
        reimpl::original<void(*)(void*,void*,void*)>(0x140524b30)(behavior,pack->Created,input);created=static_cast<Persist_Object_AAE*>(pack->Created);
    }
    if(created->AddGlobal!=0xff){Append_Object_To_Global_Vector_LU_Entry(created);created=static_cast<Persist_Object_AAE*>(pack->Created);}
    void* listener=self?static_cast<Persist_Object_AAE*>(self)->Listener:nullptr;
    Attach_Signal_If_Present_QP(statics::Signal_Generator(),created?created->Signals:nullptr,listener,0x28);
    static_cast<Persist_Object_AAE*>(pack->Created)->Flag=object->Flag;pack->Type=nullptr;
    for(std::int32_t i=0;i<static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);++i) {
        void* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i);
        if(player)Notify_Owner_Visibility_VR(input,player);
    }
}
REIMPL_REPLACE(0x14042df80,leaf::Update_Persisted_Object_AAE);
}

namespace {
// Moving-selection state; offsets read by 140738b90.
struct Moving_Selection_AAE {std::uint8_t Pad0[0x40];std::uint8_t Complete,UseBehavior;std::uint8_t Pad42[0xe];leaf_c::DynamicVectorOwner* Source;void* Behavior;float Weight;std::uint32_t Flags,Mask;std::uint8_t Pad6c[4];void* Accepted;void* Pending;};
static_assert(offsetof(Moving_Selection_AAE,Complete)==0x40);
static_assert(offsetof(Moving_Selection_AAE,UseBehavior)==0x41);
static_assert(offsetof(Moving_Selection_AAE,Source)==0x50);
static_assert(offsetof(Moving_Selection_AAE,Behavior)==0x58);
static_assert(offsetof(Moving_Selection_AAE,Weight)==0x60);
static_assert(offsetof(Moving_Selection_AAE,Flags)==0x64);
static_assert(offsetof(Moving_Selection_AAE,Mask)==0x68);
static_assert(offsetof(Moving_Selection_AAE,Accepted)==0x70);
static_assert(offsetof(Moving_Selection_AAE,Pending)==0x78);
struct Selection_Definition_AAE {std::uint8_t Pad0[0x20];std::int32_t Id;std::uint8_t Pad24[0x24];std::uint32_t Category;std::uint8_t Enabled;};
static_assert(offsetof(Selection_Definition_AAE,Id)==0x20);
static_assert(offsetof(Selection_Definition_AAE,Category)==0x48);
static_assert(offsetof(Selection_Definition_AAE,Enabled)==0x4c);
struct Selection_Behavior_AAE {std::uint8_t Pad0[0x20];Selection_Definition_AAE* Definition;};
static_assert(offsetof(Selection_Behavior_AAE,Definition)==0x20);
struct Selection_Node_AAE {void* Previous;Selection_Node_AAE* Next;void* Owner;void* Membership;};
static_assert(offsetof(Selection_Node_AAE,Next)==8);
static_assert(offsetof(Selection_Node_AAE,Membership)==0x18);
struct Selection_List_AAE {void* Vtable;Selection_Node_AAE Sentinel;};
static_assert(offsetof(Selection_List_AAE,Sentinel)==8);
struct Selection_Object_AAE {std::uint8_t Pad0[0x18];std::uint8_t Membership[0x20];std::uint8_t Pad38[0x303];std::uint8_t Attack;std::uint8_t Pad33c[0xc];std::uint8_t SpecialAttack;};
static_assert(offsetof(Selection_Object_AAE,Membership)==0x18);
static_assert(offsetof(Selection_Object_AAE,Attack)==0x33b);
static_assert(offsetof(Selection_Object_AAE,SpecialAttack)==0x348);
struct Selection_Coordinator_AAE {std::uint8_t Pad0[0x28];void** First;void** Last;};
static_assert(offsetof(Selection_Coordinator_AAE,First)==0x28);
static_assert(offsetof(Selection_Coordinator_AAE,Last)==0x30);
}
namespace leaf {
void Move_Selected_Behaviors_AAE(void* input,void* target,std::uint8_t initialize,std::uint32_t category) {
    auto* self=static_cast<Moving_Selection_AAE*>(input);
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 69: movement-coordinator system getter.
    using System=void*(*)(void*);void* system=(*reinterpret_cast<System* const*>(mode))[69](mode);
    void* coordinator=system?Create_Movement_Coordinator_UA(system):nullptr;
    if(self->UseBehavior && category<=12) {
        if(!self->Source){self->Behavior=nullptr;self->Complete=1;return;}
        void* best=nullptr;float minimum=1.0e18f; // 140800804
        for(std::int32_t i=0;i<(self->Source->List?self->Source->List->ActiveCount:0);++i) {
            auto* behavior=static_cast<Selection_Behavior_AAE*>(leaf_c::Vector_Element_Or_Null(self->Source,i));
            if(behavior->Definition->Category==category && behavior->Definition->Enabled && minimum>Clamp_Field_28_By_Value(behavior)) {best=behavior;minimum=Clamp_Field_28_By_Value(behavior);}
        }
        self->Behavior=best;
        if(!best) {
            if(self->Source) {
                // GameObjectClass inherits RootClass slot 1: uint32 Release(), no explicit arguments.
                using Release=std::uint32_t(*)(void*);(*reinterpret_cast<Release* const*>(self->Source))[1](self->Source);self->Source=nullptr;
            }
            self->Complete=1;return;
        }
    }
    if(initialize)Initialize_Moving_Selection_UN(input,0,0,0); // volatile pass-throughs after calls, rule 9
    if(!self->Accepted || !self->Pending){self->Complete=1;return;}
    auto* list=static_cast<Selection_List_AAE*>(self->Pending);
    auto* node=list->Sentinel.Next;
    while(node!=&list->Sentinel) {
        auto* object=node->Membership?reinterpret_cast<Selection_Object_AAE*>(static_cast<std::uint8_t*>(node->Membership)-offsetof(Selection_Object_AAE,Membership)):nullptr;
        if(object) {
            if(self->UseBehavior && (object->SpecialAttack!=0xff || object->Attack!=0xff)) {
                auto* behavior=static_cast<Selection_Behavior_AAE*>(self->Behavior);
                if(Dispatch_Attack_WB(object,target,behavior?behavior->Definition->Id:0,1,0,0xffffffff,0)!=1) {
                    auto* membership=node->Membership;
                    if(membership){node=node->Next;Detach_Intrusive_Membership_BP(list,membership);}
                    node=node->Next;continue; // original advances twice on successful detach
                }
            }
            if(coordinator && Can_Move_Object_PU(system,object)) {
                Remove_Object_From_Coordinators_NM(system,object);
                // Signature from call site 140738df2: RCX coordinator, RDX object, R8D zero.
                using Add=void(*)(void*,void*,std::uint32_t);(*reinterpret_cast<Add* const*>(coordinator))[3](coordinator,object,0);
                Attach_Intrusive_Membership_BP(self->Accepted,object->Membership,1);
            }
        }
        node=node->Next;
    }
    if(!coordinator)return;
    auto* records=static_cast<Selection_Coordinator_AAE*>(coordinator);
    if(static_cast<std::int32_t>(records->Last-records->First)) {
        Movement_Command_AAE order;
        std::memset(order.Position,0,sizeof(order.Position));order.Facing[0]=0;order.Facing[1]=0;order.Facing[2]=0;
        order.Offsets[0]=order.Offsets[1]=order.Offsets[2]=0x5d5e0b6b;order.Kind=3;order.Target=target;
        order.Reserved30=self->UseBehavior?reinterpret_cast<std::uintptr_t>(self->Behavior):0;
        order.Reserved38=order.Reserved40=0;order.Flags48=self->Flags;order.Mask4c=self->Mask;
        order.Reserved50=0;order.Weight54=0x5d5e0b6b;order.Reserved58=order.Flags5c=0;order.Flags60=0x1000001;
        if(self->Weight!=1.0e18f)std::memcpy(&order.Weight54,&self->Weight,4);
        Set_Movement_Destination_ZL(coordinator,&order);
    } else Remove_Pointer_And_Delete_Entry(system,coordinator);
}
REIMPL_REPLACE(0x140738b90,leaf::Move_Selected_Behaviors_AAE);
}

namespace {
// InvadeEventClass, command player and inline object-id array.
struct Invasion_Event_AAE {std::uint8_t Pad0[0x24];std::int32_t Player;std::uint8_t Pad28[0x20];std::int32_t Ids[127];std::int32_t Count;std::uint32_t Target;std::uint8_t Notify;};
static_assert(offsetof(Invasion_Event_AAE,Player)==0x24);
static_assert(offsetof(Invasion_Event_AAE,Ids)==0x48);
static_assert(offsetof(Invasion_Event_AAE,Count)==0x244);
static_assert(offsetof(Invasion_Event_AAE,Target)==0x248);
static_assert(offsetof(Invasion_Event_AAE,Notify)==0x24c);
struct Invasion_Mode_AAE {std::uint8_t Pad0[0x18];void* Registry;std::uint8_t Pad20[0x80];std::uint8_t Story[1];};
static_assert(offsetof(Invasion_Mode_AAE,Registry)==0x18);
static_assert(offsetof(Invasion_Mode_AAE,Story)==0xa0);
struct Invasion_Object_AAE {std::uint8_t Pad0[0x58];std::int32_t Player;};
static_assert(offsetof(Invasion_Object_AAE,Player)==0x58);
}
namespace leaf {
void Execute_Invasion_Event_AAE(void* input) {
    auto* self=static_cast<Invasion_Event_AAE*>(input);
    auto* mode=*engine::modes::Manager_Field<Invasion_Mode_AAE*,0x38>();
    if(mode) {
        // GameModeClass slot 28: mode discriminator, EAX return.
        using Kind=std::int32_t(*)(void*);bool blocked=(*reinterpret_cast<Kind* const*>(mode))[28](mode)==0 && *engine::modes::Manager_Field<std::int32_t,0x2c>()>0;
        if((*engine::modes::Manager_Field<std::uint8_t,0xf0>() || static_cast<std::int32_t>((*audio::Speech_Field<std::uintptr_t,0x68>()-*audio::Speech_Field<std::uintptr_t,0x60>())>>3)) && !leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>()) && Has_Current_Owner_Record_BZ((*engine::modes::Manager_Field<Invasion_Mode_AAE*,0x38>())->Registry))return;
        if(blocked)return;
    }
    foundation::OwnedTrivialVector<std::int32_t> ids;
    auto* child=static_cast<Invasion_Mode_AAE*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
    void* target=collision::Find_Object_By_Id(child->Registry,self->Target);
    if(self->Notify==1) {
        engine::saves::Invasion_Notification_Flag()=1;
        // Signature from call site 14049004f: no argument register survives lookup.
        engine::saves::Invasion_Save_Handler()();
    } else engine::saves::Invasion_Notification_Flag()=0;
    Append_Global_Dword_Vector_OA(nullptr,0);Append_Global_Dword_Vector_OA(self->Ids,self->Count);
    bool any=false;
    for(std::int32_t i=0;i<self->Count;++i) {
        child=static_cast<Invasion_Mode_AAE*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
        auto* object=static_cast<Invasion_Object_AAE*>(collision::Find_Object_By_Id(child->Registry,self->Ids[i]));
        if(object && object->Player==self->Player) {
            if(ids.ActiveCount>=ids.VectorMax) {
                const std::int32_t capacity=ids.VectorMax+((ids.VectorMax/10<10)?10:ids.VectorMax/10);
                auto* storage=reimpl::call<std::int32_t*>(0x140769c9c,static_cast<std::size_t>(capacity)*4);
                if(ids.Vector) {
                    for(std::int32_t j=0;j<ids.VectorMax && j<capacity;++j)storage[j]=ids.Vector[j];
                    reimpl::call<void>(0x140769c94,ids.Vector,std::size_t(0));
                }
                ids.Vector=storage;ids.VectorMax=capacity;
            }
            ids.Vector[ids.ActiveCount++]=self->Ids[i];
        }
        mode=*engine::modes::Manager_Field<Invasion_Mode_AAE*,0x38>();
        if(reimpl::original<bool(*)(void*,void*,void*,std::uint8_t)>(0x140326a30)(mode->Story,object,target,1)) {any=true;engine::saves::Invasion_Notification_Flag()=0;}
        Post_Landed_Story_Events_UE((*engine::modes::Manager_Field<Invasion_Mode_AAE*,0x38>())->Story,target,object);
    }
    bool final=reimpl::original<bool(*)(void*,void*,void*,std::uint8_t)>(0x140326a30)((*engine::modes::Manager_Field<Invasion_Mode_AAE*,0x38>())->Story,nullptr,target,1);
    if(!any) {
        if(final)reimpl::original<void(*)(void*,void*)>(0x1403286f0)((*engine::modes::Manager_Field<Invasion_Mode_AAE*,0x38>())->Story,target);
        else if(ids.ActiveCount>0) {
            child=static_cast<Invasion_Mode_AAE*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
            Initiate_Land_Invasion_ZO(child->Registry,self->Target,&ids,self->Player,-1,nullptr,0);
        }
    }
    // The native owner releases the borrowed-call scratch on return or unwind.
}
REIMPL_REPLACE(0x14048ff50,leaf::Execute_Invasion_Event_AAE);
}

namespace {
// Tactical mouse command state; the two screen points and drag flags are read at 14003b43b onward.
struct Mouse_Command_AAE {std::uint8_t Pad0[0xef];std::uint8_t DragFirst;std::uint8_t Padf0[4];float First[2];std::uint8_t Padfc[0x15];std::uint8_t DragSecond;std::uint8_t Pad112[6];float Second[2];std::uint8_t SecondActive,FirstActive;std::uint8_t Pad122[0x7b6];std::uint8_t Formation;std::uint8_t Pad8d9[0xb];std::uint8_t MoveCentroid;};
static_assert(offsetof(Mouse_Command_AAE,DragFirst)==0xef);
static_assert(offsetof(Mouse_Command_AAE,First)==0xf4);
static_assert(offsetof(Mouse_Command_AAE,DragSecond)==0x111);
static_assert(offsetof(Mouse_Command_AAE,Second)==0x118);
static_assert(offsetof(Mouse_Command_AAE,SecondActive)==0x120);
static_assert(offsetof(Mouse_Command_AAE,FirstActive)==0x121);
static_assert(offsetof(Mouse_Command_AAE,Formation)==0x8d8);
static_assert(offsetof(Mouse_Command_AAE,MoveCentroid)==0x8e4);
struct Mouse_Mode_AAE {std::uint8_t Pad0[0x18];void* Registry;std::uint8_t Pad20[0x70];void* Camera;};
static_assert(offsetof(Mouse_Mode_AAE,Registry)==0x18);
static_assert(offsetof(Mouse_Mode_AAE,Camera)==0x90);
struct Mouse_Point_AAE {float X,Y,Z;};
static_assert(sizeof(Mouse_Point_AAE)==12);
Mouse_Point_AAE Ground_Intersection_AAE(const Mouse_Point_AAE& p,const Mouse_Point_AAE& d) {
    Mouse_Point_AAE result;
    result.Y=(((p.Y+d.Y)-p.Y)/((p.Z+d.Z)-p.Z))*(0.0f-p.Z)+p.Y;
    result.X=(((p.X+d.X)-p.X)/((p.Z+d.Z)-p.Z))*(0.0f-p.Z)+p.X;result.Z=0;return result;
}
}
namespace leaf {
void Issue_Mouse_Movement_AAE(void* input,const float* point,std::uint8_t queued,std::uint8_t playSound) {
    auto* trace=engine::application::barrage_move_trace;
    if(trace)trace->movement=1;
    auto* self=static_cast<Mouse_Command_AAE*>(input);Clear_Selection_And_Release_Objects_BV(input);
    bool control=reimpl::original<bool(*)()>(0x14020e2b0)();bool alt=reimpl::original<bool(*)()>(0x14020e290)();
    std::uint32_t flags=4;std::uint8_t special=0,alternate=0;
    if((control && alt) || *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc0>()){special=1;flags=6;}
    else if(control || *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc3>()){alternate=1;flags=5;}
    if(queued)flags|=0x80;
    bool changed=(alt || *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc4>()) && !special;
    if(!changed)Set_Changed_Value_RY(engine::modes::Manager_Field<void,0x0>(),0);
    auto value=*engine::modes::Manager_Field<std::int32_t,0xb4>();if(value==1)flags|=8;
    if(changed && !value)Set_Changed_Value_RY(engine::modes::Manager_Field<void,0x0>(),1);
    const float* screen=self->FirstActive==1?self->First:self->Second;
    float dx=static_cast<float>(foundation::Absolute(static_cast<double>(screen[0]-point[0])));
    float dy=static_cast<float>(foundation::Absolute(static_cast<double>(screen[1]-point[1])));
    float distance=static_cast<float>(foundation::Absolute(static_cast<double>(dx>dy?screen[0]-point[0]:screen[1]-point[1])));
    const bool inactive=Has_Inactive_Local_Object_QD();
    if(trace)trace->inactive=inactive;
    if(!inactive) {
        Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);
        *engine::ui::Command_Bar_At<std::uint16_t,0x140b29fc1>()=0;*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc0>()=0;return;
    }
    auto* mode=*engine::modes::Manager_Field<Mouse_Mode_AAE*,0x38>();
    std::int32_t kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(mode) {
        // GameModeClass slot 28, integer discriminator.
        using Kind=std::int32_t(*)(void*);kind=(*reinterpret_cast<Kind* const*>(mode))[28](mode);mode=*engine::modes::Manager_Field<Mouse_Mode_AAE*,0x38>();
    }
    Mouse_Point_AAE destination;void* event=nullptr;
    auto drag=[&]{return (self->FirstActive==1 && self->DragFirst && distance>*engine::config::Game_Constants_Field<float,0x11f4>()) || (self->SecondActive==1 && self->DragSecond && distance>*engine::config::Game_Constants_Field<float,0x11f4>());};
    auto makeEvent=[](std::size_t bytes,std::uintptr_t constructor)->void* {void* storage=reimpl::call<void*>(0x140769c58,bytes);return storage?reimpl::original<void*(*)(void*)>(constructor)(storage):nullptr;};
    if(kind==1) {
        if(!mode)return;
        Mouse_Point_AAE target{};Screen_Terrain_Point_TA(mode,static_cast<std::int32_t>(point[0]),static_cast<std::int32_t>(point[1]),&target.X);destination=target;
        if(!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>()) && self->MoveCentroid){
            if(trace)trace->centroid=1;
            Move_Selected_Centroid_YC(input,&target.X);return;
        }
        if(drag()) {
            screen=self->FirstActive==1?self->First:self->Second;
            Mouse_Point_AAE start{};Screen_Terrain_Point_TA(mode,static_cast<std::int32_t>(screen[0]),static_cast<std::int32_t>(screen[1]),&start.X);destination=start;
            Mouse_Point_AAE rotation;Direction_To_Euler_BV(&rotation,&start,&target);
            screen=self->FirstActive==1?self->First:self->Second;float pick[2]={screen[0],screen[1]};void* object=Pick_Object_At_Point_SO(input,pick,nullptr);
            auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
            void* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>((*engine::modes::Manager_Field<Mouse_Mode_AAE*,0x38>())->Registry),player);
            if(object && list && Value_List_Contains(list,static_cast<Selection_Object_AAE*>(object)->Membership)) {
                event=makeEvent(0x250,0x140409b40);::tiny::Set_Float_Field<0x48>(event,rotation.Z);goto dispatch;
            }
            if(self->Formation) {event=makeEvent(0x260,0x1403add90);reimpl::original<void(*)(void*,const void*,float,std::uint32_t)>(0x1403ae420)(event,&start,rotation.Z,flags);goto dispatch;}
        }
        event=makeEvent(0x60,0x1403acee0);Set_Event_Fields_48(event,reinterpret_cast<const std::uint32_t*>(&target),flags,0);
    } else {
        Mouse_Point_AAE origin,direction;
        Camera_Pixel_Ray_RY(mode->Camera,static_cast<std::int32_t>(point[0]),static_cast<std::int32_t>(point[1]),&origin.X,&direction.X);
        Mouse_Point_AAE target=Ground_Intersection_AAE(origin,direction);destination=target;
        if(!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>()) && self->MoveCentroid){Move_Selected_Centroid_YC(input,&target.X);return;}
        if(drag()) {
            screen=self->FirstActive==1?self->First:self->Second;
            Mouse_Point_AAE startOrigin,startDirection;
            mode=*engine::modes::Manager_Field<Mouse_Mode_AAE*,0x38>();
            Camera_Pixel_Ray_RY(mode->Camera,static_cast<std::int32_t>(screen[0]),static_cast<std::int32_t>(screen[1]),&startOrigin.X,&startDirection.X);
            Mouse_Point_AAE start=Ground_Intersection_AAE(startOrigin,startDirection);destination=start;
            mode=*engine::modes::Manager_Field<Mouse_Mode_AAE*,0x38>();
            Camera_Pixel_Ray_RY(mode->Camera,static_cast<std::int32_t>(point[0]),static_cast<std::int32_t>(point[1]),&startOrigin.X,&startDirection.X);
            Mouse_Point_AAE finish=Ground_Intersection_AAE(startOrigin,startDirection),rotation;
            Direction_To_Euler_BV(&rotation,&start,&finish);
            screen=self->FirstActive==1?self->First:self->Second;float pick[2]={screen[0],screen[1]};void* object=Pick_Object_At_Point_SO(input,pick,nullptr);
            auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
            void* list=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>((*engine::modes::Manager_Field<Mouse_Mode_AAE*,0x38>())->Registry),player);
            if(object && list && Value_List_Contains(list,static_cast<Selection_Object_AAE*>(object)->Membership)) {event=makeEvent(0x250,0x140409b40);::tiny::Set_Float_Field<0x48>(event,rotation.Z);}
            else {event=makeEvent(0x68,0x1403ae950);reimpl::original<void(*)(void*,const void*,const void*,float,std::uint32_t)>(0x1403aedc0)(event,&origin,&start,rotation.Z,flags);}
        } else {event=makeEvent(0x68,0x1403ae4a0);reimpl::original<void(*)(void*,const void*,const void*,std::uint32_t)>(0x1403ae8b0)(event,&origin,&target,flags);}
    }
dispatch:
    if(trace)trace->submit=event!=nullptr;
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);Spawn_Map_Indicator_ZY(input,&destination.X,queued,alternate,special);
    *engine::ui::Command_Bar_At<std::uint16_t,0x140b29fc1>()=0;*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc0>()=0;
    if(playSound==1){if(alternate)Play_Selection_Command_SFX_XJ(input,nullptr,nullptr,nullptr);else Play_Selection_Move_ZQ(input,&destination.X);}
}
REIMPL_REPLACE(0x14003b360,leaf::Issue_Mouse_Movement_AAE);
}

namespace {
struct Text_Event_AAE {std::int32_t Kind;std::uint32_t Pad4;game_stl::String Name;};
static_assert(offsetof(Text_Event_AAE,Kind)==0);
static_assert(offsetof(Text_Event_AAE,Name)==8);
struct Text_Node_AAE {Text_Node_AAE* Left;Text_Node_AAE* Parent;Text_Node_AAE* Right;std::uint8_t Color,Nil;std::uint8_t Pad1a[6];game_stl::String Key;};
static_assert(offsetof(Text_Node_AAE,Left)==0);
static_assert(offsetof(Text_Node_AAE,Parent)==8);
static_assert(offsetof(Text_Node_AAE,Right)==0x10);
static_assert(offsetof(Text_Node_AAE,Color)==0x18);
static_assert(offsetof(Text_Node_AAE,Nil)==0x19);
static_assert(offsetof(Text_Node_AAE,Key)==0x20);
static_assert(sizeof(Text_Node_AAE)==0x40);
struct Text_Tree_AAE {Text_Node_AAE* Head;std::uint64_t Size;};
static_assert(offsetof(Text_Tree_AAE,Head)==0);
static_assert(offsetof(Text_Tree_AAE,Size)==8);
struct Text_Hint_AAE {void* Parent;std::uint64_t Side;std::uint8_t Duplicate;std::uint8_t Pad11[7];};
static_assert(offsetof(Text_Hint_AAE,Duplicate)==0x10);
static_assert(sizeof(Text_Hint_AAE)==0x18);
bool Text_Name_Is_AAE(const game_stl::String& value,const char* name,std::size_t length) {return value.Size==length && std::memcmp(value.c_str(),name,length)==0;}
void Copy_Text_Key_AAE(game_stl::String& text) {
    game_stl::Construct_Empty(&text);
    auto* record=static_cast<game_stl::String*>(leaf::Get_Record32_SD(*reimpl::at<void*>(0x140a625f8),*reimpl::at<std::uint32_t>(0x140a1223c)));
    if(&text!=record)leaf::Assign_String_TA(&text,record->c_str(),record->Size);
}
int Compare_Text_AAE(const game_stl::String& a,const game_stl::String& b) {
    const auto count=a.Size<b.Size?a.Size:b.Size;int comparison=std::memcmp(a.c_str(),b.c_str(),static_cast<std::size_t>(count));
    if(comparison)return comparison;return a.Size<b.Size?-1:a.Size>b.Size?1:0;
}
}
namespace leaf {
void Handle_Text_Editor_Event_AAE(void* input) {
    auto* event=static_cast<Text_Event_AAE*>(input);
    if(!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12238)))return;
    if(!event->Kind){Shutdown_Text_ID_Tracking_WU();return;}
    auto matches=[&](const char* name,std::size_t size){return Text_Name_Is_AAE(event->Name,name,size);};
    if(event->Kind==10) {
        if(matches("IDC_LANGUAGE_LIST",17)) {
            game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;
            game_stl::String name;name.Pointer=static_cast<char*>(game_stl::Game_New(32));name.Size=17;name.Capacity=31;
            std::memcpy(name.Pointer,"IDC_LANGUAGE_LIST\000",18);
            const auto language=Read_Entry_Wide_Text_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12238),reinterpret_cast<const std::string*>(&name),&text,nullptr,nullptr,nullptr);
            game_stl::Tidy(&name);
            *reimpl::at<std::uint32_t>(0x140a625f4)=language;
            Clear_Owned_Text_Arrays_KW(*reimpl::at<void*>(0x140a62600));
            localization::Load_File(*reimpl::at<void*>(0x140a62600),language,reimpl::at<const char>(0x140800a50));
            Populate_Language_List_TV();Populate_Local_Text_List_VA();game_stl::Tidy(&text);
        } else if(matches("IDC_TEXTID_LIST",15))Refresh_Text_Selection_VC();
        return;
    }
    if(event->Kind==2) {
        Clear_Active_Sfx_UA(audio::Primary_Sound_Manager_Field<void,0x0>());Clear_Stream_Entry_List(audio::Music_Field<void,0x0>());Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),1);
        if(matches("IDC_VIEW_ALL_RADIO_BUTTON",25)) {
            *reimpl::at<std::uint8_t>(0x140a12240)=1;*reimpl::at<std::uint8_t>(0x140a625f1)=0;
            Refresh_Text_Id_List_ZT();*reimpl::at<std::int32_t>(0x140a1223c)=-1;Refresh_Text_Selection_VC();
        }
        if(matches("IDC_VIEW_FLAGGED_RADIO_BUTTON",29)) {
            *reimpl::at<std::uint8_t>(0x140a12240)=0;*reimpl::at<std::uint8_t>(0x140a625f1)=1;
            Refresh_Text_Id_List_ZT();*reimpl::at<std::int32_t>(0x140a1223c)=-1;Refresh_Text_Selection_VC();
        }
        return;
    }
    if(event->Kind!=1)return;
    if(matches("IDC_CANCEL_BUTTON",17))Shutdown_Text_ID_Tracking_WU();
    if(matches("IDC_SEARCH_BUTTON",17))Search_Text_Id_VJ();
    auto* tree=reimpl::at<Text_Tree_AAE>(0x140a62608);
    if(matches("IDC_FLAG_BUTTON",15) && *reimpl::at<std::int32_t>(0x140a1223c)>=0) {
        game_stl::String key;Copy_Text_Key_AAE(key);Text_Hint_AAE hint;
        auto* result=static_cast<Text_Hint_AAE*>(Find_Tree_Hint_QI(tree,&hint,tree->Head,&key));
        Text_Hint_AAE location=*result;
        if(!location.Duplicate) {
            if(tree->Size==0x3ffffffffffffff)leaf::Throw_Vector_Too_Long_RZ();
            auto* head=tree->Head;auto* node=static_cast<Text_Node_AAE*>(game_stl::Game_New(0x40));
            node->Key.Pointer=nullptr;node->Key.Size=0;node->Key.Capacity=0;
            if(key.Size<16){std::memcpy(node->Key.Buffer,key.c_str(),16);node->Key.Capacity=15;}
            else {node->Key.Capacity=key.Size|15; if(node->Key.Capacity>0x7fffffffffffffff)node->Key.Capacity=0x7fffffffffffffff;
                node->Key.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(node->Key.Capacity+1));std::memcpy(node->Key.Pointer,key.c_str(),static_cast<std::size_t>(key.Size+1));}
            node->Key.Size=key.Size;node->Left=node->Parent=node->Right=head;node->Color=node->Nil=0;
            Insert_Tree_Node_QI(tree,&location,node);
        }
        if(*reimpl::at<std::uint8_t>(0x140a12240))Recolor_Text_Id_YE(engine::graphics::Palette_Color(2));
        if(*reimpl::at<std::uint8_t>(0x140a625f1))Refresh_Text_Id_List_ZT();
        game_stl::Tidy(&key);
    }
    if(matches("IDC_UNFLAG_BUTTON",17) && *reimpl::at<std::int32_t>(0x140a1223c)>=0) {
        game_stl::String key;Copy_Text_Key_AAE(key);auto* found=tree->Head;auto* node=found->Parent;
        while(!node->Nil) {if(Compare_Text_AAE(node->Key,key)<0)node=node->Right;else{found=node;node=node->Left;}}
        if(!found->Nil && Compare_Text_AAE(key,found->Key)>=0 && found!=tree->Head) {
            auto* removed=static_cast<Text_Node_AAE*>(Extract_Tree_Node_LH(tree,found));game_stl::Tidy(&removed->Key);game_stl::Game_Delete(removed,0x40);
            if(*reimpl::at<std::uint8_t>(0x140a12240))Recolor_Text_Id_YE(engine::graphics::Palette_Color(1));
            if(*reimpl::at<std::uint8_t>(0x140a625f1)){*reimpl::at<std::int32_t>(0x140a1223c)=-1;Refresh_Text_Id_List_ZT();Refresh_Text_Selection_VC();}
        }
        game_stl::Tidy(&key);
    }
    if(matches("IDC_CLEAR_BUTTON",16)) {
        auto* head=tree->Head;Erase_String_Tree40_VL(reinterpret_cast<std::uintptr_t>(tree),reinterpret_cast<std::uintptr_t>(tree),head->Parent);
        head->Parent=head->Left=head->Right=head;tree->Size=0;
        if(*reimpl::at<std::uint8_t>(0x140a625f1)){*reimpl::at<std::int32_t>(0x140a1223c)=-1;Refresh_Text_Id_List_ZT();Refresh_Text_Selection_VC();}
    }
    if(matches("IDC_PLAYENG_BUTTON",18) && *reimpl::at<std::int32_t>(0x140a1223c)>=0) {
        game_stl::String key;Copy_Text_Key_AAE(key);
        void* speech=Find_Cinematic_By_Alias_CL(audio::Speech_Field<void,0x0>(),reinterpret_cast<const std::string*>(&key));
        if(speech)Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),speech);
        else {void* sound=Find_SFX_By_Alias_CL(audio::Primary_Sound_Manager_Field<void,0x0>(),reinterpret_cast<const std::string*>(&key));if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,1.0f,0,0);}
        game_stl::Tidy(&key);
    }
    if(matches("IDC_PLAYLOC_BUTTON",18) && *reimpl::at<std::int32_t>(0x140a1223c)>=0) {
        game_stl::String key;Copy_Text_Key_AAE(key);
        const auto old=localization::Current_As<std::int32_t>();localization::Current_As<std::int32_t>()=*reimpl::at<std::int32_t>(0x140a625f4);
        void* speech=Find_Cinematic_By_Alias_CL(audio::Speech_Field<void,0x0>(),reinterpret_cast<const std::string*>(&key));
        if(speech)Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),speech);
        else {void* sound=Find_SFX_By_Alias_CL(audio::Primary_Sound_Manager_Field<void,0x0>(),reinterpret_cast<const std::string*>(&key));if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,1.0f,0,0);}
        localization::Current_As<std::int32_t>()=old;game_stl::Tidy(&key);
    }
}
REIMPL_REPLACE(0x140120a00,leaf::Handle_Text_Editor_Event_AAE);
}

namespace {
struct Formation_Object_AAE;
struct Formation_Pack_AAE;
struct Formation_Path_AAE {game_stl::Vector<std::uint8_t> Keys,Words;std::uint32_t Value30;std::uint8_t Pad34[0x14];};
static_assert(offsetof(Formation_Path_AAE,Value30)==0x30);
static_assert(sizeof(Formation_Path_AAE)==0x48);
struct Formation_Order_AAE {std::uint8_t Pad0[0x28];Formation_Object_AAE* Target;std::uint8_t Pad30[0x18];std::uint32_t Flags;std::uint8_t Pad4c[0x11];std::uint8_t Independent;std::uint8_t Pad5e[0xa];};
static_assert(offsetof(Formation_Order_AAE,Target)==0x28);
static_assert(offsetof(Formation_Order_AAE,Flags)==0x48);
static_assert(offsetof(Formation_Order_AAE,Independent)==0x5d);
static_assert(sizeof(Formation_Order_AAE)==0x68);
struct Formation_Hash_Node_AAE {Formation_Hash_Node_AAE* Next;Formation_Hash_Node_AAE* Previous;std::int32_t Id;std::uint32_t Pad14;game_stl::Vector<Formation_Object_AAE*> Neighbors;};
static_assert(offsetof(Formation_Hash_Node_AAE,Previous)==8);
static_assert(offsetof(Formation_Hash_Node_AAE,Id)==0x10);
static_assert(offsetof(Formation_Hash_Node_AAE,Neighbors)==0x18);
struct Formation_Bucket_AAE {Formation_Hash_Node_AAE* First;Formation_Hash_Node_AAE* Last;};
struct Formation_State_AAE {std::uint8_t Pad0[0x10];game_stl::Vector<Formation_Object_AAE*> Objects;std::uint8_t Pad28[8];Formation_Hash_Node_AAE* Head;std::uint64_t HashSize;Formation_Bucket_AAE* Buckets;std::uint8_t Pad48[0x10];std::uint64_t Mask;std::uint8_t Pad60[8];Formation_Path_AAE Path;game_stl::Vector<Mouse_Point_AAE> Positions;std::uint8_t Padc8[0x18];game_stl::Vector<std::uint32_t> Indices;game_stl::Vector<Formation_Order_AAE> Orders;std::uint8_t Pad110[0x10c];float Speed;std::uint8_t Pad220[8];std::int32_t Mode;};
static_assert(offsetof(Formation_State_AAE,Objects)==0x10);
static_assert(offsetof(Formation_State_AAE,Head)==0x30);
static_assert(offsetof(Formation_State_AAE,Buckets)==0x40);
static_assert(offsetof(Formation_State_AAE,Mask)==0x58);
static_assert(offsetof(Formation_State_AAE,Path)==0x68);
static_assert(offsetof(Formation_State_AAE,Positions)==0xb0);
static_assert(offsetof(Formation_State_AAE,Indices)==0xe0);
static_assert(offsetof(Formation_State_AAE,Orders)==0xf8);
static_assert(offsetof(Formation_State_AAE,Speed)==0x21c);
static_assert(offsetof(Formation_State_AAE,Mode)==0x228);
struct Formation_Object_AAE {std::uint8_t Pad0[0x50];std::int32_t Id;std::uint8_t Pad54[0x24];float Position[3];std::uint8_t Pad84[0x24];Formation_Pack_AAE* Pack;std::uint8_t Padb0[0x1e8];void* Type;std::uint8_t Pad2a0[0x93];std::uint8_t HasLocomotor;};
static_assert(offsetof(Formation_Object_AAE,Id)==0x50);
static_assert(offsetof(Formation_Object_AAE,Position)==0x78);
static_assert(offsetof(Formation_Object_AAE,Pack)==0xa8);
static_assert(offsetof(Formation_Object_AAE,Type)==0x298);
static_assert(offsetof(Formation_Object_AAE,HasLocomotor)==0x333);
struct Formation_Pack_AAE {std::uint8_t Pad0[0x110];std::int32_t Group;std::uint8_t Pad114[0x18];float ForwardOffset,LateralOffset;std::uint8_t Pad134[0x20];float Separation,Speed,LateralSlope;std::uint8_t Pad160[0x90];Formation_State_AAE* Coordinator;};
static_assert(offsetof(Formation_Pack_AAE,Group)==0x110);
static_assert(offsetof(Formation_Pack_AAE,ForwardOffset)==0x12c);
static_assert(offsetof(Formation_Pack_AAE,LateralOffset)==0x130);
static_assert(offsetof(Formation_Pack_AAE,Separation)==0x154);
static_assert(offsetof(Formation_Pack_AAE,Speed)==0x158);
static_assert(offsetof(Formation_Pack_AAE,LateralSlope)==0x15c);
static_assert(offsetof(Formation_Pack_AAE,Coordinator)==0x1f0);
struct Formation_Path_Entry_AAE {std::uint8_t Pad0[0x18];Formation_Path_AAE Path;std::uint32_t Index;};
static_assert(offsetof(Formation_Path_Entry_AAE,Path)==0x18);
static_assert(offsetof(Formation_Path_Entry_AAE,Index)==0x60);
struct Formation_TLS_AAE {std::uint8_t Pad0[0xd4];std::int32_t Epoch;};
static_assert(offsetof(Formation_TLS_AAE,Epoch)==0xd4);
void* Formation_Locomotor_AAE(void* object) {
    // GameObjectClass slot 2, behavior id 1.
    using Get=void*(*)(void*,std::uint32_t);return (*reinterpret_cast<Get* const*>(object))[2](object,1);
}
bool Formation_Moving_AAE(void* locomotor) {
    // LocomotorBehaviorClass slot 56; 14062c980 reads EDX, 14042cbd0 ignores it.
    using Check=bool(*)(void*,std::uint32_t);return (*reinterpret_cast<Check* const*>(locomotor))[56](locomotor,0);
}
bool Formation_Uses_Path_AAE(void* locomotor) {
    // LocomotorBehaviorClass slot 57; 14042cc20 / 14062fb90, self only, AL result.
    using Check=bool(*)(void*);return (*reinterpret_cast<Check* const*>(locomotor))[57](locomotor);
}
float Formation_Abs_AAE(float value) {return static_cast<float>(foundation::Absolute(static_cast<double>(value)));}
float Formation_Min_AAE(float a,float b) {return a<b?a:b;}
float Formation_Max_AAE(float a,float b) {return a>b?a:b;}
float Formation_Base_Speed_AAE(void* type,void* object) {return collision::Collision_Type_Speed(type,object);}
Formation_Path_Entry_AAE* Formation_Current_Path_AAE(void* pack) {return static_cast<Formation_Path_Entry_AAE*>(collision::Collision_Last_Ticket(pack));}
Formation_Order_AAE* Formation_Last_Order_AAE(Formation_State_AAE* self) {return self->Orders.Last==self->Orders.First?static_cast<Formation_Order_AAE*>(foundation::Last_Formation_Order_Fallback()):self->Orders.Last-1;}
}
namespace leaf {
void Update_Formation_Speeds_AAE(void* input) {
    auto* self=static_cast<Formation_State_AAE*>(input);
    // Original b2f150: private local 300^2; no source/runtime-function readers.
    [[maybe_unused]] static constinit float distance_squared=300.0f*300.0f;
    Draw_Formation_Object_Bounds_TZ(input);Update_Movement_Coordinator_ZY(input);
    auto pathCount=static_cast<std::int32_t>(self->Indices.Last-self->Indices.First);
    if(pathCount!=static_cast<std::int32_t>(self->Positions.Last-self->Positions.First) || !pathCount)return;
    const auto count=static_cast<std::uint32_t>(self->Objects.Last-self->Objects.First);
    auto objectAt=[&](std::uint64_t i)->Formation_Object_AAE* {return i<static_cast<std::uint64_t>(self->Objects.Last-self->Objects.First)?self->Objects.First[i]:nullptr;};
    for(std::uint64_t i=0;i<count;++i)if(auto* object=objectAt(i))Update_Path_Speed_SS(input,object);
    for(std::uint64_t i=0;i<count;++i) {
        auto* object=objectAt(i);if(!object || !object->Pack)continue;auto* pack=object->Pack;
        void* locomotor=Formation_Locomotor_AAE(object);
        if(Formation_Moving_AAE(locomotor)) {
            const float x=object->Position[0],y=object->Position[1];auto* path=Formation_Current_Path_AAE(pack);
            if(path) {
                const auto* position=static_cast<float*>(Get_Entry_Clamped(&path->Path,path->Index));
                const float px=position[0],py=position[1];float delta[3];
                if(Get_Path_Segment_Delta(path,path->Index,delta)) {
                    float dx=delta[0],dy=delta[1],squared=dx*dx+dy*dy;
                    if(squared>0) {
                        std::int32_t bits;std::memcpy(&bits,&squared,4);bits=0x5f375a86-(bits>>1);float inverse;std::memcpy(&inverse,&bits,4);
                        const float half=squared*0.5f;inverse=inverse*(1.5f-(half*inverse)*inverse);inverse=inverse*(1.5f-(half*inverse)*inverse);dx=dx*inverse;dy=dy*inverse;
                    }
                    float lateral=dx*(y-py)+(x-px)*(-dy),desired=0;
                    if(Formation_Uses_Path_AAE(locomotor)) {
                        const float distance=Distance_Along_Path_KR(input,object);float sample[4];Interpolate_Path_KR(input,sample,object,distance);
                        Mouse_Point_AAE current;auto* record=static_cast<float*>(Record12_Copy_Current_Or_Default_Entry(pack,&current));
                        desired=(record[1]+pack->LateralOffset)+sample[1];
                    }
                    float difference=desired-lateral;
                    if(Formation_Abs_AAE(difference)>*engine::config::Game_Constants_Field<float,0x14cc>()) {
                        float tolerance=*engine::config::Game_Constants_Field<float,0x14cc>();if(!(0.0f>difference))tolerance=-tolerance;
                        pack->LateralSlope=(tolerance+difference)/ *engine::config::Game_Constants_Field<float,0x14d0>();continue;
                    }
                }
            }
        }
        pack->LateralSlope=0;
    }
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 70: moving-collision system getter (14041df8a).
    using GetSystem=void*(*)(void*);void* collisionSystem=(*reinterpret_cast<GetSystem* const*>(mode))[70](mode);
    auto* order=Formation_Last_Order_AAE(self);
    if(order->Independent) {
        for(std::uint64_t i=0;i<count;++i)if(auto* object=objectAt(i))if(auto* pack=object->Pack)pack->Speed=Formation_Base_Speed_AAE(self->Mode==1?object->Type:GameObject_Get_Effective_Type_OV(object),object);
        Update_Group_Target_Movement_XK(input);return;
    }
    for(std::uint64_t i=0;i<count;++i) {
        auto* object=objectAt(i);if(!object)continue;void* locomotor=Formation_Locomotor_AAE(object);
        if(!locomotor || !Formation_Uses_Path_AAE(locomotor) || !Formation_Moving_AAE(locomotor) || (collisionSystem && Has_Moving_Collision_MI(collisionSystem,object)))continue;
        float targetSeparation=0;
        if(Has_Mask_Bits_SD(order,2) && order->Target && order->Target->Pack) {
            auto* targetPack=order->Target->Pack;
            if(Formation_Current_Path_AAE(targetPack)) {
                auto* targetPath=Formation_Current_Path_AAE(targetPack);Formation_Path_AAE path;
                reimpl::original<void(*)(void*,const void*)>(0x14054e4e0)(&path,&targetPath->Path);path.Value30=1;
                if(Path_Record_Sequences_Equal_CR(&path,&self->Path))Signed_Path_Separation_OL(input,object,order->Target,&targetSeparation);
                reinterpret_cast<LocomotorSubObject*>(&path)->~LocomotorSubObject();
            }
        }
        auto* pack=object->Pack;
        std::uint32_t seed=(static_cast<std::uint32_t>(object->Id)^0xdeadbeef)&0x7fffffff;
        const std::int32_t random=static_cast<std::int32_t>((seed%0x1f31d)*0x41a7-(seed/0x1f31d)*0xb14);
        const std::int32_t hash=random<0?static_cast<std::int32_t>(static_cast<std::uint32_t>(random)+0x7fffffff):random;
        auto& bucket=self->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(hash))&self->Mask];
        auto* entry=bucket.Last;
        if(entry!=self->Head) {
            while(entry->Id>object->Id){if(entry==bucket.First){entry=nullptr;break;}entry=entry->Previous;}
            if(entry && entry->Id<object->Id)entry=nullptr;
        }
        if(!entry)entry=self->Head;
        if(entry==self->Head)continue;
        float total=0;std::uint32_t matches=0;
        for(std::uint32_t j=0;j<static_cast<std::uint64_t>(entry->Neighbors.Last-entry->Neighbors.First);++j) {
            auto* neighbor=entry->Neighbors.First[j];if(!neighbor)continue;void* otherLocomotor=Formation_Locomotor_AAE(neighbor);
            if(!otherLocomotor || !Formation_Uses_Path_AAE(otherLocomotor) || !Formation_Moving_AAE(otherLocomotor))continue;
            auto* other=neighbor->Pack;if(other->Group!=pack->Group)continue;
            Mouse_Point_AAE first,second;auto* a=static_cast<float*>(Record12_Copy_Current_Or_Default_Entry(other,&first));float separation=other->ForwardOffset+a[0];
            auto* b=static_cast<float*>(Record12_Copy_Current_Or_Default_Entry(pack,&second));separation=separation-(pack->ForwardOffset+b[0]);
            float expected;if(Signed_Path_Separation_OL(input,object,neighbor,&expected)) {
                const float tolerance=self->Mode==1?0.1f:20.0f;
                if(!(tolerance>Formation_Abs_AAE(separation-expected))){++matches;total=total+(expected-separation);}
            }
        }
        float correction=matches?total/static_cast<float>(static_cast<std::uint64_t>(matches)):0;
        if(Formation_Abs_AAE(targetSeparation)>20.0f)correction=(correction+targetSeparation)/2.0f;
        pack->Separation=correction;
    }
    float minimum=0,maximum=0;
    for(std::uint32_t i=0;i<count;++i)if(auto* object=objectAt(i))if(auto* pack=object->Pack){minimum=Formation_Min_AAE(pack->Separation,minimum);maximum=Formation_Max_AAE(pack->Separation,maximum);}
    const float selectedSpeed=Minimum_Selected_Speed_PC(&self->Objects);float slowSpeed;
    if(self->Mode==1)slowSpeed=Formation_Max_AAE(0.4f,1.0f-Formation_Abs_AAE(minimum)/12.0f)*selectedSpeed;
    else {
        slowSpeed=-1;
        for(std::uint32_t i=0;i<static_cast<std::uint32_t>(self->Objects.Last-self->Objects.First);++i)if(auto* object=objectAt(i)) {
            const float speed=Object_Type_Mode_Scale_OQ(GameObject_Get_Effective_Type_OV(object),object);if(!(slowSpeed>speed))slowSpeed=speed;
        }
        if(Has_Mask_Bits_SD(order,2) && order->Target && order->Target->HasLocomotor!=0xff) {
            auto* target=order->Target;float speed=Formation_Base_Speed_AAE(GameObject_Get_Effective_Type_OV(target),target)*0.5f;
            if(!(speed>slowSpeed)){target=order->Target;slowSpeed=Formation_Base_Speed_AAE(GameObject_Get_Effective_Type_OV(target),target)*0.5f;}
            target=order->Target;
            if(target->Pack && target->Pack->Coordinator) {
                auto* coordinator=target->Pack->Coordinator;
                std::uint32_t flags=coordinator->Orders.Last==coordinator->Orders.First?foundation::Movement_Command_Fallback_Flags():(coordinator->Orders.Last-1)->Flags;
                if(!(flags&0x10) && !(coordinator->Speed*0.5f>slowSpeed))slowSpeed=coordinator->Speed*0.5f;
            }
        }
    }
    for(std::uint64_t i=0;i<count;++i) {
        auto* object=objectAt(i);if(!object || !object->Pack || !object->Type)continue;auto* pack=object->Pack;void* type=object->Type;
        const float base=Formation_Base_Speed_AAE(self->Mode==1?type:GameObject_Get_Effective_Type_OV(object),object);
        float separation=pack->Separation;const float acceleration=Movement_Scaled_Factor_PT(type,object);float speed=selectedSpeed;
        if(separation>0 && maximum>0) {
            const float ratio=separation/Formation_Max_AAE(maximum,12.0f);speed=(1.0f-ratio)*selectedSpeed+ratio*base;
            float bound=foundation::Square_Root((acceleration*2.0f)*Formation_Abs_AAE(separation))+selectedSpeed;
            if(!(bound>speed))speed=bound;
        } else if(0.0f>separation && 0.0f>minimum) {
            const float ratio=separation/Formation_Min_AAE(minimum,-12.0f);speed=(1.0f-ratio)*selectedSpeed+ratio*slowSpeed;
        }
        float slope=pack->LateralSlope;
        float bound=foundation::Square_Root((acceleration*2.0f)*Formation_Abs_AAE(slope* *engine::config::Game_Constants_Field<float,0x14d0>()))+selectedSpeed;
        float limit=base;if(!(bound>base))limit=bound;
        float inverse=1.0f;float length=foundation::Square_Root(slope*slope+1.0f);
        if(static_cast<double>(length)>0.0){inverse=inverse/length;slope=inverse*slope;}
        speed=speed/inverse;if(slope>0 && !(limit/slope>speed))speed=limit/slope;
        pack->Speed=0.0f>speed?0:Formation_Min_AAE(base,speed);
    }
    Update_Group_Target_Movement_XK(input);
}
REIMPL_REPLACE(0x14041dbb0,leaf::Update_Formation_Speeds_AAE);
}
