#include "game/application/battle_scoring_trace.hpp"
#include "game/application/development_session.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/modes/mode_dispatch.hpp"
#include "game/modes/startup_bridges.hpp"
#include "game/leaf/leaf_xa/empty_routine.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/statics/static_templates.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_ar/flagged_registry_release.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/render/model_link.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/modes/score_list.hpp"
#include "game/modes/fogged_models.hpp"
#include "game/players/ship_names.hpp"
#include "game/foundation/story_flags.hpp"
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/foundation/trade_route_database.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/events/fleet_runtime.hpp"
#include "game/datapack/dp_b/fleet_data_pack.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/lua/cleanup.hpp"
namespace leaf {void Store_Value_At_Target_88_Entry(void*,void*,std::uint64_t);}
#include "game/render/lightning.hpp"
#include "game/ai/the_ai.hpp"
#include "game/audio/speech_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/modal_state.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/saves/object_id.hpp"
#include <cstdio>
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_persistence.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/scene_benchmarks.hpp"
#include "game/leaf/leaf_acp/leaf_api_acp.hpp"
#include "game/foundation/radical_inverse.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/net/float_quantizer.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/core/debug.hpp"
#include <windows.h>
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include <cstddef>
#include <cmath>
namespace {
// Local partial layouts follow loads and stores in the assigned routines.
struct Object_AAU {
    void** Vtable;
    std::uint8_t Pad08[0x48];
    std::uint32_t Id;
    std::uint8_t Pad54[0x24];
    float Position[3];
    std::uint8_t Pad84[0x24];
    void* Paths;
    std::uint8_t PadB0[8];
    void* Production;
    std::uint8_t PadC0[8];
    void* Transfer;
    std::uint8_t PadD0[0x30];
    void* AbilityData;
    std::uint8_t Pad108[0x270];
    std::uint8_t Countdown;
    std::uint8_t Pad379[0x27];
    std::uint8_t Flags;
};
static_assert(offsetof(Object_AAU,Id)==0x50);
static_assert(offsetof(Object_AAU,Position)==0x78);
static_assert(offsetof(Object_AAU,Paths)==0xa8);
static_assert(offsetof(Object_AAU,Production)==0xb8);
static_assert(offsetof(Object_AAU,Transfer)==0xc8);
static_assert(offsetof(Object_AAU,AbilityData)==0x100);
static_assert(offsetof(Object_AAU,Countdown)==0x378);
static_assert(offsetof(Object_AAU,Flags)==0x3a0);
struct Transfer_AAU { std::uint8_t Pad00[0x58]; Object_AAU* Handle; std::uint8_t Pad60[0x50]; std::int32_t Count; };
static_assert(offsetof(Transfer_AAU,Handle)==0x58);
static_assert(offsetof(Transfer_AAU,Count)==0xb0);
struct Behavior_AAU { std::uint8_t Pad00[0x28]; Object_AAU* Owner; };
static_assert(offsetof(Behavior_AAU,Owner)==0x28);
struct ModeGlobals_AAU { std::uint8_t Pad00[0x20]; void* Objects; };
static_assert(offsetof(ModeGlobals_AAU,Objects)==0x20);
struct Expiration_AAU { std::uint8_t Pad00[0x28]; float Seconds; };
static_assert(offsetof(Expiration_AAU,Seconds)==0x28);
struct GalacticMode_AAU {
    std::uint8_t Pad00[0x90]; void* Camera;
    std::uint8_t Pad98[0x19c]; float Time;
    std::uint8_t Pad238[0x130]; std::uint32_t PreviousFrame; std::uint32_t Frame;
};
static_assert(offsetof(GalacticMode_AAU,Camera)==0x90);
static_assert(offsetof(GalacticMode_AAU,Time)==0x234);
static_assert(offsetof(GalacticMode_AAU,PreviousFrame)==0x368);
static_assert(offsetof(GalacticMode_AAU,Frame)==0x36c);
struct HardpointType_AAU {
    std::uint8_t Pad00[0x48]; std::uint32_t Kind;
    std::uint8_t Pad4c[2]; std::uint8_t Animate;
    std::uint8_t Pad4f[0x171]; game_stl::String Primary; game_stl::String Secondary;
};
static_assert(offsetof(HardpointType_AAU,Kind)==0x48);
static_assert(offsetof(HardpointType_AAU,Animate)==0x4e);
static_assert(offsetof(HardpointType_AAU,Primary)==0x1c0);
static_assert(offsetof(HardpointType_AAU,Secondary)==0x1e0);
struct Hardpoint_AAU {
    std::uint8_t Pad00[0x10]; Object_AAU* Owner;
    std::uint8_t Pad18[8]; HardpointType_AAU* Type; float Health;
    std::uint8_t Pad2c[0x34]; std::uint32_t LastFrame;
    std::uint8_t Pad64[8]; std::uint8_t Active;
    std::uint8_t Pad6d[2]; std::uint8_t Repair;
    std::uint8_t Pad70[0x24]; std::int32_t Primary; std::int32_t Secondary;
};
static_assert(offsetof(Hardpoint_AAU,Owner)==0x10);
static_assert(offsetof(Hardpoint_AAU,Type)==0x20);
static_assert(offsetof(Hardpoint_AAU,Health)==0x28);
static_assert(offsetof(Hardpoint_AAU,LastFrame)==0x60);
static_assert(offsetof(Hardpoint_AAU,Active)==0x6c);
static_assert(offsetof(Hardpoint_AAU,Repair)==0x6f);
static_assert(offsetof(Hardpoint_AAU,Primary)==0x94);
static_assert(offsetof(Hardpoint_AAU,Secondary)==0x98);
struct LevelType_AAU { std::uint8_t Pad00[0x8b0]; LevelType_AAU* Previous; std::uint8_t Pad8b8[0x534]; std::uint32_t Cost; };
static_assert(offsetof(LevelType_AAU,Previous)==0x8b0);
static_assert(offsetof(LevelType_AAU,Cost)==0xdec);
struct Combatant_AAU {
    void** Vtable; std::uint8_t Pad08[0x20]; Object_AAU* Owner;
    std::uint8_t Pad30[0x10]; std::uint8_t Contained;
    std::uint8_t Pad41[7]; std::int32_t Level;
    std::uint8_t Pad4c[4]; LevelType_AAU* Type;
    std::uint32_t Cost; float Remaining; float Total;
};
static_assert(offsetof(Combatant_AAU,Owner)==0x28);
static_assert(offsetof(Combatant_AAU,Contained)==0x40);
static_assert(offsetof(Combatant_AAU,Level)==0x48);
static_assert(offsetof(Combatant_AAU,Type)==0x50);
static_assert(offsetof(Combatant_AAU,Cost)==0x58);
static_assert(offsetof(Combatant_AAU,Remaining)==0x5c);
static_assert(offsetof(Combatant_AAU,Total)==0x60);
struct TerrainCollision_AAU {
    void** Vtable; std::uint8_t Pad08[0x30]; std::int32_t PathId;
    std::uint8_t Pad3c[4]; Object_AAU** First; Object_AAU** Last;
    std::uint8_t Pad50[0x28]; std::int32_t State; std::uint32_t Retry;
};
static_assert(offsetof(TerrainCollision_AAU,PathId)==0x38);
static_assert(offsetof(TerrainCollision_AAU,First)==0x40);
static_assert(offsetof(TerrainCollision_AAU,Last)==0x48);
static_assert(offsetof(TerrainCollision_AAU,State)==0x78);
static_assert(offsetof(TerrainCollision_AAU,Retry)==0x7c);
}
#include "game/story/dialog_runtime.hpp"
namespace leaf {
double Benchmark_Fill_Rate_Forward_AAU() { return Benchmark_Fill_Rate_AAJ(); }
REIMPL_REPLACE(0x14013f3f0,leaf::Benchmark_Fill_Rate_Forward_AAU);
void TransportLandingBehaviorClass_Cancel_AAU(void* self) {
    auto* transfer=static_cast<Transfer_AAU*>(static_cast<Behavior_AAU*>(self)->Owner->Transfer);
    if (!transfer || !transfer->Count) return;
    Transfer_Objects_And_Notify_AAD(self,transfer);
    if (transfer->Handle) {
        Remove_Object_By_Id_AAG((*engine::modes::Manager_Field<ModeGlobals_AAU*,0x38>())->Objects,transfer->Handle->Id);
        transfer->Handle=nullptr;
    }
}
REIMPL_REPLACE(0x1406442d0,leaf::TransportLandingBehaviorClass_Cancel_AAU);
bool ConcentrateFireAttackAbilityClass_Activate_AAU(void* self,void* object,void* target) {
    // ConcentrateFireAttackAbilityClass slot 5, implementation 0x1406eef00.
    // Signature from call site 0x1406f538b: entry rcx/rdx/r8 are intact.
    const auto enabled=(*static_cast<bool(***)(void*,void*,void*)>(self))[5];
    auto* obj=static_cast<Object_AAU*>(object);
    if (!enabled(self,object,target) || !obj->AbilityData) return false;
    auto* ability=static_cast<Expiration_AAU*>(Scan_Records_From_Index_Entry(obj,0x25));
    const char* message;
    if (!ability) message=reimpl::at<const char>(0x1408c6250);
    // comiss 0,seconds; jb accepts unordered as well as positive seconds.
    else if (ability->Seconds<=0.0f) message=reimpl::at<const char>(0x1408c62c0);
    else if (obj->Countdown==0xff) message=reimpl::at<const char>(0x1408c6340);
    else { Apply_Area_Ability_AAH(self,object,target); return true; }
    Log_Warn_Message_Popup(message,0,0);
    return false;
}
REIMPL_REPLACE(0x1406f5370,leaf::ConcentrateFireAttackAbilityClass_Activate_AAU);
bool GalacticModeClass_Initialize_AAU(void* self,std::int32_t mode,std::int32_t tactical) {
    auto* obj=static_cast<GalacticMode_AAU*>(self);
    Initialize_Scene_Layers_UZ(self);
    Initialize_Mode_Managers_XU(self,mode,tactical);
    const float position[3]={-60.0f,0.0f,0.0f}; // .rdata 0x14086769c
    Translate_Camera_Local_BT(obj->Camera,position);
    Set_Interval_Ratio_And_Refresh(obj->Camera,-0.25f,0.25f,0.1875f,-0.1875f,10.0f,10000.0f);
    Set_Transform_Tail(obj->Camera,0.0f,1.0f,1.0f,0.0f);
    Set_Command_UI_Mode_AAJ(engine::ui::Command_Bar_At<void,0x140b27f60>(),1);
    Reset_Selection_Display_ZD(engine::ui::Command_Bar_At<void,0x140b27f60>());
    Initialize_Transmission_Resources_KS(&engine::story::Random_Plot_Generator());
    obj->Time=*engine::config::Game_Constants_Field<float,0x15bc>();
    obj->PreviousFrame=obj->Frame;
    obj->Frame+=Round_Scaled_Count_SG(engine::simulation::Synchronizer_Field<void,0x0>(),*engine::config::Game_Constants_Field<float,0x180>());
    return true;
}
REIMPL_REPLACE(0x1404b21f0,leaf::GalacticModeClass_Initialize_AAU);
void Update_Hardpoint_AAU(void* self,std::uint32_t frame) {
    auto* hp=static_cast<Hardpoint_AAU*>(self);
    if (!hp->Type || !hp->Owner || (hp->Owner->Flags&2)) return;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    if (mode && Byte_30_Of_Ptr_1F0_Or_Zero(mode)) return;
    const auto elapsed=frame-hp->LastFrame;
    hp->LastFrame=frame;
    if (hp->Type->Kind-5<=5 && hp->Active==1) Update_Weapon_AAJ(self,elapsed);
    if (hp->Type->Animate==1 && hp->Active==1 && hp->Owner && !(hp->Health<=0.0f)) {
        bool update=true;
        if (hp->Primary<0) {
            void* model=Resolve_Named_Model_KR(self);
            if (!model) update=false;
            else {
                const auto index=Find_Owner_String_Index_RW(model,hp->Type->Primary.c_str());
                if (index<0) update=false;
                else {
                    hp->Primary=index;
                    Set_Bit1_Of_Byte_At(model,index,1);
                    if (hp->Type->Secondary.Size) {
                        hp->Secondary=Find_Owner_String_Index_RW(model,hp->Type->Secondary.c_str());
                        Set_Bit1_Of_Byte_At(model,hp->Secondary,1);
                    }
                }
            }
        }
        if (update) Advance_Hardpoint_Angles_UO(self);
    }
    if (hp->Repair==1) Update_Hardpoint_Repair_ZU(self);
}
REIMPL_REPLACE(0x140387010,leaf::Update_Hardpoint_AAU);
void BaseCombatantClass_Update_Level_AAU(void* self,std::uintptr_t /*unused*/,float elapsed) {
    auto* obj=static_cast<Combatant_AAU*>(self);
    const float step=obj->Total/static_cast<float>(obj->Level);
    const float remaining=obj->Remaining-elapsed;
    obj->Remaining=remaining>0.0f?remaining:0.0f; // maxss selects zero on NaN
    // BaseCombatantClass slot 26, 0x1406cb910 (only rcx is read).
    if (!(obj->Total-step>=obj->Remaining) || !reinterpret_cast<bool(*)(void*)>(obj->Vtable[26])(self)) return;
    const auto level=obj->Level-1;
    LevelType_AAU* type=level>=1?obj->Type->Previous:nullptr;
    obj->Cost=0; obj->Remaining=0.0f; obj->Total=0.0f;
    if (type) obj->Cost=type->Cost;
    obj->Level=level; obj->Type=type;
    void* production=nullptr;
    if (obj->Owner) {
        // Signature from call site 0x1406cb9d2: rcx owner, edx=3.
        production=reinterpret_cast<void*(*)(void*,std::uint32_t)>(obj->Owner->Vtable[2])(obj->Owner,3);
        // Signature from call site 0x1406cb9e3: only rcx survives the call.
        if (production) (*static_cast<void(***)(void*)>(production))[0](production);
    }
    if (obj->Contained) {
        if (obj->Owner->Production) Trim_Contained_Units_To_Level_AAK(obj->Owner->Production,obj->Level,obj->Owner,-1);
    } else Update_Production_Owner_VX(production,obj->Owner,obj->Level,type);
    // Signature from call site 0x1406cba2d: rcx only, release slot 1.
    if (production) (*static_cast<void(***)(void*)>(production))[1](production);
}
REIMPL_REPLACE(0x1406cb930,leaf::BaseCombatantClass_Update_Level_AAU);
std::uintptr_t TerrainCollisionClass_Start_AAU(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* obj=static_cast<TerrainCollision_AAU*>(self);
    if (obj->State) {
        // Signature from call site 0x140688002: all entry integer positions
        // survive; rule 5 preserves the call's rax through this return.
        return reinterpret_cast<std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(obj->Vtable[3])(self,pass_rdx,pass_r8,pass_r9);
    }
    if (obj->Last==obj->First || !*obj->First) { obj->State=3; return 0; }
    auto* owner=*obj->First;
    // Signature from call site 0x140688043: rcx owner, edx=1.
    void* movement=reinterpret_cast<void*(*)(void*,std::uint32_t)>(owner->Vtable[2])(owner,1);
    if (!movement) { obj->State=2; return 0; }
    auto stop=[&] {
        // Signature from call sites 0x140688071/0x1406880c8: rcx, edx path.
        (*static_cast<void(***)(void*,std::int32_t)>(movement))[40](movement,obj->PathId);
    };
    if (!Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),owner,owner->Position,0)) {
        stop(); obj->State=2; return 0;
    }
    if (!Commit_Target_Path_AAI(self,owner,nullptr,0,3,0)) {
        obj->Retry=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()+0x2d;
        stop(); obj->State=4; return 0;
    }
    if (!owner->Paths) return 0;
    void* path=reimpl::original<void*(*)(void*,std::int32_t)>(0x140556780)(owner->Paths,obj->PathId);
    if (!path) return 0;
    // Adjacent float dwords {1,0} are the double 0x000000003f800000.
    union { std::uint64_t Bits; double Value; } weight{0x3f800000};
    Store_Double_At_Checked(path,0,&weight.Value);
    obj->State=1;
    return 0;
}
REIMPL_REPLACE(0x140687ff0,leaf::TerrainCollisionClass_Start_AAU);
}

