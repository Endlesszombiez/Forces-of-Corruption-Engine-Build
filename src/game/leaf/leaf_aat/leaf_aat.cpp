#include "game/modes/mode_vectors.hpp"
#include "game/datapack/dp_b/fleet_data_pack.hpp"
#include "game/leaf/leaf_fh/leaf_api_fh.hpp"
#include "game/behaviors/planetary_runtime.hpp"
#include "game/ui/deferred_dialog.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/players/control_source_query.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/collision/object_extents.hpp"
#include "game/leaf/leaf_k/scaled_field_3a0.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/render/model_link.hpp"
#include "game/datapack/dp_a/damage_tracking_data_pack.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/players/index_lookup.hpp"
#include "game/modes/waypoint_tracking.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/modes/movement_system.hpp"
#include "game/render/game_scene.hpp"
#include "game/render/scene_root.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/render/weather_system.hpp"
#include "game/foundation/movie_database.hpp"
#include "game/ability/callbacks.hpp"
#include "game/ability/sabotage_notice.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/animation_database.hpp"
#include "game/render/radar_database.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/data_manager.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/input_suspension.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/datapack/dp_c/tactical_build_objects_data_pack.hpp"
#include "game/collision/collision_common.hpp"
#include "game/gameobject/lifetime.hpp"
#include "game/gameobject/delayed_damage.hpp"
#include "game/gameobject/lifetime_resources.hpp"
#include "game/render/laser_beam.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/save_load_state.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/audio/sfx_database.hpp"
#include "game/input/cursor_database.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/render/global_colors.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/terrain_rendering.hpp"
#include "game/players/registry_access.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_pl/leaf_api_pl.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/leaf/leaf_ys/leaf_api_ys.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_lm/leaf_api_lm.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/lua/script/lua_script.hpp"
#include <intrin.h>
#include "game/gameobject/game_object.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_qs/leaf_api_qs.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/datapack/dp_g/proximity_mine_data_pack.hpp"
#include "game/datapack/dp_c/selection_data_pack.hpp"
#include "game/datapack/dp_e/transport_data_pack.hpp"
#include "game/datapack/dp_b/idle_data_pack.hpp"
#include "game/datapack/dp_c/squad_leader_data_pack.hpp"
#include "game/datapack/dp_c/spawn_indigenous_units_data_pack.hpp"
#include "game/datapack/ambient_sfx_data_pack.hpp"
#include "game/datapack/dp_a/debris_data_pack.hpp"
#include "game/datapack/dp_d/tactical_under_construction_data_pack.hpp"
#include "game/datapack/dp_d/tactical_sell_data_pack.hpp"
#include "game/datapack/dp_d/tactical_super_weapon_data_pack.hpp"
#include "game/datapack/dp_a/ai_data_pack.hpp"
#include "game/datapack/dp_e/team_data_pack.hpp"
#include "game/datapack/dp_d/special_weapon_data_pack.hpp"
#include "game/datapack/dp_d/telekinesis_data_pack.hpp"
#include "game/datapack/dp_b/earthquake_data_pack.hpp"
#include "game/datapack/dp_d/vehicle_thief_data_pack.hpp"
#include "game/datapack/dp_a/demolition_data_pack.hpp"
#include "game/datapack/dp_a/bomb_data_pack.hpp"
#include "game/datapack/dp_a/cash_point_data_pack.hpp"
#include "game/datapack/dp_a/capture_point_data_pack.hpp"
#include "game/datapack/dp_c/light_effect_data_pack.hpp"
#include "game/datapack/dp_b/gui_data_pack.hpp"
#include "game/datapack/dp_b/marker_data_pack.hpp"
#include "game/datapack/dp_b/hint_data_pack.hpp"
#include "game/datapack/dp_a/base_shield_data_pack.hpp"
#include "game/datapack/dp_b/death_data_pack.hpp"
#include "game/datapack/dp_a/ability_countdown_data_pack.hpp"
#include "game/datapack/dp_a/affected_by_shield_data_pack.hpp"
#include "game/datapack/dp_a/barrage_area_data_pack.hpp"
#include "game/datapack/dp_b/deploy_troopers_data_pack.hpp"
#include "game/datapack/dp_b/invulnerable_data_pack.hpp"
#include "game/datapack/dp_c/radar_map_data_pack.hpp"
#include "game/datapack/dp_b/garrison_data_pack.hpp"
#include "game/datapack/dp_b/infection_data_pack.hpp"
#include "game/datapack/dp_a/buzz_droids_data_pack.hpp"
#include "game/datapack/dp_a/corrupt_systems_data_pack.hpp"
#include "game/datapack/dp_b/dynamic_transform_data_pack.hpp"
#include "game/modes/mode_vectors.hpp"
#include "core/hook.hpp"
#include "leaf_api_aat.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_px/leaf_api_px.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_rr/leaf_api_rr.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/core/debug.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <cstring>

namespace {
// Partial layouts follow field accesses in the assigned disassembly.
struct Game_AAT { void** Vtable; std::uint8_t Pad08[0x10]; void* Registry; };
static_assert(offsetof(Game_AAT, Registry)==0x18);
struct Path_AAT {
    std::uint8_t Pad00[0x78]; std::uint32_t State; std::uint32_t FirstId; std::uint32_t SecondId;
    std::uint32_t Index; std::uint32_t TargetIndex;
    float FirstPoint[2]; float FirstDirection[2]; float SecondPoint[2]; float SecondDirection[2];
    std::uint32_t Padac; std::uint32_t Countdown; std::uint8_t Padb4[8]; std::uint8_t SpecialCollision;
};
static_assert(offsetof(Path_AAT, FirstId)==0x7c);
static_assert(offsetof(Path_AAT, SecondId)==0x80);
static_assert(offsetof(Path_AAT, FirstPoint)==0x8c);
static_assert(offsetof(Path_AAT, FirstDirection)==0x94);
static_assert(offsetof(Path_AAT, SecondPoint)==0x9c);
static_assert(offsetof(Path_AAT, SecondDirection)==0xa4);
static_assert(offsetof(Path_AAT, SpecialCollision)==0xbc);
struct Effect_AAT { void** Vtable; std::uint8_t Pad08[0x170]; std::uint8_t ResetSpace; std::uint8_t ResetGround; };
static_assert(offsetof(Effect_AAT, ResetSpace)==0x178);
static_assert(offsetof(Effect_AAT, ResetGround)==0x179);
struct Object_AAT {
    void** Vtable; std::uint8_t Pad08[0x48]; std::uint32_t Id; std::uint32_t Pad54; std::int32_t Player;
    std::uint8_t Pad5c[0x1c]; float Position[3]; std::uint8_t Pad84[0x34]; void* Planet;
    std::uint8_t Padc0[0x40]; void* Model; std::uint8_t Pad108[0x190]; void* Type;
    void* Render; std::uint8_t Pad2a8[0x88]; std::uint8_t SpaceOwner;
};
static_assert(offsetof(Object_AAT, Id)==0x50);
static_assert(offsetof(Object_AAT, Player)==0x58);
static_assert(offsetof(Object_AAT, Position)==0x78);
static_assert(offsetof(Object_AAT, Planet)==0xb8);
static_assert(offsetof(Object_AAT, Model)==0x100);
static_assert(offsetof(Object_AAT, Type)==0x298);
static_assert(offsetof(Object_AAT, Render)==0x2a0);
static_assert(offsetof(Object_AAT, SpaceOwner)==0x330);
struct PlanetFlag_AAT { std::uint8_t Pad00[0x2c8]; std::uint8_t Flag; };
static_assert(offsetof(PlanetFlag_AAT, Flag)==0x2c8);
struct EmbeddedAbility_AAT { std::uint64_t Pad00; std::uint64_t Ability; };
static_assert(offsetof(EmbeddedAbility_AAT, Ability)==8);
struct Owner_AAT { std::uint8_t Pad00[0x18]; void* Registry; };
static_assert(offsetof(Owner_AAT, Registry)==0x18);
struct DynamicPointers_AAT { void* Vtable; Object_AAT** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(DynamicPointers_AAT, Data)==8);
static_assert(offsetof(DynamicPointers_AAT, Count)==0x10);
static_assert(offsetof(DynamicPointers_AAT, Capacity)==0x14);
struct DisableModel_AAT { std::uint8_t Pad00[0x118]; game_stl::Vector<std::uint32_t> Ids; };
static_assert(offsetof(DisableModel_AAT, Ids)==0x118);
struct DisableEffect_AAT { std::uint8_t Pad00[0x180]; float Duration; std::uint8_t Pad184[0x14]; void* Attachment; };
static_assert(offsetof(DisableEffect_AAT, Duration)==0x180);
static_assert(offsetof(DisableEffect_AAT, Attachment)==0x198);
struct SurfaceRecord_AAT { std::uint64_t Pad00; std::int32_t State; std::int32_t TerrainState; };
static_assert(offsetof(SurfaceRecord_AAT, State)==8);
static_assert(offsetof(SurfaceRecord_AAT, TerrainState)==0xc);
struct TerrainCell_AAT { std::uint16_t Pad00; std::uint8_t Material; };
static_assert(offsetof(TerrainCell_AAT, Material)==2);
struct Material_AAT { std::uint8_t Pad00[0x84]; std::int32_t Surface; std::uint8_t Pad88[0x28]; };
static_assert(sizeof(Material_AAT)==0xb0);
static_assert(offsetof(Material_AAT, Surface)==0x84);
struct Terrain_AAT { std::uint8_t Pad00[0xc8]; Material_AAT* Materials; std::uint8_t Padd0[0x134]; std::int32_t WaterEnabled; };
static_assert(offsetof(Terrain_AAT, Materials)==0xc8);
static_assert(offsetof(Terrain_AAT, WaterEnabled)==0x204);

template<class F> F Slot_AAT(void* object, std::size_t index) { return reinterpret_cast<F>((*static_cast<void***>(object))[index]); }
Game_AAT* Game_AAT_Instance() { return *engine::modes::Manager_Field<Game_AAT*,0x38>(); }
void Free_Dynamic_AAT(void* data, std::uint32_t capacity) {
    if (!data) return;
    if (capacity & 0x80000000) {
        auto heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<BOOL(*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,data);
    } else reimpl::call<void>(0x140769c94,data,std::uint64_t{0});
}
}
namespace leaf {
// Original names unknown. The disabled path has no defined result; both this
// function and the final recovered camera-update callee return void.
void Notify_And_Update_Campaign_Camera_AAT(void* self) {
    if (*engine::ui::Command_Bar_At<std::uint8_t,0x140b2a993>()) return;
    const auto index=static_cast<std::int32_t>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(self),0));
    reimpl::original<void(*)(void*,std::int32_t)>(0x1403de970)(engine::ui::Command_Bar_At<void,0x140b27f60>(),index);
    Update_Campaign_Camera_Point_AAK(engine::ui::Command_Bar_At<void,0x140b27f60>());
}
REIMPL_REPLACE(0x140346a10,leaf::Notify_And_Update_Campaign_Camera_AAT);
extern "C" void* Owned_Named_Method_140346a10() noexcept {return reinterpret_cast<void*>(&leaf::Notify_And_Update_Campaign_Camera_AAT);}
void Start_Mode_And_Reset_Sound_AAT(void* self) {
    *engine::tutorial::Field<std::uint8_t>(0x41)=0;
    engine::graphics::Set_Terrain_Baked_Mode(0);
    Start_Mode_And_Refund_AAJ(self);
    Set_Enabled_Value_RW(audio::Primary_Audio_Field<void,0x0>(),1.0f);
    Set_Sound3D_Rolloff_Store(audio::Primary_Audio_Field<void,0x0>(),1.0f);
}
REIMPL_REPLACE(0x1403b7aa0,leaf::Start_Mode_And_Reset_Sound_AAT);
bool Commit_Reversed_Collision_Path_AAT(void* self,std::uint32_t mode) {
    auto* path=static_cast<Path_AAT*>(self);
    if(path->FirstId==0x3fffff || path->SecondId==0x3fffff) return false;
    void* first=collision::Find_Object_By_Id(Game_AAT_Instance()->Registry,path->FirstId);
    void* second=collision::Find_Object_By_Id(Game_AAT_Instance()->Registry,path->SecondId);
    if(!first || !second) return false;
    std::int32_t kind=4;
    if(reimpl::original<bool(*)(void*,void*)>(0x1405c8900)(first,second) &&
       reimpl::original<bool(*)(void*)>(0x1405c8890)(second)) kind=7;
    const bool result=Commit_Target_Path_AAI(self,second,first,0,kind,mode);
    const auto collisionKind=Classify_Movement_Collision_PU(first,nullptr);
    path->SpecialCollision=((collisionKind-4)&0xfffffff3)==0 && collisionKind!=12;
    return result;
}
REIMPL_REPLACE(0x140683140,leaf::Commit_Reversed_Collision_Path_AAT);
bool Build_Offset_Collision_Path_AAT(void* self) {
    auto* path=static_cast<Path_AAT*>(self);
    if(path->FirstId==0x3fffff || path->SecondId==0x3fffff) return false;
    void* first=collision::Find_Object_By_Id(Game_AAT_Instance()->Registry,path->FirstId);
    void* second=collision::Find_Object_By_Id(Game_AAT_Instance()->Registry,path->SecondId);
    if(!first || !second || !Commit_Target_Path_AAI(self,first,second,1,4,0)) return false;
    float bounds[8]; collision::Initialize_Collision_Bounds(bounds);
    std::uint32_t kind;
    Build_Collision_Path_Bounds_PX(second,bounds,&kind);
    const float x=bounds[0],y=bounds[1];
    float width=collision::Collision_Object_Width(second);
    width=width+collision::Collision_Object_Width(first);
    float corner[3]; auto* lower=static_cast<float*>(Box_Lower_Corner(bounds,corner));
    const float firstY=y*width+lower[1], firstX=x*width+lower[0];
    float nx=x,ny=y;
    float length=foundation::Square_Root(y*y+x*x);
    if(static_cast<double>(length)>0.0) { const float scale=1.0f/length; nx=nx*scale;ny=ny*scale; }
    path->FirstDirection[0]=nx; path->FirstDirection[1]=ny;
    path->FirstPoint[0]=firstX; path->FirstPoint[1]=firstY;
    auto* upper=Transform_Scale_Offset_LS_Entry(bounds,corner);
    const float secondY=upper[1]-y*width,secondX=upper[0]-x*width;
    nx=x;ny=y;
    length=foundation::Square_Root(y*y+x*x);
    if(static_cast<double>(length)>0.0) { const float scale=1.0f/length; nx=nx*scale;ny=ny*scale; }
    path->SecondPoint[0]=secondX;path->SecondPoint[1]=secondY;
    path->SecondDirection[0]=nx;path->SecondDirection[1]=ny;
    return true;
}
REIMPL_REPLACE(0x140682e80,leaf::Build_Offset_Collision_Path_AAT);
bool Apply_Planet_Owner_Reset_AAT(void* self,void* source,void* target) {
    auto* effect=static_cast<Effect_AAT*>(self);auto* object=static_cast<Object_AAT*>(target);
    // signature from call site 0x1406ef886: rcx receiver, entry rdx/r8
    // remain defined; AL is tested. No floating-point argument is defined.
    if(!Slot_AAT<bool(*)(void*,void*,void*)>(self,5)(self,source,target)) return false;
    // signature from call site 0x1406ef89c: rcx object, edx=3, rax read.
    void* behavior=Slot_AAT<void*(*)(void*,std::uint32_t)>(target,2)(target,3);
    void* planet=object->Planet;
    if(!behavior || !planet) return false;
    if(effect->ResetSpace==1) {
        object->SpaceOwner=static_cast<std::uint8_t>(static_cast<Object_AAT*>(source)->Player);
        Process_Owner_Pending_RW(behavior,target);
        Update_Production_Owner_VX(behavior,target,0,nullptr);
    }
    if(effect->ResetGround==1) Trim_Contained_Units_To_Level_AAK(planet,0,target,static_cast<Object_AAT*>(source)->Player);
    if(effect->ResetSpace==1 || effect->ResetGround==1) Apply_Effect_To_Two_Objects_CG(self,source,target);
    return true;
}
REIMPL_REPLACE(0x1406ef860,leaf::Apply_Planet_Owner_Reset_AAT);
void Detach_All_Flagged_Object_Abilities_AAT(void* self) {
    Set_Command_UI_Mode_AAJ(engine::ui::Command_Bar_At<void,0x140b27f60>(),1);
    auto* owner=static_cast<Owner_AAT*>(self);
    if(!owner->Registry) return;
    float point[3]={0.0f,0.0f,0.0f};
    auto* objects=static_cast<DynamicPointers_AAT*>(Filter_Objects_KX(owner->Registry,3,-1,-1,point,0.0f,0x7fffffff,-1));
    if(!objects) return;
    for(std::int32_t i=0;i<objects->Count;++i) {
        auto* object=objects->Data[i];
        if(object && object->Planet && static_cast<PlanetFlag_AAT*>(object->Planet)->Flag && object->Model)
            Detach_Object_Abilities_NM(&static_cast<EmbeddedAbility_AAT*>(object->Model)->Ability);
    }
    Set_Player_Relations_SP(::players::Primary_Field<void>());
}
REIMPL_REPLACE(0x1404b2c70,leaf::Detach_All_Flagged_Object_Abilities_AAT);
std::uint32_t Disable_And_Record_Targets_AAT(void* self,void* source,float radius) {
    DynamicPointers_AAT objects{reimpl::at<void>(0x140800488),nullptr,0,0x80000000};
    bool result=Collect_Unlisted_Second_MD(self,source,radius,&objects);
    auto* allocation=objects.Data;
    auto* object=static_cast<Object_AAT*>(source);
    if(!result || !object->Model) result=false;
    else {
        auto* effect=static_cast<DisableEffect_AAT*>(self);
        const auto duration=static_cast<std::uint32_t>(static_cast<std::int32_t>(effect->Duration*30.0f));
        const std::int32_t count=objects.Count;
        auto* model=static_cast<DisableModel_AAT*>(object->Model);
        for(std::int32_t i=0;i<count;++i) {
            auto* target=objects.Data[i];if(!target) continue;
            // signature from call site 0x140712237: rcx target, edx=0x38; rax read.
            void* behavior=Slot_AAT<void*(*)(void*,std::uint32_t)>(target,2)(target,0x38);
            if(behavior) Begin_Behavior_Disable_AAI(behavior,duration,effect->Attachment);
            const auto id=target->Id;
            if(model->Ids.Last==model->Ids.End) Insert_Dword_Reallocate_TA(&model->Ids,model->Ids.Last,&id);
            else { *model->Ids.Last=id;++model->Ids.Last; }
        }
        result=true;
    }
    Free_Dynamic_AAT(allocation,objects.Capacity);
    return result?1u:0u;
}
REIMPL_REPLACE(0x140712190,leaf::Disable_And_Record_Targets_AAT);
void Update_Object_Surface_State_AAT(void* self,void* target,float progress) {
    if(!target) return;
    auto* object=static_cast<Object_AAT*>(target);float position[3];std::memcpy(position,object->Position,sizeof position);
    void* terrain=nullptr;auto* game=Game_AAT_Instance();
    if(game) {
        // GameModeClass slot 32: implementations 0x1403b81a0 and
        // 0x1404b2070 read only rcx and return their scene pointer.
        void* scene=Slot_AAT<void*(*)(void*)>(game,32)(game);
        if(scene) {
            // signature from call site 0x1405efec4: rcx scene only; rax read.
            void* renderer=Slot_AAT<void*(*)(void*)>(scene,15)(scene);
            terrain=engine::graphics::Scene_Root<void*>(renderer);
        }
    }
    std::int32_t base=0,state=0;
    if(terrain) {
        auto* cell=static_cast<TerrainCell_AAT*>(Heightmap_Cell_At_Position_CB(terrain,position));
        const float ground=Terrain_Bilinear_Height_CE(terrain,position[0],position[1]);
        const float height=Query_Terrain_Height_KU(terrain,position);
        auto* map=static_cast<Terrain_AAT*>(terrain);
        if(map->WaterEnabled!=0 && height-0.5f>ground) base=static_cast<std::int32_t>(Get_Indexed_Table_Value_SB(terrain));
        else base=map->Materials[cell->Material].Surface;
        state=base;
        if(object->Render && ::leaf::Target48_Flag30_Or_True_J_Entry(object->Render) && base!=12) state=17;
    }
    Change_Record_Sound_XW(self,target,state);
    Update_State_Effects_AAF(self,target,static_cast<std::uint32_t>(base));
    auto* record=static_cast<SurfaceRecord_AAT*>(self);record->TerrainState=base;
    if(*player_profile::Field<std::int32_t>(&PlayerProfileClass::GraphicsDetail)!=0 && state!=-1) {
        Update_Object_Ribbons_AAG(self,target,state);Update_Surface_Effect_AAA(self,target,progress,state);
    }
    record->State=state;
}
REIMPL_REPLACE(0x1405efe50,leaf::Update_Object_Surface_State_AAT);
}