namespace {
// ModeClass resources released by 0x140365300 (original name from vtable).
struct ModeResources_AAU {
    void** Vtable; std::uint8_t Pad08[0x10]; void* ObjectsA; void* ObjectsB;
    void* Victory; void* Network; void* Bombing; void* Combat; void* Misc;
    std::uint8_t Pad50[0x40]; void* Camera; std::uint8_t Pad98[2]; std::uint8_t Reset;
    std::uint8_t Pad9b[0x155]; void* Render;
    std::uint8_t Pad1f8[0x28]; void* UI;
    std::uint8_t Pad228[0x50]; std::uint8_t Flag278;
    std::uint8_t Pad279[0x1f]; void* Scores; void* Fog;
    std::uint8_t Pad2a8[0x28]; std::uint8_t Flag2d0;
    std::uint8_t Pad2d1[3]; std::uint32_t Value2d4;
};
#define FIELD_AAU(T,F,O) static_assert(offsetof(T,F)==O)
FIELD_AAU(ModeResources_AAU,ObjectsA,0x18); FIELD_AAU(ModeResources_AAU,ObjectsB,0x20);
FIELD_AAU(ModeResources_AAU,Victory,0x28); FIELD_AAU(ModeResources_AAU,Network,0x30);
FIELD_AAU(ModeResources_AAU,Bombing,0x38); FIELD_AAU(ModeResources_AAU,Combat,0x40);
FIELD_AAU(ModeResources_AAU,Misc,0x48); FIELD_AAU(ModeResources_AAU,Camera,0x90);
FIELD_AAU(ModeResources_AAU,Reset,0x9a); FIELD_AAU(ModeResources_AAU,Render,0x1f0);
FIELD_AAU(ModeResources_AAU,UI,0x220); FIELD_AAU(ModeResources_AAU,Flag278,0x278);
FIELD_AAU(ModeResources_AAU,Scores,0x298); FIELD_AAU(ModeResources_AAU,Fog,0x2a0);
FIELD_AAU(ModeResources_AAU,Flag2d0,0x2d0); FIELD_AAU(ModeResources_AAU,Value2d4,0x2d4);
struct SecondaryVtable_AAU { std::uint8_t Pad00[8]; void** Secondary; };
FIELD_AAU(SecondaryVtable_AAU,Secondary,8);
struct RenderSubobject_AAU { std::uint8_t Pad00[0x10]; void** Vtable; };
FIELD_AAU(RenderSubobject_AAU,Vtable,0x10);
struct AbilityOwner_AAU {
    std::uint8_t Pad00[0xf0]; void* Movement;
    std::uint8_t PadF8[0x120]; void* Infection;
    std::uint8_t Pad220[0x78]; void* Type;
    std::uint8_t Pad2a0[0x18]; void* Registry;
    std::uint8_t Pad2c0[0x73]; std::uint8_t MovementIndex;
    std::uint8_t Pad334[2]; std::uint8_t FleetIndex;
    std::uint8_t Pad337[4]; std::uint8_t SpecialIndex;
    std::uint8_t Pad33c[0x6b]; std::uint8_t Disabled;
};
FIELD_AAU(AbilityOwner_AAU,Movement,0xf0); FIELD_AAU(AbilityOwner_AAU,Infection,0x218);
FIELD_AAU(AbilityOwner_AAU,Type,0x298); FIELD_AAU(AbilityOwner_AAU,Registry,0x2b8);
FIELD_AAU(AbilityOwner_AAU,MovementIndex,0x333); FIELD_AAU(AbilityOwner_AAU,FleetIndex,0x336);
FIELD_AAU(AbilityOwner_AAU,SpecialIndex,0x33b); FIELD_AAU(AbilityOwner_AAU,Disabled,0x3a7);
struct HyperspaceType_AAU { std::uint8_t Pad00[0xdfc]; float Height; };
FIELD_AAU(HyperspaceType_AAU,Height,0xdfc);
struct LocalOwner_AAU { std::uint8_t Pad00[0x58]; std::uint32_t Owner; std::uint8_t Pad5c[0x364]; std::uint8_t Human; };
FIELD_AAU(LocalOwner_AAU,Owner,0x58); FIELD_AAU(LocalOwner_AAU,Human,0x3c0);
struct ModeRegistry_AAU { std::uint8_t Pad00[0x18]; void* Registry; };
FIELD_AAU(ModeRegistry_AAU,Registry,0x18);
struct Infection_AAU { std::uint8_t Pad00[8]; std::int32_t Remaining; std::uint8_t Pad0c[0x10]; float Damage; std::uint8_t Pad20[0x14]; std::uint32_t Source; };
FIELD_AAU(Infection_AAU,Remaining,8); FIELD_AAU(Infection_AAU,Damage,0x1c); FIELD_AAU(Infection_AAU,Source,0x34);
struct InfectionType_AAU { std::uint8_t Pad00[0x1510]; void* Sfx; };
FIELD_AAU(InfectionType_AAU,Sfx,0x1510);
struct AbilityState_AAU { std::uint8_t Pad00[0x19c]; std::uint32_t State; std::uint32_t Frames; };
FIELD_AAU(AbilityState_AAU,State,0x19c); FIELD_AAU(AbilityState_AAU,Frames,0x1a0);
struct AbilityName_AAU { void** Vtable; std::uint8_t Pad08[0x10]; std::string Name; };
FIELD_AAU(AbilityName_AAU,Name,0x18);
struct TargetNode_AAU { std::uint8_t Pad00[0x10]; std::uint32_t Id; };
FIELD_AAU(TargetNode_AAU,Id,0x10);
struct TargetList_AAU { TargetNode_AAU** First; std::uint64_t Count; };
FIELD_AAU(TargetList_AAU,First,0); FIELD_AAU(TargetList_AAU,Count,8);
void* Registry_AAU() { return (*engine::modes::Manager_Field<ModeRegistry_AAU*,0x38>())->Registry; }
// Helpers below encode each call site's signature, without declaring virtual classes.
void* Behavior_Slot_AAU(void* object,std::uint32_t kind) {
    return (*static_cast<void*(***)(void*,std::uint32_t)>(object))[2](object,kind);
}
void Delete_Virtual_AAU(void* object) {
    (*static_cast<void*(***)(void*,std::uint32_t)>(object))[0](object,1);
}
}
namespace leaf {
void ModeClass_Clear_Resources_AAU(void* self) {
    auto* obj=static_cast<ModeResources_AAU*>(self);
    void* registry=engine::ai::Get_The_AI();
    leaf_ei::Notify_Mode_Stop(registry,self);
    // Signature from call site 0x14036532a: rcx=self, edx=0, slot 85.
    reinterpret_cast<void(*)(void*,std::uint32_t)>(obj->Vtable[85])(self,0);
    *engine::camera::Motion_Field<std::uint64_t,0x160>()=0;
    if (obj->ObjectsA) { Clear_Object_Registry_AAI(obj->ObjectsA); if (obj->ObjectsA) Delete_Virtual_AAU(obj->ObjectsA); obj->ObjectsA=nullptr; }
    if (obj->ObjectsB) { Clear_Object_Registry_AAI(obj->ObjectsB); if (obj->ObjectsB) Delete_Virtual_AAU(obj->ObjectsB); obj->ObjectsB=nullptr; }
    if (obj->Victory) { auto* p=obj->Victory; Destroy_Victory_Monitor_PG(p); game_stl::Game_Delete(p,0x80); obj->Victory=nullptr; }
    if (obj->Network) {
        // Signature from call site 0x1403653af: only rcx, slot 4.
        (*static_cast<void(***)(void*)>(obj->Network))[4](obj->Network);
        if (obj->Network) {
            auto* sub=static_cast<SecondaryVtable_AAU*>(obj->Network);
            // Signature from call site 0x1403653c8: rcx=&secondary, edx=1.
            reinterpret_cast<void*(*)(void*,std::uint32_t)>(sub->Secondary[2])(&sub->Secondary,1);
        }
        obj->Network=nullptr;
    }
    if (obj->Bombing) {
        Release_Owned_Buffer(obj->Bombing);
        if (obj->Bombing) { reimpl::original<void(*)(void*)>(0x140492540)(obj->Bombing); game_stl::Game_Delete(obj->Bombing,0x30); }
        obj->Bombing=nullptr;
    }
    if (obj->Combat) {
        Reset_Owned_Buffer_OS(obj->Combat);
        if (obj->Combat) { Destroy_Buffer_Vectors_QQ(obj->Combat); game_stl::Game_Delete(obj->Combat,0x58); }
        obj->Combat=nullptr;
    }
    if (obj->Scores) { engine::modes::Delete_Score_List(obj->Scores); obj->Scores=nullptr; }
    if (obj->Fog) {
        engine::modes::fog::Delete(obj->Fog,1);
        obj->Fog=nullptr;
    }
    if (obj->Render) {
        auto* sub=static_cast<RenderSubobject_AAU*>(obj->Render);
        // Signature from call site 0x1403654a4: rcx=&subobject, release slot 1.
        reinterpret_cast<void(*)(void*)>(sub->Vtable[1])(&sub->Vtable);
        obj->Render=nullptr;
    }
    // Signature from call site 0x1403654bd: rcx only, release slot 1.
    if (obj->Camera) { (*static_cast<void(***)(void*)>(obj->Camera))[1](obj->Camera); obj->Camera=nullptr; }
    if (obj->Misc) { Delete_Virtual_AAU(obj->Misc); obj->Misc=nullptr; }
    // Signature from call site 0x1403654e6: rcx=self, edx=0, slot 74.
    reinterpret_cast<void(*)(void*,std::uint32_t)>(obj->Vtable[74])(self,0);
    void* ui=obj->UI;
    obj->Reset=1; obj->Flag278=0; obj->Flag2d0=0; obj->Value2d4=0;
    if (ui) { Delete_Virtual_AAU(ui); obj->UI=nullptr; }
}
REIMPL_REPLACE(0x140365300,leaf::ModeClass_Clear_Resources_AAU);
std::uintptr_t Start_Hyperspace_AAU(void* self,std::uint32_t destination,std::uint8_t skipSpecial) {
    auto* fields=static_cast<AbilityOwner_AAU*>(self);
    if (fields->SpecialIndex!=0xff && !skipSpecial) {
        // Signature from call sites 0x14039f5a5/0x14039f5b0: rcx, edx=9;
        // then rcx=behavior, dl=1 (r8 is vtable scratch).
        void* special=Behavior_Slot_AAU(self,9);
        (*static_cast<void(***)(void*,std::uint8_t)>(special))[27](special,1);
    }
    if (fields->MovementIndex==0xff) return 0;
    // Signature from call site 0x14039f5ec: rcx=self, edx=1.
    void* movement=Behavior_Slot_AAU(self,1);
    if (!movement) return 0;
    auto* target=static_cast<Object_AAU*>(collision::Find_Object_By_Id(fields->Registry,destination));
    if (!target) return 0;
    auto* owner=static_cast<LocalOwner_AAU*>(self);
    if (fields->FleetIndex!=0xff) {
        // Signature from call site 0x14039f630: rcx=self, edx=4.
        void* fleet=Behavior_Slot_AAU(self,4);
        if (static_cast<std::uint8_t>(Start_Fleet_Journey_AAL(fleet,self,target))!=1) {
            Dispatch_Optional_Signal_UB(statics::Signal_Generator(),&static_cast<ModeResources_AAU*>(self)->Bombing,11,0);
            return 0;
        }
        void* player=Current_Pointer(::players::Primary_Field<void>());
        if (player) {
            void* own=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),owner->Owner);
            // Signature from call site 0x14039f682: rcx=fleet, rdx=player.
            if (own==player || (*static_cast<std::uint8_t(***)(void*,void*)>(fleet))[20](fleet,player)==1 || static_cast<LocalOwner_AAU*>(player)->Human==1) {
                game_stl::String name;
                name.Pointer=static_cast<char*>(game_stl::Game_New(0x20)); name.Size=0x19; name.Capacity=0x1f;
                std::memcpy(name.Pointer,"Galactic_Fleet_Hyperspace",0x19); name.Pointer[0x19]=0;
                Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&name,0.0f,0,0);
                game_stl::Tidy(&name);
            }
        }
    }
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(),&static_cast<ModeResources_AAU*>(self)->Bombing,9,0);
    float position[3]={target->Position[0],target->Position[1],target->Position[2]};
    const float height=static_cast<HyperspaceType_AAU*>(fields->Type)->Height;
    if (height!=0.0f) position[2]+=height;
    // Signature from call site 0x14039f7a6: rule 14; xmm1/2 are stored
    // into position, rcx=movement, rdx=&position, r8=self. Rax is forwarded.
    return (*static_cast<std::uintptr_t(***)(void*,const float*,void*)>(movement))[26](movement,position,self);
}
REIMPL_REPLACE(0x14039f580,leaf::Start_Hyperspace_AAU);
std::uint32_t Update_Infection_AAU(void* self,void* object,std::uint32_t frame) {
    if (!object) return 0x80650002;
    auto* fields=static_cast<AbilityOwner_AAU*>(object);
    auto* infection=static_cast<Infection_AAU*>(fields->Infection);
    if (!infection) return 0x80650002;
    if (fields->Disabled) return 0x650000;
    if (frame%60==0 && foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,4)==0) {
        void* sfx=static_cast<InfectionType_AAU*>(fields->Type)->Sfx;
        if (sfx) Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),sfx,object,0.0f,0);
        else {
            game_stl::String name;
            name.Pointer=static_cast<char*>(game_stl::Game_New(0x20)); name.Size=0x16; name.Capacity=0x1f;
            std::memcpy(name.Pointer,"Unit_Infantry_Coughing",0x16); name.Pointer[0x16]=0;
            Start_Named_Object_Sfx_XS(audio::Primary_Sound_Manager_Field<void,0x0>(),&name,object,0.0f,0);
            game_stl::Tidy(&name);
        }
    }
    --infection->Remaining;
    if (infection->Remaining<1) {
        // Signature from call site 0x140636fd2: rcx=self only, slot 24.
        (*static_cast<void(***)(void*)>(self))[24](self);
        infection->Remaining=0;
        void* source=collision::Find_Object_By_Id(Registry_AAU(),infection->Source);
        if (source) Destroy_Object_ZI(source,1);
    } else {
        Take_Damage_ZT(object,0x14,infection->Damage/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()),nullptr,nullptr,nullptr,nullptr,0,0,~0u,0,nullptr,0,nullptr);
        Spread_Infection_AAI(self,object);
    }
    return 0x650000;
}
REIMPL_REPLACE(0x140636e80,leaf::Update_Infection_AAU);
void Update_Projectile_Ability_AAU(void* self,void* object) {
    if (!object) return;
    auto* owner=static_cast<Object_AAU*>(object);
    auto* state=static_cast<AbilityState_AAU*>(owner->AbilityData);
    if (!state) return;
    auto* entry=static_cast<TargetList_AAU*>(Find_Crc_Keyed_Entry(state,static_cast<AbilityName_AAU*>(self)->Name));
    void* target=entry->Count?collision::Find_Object_By_Id(Registry_AAU(),(*entry->First)->Id):nullptr;
    auto fallback=[&] {
        // Signature from call sites 0x14070723a/0x140707369: rcx=self,
        // rdx=object, r8=target, slot 31; no result is consumed.
        (*static_cast<void(***)(void*,void*,void*)>(self))[31](self,object,target);
    };
    if (!Is_Unit_Ability_Enabled_VU(object,0x2d,1) && state->State==0) {
        // Signature from call site 0x140707223: rcx/self, rdx/object, r8/target.
        if (!(*static_cast<bool(***)(void*,void*,void*)>(self))[5](self,object,target)) fallback();
        return;
    }
    if (!target) return;
    void* targetMovement=static_cast<AbilityOwner_AAU*>(target)->Movement;
    void* movement=static_cast<AbilityOwner_AAU*>(object)->Movement;
    if ((movement && ::leaf::Ratio_104_Below_Limit_Entry(movement)) ||
        (targetMovement && ::leaf::Ratio_104_Below_Limit_Entry(targetMovement))) { fallback(); return; }
    auto current=state->State;
    for (;;) {
        if (current==0) {
            if (!Is_Unit_Ability_Enabled_VU(object,0x2d,1)) return;
            state->State=4; state->Frames=0; current=4;
        } else if (current==4) {
            auto* ability=static_cast<Expiration_AAU*>(Scan_Records_From_Index_Entry(object,0x2d));
            if (!ability) { fallback(); return; }
            if (Is_Unit_Ability_Enabled_VU(object,0x2d,1)) {
                ++state->Frames;
                const auto limit=static_cast<std::uint32_t>(static_cast<std::int64_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*ability->Seconds));
                if (Can_Target_With_Projectile_AAK(self,object,target) && state->Frames<=limit) return;
            }
            state->State=6; current=6;
        } else {
            if (current!=6) return;
            state->State=0; state->Frames=0; fallback(); return;
        }
    }
}
REIMPL_REPLACE(0x140707190,leaf::Update_Projectile_Ability_AAU);
}