namespace {
struct LuaArguments_AAT { std::uint8_t Pad00[0x10]; void** First; void** Last; };
static_assert(offsetof(LuaArguments_AAT, First)==0x10);
static_assert(offsetof(LuaArguments_AAT, Last)==0x18);
struct LuaType_AAT { void* Name; LuaType_AAT* Base; };
static_assert(offsetof(LuaType_AAT, Base)==8);
struct LuaString_AAT { void* Vtable; std::uint64_t RefCount; game_stl::String Text; };
static_assert(offsetof(LuaString_AAT, Text)==0x10);
struct TypeName_AAT { std::uint8_t Pad00[0xf8]; game_stl::String Name; };
static_assert(offsetof(TypeName_AAT, Name)==0xf8);
struct TypeRecord_AAT {
    std::uint64_t Vtable; std::uint32_t Kind; std::uint8_t Pad0c[0x5c]; std::uint8_t Enabled;
    std::uint8_t Pad69[0x83]; std::uint32_t FirstIndex; std::uint32_t SecondIndex; std::uint32_t Padf4;
    game_stl::String Name; std::uint32_t NameIndex; std::uint32_t Category;
    std::uint8_t Pad120[0x40]; game_stl::String ScriptName;
    std::uint8_t Pad180[0x14bc]; std::uint32_t Flags;
    std::uint8_t Pad1640[0x498]; game_stl::String CachedScript; void* Script;
    std::uint8_t Pad1b00[0x328]; char* OwnedText; std::uint64_t SavedTextValue;
};
static_assert(offsetof(TypeRecord_AAT, Kind)==8);
static_assert(offsetof(TypeRecord_AAT, Enabled)==0x68);
static_assert(offsetof(TypeRecord_AAT, FirstIndex)==0xec);
static_assert(offsetof(TypeRecord_AAT, SecondIndex)==0xf0);
static_assert(offsetof(TypeRecord_AAT, Name)==0xf8);
static_assert(offsetof(TypeRecord_AAT, NameIndex)==0x118);
static_assert(offsetof(TypeRecord_AAT, Category)==0x11c);
static_assert(offsetof(TypeRecord_AAT, ScriptName)==0x160);
static_assert(offsetof(TypeRecord_AAT, Flags)==0x163c);
static_assert(offsetof(TypeRecord_AAT, CachedScript)==0x1ad8);
static_assert(offsetof(TypeRecord_AAT, Script)==0x1af8);
static_assert(offsetof(TypeRecord_AAT, OwnedText)==0x1e28);
static_assert(offsetof(TypeRecord_AAT, SavedTextValue)==0x1e30);
struct Listener_AAT { void* Vtable; std::uint64_t Link; };
struct PlanetBehavior_AAT { void* Vtable; void* RefVtable; std::uint64_t RefData; Listener_AAT Listener; Object_AAT* Object; };
static_assert(offsetof(PlanetBehavior_AAT, RefVtable)==8);
static_assert(offsetof(PlanetBehavior_AAT, Listener)==0x18);
static_assert(offsetof(PlanetBehavior_AAT, Object)==0x28);
struct PlanetEntry_AAT { void* Object; std::uint8_t Pad08[0x10]; };
static_assert(sizeof(PlanetEntry_AAT)==0x18);
struct Highlight_AAT { void* Line; void* Scene; void* Model; std::uint8_t Registered; std::uint8_t Pad19[7]; };
static_assert(offsetof(Highlight_AAT, Scene)==8);
static_assert(offsetof(Highlight_AAT, Model)==0x10);
struct HighlightEntry_AAT { Highlight_AAT* Value; std::uint64_t Extra; };
static_assert(sizeof(HighlightEntry_AAT)==0x10);
struct PlanetCollections_AAT {
    std::uint8_t Pad00[0x320]; game_stl::Vector<PlanetEntry_AAT> Entries;
    game_stl::Vector<HighlightEntry_AAT> Highlights;
};
static_assert(offsetof(PlanetCollections_AAT, Entries)==0x320);
static_assert(offsetof(PlanetCollections_AAT, Highlights)==0x338);
struct ModeState_AAT { std::uint8_t Pad00[0x88]; std::int32_t Active; };
static_assert(offsetof(ModeState_AAT, Active)==0x88);
struct PlayerId_AAT { std::uint8_t Pad00[0x4c]; std::int32_t Id; };
static_assert(offsetof(PlayerId_AAT, Id)==0x4c);
struct KeyRecord_AAT { std::uint8_t Bytes[0x20]; };
struct PendingNode_AAT { PendingNode_AAT* Next; PendingNode_AAT* Prev; std::uint8_t Enabled; std::uint8_t Pad11[3]; std::int32_t Expiration; std::uint32_t Hash; std::uint32_t Pad1c; KeyRecord_AAT Key; };
static_assert(sizeof(PendingNode_AAT)==0x40);
static_assert(offsetof(PendingNode_AAT, Enabled)==0x10);
static_assert(offsetof(PendingNode_AAT, Expiration)==0x14);
static_assert(offsetof(PendingNode_AAT, Hash)==0x18);
static_assert(offsetof(PendingNode_AAT, Key)==0x20);
struct PendingOwner_AAT { std::uint8_t Pad00[0x218]; PendingNode_AAT* Head; std::uint64_t Count; };
static_assert(offsetof(PendingOwner_AAT, Head)==0x218);
static_assert(offsetof(PendingOwner_AAT, Count)==0x220);
std::int32_t Player_Count_AAT() { return static_cast<std::int32_t>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3); }
}
namespace leaf {
std::uintptr_t Add_Planet_Highlight_AAT(void*,void* script,void* arguments) {
    auto* args=static_cast<LuaArguments_AAT*>(arguments);
    const auto count=args->Last-args->First;
    if(count!=2) { Script_Error_VR(script,"Add_Planet_Highlight -- invalid number of parameters.  Expected 2, got %d.",count);return 0; }
    void* planet=args->First[0];
    // signature from call site 0x1406a6999: rcx value, pointer rax read.
    auto isType=[](void* value,std::uintptr_t type) {
        if(!value)return false;
        auto* info=Slot_AAT<LuaType_AAT*(*)(void*)>(value,4)(value);
        for(;info;info=info->Base) if(engine::lua::Type_Matches(info,type))return true;
        return false;
    };
    if(!isType(planet,0x140a43b18)) { Script_Error_VR(script,"Add_Planet_Highlight -- invalid type for parameter 1.  Expected game object.");return 0; }
    // signature from call site 0x1406a69e2: rcx planet, return unused (AddRef).
    Slot_AAT<void(*)(void*)>(planet,0)(planet);
    void* text=args->First[1];
    // signature from call site 0x1406a69fa: rcx value, pointer rax read.
    if(!isType(text,0x140a157d0)) Script_Error_VR(script,"Add_Planet_Highlight -- invalid type for parameter 2.  Expected string.");
    else {
        // signature from call site 0x1406a6a53: rcx text, return unused (AddRef).
        Slot_AAT<void(*)(void*)>(text,0)(text);
        auto* object=static_cast<Object_AAT*>(::engine::lua::Wrapped_Object_Value<void*>(planet));
        const auto* name=static_cast<TypeName_AAT*>(object->Type);
        Flash_Command_Component_AAJ(engine::ui::Command_Bar_At<void,0x140b27f60>(),name->Name.c_str(),3,0xffffffff,static_cast<LuaString_AAT*>(text)->Text.c_str(),1,0);
        // signature from call site 0x1406a6aae: rcx text, return unused (Release).
        Slot_AAT<void(*)(void*)>(text,1)(text);
    }
    // signature from call site 0x1406a6a33: rcx planet, return unused (Release).
    Slot_AAT<void(*)(void*)>(planet,1)(planet);
    return 0;
}
REIMPL_REPLACE(0x1406a6940,leaf::Add_Planet_Highlight_AAT);
void Reparse_Type_Preserving_Identity_AAT(void* cursor,void* source,void* destination) {
    auto* from=static_cast<TypeRecord_AAT*>(source);auto* type=static_cast<TypeRecord_AAT*>(destination);
    if(!from || !type || !cursor || !from->Enabled)return;
    const auto first=type->FirstIndex,second=type->SecondIndex;
    game_stl::String name;Copy_String_Construct(&name,&type->Name);
    const auto category=type->Category;
    game_stl::String script;Copy_String_Construct(&script,&type->ScriptName);
    const auto flags=type->Flags;const auto saved=type->SavedTextValue;
    game_stl::String text;game_stl::Construct_Empty(&text);
    Assign_String_TA(&text,type->OwnedText,std::strlen(type->OwnedText));
    const auto nameIndex=type->NameIndex,kind=type->Kind;
    type->CachedScript.Size=0;
    const_cast<char*>(type->CachedScript.c_str())[0]=0;
    Reload_Type_Script_AAC(type,0);Assign_Object_Type_ZS(type,source);
    if(type->Script) {
        // signature from call site 0x140376de4: rcx script, return unused.
        Slot_AAT<void(*)(void*)>(type->Script,1)(type->Script);type->Script=nullptr;
    }
    type->FirstIndex=first;type->SecondIndex=second;
    Assign_String_TA(&type->Name,name.c_str(),name.Size);
    type->Category=category;Assign_String_TA(&type->ScriptName,script.c_str(),script.Size);
    type->SavedTextValue=saved;type->NameIndex=nameIndex;
    Assign_Registered_Owned_Cstr_CC(&type->OwnedText,reinterpret_cast<const std::string*>(&text));
    type->Flags=flags;type->Kind=kind;
    Parse_Object_Type_Entry_VM(type,cursor,1);Postprocess_Object_Type_AAJ(type);type->Enabled=1;
    game_stl::Tidy(&text);
    if(script.Capacity>=16)game_stl::Deallocate_Bytes(script.Pointer,script.Capacity+1);
    if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
}
REIMPL_REPLACE(0x140376cc0,leaf::Reparse_Type_Preserving_Identity_AAT);
void Destroy_Planetary_Behavior_AAT(void* self) {
    auto* behavior=static_cast<PlanetBehavior_AAT*>(self);
    behaviors::Install_Planetary_Dispatch(behavior);
    if(behavior->Object) {
        void* planet=behavior->Object->Planet;
        if(planet) {
            Remove_All_Contained_AAJ(planet,behavior->Object);
            Process_Pending_Objects_BU(planet,behavior->Object);
            auto* collections=static_cast<PlanetCollections_AAT*>(behavior->Object->Planet);
            if(collections->Entries.First!=collections->Entries.Last) {
                for(std::uint32_t i=0;i<static_cast<std::uint64_t>(collections->Entries.Last-collections->Entries.First);++i)
                    if(collections->Entries.First[i].Object)collections->Entries.First[i].Object=nullptr;
                collections->Entries.Last=collections->Entries.First;
            }
            auto* highlights=static_cast<PlanetCollections_AAT*>(behavior->Object->Planet);
            if(highlights->Highlights.First!=highlights->Highlights.Last) {
                for(auto* entry=highlights->Highlights.First;entry!=highlights->Highlights.Last;++entry) {
                    auto* value=entry->Value;if(!value)continue;
                    if(value->Model && value->Scene) {
                        // signature from call site 0x1403f3482: rcx scene, rdx model, return unused.
                        Slot_AAT<void(*)(void*,void*)>(value->Scene,6)(value->Scene,value->Model);
                    }
                    if(value->Model) {
                        // signature from call site 0x1403f3491: rcx model, return unused.
                        Slot_AAT<void(*)(void*)>(value->Model,1)(value->Model);value->Model=nullptr;
                    }
                    value->Scene=nullptr;
                    if(entry->Value)Delete_Line_Holder_PG(entry->Value,1);
                    entry->Value=nullptr;
                }
                highlights->Highlights.Last=highlights->Highlights.First;
            }
        }
        // The signal-generator singleton does not access the incoming registers.
        auto* object=behavior->Object;
        struct SignalObject { std::uint8_t Pad00[0x38]; std::uint64_t Signal; };
        static_assert(offsetof(SignalObject, Signal)==0x38);
        void* signal=object?&reinterpret_cast<SignalObject*>(object)->Signal:nullptr;
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),signal,&behavior->Listener,14);
    }
    // Qualified base destruction: the original tail-jumps to BehaviorClass's destructor.
    static_cast<BehaviorClass*>(self)->BehaviorClass::~BehaviorClass();
}
REIMPL_REPLACE(0x1403f3340,leaf::Destroy_Planetary_Behavior_AAT);
bool Begin_Single_Peer_Collision_Path_AAT(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* path=static_cast<Path_AAT*>(self);
    if(!path->Countdown)path->Countdown=30;
    if(Check_Object_Pair_WH(self,pass_rdx,pass_r8,pass_r9))return true;
    if(path->FirstId==0x3fffff || path->SecondId==0x3fffff) {path->State=0;return true;}
    auto* first=static_cast<Object_AAT*>(collision::Find_Object_By_Id(Game_AAT_Instance()->Registry,path->FirstId));
    auto* second=static_cast<Object_AAT*>(collision::Find_Object_By_Id(Game_AAT_Instance()->Registry,path->SecondId));
    if(!first || !second){path->State=0;return true;}
    reimpl::original<void(*)(void*)>(0x14067f080)(self);path->Index=0;
    const float speed=collision::Collision_Type_Speed(second->Type,second);
    std::memcpy(&path->TargetIndex,&speed,sizeof speed);
    auto* game=Game_AAT_Instance();
    // GameModeClass slot 70, Unknown_Slot_70, declared in game_interfaces.hpp.
    void* system=Slot_AAT<void*(*)(void*)>(game,70)(game);
    if(!system)return true;
    game_stl::Vector<void*> peers{nullptr,nullptr,nullptr};Collect_Collision_Peers_UU(system,first,&peers);
    bool result=true;
    if(peers.Last-peers.First==1) {
        // signature from call sites 0x14068202c/203b: rcx object, edx=1; rax read.
        void* a=Slot_AAT<void*(*)(void*,std::uint32_t)>(first,2)(first,1);
        void* b=Slot_AAT<void*(*)(void*,std::uint32_t)>(second,2)(second,1);
        if(a && b) {
            float eulerA[4],eulerB[4],difference[4];
            // signature from call sites 0x140682063/2078: rcx interface, rdx out,
            // r8d=0; r9 is the vtable scratch. Each local occupies 0x10 bytes.
            Slot_AAT<void(*)(void*,float*,std::uint32_t)>(a,63)(a,eulerA,0);
            Slot_AAT<void(*)(void*,float*,std::uint32_t)>(b,63)(b,eulerB,0);
            Subtract_Euler_Once_CE(eulerA,difference,eulerB);
            const auto angle=static_cast<float>(foundation::Absolute(static_cast<double>(difference[2])));
            if(Commit_Target_Path_AAI(self,first,second,angle<90.0f,4,0)){path->State=16;result=false;}
        }
    }
    if(peers.First)game_stl::Deallocate_Bytes(peers.First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(peers.End)-reinterpret_cast<std::uintptr_t>(peers.First))&~std::uint64_t{7});
    return result;
}
REIMPL_REPLACE(0x140681ef0,leaf::Begin_Single_Peer_Collision_Path_AAT);
void Prepare_Tactical_Player_Records_AAT(void* self) {
    // signature from call site 0x14035d54f: rcx self; eax tested (GameMode slot 28).
    const auto mode=Slot_AAT<std::uint32_t(*)(void*)>(self,28)(self);
    if(mode!=1 && mode!=2)return;
    // signature from call sites 0x14035d569/557a: rcx self, rax read.
    if(Slot_AAT<void*(*)(void*)>(self,61)(self)) {
        auto* state=static_cast<ModeState_AAT*>(Slot_AAT<void*(*)(void*)>(self,61)(self));
        if(state->Active) { Change_Mode_Disable_Count_ZR(engine::ui::Command_Bar_At<void,0x140b27f60>(),0);++*engine::ui::Input_Disable_Count_Field<std::int32_t>(); }
    }
    if(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),self)) {
        const float half=0.5f;
        for(std::int32_t i=0;i<Player_Count_AAT();++i) {
            void* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i);
            if(!player)continue;
            // signature from call site 0x14035d650: rcx self, edx player id;
            // r8 is the vtable scratch; rax read (GameMode slot 68).
            auto* record=static_cast<PendingOwner_AAT*>(Slot_AAT<void*(*)(void*,std::int32_t)>(self,68)(self,static_cast<PlayerId_AAT*>(player)->Id));
            const float timeout=(-1.0f);
            KeyRecord_AAT original;void* key=Init_Key_Record_Mask_3fffff_Entry(&original);
            std::int32_t expiration=0;
            if(timeout>0.0f) {const auto now=Get_Registry_Value10();const float rate=Get_Global_Count_As_Float_RV();expiration=now+static_cast<std::int32_t>(static_cast<std::int64_t>(rate*timeout+half));}
            else if(timeout==(-0x1p+0f))expiration=-1;
            KeyRecord_AAT copy;Copy_Object_Key_Record_Entry(&copy,key);
            const auto hash=crc32_bytes_Entry("",0,0);
            auto* head=record->Head;
            if(record->Count==0x3ffffffffffffff)reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x1408182b0));
            auto* node=static_cast<PendingNode_AAT*>(game_stl::Game_New(0x40));
            node->Enabled=1;node->Expiration=expiration;node->Hash=hash;
            Copy_Object_Key_Record_Entry(&node->Key,&copy);++record->Count;
            auto* previous=head->Prev;node->Prev=previous;node->Next=head;head->Prev=node;previous->Next=node;
            Clear_Object_Key_Record(&copy);Clear_Object_Key_Record(&original);
        }
    }
    // signature from call site 0x14035d763: rcx self, return unused, slot 59.
    Slot_AAT<void(*)(void*)>(self,59)(self);
    if(!foundation::load_flag()) {
        // signature from call site 0x14035d778: rcx self, return unused, slot 4.
        Slot_AAT<void(*)(void*)>(self,4)(self);
        if(!leaf_c::Kind_Is_1_2_Or_4(reinterpret_cast<leaf_c::Kind18Object*>(engine::modes::Manager_Field<void,0x0>())))Update_Battle_Camera_AAI(engine::camera::Motion_Field<void,0x0>());
        else Start_Battle_Camera_ZZ(engine::camera::Motion_Field<void,0x0>(),self);
    }
}
REIMPL_REPLACE(0x14035d540,leaf::Prepare_Tactical_Player_Records_AAT);
}