namespace {
struct SpawnType_AAU {
    std::uint8_t Pad00[0xcd]; std::uint8_t Team;
    std::uint8_t PadCe[0x2a]; game_stl::String Name;
    std::uint8_t Pad118[0xad8]; float Interval;
    std::uint8_t PadBf4[0x24]; std::int32_t Maximum; float Fraction;
};
FIELD_AAU(SpawnType_AAU,Team,0xcd); FIELD_AAU(SpawnType_AAU,Name,0xf8);
FIELD_AAU(SpawnType_AAU,Interval,0xbf0); FIELD_AAU(SpawnType_AAU,Maximum,0xc18); FIELD_AAU(SpawnType_AAU,Fraction,0xc1c);
struct SpawnState_AAU { std::uint8_t Pad00[8]; DynamicVectorClass<void*> Units; std::uint32_t NextFrame; std::uint8_t Pad24[0x14]; std::int32_t Enabled; };
FIELD_AAU(SpawnState_AAU,Units,8); FIELD_AAU(SpawnState_AAU,NextFrame,0x20); FIELD_AAU(SpawnState_AAU,Enabled,0x38);
struct SpawnObject_AAU { std::uint8_t Pad00[0x120]; SpawnState_AAU* State; std::uint8_t Pad128[0x170]; SpawnType_AAU* Type; std::uint8_t Pad2a0[0xb2]; std::uint8_t Movement; };
FIELD_AAU(SpawnObject_AAU,State,0x120); FIELD_AAU(SpawnObject_AAU,Type,0x298); FIELD_AAU(SpawnObject_AAU,Movement,0x352);
struct SignalObject_AAU { std::uint8_t Pad00[0x18]; std::uint8_t Receiver[0x20]; std::uint8_t Source[8]; };
FIELD_AAU(SignalObject_AAU,Receiver,0x18); FIELD_AAU(SignalObject_AAU,Source,0x38);
struct Goal_AAU { std::uint8_t Pad00[0x60]; void* Object; void* Context; std::uint32_t Frame; };
FIELD_AAU(Goal_AAU,Object,0x60); FIELD_AAU(Goal_AAU,Context,0x68); FIELD_AAU(Goal_AAU,Frame,0x70);
struct GoalType_AAU { std::uint8_t Pad00[0xa8]; std::uint8_t Persistent; };
FIELD_AAU(GoalType_AAU,Persistent,0xa8);
struct GoalPolicy_AAU { std::uint8_t Pad00[0x34]; std::int32_t Mode; std::uint8_t Pad38[0x18]; void* Production; };
FIELD_AAU(GoalPolicy_AAU,Mode,0x34); FIELD_AAU(GoalPolicy_AAU,Production,0x50);
struct GoalOwner_AAU { std::uint8_t Pad00[0x28]; GoalPolicy_AAU* Policy; };
FIELD_AAU(GoalOwner_AAU,Policy,0x28);
struct GoalNode_AAU { GoalNode_AAU* Next; GoalNode_AAU* Previous; std::int32_t Key; std::uint8_t Pad14[4]; game_stl::Vector<void*>* Value; };
FIELD_AAU(GoalNode_AAU,Next,0); FIELD_AAU(GoalNode_AAU,Previous,8); FIELD_AAU(GoalNode_AAU,Key,0x10); FIELD_AAU(GoalNode_AAU,Value,0x18);
struct GoalBucket_AAU { GoalNode_AAU* First; GoalNode_AAU* Last; };
struct GoalTable_AAU { std::uint8_t Pad00[0x48]; GoalNode_AAU* Head; std::uint8_t Pad50[8]; GoalBucket_AAU* Buckets; std::uint8_t Pad60[0x10]; std::uint64_t Mask; std::uint8_t Pad78[8]; GoalOwner_AAU* Owner; };
FIELD_AAU(GoalTable_AAU,Head,0x48); FIELD_AAU(GoalTable_AAU,Buckets,0x58); FIELD_AAU(GoalTable_AAU,Mask,0x70); FIELD_AAU(GoalTable_AAU,Owner,0x80);
}
namespace leaf {
void Benchmark_Render_Effects_AAU(double* results) {
 auto* provider=static_cast<engine::graphics::Renderable_Mesh*>(Create_Fill_Rate_Test_ZA(10000,25));
 engine::graphics::Benchmark_Render_Effects_With_Services(results,provider,{alSimpleScene_Render_ACP,Measure_Render_Effect_AAL,Measure_Render_Effect_Precise_AAL});
}
REIMPL_REPLACE(0x140182680,leaf::Benchmark_Render_Effects_AAU);
std::uint32_t SquadronSpawner_Update_AAU(void* self,void* object,std::uint32_t frame) {
    static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(object), static_cast<std::int32_t>(frame));
    auto* obj=static_cast<SpawnObject_AAU*>(object);
    auto* state=obj->State;
    if (state->Enabled==-1) {
        const auto* source=&obj->Type->Name;
        game_stl::String name;
        name.Size=source->Size;
        if (source->Size<16) { std::memcpy(name.Buffer,source->c_str(),16); name.Capacity=15; }
        else {
            name.Capacity=(source->Size|15)<0x7fffffffffffffffULL?(source->Size|15):0x7fffffffffffffffULL;
            name.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(name.Capacity+1));
            std::memcpy(name.Pointer,source->c_str(),source->Size+1);
        }
        const float fraction=obj->Type->Fraction;
        auto crc=crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(name.Size),0);
        Set_Type_Enabled_Fraction_TL(static_cast<std::int32_t>(crc),fraction);
        game_stl::Tidy(&name);
    }
    if (state->Enabled!=1 || frame<state->NextFrame) return 0x650000;
    if (obj->Type->Team) {
        if (state->Units.ActiveCount) return 0x650000;
        Spawn_Squadron_Team_AAL(self,object);
    } else {
        const auto maximum=obj->Type->Maximum;
        if (state->Units.ActiveCount>=maximum) return 0x650000;
        auto* units=&obj->State->Units;
        const auto count=static_cast<std::uint32_t>(maximum-units->ActiveCount);
        float origin[3]={0,0,0};
        for (std::uint32_t i=0;i<count;++i) {
            void* unit=Spawn_Near_Object_ZW(self,object,0,origin);
            if (!unit) continue;
            auto capacity=units->VectorMax;
            if (units->ActiveCount>=capacity) Resize_Pointer_Vector_BV(units,capacity+(capacity/10<10?10:capacity/10),0,1);
            units->Vector[units->ActiveCount]=unit; ++units->ActiveCount;
            if (static_cast<SpawnObject_AAU*>(unit)->Movement!=0xff) {
                const auto* placed=static_cast<Object_AAU*>(unit);
                float position[3]={placed->Position[0],placed->Position[1],placed->Position[2]};
                Move_Squad_To_Point_AAC(unit,position);
            }
            void* receiver=self?static_cast<SignalObject_AAU*>(self)->Receiver:nullptr;
            void* manager=statics::Signal_Generator();
            Attach_Signal_If_Present_QP(manager,static_cast<SignalObject_AAU*>(unit)->Source,receiver,0x28);
        }
    }
    state->NextFrame=frame+static_cast<std::uint32_t>(static_cast<std::int64_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*obj->Type->Interval));
    return 0x650000;
}
REIMPL_REPLACE(0x140531760,leaf::SquadronSpawner_Update_AAU);
void Prune_Instantiated_Goals_AAU(void* self,std::int32_t key,void* budget) {
    auto* table=static_cast<GoalTable_AAU*>(self);
    const auto seed=(static_cast<std::uint32_t>(key)^0xdeadbeef)&0x7fffffff;
    const auto mixed=static_cast<std::int32_t>((seed%0x1f31d)*0x41a7-(seed/0x1f31d)*0xb14);
    const auto hash=mixed<0?static_cast<std::uint32_t>(mixed)+0x7fffffff:static_cast<std::uint32_t>(mixed);
    const auto bucket=table->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(hash)))&table->Mask];
    auto* node=bucket.Last;
    if (node==table->Head) return;
    while (key<node->Key) { if (node==bucket.First) return; node=node->Previous; }
    if (node->Key<key) return;
    if (!node) node=table->Head;
    if (node==table->Head || !node->Value) return;
    auto* list=node->Value;
    for (auto** position=list->First;position!=list->Last;) {
        void* goal=*position;
        bool remove=::tiny::Dword_Field_Equals<0x74, 3>(goal) || !::engine::lua::Wrapped_Object_Value<void*>(goal);
        if (!remove) remove=!Meets_Primary_Threshold_QR(budget,goal);
        if (!remove && reimpl::original<float(*)(void*)>(0x1406927f0)(goal)<=0.0f)
            remove=reimpl::original<bool(*)(void*)>(0x140692740)(goal);
        auto* fields=static_cast<Goal_AAU*>(goal);
        if (!remove && fields->Context) {
            struct GoalObjectType_AAU { std::uint8_t Pad00[0x60]; GoalType_AAU* Type; };
            static_assert(offsetof(GoalObjectType_AAU,Type)==0x60);
            auto* type=static_cast<GoalObjectType_AAU*>(::engine::lua::Wrapped_Object_Value<void*>(goal))->Type;
            if (!type->Persistent && !Evaluate_Goal_Context_AAH(fields->Context,0,0,0)) remove=true;
            if (!remove) {
                auto* policy=table->Owner->Policy;
                if (!policy->Mode) {
                    float time=Maximum_Production_Time_TF(policy->Production,goal);
                    if (time>0.0f) time+=static_cast<float>(static_cast<std::int32_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()-fields->Frame))/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
                    if (time>reimpl::original<float(*)(void*,float)>(0x140692860)(goal,5.0f))
                        remove=reimpl::original<bool(*)(void*)>(0x140692740)(goal);
                }
                if (!remove) Initialize_Object_Callbacks_XW(fields->Context);
            }
        }
        if (remove) {
            Remove_Instantiated_Goal_OK(self,position); Remove_Queued_Production_WK(budget,*position);
            void** next;
            auto* result=static_cast<void***>(Erase_Reference_Vector_OU(list,&next,position));
            position=*result;
        } else {
            void* mode=*engine::modes::Manager_Field<void*,0x38>();
            // Signature from call site 0x140722cd0: only rcx=mode, slot 30.
            if (!(*static_cast<bool(***)(void*)>(mode))[30](mode)) Allocate_Goal_Budget_TW(budget,*position);
            ++position;
        }
    }
}
REIMPL_REPLACE(0x140722a30,leaf::Prune_Instantiated_Goals_AAU);
}