namespace {
// LandModeClass/SpaceModeClass layouts, from 0x1403b81b0/0x1404d7820.
struct Mode_AAT {
    void* Vtable;std::uint8_t Pad08[0x88];void* Camera;std::uint64_t Pad98;
    std::uint64_t Story;std::uint8_t Pada8[0x18c];float CameraSetting;
    std::uint8_t Pad238[0xe8];void* SimpleScene;void* Scene;void* TacticalCamera;
    std::uint8_t Pad338[0x48];void* System380;void* System388;void* System390;void* System398;
    std::uint8_t Pad3a0[0x20];std::uint64_t SpaceState;
    std::uint8_t Pad3c8[0x48];std::uint64_t LandState;float Center[3];float Extents[3];
};
static_assert(offsetof(Mode_AAT, Camera)==0x90);
static_assert(offsetof(Mode_AAT, Story)==0xa0);
static_assert(offsetof(Mode_AAT, CameraSetting)==0x234);
static_assert(offsetof(Mode_AAT, SimpleScene)==0x320);
static_assert(offsetof(Mode_AAT, Scene)==0x328);
static_assert(offsetof(Mode_AAT, TacticalCamera)==0x330);
static_assert(offsetof(Mode_AAT, System380)==0x380);
static_assert(offsetof(Mode_AAT, System388)==0x388);
static_assert(offsetof(Mode_AAT, System390)==0x390);
static_assert(offsetof(Mode_AAT, System398)==0x398);
static_assert(offsetof(Mode_AAT, SpaceState)==0x3c0);
static_assert(offsetof(Mode_AAT, LandState)==0x410);
static_assert(offsetof(Mode_AAT, Center)==0x418);
static_assert(offsetof(Mode_AAT, Extents)==0x424);
struct CameraSettings_AAT {std::uint8_t Pad00[0x148];void* Settings;};
static_assert(offsetof(CameraSettings_AAT, Settings)==0x148);
struct PlayerState_AAT {std::uint8_t Pad00[0x454];std::uint32_t State;};
static_assert(offsetof(PlayerState_AAT, State)==0x454);
void Assign_Reference_AAT(void*& field,void* value) {
    // signature from call sites 0x1404d7923/7938, 0x1403b82c0/82d5:
    // rcx receiver, slots 1/0 Release/AddRef; return unused.
    if(field==value)return;
    if(field)Slot_AAT<void(*)(void*)>(field,1)(field);
    field=value;
    if(value)Slot_AAT<void(*)(void*)>(value,0)(value);
}
void* Construct_Original_AAT(std::uint64_t bytes,std::uintptr_t ctor) {
    void* allocation=game_stl::Game_New(bytes);
    return allocation?reimpl::original<void*(*)(void*)>(ctor)(allocation):nullptr;
}
void Start_Mode_Story_AAT(Mode_AAT* mode,bool land) {
    if(leaf_c::Kind_Is_1_2_Or_4(reinterpret_cast<leaf_c::Kind18Object*>(engine::modes::Manager_Field<void,0x0>())) ||
       *engine::modes::Manager_Field<std::uint8_t,0xb0>() || *events::Scheduled_Field<std::uint8_t,0xbe>())return;
    auto* game=Game_AAT_Instance();
    struct StoryMode {std::uint8_t Pad00[0xa0];std::uint64_t Story;};
    static_assert(offsetof(StoryMode, Story)==0xa0);
    if(game) {
        void* story=&reinterpret_cast<StoryMode*>(game)->Story;
        if(story) {
            if(land)leaf_fh::Start_Land_Battle_Story(story,&mode->Story);
            else leaf_fh::Start_Space_Battle_Story(story,&mode->Story);
        }
    }
    auto* filename=engine::tutorial::Field<game_stl::String>(0x1f8);
    if(filename->Size) {
        leaf::Load_Story_XML_AAG(&mode->Story,filename,leaf::Current_Pointer(::players::Primary_Field<void>()));
        filename->Size=0;const_cast<char*>(filename->c_str())[0]=0;
    }
}
void Reset_Player_States_AAT() {
    for(std::int32_t i=0;i<Player_Count_AAT();++i) {
        auto* player=static_cast<PlayerState_AAT*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i));
        if(player){player->State=0;leaf::Clear_State_Value_SF(player);}
    }
}
void Install_Mode_Camera_AAT(Mode_AAT* mode,bool land) {
    struct Initialize {Mode_AAT* Mode;bool Land;};Initialize context{mode,land};
    // Keep the old pointer until preparation and reference replacement succeed.
    // Apply still mutates the real render camera and mode fields before publication.
    mode->TacticalCamera=engine::camera::Replace_Tactical_Controller(mode->TacticalCamera,+[](void* candidate,void* raw){
        auto& init=*static_cast<Initialize*>(raw);
        static_cast<CameraSettings_AAT*>(candidate)->Settings=engine::camera::Tactical_Settings(init.Land?engine::camera::Tactical_Kind::Land:engine::camera::Tactical_Kind::Space);
        leaf::Apply_Tactical_Camera_RP(candidate,init.Mode->Camera);
        leaf::Select_Camera_Limits_CB(candidate,*engine::config::Game_Constants_Offset<std::uint8_t>(init.Land?0x49:0x48),1);
    },&context);
}
// Locomotor and owner's fields used by the launch state machine.
struct LaunchState_AAT {std::uint8_t Pad00[0x48];std::int32_t State;std::uint8_t Pad4c[0x1a4];void* Queue;};
static_assert(offsetof(LaunchState_AAT, State)==0x48);
static_assert(offsetof(LaunchState_AAT, Queue)==0x1f0);
struct LaunchLink_AAT {std::uint8_t Pad00[0xa8];LaunchState_AAT* State;std::uint8_t Padb0[0x60];void* Formation;};
static_assert(offsetof(LaunchLink_AAT, State)==0xa8);
static_assert(offsetof(LaunchLink_AAT, Formation)==0x110);
struct LaunchObject_AAT {std::uint8_t Pad00[0x84];float Euler[3];std::uint8_t Pad90[0x18];LaunchState_AAT* State;std::uint8_t Padb0[0x1e8];void* Type;std::uint8_t Pad2a0[0x10];LaunchLink_AAT* Link;};
static_assert(offsetof(LaunchObject_AAT, Euler)==0x84);
static_assert(offsetof(LaunchObject_AAT, State)==0xa8);
static_assert(offsetof(LaunchObject_AAT, Type)==0x298);
static_assert(offsetof(LaunchObject_AAT, Link)==0x2b0);
struct LaunchBehavior_AAT {void* Vtable;std::uint8_t Pad08[0x20];LaunchObject_AAT* Object;};
static_assert(offsetof(LaunchBehavior_AAT, Object)==0x28);
struct FormationFlags_AAT {std::uint8_t Pad00[0xbc];std::uint8_t Active;std::uint8_t Pending;};
static_assert(offsetof(FormationFlags_AAT, Active)==0xbc);
static_assert(offsetof(FormationFlags_AAT, Pending)==0xbd);
}
namespace leaf {
bool Initialize_Space_Mode_AAT(void* self,std::int32_t mode,std::int32_t tactical) {
    auto* owner=static_cast<Mode_AAT*>(self);Start_Mode_Story_AAT(owner,false);
    void* sceneMemory=game_stl::Game_New(0x140);
    Assign_Reference_AAT(owner->Scene,sceneMemory?Construct_Rts_Scene_US(sceneMemory):nullptr);
    Assign_Reference_AAT(owner->SimpleScene,engine::graphics::Create_Simple_Game_Scene());
    Initialize_Mode_Managers_XU(self,mode,tactical);
    float offset[3]={-60.0f,0.0f,0.0f};Translate_Camera_Local_BT(owner->Camera,offset);
    Set_Interval_Ratio_And_Refresh(owner->Camera,-0.25f,0.25f,0.1875f,-0.1875f,10.0f,10000.0f);
    Set_Transform_Tail(owner->Camera,0.0f,1.0f,1.0f,0.0f);
    Install_Mode_Camera_AAT(owner,false);Apply_Tactical_Camera_RP(owner->TacticalCamera,owner->Camera);
    owner->System380=engine::modes::Replace_Movement_System(owner->System380,static_cast<std::uint32_t>(tactical));
    void* system=engine::modes::fighter_cells::Get();Initialize_Object_Grids_TC(system,self);
    owner->System388=engine::modes::tracking::Replace(owner->System388);
    float bounds[6];
    // signature from call site 0x1404d7b52: rcx self, rdx 0x18-byte bounds;
    // return unused. The last call clobbered volatile xmm registers.
    Slot_AAT<void(*)(void*,float*)>(self,63)(self,bounds);
    if(bounds[0]!=0.0f || bounds[1]!=0.0f || bounds[2]!=0.0f || bounds[3]!=0.0f || bounds[4]!=0.0f || bounds[5]!=0.0f) {
        owner->SpaceState=0;owner->CameraSetting=*engine::config::Game_Constants_Field<float,0x15c0>();
        engine::graphics::Laser_Beam_Alternate()=0;Reset_Player_States_AAT();
    }
    return true;
}
REIMPL_REPLACE(0x1404d7820,leaf::Initialize_Space_Mode_AAT);
bool Initialize_Land_Mode_AAT(void* self,std::int32_t mode,std::int32_t tactical) {
    auto* owner=static_cast<Mode_AAT*>(self);Start_Mode_Story_AAT(owner,true);
    Assign_Reference_AAT(owner->Scene,Construct_Original_AAT(0x140,0x140272100));
    Initialize_Mode_Managers_XU(self,mode,tactical);
    float offset[3]={-60.0f,0.0f,0.0f};Translate_Camera_Local_BT(owner->Camera,offset);
    Set_Interval_Ratio_And_Refresh(owner->Camera,-0.25f,0.25f,0.1875f,-0.1875f,20.0f,7000.0f);
    Set_Transform_Tail(owner->Camera,0.0f,1.0f,1.0f,0.0f);
    Install_Mode_Camera_AAT(owner,true);
    // signature from call site 0x1403b842d: rcx self, return unused, slot 26.
    Slot_AAT<void(*)(void*)>(self,26)(self);
    owner->System388=engine::modes::Replace_Movement_System(owner->System388,static_cast<std::uint32_t>(tactical));
    owner->System390=Construct_Original_AAT(0xe8,0x1405045e0);
    owner->System398=engine::modes::tracking::Replace(owner->System398);owner->LandState=0;
    Set_Weather_Source_ZT(static_cast<void*>(&engine::graphics::Weather_System()),owner->Scene);
    owner->CameraSetting=*engine::config::Game_Constants_Field<float,0x15c4>();
    float bounds[6];
    // signature from call site 0x1403b84db: rcx self, rdx 0x18-byte bounds;
    // xmm0 is already stored in CameraSetting, so rdx is the argument.
    Slot_AAT<void(*)(void*,float*)>(self,63)(self,bounds);
    const float minX=(bounds[0]-bounds[3])+400.0f,maxX=(bounds[3]+bounds[0])-400.0f;
    const float minY=(bounds[1]-bounds[4])+400.0f,maxY=(bounds[4]+bounds[1])-400.0f;
    const float minZ=bounds[2]-bounds[5],maxZ=bounds[5]+bounds[2];
    owner->Center[0]=(minX+maxX)*0.5f;owner->Extents[0]=std::fabs(maxX-minX);
    owner->Center[2]=(maxZ+minZ)*0.5f;owner->Extents[1]=std::fabs(maxY-minY);
    owner->Center[1]=(minY+maxY)*0.5f;owner->Extents[2]=std::fabs(maxZ-minZ);
    owner->Extents[0]=owner->Extents[0]*0.5f;owner->Extents[2]=owner->Extents[2]*0.5f;owner->Extents[1]=owner->Extents[1]*0.5f;
    engine::graphics::Laser_Beam_Alternate()=1;Reset_Player_States_AAT();return true;
}
REIMPL_REPLACE(0x1403b81b0,leaf::Initialize_Land_Mode_AAT);
std::uint32_t Update_Launch_State_AAT(void* self,void* object,std::uint32_t frame) {
    auto* behavior=static_cast<LaunchBehavior_AAT*>(self);auto* state=behavior->Object->State;
    if(!state)return 0x80650001;
    // signature from call site 0x1405cb86a: rcx self, entry rdx object/r8d frame
    // unchanged; AL tested, slot 66. No floating argument is defined.
    if(Slot_AAT<bool(*)(void*,void*,std::uint32_t)>(self,66)(self,object,frame)) {
        std::uint32_t result=0x650000;
        if(!behavior->Object || !behavior->Object->State)return 0x80650001;
        auto* current=behavior->Object->State;
        switch(current->State) {
        case 4:Update_Launch_Approach_AAJ(self,current,&result);break;
        case 5:Begin_Transport_Landing_ZT(self,current,&result);break;
        case 40:Advance_Evacuation_ZV(self,current,&result);break;
        case 44:Update_Launch_Travel_AAJ(self,current,&result);break;
        default:break;
        }
        return result;
    }
    static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),static_cast<std::int32_t>(frame));
    float euler[3];std::memcpy(euler,behavior->Object->Euler,sizeof euler);
    euler[1]=::Wrap_Degrees_180(euler[1]);
    const float absolute=std::fabs(euler[1]);
    if(absolute>=90.0f) {
        euler[0]=Wrap_Degrees_To_0_360(euler[0]+180.0f);
        const float sign=0.0f>euler[1]?-1.0f:1.0f;
        const float angle=::leaf::Scaled_Field_3A0_By_Mode(behavior->Object->Type);
        euler[1]=Wrap_Degrees_To_0_360(((180.0f-absolute)-angle)*sign);
        euler[2]=Wrap_Degrees_To_0_360(euler[2]+180.0f);
        Set_Object_Position_Pair(behavior->Object,euler);
    }
    if(behavior->Object->Link) {
        static_cast<FormationFlags_AAT*>(behavior->Object->Link->Formation)->Active=1;
        auto* owner=behavior->Object;auto* current=owner->State;
        auto kind=current->State;
        if(kind!=28 && kind!=29) {Detach_Embedded_Cell_RY(engine::modes::fighter_cells::Get(),owner);kind=current->State;}
        if(static_cast<std::uint32_t>(kind-29)>1) {
            owner=behavior->Object;
            auto* manager=engine::modes::fighter_cells::Get();Detach_Cell_Element_SG(manager,owner->Link);
        }
        auto* formation=static_cast<FormationFlags_AAT*>(behavior->Object->Link->Formation);
        if(formation) {
            auto* first=static_cast<LaunchObject_AAT*>(Get_First_Node_Link(formation));
            if(first->State->State!=30)formation->Pending=0;
        }
    }
    switch(state->State) {
    case 0:case 27: {
        const bool idle=state->State==0;
        auto* current=behavior->Object->Link?behavior->Object->Link->State:state;
        if(current->Queue && Find_Queued_Target_CF(current->Queue,nullptr,-1)) {
            tiny::Set_Dword_Field<0x48>(state,30);Update_Hero_Target_Movement_XB(self);
        } else {
            if(idle){Clear_Movement_Target_RR(self);tiny::Set_Dword_Field<0x48>(state,27);}
            Update_Movement_Path_WW(self);
        }
        break;
    }
    case 28:Update_Formation_Movement_WV(self);break;
    case 29:break;
    case 30:Update_Hero_Target_Movement_XB(self);break;
    case 31:Advance_Formation_Movement_WQ(self);break;
    default:return 0x80650002;
    }
    return 0x650000;
}
REIMPL_REPLACE(0x1405cb830,leaf::Update_Launch_State_AAT);
}

namespace {
struct HighlightModel_AAT {std::uint8_t Pad00[0x320];float End[3];std::uint32_t Pad32c;Highlight_AAT* Highlight;std::int32_t Bone;};
static_assert(offsetof(HighlightModel_AAT, End)==0x320);
static_assert(offsetof(HighlightModel_AAT, Highlight)==0x330);
static_assert(offsetof(HighlightModel_AAT, Bone)==0x338);
struct HighlightEffect_AAT {
    std::uint8_t Pad00[0x100];void* Type;std::uint8_t Names[0x74];float Color[4];
    std::uint8_t Pad18c[0x50];std::int32_t Layer;std::uint32_t Pad1e0;float Width;
    std::uint8_t Pad1e8[0x20];game_stl::String Texture;
};
static_assert(offsetof(HighlightEffect_AAT, Type)==0x100);
static_assert(offsetof(HighlightEffect_AAT, Names)==0x108);
static_assert(offsetof(HighlightEffect_AAT, Color)==0x17c);
static_assert(offsetof(HighlightEffect_AAT, Layer)==0x1dc);
static_assert(offsetof(HighlightEffect_AAT, Width)==0x1e4);
static_assert(offsetof(HighlightEffect_AAT, Texture)==0x208);
struct DisableType_AAT {
    std::uint8_t Pad00[0xe6];std::uint8_t TerrainSensitive;
    std::uint8_t Pade7[0x1da5];std::uint32_t Duration;float Radius;
    std::uint8_t Pad1e94[0xc];void* Attachment;std::uint64_t IncludeMask;std::uint64_t ExcludeMask;
};
static_assert(offsetof(DisableType_AAT, TerrainSensitive)==0xe6);
static_assert(offsetof(DisableType_AAT, Duration)==0x1e8c);
static_assert(offsetof(DisableType_AAT, Radius)==0x1e90);
static_assert(offsetof(DisableType_AAT, Attachment)==0x1ea0);
static_assert(offsetof(DisableType_AAT, IncludeMask)==0x1ea8);
static_assert(offsetof(DisableType_AAT, ExcludeMask)==0x1eb0);
struct DisableModelFlag_AAT {std::uint8_t Pad00[0x2a4];std::uint8_t Active;};
static_assert(offsetof(DisableModelFlag_AAT, Active)==0x2a4);
struct ObjectBehavior_AAT {std::uint8_t Pad00[0x28];Object_AAT* Object;};
static_assert(offsetof(ObjectBehavior_AAT, Object)==0x28);
}
namespace leaf {
void Update_Object_Highlight_AAT(void* self,void* target) {
    auto* object=static_cast<Object_AAT*>(target);
    if(!object || !object->Model || !Game_AAT_Instance())return;
    // GameModeClass slot 32: 0x1403b81a0/0x1404b2070 read rcx only.
    void* scene=Slot_AAT<void*(*)(void*)>(Game_AAT_Instance(),32)(Game_AAT_Instance());
    auto* model=static_cast<HighlightModel_AAT*>(object->Model);
    if(!scene || model->Bone<0)return;
    auto* effect=static_cast<HighlightEffect_AAT*>(self);
    float color[4];Float4_Set_One(color);std::memcpy(color,effect->Color,sizeof color);
    const auto layer=effect->Layer;const float width=effect->Width;
    auto* highlight=model->Highlight;
    if(!highlight) {
        highlight=static_cast<Highlight_AAT*>(game_stl::Game_New(0x20));
        if(highlight) {
            highlight->Line=nullptr;highlight->Model=nullptr;highlight->Registered=0;highlight->Scene=nullptr;
            void* allocation=game_stl::Game_New(0x990);
            void* line=allocation?Construct_Line_Sub_NB(allocation,0):nullptr;
            Assign_Reference_AAT(highlight->Line,line);
        }
        model->Highlight=highlight;
        if(highlight->Line) {
            reimpl::original<void(*)(void*,std::int32_t)>(0x14037e910)(highlight->Line,layer);
            highlight=model->Highlight;
        }
    }
    const auto bone=model->Bone;float position[3];std::memcpy(position,object->Position,sizeof position);
    if(object->Render) {
        void* hierarchy=game::Get_Hierarchy_Model(object->Render);
        if(hierarchy && bone>=0) {
            float matrix[12];
            if(alHModel_Copy_Matrix_NF(hierarchy,bone,matrix)) {position[0]=matrix[3];position[1]=matrix[7];position[2]=matrix[11];}
        }
    }
    if(highlight) {
        const char* texture=effect->Texture.c_str();void* oldScene=highlight->Scene;
        if(oldScene && oldScene!=scene && highlight->Model) {
            // signature from call site 0x140716a65: rcx scene, rdx model;
            // xmm1 already stored into position (rule 14); return unused.
            Slot_AAT<void(*)(void*,void*)>(oldScene,6)(oldScene,highlight->Model);
        }
        highlight->Scene=scene;
        if(Create_Line_SI(highlight->Line,position,model->End,texture,color,width,"w_galaxy_dot.tga",1) &&
           (!highlight->Registered || oldScene!=highlight->Scene)) {
            highlight->Registered=1;void* allocation=game_stl::Game_New(0x150);
            void* newModel=allocation?ModelClass_Construct_RO(allocation):nullptr;
            Assign_Reference_AAT(highlight->Model,newModel);
            engine::graphics::Set_Model_Renderable(highlight->Model,nullptr);
            engine::graphics::Set_Model_Renderable(highlight->Model,highlight->Line);
            // signature from call site 0x140716b1c: rcx scene, rdx model; return unused.
            Slot_AAT<void(*)(void*,void*)>(highlight->Scene,5)(highlight->Scene,highlight->Model);
        }
        Attach_Effect_At_Matching_Bone_AAJ(self,target,effect->Type,effect->Names);
        if(highlight->Line)Step_Cycle_Index(highlight->Line);
    }

}
REIMPL_REPLACE(0x140716850,leaf::Update_Object_Highlight_AAT);
void Apply_Radius_Behavior_Disable_AAT(void* self,void* definition) {
    if(!definition || !leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(definition),8,-1))return;
    auto* behavior=static_cast<ObjectBehavior_AAT*>(self);
    if(!behavior->Object || definition!=behavior->Object->Type)return;
    auto* type=static_cast<DisableType_AAT*>(definition);const float radius=type->Radius;
    void* terrain=nullptr;auto* game=Game_AAT_Instance();
    std::int32_t mode=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(game) {
        // signature from call site 0x1404d0248: rcx game, return eax (slot 28).
        mode=Slot_AAT<std::int32_t(*)(void*)>(game,28)(game);game=Game_AAT_Instance();
    }
    if(mode==1 && game) {
        // signature from call site 0x1404d0262: rcx game, rax pointer (slot 32).
        void* scene=Slot_AAT<void*(*)(void*)>(game,32)(game);
        if(scene) {
            // signature from call site 0x1404d0273: rcx scene; rdx is vtable scratch.
            terrain=engine::graphics::Scene_Root<void*>(Slot_AAT<void*(*)(void*)>(scene,15)(scene));
        }
    }
    const auto duration=type->Duration;
    if(!(radius>0.0f) || duration==0)return;
    const auto player=behavior->Object->Player;
    DynamicPointers_AAT players;
    players.Vtable=engine::players::Player_Vector_Table(0x1408159c8);players.Capacity=0x80000000;
    auto heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
    players.Data=static_cast<Object_AAT**>((*reimpl::at<LPVOID(*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,0x40));
    players.Count=0;players.Capacity=(players.Capacity&0x80000008)|8;
    Collect_Players_With_Flag_BT(::players::Primary_Field<void>(),player,&players);
    for(std::int32_t i=0;i<players.Count;++i) {
        float position[3];std::memcpy(position,behavior->Object->Position,sizeof position);
        auto* playerRecord=reinterpret_cast<PlayerId_AAT*>(players.Data[i]);
        void* nearby=Query_Radius_Objects_VY(Game_AAT_Instance()->Registry,-1,playerRecord->Id,position,radius,0x7fffffff,0);
        if(!nearby)continue;
        DynamicPointers_AAT copy;Copy_Pointer_Vector_BS(&copy,nearby);
        const auto count=copy.Count;
        for(std::int32_t j=0;j<count;++j) {
            auto* target=copy.Data[j];
            // signature from call site 0x1404d040e: rcx target, edx=0x38; rax pointer.
            void* disable=Slot_AAT<void*(*)(void*,std::uint32_t)>(target,2)(target,0x38);
            if(disable) {
                auto* ownerType=static_cast<DisableType_AAT*>(behavior->Object->Type);
                if(Mask_Pair_Filter(target,ownerType->IncludeMask,&ownerType->ExcludeMask,0,nullptr))
                    Begin_Behavior_Disable_AAI(disable,duration,type->Attachment);
            }
            if(target->Model && static_cast<DisableModelFlag_AAT*>(target->Model)->Active)Begin_Timed_Effect_UQ(target,0.3f);
            if(terrain && static_cast<DisableType_AAT*>(target->Type)->TerrainSensitive) {
                float point[3];std::memcpy(point,target->Position,sizeof point);
                const float ground=Terrain_Bilinear_Height_CE(terrain,point[0],point[1]);
                const float height=Query_Terrain_Height_KU(terrain,point);
                if(static_cast<Terrain_AAT*>(terrain)->WaterEnabled!=0 && height-0.5f>ground)
                    // 0x140878f70 holds 0x497423f0 = 999999.0f.
                    Take_Damage_ZT(target,1,999999.0f,nullptr,nullptr,nullptr,nullptr,0,1,static_cast<std::uint32_t>(behavior->Object->Player),0,nullptr,0,nullptr);
            }
        }
        Free_Dynamic_AAT(copy.Data,copy.Capacity);
    }
    players.Vtable=engine::players::Player_Vector_Table(0x1408159c8);Free_Dynamic_AAT(players.Data,players.Capacity);
}
REIMPL_REPLACE(0x1404d01c0,leaf::Apply_Radius_Behavior_Disable_AAT);
}