namespace {
struct RouteRecord_AAU { std::uint32_t RouteId; std::uint8_t Pad04[4]; game_stl::String* Route; std::uint32_t PlanetId; std::uint8_t Pad14[4]; Object_AAU* Planet; };
FIELD_AAU(RouteRecord_AAU,RouteId,0); FIELD_AAU(RouteRecord_AAU,Route,8); FIELD_AAU(RouteRecord_AAU,PlanetId,0x10); FIELD_AAU(RouteRecord_AAU,Planet,0x18);
static_assert(sizeof(RouteRecord_AAU)==0x20);
struct DirtyRecord_AAU { void* Object; std::uint8_t Pad08[0xc]; std::uint8_t Dirty; std::uint8_t Pad15[3]; };
FIELD_AAU(DirtyRecord_AAU,Object,0); FIELD_AAU(DirtyRecord_AAU,Dirty,0x14); static_assert(sizeof(DirtyRecord_AAU)==0x18);
struct PlanetData_AAU {
    std::uint8_t Pad00[0x58]; RouteRecord_AAU* Routes; std::int32_t RouteCount;
    std::uint8_t Pad64[8]; std::int32_t FriendlyPlayer;
    std::uint8_t Pad70[0x2c]; std::int32_t EnemyPlayer;
    std::uint8_t PadA0[0x100]; void* Appearance;
    std::uint8_t Pad1a8[0x20]; std::uint8_t Applied;
    std::uint8_t Pad1c9[0x157]; DirtyRecord_AAU* DirtyFirst; DirtyRecord_AAU* DirtyLast;
};
FIELD_AAU(PlanetData_AAU,Routes,0x58); FIELD_AAU(PlanetData_AAU,RouteCount,0x60);
FIELD_AAU(PlanetData_AAU,FriendlyPlayer,0x6c); FIELD_AAU(PlanetData_AAU,EnemyPlayer,0x9c);
FIELD_AAU(PlanetData_AAU,Appearance,0x1a0); FIELD_AAU(PlanetData_AAU,Applied,0x1c8);
FIELD_AAU(PlanetData_AAU,DirtyFirst,0x320); FIELD_AAU(PlanetData_AAU,DirtyLast,0x328);
struct Appearance_AAU { std::uint8_t Pad00[0xb8]; std::uint32_t Color[4]; std::uint8_t PadC8[0x50]; game_stl::String Name; };
FIELD_AAU(Appearance_AAU,Color,0xb8); FIELD_AAU(Appearance_AAU,Name,0x118);
struct PlayerAppearance_AAU { std::uint8_t Pad00[0x68]; Appearance_AAU* Appearance; };
FIELD_AAU(PlayerAppearance_AAU,Appearance,0x68);
struct ReinforceEvent_AAU { std::uint8_t Pad00[0x24]; std::int32_t Player; std::uint8_t Pad28[0x20]; std::uint32_t ObjectId; float Position[3]; };
FIELD_AAU(ReinforceEvent_AAU,Player,0x24); FIELD_AAU(ReinforceEvent_AAU,ObjectId,0x48); FIELD_AAU(ReinforceEvent_AAU,Position,0x4c);
struct ReinforceType_AAU { std::uint8_t Pad00[0x2d]; std::uint8_t Special; };
FIELD_AAU(ReinforceType_AAU,Special,0x2d);
struct ReinforceObject_AAU { std::uint8_t Pad00[0x298]; ReinforceType_AAU* Type; std::uint8_t Pad2a0[0x97]; std::uint8_t Group; };
FIELD_AAU(ReinforceObject_AAU,Type,0x298); FIELD_AAU(ReinforceObject_AAU,Group,0x337);
struct EventMode_AAU { void** Vtable; std::uint8_t Pad08[0x10]; void* Registry; std::uint8_t Pad20[8]; void* Lock; std::uint8_t Pad30[0x70]; std::uint8_t Reinforcements[0x10]; };
FIELD_AAU(EventMode_AAU,Registry,0x18); FIELD_AAU(EventMode_AAU,Lock,0x28); FIELD_AAU(EventMode_AAU,Reinforcements,0xa0);
struct EventLock_AAU { std::uint8_t Pad00[0x20]; std::uint8_t Locked; };
FIELD_AAU(EventLock_AAU,Locked,0x20);
struct PlayerSound_AAU { std::uint8_t Pad00[0x68]; void* Type; };
FIELD_AAU(PlayerSound_AAU,Type,0x68);
struct ReinforceSound_AAU { std::uint8_t Pad00[0x6a0]; void* Sound; };
FIELD_AAU(ReinforceSound_AAU,Sound,0x6a0);
struct LinkedPlanet_AAU { std::uint8_t Pad00[0x80]; ReinforceObject_AAU* Planet; };
FIELD_AAU(LinkedPlanet_AAU,Planet,0x80);
struct HierarchyObject_AAU { std::uint8_t Pad00[0x2e0]; void* Parent; std::uint8_t Pad2e8[0x4d]; std::uint8_t PlanetBehavior; };
FIELD_AAU(HierarchyObject_AAU,Parent,0x2e0); FIELD_AAU(HierarchyObject_AAU,PlanetBehavior,0x335);
struct ObjectListNode_AAU { ObjectListNode_AAU* Previous; ObjectListNode_AAU* Next; std::uint8_t Pad10[8]; SignalObject_AAU* Receiver; };
FIELD_AAU(ObjectListNode_AAU,Previous,0); FIELD_AAU(ObjectListNode_AAU,Next,8); FIELD_AAU(ObjectListNode_AAU,Receiver,0x18);
struct ObjectList_AAU { std::uint8_t Pad00[0x40]; ObjectListNode_AAU Head; };
FIELD_AAU(ObjectList_AAU,Head,0x40);

}
namespace leaf {
void PlanetaryBehavior_Fixup_AAU(void* self,void* object) {
    leaf::Empty_Routine_XA(); // recovered empty guard check
    auto* obj=static_cast<Object_AAU*>(object);
    auto* data=static_cast<PlanetData_AAU*>(obj->Production);
    const auto count=data->RouteCount;
    for (std::int32_t i=0;i<count;++i) {
        if (data->Routes[i].Planet) continue;
        auto* record=&data->Routes[i];
        record->Route=reimpl::original<game_stl::String*(*)(void*,std::uint32_t)>(0x140471440)(engine::resources::Trade_Routes(),record->RouteId);
        record=&data->Routes[i];
        record->Planet=static_cast<Object_AAU*>(collision::Find_Object_By_Id(static_cast<AbilityOwner_AAU*>(object)->Registry,record->PlanetId));
        record=&data->Routes[i];
        Debug_Printf("- Successfully fixed up trade routes for planet %s (route %s)\012",static_cast<SpawnType_AAU*>(static_cast<AbilityOwner_AAU*>(object)->Type)->Name.c_str(),record->Route->c_str());
        bool linked=false;
        auto* other=static_cast<PlanetData_AAU*>(record->Planet->Production);
        if (other) for (std::int32_t j=0;j<other->RouteCount;++j) if (other->Routes[j].Planet==object) linked=true;
        if (!linked) Create_Trade_Route_Link_SR(self,object,record->Planet,record->Route,1);
    }
    for (std::uint32_t i=0;i<static_cast<std::uint64_t>(data->DirtyLast-data->DirtyFirst);++i)
        if (data->DirtyFirst[i].Object) data->DirtyFirst[i].Dirty=1;
    Appearance_AAU* appearance=nullptr;
    auto* current=static_cast<PlanetData_AAU*>(obj->Production);
    bool fallback=false;
    if (!current) fallback=true;
    else if (Is_Visible_To_Player_RN(object,-1)==1) {
        const auto player=static_cast<PlanetData_AAU*>(obj->Production)->FriendlyPlayer;
        if (player==-1) fallback=true;
        else {
            appearance=static_cast<PlayerAppearance_AAU*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),player))->Appearance;
            if (!appearance) fallback=true;
        }
    } else {
        if (current->EnemyPlayer==-1) fallback=true;
        else appearance=static_cast<PlayerAppearance_AAU*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),current->EnemyPlayer))->Appearance;
    }
    if (fallback) appearance=static_cast<Appearance_AAU*>(First_Element_With_Flag_108((&engine::factions::Primary())));
    if (appearance) {
        data->Appearance=appearance;
        void* value=Select_Field_By_Current(appearance,0);
        Set_Planet_Label_Color_LX(object,reinterpret_cast<std::uintptr_t>(value),appearance->Color);
        leaf::Empty_Routine_XA();
        data->Applied=1;
    }
    reimpl::original<void(*)(void*,void*,std::uint8_t)>(0x1403ffc20)(self,object,1);
    obj->Flags|=1;
    Update_Planet_Corruption_Links_AAH(self,object,data);
}
REIMPL_REPLACE(0x1403f8100,leaf::PlanetaryBehavior_Fixup_AAU);
void ReinforcementEvent_Execute_AAU(void* self) {
    auto* event=static_cast<ReinforceEvent_AAU*>(self);
    auto* mode=*engine::modes::Manager_Field<EventMode_AAU*,0x38>();
    if (mode && mode->Lock && static_cast<EventLock_AAU*>(mode->Lock)->Locked) return;
    for (std::uint32_t i=0;i<3;++i)
        event->Position[i]=net::Quantize_Range(net::Event_Quantizers().data(),event->Position[i],i+1);
    if (!mode) return;
    // Signature from call sites 0x140403d55/0x140403f8c: rcx mode, slot 28.
    const auto kind=reinterpret_cast<std::int32_t(*)(void*)>(mode->Vtable[28])(mode);
    if (kind!=1 && reinterpret_cast<std::int32_t(*)(void*)>(mode->Vtable[28])(mode)!=2) return;
    const bool galactic=Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>());
    void* object=nullptr; void* type;
    if (!galactic) {
        auto* lookupMode=kind==1?*engine::modes::Manager_Field<EventMode_AAU*,0x38>():mode;
        object=reimpl::original<void*(*)(void*,void*,std::uint32_t)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),lookupMode,event->ObjectId);
        if (!object) return;
        type=GameObject_Get_Effective_Type_OV(object);
    } else type=Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),event->ObjectId);
    if (event->Player==Current_Pointer_Field_4C(::players::Primary_Field<void>()) && !Has_Population_Headroom_PE(Registry_AAU(),event->Player,type)) {
        auto* player=static_cast<PlayerSound_AAU*>(Current_Pointer(::players::Primary_Field<void>()));
        void* sound=static_cast<ReinforceSound_AAU*>(player->Type)->Sound;
        if (sound) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
    }
    auto allowed=[&] {
        // Signature from call sites 0x140403e31/0x14040407f: rcx mode,
        // edx player, r8 position, r9 type, stack bytes 0 and 1, slot 80.
        return reinterpret_cast<bool(*)(void*,std::int32_t,const float*,void*,std::uint8_t,std::uint8_t)>(mode->Vtable[80])(mode,event->Player,event->Position,type,0,1);
    };
    if (kind==1) {
        if (!allowed() || !Has_Population_Headroom_PE(Registry_AAU(),event->Player,type)) return;
        if (!Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) {
            auto* obj=static_cast<ReinforceObject_AAU*>(object);
            if (obj->Type->Special) return;
            if (obj->Group!=0xff) {
                auto* group=static_cast<DynamicVectorClass<ReinforceObject_AAU*>*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object))));
                if (group) for (std::int32_t i=0;i<group->ActiveCount;++i) if (group->Vector[i]->Type->Special) return;
            }
            auto* linked=static_cast<LinkedPlanet_AAU*>(Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0x0>(),*engine::modes::Manager_Field<void*,0x38>()));
            if (linked && linked->Planet && Flags_Mask_Test_Or_Call_810(linked->Planet->Type,type)==1) return;
            Place_Transport_Reinforcement_AAI(Registry_AAU(),event->ObjectId,event->Position,event->Player,1);
            void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),event->Player);
            Post_Reinforcing_Unit_UQ((*engine::modes::Manager_Field<EventMode_AAU*,0x38>())->Reinforcements,player,object);
        } else if (type) Place_Transport_Reinforcement_AAI(Registry_AAU(),event->ObjectId,event->Position,event->Player,1);
    } else {
        if (!Has_Population_Headroom_PE(Registry_AAU(),event->Player,type) || !allowed()) return;
        const bool galacticNow=Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>());
        Place_Reinforcement_Group_AAI(Registry_AAU(),event->ObjectId,event->Position,event->Player);
        if (!galacticNow) {
            void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),event->Player);
            Post_Reinforcing_Unit_UQ(mode->Reinforcements,player,object);
        }
    }
}
REIMPL_REPLACE(0x140403cb0,leaf::ReinforcementEvent_Execute_AAU);
void Refresh_Objects_In_Dependency_Order_AAU(void* self) {
    auto* list=static_cast<ObjectList_AAU*>(self);
    foundation::OwnedTrivialVector<void*> pending_owner;
    auto& pending=*pending_owner.Storage();
    pending.IsAllocated=-1; // Preserve the original process-heap and range-move branch.
    for (auto* node=list->Head.Next;node!=&list->Head;node=node->Next) {
        void* object=node->Receiver?static_cast<void*>(reinterpret_cast<std::uint8_t*>(node->Receiver)-offsetof(SignalObject_AAU,Receiver)):nullptr;
        if (!object) continue;
        auto* obj=static_cast<HierarchyObject_AAU*>(object);
        if (!obj->Parent) {
            GameObjectClass_Refresh_Model_YW(object);
            if (obj->PlanetBehavior!=0xff) {
                // Signature from call site 0x1402b5706: rcx object, edx=3.
                void* behavior=Behavior_Slot_AAU(object,3);
                if (behavior) Update_Planet_Corruption_Links_AAH(behavior,object,static_cast<Object_AAU*>(object)->Production);
            }
        } else {
            if (obj->Parent==object) GameObjectClass_Refresh_Model_YW(object);
            auto capacity=pending.VectorMax;
            if (pending.ActiveCount>=capacity) Resize_Pointer_Vector_BV(&pending,capacity+(capacity/10<10?10:capacity/10),0,1);
            pending.Vector[pending.ActiveCount++]=object;
        }
    }
    while (pending.ActiveCount>0) {
        auto** cursor=pending.Vector;
        for (std::int32_t i=0;i<pending.ActiveCount;) {
            void* object=*cursor;
            bool wait=false;
            if (object) {
                void* parent=static_cast<HierarchyObject_AAU*>(object)->Parent;
                for (std::int32_t j=0;j<pending.ActiveCount;++j) if (pending.Vector[j]==parent) { wait=true; break; }
                if (!wait) GameObjectClass_Refresh_Model_YW(object);
            }
            if (wait) { ++i; ++cursor; }
            else {
                reimpl::original<void(*)(void*,std::int32_t,std::int32_t,std::int32_t)>(0x14025c3c0)(&pending,i,i+1,pending.ActiveCount-i-1);
                --pending.ActiveCount;
                // The original deliberately keeps cursor here after erasing.
            }
        }
    }
    // pending_owner releases the borrowed-pointer array through the same heap flag.
}
REIMPL_REPLACE(0x1402b5660,leaf::Refresh_Objects_In_Dependency_Order_AAU);
}

namespace {
struct TransportRegistry_AAU { std::uint8_t Pad00[0x488]; std::uint32_t* CurrentIds; };
FIELD_AAU(TransportRegistry_AAU,CurrentIds,0x488);
struct TransportDefinition_AAU {
    std::uint8_t Pad00[0x28]; std::uint8_t Replenish;
    std::uint8_t Pad29[0x92f]; struct Member { void* Unknown; void* Type; }* Members;
    std::int32_t Count; std::uint8_t Pad964[0x197c]; void* Composite;
};
FIELD_AAU(TransportDefinition_AAU,Replenish,0x28); FIELD_AAU(TransportDefinition_AAU,Members,0x958);
FIELD_AAU(TransportDefinition_AAU,Count,0x960); FIELD_AAU(TransportDefinition_AAU,Composite,0x22e0);
struct TransportUnit_AAU { std::uint8_t Pad00[0x58]; std::int32_t Player; std::uint8_t Pad5c[0x1c]; float Position[3]; float Orientation[3]; };
FIELD_AAU(TransportUnit_AAU,Player,0x58); FIELD_AAU(TransportUnit_AAU,Position,0x78); FIELD_AAU(TransportUnit_AAU,Orientation,0x84);
}
namespace leaf {
// Match surviving companies before creating replacements. A donor may be
// destroyed by its last removal, so take members from the end and never
// query the donor again after a transfer empties it.
std::int32_t Fill_Transport_From_Donors_AAU(void* transport,void* owner,void* definition,
                                            void** donors,std::int32_t size) {
    if (!transport || !owner || !definition) return 0;
    auto* unit=static_cast<TransportUnit_AAU*>(owner);
    const auto maximum=static_cast<TransportDefinition_AAU*>(definition)->Count;
    auto count=::gameobject::Transport_Member_Count(transport,unit);
    if (count<=0 || count>=maximum || !donors) return count;
    for (std::int32_t j=0;j<size;++j) {
        auto* other=static_cast<TransportUnit_AAU*>(donors[j]);
        if (!other || other==unit || other->Player!=unit->Player) continue;
        void* otherTransport=Behavior_Slot_AAU(other,5);
        if (!otherTransport || ::gameobject::Transport_Definition(otherTransport,other)!=definition) continue;
        const auto otherCount=::gameobject::Transport_Member_Count(otherTransport,other);
        if (otherCount<=0 || otherCount>=maximum) continue;
        auto remaining=otherCount;
        for (auto index=otherCount-1;index>=0;--index) {
            void* member=Pointer_Element_At_C8_Entry(otherTransport,other,static_cast<unsigned>(index));
            // A missing slot is not a transfer and must not consume capacity.
            if (!Transfer_Transport_Member_AF(otherTransport,other,transport,unit,member)) continue;
            // The caller continues iterating this private snapshot after the transfer.
            if (!--remaining) donors[j]=nullptr;
            if (++count==maximum) return count;
        }
    }
    return count;
}
void Rebalance_Transport_Groups_AAU(void* self) {
    auto* registry=static_cast<TransportRegistry_AAU*>(self);
    if (!registry || !registry->CurrentIds) return;
    void* object=collision::Find_Object_By_Id(self,*registry->CurrentIds);
    if (!object) return;
    leaf::Release_Flagged_Registry_Items_AR(self);
    // Removal can destroy a carrier and mutate the planet's roster. Work
    // from a private list of borrowed pointers, including during exceptions.
    const auto* source=static_cast<const DynamicVectorClass<void*>*>(
        ::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(object));
    if (!source || !source->Vector || source->ActiveCount > source->VectorMax) return;
    foundation::OwnedTrivialVector<void*> snapshot,processed;
    for (int i=0;i<source->ActiveCount;++i) snapshot.Append((*source)[i]);
    auto& units=*snapshot.Storage();
    for (std::int32_t i=0;i<units.ActiveCount;++i) {
        auto* unit=static_cast<TransportUnit_AAU*>(units.Vector[i]);
        if (!unit) continue;
        // Signature from call sites 0x1402b3f78/0x1402b420e: rcx/unit, edx=5.
        void* transport=Behavior_Slot_AAU(unit,5);
        if (!transport) continue;
        auto* type=static_cast<TransportDefinition_AAU*>(::gameobject::Transport_Definition(transport,unit));
        if (!type || type->Count <= 0 || !type->Members) continue;
        if (type->Composite) {
            bool found=false;
            for (std::int32_t j=0;j<processed.ActiveCount;++j) if (processed.Vector[j]==type) { found=true; break; }
            if (found) continue;
            Rebalance_Transport_Members_AAK(self,&units,type);
            processed.Append(type);
            --i;
            continue;
        }
        if (!type->Replenish) continue;
        const auto maximum=type->Count;
        const auto count=Fill_Transport_From_Donors_AAU(transport,unit,type,units.Vector+i+1,units.ActiveCount-i-1);
        if (count<=0 || count>=maximum) continue;
        const float threshold=*engine::config::Game_Constants_Field<float,0x11718>();
        const bool refill=threshold<=static_cast<float>(count)/static_cast<float>(maximum);
        engine::development::Trace_Company_Refill(unit,count,maximum,threshold,refill);
        if (refill) {
            const auto remaining=maximum-count;
            for (std::int32_t j=0;j<remaining;++j) {
                void* member=Create_Object_ZI(self,type->Members[j].Type,unit->Player,unit->Position,unit->Orientation,1,0);
                Add_Transport_Member_AF(transport,unit,member);
            }
        } else Destroy_Child_Objects_CA(reinterpret_cast<std::uintptr_t>(transport),unit,nullptr);
    }
}
REIMPL_REPLACE(0x1402b3e90,leaf::Rebalance_Transport_Groups_AAU);
}