namespace {
struct BaseType_AAT {
    std::uint8_t Pad00[0xf8];game_stl::String Name;std::uint8_t Pad118[0x28];game_stl::WString DisplayName;
    std::uint8_t Pad160[0x740];std::uint32_t Level;std::uint8_t Pad8a4[0xc];BaseType_AAT* Next;
};
static_assert(offsetof(BaseType_AAT,Name)==0xf8);
static_assert(offsetof(BaseType_AAT,DisplayName)==0x140);
static_assert(offsetof(BaseType_AAT,Level)==0x8a0);
static_assert(offsetof(BaseType_AAT,Next)==0x8b0);
struct BattlePlanet_AAT {std::uint8_t Pad00[0x13c];std::int32_t Owner;std::uint8_t Pad140[8];std::int32_t Level;};
static_assert(offsetof(BattlePlanet_AAT,Owner)==0x13c);
static_assert(offsetof(BattlePlanet_AAT,Level)==0x148);
struct BattleNode_AAT {BattleNode_AAT* Previous;BattleNode_AAT* Next;std::uint64_t Pad10;void* ObjectLink;};
static_assert(offsetof(BattleNode_AAT,Next)==8);
static_assert(offsetof(BattleNode_AAT,ObjectLink)==0x18);
struct BattleOwner_AAT {std::uint8_t Pad00[0x20];Game_AAT* Mode;std::uint8_t Pad28[0x18];BattleNode_AAT Head;std::uint8_t Pad60[0x3f0];DynamicPointers_AAT Objects;};
static_assert(offsetof(BattleOwner_AAT,Mode)==0x20);
static_assert(offsetof(BattleOwner_AAT,Head)==0x40);
static_assert(offsetof(BattleOwner_AAT,Objects)==0x450);
struct BattleObject_AAT {std::uint8_t Pad00[0x18];std::uint8_t ObjectLink;std::uint8_t Pad19[0x3f];std::int32_t Player;std::uint8_t Pad5c[0x2d4];std::uint8_t SpaceOwner;std::uint8_t Pad331[7];std::uint8_t GroundOwner;std::uint8_t Pad339[0x55];std::uint8_t BattleFlag;};
static_assert(offsetof(BattleObject_AAT,ObjectLink)==0x18);
static_assert(offsetof(BattleObject_AAT,Player)==0x58);
static_assert(offsetof(BattleObject_AAT,SpaceOwner)==0x330);
static_assert(offsetof(BattleObject_AAT,GroundOwner)==0x338);
static_assert(offsetof(BattleObject_AAT,BattleFlag)==0x38e);
struct BattleRecord_AAT {std::uint32_t Id;std::int32_t Player;};
struct BattleRegistry_AAT {std::uint8_t Pad00[0x470];BattleRecord_AAT* Space;std::int32_t SpaceCount;std::uint8_t Pad47c[0xc];BattleRecord_AAT* Ground;std::int32_t GroundCount;};
static_assert(offsetof(BattleRegistry_AAT,Space)==0x470);
static_assert(offsetof(BattleRegistry_AAT,SpaceCount)==0x478);
static_assert(offsetof(BattleRegistry_AAT,Ground)==0x488);
static_assert(offsetof(BattleRegistry_AAT,GroundCount)==0x490);
}
namespace leaf {
void Update_Planet_Production_After_Battle_AAT(void* self,std::int32_t player) {
    if(!::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),player))return;
    auto* owner=static_cast<BattleOwner_AAT*>(self);auto* mode=owner->Mode;
    // GameModeClass slots 30 Is_Tactical and 28 Get_Sub_Mode_Type.
    if(!Slot_AAT<bool(*)(void*)>(mode,30)(mode))return;
    auto* parent=static_cast<Game_AAT*>(leaf_c::Item_After_Match(reinterpret_cast<leaf_c::PointerArrayOwner*>(engine::modes::Manager_Field<void,0x0>()),mode));
    // signature from call site 0x1402bffc4: rcx parent mode, AL tested, slot31.
    if(!Slot_AAT<bool(*)(void*)>(parent,31)(parent))return;
    auto* registry=static_cast<BattleRegistry_AAT*>(parent->Registry);BattleRecord_AAT* record=nullptr;
    if(Slot_AAT<std::int32_t(*)(void*)>(mode,28)(mode)==1) {if(registry->GroundCount>=1)record=registry->Ground;}
    else if(Slot_AAT<std::int32_t(*)(void*)>(mode,28)(mode)==2 && registry->SpaceCount>=1)record=registry->Space;
    auto* object=static_cast<Object_AAT*>(collision::Find_Object_By_Id(registry,record->Id));
    if(!object)return;
    // GameObjectClass slot2 Query_Interface, category3 planetary production.
    void* production=Slot_AAT<void*(*)(void*,std::uint32_t)>(object,2)(object,3);
    if(!production)return;
    if(Slot_AAT<std::int32_t(*)(void*)>(mode,28)(mode)==1) {
        auto* planet=static_cast<BattlePlanet_AAT*>(object->Planet);
        if(planet) {
            if(record->Player==player) {
                Remove_All_Contained_AAJ(planet,object);
                if(planet->Level>0 && planet->Owner!=player) {Process_Pending_Objects_BU(planet,object);Update_Production_Owner_VX(production,object,0,nullptr);}
                if(reinterpret_cast<BattleObject_AAT*>(object)->GroundOwner!=0xff) {
                    void* queue=Slot_AAT<void*(*)(void*,std::uint32_t)>(object,2)(object,6);
                    if(queue)for(std::int32_t i=0;i<2;++i)Dispatch_And_Clear_Signal_Group_UQ(queue,object,i);
                }
            }
            reimpl::original<void(*)(void*,std::int32_t)>(0x1404b7d90)(planet,player);
        }
    } else if(Slot_AAT<std::int32_t(*)(void*)>(mode,28)(mode)==2) {
        owner->Objects.Count=0;
        for(auto* node=owner->Head.Next;node!=&owner->Head;node=node->Next) {
            auto* candidate=node->ObjectLink?reinterpret_cast<BattleObject_AAT*>(static_cast<std::uint8_t*>(node->ObjectLink)-offsetof(BattleObject_AAT,ObjectLink)):nullptr;
            if(candidate->Player==-1 || candidate->BattleFlag==0xff)continue;
            const auto capacity=static_cast<std::int32_t>(owner->Objects.Capacity<<1)>>1;
            if(capacity<=owner->Objects.Count)Resize_Pointer_Vector_BV(&owner->Objects,capacity+(capacity/10<10?10:capacity/10),0,1);
            owner->Objects.Data[owner->Objects.Count++]=reinterpret_cast<Object_AAT*>(candidate);
            if(owner->Objects.Count>=0x7fffffff)break;
        }
        object->SpaceOwner=static_cast<std::uint8_t>(record->Player);
        std::uint32_t level=0;void* base=nullptr;
        if(owner->Objects.Count>0) {
            std::int32_t remaining=0;base=Station_Type_For_Remaining_Level_CL(owner->Objects.Data[0],&remaining);
            const auto current=reimpl::original<std::int32_t(*)(void*,void*)>(0x1403f8b30)(production,object);
            level=static_cast<std::uint32_t>(remaining<current?remaining:current);
            while(base && level<static_cast<BaseType_AAT*>(base)->Level)base=static_cast<BaseType_AAT*>(base)->Next;
        }
        Update_Production_Owner_VX(production,object,level,base);
    }
    if(record->Player!=player)return;
    void* queue=Slot_AAT<void*(*)(void*,std::uint32_t)>(object,2)(object,6);if(!queue)return;
    if(Slot_AAT<std::int32_t(*)(void*)>(mode,28)(mode)==1) {
        Debug_Printf("%s: Clearing all land based production objects from build queue...\012",static_cast<BaseType_AAT*>(object->Type)->Name.c_str());
        Reevaluate_Ground_Production_UT(queue,object,0);
    } else if(Slot_AAT<std::int32_t(*)(void*)>(mode,28)(mode)==2) {
        Debug_Printf("%s: Clearing all space orbit bases production objects from build queue...\012",static_cast<BaseType_AAT*>(object->Type)->Name.c_str());
        Reevaluate_Space_Production_UU(queue,object,0);
    }
}
REIMPL_REPLACE(0x1402bff60,leaf::Update_Planet_Production_After_Battle_AAT);
bool Sabotage_Ground_Base_AAT(void* self,void* source,void* target) {
    if(!source || !target)return false;
    auto* attacker=static_cast<Object_AAT*>(source);auto* object=static_cast<Object_AAT*>(target);
    // GameObjectClass slot2 Query_Interface, category3, 0x1405b2959.
    auto* production=static_cast<ObjectBehavior_AAT*>(Slot_AAT<void*(*)(void*,std::uint32_t)>(object,2)(object,3));
    if(!production || !object->Planet)return false;
    auto* base=static_cast<BaseType_AAT*>(reimpl::original<void*(*)(void*,void*)>(0x1403f8ab0)(production,production->Object));
    if(!base)return false;
    Debug_Printf("%s sabotaging the ground base on %s - Old base is %s (level %u)\012",static_cast<BaseType_AAT*>(attacker->Type)->Name.c_str(),static_cast<BaseType_AAT*>(object->Type)->Name.c_str(),base->Name.c_str(),base->Level);
    Recharge_Starbase_YN(self,object,base);auto* next=base->Next;
    Trim_Contained_Units_To_Level_AAK(object->Planet,next?next->Level:0,object,attacker->Player);
    const auto current=Current_Pointer_Field_4C(::players::Primary_Field<void>());bool friendly=attacker->Player==current;bool show=friendly;
    if(!friendly) {
        struct OwnerId {std::uint32_t Pad00;std::int32_t Id;};static_assert(offsetof(OwnerId,Id)==4);
        auto* targetOwner=static_cast<OwnerId*>(Get_Cached_Owner_Value_KR(object));
        show=targetOwner->Id==Current_Pointer_Field_4C(::players::Primary_Field<void>());
    }
    if(show) {
        const auto* actorName=static_cast<BaseType_AAT*>(attacker->Type)->DisplayName.c_str();
        const auto* planetName=static_cast<BaseType_AAT*>(object->Type)->DisplayName.c_str();
        if(next) engine::abilities::Notify_Sabotage(
            friendly ? L"%ls reduced the ground base on %ls to level %u."
                     : L"Enemy agent %ls reduced your ground base on %ls to level %u.",
            actorName, planetName, next->Level);
        else engine::abilities::Notify_Sabotage(
            friendly ? L"%ls destroyed the ground base on %ls."
                     : L"Enemy agent %ls destroyed your ground base on %ls.",
            actorName, planetName);
    }
    if(next)Debug_Printf("%s reduced the ground base on %s to %s (level %u)\012",static_cast<BaseType_AAT*>(attacker->Type)->Name.c_str(),static_cast<BaseType_AAT*>(object->Type)->Name.c_str(),next->Name.c_str(),next->Level);
    return true;
}
REIMPL_REPLACE(0x1405b2910,leaf::Sabotage_Ground_Base_AAT);
}

namespace {
struct DestroyFlags_AAT {std::uint8_t Pad00[0x33a];std::uint8_t First;std::uint8_t Pad33b[3];std::uint8_t Second;std::uint8_t Pad33f[0x2c];std::uint8_t Listed;};
static_assert(offsetof(DestroyFlags_AAT,First)==0x33a);
static_assert(offsetof(DestroyFlags_AAT,Second)==0x33e);
static_assert(offsetof(DestroyFlags_AAT,Listed)==0x36b);
struct DestroyPlayer_AAT {std::uint8_t Pad00[0x360];void* Modes;};static_assert(offsetof(DestroyPlayer_AAT,Modes)==0x360);
struct ModeLink_AAT {std::uint8_t Pad00[0x20];void* Mode;};static_assert(offsetof(ModeLink_AAT,Mode)==0x20);
struct DestroyMode_AAT {std::uint8_t Pad00[0x338];void* Scene;};static_assert(offsetof(DestroyMode_AAT,Scene)==0x338);
struct DestroyChild_AAT {std::uint8_t Pad00[0x50];void* Subsystem;};static_assert(offsetof(DestroyChild_AAT,Subsystem)==0x50);
struct DestroySubsystem_AAT {std::uint8_t Pad00[0x38];void* Listener;};static_assert(offsetof(DestroySubsystem_AAT,Listener)==0x38);
struct DestroyType_AAT {std::uint8_t Pad00[0x23e8];float Range;};static_assert(offsetof(DestroyType_AAT,Range)==0x23e8);
struct DestroySpecial_AAT {std::uint8_t Pad00[0x378];std::int32_t Count;};static_assert(offsetof(DestroySpecial_AAT,Count)==0x378);
struct RefBase_AAT {std::uint64_t Pad00;void* Reference;};static_assert(offsetof(RefBase_AAT,Reference)==8);
struct RenderRef_AAT {std::uint8_t Pad00[0x40];void* Reference;};static_assert(offsetof(RenderRef_AAT,Reference)==0x40);
struct LightObject_AAT {std::uint8_t Pad00[0x30];void* Object;};static_assert(offsetof(LightObject_AAT,Object)==0x30);
struct DamageNode_AAT {DamageNode_AAT* Next;DamageNode_AAT* Previous;std::uint64_t Value;};static_assert(sizeof(DamageNode_AAT)==0x18);
struct DamageData_AAT {void* Vtable;std::uint8_t Pad08[0x10];DamageNode_AAT* Head;std::uint64_t Size;game_stl::Vector<void*> Storage;};
static_assert(offsetof(DamageData_AAT,Head)==0x18);static_assert(offsetof(DamageData_AAT,Storage)==0x28);
void Release_Reference_AAT(void* value){if(value)Slot_AAT<void(*)(void*)>(value,1)(value);}
// Opt-in observation only: preserve the destructor and camera state exactly.
void Trace_Camera_Target_Destruction_AAT(GameObjectClass* object) {
    static const bool enabled=[] {
        wchar_t value[2]{};
        return GetEnvironmentVariableW(L"REIMPL_CAMERA_LIFETIME_TRACE",value,2)==1 && value[0]==L'1';
    }();
    if(!enabled)return;
    struct Camera { std::uint8_t Padding[0x360];void* Object;std::uint32_t Id; };
    static_assert(offsetof(Camera,Object)==0x360 && offsetof(Camera,Id)==0x368);
    const auto* camera=engine::camera::Motion_Field<Camera,0x0>();
    if(camera->Object!=object)return;
    void* frames[16]{};
    const auto count=CaptureStackBackTrace(0,16,frames,nullptr);
    reimpl::log("camera target destruction: object=%p object_id=%u stored_id=%u thread=%lu frames=%u",
                object,static_cast<std::uint32_t>(object->Unknown50),camera->Id,
                GetCurrentThreadId(),static_cast<unsigned>(count));
    for(unsigned i=0;i<count;++i)reimpl::log("camera target destruction frame %u: %p",i,frames[i]);
}
}
namespace leaf {
void Destroy_Game_Object_AAT(void* self) {gameobject::Delete_Object(self,0);}
void Destroy_Game_Object_Body_AAT(void* self) {
    auto* object=static_cast<GameObjectClass*>(self);auto* flags=static_cast<DestroyFlags_AAT*>(self);
    Trace_Camera_Target_Destruction_AAT(object);
    gameobject::Install_Tables(object);
    if(flags->First==0xff && flags->Second==0xff) {
        auto* player=static_cast<DestroyPlayer_AAT*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->OwnerIndex));
        if(player && player->Modes && object->Mode) {
            void* mode=static_cast<ModeLink_AAT*>(object->Mode)->Mode;
            if(mode) {
                // GameModeClass slot28 Get_Sub_Mode_Type, 0x14038947b.
                const auto kind=Slot_AAT<std::int32_t(*)(void*)>(mode,28)(mode);
                auto* child=static_cast<DestroyChild_AAT*>(Find_Current_Global_Child_ST(player->Modes,kind));
                if(child && child->Subsystem) {
                    void* listener=static_cast<DestroySubsystem_AAT*>(child->Subsystem)->Listener;
                    // signature from call site 0x1403894a8: rcx listener, rdx object, result unused, slot20.
                    if(listener)Slot_AAT<void(*)(void*,void*)>(listener,20)(listener,self);
                }
            }
        }
    }
    if(flags->Listed!=0xff)gameobject::Remove_Update_Object(self);
    if(object->Type) {
        for(std::int32_t i=0;i<2;++i)if(collision::Type_Behavior_Index(object->Type,i)==0x20){gameobject::Remove_Radius_Object(self);break;}
        if(static_cast<DestroyType_AAT*>(object->Type)->Range>0.0f || (object->SpecialAbilityData && reinterpret_cast<DestroySpecial_AAT*>(object->SpecialAbilityData)->Count>0))gameobject::Remove_Radius_Object(self);
    }
    Detach_All_Behaviors_SP(self);
    if(Game_AAT_Instance()) {
        void* mode=static_cast<ModeLink_AAT*>(object->Mode)->Mode;
        if(Slot_AAT<std::int32_t(*)(void*)>(mode,28)(mode)==1) {
            mode=static_cast<ModeLink_AAT*>(object->Mode)->Mode;
            if(mode && static_cast<DestroyMode_AAT*>(mode)->Scene && object->Unknown2A0)Detach_Animated_Resource_NY(object->Unknown2A0);
        }
        Remove_Attached_Model_PT(self);
    }
    // RefCount Release slot1, signatures from 0x140389597/5b5/6b3 and
    // 0x140389f5d/77/8e/a0/b2: rcx is the reference subobject, result unused.
    if(object->Unknown2A0){Release_Reference_AAT(object->Unknown2A0);object->Unknown2A0=nullptr;}
    if(object->Unknown2A8){Release_Reference_AAT(&static_cast<RenderRef_AAT*>(object->Unknown2A8)->Reference);object->Unknown2A8=nullptr;}
    object->Unknown2B0=nullptr;
    if(object->LightEffectData && reinterpret_cast<LightObject_AAT*>(object->LightEffectData)->Object) {
        Destroy_Object_ZI(reinterpret_cast<LightObject_AAT*>(object->LightEffectData)->Object,1);reinterpret_cast<LightObject_AAT*>(object->LightEffectData)->Object=nullptr;
    }
    auto* hardpoints=static_cast<DynamicPointers_AAT*>(object->HardPoints);
    if(hardpoints) {
        while(hardpoints->Count>0) {
            void* item=hardpoints->Data[0];
            // signature from call site 0x140389616: slot0 deleting destructor, rcx item, edx1.
            if(item){Slot_AAT<void*(*)(void*,std::uint32_t)>(item,0)(item,1);hardpoints=static_cast<DynamicPointers_AAT*>(object->HardPoints);}
            if(hardpoints->Count>0) {
                const auto remaining=hardpoints->Count-1;
                if(hardpoints->Capacity&0x80000000)std::memmove(hardpoints->Data,hardpoints->Data+1,static_cast<std::size_t>(remaining)*8);
                else for(std::int32_t i=0;i<remaining;++i)hardpoints->Data[i]=hardpoints->Data[i+1];
                --hardpoints->Count;
            }
            hardpoints=static_cast<DynamicPointers_AAT*>(object->HardPoints);
        }
        // signature from call site 0x14038968a: slot0 deleting destructor, rcx vector, edx1.
        if(hardpoints)Slot_AAT<void*(*)(void*,std::uint32_t)>(hardpoints,0)(hardpoints,1);
        object->HardPoints=nullptr;
    }
    if(object->Unknown2D8) {Shutdown_Script_YQ(reinterpret_cast<void*>(object->Unknown2D8));if(object->Unknown2D8){Release_Reference_AAT(reinterpret_cast<void*>(object->Unknown2D8));object->Unknown2D8=0;}}
    if(object->LocomotorData) {auto* allocation=object->LocomotorData;object->LocomotorData->LocomotorDataPackClass::~LocomotorDataPackClass();game_stl::Game_Delete(allocation,0x2c0);object->LocomotorData=nullptr;}
    if(object->SelectionData) {auto* allocation=object->SelectionData;object->SelectionData->SelectionDataPackClass::~SelectionDataPackClass();game_stl::Game_Delete(allocation,0x68);object->SelectionData=nullptr;}
    if(object->PlanetaryData) {auto* allocation=object->PlanetaryData;Destroy_Planetary_Data_AAJ(object->PlanetaryData);game_stl::Game_Delete(allocation,0x358);object->PlanetaryData=nullptr;}
    if(object->FleetData) {auto* allocation=object->FleetData;object->FleetData->FleetDataPackClass::~FleetDataPackClass();game_stl::Game_Delete(allocation,0x98);object->FleetData=nullptr;}
    if(object->TransportData) {auto* allocation=object->TransportData;object->TransportData->TransportDataPackClass::~TransportDataPackClass();game_stl::Game_Delete(allocation,0xd0);object->TransportData=nullptr;}
    if(object->ProductionData) {auto* allocation=object->ProductionData;Destroy_Production_Data_PN(object->ProductionData);game_stl::Game_Delete(allocation,0xc8);object->ProductionData=nullptr;}
    if(object->IdleData) {auto* allocation=object->IdleData;object->IdleData->IdleDataPackClass::~IdleDataPackClass();game_stl::Game_Delete(allocation,0x60);object->IdleData=nullptr;}
    if(object->SquadLeaderData) {auto* allocation=object->SquadLeaderData;object->SquadLeaderData->SquadLeaderDataPackClass::~SquadLeaderDataPackClass();game_stl::Game_Delete(allocation,0x28);object->SquadLeaderData=nullptr;}
    if(object->SpawnSquadronData) {auto* allocation=object->SpawnSquadronData;Destroy_Spawn_Squadron_Data_KM(object->SpawnSquadronData);game_stl::Game_Delete(allocation,0x68);object->SpawnSquadronData=nullptr;}
    if(object->SpawnIndigenousUnitsData) {auto* allocation=object->SpawnIndigenousUnitsData;object->SpawnIndigenousUnitsData->SpawnIndigenousUnitsDataPackClass::~SpawnIndigenousUnitsDataPackClass();game_stl::Game_Delete(allocation,0x40);object->SpawnIndigenousUnitsData=nullptr;}
    if(object->AmbientSFXData) {auto* allocation=object->AmbientSFXData;object->AmbientSFXData->AmbientSFXDataPackClass::~AmbientSFXDataPackClass();game_stl::Game_Delete(allocation,0x10);object->AmbientSFXData=nullptr;}
    if(object->DebrisData) {auto* allocation=object->DebrisData;object->DebrisData->DebrisDataPackClass::~DebrisDataPackClass();game_stl::Game_Delete(allocation,0x18);object->DebrisData=nullptr;}
    if(object->TacticalBuildObjectsData) {auto* allocation=object->TacticalBuildObjectsData;gameobject::Reset_Tactical_Build_Data(object->TacticalBuildObjectsData);game_stl::Game_Delete(allocation,0x30);object->TacticalBuildObjectsData=nullptr;}
    if(object->TacticalUnderConstructionData) {auto* allocation=object->TacticalUnderConstructionData;object->TacticalUnderConstructionData->TacticalUnderConstructionDataPackClass::~TacticalUnderConstructionDataPackClass();game_stl::Game_Delete(allocation,0x20);object->TacticalUnderConstructionData=nullptr;}
    if(object->TacticalSellData) {auto* allocation=object->TacticalSellData;object->TacticalSellData->TacticalSellDataPackClass::~TacticalSellDataPackClass();game_stl::Game_Delete(allocation,0x10);object->TacticalSellData=nullptr;}
    if(object->TacticalSuperWeaponData) {auto* allocation=object->TacticalSuperWeaponData;object->TacticalSuperWeaponData->TacticalSuperWeaponDataPackClass::~TacticalSuperWeaponDataPackClass();game_stl::Game_Delete(allocation,0x58);object->TacticalSuperWeaponData=nullptr;}
    if(object->ProjectileData) {auto* allocation=object->ProjectileData;ProjectileDataPackClass_Reset_PA(object->ProjectileData);game_stl::Game_Delete(allocation,0xb8);object->ProjectileData=nullptr;}
    if(object->TacticalCombatantData) {auto* allocation=object->TacticalCombatantData;Reset_Tactical_Combatant_QS(object->TacticalCombatantData);game_stl::Game_Delete(allocation,0x1a0);object->TacticalCombatantData=nullptr;}
    if(object->FlagshipData) {auto* base=&reinterpret_cast<RefBase_AAT*>(object->FlagshipData)->Reference;Slot_AAT<void*(*)(void*,std::uint32_t)>(base,0)(base,1);object->FlagshipData=nullptr;}
    if(object->SpecialAbilityData) {auto* allocation=object->SpecialAbilityData;Destroy_Special_Ability_Data_UN(object->SpecialAbilityData);game_stl::Game_Delete(allocation,0x3b8);object->SpecialAbilityData=nullptr;}
    if(object->AIData) {auto* allocation=object->AIData;object->AIData->AIDataPackClass::~AIDataPackClass();game_stl::Game_Delete(allocation,0x98);object->AIData=nullptr;}
    if(object->TeamData) {auto* allocation=object->TeamData;object->TeamData->TeamDataPackClass::~TeamDataPackClass();game_stl::Game_Delete(allocation,0xc8);object->TeamData=nullptr;}
    if(object->SpecialWeaponData) {auto* allocation=object->SpecialWeaponData;object->SpecialWeaponData->SpecialWeaponDataPackClass::~SpecialWeaponDataPackClass();game_stl::Game_Delete(allocation,0x50);object->SpecialWeaponData=nullptr;}
    if(object->TelekinesisData) {auto* allocation=object->TelekinesisData;object->TelekinesisData->TelekinesisDataPackClass::~TelekinesisDataPackClass();game_stl::Game_Delete(allocation,0x58);object->TelekinesisData=nullptr;}
    if(object->EarthquakeData) {auto* allocation=object->EarthquakeData;object->EarthquakeData->EarthquakeDataPackClass::~EarthquakeDataPackClass();game_stl::Game_Delete(allocation,0x58);object->EarthquakeData=nullptr;}
    if(object->VehicleThiefData) {auto* allocation=object->VehicleThiefData;object->VehicleThiefData->VehicleThiefDataPackClass::~VehicleThiefDataPackClass();game_stl::Game_Delete(allocation,0x18);object->VehicleThiefData=nullptr;}
    if(object->DemolitionData) {auto* allocation=object->DemolitionData;object->DemolitionData->DemolitionDataPackClass::~DemolitionDataPackClass();game_stl::Game_Delete(allocation,0x50);object->DemolitionData=nullptr;}
    if(object->BombData) {auto* allocation=object->BombData;object->BombData->BombDataPackClass::~BombDataPackClass();game_stl::Game_Delete(allocation,0x18);object->BombData=nullptr;}
    if(object->CashPointData) {auto* allocation=object->CashPointData;object->CashPointData->CashPointDataPackClass::~CashPointDataPackClass();game_stl::Game_Delete(allocation,0x10);object->CashPointData=nullptr;}
    if(object->CapturePointData) {auto* allocation=object->CapturePointData;object->CapturePointData->CapturePointDataPackClass::~CapturePointDataPackClass();game_stl::Game_Delete(allocation,0x10);object->CapturePointData=nullptr;}
    if(object->DamageTrackingData) {
        auto* data=object->DamageTrackingData;
        data->DamageTrackingDataPackClass::~DamageTrackingDataPackClass();
        game_stl::Game_Delete(data,0x58);object->DamageTrackingData=nullptr;
    }
    if(object->LightEffectData && !gameobject::Sync_Inspection()) {auto* allocation=object->LightEffectData;object->LightEffectData->LightEffectDataPackClass::~LightEffectDataPackClass();game_stl::Game_Delete(allocation,0x40);object->LightEffectData=nullptr;}
    if(object->GUIData) {auto* allocation=object->GUIData;object->GUIData->GUIDataPackClass::~GUIDataPackClass();game_stl::Game_Delete(allocation,0x38);object->GUIData=nullptr;}
    if(object->MarkerData) {auto* allocation=object->MarkerData;object->MarkerData->MarkerDataPackClass::~MarkerDataPackClass();game_stl::Game_Delete(allocation,0x28);object->MarkerData=nullptr;}
    if(object->HintData) {auto* allocation=object->HintData;object->HintData->HintDataPackClass::~HintDataPackClass();game_stl::Game_Delete(allocation,0x28);object->HintData=nullptr;}
    if(object->BaseShieldData) {auto* allocation=object->BaseShieldData;object->BaseShieldData->BaseShieldDataPackClass::~BaseShieldDataPackClass();game_stl::Game_Delete(allocation,0x18);object->BaseShieldData=nullptr;}
    if(object->DeathData) {auto* allocation=object->DeathData;object->DeathData->DeathDataPackClass::~DeathDataPackClass();game_stl::Game_Delete(allocation,0x48);object->DeathData=nullptr;}
    if(object->LureData) {auto* allocation=object->LureData;Reset_Lure_Data_Pack_QQ(object->LureData);game_stl::Game_Delete(allocation,0x20);object->LureData=nullptr;}
    if(object->AbilityCountdownData) {auto* allocation=object->AbilityCountdownData;object->AbilityCountdownData->AbilityCountdownDataPackClass::~AbilityCountdownDataPackClass();game_stl::Game_Delete(allocation,0x2c8);object->AbilityCountdownData=nullptr;}
    if(object->AffectedByShieldData) {auto* allocation=object->AffectedByShieldData;object->AffectedByShieldData->AffectedByShieldDataPackClass::~AffectedByShieldDataPackClass();game_stl::Game_Delete(allocation,0x20);object->AffectedByShieldData=nullptr;}
    if(object->BarrageAreaData) {auto* allocation=object->BarrageAreaData;object->BarrageAreaData->BarrageAreaDataPackClass::~BarrageAreaDataPackClass();game_stl::Game_Delete(allocation,0x10);object->BarrageAreaData=nullptr;}
    if(object->DeployTroopersData) {auto* allocation=object->DeployTroopersData;object->DeployTroopersData->DeployTroopersDataPackClass::~DeployTroopersDataPackClass();game_stl::Game_Delete(allocation,0x60);object->DeployTroopersData=nullptr;}
    if(object->InvulnerableData) {auto* allocation=object->InvulnerableData;object->InvulnerableData->InvulnerableDataPackClass::~InvulnerableDataPackClass();game_stl::Game_Delete(allocation,0x10);object->InvulnerableData=nullptr;}
    if(object->RadarMapData) {auto* allocation=object->RadarMapData;object->RadarMapData->RadarMapDataPackClass::~RadarMapDataPackClass();game_stl::Game_Delete(allocation,0x20);object->RadarMapData=nullptr;}
    if(object->LandObstacleData){Slot_AAT<void*(*)(void*,std::uint32_t)>(object->LandObstacleData,2)(object->LandObstacleData,1);object->LandObstacleData=nullptr;}
    if(object->GarrisonData) {auto* allocation=object->GarrisonData;object->GarrisonData->GarrisonDataPackClass::~GarrisonDataPackClass();game_stl::Game_Delete(allocation,0x38);object->GarrisonData=nullptr;}
    if(object->InfectionData) {auto* allocation=object->InfectionData;object->InfectionData->InfectionDataPackClass::~InfectionDataPackClass();game_stl::Game_Delete(allocation,0x38);object->InfectionData=nullptr;}
    if(object->ProximityMineData) {auto* allocation=object->ProximityMineData;static_cast<ProximityMineDataPackClass*>(object->ProximityMineData)->~ProximityMineDataPackClass();game_stl::Game_Delete(allocation,0x28);object->ProximityMineData=nullptr;}
    if(object->BuzzDroidsData) {auto* allocation=object->BuzzDroidsData;object->BuzzDroidsData->BuzzDroidsDataPackClass::~BuzzDroidsDataPackClass();game_stl::Game_Delete(allocation,0x40);object->BuzzDroidsData=nullptr;}
    if(object->CorruptSystemsData) {auto* allocation=object->CorruptSystemsData;object->CorruptSystemsData->CorruptSystemsDataPackClass::~CorruptSystemsDataPackClass();game_stl::Game_Delete(allocation,0x18);object->CorruptSystemsData=nullptr;}
    if(object->DynamicTransformData) {auto* allocation=object->DynamicTransformData;object->DynamicTransformData->DynamicTransformDataPackClass::~DynamicTransformDataPackClass();game_stl::Game_Delete(allocation,0x60);object->DynamicTransformData=nullptr;}

    for(std::int32_t i=76;i>=0;--i) {
        auto& entry=object->Slots[i];reinterpret_cast<std::uint8_t*>(&entry.Flags)[0]=0;
        if(entry.Value){Release_Reference_AAT(&reinterpret_cast<RefBase_AAT*>(entry.Value)->Reference);entry.Value=0;}
    }
    if(object->Unknown2D8)Release_Reference_AAT(reinterpret_cast<void*>(object->Unknown2D8));
    if(object->Unknown2A8)Release_Reference_AAT(&static_cast<RenderRef_AAT*>(object->Unknown2A8)->Reference);
    Release_Reference_AAT(object->Unknown2A0);Release_Reference_AAT(object->Type);
    if(object->Unknown278) {
        if(object->Unknown278!=&object->Unknown280){auto heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<BOOL(*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,object->Unknown278);object->Unknown278=&object->Unknown280;}
        object->Unknown288=0x100;
    }
    gameobject::Tidy_Delayed_Damage(&object->Unknown60);
    gameobject::Destroy_Owner_Signals(object);
    gameobject::Install_Destructed_Base_Tables(object);
}
REIMPL_REPLACE(0x1403893e0,leaf::Destroy_Game_Object_AAT);
}