#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_kh/leaf_api_kh.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
namespace {
// Ability line holder, stores at 140715b53 and 1406fa47c.
struct AbilityLine_AAU {void* Line;void* Scene;void* Model;std::uint8_t Attached;};
FIELD_AAU(AbilityLine_AAU,Line,0);FIELD_AAU(AbilityLine_AAU,Scene,8);
FIELD_AAU(AbilityLine_AAU,Model,0x10);FIELD_AAU(AbilityLine_AAU,Attached,0x18);
struct LineObject_AAU {std::uint8_t Pad00[0x78];float Position[3];std::uint8_t Pad84[0x7c];void* Data;std::uint8_t Pad108[0x198];void* Model;};
FIELD_AAU(LineObject_AAU,Position,0x78);FIELD_AAU(LineObject_AAU,Data,0x100);FIELD_AAU(LineObject_AAU,Model,0x2a0);
struct LineData_AAU {std::uint8_t Pad00[0x248];AbilityLine_AAU* Weapon;void* Beam;std::uint8_t Pad258[0x98];AbilityLine_AAU* Ray;std::uint8_t Pad2f8[0x14];float End[3];};
FIELD_AAU(LineData_AAU,Weapon,0x248);FIELD_AAU(LineData_AAU,Beam,0x250);FIELD_AAU(LineData_AAU,Ray,0x2f0);FIELD_AAU(LineData_AAU,End,0x30c);
struct RayAbility_AAU {std::uint8_t Pad00[0x100];void* Type;game_stl::String* Bone;std::uint8_t Pad110[0x80];game_stl::String Texture;std::int32_t Segments;float Width;float Color[4];};
FIELD_AAU(RayAbility_AAU,Type,0x100);FIELD_AAU(RayAbility_AAU,Bone,0x108);FIELD_AAU(RayAbility_AAU,Texture,0x190);FIELD_AAU(RayAbility_AAU,Segments,0x1b0);FIELD_AAU(RayAbility_AAU,Width,0x1b4);FIELD_AAU(RayAbility_AAU,Color,0x1b8);
struct WeaponAbility_AAU {std::uint8_t Pad00[0x100];void* Type;std::uint8_t Names[0x7c];float Color[4];float Width;std::int32_t Segments;std::uint32_t Pad19c;game_stl::String Texture;};
FIELD_AAU(WeaponAbility_AAU,Type,0x100);FIELD_AAU(WeaponAbility_AAU,Names,0x108);FIELD_AAU(WeaponAbility_AAU,Color,0x184);FIELD_AAU(WeaponAbility_AAU,Width,0x194);FIELD_AAU(WeaponAbility_AAU,Segments,0x198);FIELD_AAU(WeaponAbility_AAU,Texture,0x1a0);
template<class T> T LineSlot_AAU(void* object,std::size_t index) {return (*static_cast<T**>(object))[index];}
void Assign_Line_Reference_AAU(void*& old,void* value) {
    if(old==value)return;
    // signature from call sites 140715b94/140715ba5 and 1406fa4b2/1406fa4c3:
    // rcx owned reference; slots 1 release and 0 addref; return unused.
    if(old)LineSlot_AAU<void(*)(void*)>(old,1)(old);
    old=value;if(value)LineSlot_AAU<void(*)(void*)>(value,0)(value);
}
AbilityLine_AAU* New_Ability_Line_AAU(std::uint32_t kind) {
    auto* holder=static_cast<AbilityLine_AAU*>(game_stl::Game_New(0x20));
    if(holder) {
        holder->Line=nullptr;holder->Model=nullptr;holder->Attached=0;holder->Scene=nullptr;
        void* allocation=game_stl::Game_New(0x990);
        Assign_Line_Reference_AAU(holder->Line,allocation?leaf::Construct_Line_Sub_NB(allocation,kind):nullptr);
    }
    return holder;
}
void Draw_Ability_Line_AAU(AbilityLine_AAU* holder,void* scene,const float* start,const float* end,const char* texture,const float* color,float width) {
    void* oldScene=holder->Scene;
    if(oldScene && oldScene!=scene && holder->Model) {
        // signature from call sites 140715d8e/1406fa611: rcx scene, rdx model;
        // float temporaries were stored to position memory (rule 14).
        LineSlot_AAU<void(*)(void*,void*)>(oldScene,6)(oldScene,holder->Model);
    }
    holder->Scene=scene;
    if(leaf::Create_Line_SI(holder->Line,start,end,texture,color,width,"w_galaxy_dot.tga",1) && (!holder->Attached || oldScene!=holder->Scene)) {
        holder->Attached=1;void* allocation=game_stl::Game_New(0x150);
        Assign_Line_Reference_AAU(holder->Model,allocation?leaf::ModelClass_Construct_RO(allocation):nullptr);
        engine::graphics::Set_Model_Renderable(holder->Model,nullptr);
        engine::graphics::Set_Model_Renderable(holder->Model,holder->Line);
        // signature from call sites 140715e44/1406fa6c7: rcx scene, rdx model.
        LineSlot_AAU<void(*)(void*,void*)>(holder->Scene,5)(holder->Scene,holder->Model);
    }
}
}
namespace leaf {
void Update_Ability_Ray_AAU(void* self,void* target,void* endpoint) {
    auto* object=static_cast<LineObject_AAU*>(target);auto* data=static_cast<LineData_AAU*>(object->Data);
    if(!data)return;void* mode=*engine::modes::Manager_Field<void*,0x38>();if(!mode)return;
    // signature from call site 140715ab0: rcx mode; rax scene, slot 32.
    void* scene=LineSlot_AAU<void*(*)(void*)>(mode,32)(mode);if(!scene)return;
    auto* ability=static_cast<RayAbility_AAU*>(self);float color[4];Copy_Float4(color,ability->Color);
    auto* holder=data->Ray;const auto segments=ability->Segments;const float width=ability->Width;
    if(!holder) {
        holder=New_Ability_Line_AAU(1);float scaled[4];data->Ray=holder;Scale_And_Clamp_Color_BV(color,scaled,0.7f);
        std::uint32_t generator[2];Set_Dword_Pair_SG(generator,2,0);
        if(holder->Line)reimpl::original<void(*)(void*,std::int32_t)>(0x14037e910)(holder->Line,segments);
        holder=data->Ray;
    }
    float start[3];std::memcpy(start,object->Position,sizeof start);
    if(object->Model) {
        void* hierarchy=game::Get_Hierarchy_Model(object->Model);
        if(hierarchy) {const auto index=Find_Owner_String_Index_RW(hierarchy,ability->Bone->c_str());if(index>=0) {float matrix[12];if(alHModel_Copy_Matrix_NF(hierarchy,index,matrix)){start[0]=matrix[3];start[1]=matrix[7];start[2]=matrix[11];}}}
    }
    float end[3];
    if(endpoint) {float output[4];const float* point= ::gameobject::Position_With_Type_Offset<const float*, void*>(endpoint,output);for(int i=0;i<3;++i){end[i]=point[i];data->End[i]=start[i]+(point[i]-start[i])*2.0f;}}
    else std::memcpy(end,data->End,sizeof end);
    if(holder) {Draw_Ability_Line_AAU(holder,scene,start,end,ability->Texture.c_str(),color,width);Attach_Effect_At_Matching_Bone_AAJ(self,target,ability->Type,&ability->Bone);if(holder->Line)Step_Cycle_Index(holder->Line);}

}
REIMPL_REPLACE(0x140715a70,leaf::Update_Ability_Ray_AAU);
void Update_Energy_Weapon_Line_AAU(void* self,void* target,void* endpoint,void* endpointObject) {
    auto* object=static_cast<LineObject_AAU*>(target);auto* data=static_cast<LineData_AAU*>(object->Data);
    if(!data)return;void* mode=*engine::modes::Manager_Field<void*,0x38>();if(!mode)return;
    // signature from call site 1406fa38e: rcx mode; rax scene, slot 32.
    void* scene=LineSlot_AAU<void*(*)(void*)>(mode,32)(mode);if(!scene)return;
    auto* ability=static_cast<WeaponAbility_AAU*>(self);float color[4];Float4_Set_One(color);
    float initial[4];Copy_Float4(initial,engine::config::Game_Constants_Field<const float,0x11a6c>());std::memcpy(color,initial,sizeof color);
    float width=*engine::config::Game_Constants_Field<float,0x11a44>();
    if(ability->Color[0]!=0.0f || ability->Color[1]!=0.0f || ability->Color[2]!=0.0f)std::memcpy(color,ability->Color,sizeof color);
    if(ability->Width!=0.0f)width=ability->Width;
    auto segments=ability->Segments;if(!segments)segments=*engine::config::Game_Constants_Field<std::int32_t,0x11a68>();
    auto* holder=data->Weapon;
    if(!holder) {
        holder=New_Ability_Line_AAU(0);float scaled[4];data->Weapon=holder;Scale_And_Clamp_Color_BV(color,scaled,0.7f);
        std::uint32_t generator[2];Set_Dword_Pair_SG(generator,2,0);
        for(int i=0;i<10;++i) {const float random=foundation::Next_Radical_Inverse(generator);if(holder->Line){float size[2]={3.5f,3.5f};Append_Line_Segment_SX(holder->Line,random,50.0f,size,scaled);}}
        if(holder->Line)reimpl::original<void(*)(void*,std::int32_t)>(0x14037e910)(holder->Line,segments);
        holder=data->Weapon;
    }
    float start[3];Read_Link_Bone_Position(target,reinterpret_cast<std::uint32_t*>(start));
    float scratch[4];const float* point;
    if(endpointObject){Sample_Vec3_By_Index(endpointObject,scratch);point=scratch;}else point= ::gameobject::Position_With_Type_Offset<const float*, void*>(endpoint,scratch);
    float end[3];std::memcpy(end,point,sizeof end);
    if(holder) {const char* texture=ability->Texture.Size?ability->Texture.c_str():engine::config::Game_Constants_Field<game_stl::String,0x11a48>()->c_str();Draw_Ability_Line_AAU(holder,scene,start,end,texture,color,width);Attach_Effect_At_Matching_Bone_AAJ(self,target,ability->Type,ability->Names);}
    float startRecord[4],endRecord[4];std::memcpy(startRecord,start,sizeof start);std::memcpy(endRecord,end,sizeof end);
    if(!data->Beam) {
        game_stl::String name;name.Pointer=static_cast<char*>(game_stl::Game_New(0x20));name.Size=0x12;name.Capacity=0x1f;std::memcpy(name.Pointer,"Piet_Energy_Weapon\000",19);
        void* beam=Spawn_Template_SV(&engine::graphics::Lightning_Templates(),startRecord,endRecord,&name,0);game_stl::Tidy(&name);
        if(beam) {
            // signature from call site 1406fa7d5: rcx scene, rax receiver, slot 15.
            void* receiver=LineSlot_AAU<void*(*)(void*)>(scene,15)(scene);
            // signature from call site 1406fa7e6: rcx receiver, rdx beam, slot 21.
            if(receiver)LineSlot_AAU<void(*)(void*,void*)>(receiver,21)(receiver,beam);
            data->Beam=beam;
        }
    } else Set_Corners_And_Notify_Children(data->Beam,startRecord,endRecord);

}
REIMPL_REPLACE(0x1406fa340,leaf::Update_Energy_Weapon_Line_AAU);
}