namespace {
struct ReinforceTask_AAT {std::uint8_t Pad00[0xe8];void* Key;void* Context;};
static_assert(offsetof(ReinforceTask_AAT,Key)==0xe8);static_assert(offsetof(ReinforceTask_AAT,Context)==0xf0);
struct ReinforceContext_AAT {std::uint8_t Pad00[0x88];struct Link {std::uint8_t Pad00[0x68];void* Goals;}* Owner;};
static_assert(offsetof(ReinforceContext_AAT,Owner)==0x88);static_assert(offsetof(ReinforceContext_AAT::Link,Goals)==0x68);
struct NeighborMode_AAT {std::uint8_t Pad00[0x40];std::uint8_t Players;};static_assert(offsetof(NeighborMode_AAT,Players)==0x40);
struct NeighborPlayer_AAT {std::uint8_t Pad00[0x20];std::uint32_t* Ids;std::int32_t Count;};
static_assert(offsetof(NeighborPlayer_AAT,Ids)==0x20);static_assert(offsetof(NeighborPlayer_AAT,Count)==0x28);
struct ReinforceOwner_AAT {std::uint8_t Pad00[0x28];struct Link {std::uint8_t Pad00[0x50];struct Holder {std::uint8_t Pad00[0x38];void* Scene;}* Value;}* Value;};
static_assert(offsetof(ReinforceOwner_AAT,Value)==0x28);static_assert(offsetof(ReinforceOwner_AAT::Link,Value)==0x50);static_assert(offsetof(ReinforceOwner_AAT::Link::Holder,Scene)==0x38);
struct PlacementType_AAT {std::uint8_t Pad00[0x67];std::uint8_t Squadron;std::uint8_t Pad68[0x8f0];struct Member {void* Unknown;PlacementType_AAT* Type;}* Members;std::int32_t Count;std::uint8_t Pad964[0x14e0];std::int32_t SquadronSize;};
static_assert(offsetof(PlacementType_AAT,Squadron)==0x67);static_assert(offsetof(PlacementType_AAT,Members)==0x958);static_assert(offsetof(PlacementType_AAT,Count)==0x960);static_assert(offsetof(PlacementType_AAT,SquadronSize)==0x1e44);
struct PlacementPoint_AAT {float V[3];};static_assert(sizeof(PlacementPoint_AAT)==12);
struct Epoch_AAT {std::uint8_t Pad00[0xd4];std::int32_t Value;};static_assert(offsetof(Epoch_AAT,Value)==0xd4);
struct ReinforceStatus_AAT {std::uint8_t Pad00[0x30];std::uint8_t Listener;};static_assert(offsetof(ReinforceStatus_AAT,Listener)==0x30);
void Initialize_Guard_AAT(std::uintptr_t guardAddress,std::uintptr_t destructor,Epoch_AAT* epoch) {
    auto* guard=reimpl::at<std::int32_t>(guardAddress);
    if(*guard>epoch->Value) {
        reimpl::original<void(*)(std::int32_t*)>(0x14076a054)(guard);
        if(*guard==-1){reimpl::original<std::int32_t(*)(void*)>(0x140769ee4)(reimpl::at<void>(destructor));reimpl::original<void(*)(std::int32_t*)>(0x140769ff4)(guard);}
    }
}
void Append_Placement_AAT(game_stl::Vector<void*>* vector,void* value) {
    if(vector->Last==vector->End){const auto bits=reinterpret_cast<std::uint64_t>(value);leaf::Insert_Qword_Vector_TB(vector,vector->Last,&bits);}
    else *vector->Last++=value;
}
}
namespace leaf {
void* Place_Taskforce_Reinforcements_AAT(void* self,void* script,const float* target,float radius) {
    auto* neighbor=static_cast<NeighborMode_AAT*>(Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0x0>(),Game_AAT_Instance()));if(!neighbor)return nullptr;
    auto* task=static_cast<ReinforceTask_AAT*>(self);
    auto* player=static_cast<PlayerId_AAT*>(reimpl::original<void*(*)(void*)>(0x1405f7020)(task->Context));
    std::uint8_t lookupResult[0x18];const auto id=player->Id;
    auto* data=*static_cast<NeighborPlayer_AAT**>(Insert_Persistent_Units_QP(&neighbor->Players,lookupResult,&id));
    void* goals=static_cast<ReinforceContext_AAT*>(task->Context)->Owner->Goals;if(!goals)return nullptr;
    auto* ids=static_cast<game_stl::Vector<std::int32_t>*>(Collect_Owner_Unit_Ids_UB(goals,task->Key));
    if(ids->Last==ids->First){Lua_Warning_WA(script,"LandTaskForceClass::Reinforce -- taskforce has no reinforcements.");return nullptr;}
    void* scene=static_cast<ReinforceOwner_AAT*>(Get_Target_Child_Value_UB(task->Context))->Value->Value->Scene;
    // signature from call site 0x1406edae6: rcx scene, rax vector pointer, slot27.
    auto* sceneObjects=Slot_AAT<game_stl::Vector<void*>*(*)(void*)>(scene,27)(scene);
    if(data->Count!=static_cast<std::int32_t>(sceneObjects->Last-sceneObjects->First))return nullptr;
    auto* epoch=reinterpret_cast<Epoch_AAT**>(__readgsqword(0x58))[*reimpl::at<std::uint32_t>(0x140b3b9a0)];
    auto* objects=reimpl::at<game_stl::Vector<void*>>(0x140b3adc0);Initialize_Guard_AAT(0x140b3add8,0x1407fa910,epoch);
    if(objects->Last!=objects->First)objects->Last=objects->First;
    auto* types=reimpl::at<game_stl::Vector<void*>>(0x140b3ade0);Initialize_Guard_AAT(0x140b3adf8,0x1407fa7c0,epoch);
    if(types->Last!=types->First)types->Last=types->First;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(ids->Last-ids->First);++i) {
        const auto objectId=data->Ids[ids->First[i]];if(objectId==0x3fffff)continue;
        void* object=reimpl::original<void*(*)(void*,void*,std::uint32_t)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),Game_AAT_Instance(),objectId);
        if(!object)continue;Append_Placement_AAT(objects,object);Append_Placement_AAT(types,GameObject_Get_Effective_Type_OV(object));
    }
    auto* positions=reimpl::at<game_stl::Vector<PlacementPoint_AAT>>(0x140b3ae00);Initialize_Guard_AAT(0x140b3ae18,0x1407fa6a0,epoch);Resize_Uninitialized_Triples_SV(positions,0);
    // 0x1406eaf60 overwrites r8 before reading it; xmm2 radius is unused.
    const bool placed=Place_Units_Around_Candidates_UG(self,target,0,types,positions);(void)radius;
    void* status=Factory_ReinforceBlockStatus_Entry(0x81a);if(!status)return nullptr;
    player=static_cast<PlayerId_AAT*>(reimpl::original<void*(*)(void*)>(0x1405f7020)(task->Context));
    const auto budget=Index_Result_Minus_Clamped_Entry(Game_AAT_Instance()->Registry,player->Id);
    auto objectIndex=static_cast<std::int32_t>(objects->Last-objects->First)-1;
    std::uint32_t sentinel[3]={0x5d5e0b6b,0x5d5e0b6b,0x5d5e0b6b};
    Set_Plan_Host_MP(status,self,static_cast<std::uint32_t>(positions->Last-positions->First),placed?1:0,script,sentinel);
    for(std::uint32_t point=0;point<static_cast<std::uint64_t>(positions->Last-positions->First) && objectIndex>=0;++point,--objectIndex) {
        auto* object=static_cast<GameObjectClass*>(objects->First[objectIndex]);
        if(budget<Field_Pair_By_Index(GameObject_Get_Effective_Type_OV(object),1)){--point;continue;}
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),object?static_cast<SignalGeneratorClass*>(object):nullptr,&static_cast<ReinforceStatus_AAT*>(status)->Listener,0x19);
        if(!Place_Transport_Reinforcement_AAI(Game_AAT_Instance()->Registry,object->Unknown50,positions->First[point].V,object->OwnerIndex,1))continue;
        auto* type=static_cast<PlacementType_AAT*>(GameObject_Get_Effective_Type_OV(object));
        if(type->Count<1)Append_Type_And_Value_YK(self,type,0xffffffff);
        else if(type->Members[0].Type->Squadron) {
            const auto count=static_cast<std::int32_t>(std::ceil(static_cast<float>(type->Count)/static_cast<float>(type->SquadronSize)));
            for(std::int32_t j=0;j<count;++j)Append_Type_And_Value_YK(self,type,0xffffffff);
        } else for(std::int32_t j=0;j<type->Count;++j)Append_Type_And_Value_YK(self,type->Members[j].Type,0xffffffff);
    }
    auto* result=luascript::Alloc_Lua_Table();
    // signature from call sites 0x1406edf19/2f/3d/5d: rcx status,
    // slot0 AddRef and slot1 Release, result unused.
    Slot_AAT<void(*)(void*)>(status,0)(status);
    struct Result_AAT {std::uint8_t Pad00[0x10];game_stl::Vector<void*> Values;};static_assert(offsetof(Result_AAT,Values)==0x10);
    auto* values=&reinterpret_cast<Result_AAT*>(result)->Values;
    if(values->Last==values->End)Insert_Ref_Vector_TB(values,values->Last,&status);
    else {*values->Last=status;Slot_AAT<void(*)(void*)>(status,0)(status);++values->Last;}
    Slot_AAT<void(*)(void*)>(status,1)(status);return result;
}
REIMPL_REPLACE(0x1406ed9f0,leaf::Place_Taskforce_Reinforcements_AAT);
}

#include "game/leaf/leaf_acc/leaf_api_acc.hpp"
#include "game/leaf/leaf_acy/leaf_api_acy.hpp"
namespace {
struct DynamicStrings_AAT {void* Vtable;game_stl::String* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(DynamicStrings_AAT,Data)==8);static_assert(offsetof(DynamicStrings_AAT,Count)==0x10);static_assert(offsetof(DynamicStrings_AAT,Capacity)==0x14);
void Append_Changed_Name_AAT(game_stl::WString* text,game_stl::String* name,bool separator) {
    if(separator)leaf::Append_WString_ST(text,L", ",2);
    game_stl::WString wide;auto* result=static_cast<game_stl::WString*>(leaf::Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(name)));
    leaf::Append_WString_ST(text,result->c_str(),result->Size);game_stl::Tidy(&wide);
}
void Show_Changed_Dialog_AAT(game_stl::WString* text,void (*callback)(std::int32_t)) {
    // Show_Dialog_Box_VC copies the message into the GUI. Only the callback
    // must survive this call, so no original static strings or TLS are needed.
    game_stl::WString no{},empty{},yes{},caption{};
    no.Capacity=empty.Capacity=yes.Capacity=caption.Capacity=7;
    leaf::Assign_Wide_Text_TC(&no,L"TEXT_BUTTON_NO",14);
    leaf::Assign_Wide_Text_TC(&yes,L"TEXT_BUTTON_YES",15);
    leaf::Assign_Wide_Text_TC(&caption,L"TEXT_DATABASE_CHANGED",21);
    leaf::Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(callback),&caption,&yes,&empty,&no,text,nullptr,nullptr,nullptr,0);
    game_stl::Tidy(&caption);game_stl::Tidy(&yes);game_stl::Tidy(&empty);game_stl::Tidy(&no);
}
}
namespace leaf {
void Reload_Changed_Databases_And_Art_AAT() {
    if(*audio::Primary_Sound_Manager_Field<std::uint8_t,0x0>()==1)audio::Reload_SFX_Database(audio::Primary_Sound_Manager_Field<void,0x0>());
    if(*audio::Animation_Field<std::uint8_t,0x0>()==1)Reload_Animation_Sounds_XW(audio::Animation_Field<void,0x0>());
    if(*engine::ui::Primary_GUI_Field<std::uint8_t,0>()==1)Reload_Changed_GUI_XM(engine::ui::Primary_GUI_Field<void,0>());
    if(*engine::ui::Command_Bar_At<std::uint8_t,0x140b28568>()==1)Refresh_Command_Bar_AAI(engine::ui::Command_Bar_At<void,0x140b27f60>());
    if(engine::camera::Tactical_Database_Loaded()==1)engine::camera::Reload_Tactical_Database();
    if(*engine::graphics::Radar_Field<std::uint8_t,0x4ed>()==1)Reload_Changed_Radar_YZ(engine::graphics::Radar_Field<void,0x0>());
    if(auto& movies=engine::resources::Movies();movies.Enabled)engine::resources::Load_Movies(movies,movies.Filename);
    if(*engine::config::Game_Constants_Field<std::uint8_t,0x0>()==1)Refresh_Game_Constants_XB(engine::config::Game_Constants_Field<void,0x0>());
    if(*audio::Audio_Constants_Field<std::uint8_t,0x0>()==1)Check_Audio_Constants_Reload_WR(audio::Audio_Constants_Field<void,0x0>());
    if(engine::input::Mouse_Database().Loaded)Reload_Mouse_Database_XB(&engine::input::Mouse_Database());
    if(audio::Weather_Audio().Loaded==1)Reload_Weather_If_Changed_WS(static_cast<void*>(&audio::Weather_Audio()));
    if(*engine::ui::Primary_GUI_Field<std::uint8_t,0>()) {
        DynamicStrings_AAT changed;engine::modes::Install_Vector_Table(&changed,engine::modes::Vector_Kind::Strings);changed.Data=nullptr;changed.Count=0;changed.Capacity=0;
        const bool any=static_cast<std::uint8_t>(Collect_Changed_Files_TH(foundation::Type_Directory_Field<void,0x0>(),&changed))!=0;
        if(any && !engine::ui::Deferred_Dialog().Active) {
            game_stl::WString message{};message.Capacity=7;
            auto* text=&message;Assign_Wide_Text_TC(text,L"Changed: ",9);
            for(std::int32_t i=0;i<changed.Count;++i)Append_Changed_Name_AAT(text,&changed.Data[i],i!=0);
            Show_Changed_Dialog_AAT(text,Reload_Object_Types_On_Accept_ACC);
            game_stl::Tidy(text);
        }
        engine::modes::Install_Vector_Table(&changed,engine::modes::Vector_Kind::Strings);
        if(changed.Data) {
            if(changed.Capacity&0x80000000) {auto heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<BOOL(*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,changed.Data);}
            else Delete_Strings_KO(changed.Data,3);
        }
        if(*engine::ui::Primary_GUI_Field<std::uint8_t,0>()) {
            game_stl::Vector<game_stl::String> files{nullptr,nullptr,nullptr};
            void* cache=engine::ai::Get_Data_Manager();
            if(Collect_Changed_Files_UR(cache,&files) && !engine::ui::Deferred_Dialog().Active) {
                game_stl::WString message{};message.Capacity=7;
                auto* text=&message;Assign_Wide_Text_TC(text,L"Changed: ",9);
                for(std::uint32_t i=0;i<static_cast<std::uint64_t>(files.Last-files.First);++i)Append_Changed_Name_AAT(text,&files.First[i],i!=0);
                Show_Changed_Dialog_AAT(text,Reload_AI_Phase_Callback_ACY);
                game_stl::Tidy(text);
            }
            if(files.First) {for(auto* entry=files.First;entry!=files.Last;++entry)game_stl::Tidy(entry);game_stl::Free_Storage(&files);}
        }
    }
    if(*player_profile::Field<std::uint8_t>(&PlayerProfileClass::ShaderReloadingEnabled)) {
        game_stl::String destination;destination.Pointer=static_cast<char*>(game_stl::Game_New(0x20));destination.Size=16;destination.Capacity=31;std::memcpy(destination.Pointer,"data\\art\\shaders\000",17);
        game_stl::String source;source.Size=14;source.Capacity=15;std::memcpy(source.Buffer,"..\\art\\shaders\000",15);
        Copy_Shader_Directories_WI(&source,&destination);game_stl::Tidy(&source);game_stl::Tidy(&destination);Reload_Shaders_If_Enabled_RX(0);
    }
    if(*player_profile::Field<std::uint8_t>(&PlayerProfileClass::TextureReloadingEnabled)) {
        game_stl::String destination;destination.Pointer=static_cast<char*>(game_stl::Game_New(0x20));destination.Size=17;destination.Capacity=31;std::memcpy(destination.Pointer,"Data\\Art\\Textures\000",18);
        game_stl::String source;source.Size=15;source.Capacity=15;std::memcpy(source.Buffer,"..\\Art\\Textures\000",16);
        Copy_Art_VW(&source,&destination,0);game_stl::Tidy(&source);game_stl::Tidy(&destination);Reload_Textures_If_Enabled_SZ(0);
    }
    // signature from call site 0x140067410: rcx active GameModeClass,
    // slot41, result unused; prior calls clobber other volatile registers.
    if(auto* game=Game_AAT_Instance())Slot_AAT<void(*)(void*)>(game,41)(game);
}
REIMPL_REPLACE(0x140066980,leaf::Reload_Changed_Databases_And_Art_AAT);
}