#include "game/leaf/leaf_lm/leaf_api_lm.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include <intrin.h>
namespace {
struct ReinforceTask_AAU {std::uint8_t Pad00[0xe8];void* Key;void* Context;};
FIELD_AAU(ReinforceTask_AAU,Key,0xe8);FIELD_AAU(ReinforceTask_AAU,Context,0xf0);
struct ReinforceContext_AAU {std::uint8_t Pad00[0x88];struct Link {std::uint8_t Pad00[0x68];void* Goals;}* Owner;};
FIELD_AAU(ReinforceContext_AAU,Owner,0x88);FIELD_AAU(ReinforceContext_AAU::Link,Goals,0x68);
struct ReinforcePlayer_AAU {std::uint8_t Pad00[0x4c];std::int32_t Id;std::uint8_t Pad50[0x278];void** Types;};
FIELD_AAU(ReinforcePlayer_AAU,Id,0x4c);FIELD_AAU(ReinforcePlayer_AAU,Types,0x2c8);
struct PlacementType_AAU {std::uint8_t Pad00[0x67];std::uint8_t Squadron;std::uint8_t Pad68[0xb4];std::int32_t Id;std::uint8_t Pad120[0x838];struct Member{void* Unknown;PlacementType_AAU* Type;}* Members;std::int32_t Count;std::uint8_t Pad964[0x14e0];std::int32_t SquadronSize;};
FIELD_AAU(PlacementType_AAU,Squadron,0x67);FIELD_AAU(PlacementType_AAU,Id,0x11c);FIELD_AAU(PlacementType_AAU,Members,0x958);FIELD_AAU(PlacementType_AAU,Count,0x960);FIELD_AAU(PlacementType_AAU,SquadronSize,0x1e44);
struct ReinforceCommand_AAU {std::uint8_t Pad00[0x30];std::uint8_t Listener;};FIELD_AAU(ReinforceCommand_AAU,Listener,0x30);
struct CommandManager_AAU {std::uint8_t Pad00[0x10];game_stl::Vector<void*> Commands;};FIELD_AAU(CommandManager_AAU,Commands,0x10);
struct PlacementPoint_AAU {float V[3];};
struct EpochBlock_AAU {std::uint8_t Pad00[0xd4];std::int32_t Epoch;};FIELD_AAU(EpochBlock_AAU,Epoch,0xd4);
void Enter_Reinforce_Guard_AAU(std::uintptr_t guard,std::uintptr_t destructor,EpochBlock_AAU* tls) {
    if(*reimpl::at<std::int32_t>(guard)>tls->Epoch) {
        reimpl::call<void>(0x14076a054,reimpl::at<void>(guard));
        if(*reimpl::at<std::int32_t>(guard)==-1){reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(destructor));reimpl::call<void>(0x140769ff4,reimpl::at<void>(guard));}
    }
}
}
namespace leaf {
void* Place_Task_Reinforcements_AAU(void* self,std::uintptr_t,const float* position,float distance) {
    auto* task=static_cast<ReinforceTask_AAU*>(self);
    void* goals=static_cast<ReinforceContext_AAU*>(task->Context)->Owner->Goals;if(!goals)return nullptr;
    auto* ids=static_cast<game_stl::Vector<std::int32_t>*>(Collect_Owner_Unit_Ids_UB(goals,task->Key));
    if(ids->Last==ids->First)return nullptr;
    auto* tls=reinterpret_cast<EpochBlock_AAU**>(__readgsqword(0x58))[*reimpl::at<std::uint32_t>(0x140b3b9a0)];
    Enter_Reinforce_Guard_AAU(0x140b3ae38,0x1407fa830,tls);
    auto* types=reimpl::at<game_stl::Vector<PlacementType_AAU*>>(0x140b3ae20);if(types->Last!=types->First)types->Last=types->First;
    auto* player=reimpl::original<ReinforcePlayer_AAU*(*)(void*)>(0x1405f7020)(task->Context);if(!player)return nullptr;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(ids->Last-ids->First);++i) {
        auto* type=static_cast<PlacementType_AAU*>(player->Types[ids->First[i]]);if(!type)continue;
        if(types->Last==types->End)Insert_Qword_SV(types,types->Last,&type);else *types->Last++=type;
    }
    Enter_Reinforce_Guard_AAU(0x140b3ae58,0x1407fa730,tls);auto* points=reimpl::at<game_stl::Vector<PlacementPoint_AAU>>(0x140b3ae40);Resize_Uninitialized_Triples_SV(points,0);
    Enter_Reinforce_Guard_AAU(0x140b3ae78,0x1407fa8a0,tls);auto* copy=reimpl::at<game_stl::Vector<PlacementType_AAU*>>(0x140b3ae60);
    auto** first=types->First;auto** last=types->Last;const auto count=last-first;
    if(static_cast<std::uint64_t>(copy->End-copy->First)<static_cast<std::uint64_t>(count))Reset_Qword_Capacity_SW(copy,count);
    std::memcpy(copy->First,first,count*8);copy->Last=copy->First+count;
    // 1406eaf60 overwrites r8 and does not read xmm2 (distance); the third
    // integer position is the declared don't-care pass-through in its header.
    (void)distance;const bool placed=Place_Units_Around_Candidates_UG(self,position,0,copy,points);
    void* command=Factory_ReinforceBlockStatus_Entry(0x81a);if(!command)return nullptr;
    player=reimpl::original<ReinforcePlayer_AAU*(*)(void*)>(0x1405f7020)(task->Context);
    const auto supply=Index_Result_Minus_Clamped_Entry(Registry_AAU(),player->Id);
    const auto lastType=static_cast<std::int32_t>(types->Last-types->First)-1;
    std::uint32_t sentinel[3]={0x5d5e0b6b,0x5d5e0b6b,0x5d5e0b6b};
    void* render=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(task->Context));
    Set_Plan_Host_MP(command,self,static_cast<std::uint32_t>(points->Last-points->First),placed,render,sentinel);
    std::uint32_t index=0;
    for(std::int64_t j=lastType;index<static_cast<std::uint64_t>(points->Last-points->First) && j>=0;--j,++index) {
        auto* type=types->First[j];if(!type)continue;
        if(supply<Field_Pair_By_Index(type,1)){--index;continue;}
        const auto* point=&points->First[index];player=reimpl::original<ReinforcePlayer_AAU*(*)(void*)>(0x1405f7020)(task->Context);
        void* object=Place_Transport_Reinforcement_AAI(Registry_AAU(),type->Id,point->V,player->Id,0);if(!object)continue;
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),&static_cast<SignalObject_AAU*>(object)->Source,&static_cast<ReinforceCommand_AAU*>(command)->Listener,0x19);
        type=static_cast<PlacementType_AAU*>(GameObject_Get_Effective_Type_OV(object));if(!type)continue;
        reimpl::original<void(*)(void*,void*)>(0x1406c1dc0)(goals,type);
        if(type->Count<1)Append_Type_And_Value_YK(self,type,0xffffffff);
        else if(type->Members[0].Type) {
            if(!type->Members[0].Type->Squadron) {for(std::int32_t k=0;k<type->Count;++k)Append_Type_And_Value_YK(self,type->Members[k].Type,0xffffffff);}
            else {const auto repetitions=static_cast<std::int32_t>(std::ceil(static_cast<float>(type->Count)/static_cast<float>(type->SquadronSize)));for(std::int32_t k=0;k<repetitions;++k)Append_Type_And_Value_YK(self,type,0xffffffff);}
        }
    }
    auto* manager=reinterpret_cast<CommandManager_AAU*>(luascript::Alloc_Lua_Table());
    // signature from call sites 1406ee4cc/4e2/4f0/510: rcx command;
    // smart-reference slots 0 addref and 1 release, returns unused.
    LineSlot_AAU<void(*)(void*)>(command,0)(command);
    if(manager->Commands.Last!=manager->Commands.End){*manager->Commands.Last=command;LineSlot_AAU<void(*)(void*)>(command,0)(command);++manager->Commands.Last;}
    else Insert_Ref_Vector_TB(&manager->Commands,manager->Commands.Last,&command);
    LineSlot_AAU<void(*)(void*)>(command,1)(command);return manager;
}
REIMPL_REPLACE(0x1406ee010,leaf::Place_Task_Reinforcements_AAU);
}

#include "game/events/hyper_jump.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_oa/leaf_api_oa.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
namespace {
// FleetManagementEventClass fields from 1405af2fd..1405af631.
struct FleetEvent_AAU {std::uint8_t Pad00[0x24];std::int32_t Player;std::uint8_t Pad28[0x20];std::int32_t Fleet;std::int32_t Unit;std::int32_t Planet;std::int32_t Destination;std::int32_t Tether;std::int32_t Slot;std::int32_t Action;std::int32_t LandingFleet;};
FIELD_AAU(FleetEvent_AAU,LandingFleet,0x64);
FIELD_AAU(FleetEvent_AAU,Player,0x24);FIELD_AAU(FleetEvent_AAU,Fleet,0x48);FIELD_AAU(FleetEvent_AAU,Unit,0x4c);FIELD_AAU(FleetEvent_AAU,Planet,0x50);FIELD_AAU(FleetEvent_AAU,Destination,0x54);FIELD_AAU(FleetEvent_AAU,Tether,0x58);FIELD_AAU(FleetEvent_AAU,Slot,0x5c);FIELD_AAU(FleetEvent_AAU,Action,0x60);
struct FleetObject_AAU {std::uint8_t Pad00[0x38];std::uint8_t Source[0x18];std::uint32_t Id;std::uint32_t Pad54;std::int32_t Owner;std::uint8_t Pad5c[0x1c];float Position[3];std::uint8_t Pad84[0x22c];FleetObject_AAU* Parent;void* Conflict;std::uint8_t Pad2c0[0x75];std::uint8_t Group;std::uint8_t Pad336[0x6a];std::uint8_t Flags;std::uint8_t Pad3a1[0xf];std::int32_t Pending;};
FIELD_AAU(FleetObject_AAU,Source,0x38);FIELD_AAU(FleetObject_AAU,Id,0x50);FIELD_AAU(FleetObject_AAU,Owner,0x58);FIELD_AAU(FleetObject_AAU,Position,0x78);FIELD_AAU(FleetObject_AAU,Parent,0x2b0);FIELD_AAU(FleetObject_AAU,Conflict,0x2b8);FIELD_AAU(FleetObject_AAU,Group,0x335);FIELD_AAU(FleetObject_AAU,Flags,0x3a0);FIELD_AAU(FleetObject_AAU,Pending,0x3b0);
struct FleetBehavior_AAU {std::uint8_t Pad00[0x28];void* Owner;};FIELD_AAU(FleetBehavior_AAU,Owner,0x28);
struct FleetNameType_AAU {std::uint8_t Pad00[0x140];game_stl::WString Name;};FIELD_AAU(FleetNameType_AAU,Name,0x140);
struct FleetMergeResult_AAU {void* Vtable;std::uint32_t Id;std::uint32_t Padding;};FIELD_AAU(FleetMergeResult_AAU,Id,8);
struct FleetPlayer_AAU {std::uint8_t Pad00[0x62];std::uint8_t Human;};FIELD_AAU(FleetPlayer_AAU,Human,0x62);
void* Galactic_Registry_AAU(){return static_cast<EventMode_AAU*>(leaf::Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0))->Registry;}
FleetObject_AAU* Fleet_Lookup_AAU(std::int32_t id){return static_cast<FleetObject_AAU*>(collision::Find_Object_By_Id(Galactic_Registry_AAU(),id));}
void Emit_Fleet_Signal_AAU(void* generator,void* source,std::uint32_t signal,const void* data){leaf::Dispatch_Optional_Signal_UB(generator,source,signal,reinterpret_cast<std::uintptr_t>(data));}
void Fleet_Pair_Signal_AAU(FleetObject_AAU* unit,FleetObject_AAU* fleet,std::int32_t signal) {
    FleetMergeResult_AAU fleetResult,unitResult;events::Install_Fleet_Result(&fleetResult);events::Install_Fleet_Result(&unitResult);fleetResult.Id=fleet->Id;unitResult.Id=unit->Id;
    Emit_Fleet_Signal_AAU(statics::Signal_Generator(),unit->Source,signal,&fleetResult);
    Emit_Fleet_Signal_AAU(statics::Signal_Generator(),fleet->Source,signal,&unitResult);
}
}
namespace leaf {
static void Dispatch_Fleet_AAU(FleetEvent_AAU* event, bool* direct_landing) {
    const auto landing_fleet=event->Action==5?event->LandingFleet:0x3fffff;
    if(event->Action==5)event->LandingFleet=0x3fffff;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    if(mode) {
        // signature from call site 1405af28d: rcx mode; eax mode kind, slot 28.
        const auto kind=LineSlot_AAU<std::int32_t(*)(void*)>(mode,28)(mode);
        const bool paused=kind==0 && *engine::modes::Manager_Field<std::int32_t,0x2c>()>0;
        auto* pending=audio::Speech_Field<game_stl::Vector<void*>,0x60>();
        if((*engine::modes::Manager_Field<std::uint8_t,0xf0>() || static_cast<std::int32_t>(pending->Last-pending->First)!=0) && !leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>()) && Has_Current_Owner_Record_BZ(Registry_AAU()))return;
        if(paused)return;
    }
    if(event->Action==engine::hyper_jump::Operation) {
        engine::hyper_jump::Execute(event->Player,event->Fleet,event->Planet,event->Destination,event->Unit,event->Tether);
        return;
    }
    if(event->Action==8) {
        void* fleet=Fleet_Lookup_AAU(event->Fleet);if(!fleet)return;
        // signature from call site 1405af334: rcx fleet, edx=4, rax behavior.
        void* behavior=Behavior_Slot_AAU(fleet,4);if(!behavior || !Containment_Can_Leave_CI(behavior))return;
        Set_Sub_C0_Value_90(behavior,fleet,event->Slot);return;
    }
    auto* planet=Fleet_Lookup_AAU(event->Planet);auto* unit=Fleet_Lookup_AAU(event->Unit);FleetObject_AAU* fleet=nullptr;
    if(event->Fleet!=0x3fffff){fleet=Fleet_Lookup_AAU(event->Fleet);if(!fleet || (fleet->Flags&2))return;}
    if(!planet || !unit || (!fleet && event->Fleet!=0x3fffff))return;
    void* behavior=nullptr;
    if(event->Action==1 && !fleet)event->Action=0;
    // All object slot 2 calls below use signatures from call sites
    // 1405af4d0/5be/831/870/8e3/913/9ad/a28/a92/aeb: rcx object,
    // edx behavior kind (4/5/3), rax pointer.
    auto detachUnit=[&](){void* transport=Behavior_Slot_AAU(unit,5);if(transport)Attach_Unowned_Object_WI(transport,unit,planet);};
    switch(event->Action) {
    case 0:case 6:case 7:
        if(fleet){behavior=Behavior_Slot_AAU(fleet,4);Attach_Team_Member_WE(behavior,static_cast<FleetBehavior_AAU*>(behavior)->Owner,unit);Fleet_Pair_Signal_AAU(unit,fleet,5);break;}
        {
            void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),"Galactic_Fleet");bool merge=true;
            if(type) {
                float position[3];std::memcpy(position,planet->Position,sizeof position);float orientation[3]={0,0,0};
                fleet=static_cast<FleetObject_AAU*>(Create_Object_ZI(Galactic_Registry_AAU(),type,event->Player,position,orientation,1,0));
                if(fleet && (behavior=Behavior_Slot_AAU(fleet,4))!=nullptr) {
                    const auto sequence=events::Fleet_Name_Sequence()++;
                    wchar_t buffer[32];Format_Wide_Counted_IY(buffer,32,L"%s %d",static_cast<FleetNameType_AAU*>(type)->Name.c_str(),sequence);
                    game_stl::WString name;name.Pointer=nullptr;name.Size=0;name.Capacity=7;
                    engine::lua::With_Cleanup(&name,+[](void* p) noexcept {game_stl::Tidy(static_cast<game_stl::WString*>(p));},[&]{
                    Assign_Wide_Text_TC(&name,buffer,std::wcslen(buffer));
                    game_stl::WString copy;copy.Pointer=nullptr;copy.Size=0;copy.Capacity=0;
                    engine::lua::With_Cleanup(&copy,+[](void* p) noexcept {game_stl::Tidy(static_cast<game_stl::WString*>(p));},[&]{
                    if(name.Size<8){std::memcpy(copy.Buffer,name.c_str(),16);copy.Capacity=7;}
                    else {auto capacity=name.Size|7; if(capacity>0x7ffffffffffffffeULL)capacity=0x7ffffffffffffffeULL;copy.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&copy,capacity+1));std::memcpy(copy.Pointer,name.c_str(),name.Size*2+2);copy.Capacity=capacity;}
                    copy.Size=name.Size;Assign_Member_WString_And_Tidy_ST(behavior,fleet,&copy);
                    });
                    const auto attached=Attach_Fleet_To_Planet_XL(behavior,fleet,planet,event->Slot,0);
                    Set_Fleet_Tether_Target_YL(behavior,fleet,nullptr,0);
                    if(attached==1)Initiate_Space_Conflict_YE(fleet->Conflict,planet,fleet->Owner,-1,nullptr,0);
                    else {
                        if(event->Action==7)Set_Behavior_Enabled_SA(behavior,fleet,1);
                        if(event->Action==6 || event->Action==7) {
                            auto* destination=Fleet_Lookup_AAU(event->Destination);merge=true;
                            if(destination && event->Player==Current_Pointer_Field_4C(::players::Primary_Field<void>())) {
                                void* planetary=Behavior_Slot_AAU(destination,3);
                                if(!planetary || Planet_Corruption_Allows_Target_CL(planetary,destination,fleet))merge=false;
                                else Queue_Fleet_Move_XA(engine::ui::Command_Bar_At<void,0x140b27f60>(),fleet,planet,destination);
                            }
                        } else merge=true;
                        if(event->Tether!=0x3fffff){void* tether=Fleet_Lookup_AAU(event->Tether);if(tether)Store_Value_At_Target_88_Entry(behavior,fleet,reinterpret_cast<std::uint64_t>(tether));}
                    }
                    });
                }
            }
            Attach_Team_Member_WE(behavior,static_cast<FleetBehavior_AAU*>(behavior)->Owner,unit);
            if(!merge){Remove_Fleet_Contained_Object_AAF(behavior,static_cast<FleetBehavior_AAU*>(behavior)->Owner,unit);detachUnit();}
            else Fleet_Pair_Signal_AAU(unit,fleet,5);
        }
        break;
    case 1:
        fleet=fleet->Parent;
        if(fleet && fleet->Group==0xff){behavior=Behavior_Slot_AAU(fleet,4);Attach_Team_Member_WE(behavior,static_cast<FleetBehavior_AAU*>(behavior)->Owner,unit);Fleet_Pair_Signal_AAU(unit,fleet,5);}
        else detachUnit();break;
    case 2:
        if(fleet)behavior=Behavior_Slot_AAU(fleet,4);
        {FleetMergeResult_AAU a,b;events::Install_Fleet_Result(&a);events::Install_Fleet_Result(&b);a.Id=fleet->Id;b.Id=unit->Id;
        Remove_Fleet_Contained_Object_AAF(behavior,static_cast<FleetBehavior_AAU*>(behavior)->Owner,unit);
        Emit_Fleet_Signal_AAU(statics::Signal_Generator(),unit->Source,6,&a);Emit_Fleet_Signal_AAU(statics::Signal_Generator(),fleet->Source,6,&b);}break;
    case 3:
        if(!fleet){behavior=Behavior_Slot_AAU(unit,4);if(behavior)Set_Fleet_Slot_XL(behavior,unit,planet,event->Slot);}
        else {behavior=Behavior_Slot_AAU(fleet,4);FleetMergeResult_AAU a,b;events::Install_Fleet_Result(&a);events::Install_Fleet_Result(&b);a.Id=fleet->Id;b.Id=unit->Id;Transfer_Fleet_Contents_AAG(behavior,fleet,unit);
            if(engine::development::Background()&&engine::development::Environment("EAW_FORK_OCCUPIED_BOARDING")=="1"){
                std::fprintf(stderr,"Fork boarding merge: planet=%u into=%u from=%u player=%d\n",
                             planet->Id,fleet->Id,unit->Id,event->Player);
                std::fflush(stderr);
            }
            Emit_Fleet_Signal_AAU(statics::Signal_Generator(),unit->Source,7,&a);Emit_Fleet_Signal_AAU(statics::Signal_Generator(),fleet->Source,7,&b);}break;
    case 4:
        behavior=Behavior_Slot_AAU(unit,5);if(behavior)Detach_Unit_Effect_WL(behavior,unit,planet);unit->Pending=-1;break;
    case 5:
        behavior=Behavior_Slot_AAU(unit,5);
        if(landing_fleet!=0x3fffff){
            auto* source=Fleet_Lookup_AAU(landing_fleet);
            if(!source||unit->Parent!=source||source->Parent!=planet||(source->Flags&2)||(unit->Flags&2)||
               source->Owner!=unit->Owner||unit->Owner!=event->Player||
               !reinterpret_cast<GameObjectClass*>(source)->FleetData||::gameobject::Fleet_Target(nullptr,source))return;
            const auto release=[](void* group,void* member){
                auto* group_data=static_cast<GameObjectClass*>(group)->FleetData;
                void* control=Behavior_Slot_AAU(group,4);
                if(!control||!group_data||static_cast<FleetBehavior_AAU*>(control)->Owner!=group)return false;
                auto& list=group_data->Objects;
                if(!list.Vector||list.Count()<1||list.Count()>list.VectorMax||
                   std::count(list.Vector,list.Vector+list.Count(),member)!=1)return false;
                Remove_Fleet_Contained_Object_AAF(control,group,member);
                if(static_cast<FleetObject_AAU*>(member)->Parent)return false;
                Fleet_Pair_Signal_AAU(static_cast<FleetObject_AAU*>(member),static_cast<FleetObject_AAU*>(group),6);
                return true;
            };
            const bool landed=events::Land_Company(behavior,unit,planet,source,release);
            if(!direct_landing&&engine::development::Background()&&engine::development::Environment("EAW_FORK_ARRIVAL_LAND")!="")
                std::fprintf(stderr,"Fork paired landing: player=%d planet=%d fleet=%d unit=%d accepted=%d\n",
                    event->Player,event->Planet,landing_fleet,event->Unit,int(landed));
            if(!landed)return;
        }else if(!events::Land_Company(behavior,unit,planet))return;
        Emit_Fleet_Signal_AAU(statics::Signal_Generator(),unit->Source,8,nullptr);
        if(direct_landing)*direct_landing=true;
        if(fleet){
            FleetMergeResult_AAU result;
            events::Install_Fleet_Result(&result);
            result.Id=unit->Id;
            Emit_Fleet_Signal_AAU(statics::Signal_Generator(),fleet->Source,8,&result);
        }
        break;
    default:break;
    }
    // signature from call site 1405afabb: rcx planet, no return read.
    auto callback=events::Fleet_Changed_Callback();if(callback)callback(planet);
    if(event->Player!=-1){auto* player=static_cast<FleetPlayer_AAU*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),event->Player));if(player && player->Human){void* planetary=Behavior_Slot_AAU(planet,3);(void)planetary;}}
}
void FleetManagementEvent_Execute_AAU(void* self) {
    Dispatch_Fleet_AAU(static_cast<FleetEvent_AAU*>(self), nullptr);
}
REIMPL_REPLACE(0x1405af260,leaf::FleetManagementEvent_Execute_AAU);
}

bool events::Try_Land_From_Fleet(std::int32_t planet, std::int32_t fleet,
                                 std::int32_t unit, std::int32_t player) {
    if (fleet == 0x3fffff || player < 0) return false;
    auto* mode = static_cast<EventMode_AAU*>(leaf::Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0));
    if (!mode || !mode->Registry) return false;
    // Only the dispatcher reads this local command. No scheduled targets,
    // queue entries or serialized orders are created for a synchronous call.
    FleetEvent_AAU command{};
    command.Action = 5;
    command.Player = player;
    command.Planet = planet;
    command.Unit = unit;
    command.Fleet = 0x3fffff;
    command.LandingFleet = fleet;
    bool landed = false;
    leaf::Dispatch_Fleet_AAU(&command, &landed);
    if (engine::development::Background() && !engine::development::Environment("EAW_FORK_ARRIVAL_LAND").empty())
        std::fprintf(stderr,"Fork direct landing: player=%d planet=%d fleet=%d unit=%d accepted=%d\n",
                     player, planet, fleet, unit, int(landed));
    return landed;
}

#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
namespace {
struct StoryText_AAU {game_stl::String Key;game_stl::WString Text;std::uint32_t Value;std::uint8_t Flag;std::uint8_t Pad45[3];std::uint32_t Index;std::uint32_t Pad4c;};
FIELD_AAU(StoryText_AAU,Key,0);FIELD_AAU(StoryText_AAU,Text,0x20);FIELD_AAU(StoryText_AAU,Value,0x40);FIELD_AAU(StoryText_AAU,Flag,0x44);FIELD_AAU(StoryText_AAU,Index,0x48);static_assert(sizeof(StoryText_AAU)==0x50);
struct StoryOwner_AAU {std::uint8_t Pad00[0x40];void* Mode;std::uint8_t Pad48[0x18];foundation::IdentityMap Plots;std::uint8_t Pada0[0x18];DynamicVectorClass<StoryText_AAU> Texts;std::uint32_t FieldD0;};
FIELD_AAU(StoryOwner_AAU,Mode,0x40);FIELD_AAU(StoryOwner_AAU,Plots,0x60);FIELD_AAU(StoryOwner_AAU,Texts,0xb8);FIELD_AAU(StoryOwner_AAU,FieldD0,0xd0);
struct Subplot_AAU {std::uint8_t Pad00[0x630];void* Owner;void* Player;std::uint8_t Pad640[0x20];std::uint8_t Loaded;};
FIELD_AAU(Subplot_AAU,Owner,0x630);FIELD_AAU(Subplot_AAU,Player,0x638);FIELD_AAU(Subplot_AAU,Loaded,0x660);
struct MapResult_AAU {foundation::IdentityNode* Node;std::uint64_t Extra;};
struct StoryRecord_AAU {std::uint32_t Key;std::uint8_t Value[36];};static_assert(sizeof(StoryRecord_AAU)==40);
struct StoryRecordNode_AAU {void* Next;void* Previous;std::uint32_t Key;std::uint8_t Value[36];};FIELD_AAU(StoryRecordNode_AAU,Value,0x14);
void Read_Story_String_AAU(ChunkReaderClass* reader,game_stl::String* value){reader->Read_String(reinterpret_cast<std::string*>(value),nullptr);}
void Read_Story_WString_AAU(ChunkReaderClass* reader,game_stl::WString* value){reader->Read_WString(reinterpret_cast<std::wstring*>(value),nullptr);}
}
namespace leaf {
// Missing optional microchunks leave output-only fields unwritten in the original.
#pragma warning(push)
#pragma warning(disable:4701)
std::uint8_t Load_Story_Manager_AAU(void* self,void* input) {
    auto* owner=static_cast<StoryOwner_AAU*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);
    owner->Mode=nullptr;game_stl::String filename;filename.Pointer=nullptr;filename.Size=0;filename.Capacity=15;
    std::int32_t modeId=-1;std::uint8_t success=1;
    story::Clear();
    for(auto* node=owner->Plots.sentinel->next;node!=owner->Plots.sentinel;node=node->next)if(node->value) {
        // signature from call site 140328ad8: rcx subplot, edx deleting flag=1, slot 0.
        Delete_Virtual_AAU(reinterpret_cast<void*>(node->value));
    }
    foundation::clear_identity_map(&owner->Plots);
    game_stl::WString defaultText;defaultText.Pointer=nullptr;defaultText.Size=0;defaultText.Capacity=7;
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0:
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 1:{std::uint64_t saved=0;success&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(self));break;}
                case 3:reader->Read(&modeId,4,nullptr);break;
                case 0x37:reader->Read(&owner->FieldD0,4,nullptr);break;
                default:break;
                }reader->Close_Micro_Chunk();
            }
            owner->Mode=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),modeId);break;
        case 2: {
            std::int32_t playerId=-1;game_stl::String xml;xml.Pointer=nullptr;xml.Size=0;xml.Capacity=15;
            while(reader->Open_Micro_Chunk()){switch(reader->Cur_Micro_Chunk_Id()){case 9:reader->Read(&playerId,4,nullptr);break;case 10:Read_Story_String_AAU(reader,&xml);break;default:success=0;break;}reader->Close_Micro_Chunk();}
            void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),playerId);if(player)Load_Story_XML_AAG(self,&xml,player);game_stl::Tidy(&xml);break;
        }
        case 4:
            while(reader->Open_Micro_Chunk()){if(reader->Cur_Micro_Chunk_Id()==5)Read_Story_String_AAU(reader,&filename);reader->Close_Micro_Chunk();}break;
        case 6: {
            const auto hash=crc32_bytes_Entry(filename.c_str(),static_cast<std::uint32_t>(filename.Size),0);
            const auto mixed=(hash^0xdeadbeef)&0x7fffffff;auto bucketHash=static_cast<std::int32_t>((mixed%0x1f31d)*0x41a7-(mixed/0x1f31d)*0xb14);if(bucketHash<0)bucketHash+=0x7fffffff;
            auto& bucket=owner->Plots.buckets[static_cast<std::uint64_t>(bucketHash)&owner->Plots.mask];auto* node=bucket.last;
            if(node!=owner->Plots.sentinel){while(hash<static_cast<std::uint32_t>(node->key)){if(node==bucket.first){node=owner->Plots.sentinel;break;}node=node->previous;}if(static_cast<std::uint32_t>(node->key)<hash)node=owner->Plots.sentinel;}
            if(node!=owner->Plots.sentinel && node->value)success&=static_cast<std::uint8_t>(Load_Story_State_ZU(reinterpret_cast<void*>(node->value),reader));
            else {
                game_stl::String script;script.Pointer=nullptr;script.Size=0;script.Capacity=15;
                void* player=Current_Pointer(::players::Primary_Field<void>());void* allocation=game_stl::Game_New(0x668);auto* plot=static_cast<Subplot_AAU*>(allocation?Construct_Story_Subplot_WJ(allocation,filename.c_str(),1):nullptr);
                plot->Owner=self;plot->Loaded=1;plot->Player=player;if(script.Size)Load_Behavior_Script_AAC(plot,&script,0,0);
                const auto key=crc32_bytes_Entry(filename.c_str(),static_cast<std::uint32_t>(filename.Size),0);MapResult_AAU result;
                auto* inserted=static_cast<MapResult_AAU*>(Insert_Unsigned_Zero_QP(&owner->Plots,&result,&key));inserted->Node->value=reinterpret_cast<std::uint64_t>(plot);
                success&=static_cast<std::uint8_t>(Load_Story_State_ZU(plot,reader));game_stl::Tidy(&script);
            }break;
        }
        case 7: {
            if(!reader){success=0;break;}foundation::clear_identity_map(&owner->Plots);std::uint8_t okay=1;
            while(reader->Open_Chunk()) {
                std::uint32_t key=0;std::uint64_t value=0;
                while(reader->Open_Micro_Chunk()){switch(reader->Cur_Micro_Chunk_Id()){case 1:reader->Read(&key,4,nullptr);break;case 2:reader->Read(&value,8,nullptr);break;default:break;}reader->Close_Micro_Chunk();}
                if(okay){MapResult_AAU result;auto* inserted=static_cast<MapResult_AAU*>(Insert_Unsigned_Zero_QP(&owner->Plots,&result,&key));inserted->Node->value=value;}okay&=static_cast<std::uint8_t>(reader->Close_Chunk());
            }
            if(!okay)success=0;else for(auto* node=owner->Plots.sentinel->next;node!=owner->Plots.sentinel;node=node->next)foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&node->value),node->value,0,0);
            break;
        }
        case 0x1c: {
            if(!reader){success=0;break;}story::Clear();std::uint8_t okay=1;
            while(reader->Open_Chunk()) {
                StoryRecord_AAU record{};
                while(reader->Open_Micro_Chunk()){switch(reader->Cur_Micro_Chunk_Id()){case 1:reader->Read(&record.Key,4,nullptr);break;case 2:reader->Read(record.Value,36,nullptr);break;default:break;}reader->Close_Micro_Chunk();}
                if(okay){MapResult_AAU result;auto* inserted=static_cast<MapResult_AAU*>(Insert_Unsigned_Zero_Record_LS(story::Field<void>(),&result,&record.Key));std::memcpy(reinterpret_cast<StoryRecordNode_AAU*>(inserted->Node)->Value,record.Value,36);}okay&=static_cast<std::uint8_t>(reader->Close_Chunk());
            }success&=okay;break;
        }
        case 0x31: {
            game_stl::String key;key.Pointer=nullptr;key.Size=0;key.Capacity=15;
            game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;
            const auto length=defaultText.Size;
            if(length<8){text.Size=length;std::memcpy(text.Buffer,defaultText.c_str(),length*2);text.Buffer[length]=0;}
            else {if(length>0x7ffffffffffffffeULL)leaf::Throw_Vector_Too_Long_RW();auto capacity=length|7;if(capacity>0x7ffffffffffffffeULL)capacity=0x7ffffffffffffffeULL;else if(capacity<10)capacity=10;text.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&text,capacity+1));text.Size=length;text.Capacity=capacity;std::memcpy(text.Pointer,defaultText.c_str(),length*2);text.Pointer[length]=0;}
            // These fields are unwritten unless their microchunks occur. They
            // are only moved to the output record, per CODEX_READY ruling.
            std::uint32_t value,index;std::uint8_t flag;
            while(reader->Open_Micro_Chunk()){switch(reader->Cur_Micro_Chunk_Id()){case 0x32:Read_Story_String_AAU(reader,&key);break;case 0x33:Read_Story_WString_AAU(reader,&text);break;case 0x34:reader->Read(&value,4,nullptr);break;case 0x35:reader->Read(&flag,1,nullptr);break;case 0x36:reader->Read(&index,4,nullptr);break;default:success=0;break;}reader->Close_Micro_Chunk();}
            auto& vector=owner->Texts;auto capacity=vector.VectorMax;if(vector.ActiveCount>=capacity)Resize_Story_Text_Vector_NP(&vector,capacity+(capacity/10<10?10:capacity/10),0,1);
            auto* output=&vector.Vector[vector.ActiveCount++];Assign_String_TA(&output->Key,key.c_str(),key.Size);Assign_Wide_Text_TC(&output->Text,text.c_str(),text.Size);output->Value=value;output->Flag=flag;output->Index=index;
            game_stl::Tidy(&text);game_stl::Tidy(&key);break;
        }
        case 0x39:Read_Story_WString_AAU(reader,&defaultText);break;
        default:break;
        }reader->Close_Chunk();
    }
    game_stl::Tidy(&defaultText);game_stl::Tidy(&filename);return success;
}
REIMPL_REPLACE(0x140328a70,leaf::Load_Story_Manager_AAU);
#pragma warning(pop)
}