namespace {
struct FleetTravel_AAT {std::uint64_t Pad00;float Destination[3];float Velocity[3];std::uint8_t Pad20[0x18];float Euler[3];std::uint8_t Pad44[0x3c];std::uint32_t PathIndex;std::uint8_t Pad84[0x34];game_stl::Vector<std::uint32_t> Path;};
static_assert(offsetof(FleetTravel_AAT,Destination)==8);static_assert(offsetof(FleetTravel_AAT,Velocity)==0x14);static_assert(offsetof(FleetTravel_AAT,Euler)==0x38);static_assert(offsetof(FleetTravel_AAT,PathIndex)==0x80);static_assert(offsetof(FleetTravel_AAT,Path)==0xb8);
struct FleetData_AAT {std::uint8_t Pad00[0x4c];std::uint32_t Preferred;std::uint8_t Pad50[0x2c];std::uint8_t Incoming;std::uint8_t Pad7d[0x19];std::uint8_t Traveling;};
static_assert(offsetof(FleetData_AAT,Preferred)==0x4c);static_assert(offsetof(FleetData_AAT,Incoming)==0x7c);static_assert(offsetof(FleetData_AAT,Traveling)==0x96);
struct FleetObject_AAT {std::uint8_t Pad00[0x78];float Position[3];float Euler[3];std::uint8_t Pad90[0x18];FleetTravel_AAT* Travel;std::uint8_t Padb0[0x10];FleetData_AAT* Fleet;std::uint8_t Padc8[0x26d];std::uint8_t PlanetFlag;};
static_assert(offsetof(FleetObject_AAT,Position)==0x78);static_assert(offsetof(FleetObject_AAT,Euler)==0x84);static_assert(offsetof(FleetObject_AAT,Travel)==0xa8);static_assert(offsetof(FleetObject_AAT,Fleet)==0xc0);static_assert(offsetof(FleetObject_AAT,PlanetFlag)==0x335);
struct FleetPlayer_AAT {std::uint8_t Pad00[0x62];std::uint8_t Disabled;std::uint8_t Pad63[5];struct Options {std::uint8_t Pad00[0x10b];std::uint8_t ContinueTravel;}* Settings;};
static_assert(offsetof(FleetPlayer_AAT,Disabled)==0x62);static_assert(offsetof(FleetPlayer_AAT,Settings)==0x68);static_assert(offsetof(FleetPlayer_AAT::Options,ContinueTravel)==0x10b);
struct FleetBehavior_AAT {std::uint8_t Pad00[0x28];void* Object;};static_assert(offsetof(FleetBehavior_AAT,Object)==0x28);
struct FleetStory_AAT {std::uint8_t Pad00[0xa0];std::uint8_t Story;};static_assert(offsetof(FleetStory_AAT,Story)==0xa0);
void* Fleet_Target_AAT(void* behavior,void* object){return gameobject::Fleet_Target(behavior,object);}
void* Fleet_Tether_AAT(void* behavior,void* object){return reimpl::original<void*(*)(void*,void*)>(0x140432c50)(behavior,object);}
FleetPlayer_AAT* Fleet_Player_AAT(GameObjectClass* object){return static_cast<FleetPlayer_AAT*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),object->OwnerIndex));}
void Fleet_Merge_Story_AAT(){leaf::Post_Generic_Story_Trigger_UR(&reinterpret_cast<FleetStory_AAT*>(Game_AAT_Instance())->Story,"merge_fleets");}
}
namespace leaf {
std::uint32_t Update_Fleet_Travel_AAT(void* self,void* target,std::uint32_t frame) {
    static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(target),static_cast<std::int32_t>(frame));
    auto* object=static_cast<GameObjectClass*>(target);auto* travelObject=static_cast<FleetObject_AAT*>(target);auto* travel=travelObject->Travel;
    if(!travel || !object->Type)return 0x650000;
    // GameObjectClass slot2 Query_Interface: rcx object, edx4 (fleet),
    // calls at 0x14056a242/314, edx3 (planetary) at 0x14056a53d/aa74.
    void* fleet=Slot_AAT<void*(*)(void*,std::uint32_t)>(target,2)(target,4);
    const float speed=Get_Resource_Value_SF(fleet,target);
    float position[3];std::memcpy(position,travelObject->Position,sizeof position);
    float delta[3]={travel->Destination[0]-position[0],travel->Destination[1]-position[1],travel->Destination[2]-position[2]};
    const float distance=foundation::Square_Root((delta[1]*delta[1]+delta[0]*delta[0])+delta[2]*delta[2]);
    if(travel->Euler[0]!=travelObject->Euler[0] || travel->Euler[1]!=travelObject->Euler[1] || travel->Euler[2]!=travelObject->Euler[2]) {
        float euler[3];std::memcpy(euler,travel->Euler,sizeof euler);Set_Object_Position_Pair(target,euler);return 0x650000;
    }
    fleet=Slot_AAT<void*(*)(void*,std::uint32_t)>(target,2)(target,4);
    if(!Fleet_Target_AAT(fleet,target))return 0x650000;
    if(travel->Destination[0]!=position[0] || travel->Destination[1]!=position[1] || travel->Destination[2]!=position[2]) {
        normalize_constraint_vector(delta);float euler[3];Direction_To_Euler_BV(euler,position,travel->Destination);
        euler[2]+=180.0f;if(euler[2]>=360.0f)euler[2]-=360.0f;euler[1]=-euler[1];
        if(euler[0]!=travelObject->Euler[0] || euler[1]!=travelObject->Euler[1] || euler[2]!=travelObject->Euler[2]) {
            std::memcpy(travel->Euler,euler,sizeof euler);reimpl::original<void(*)(void*,void*,void*)>(0x140569fa0)(self,target,travel);
        }
        if(distance!=0.0f) {travel->Velocity[0]=delta[0]*speed;travel->Velocity[1]=delta[1]*speed;travel->Velocity[2]=delta[2]*speed;}
    }
    position[2]+=travel->Velocity[2];position[0]+=travel->Velocity[0];position[1]+=travel->Velocity[1];
    const float dx=travel->Destination[0]-position[0],dy=travel->Destination[1]-position[1],dz=travel->Destination[2]-position[2];
    const float remaining=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
    const float velocityLength=foundation::Vector_Length3(travel->Velocity);
    // COMISS twice speed,remaining; JBE includes unordered: NaN moves normally.
    if(!(velocityLength*2.0f>remaining)) {Set_Position_Refresh(object,position,0);return 0x650000;}
    std::memcpy(position,travel->Destination,sizeof position);
    void* planet;
    if(travel->Path.Last==travel->Path.First)planet=Fleet_Target_AAT(fleet,target);
    else {const auto id=travel->Path.First[++travel->PathIndex];auto* mode=static_cast<Game_AAT*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));planet=collision::Find_Object_By_Id(mode->Registry,id);}
    void* production=Slot_AAT<void*(*)(void*,std::uint32_t)>(planet,2)(planet,3);
    if(Planet_Corruption_Allows_Target_CL(production,planet,target)){Update_Fleet_Tether_YS(self,target,planet);return 0x650000;}
    bool attached=Attach_Fleet_To_Planet_XL(fleet,target,planet,-2,0);
    void* current=Fleet_Target_AAT(fleet,target);bool continueTravel=false;
    if(!current)continueTravel=!attached;
    else if(attached && planet!=current) {
        auto* player=Fleet_Player_AAT(object);auto* options=player?player->Settings:nullptr;continueTravel=options->ContinueTravel!=0;
    }
    if((!current && attached) || (current && attached && planet==current)) {
        auto* player=Fleet_Player_AAT(object);
        if( ::players::Control_Source_Present<std::uint8_t, void*>(player)==1 && !player->Disabled && travelObject->Fleet->Traveling && Pay_Contained_Object_Cost_PL(fleet,planet)) {
            attached=false;continueTravel=planet!=current;
        }
    } else if(!attached && current && planet!=current)continueTravel=true;
    if(continueTravel) {
        Detach_Fleet_At_Planet_ZE(fleet,target,planet);
        const auto id=travel->Path.First[travel->PathIndex+1];auto* mode=static_cast<Game_AAT*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));void* next=collision::Find_Object_By_Id(mode->Registry,id);
        float first[3],second[3];Offset_Endpoints_By_Model_Extent_CM(self,planet,next,first,second);Set_Position_Refresh(object,first,0);
        travel->Destination[0]=second[0];travel->Destination[2]=second[2];travel->Destination[1]=second[1];
        auto* player=Fleet_Player_AAT(object);void* options=player?player->Settings:nullptr;
        const float modifier=Get_Object_Pair_Modifier_MC(target,options,planet,next);const float scale=Get_Object_Scale_SE(fleet,target);Set_Contained_Float_SD(fleet,target,scale*modifier);return 0x650000;
    }
    Set_Contained_Float_SD(fleet,target,0.0f);Set_Fleet_Tether_Target_YL(fleet,target,nullptr,0);
    if(travel->Path.Last!=travel->Path.First)travel->Path.Last=travel->Path.First;
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(),static_cast<SignalGeneratorClass*>(object),10,0);
    auto* fleetData=travelObject->Fleet;fleetData->Traveling=0;
    auto* behavior=static_cast<FleetBehavior_AAT*>(fleet);
    if(!attached) {
        if(static_cast<std::uint8_t>(Get_Object_Gate(target))==1) {
            void* owner=Planetary_Find_Owner_NF(production);
            if(static_cast<std::uint8_t>(Selection_Matches_Masks_OW(fleet,behavior->Object)) && Fleet_Tether_AAT(fleet,behavior->Object)==planet)Dispatch_Planet_Fleet_Events_QT(fleet,target);
            else if(owner)Fleet_Player_AAT(object);
        } else if(static_cast<std::uint8_t>(Selection_Matches_Masks_OW(fleet,behavior->Object)) && Fleet_Tether_AAT(fleet,behavior->Object)==planet)Dispatch_Planet_Fleet_Events_QT(fleet,target);
        auto slot=reimpl::original<std::int32_t(*)(void*,void*)>(0x140432760)(fleet,behavior->Object);Set_Sub_C0_Value_90(fleet,target,0xfffffffe);
        const bool chosen=slot==-2;
        if(chosen)slot=static_cast<std::int32_t>(Choose_Unused_Object_Mode_NL(production,planet,target,fleetData->Preferred));
        if(slot>=0) {
            void* merge=nullptr;
            if(!chosen) {
                DynamicPointers_AAT contents;engine::modes::Install_Vector_Table(&contents,engine::modes::Vector_Kind::Object_Pointers);contents.Data=nullptr;contents.Count=0;contents.Capacity=0;
                Collect_Objects_By_Tag_BU(production,planet,slot,&contents);
                if(contents.Count>0){if(slot==0)Fleet_Merge_Story_AAT();else merge=contents.Data[0];}
                engine::modes::Install_Vector_Table(&contents,engine::modes::Vector_Kind::Object_Pointers);Free_Dynamic_AAT(contents.Data,contents.Capacity);
            }
            Set_Fleet_Slot_XL(fleet,target,planet,slot);
            if(merge && merge!=target){Fleet_Merge_Story_AAT();Transfer_Fleet_Contents_AAG(fleet,merge,target);}
        }
        void* ability=reimpl::original<void*(*)(void*,void*)>(0x140432740)(fleet,behavior->Object);
        if(ability){Queue_Special_Ability_SZ(engine::ui::Command_Bar_At<void,0x140b27f60>(),ability,planet);reimpl::original<void(*)(void*,void*,void*)>(0x1404355a0)(fleet,target,nullptr);}
        if(!static_cast<std::uint8_t>(Get_Owned_Flag_SG(fleet,behavior->Object)))return 0x650000;
        Set_Behavior_Enabled_SA(fleet,target,0);Dispatch_Planet_Fleet_Events_QT(fleet,target);
    } else {
        Set_Behavior_Enabled_SA(fleet,target,0);reimpl::original<void(*)(void*,void*,void*)>(0x1404355a0)(fleet,target,nullptr);
        if(static_cast<std::uint8_t>(Selection_Matches_Masks_OW(fleet,behavior->Object)) && Fleet_Tether_AAT(fleet,behavior->Object)==planet)Dispatch_Planet_Fleet_Events_QT(fleet,target);
        else {
            Debug_Printf("%s: Adding nearby incoming fleets to planet...\012",static_cast<BaseType_AAT*>(static_cast<Object_AAT*>(planet)->Type)->Name.c_str());Prepare_Nearby_Fleet_Conflict_YY(self,target,planet);
            Debug_Printf("%s: ...Done adding nearby incoming fleets to planet.\012",static_cast<BaseType_AAT*>(static_cast<Object_AAT*>(planet)->Type)->Name.c_str());
            const auto slot=static_cast<std::int32_t>(Choose_Unused_Object_Mode_NL(production,planet,target,fleetData->Preferred));if(slot>=0)Set_Fleet_Slot_XL(fleet,target,planet,slot);
            auto* data=travelObject->Fleet;
            if(static_cast<FleetObject_AAT*>(planet)->PlanetFlag!=0xff){void* productionNow=Slot_AAT<void*(*)(void*,std::uint32_t)>(planet,2)(planet,3);if(productionNow)reimpl::original<void(*)(void*)>(0x1403fa9c0)(productionNow);}
            if(data)data->Incoming=1;
            Initiate_Space_Conflict_YE(object->Mode,planet,object->OwnerIndex,-1,nullptr,0);
        }
    }
    return 0x650000;
}
REIMPL_REPLACE(0x14056a1e0,leaf::Update_Fleet_Travel_AAT);
}