#include "game/leaf/leaf_fw/leaf_api_fw.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
namespace {
// GameModeManagerClass serialized fields, 14028b259..14028b4ec.
struct ModeManagerLoad_AAU {
    std::uint8_t Pad00[0x18];std::int32_t State;std::uint32_t Field1c;std::uint32_t Pad20;std::uint32_t Field24;float Speed;std::int32_t Pause;std::uint32_t Field30;std::uint8_t Flag34;std::uint8_t Pad35[3];void* Current;DynamicVectorClass<void*> Modes;
    std::uint8_t Pad58[0x40];std::uint32_t Field98;std::uint8_t Pad9c[0x1c];std::uint32_t FieldB8;std::uint8_t Padbc[0x34];std::uint8_t FlagF0;std::uint8_t Padf1[3];std::uint32_t FieldF4;std::uint32_t FieldF8;std::uint32_t FieldFC;
    game_stl::String Name;game_stl::String Alternate;void* Type;game_stl::String Map;std::uint8_t Flag168;std::uint8_t Pad169[3];std::uint32_t Field16c;std::uint8_t Flag170;std::uint8_t Flag171;std::uint8_t Pad172[2];std::uint32_t Field174;std::uint8_t Flag178;std::uint8_t Flag179;std::uint8_t Pad17a[0x56];std::uint64_t Field1d0;std::uint32_t Pad1d8;std::uint32_t LoadTime;std::uint8_t Pad1e0[2];std::uint8_t Flag1e2;std::uint8_t Flag1e3;std::uint8_t Pad1e4;std::uint8_t Flag1e5;std::uint8_t Pad1e6[6];std::uint32_t Field1ec;std::uint32_t Pad1f0;std::uint32_t Field1f4;std::uint32_t Field1f8;std::uint32_t Field1fc;
};
FIELD_AAU(ModeManagerLoad_AAU,State,0x18);
FIELD_AAU(ModeManagerLoad_AAU,Field1c,0x1c);
FIELD_AAU(ModeManagerLoad_AAU,Field24,0x24);
FIELD_AAU(ModeManagerLoad_AAU,Speed,0x28);
FIELD_AAU(ModeManagerLoad_AAU,Pause,0x2c);
FIELD_AAU(ModeManagerLoad_AAU,Field30,0x30);
FIELD_AAU(ModeManagerLoad_AAU,Flag34,0x34);
FIELD_AAU(ModeManagerLoad_AAU,Current,0x38);
FIELD_AAU(ModeManagerLoad_AAU,Modes,0x40);
FIELD_AAU(ModeManagerLoad_AAU,Field98,0x98);
FIELD_AAU(ModeManagerLoad_AAU,FieldB8,0xb8);
FIELD_AAU(ModeManagerLoad_AAU,FlagF0,0xf0);
FIELD_AAU(ModeManagerLoad_AAU,FieldF4,0xf4);
FIELD_AAU(ModeManagerLoad_AAU,FieldF8,0xf8);
FIELD_AAU(ModeManagerLoad_AAU,FieldFC,0xfc);
FIELD_AAU(ModeManagerLoad_AAU,Name,0x100);
FIELD_AAU(ModeManagerLoad_AAU,Alternate,0x120);
FIELD_AAU(ModeManagerLoad_AAU,Type,0x140);
FIELD_AAU(ModeManagerLoad_AAU,Map,0x148);
FIELD_AAU(ModeManagerLoad_AAU,Flag168,0x168);
FIELD_AAU(ModeManagerLoad_AAU,Field16c,0x16c);
FIELD_AAU(ModeManagerLoad_AAU,Flag170,0x170);
FIELD_AAU(ModeManagerLoad_AAU,Flag171,0x171);
FIELD_AAU(ModeManagerLoad_AAU,Field174,0x174);
FIELD_AAU(ModeManagerLoad_AAU,Flag178,0x178);
FIELD_AAU(ModeManagerLoad_AAU,Flag179,0x179);
FIELD_AAU(ModeManagerLoad_AAU,Field1d0,0x1d0);
FIELD_AAU(ModeManagerLoad_AAU,LoadTime,0x1dc);
FIELD_AAU(ModeManagerLoad_AAU,Flag1e2,0x1e2);
FIELD_AAU(ModeManagerLoad_AAU,Flag1e3,0x1e3);
FIELD_AAU(ModeManagerLoad_AAU,Flag1e5,0x1e5);
FIELD_AAU(ModeManagerLoad_AAU,Field1ec,0x1ec);
FIELD_AAU(ModeManagerLoad_AAU,Field1f4,0x1f4);
FIELD_AAU(ModeManagerLoad_AAU,Field1f8,0x1f8);
FIELD_AAU(ModeManagerLoad_AAU,Field1fc,0x1fc);
void* Construct_Load_Mode_AAU(std::int32_t kind) {
    const std::uint64_t sizes[3]={0x378,0x430,0x3c8};void* allocation=game_stl::Game_New(sizes[kind]);if(!allocation)return nullptr;
    if(kind==0)return engine::modes::Construct_Galactic_Mode(allocation);
    if(kind==1)return leaf::Construct_Land_Mode_TB(allocation);
    return leaf::Construct_Space_Mode_TA(allocation);
}
}
namespace leaf {
std::uint8_t Load_Mode_Manager_AAU(void* self,void* input,std::uint8_t loading,std::uint32_t options,std::uint32_t flags) {
    auto* manager=static_cast<ModeManagerLoad_AAU*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);
    std::int32_t frame=0,count=0,tactical=2,galactic=2,index=0;std::uint8_t success=1;bool forward=false;
    engine::saves::Saved_Object_Id saved_id;
    bool started_modes=false;
    manager->LoadTime=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 1:
            while(reader->Open_Micro_Chunk()) {
                const auto micro=reader->Cur_Micro_Chunk_Id();void* field=nullptr;std::int32_t bytes=4;
                switch(micro) {
                case 0x0:field=&manager->State;bytes=4;break;
                case 0x3:field=&manager->Field1c;bytes=4;break;
                case 0x6:field=&manager->Field24;bytes=4;break;
                case 0x7:field=&manager->Speed;bytes=4;break;
                case 0x9:field=&manager->Field98;bytes=4;break;
                case 0xa:field=&manager->FieldB8;bytes=4;break;
                case 0xb:field=&manager->FlagF0;bytes=1;break;
                case 0xc:field=&manager->FieldF4;bytes=4;break;
                case 0xd:field=&manager->FieldF8;bytes=4;break;
                case 0xe:field=&manager->FieldFC;bytes=4;break;
                case 0x15:field=&manager->Flag168;bytes=1;break;
                case 0x16:field=&manager->Pause;bytes=4;break;
                case 0x19:field=&manager->Field1d0;bytes=8;break;
                case 0x1a:field=&manager->Flag1e3;bytes=1;break;
                case 0x1d:field=&manager->Flag1e5;bytes=1;break;
                case 0x1f:field=&manager->Flag178;bytes=1;break;
                case 0x21:field=&manager->Flag1e2;bytes=1;break;
                case 0x22:field=&manager->Flag179;bytes=1;break;
                case 0x24:field=&manager->Field1ec;bytes=4;break;
                case 0x26:field=&manager->Field16c;bytes=4;break;
                case 0x27:field=&manager->Flag170;bytes=1;break;
                case 0x28:field=&manager->Flag171;bytes=1;break;
                case 0x29:field=&manager->Field174;bytes=4;break;
                case 0x2a:field=&manager->Field30;bytes=4;break;
                case 0x2b:field=&manager->Flag34;bytes=1;break;
                case 0x2c:field=&manager->Field1f4;bytes=4;break;
                case 0x2d:field=&manager->Field1f8;bytes=4;break;
                case 0x2e:field=&manager->Field1fc;bytes=4;break;
                case 1:reader->Read(&frame,4,nullptr);Set_Grid_Dims_From_Mode_Value(engine::simulation::Synchronizer_Field<void,0x0>(),frame);break;
                case 4:field=&count;break;
                case 8:{std::uint64_t saved=0;success&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(self));break;}
                case 0xf:Read_Story_String_AAU(reader,&manager->Name);break;
                case 0x10:Read_Story_String_AAU(reader,&manager->Alternate);break;
                case 0x11:{std::int32_t id=-1;success&=static_cast<std::uint8_t>(reader->Read(&id,4,nullptr));manager->Type=id?Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),id):nullptr;break;}
                case 0x1b:field=&tactical;break;
                case 0x1e:field=&galactic;break;
                case 0x25:Read_Story_String_AAU(reader,&manager->Map);break;
                case engine::saves::Object_Id_Record::Tag:
                    if(!started_modes)saved_id.Read(*reader);
                    break;
                case 2:case 0x1c: {
                    if(!started_modes) {
                        started_modes=true;
                        const auto next=saved_id.Reserve(self);
                        std::fprintf(stderr,"Fork manager load: saved_next_object_id=%u next_object_id=%u\n",
                                     next,static_cast<engine::modes::ModeManagerGlobals*>(self)->State80);
                    }
                    std::int32_t kind=-1;forward=micro==2;success&=static_cast<std::uint8_t>(reader->Read(&kind,4,nullptr));
                    if(success && static_cast<std::uint32_t>(kind)<3) {
                        void* mode=Construct_Load_Mode_AAU(kind);auto& modes=manager->Modes;const auto capacity=modes.VectorMax;
                        if(modes.ActiveCount>=capacity)Resize_Pointer_Vector_BV(&modes,capacity+(capacity/10<10?10:capacity/10),0,1);
                        if(forward)modes.Vector[modes.ActiveCount++]=mode;
                        else {if(modes.ActiveCount>0)Move_Qword_Range_JK(&modes,1,0,modes.ActiveCount);modes.Vector[0]=mode;++modes.ActiveCount;}
                    }
                    if(!forward)index=manager->Modes.ActiveCount-1;break;
                }
                default:break;
                }
                if(field)reader->Read(field,bytes,nullptr);
                reader->Close_Micro_Chunk();
            }break;
        case 2:success&=static_cast<std::uint8_t>(reimpl::original<std::uint8_t(*)(void*,void*)>(0x1404d9d50)(engine::ai::Get_The_AI(),reader));break;
        case 3:success&=static_cast<std::uint8_t>(Load_Scoring_Manager_AAH(statics::Quit_Handler_Singleton(),reader));break;
        case 4:success&=static_cast<std::uint8_t>(Load_Ship_Name_Manager_UB(::players::ship_names::Get(),reader));break;
        case 5:success&=static_cast<std::uint8_t>(audio::Read_SFX_Categories(&audio::Primary_Sound_Manager(),reader));break;
        case 0x12:success&=static_cast<std::uint8_t>(Load_Global_Lua_Names_VT(reader));break;
        case 0x13:success&=static_cast<std::uint8_t>(Load_Serialized_State_TI(engine::tutorial::Field<void>(0x0),reader));break;
        case 0x14:success&=static_cast<std::uint8_t>(Load_Story_Dialog_Records_UJ(reader));break;
        case 0x17:success&=static_cast<std::uint8_t>(Load_Perception_Chunks_AAG(reader));break;
        case 0x18:success&=static_cast<std::uint8_t>(Load_Optional_Settings_NE(engine::ui::Modal_State(),reader));break;
        case 0x23:success&=static_cast<std::uint8_t>(Load_Interface_State_ZA(engine::ui::Command_Bar_At<void,0x140b27f60>(),reader));break;
        default: {
            const auto id=static_cast<std::int32_t>(reader->Cur_Chunk_Id());
            if(id>=1000 && id-1000<count) {
                if(index<0 || index>=manager->Modes.ActiveCount || !manager->Modes.Vector || !manager->Modes.Vector[index]) {
                    success=0;
                    break;
                }
                void* mode=manager->Modes.Vector[index];manager->Current=mode;if(forward)++index;
                // signature from call sites 14028b784/14028b7d3: rcx mode,
                // rdx reader, r8b loading, r9d options, stack dword flags;
                // slot 13, return unused.
                LineSlot_AAU<void(*)(void*,void*,std::uint8_t,std::uint32_t,std::uint32_t)>(mode,13)(mode,reader,loading,options,flags);
                if(forward || --index==0) {
                    if(manager->Modes.ActiveCount<=0 || !manager->Modes.Vector || !manager->Modes.Vector[0]) {
                        success=0;
                        break;
                    }
                    mode=manager->Modes.Vector[0];manager->Current=mode;
                    // signature from call site 14028b7ea: rcx mode, slot 6, unused return.
                    LineSlot_AAU<void(*)(void*)>(mode,6)(mode);
                }
            }break;
        }
        }reader->Close_Chunk();
    }
    if(!manager->Current || manager->Modes.ActiveCount<=0)return 0;
    if(manager->Modes.ActiveCount>0){Set_Grid_Dims_From_Mode_Value(engine::simulation::Synchronizer_Field<void,0x0>(),frame);Set_Mode_Difficulty_NS(engine::simulation::Synchronizer_Field<void,0x0>(),tactical,galactic);*engine::simulation::Synchronizer_Field<std::uint8_t,0x34>()=0;}
    if(*engine::video::Field<void*,0x140b30690>())Stop_Movie_Rendering_RN();
    Set_Command_UI_Mode_AAJ(engine::ui::Command_Bar_At<void,0x140b27f60>(),0);
    // signature from call site 14028b85f: rcx current mode, slot 28, eax kind.
    const auto kind=LineSlot_AAU<std::int32_t(*)(void*)>(manager->Current,28)(manager->Current);
    if(kind==0 || kind==1 || kind==2)Set_Command_UI_Mode_AAJ(engine::ui::Command_Bar_At<void,0x140b27f60>(),kind==0?1:kind==1?3:2);
    Render_Transition_XK(engine::ui::Modal_State(),manager->Current);Update_Shadow_Graphics_WV(self);
    auto pause=manager->Pause;
    if(!pause && !manager->State) {
        manager->Pause=0;manager->Speed=static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
        Set_Indexed_Byte_RW(engine::ai::Get_The_AI(),1,0);Queue_Player_Playback_US(self,0);
        void* mode=Find_Child_By_Id(self,0);
        // signature from call site 14028b914: rcx mode, slot 8, return unused.
        if(mode)LineSlot_AAU<void(*)(void*)>(mode,8)(mode);
        *engine::tutorial::Field<std::uint8_t>(0x1f5)=0;pause=manager->Pause;
    }
    manager->Pause=pause>0?pause:0;return success;
}
REIMPL_REPLACE(0x14028b080,leaf::Load_Mode_Manager_AAU);
}
