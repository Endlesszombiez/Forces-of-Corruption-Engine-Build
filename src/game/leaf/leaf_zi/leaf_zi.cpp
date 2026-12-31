#include "game/application/development_session.hpp"
#include "game/simulation/work_profile.hpp"
#include "game/ability/slice_return.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include <cstdio>
#include <string>
#include "game/gameobject/registry_resources.hpp"
#include "game/render/mesh_additive.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/leaf/leaf_ae/entry12_lookup.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/gameobject/lifetime_resources.hpp"
#include "game/gameobject/team_types.hpp"
#include "game/leaf/leaf_ge/membership_bridge.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/lua/cleanup.hpp"
#include "game/leaf/leaf_aat/leaf_api_aat.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/render/radar_database.hpp"
#include "game/render/surface_fx_database.hpp"
#include "game/ui/tooltip.hpp"
#include "game/config/game_constants.hpp"
#include "game/lua/cleanup.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
class GameObjectClass;
std::int32_t Get_Object_Movement_Layer(GameObjectClass*,std::uint8_t);
#include "game/simulation/random_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/gameobject/delayed_damage.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/foundation/save_load_state.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/render/model_access.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
// Game-object creation, destruction and respawn closure (round 123).
#include "core/hook.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_nc/leaf_api_nc.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <intrin.h>
#include <windows.h>

namespace {
using I = std::int32_t;
using U = std::uint32_t;
using B = std::uint8_t;
using Q = std::uintptr_t;
struct Vec_ZI { float X, Y, Z; };
static_assert(sizeof(Vec_ZI) == 12);
struct Matrix_ZI { float M[3][4]; };
static_assert(sizeof(Matrix_ZI) == 0x30);
struct Object_ZI;
struct Type_ZI;
struct RefNode_ZI { RefNode_ZI* Next; RefNode_ZI* Prev; void* Owner; void* Member; };
static_assert(offsetof(RefNode_ZI, Prev) == 8);
static_assert(offsetof(RefNode_ZI, Member) == 0x18);
struct RefList_ZI {
    void* VTable; RefNode_ZI Head; Q Unused; I Count; I Enabled; I Magic; I Pad; Q Tail;
};
static_assert(offsetof(RefList_ZI, Head) == 8);
static_assert(offsetof(RefList_ZI, Count) == 0x30);
static_assert(sizeof(RefList_ZI) == 0x48);
struct PtrVector_ZI { void* VTable; Object_ZI** Items; I Count; U Capacity; };
static_assert(offsetof(PtrVector_ZI, Items) == 8);
static_assert(offsetof(PtrVector_ZI, Count) == 0x10);
static_assert(offsetof(PtrVector_ZI, Capacity) == 0x14);
static_assert(sizeof(PtrVector_ZI) == 0x18);
struct TypeEntry_ZI { Q Key; Type_ZI* Type; };
static_assert(sizeof(TypeEntry_ZI) == 0x10);
struct Record16_ZI { void* Type; I Owner; U Padding; };
static_assert(sizeof(Record16_ZI) == 16);
struct Record56_ZI { B Storage[0x38]; };

// Local layout: fields and widths read by the assigned disassembly.
struct Type_ZI {
    B Pad_0[0x13];
    B Hero;
    B NamedHero;
    B Pad_15[0x1];
    B DestroyContainer;
    B Pad_17[0x12];
    B Space;
    B Land;
    B Pad_2b[0x10];
    B Strategic;
    B Pad_3c[0x5];
    B Cull;
    B CullDead;
    B Pad_43[0xa];
    B TrackLoss;
    B Pad_4e[0x4];
    B SpecialList;
    B Pad_53[0x1];
    B Excluded54;
    B Pad_55[0x1];
    B Excluded56;
    B Excluded57;
    B Pad_58[0xf];
    B Group;
    B Pad_68[0x2a];
    B KeepBehavior20;
    B DefaultAnimation;
    B Pad_94[0x5];
    B DestroyOnBuildLoss;
    B Pad_9a[0x2c];
    B CountOwner;
    B Pad_c7[0x5];
    B ResetBuildPosition;
    B Pad_cd[0x4];
    B DeathMotion;
    B Pad_d2[0x16];
    B AffectSelf;
    B Pad_e9[0xf];
    game_stl::String Name;
    B Pad_118[0x130];
    void* Sound;
    B Pad_250[0x1e0];
    Type_ZI* DeathObject;
    B Pad_438[0x8];
    void* Effect;
    B Pad_448[0x94];
    float ProjectileHeight;
    B Pad_4e0[0x110];
    game_stl::String VisualName;
    B Pad_610[0x3c];
    float TimedValue;
    B Pad_650[0x308];
    TypeEntry_ZI* LandTypes;
    I LandCount;
    B Pad_964[0x14];
    TypeEntry_ZI* SpaceTypes;
    I SpaceCount;
    B Pad_984[0x11c];
    game_stl::String* BonesFirst;
    game_stl::String* BonesLast;
    B Pad_ab0[0x10];
    float* RadiusValues;
    I RadiusCount;
    B Pad_acc[0x18c];
    game_stl::String DamageAnimation;
    B Pad_c78[0xc8];
    TypeEntry_ZI* Projectiles;
    I ProjectileCount;
    B Pad_d4c[0x324];
    void* DeathSound;
    B Pad_1078[0x1b8];
    void* OwnerDeathSound;
    B Pad_1238[0x410];
    Q CategoryMask;
    B Pad_1650[0x38];
    I QueryMask;
    B Pad_168c[0x50];
    I Kind;
    B Pad_16e0[0x3ac];
    float SpawnAngle;
    float SpawnDistance;
    B Pad_1a94[0x29c];
    void* SpawnFirst;
    void* SpawnLast;
    B Pad_1d40[0x8];
    I SpawnMin;
    I SpawnMax;
    B Pad_1d50[0xa8];
    float Value1df8;
    B Pad_1dfc[0x24];
    float Value1e20;
    B Pad_1e24[0x20];
    I GroupSize;
    B Pad_1e48[0x10];
    Type_ZI* GroupType;
    B Pad_1e60[0x1a8];
    Type_ZI* RespawnType;
    B Pad_2010[0x110];
    I RefreshOwners;
    B Pad_2124[0x14];
    I CollisionIndex;
    B Pad_213c[0x94];
    float DeathSpawn;
    B Pad_21d4[0x20];
    float Value21f4;
    B Pad_21f8[0x1f0];
    float AbilityValue;
    float OwnerCounterValue;
};
static_assert(offsetof(Type_ZI, Hero) == 0x13);
static_assert(offsetof(Type_ZI, NamedHero) == 0x14);
static_assert(offsetof(Type_ZI, DestroyContainer) == 0x16);
static_assert(offsetof(Type_ZI, Space) == 0x29);
static_assert(offsetof(Type_ZI, Land) == 0x2a);
static_assert(offsetof(Type_ZI, Strategic) == 0x3b);
static_assert(offsetof(Type_ZI, Cull) == 0x41);
static_assert(offsetof(Type_ZI, CullDead) == 0x42);
static_assert(offsetof(Type_ZI, TrackLoss) == 0x4d);
static_assert(offsetof(Type_ZI, SpecialList) == 0x52);
static_assert(offsetof(Type_ZI, Excluded54) == 0x54);
static_assert(offsetof(Type_ZI, Excluded56) == 0x56);
static_assert(offsetof(Type_ZI, Excluded57) == 0x57);
static_assert(offsetof(Type_ZI, Group) == 0x67);
static_assert(offsetof(Type_ZI, KeepBehavior20) == 0x92);
static_assert(offsetof(Type_ZI, DefaultAnimation) == 0x93);
static_assert(offsetof(Type_ZI, DestroyOnBuildLoss) == 0x99);
static_assert(offsetof(Type_ZI, CountOwner) == 0xc6);
static_assert(offsetof(Type_ZI, ResetBuildPosition) == 0xcc);
static_assert(offsetof(Type_ZI, DeathMotion) == 0xd1);
static_assert(offsetof(Type_ZI, AffectSelf) == 0xe8);
static_assert(offsetof(Type_ZI, Name) == 0xf8);
static_assert(offsetof(Type_ZI, Sound) == 0x248);
static_assert(offsetof(Type_ZI, DeathObject) == 0x430);
static_assert(offsetof(Type_ZI, Effect) == 0x440);
static_assert(offsetof(Type_ZI, ProjectileHeight) == 0x4dc);
static_assert(offsetof(Type_ZI, VisualName) == 0x5f0);
static_assert(offsetof(Type_ZI, TimedValue) == 0x64c);
static_assert(offsetof(Type_ZI, LandTypes) == 0x958);
static_assert(offsetof(Type_ZI, LandCount) == 0x960);
static_assert(offsetof(Type_ZI, SpaceTypes) == 0x978);
static_assert(offsetof(Type_ZI, SpaceCount) == 0x980);
static_assert(offsetof(Type_ZI, BonesFirst) == 0xaa0);
static_assert(offsetof(Type_ZI, BonesLast) == 0xaa8);
static_assert(offsetof(Type_ZI, RadiusValues) == 0xac0);
static_assert(offsetof(Type_ZI, RadiusCount) == 0xac8);
static_assert(offsetof(Type_ZI, DamageAnimation) == 0xc58);
static_assert(offsetof(Type_ZI, Projectiles) == 0xd40);
static_assert(offsetof(Type_ZI, ProjectileCount) == 0xd48);
static_assert(offsetof(Type_ZI, DeathSound) == 0x1070);
static_assert(offsetof(Type_ZI, OwnerDeathSound) == 0x1230);
static_assert(offsetof(Type_ZI, CategoryMask) == 0x1648);
static_assert(offsetof(Type_ZI, QueryMask) == 0x1688);
static_assert(offsetof(Type_ZI, Kind) == 0x16dc);
static_assert(offsetof(Type_ZI, SpawnAngle) == 0x1a8c);
static_assert(offsetof(Type_ZI, SpawnDistance) == 0x1a90);
static_assert(offsetof(Type_ZI, SpawnFirst) == 0x1d30);
static_assert(offsetof(Type_ZI, SpawnLast) == 0x1d38);
static_assert(offsetof(Type_ZI, SpawnMin) == 0x1d48);
static_assert(offsetof(Type_ZI, SpawnMax) == 0x1d4c);
static_assert(offsetof(Type_ZI, Value1df8) == 0x1df8);
static_assert(offsetof(Type_ZI, Value1e20) == 0x1e20);
static_assert(offsetof(Type_ZI, GroupSize) == 0x1e44);
static_assert(offsetof(Type_ZI, GroupType) == 0x1e58);
static_assert(offsetof(Type_ZI, RespawnType) == 0x2008);
static_assert(offsetof(Type_ZI, RefreshOwners) == 0x2120);
static_assert(offsetof(Type_ZI, CollisionIndex) == 0x2138);
static_assert(offsetof(Type_ZI, DeathSpawn) == 0x21d0);
static_assert(offsetof(Type_ZI, Value21f4) == 0x21f4);
static_assert(offsetof(Type_ZI, AbilityValue) == 0x23e8);
static_assert(offsetof(Type_ZI, OwnerCounterValue) == 0x23ec);

// Local layout: fields and widths read by the assigned disassembly.
struct Object_ZI {
    void** VTable;
    B Pad_8[0x10];
    B ReferenceMember[0x10];
    B CullMember[0x10];
    B SignalMember[0x18];
    I Id;
    B Pad_54[0x4];
    I Owner;
    float Health;
    Record56_ZI* RecordsFirst;
    Record56_ZI* RecordsLast;
    B Pad_70[0x8];
    Vec_ZI Position;
    Vec_ZI Orientation;
    B Pad_90[0x18];
    void* Locomotor;
    B Pad_b0[0x8];
    void* Planet;
    B Pad_c0[0x28];
    void* Projectile;
    B Pad_f0[0x8];
    void* Flagship;
    void* Ability;
    B Pad_108[0x8];
    void* Team;
    B Pad_118[0x38];
    void* Build;
    B Pad_158[0x28];
    void* Thief;
    B Pad_188[0x48];
    void* Death;
    B Pad_1d8[0x8];
    void* Capture;
    B Pad_1e8[0x18];
    void* Radar;
    B Pad_208[0x40];
    Matrix_ZI Transform;
    void** Behaviors;
    B Pad_280[0x8];
    std::int8_t BehaviorCount;
    B Pad_289[0xf];
    Type_ZI* Type;
    void* Render;
    B Pad_2a8[0x8];
    Object_ZI* Link;
    void* Registry;
    void* DeathObject;
    B Pad_2c8[0x8];
    PtrVector_ZI* HardPoints;
    void* Attachment;
    B Pad_2e0[0x50];
    std::int8_t Killer;
    B Pad_331[0x2];
    std::int8_t Marker1;
    std::int8_t Marker334;
    std::int8_t Marker335;
    std::int8_t SquadronMarker;
    std::int8_t TransportMarker;
    B Pad_338[0x10];
    std::int8_t TeamMarker;
    B Pad_349[0x3];
    std::int8_t Marker34c;
    B Pad_34d[0xe];
    std::int8_t BuildMarker;
    B Pad_35c[0x2];
    std::int8_t Marker35e;
    B Pad_35f[0x9];
    std::int8_t Marker368;
    B Pad_369[0x2];
    std::int8_t Marker36b;
    B Pad_36c[0x3];
    std::int8_t CaptureMarker;
    B Pad_370[0x11];
    std::int8_t Marker381;
    std::int8_t Marker382;
    B Pad_383[0x5];
    std::int8_t Marker388;
    B Pad_389[0x5];
    std::int8_t HardPointMarker;
    B Pad_38f[0x2];
    std::int8_t Marker391;
    std::int8_t Marker392;
    B Pad_393[0x4];
    std::int8_t TransferMarker;
    B Pad_398[0x8];
    B Flags;
    B Flags1;
    B Flags2;
    B Pad_3a3[0x5];
    I Value3a8;
    B Pad_3ac[0x1f];
    B Flag3cb;
    B Pad_3cc[0x2e4];
    void* Pending;
};
static_assert(offsetof(Object_ZI, VTable) == 0x0);
static_assert(offsetof(Object_ZI, ReferenceMember) == 0x18);
static_assert(offsetof(Object_ZI, CullMember) == 0x28);
static_assert(offsetof(Object_ZI, SignalMember) == 0x38);
static_assert(offsetof(Object_ZI, Id) == 0x50);
static_assert(offsetof(Object_ZI, Owner) == 0x58);
static_assert(offsetof(Object_ZI, Health) == 0x5c);
static_assert(offsetof(Object_ZI, RecordsFirst) == 0x60);
static_assert(offsetof(Object_ZI, RecordsLast) == 0x68);
static_assert(offsetof(Object_ZI, Position) == 0x78);
static_assert(offsetof(Object_ZI, Orientation) == 0x84);
static_assert(offsetof(Object_ZI, Locomotor) == 0xa8);
static_assert(offsetof(Object_ZI, Planet) == 0xb8);
static_assert(offsetof(Object_ZI, Projectile) == 0xe8);
static_assert(offsetof(Object_ZI, Flagship) == 0xf8);
static_assert(offsetof(Object_ZI, Ability) == 0x100);
static_assert(offsetof(Object_ZI, Team) == 0x110);
static_assert(offsetof(Object_ZI, Build) == 0x150);
static_assert(offsetof(Object_ZI, Thief) == 0x180);
static_assert(offsetof(Object_ZI, Death) == 0x1d0);
static_assert(offsetof(Object_ZI, Capture) == 0x1e0);
static_assert(offsetof(Object_ZI, Radar) == 0x200);
static_assert(offsetof(Object_ZI, Transform) == 0x248);
static_assert(offsetof(Object_ZI, Behaviors) == 0x278);
static_assert(offsetof(Object_ZI, BehaviorCount) == 0x288);
static_assert(offsetof(Object_ZI, Type) == 0x298);
static_assert(offsetof(Object_ZI, Render) == 0x2a0);
static_assert(offsetof(Object_ZI, Link) == 0x2b0);
static_assert(offsetof(Object_ZI, Registry) == 0x2b8);
static_assert(offsetof(Object_ZI, DeathObject) == 0x2c0);
static_assert(offsetof(Object_ZI, HardPoints) == 0x2d0);
static_assert(offsetof(Object_ZI, Attachment) == 0x2d8);
static_assert(offsetof(Object_ZI, Killer) == 0x330);
static_assert(offsetof(Object_ZI, Marker1) == 0x333);
static_assert(offsetof(Object_ZI, Marker334) == 0x334);
static_assert(offsetof(Object_ZI, Marker335) == 0x335);
static_assert(offsetof(Object_ZI, SquadronMarker) == 0x336);
static_assert(offsetof(Object_ZI, TransportMarker) == 0x337);
static_assert(offsetof(Object_ZI, TeamMarker) == 0x348);
static_assert(offsetof(Object_ZI, Marker34c) == 0x34c);
static_assert(offsetof(Object_ZI, BuildMarker) == 0x35b);
static_assert(offsetof(Object_ZI, Marker35e) == 0x35e);
static_assert(offsetof(Object_ZI, Marker368) == 0x368);
static_assert(offsetof(Object_ZI, Marker36b) == 0x36b);
static_assert(offsetof(Object_ZI, CaptureMarker) == 0x36f);
static_assert(offsetof(Object_ZI, Marker381) == 0x381);
static_assert(offsetof(Object_ZI, Marker382) == 0x382);
static_assert(offsetof(Object_ZI, Marker388) == 0x388);
static_assert(offsetof(Object_ZI, HardPointMarker) == 0x38e);
static_assert(offsetof(Object_ZI, Marker391) == 0x391);
static_assert(offsetof(Object_ZI, Marker392) == 0x392);
static_assert(offsetof(Object_ZI, TransferMarker) == 0x397);
static_assert(offsetof(Object_ZI, Flags) == 0x3a0);
static_assert(offsetof(Object_ZI, Flags1) == 0x3a1);
static_assert(offsetof(Object_ZI, Flags2) == 0x3a2);
static_assert(offsetof(Object_ZI, Value3a8) == 0x3a8);
static_assert(offsetof(Object_ZI, Flag3cb) == 0x3cb);
static_assert(offsetof(Object_ZI, Pending) == 0x6b0);

// Local layout: fields and widths read by the assigned disassembly.
struct Mode_ZI {
    void** VTable;
    B Pad_8[0x10];
    void* Tactical;
    void* Strategic;
    void* Story;
    B Pad_30[0x70];
    B StoryEvents[8];
    B Pad_a8[0x160];
    game_stl::Vector<Record16_ZI> Destroyed;
};
static_assert(offsetof(Mode_ZI, VTable) == 0x0);
static_assert(offsetof(Mode_ZI, Tactical) == 0x18);
static_assert(offsetof(Mode_ZI, Strategic) == 0x20);
static_assert(offsetof(Mode_ZI, Story) == 0x28);
static_assert(offsetof(Mode_ZI, StoryEvents) == 0xa0);
static_assert(offsetof(Mode_ZI, Destroyed) == 0x208);

// Local layout: fields and widths read by the assigned disassembly.
struct Owner_ZI {
    B Pad_0[0x4c];
    I Index;
    B Pad_50[0x18];
    void* Faction;
    B Pad_70[0x14];
    I Count84;
    B Pad_88[0x3c8];
    I Counter;
};
static_assert(offsetof(Owner_ZI, Index) == 0x4c);
static_assert(offsetof(Owner_ZI, Faction) == 0x68);
static_assert(offsetof(Owner_ZI, Count84) == 0x84);
static_assert(offsetof(Owner_ZI, Counter) == 0x450);

// Local layout: fields and widths read by the assigned disassembly.
struct HardPoint_ZI {
    B Pad_0[0x10];
    Object_ZI* Object;
    I Index;
    B Pad_1c[0x4];
    void* Type;
    float Health;
    I Bone;
    I Meshes;
    I DeathMeshes;
    I AlternateBone;
};
static_assert(offsetof(HardPoint_ZI, Object) == 0x10);
static_assert(offsetof(HardPoint_ZI, Index) == 0x18);
static_assert(offsetof(HardPoint_ZI, Type) == 0x20);
static_assert(offsetof(HardPoint_ZI, Health) == 0x28);
static_assert(offsetof(HardPoint_ZI, Bone) == 0x2c);
static_assert(offsetof(HardPoint_ZI, Meshes) == 0x30);
static_assert(offsetof(HardPoint_ZI, DeathMeshes) == 0x34);
static_assert(offsetof(HardPoint_ZI, AlternateBone) == 0x38);

struct Registry_ZI {
    B Pad_0[0x20];
    void* Mode;
    B Pad_28[0x10];
    RefList_ZI Objects;
    B Map[0x48];
    RefList_ZI* Owners;
    B* CullOwners;
    void* CullAll;
    void* CullChildren;
    B Pad_e8[0xe0];
    RefList_ZI TargetEffects;
    RefList_ZI Timed;
    RefList_ZI Special;
    RefList_ZI Marker334;
    RefList_ZI Values;
    RefList_ZI Marker368;
    RefList_ZI Transfer;
    PtrVector_ZI Marker35e;
    B Pad_3d8[0x30];
    RefList_ZI Behavior74;
    B Pad_450[0x108];
    void* CullFiltered;
    RefList_ZI Marker335;
    RefList_ZI Heroes;
    B Pad_5f0[0x4c];
    B OwnerColor;
};
static_assert(offsetof(Registry_ZI,Mode)==0x20);
static_assert(offsetof(Registry_ZI,Objects)==0x38);
static_assert(offsetof(Registry_ZI,Map)==0x80);
static_assert(offsetof(Registry_ZI,Owners)==0xc8);
static_assert(offsetof(Registry_ZI,CullOwners)==0xd0);
static_assert(offsetof(Registry_ZI,CullAll)==0xd8);
static_assert(offsetof(Registry_ZI,CullChildren)==0xe0);
static_assert(offsetof(Registry_ZI,TargetEffects)==0x1c8);
static_assert(offsetof(Registry_ZI,Timed)==0x210);
static_assert(offsetof(Registry_ZI,Special)==0x258);
static_assert(offsetof(Registry_ZI,Marker334)==0x2a0);
static_assert(offsetof(Registry_ZI,Values)==0x2e8);
static_assert(offsetof(Registry_ZI,Marker368)==0x330);
static_assert(offsetof(Registry_ZI,Transfer)==0x378);
static_assert(offsetof(Registry_ZI,Marker35e)==0x3c0);
static_assert(offsetof(Registry_ZI,Behavior74)==0x408);
static_assert(offsetof(Registry_ZI,CullFiltered)==0x558);
static_assert(offsetof(Registry_ZI,Marker335)==0x560);
static_assert(offsetof(Registry_ZI,Heroes)==0x5a8);
static_assert(offsetof(Registry_ZI,OwnerColor)==0x63c);

// Original names are unknown; local names describe their observed role.
Mode_ZI* Mode_ZI_Global() { return *engine::modes::Manager_Field<Mode_ZI*,0x38>(); }
I Owner_Count_ZI() { return static_cast<I>((*::players::Primary_Field<Q, 0x8>() - *::players::Primary_Field<Q>()) >> 3); }
Owner_ZI* Owner_At_ZI(I index) { return static_cast<Owner_ZI*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), index)); }
const char* Text_ZI(const game_stl::String& s) { return s.Capacity < 16 ? s.Buffer : s.Pointer; }
void* Query_ZI(void* object, I id) {
    // GameObjectClass slot 2; signature from call sites (e.g. 0x14048edb6): rcx object, edx id; rax pointer.
    return (*static_cast<void* (**)(void*, I)>(static_cast<void*>(*static_cast<void***>(object) + 2)))(object, id);
}
void Retain_ZI(void* object) {
    // signature from call site 0x14029f8e2: only rcx is defined; no return read.
    (*reinterpret_cast<void (***)(void*)>(object))[0](object);
}
void Release_ZI(void* object) {
    // signature from call site 0x140596092: only rcx is defined; no return read.
    (*reinterpret_cast<void (***)(void*)>(object))[1](object);
}
I Mode_Kind_ZI(void* object) {
    // GameModeClass slot 28, signature from call site 0x1402b3c13 (rcx; eax).
    return (*reinterpret_cast<I (***)(void*)>(object))[28](object);
}
B Mode_Flag_ZI(void* object, unsigned slot) {
    // GameModeClass slots 30/31; signature from 0x140391526 / 0x1403a03ad (rcx; al).
    return (*reinterpret_cast<B (***)(void*)>(object))[slot](object);
}
void Add_Pointer_ZI(PtrVector_ZI* v, Object_ZI* object) {
    const I capacity = static_cast<I>(v->Capacity << 1) >> 1;
    if (v->Count >= capacity) {
        leaf::Resize_Pointer_Vector_BV(v, capacity + std::max(capacity / 10, 10), 0, 1);
    }
    v->Items[v->Count] = object;
    ++v->Count;
}
void Tidy_Pointers_ZI(PtrVector_ZI* v) {foundation::free_dynamic_vector_storage(v);}
} // namespace
namespace leaf {

// Both ordinary respawns and lost heroes need the buildable company or squadron.
void* Hero_Return_Type_ZI(void* self) {
    auto* object = static_cast<Object_ZI*>(self);
    auto* type = object->Type;
    Type_ZI* containerType = nullptr;
    if (type->Land || type->Space) {
        const I count = foundation::Type_Directory_Count(foundation::Type_Directory_Field<void,0x0>());
        for (I i = 0; i < count && !containerType; ++i) {
            auto* candidate = foundation::Type_Directory_Element_As<Type_ZI>(foundation::Type_Directory_Field<void,0x0>(), i);
            if (!candidate) continue;
            auto* entries = type->Land ? candidate->LandTypes : candidate->SpaceTypes;
            const I length = type->Land ? candidate->LandCount : candidate->SpaceCount;
            for (I k = 0; k < length; ++k) if (entries[k].Type == type) { containerType = candidate; break; }
        }
        if (!containerType) return nullptr;
    } else {
        containerType = static_cast<Type_ZI*>(Query_Slot2_Then_Forward(object));
        if (!containerType) return nullptr;
    }
    return containerType;
}

// 0x14048eb10: schedule a hero's respawn once its container is inactive.
static bool Schedule_Return_ZI(void* self, void* respawn, float delay, B ignoreContainer, Type_ZI** scheduled) {
    auto* object = static_cast<Object_ZI*>(self);
    auto* destination = static_cast<Object_ZI*>(respawn);
    if (!object || !object->Type || Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()) == 1) return false;
    auto* type = object->Type;
    if (type->RespawnType) {
        auto* list = static_cast<PtrVector_ZI*>(Collect_Objects_Of_Type_BQ(Mode_ZI_Global()->Tactical, type->RespawnType, nullptr));
        if (!list) return false;
        I required = 0;
        const I firstCount = list->Count;
        for (I i = 0; i < firstCount; ++i) if (list->Items[i] && list->Items[i]->Owner == object->Owner) ++required;
        list = static_cast<PtrVector_ZI*>(Collect_Objects_Of_Type_BQ(Mode_ZI_Global()->Tactical, object->Type, nullptr));
        if (!list) return false;
        I active = 0;
        const I secondCount = list->Count;
        for (I i = 0; i < secondCount; ++i) if (list->Items[i] && list->Items[i]->Owner == object->Owner && list->Items[i] != object) ++active;
        if (active >= required) return false;
    } else if (!type->Hero) return false;
    auto* containerType = static_cast<Type_ZI*>(Hero_Return_Type_ZI(object));
    if (!containerType) return false;
    if (!destination) {
        destination = reinterpret_cast<Object_ZI*>(gameobject::Find_Chain_Object_With_Marker(reinterpret_cast<GameObjectClass*>(object)));
        if (!destination) {
            const Vec_ZI zero{0, 0, 0};
            auto* list = static_cast<PtrVector_ZI*>(Filter_Objects_KX(Mode_ZI_Global()->Tactical, 3, object->Owner, -1, &zero.X, 0, 0x7fffffff, -1));
            if (!list || list->Count <= 0) return false;
            destination = list->Items[0];
        }
    }
    void* respawner = Query_ZI(destination, 3);
    if (!respawner) return false;
    if (object->Type->Hero == 1 && reimpl::original<bool (*)(void*, void*, I*, I*, I*)>(0x1403fa300)(respawner, containerType, nullptr, nullptr, nullptr) == 1) return false;
    Object_ZI* link = object->Link;
    if (!ignoreContainer && link) {
        if (link->TeamMarker != -1) {
            void* team = Query_ZI(link, 0x16);
            for (I i = 0; i < collision::Interface_Member_Count(team); ++i) {
                auto* member = static_cast<Object_ZI*>(collision::Interface_Member_At(team, i));
                if (member && member != object && (member->Flags & 0x42) != 0x42) {
                    Debug_Printf("Cannot schedule the respawn of %s yet because its teammate %s is still alive.\012", Text_ZI(object->Type->Name), Text_ZI(member->Type->Name));
                    return false;
                }
            }
        } else if (link->TransportMarker != -1) {
            void* transport = Query_ZI(link, 5);
            // This interface's owning object is +0x28, not the hard point's +0x10.
            struct Transport_ZI { B Pad[0x28]; void* Owner; };
            static_assert(offsetof(Transport_ZI, Owner) == 0x28);
            auto* holder = static_cast<Transport_ZI*>(transport);
            const bool destroy = object->Type->DestroyContainer == 1;
            for (U i = 0; i < reimpl::original<U (*)(void*, void*)>(0x1404f3ba0)(transport, holder->Owner); ++i) {
                auto* member = reimpl::original<Object_ZI* (*)(void*, void*, U)>(0x1404f3b80)(transport, holder->Owner, i);
                if (destroy) { if (member && !(member->Flags & 0x42)) Destroy_Object_ZI(member, 1); }
                else if (member && member != object && !(member->Flags & 0x42)) {
                    Debug_Printf("Cannot schedule the respawn of %s yet because its transport still contains active objects (%s).\012", Text_ZI(object->Type->Name), Text_ZI(member->Type->Name)); return false;
                }
            }
            if (destroy) Destroy_Object_ZI(link, 1);
        } else if (link->SquadronMarker != -1 && link->Link && link->Link->SquadronMarker != -1) {
            void* squadron = Query_ZI(link, 4);
            struct Squadron_ZI { B Pad[0x28]; void* Owner; };
            static_assert(offsetof(Squadron_ZI, Owner) == 0x28);
            auto* holder = static_cast<Squadron_ZI*>(squadron);
            const bool destroy = object->Type->DestroyContainer == 1;
            for (U i = 0; i < static_cast<std::uint32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(squadron, link)); ++i) {
                auto* member = static_cast<Object_ZI*>(leaf_h::Holder_Pointer_At_Or_Null(squadron, static_cast<leaf_h::PointerHolderOwner*>(holder->Owner), i));
                if (destroy) { if (member && !(member->Flags & 0x42)) Destroy_Object_ZI(member, 1); }
                else if (member && member != object && !(member->Flags & 0x42)) {
                    Debug_Printf("Cannot schedule the respawn of %s yet because its squadron still contains active objects (%s).\012", Text_ZI(object->Type->Name), Text_ZI(member->Type->Name)); return false;
                }
            }
        }
    }
    // comiss 0,delay; jb leaves positive and NaN values unchanged.
    if (delay <= 0) delay = *engine::config::Game_Constants_Field<float,0x11f0>();
    reimpl::original<void (*)(void*, float, void*, I, I)>(0x1403fe0a0)(respawner, delay, containerType, object->Owner, object->Killer);
    Debug_Printf("%s will respawn at or near %s in %g seconds\012", Text_ZI(containerType->Name), Text_ZI(destination->Type->Name), static_cast<double>(delay));
    if (scheduled) *scheduled = containerType;
    return true;
}

bool Schedule_Hero_Respawn_ZI(void* self, void* respawn, float delay, B ignoreContainer) {
    return Schedule_Return_ZI(self, respawn, delay, ignoreContainer, nullptr);
}
REIMPL_REPLACE(0x14048eb10, leaf::Schedule_Hero_Respawn_ZI);

void Finish_Slice_Mission_ZI(void* actor, void* planet, float delay) {
    auto* slicer = static_cast<Object_ZI*>(actor);
    Type_ZI* team = nullptr;
    if (Schedule_Return_ZI(actor, planet, delay, 1, &team)) {
        auto* carrier = slicer->Link;
        // The timer recreates the entire company. Releasing the transport
        // alone would detach its other members and leave them registered.
        if (carrier && carrier->TransportMarker != -1 && carrier->Owner == slicer->Owner &&
            GameObject_Get_Effective_Type_OV(carrier) == team) {
            auto* cargo = gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(carrier));
            const auto* entries = slicer->Type->Land ? team->LandTypes : team->SpaceTypes;
            const I count = slicer->Type->Land ? team->LandCount : team->SpaceCount;
            // Iterate backwards because destruction can detach a passenger.
            for (I i = cargo ? cargo->Count() : 0; i > 0; --i) {
                if (i > cargo->Count()) continue;
                auto* member = static_cast<Object_ZI*>((*cargo)[i - 1]);
                if (!member || !member->Type || member == slicer || member->Link != carrier ||
                    member->Owner != slicer->Owner || (member->Flags & 0x42)) continue;
                for (I j = 0; j < count; ++j) {
                    if (entries[j].Type != member->Type) continue;
                    Destroy_Object_ZI(member, 1);
                    break;
                }
            }
        }
    }
    leaf_h::Release_Self_And_Child(reinterpret_cast<leaf_h::ReleasableObject*>(actor));
}

static void Report_Defeat_ZI(void* self, void* killer, bool respawnNormally) {
    auto* object = static_cast<Object_ZI*>(self);
    auto* other = static_cast<Object_ZI*>(killer);
    if (!object->Type || (!object->Type->NamedHero && !object->Type->Hero)) return;
    if (other) object->Killer = static_cast<std::int8_t>(other->Owner);
    else if (object->Link && object->Killer == -1) object->Killer = object->Link->Killer;
    reimpl::original<void (*)(void*, void*)>(0x140326f80)(Mode_ZI_Global()->StoryEvents, object);
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(), object->SignalMember, 0x25, 0);
    if (object->Owner == Current_Pointer_Field_4C(::players::Primary_Field<void>()) && other && other->Type)
        Debug_Printf("Hero %s has been defeated by %s!\012", Text_ZI(object->Type->Name), Text_ZI(other->Type->Name));
    Mode_ZI* mode = Mode_ZI_Global();
    auto* campaign = static_cast<Mode_ZI*>(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(), mode));
    void* respawn = nullptr;
    if (campaign && campaign->Tactical) {
        I* id = static_cast<I*>(Mode_Kind_ZI(mode) == 2 ? Get_Item_470_If_Count_Positive_Entry(campaign->Tactical) : Get_Head_If_Count_Entry(campaign->Tactical));
        if (id) respawn = reimpl::original<void* (*)(void*, void*, I)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(), mode, *id);
    }
    if (respawnNormally) Schedule_Hero_Respawn_ZI(object, respawn, *engine::config::Game_Constants_Field<float,0x11f0>(), 0);
    auto* owner = Owner_At_ZI(object->Owner);
    struct Faction_ZI { B Pad[0x2ac8]; Type_ZI* Hero; };
    static_assert(offsetof(Faction_ZI, Hero) == 0x2ac8);
    mode = Mode_ZI_Global();
    if (!owner || !owner->Faction || object->Type != static_cast<Faction_ZI*>(owner->Faction)->Hero || !mode) return;
    if (!Mode_Flag_ZI(mode, 31)) mode = static_cast<Mode_ZI*>(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(), mode));
    if (!mode || Mode_Flag_ZI(mode, 31) != 1 || !mode->Story) return;
    void* story = mode->Story;
    for (I i = 0; i < Owner_Count_ZI(); ++i) {
        auto* target = Owner_At_ZI(i);
        if (target && collision::Owners_Related(target, Owner_At_ZI(object->Owner))) {
            leaf::Flag_Lookup_Or_Tail_V_Entry(story, 5, target->Index);
            leaf::Flag_Lookup_Or_Tail_V_Entry(story, 8, target->Index);
        }
    }
}
void Hero_Lost_In_Jump_ZI(void* object) { Report_Defeat_ZI(object, nullptr, false); }
void Hero_Defeated_ZI(void* self, void* killer) { Report_Defeat_ZI(self, killer, true); }
REIMPL_REPLACE(0x1403a01f0, leaf::Hero_Defeated_ZI);

I Adjust_Owner_Death_Counter_ZI(void* self, I delta) {
    auto* owner = static_cast<Owner_ZI*>(self);
    owner->Counter = static_cast<I>(static_cast<U>(owner->Counter) + static_cast<U>(delta));
    if (owner->Counter) return owner->Counter;
    // The head is at registry+0x40 and its previous pointer at +0x48.
    struct RegistryHead_ZI { B Pad[0x40]; RefNode_ZI Head; };
    static_assert(offsetof(RegistryHead_ZI, Head) == 0x40);
    auto* actual = static_cast<RegistryHead_ZI*>(Mode_ZI_Global()->Tactical);
    auto* sentinel = &actual->Head;
    for (auto* current = actual->Head.Prev; current != sentinel; current = current->Prev) {
        auto* object = current->Member ? reinterpret_cast<Object_ZI*>(static_cast<B*>(current->Member) - 0x18) : nullptr;
        if (object->Type->OwnerCounterValue > 0 && object->Owner == owner->Index) Destroy_Object_ZI(object, 1);
    }
    return owner->Counter;
}
REIMPL_REPLACE(0x1402820b0, leaf::Adjust_Owner_Death_Counter_ZI);

void Transfer_Or_Destroy_Flagship_Members_ZI(void* self, void* source, void* killer) {
    struct Flagship_ZI { B Pad[0x18]; PtrVector_ZI Members; B Dirty; };
    static_assert(offsetof(Flagship_ZI, Members) == 0x18);
    static_assert(offsetof(Flagship_ZI, Dirty) == 0x30);
    auto* group = static_cast<Flagship_ZI*>(self);
    I i = 0;
    while (i < group->Members.Count) {
        auto* object = group->Members.Items[i];
        if (!object) { ++i; continue; }
        if (::gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(object))) {
            Hero_Defeated_ZI(object, killer);
            if (killer) Report_Hero_Defeated(killer, object);
        }
        void* replacement = nullptr;
        Flagship_ZI* destination = nullptr;
        if (object->TransferMarker != -1) {
            replacement = Find_Compatible_Allied_Unit_TH(Mode_ZI_Global()->Tactical, object->Type, object->Owner, source);
            if (replacement) destination = reimpl::original<Flagship_ZI* (*)(void*)>(0x140390740)(replacement);
        }
        if (destination) {
            Remove_And_Reset_Object_UO(group, source, object, 0);
            Add_Pointer_ZI(&destination->Members, object);
            (+[](void* receiver, void* linked) -> void { ::gameobject::Set_Linked_Object(static_cast<GameObjectClass*>(receiver), static_cast<GameObjectClass*>(linked)); })(object,replacement);
            Detach_Object_And_Children_RN(destination, object, 0);
            destination->Dirty = 0;
            // Removal from group shifts the next member into the current index.
            continue;
        }
        if (object->TransferMarker != -1) {
            auto* mode = static_cast<Mode_ZI*>(Find_Next_Mode_Object_PE(engine::modes::Manager_Field<void,0x0>()));
            struct ModePlanet_ZI { B Pad[0xb8]; void* Planet; };
            static_assert(offsetof(ModePlanet_ZI, Planet) == 0xb8);
            if (mode && reinterpret_cast<ModePlanet_ZI*>(mode)->Planet)
                Remove_Persistent_Tracking_TD(reinterpret_cast<ModePlanet_ZI*>(mode)->Planet, object);
        }
        if (object->TeamMarker != -1) {
            void* team = Query_ZI(object, 0x16);
            for (I k = 0; k < collision::Interface_Member_Count(team); ++k) {
                if (void* member = collision::Interface_Member_At(team, k)) Destroy_Object_ZI(member, 1);
            }
        }
        Destroy_Object_ZI(object, 1);
        ++i;
    }
    Tidy_Pointers_ZI(&group->Members);
}
REIMPL_REPLACE(0x140379df0, leaf::Transfer_Or_Destroy_Flagship_Members_ZI);

void Set_Capture_Owner_ZI(void* self, I owner, I selector) {
    struct CaptureBehavior_ZI { B Pad[0x28]; Object_ZI* Object; };
    struct CaptureData_ZI { B Pad[8]; I Owner; };
    static_assert(offsetof(CaptureBehavior_ZI, Object) == 0x28);
    static_assert(offsetof(CaptureData_ZI, Owner) == 8);
    auto* behavior = static_cast<CaptureBehavior_ZI*>(self);
    if (owner == -1) {
        B contested;
        owner = Find_Occupying_Owner_WG(self, &contested, selector);
    }
    if (owner != -1 && owner != behavior->Object->Owner)
        reimpl::original<void (*)(void*, I, void*)>(0x14038e5a0)(behavior->Object, owner, nullptr);
    auto* object = behavior->Object;
    if (!object->Capture) return;
    static_cast<CaptureData_ZI*>(object->Capture)->Owner = owner;
    auto* player = Owner_At_ZI(behavior->Object->Owner);
    U animation = Find_Named_Id_Case_Insensitive_BZ(behavior->Object->Type, reinterpret_cast<const std::string*>(player ? player->Faction : nullptr));
    Change_Object_Animation_YF(behavior->Object, 0, animation, 1, 0, ::engine::constants::Scalar_One, 0, 0, 0, 0);
    float color[4];
    Compute_Owner_Color_UA(self, color);
    Vec_ZI channels{color[0], color[1], color[2]};
    if (behavior->Object->Render)
        Set_Model_Color_WL(behavior->Object->Render, reinterpret_cast<const float*>(&channels), 0);
    float additive[4]{channels.X, channels.Y, channels.Z, engine::graphics::Mesh_Additive_Alpha};
    Set_Mesh_Additive_PH(self, additive);

}
REIMPL_REPLACE(0x140501050, leaf::Set_Capture_Owner_ZI);

void Spawn_Hard_Point_Effect_ZI(void* self, B sound) {
    struct HardPointType_ZI { B Pad[0x248]; void* Sound; B Pad250[0x1e0]; void* DeathType; B Pad438[8]; void* Effect; };
    struct Effect_ZI { B Pad[0x12d0]; void* Sound; };
    static_assert(offsetof(HardPointType_ZI, Sound) == 0x248);
    static_assert(offsetof(HardPointType_ZI, DeathType) == 0x430);
    static_assert(offsetof(HardPointType_ZI, Effect) == 0x440);
    static_assert(offsetof(Effect_ZI, Sound) == 0x12d0);
    auto* point = static_cast<HardPoint_ZI*>(self);
    I bone = point->Bone < 0 ? point->AlternateBone : point->Bone;
    Matrix_ZI matrix;
    bool found = false;
    if (bone >= 0) found = alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(point->Object->Render), bone, &matrix);
    Vec_ZI position{0, 0, 0};
    if (found == 1) position = {matrix.M[0][3], matrix.M[1][3], matrix.M[2][3]};
    auto* type = static_cast<HardPointType_ZI*>(point->Type);
    if (type->DeathType) {
        auto* owner = static_cast<Owner_ZI*>(collision::Find_Flagged_Owner(::players::Primary_Field<void>()));
        Create_Object_ZI(Mode_ZI_Global()->Tactical, type->DeathType, owner->Index, &position, &point->Object->Orientation, 1, 0);
        Vec_ZI copy = position;
        Apply_Camera_Noise_OR(engine::camera::Motion_Field<void,0x0>(), &copy.X, type->DeathType, 0);
    }
    if (sound == 1) {
        void* event = type->Sound;
        if (!event && type->Effect) event = static_cast<Effect_ZI*>(type->Effect)->Sound;
        if (event) Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<void,0x0>(), event, &position, point->Object, 0, 0);
    }
}
REIMPL_REPLACE(0x140384a30, leaf::Spawn_Hard_Point_Effect_ZI);

float Damage_Hard_Point_ZI(void* self, void* object, I cause, float damage) {
    struct HardPointType_ZI { B Pad[0x4d]; B Destructible; };
    static_assert(offsetof(HardPointType_ZI, Destructible) == 0x4d);
    auto* point = static_cast<HardPoint_ZI*>(self);
    float result = point->Health;
    if (!static_cast<HardPointType_ZI*>(point->Type)->Destructible || object != point->Object || 0 >= result || 0 >= damage) return result;
    I before = 0;
    if (point->Object->HardPointMarker != -1) Station_Type_For_Remaining_Level_CL(point->Object, &before);
    point->Health = point->Health - damage;
    Destroy_Hard_Point_ZI(point, cause, 0);
    if (0 >= point->Health) {
        I after = 0;
        if (point->Object->HardPointMarker != -1) Station_Type_For_Remaining_Level_CL(point->Object, &after);
        if (before != after) {
            const I owner = Current_Pointer_Field_4C(::players::Primary_Field<void>());
            const char* message = nullptr;
            if (Relate_Flag_Owner_Pair_Entry(point->Object, owner, 0)) message = "TEXT_FRIENDLY_SPACE_STATION_LEVEL_LOST";
            else if (Relate_Related_Owner_Pair_Entry(point->Object, Current_Pointer_Field_4C(::players::Primary_Field<void>()), 0)) message = "TEXT_ENEMY_SPACE_STATION_LEVEL_LOST";
            if (message) {
                float color[4];
                void* value = engine::graphics::Color_Constructor<void* (*)(void*, I, I, I, I)>(color, 255, 24, 39, 255);
                void* text = Find_Localized_Text_UP(localization::Master_As<void>(), message);
                Queue_Text_Message_TI(engine::ui::Command_Bar_At<void,0x140b27f60>(), text, static_cast<const float*>(value), 1, nullptr);

            }
        }
    }
    return point->Health;
}
REIMPL_REPLACE(0x140387f50, leaf::Damage_Hard_Point_ZI);

void Build_Object_Lost_ZI(void* self, void* input, void* lost) {
    struct Behavior_ZI { B Pad[0x28]; Object_ZI* Object; };
    struct Build_ZI { B Pad[8]; void* First; void* Second; B Pad18[0xc]; I Start; I End; B Flag; };
    static_assert(offsetof(Behavior_ZI, Object) == 0x28);
    static_assert(offsetof(Build_ZI, First) == 8);
    static_assert(offsetof(Build_ZI, Second) == 0x10);
    static_assert(offsetof(Build_ZI, Start) == 0x24);
    static_assert(offsetof(Build_ZI, End) == 0x28);
    static_assert(offsetof(Build_ZI, Flag) == 0x2c);
    auto* object = static_cast<Object_ZI*>(input);
    if (!object || !lost || object != static_cast<Behavior_ZI*>(self)->Object) return;
    auto* data = static_cast<Build_ZI*>(object->Build);
    if (lost == data->First) data->First = nullptr;
    if (lost == data->Second) {
        data->Second = nullptr; data->Flag = 0;
        if (object->Type->ResetBuildPosition == 1) Update_Persistent_Position_TY(self, object, lost, 0);
    }
    if (object->Type->DestroyOnBuildLoss == 1) { Destroy_Object_ZI(object, 1); return; }
    if (object->CaptureMarker != -1) {
        void* capture = Query_ZI(object, 0x3d);
        if (capture) {
            auto* owner = static_cast<Owner_ZI*>(collision::Find_Flagged_Owner(::players::Primary_Field<void>()));
            Set_Capture_Owner_ZI(capture, owner->Index, -1);
        }
    }
    for (I i = 0; i < Owner_Count_ZI(); ++i) if (auto* owner = Owner_At_ZI(i)) Notify_Owner_Visibility_VR(object, owner);
    struct BuildType_ZI { B Pad[0xa0c]; float Delay; };
    struct Frame_ZI { B Pad[0x10]; I Frame; };
    static_assert(offsetof(BuildType_ZI, Delay) == 0xa0c);
    static_assert(offsetof(Frame_ZI, Frame) == 0x10);
    const float delay = reinterpret_cast<BuildType_ZI*>(object->Type)->Delay;
    if (delay > 0) {
        auto* frame = *engine::modes::Manager_Field<Frame_ZI*,0x38>();
        data->Start = frame ? frame->Frame : 0;
        data->End = data->Start + Round_Scaled_Count_SG(engine::simulation::Synchronizer_Field<void,0x0>(), delay);
    }
    Change_Object_Animation_YF(object, 0x75, 0xffff, 0, 0, ::engine::constants::Scalar_One, 0, 0, 0, 0);
}
REIMPL_REPLACE(0x14042e6d0, leaf::Build_Object_Lost_ZI);


void* Create_At_Source_ZI(void* registry, void* input, void* source, const void* direction, const void* location, I owner, void* fallback) {
    struct RegistryMode_ZI { B Pad[0x20]; void* Mode; };
    static_assert(offsetof(RegistryMode_ZI, Mode) == 0x20);
    auto* type = static_cast<Type_ZI*>(input);
    auto* object = static_cast<Object_ZI*>(source);
    auto* orientation = static_cast<const Vec_ZI*>(direction);
    if (!type) return nullptr;
    using Profile=engine::simulation::Work_Profile;
    const Profile::Sample assets;
    auto* loadedModel = Get_Type_Model_YP(type, Mode_Kind_ZI(static_cast<RegistryMode_ZI*>(registry)->Mode), nullptr);
    assets.Finish(Profile::SpawnAssets);
    if (!loadedModel) return nullptr;
    Vec_ZI position{0,0,0};
    if (location) position = *static_cast<const Vec_ZI*>(location);
    float angle = orientation->Z;
    if (object) {
        angle += object->Type->SpawnAngle;
        position = object->Position;
        Vec_ZI offset{::engine::constants::Scalar_One,0,0};
        float radians = (0x1.921fb6p+1f) * (2.0f);
        radians = radians / 360.0f;
        radians *= angle;
        reimpl::original<void (*)(float*,float)>(0x1402bab90)(&offset.X, radians);
        position.X += offset.X * object->Type->SpawnDistance;
        position.Y += offset.Y * object->Type->SpawnDistance;
        position.Z += offset.Z * object->Type->SpawnDistance;
        owner = object->Owner;
    }
    angle -= 45.0f;
    Vec_ZI output = position;
    const Profile::Sample place;
    Find_Free_Position_ZA(registry, &position.X, &output.X, type, 2500.0f, angle, object ? object : fallback);
    place.Finish(Profile::SpawnPlace);
    return Create_Object_ZI(registry, type, owner, &output, orientation, 1, 0);
}
REIMPL_REPLACE(0x1402b3be0, leaf::Create_At_Source_ZI);

bool Create_Type_At_Object_ZI(void* registry, void* type, void* input, I owner, void* source, void* output, B registerMembers, B disable, B special) {
    if (!input) return false;
    auto* object = static_cast<Object_ZI*>(input);
    Vec_ZI position = object->Position;
    Vec_ZI orientation = object->Orientation;
    return Create_Type_Members_ZI(registry, type, &position, &orientation, owner, source, output, registerMembers, disable, special);
}
REIMPL_REPLACE(0x14029ef20, leaf::Create_Type_At_Object_ZI);

bool Spawn_Ability_Object_ZI(void* self, I ability, Q, const float* location, I target) {
    struct AbilitySlots_ZI { B Pad[0x3d0]; struct Slot { void* Record; Q Value; } Slots[77]; };
    struct AbilityRecord_ZI { B Pad[0x98]; Type_ZI* Type; B Pad_a0[4]; float Duration; };
    struct Projectile_ZI { B Pad[8]; void* Target; B Pad10[0x48]; I Source; B Pad5c[0xc]; U Value; };
    struct EventRecord_ZI { B Pad[0x170]; void* Event; };
    struct Event_ZI { B Pad[0x20]; U Key; };
    static_assert(offsetof(AbilitySlots_ZI,Slots)==0x3d0);
    static_assert(sizeof(AbilitySlots_ZI::Slot)==16);
    static_assert(offsetof(AbilityRecord_ZI,Type)==0x98);
    static_assert(offsetof(AbilityRecord_ZI,Duration)==0xa4);
    static_assert(offsetof(Projectile_ZI,Target)==8);
    static_assert(offsetof(Projectile_ZI,Source)==0x58);
    static_assert(offsetof(Projectile_ZI,Value)==0x68);
    static_assert(offsetof(EventRecord_ZI,Event)==0x170);
    static_assert(offsetof(Event_ZI,Key)==0x20);
    auto* object = static_cast<Object_ZI*>(self);
    if (static_cast<U>(ability-1)>75 || (ability!=39 && !Can_Perform_Object_Action_VN(self,ability,1,1)) || !Has_Unit_Ability_VO(self,ability)) return false;
    auto* slots = static_cast<AbilitySlots_ZI*>(self);
    auto* record = static_cast<AbilityRecord_ZI*>(slots->Slots[ability].Record);
    auto* type = record->Type;
    if (type) {
        if (location[0]==0 && location[1]==0 && location[2]==0) location=&object->Position.X;
        Vec_ZI position{location[0],location[1],location[2]};
        Vec_ZI orientation=object->Orientation;
        auto* created=static_cast<Object_ZI*>(Create_Object_ZI(Mode_ZI_Global()->Tactical,type,object->Owner,&position,&orientation,1,0));
        if (created->Projectile) {
            static_cast<Projectile_ZI*>(created->Projectile)->Source=object->Id;
            static_cast<Projectile_ZI*>(created->Projectile)->Value=static_cast<U>(reinterpret_cast<Q>(type->Effect));
        }
        if (ability==28) {
            const auto* projectile=static_cast<Projectile_ZI*>(created->Projectile);
            engine::application::Observe_Ping_Spawn(object,created,projectile?projectile->Source:-1);
        }
        if (ability==42) {
            static const bool trace=engine::development::Background() &&
                engine::development::Environment("EAW_FORK_WEAKEN_TEST")=="1";
            if(trace) {
                auto* projectile=static_cast<Projectile_ZI*>(created->Projectile);
                std::fprintf(stderr,"Fork weaken spawn: id=%d type=%s source=%d owner=%d position=%.3f,%.3f,%.3f registered=%u\n",
                    created->Id,created->Type->Name.c_str(),projectile?projectile->Source:-1,created->Owner,
                    created->Position.X,created->Position.Y,created->Position.Z,
                    unsigned(collision::Find_Object_By_Id(Mode_ZI_Global()->Tactical,created->Id)==created));
                std::fflush(stderr);
            }
        }
        if (target!=0x3fffff && created->Projectile) {
            void* found=collision::Find_Object_By_Id(Mode_ZI_Global()->Tactical,target);
            if(found) static_cast<Projectile_ZI*>(created->Projectile)->Target=found;
        }
        if (void* interface=Query_ZI(created,0x34)) {
            record=static_cast<AbilityRecord_ZI*>(slots->Slots[ability].Record);
            Schedule_Animation_YM(interface,created,0x3fffff,record->Duration,1,0);
        }
    }
    if (ability!=39) Set_Interface_46_Value(reinterpret_cast<GameObjectClass*>(self),ability);
    auto* eventRecord=static_cast<EventRecord_ZI*>(Scan_Records_From_Index_Entry(self,ability));
    if(eventRecord && eventRecord->Event) {
        void* event=eventRecord->Event;
        if(!Find_Map_Value_For_Key(audio::Primary_Sound_Manager_Field<void,0x0>(),static_cast<Event_ZI*>(event)->Key))
            Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),event,self,0,0);
    }
    return true;
}
REIMPL_REPLACE(0x1403a3e20, leaf::Spawn_Ability_Object_ZI);

bool Damage_Object_ZI(void* self, I cause, float damage, void* killer, void* source, I variant, I owner) {
    auto* object=static_cast<Object_ZI*>(self);
    const float previous=object->Health;
    Set_Object_Health_Clamped(self,previous-damage);
    if (0>=object->Health) {
        if(object->Flags1 & 0x80) {
            const float minimum=(1.0f);
            Set_Object_Health_Clamped(self,minimum>previous?minimum:previous);
        }
        if(0>=object->Health) { Kill_Object_ZI(self,cause,killer,source,variant,owner); return false; }
    }
    const float upper=Get_Modified_Speed_RJ(object->Type,self)* (0x1.8p-1f);
    const float lower=Get_Modified_Speed_RJ(object->Type,self)* 0x1p-1f;
    if(((previous>upper && upper>=object->Health) || (previous>lower && lower>=object->Health)) && object->Type->DamageAnimation.Size) {
        const std::string name=std::string(".\\Data\\Art\\Models\\")+Text_ZI(object->Type->DamageAnimation);
        void* animation=Find_Load_Model_YI(*engine::graphics::Asset_Manager_Field<void*>(),name.c_str());
        if(animation && object->Render) if(void* model=game::Get_Hierarchy_Model(object->Render)) Attach_Indexed_Object_UA(model,animation,0);
    }
    Update_Damage_Animation_YE(self);
    return source && Mode_Flag_ZI(Mode_ZI_Global(),30)==1;
}
REIMPL_REPLACE(0x1403ab890, leaf::Damage_Object_ZI);


bool Create_Type_Members_ZI(void* registry, void* input, const void* position, const void* orientation, I owner, void* source, void* result, B registerMembers, B disable, B special) {
    struct Registry_ZI { B Pad[0x20]; void* Mode; B Pad28[0x528]; RefList_ZI* Special; };
    static_assert(offsetof(Registry_ZI,Mode)==0x20);
    static_assert(offsetof(Registry_ZI,Special)==0x550);
    auto* type=static_cast<Type_ZI*>(input);
    if(!type) return false;
    PtrVector_ZI local;
    // DynamicVectorClass<GameObjectClass*> (RTTI checked at 0x140800488).
    engine::modes::Install_Vector_Table(&local,engine::modes::Vector_Kind::Object_Pointers);
    local.Items=nullptr; local.Count=0; local.Capacity=0x80000000u;
    return engine::lua::With_Cleanup(&local,+[](void* raw) noexcept{Tidy_Pointers_ZI(static_cast<PtrVector_ZI*>(raw));},[&]()->bool {
    auto* reg=static_cast<Registry_ZI*>(registry);
    auto* output=static_cast<PtrVector_ZI*>(result);
    const I length=Mode_Kind_ZI(reg->Mode)==2?type->SpaceCount:type->LandCount;
    auto retainSpecial=[&](Object_ZI* object) {
        if(special && owner>=0 && owner<Owner_Count_ZI() && reg->Special)
            if(Attach_Intrusive_Membership_BP(&reg->Special[owner],object->ReferenceMember,1)==1) Retain_ZI(object);
    };
    if(!length) {
        auto* object=static_cast<Object_ZI*>(Create_At_Source_ZI(registry,type,nullptr,orientation,position,owner,source));
        if(object) { if(output) Add_Pointer_ZI(output,object); retainSpecial(object); }
        Tidy_Pointers_ZI(&local);
        return true;
    }
    bool created=false;
    for(I i=0;i<length;++i) {
        TypeEntry_ZI* entries=Mode_Kind_ZI(reg->Mode)==2?type->SpaceTypes:type->LandTypes;
        if(!entries[i].Type) continue;
        auto* object=static_cast<Object_ZI*>(Create_At_Source_ZI(registry,entries[i].Type,nullptr,orientation,position,owner,source));
        if(object) {
            if(disable) Add_Mode_Timed_Modifier_UQ(object);
            retainSpecial(object);
            Add_Pointer_ZI(&local,object);
            created=true;
        }
    }
    if(local.Count) {
        if(local.Items[0]->Type->Group) {
            using Profile=engine::simulation::Work_Profile;
            const Profile::Sample team;
            Create_Team_ZI(registry,&local,type,0,output,special);
            team.Finish(Profile::SpawnTeam);
        }
        else if(output && output!=&local) {
            foundation::free_dynamic_vector_storage(output);
            output->Capacity=local.Capacity;
            const I capacity=static_cast<I>(local.Capacity<<1)>>1;
            if(capacity) {
                leaf::Resize_Pointer_Vector_BV(output,capacity,0,1);
                for(I i=0;i<local.Count;++i) output->Items[i]=local.Items[i];
                output->Count=local.Count;
            }
        }
        if(registerMembers) for(I i=0;i<local.Count;++i) Distribute_Type_Value_PC(registry,local.Items[i],type);
        Dispatch_Optional_Signal_UB(statics::Signal_Generator(),registry,0x1d,reinterpret_cast<Q>(&local));
        Tidy_Pointers_ZI(&local);
    }
    // Reset to the same DynamicVectorClass vtable before its final tidy.
    engine::modes::Install_Vector_Table(&local,engine::modes::Vector_Kind::Object_Pointers);
    Tidy_Pointers_ZI(&local);
    return created;
    });
}
REIMPL_REPLACE(0x14029e960, leaf::Create_Type_Members_ZI);

void* Create_Team_ZI(void* registry, void* input, void* requested, B tactical, void* result, B dead) {
    struct RegistryMode_ZI { B Pad[0x20]; void* Mode; };
    struct alignas(8) Search_ZI { B Pad[0x20]; I HasPosition; Vec_ZI Position; B Pad30[0x2e]; B FirstFlag; B SecondFlag; B Pad60[0x48]; I Mask; };
    struct Locomotor_ZI { B Pad[8]; Vec_ZI Position; B Pad14[0x24]; Vec_ZI Orientation; B Pad44[0x188]; I X; I Y; };
    struct TeamData_ZI { B Pad[0xa4]; Vec_ZI Position; Vec_ZI Destination; };
    struct Grid_ZI { B Pad[0x38]; B MemberGrid[0x38]; };
    static_assert(sizeof(Search_ZI)==0xb0); // rbp-0x80 through rbp+0x30 in 0x1402a5a60.
    static_assert(offsetof(Search_ZI,HasPosition)==0x20);
    static_assert(offsetof(Search_ZI,Position)==0x24);
    static_assert(offsetof(Search_ZI,FirstFlag)==0x5e);
    static_assert(offsetof(Search_ZI,SecondFlag)==0x5f);
    static_assert(offsetof(Search_ZI,Mask)==0xa8);
    static_assert(offsetof(Locomotor_ZI,Position)==8);
    static_assert(offsetof(Locomotor_ZI,Orientation)==0x38);
    static_assert(offsetof(Locomotor_ZI,X)==0x1cc);
    static_assert(offsetof(Locomotor_ZI,Y)==0x1d0);
    static_assert(offsetof(TeamData_ZI,Position)==0xa4);
    static_assert(offsetof(TeamData_ZI,Destination)==0xb0);
    static_assert(offsetof(Grid_ZI,MemberGrid)==0x38);
    auto* objects=static_cast<PtrVector_ZI*>(input);
    auto* type=static_cast<Type_ZI*>(requested);
    // Each iteration must consume members. A nonpositive Max_Squad_Size
    // would otherwise keep creating empty teams without advancing index.
    if(!registry || !objects || input==result || objects->Count<=0 || !objects->Items || !type || type->GroupSize<=0)
        return nullptr;
    for(I i=0;i<objects->Count;++i) if(!objects->Items[i]) return nullptr;
    const I groupSize=type->GroupSize;
    Object_ZI* first=nullptr;
    I index=0;
    auto grid=[]()->void* {return engine::modes::fighter_cells::Get();};
    do {
        Type_ZI* groupType=type->GroupType;
        bool hasGroupType=true;
        if(!groupType) {
            groupType=static_cast<Type_ZI*>(Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),gameobject::Default_Team_Type_Name));
            hasGroupType=false;
            if(!groupType) return first;
        }
        I count=std::min(objects->Count-index,groupSize);
        Vec_ZI position{0,0,0};
        for(I i=0;i<count;++i) {
            const Vec_ZI& member=objects->Items[index+i]->Position;
            position.X+=member.X; position.Y+=member.Y; position.Z+=member.Z;
        }
        if(count>0) {
            const float reciprocal=(1.0f)/static_cast<float>(count);
            position.X*=reciprocal; position.Y*=reciprocal; position.Z*=reciprocal;
        }
        if(Mode_Kind_ZI(Mode_ZI_Global())==1) {
            Vec_ZI output=position;
            Search_ZI search;
            Init_Record_A8(&search);
            search.HasPosition=1; search.Position=position; search.Mask=groupType->QueryMask;
            search.FirstFlag=1; search.SecondFlag=0;
            Reset_Movement_Previews_UT(&search);
            void* singleton=Get_Singleton_Token_TY();
            Find_Ring_Position_NR(singleton,&search,&output.X);
            position=output;
            Destroy_Path_Storage_UP(&search);
        }
        auto* object=static_cast<Object_ZI*>(Create_Object_ZI(registry,groupType,objects->Items[0]->Owner,&position,&objects->Items[0]->Orientation,0,0));
        if(!object) return first;
        if(result) Add_Pointer_ZI(static_cast<PtrVector_ZI*>(result),object);
        void* team=Query_ZI(object,0x16);
        if(!team) return first;
        gameobject::Set_Team_Group_Type(team,hasGroupType?groupType:type);
        gameobject::Set_Team_Source_Type(team,type);
        for(I i=0;i<count;++i) Add_Team_Member_QT(team,objects->Items[index+i]);
        Notify_Object_Arrival_TP(registry,object);
        Restore_Type_Ability_States_CI(object);
        if(Mode_Kind_ZI(static_cast<RegistryMode_ZI*>(registry)->Mode)==2 && tactical) {
            Select_Grid_Position_TY(grid(),object);
            auto* movement=static_cast<Locomotor_ZI*>(object->Locomotor);
            const I x=movement->X, y=movement->Y;
            auto* manager=static_cast<Grid_ZI*>(grid());
            auto* point=reinterpret_cast<Vec_ZI*>(engine::modes::fighter_cells::Cell_Center_Point(manager->MemberGrid,object,x,y));
            position=*point;
            Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(object),&position.X,0);
            Add_Object_To_Member_Grid_RZ(grid(),object,x,y);
            static_cast<TeamData_ZI*>(object->Team)->Position=position;
            static_cast<TeamData_ZI*>(object->Team)->Destination=position;
            Update_Formation_Local_Positions_NX(team);
            for(I i=0;i<collision::Interface_Member_Count(team);++i) {
                auto* member=static_cast<Object_ZI*>(collision::Interface_Member_At(team,i));
                auto* offset=static_cast<Vec_ZI*>(::leaf::Find_Entry12_For_Key(team,member));
                Vec_ZI memberPosition{position.X+offset->X,position.Y+offset->Y,position.Z+offset->Z};
                Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(member),&memberPosition.X,0);
                static_cast<Locomotor_ZI*>(member->Locomotor)->Position=position;
                static_cast<Locomotor_ZI*>(member->Locomotor)->Orientation=object->Orientation;
            }
        } else Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(object),&position.X,0);
        Ensure_Movement_Coordinator_UQ(object);
        index+=count;
        if(dead==1) object->Flags2|=2;
        if(!first) first=object;
    } while(index<objects->Count);
    return first;
}
REIMPL_REPLACE(0x1402a5a60, leaf::Create_Team_ZI);


void Destroy_Hard_Point_ZI(void* self, I cause, B suppress) {
    struct PointType_ZI { B Pad[0x48]; I Kind; B Pad4c[0x74]; game_stl::String Mesh; B Pade0[0x168]; void* Sound; B Pad250[0x187]; B DeathVisible; B Pad3d8[0x58]; void* DeathType; B Pad438[8]; void* Effect; };
    struct Effect_ZI { B Pad[0x12d0]; void* Sound; };
    struct Mesh_ZI { B Pad[0x30]; B Flags; };
    static_assert(offsetof(PointType_ZI,Kind)==0x48);
    static_assert(offsetof(PointType_ZI,Mesh)==0xc0);
    static_assert(offsetof(PointType_ZI,Sound)==0x248);
    static_assert(offsetof(PointType_ZI,DeathVisible)==0x3d7);
    static_assert(offsetof(PointType_ZI,DeathType)==0x430);
    static_assert(offsetof(PointType_ZI,Effect)==0x440);
    static_assert(offsetof(Effect_ZI,Sound)==0x12d0);
    static_assert(offsetof(Mesh_ZI,Flags)==0x30);
    auto* point=static_cast<HardPoint_ZI*>(self);
    if(!point->Object || static_cast<PointType_ZI*>(point->Type)->Kind==12) return;
    if(point->Object->Id==*engine::ui::Tooltip_Field<I>()) point->Object->Flags|=1;
    if(point->Health>0) return;
    point->Health=0;
    if(cause!=-1 && cause!=6 && point->Object->Owner==Current_Pointer_Field_4C(::players::Primary_Field<void>()) && Get_Speed_Fraction_RN(point->Object)>0) {
        const I kind=static_cast<PointType_ZI*>(point->Type)->Kind;
        void* event=nullptr;
        if(static_cast<U>(kind-5)<=5) {
            I count=0;
            for(I i=5;i<=10;++i) count+=reimpl::original<I (*)(void*,I)>(0x140397c10)(point->Object,i);
            if(!count) event=point->Object->Type->DeathSound;
        }
        if(!event && !reimpl::original<I (*)(void*,I)>(0x140397c10)(point->Object,kind))
            event=reimpl::original<void* (*)(void*,I)>(0x140373aa0)(point->Object->Type,kind);
        if(event) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,0,0,0);
    }
    Update_Hardpoint_Effects_ZM(point,0,1);
    void* faction=First_Element_With_Flag_108((&engine::factions::Primary()));
    auto* owner=reinterpret_cast<Owner_ZI*>(leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),faction));
    I bone=point->Bone;
    if(bone<0) bone=point->AlternateBone;
    Matrix_ZI matrix;
    bool found=false;
    if(bone>=0) found=alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(point->Object->Render),bone,&matrix);
    Vec_ZI position{0,0,0};
    if(found==1) position={matrix.M[0][3],matrix.M[1][3],matrix.M[2][3]};
    auto* type=static_cast<PointType_ZI*>(point->Type);
    if(void* deathType=type->DeathType) {
        auto* current=static_cast<Owner_ZI*>(collision::Find_Flagged_Owner(::players::Primary_Field<void>()));
        Create_Object_ZI(Mode_ZI_Global()->Tactical,deathType,current->Index,&position,&point->Object->Orientation,1,0);
        Vec_ZI copy=position;
        Apply_Camera_Noise_OR(engine::camera::Motion_Field<void,0x0>(),&copy.X,deathType,0);
        type=static_cast<PointType_ZI*>(point->Type);
    }
    void* event=type->Sound;
    if(!event && type->Effect) event=static_cast<Effect_ZI*>(type->Effect)->Sound;
    if(event) Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<void,0x0>(),event,&position,point->Object,0,0);
    if(void* effect=static_cast<PointType_ZI*>(point->Type)->Effect; effect && !suppress) {
        Vec_ZI sample;
        void* selected=Sample_Vec3_By_Index(point,&sample);
        void* object=Create_Object_ZI(Mode_ZI_Global()->Tactical,effect,owner->Index,selected,&point->Object->Orientation,1,0);
        Add_Item_To_Set_E8(Mode_ZI_Global()->Tactical,object);
    }
    Remove_Hardpoint_Model_QK(point->Object,point->Index);
    void* model=game::Get_Hierarchy_Model(point->Object->Render);
    type=static_cast<PointType_ZI*>(point->Type);
    if(type->Mesh.Size) {
        U index=Find_Resource_Name_Index_BS(model,Text_ZI(type->Mesh));
        if(void* mesh=Pair16_Value_At(model,index)) static_cast<Mesh_ZI*>(mesh)->Flags&=0xfe;
    }
    if(point->Meshes>=0) {
        I count=engine::graphics::Hierarchy_Count_As<I>(model);
        for(I i=0;i<count;++i) if(Is_Subobject_In_Bone_Chain(model,i,point->Meshes)==1) static_cast<Mesh_ZI*>(Pair16_Value_At(model,i))->Flags&=0xfe;
    }
    type=static_cast<PointType_ZI*>(point->Type);
    if(type && type->DeathVisible==1 && point->DeathMeshes>=0) {
        I count=engine::graphics::Hierarchy_Count_As<I>(model);
        for(I i=0;i<count;++i) if(Is_Subobject_In_Bone_Chain(model,i,point->DeathMeshes)==1) static_cast<Mesh_ZI*>(Pair16_Value_At(model,i))->Flags|=1;
    }
}
REIMPL_REPLACE(0x140386660, leaf::Destroy_Hard_Point_ZI);


void* Create_Death_Object_ZI(void* registry, void* input, I kind, I variant) {
    struct Animation_ZI { void* Reference; I Value; I Animation; I Unknown10; U Subanimation; B Tail[0x18]; };
    struct RegistryMode_ZI { B Pad[0x20]; Mode_ZI* Mode; };
    struct RenderColor_ZI { B Pad[0x58]; float R,G,BColor; };
    struct Motion_ZI { B Pad[0x164]; Matrix_ZI Current; Matrix_ZI Previous; };
    struct Death_ZI { B Pad[0x30]; float InfantryValue; B Pad34[4]; Vec_ZI Velocity; };
    static_assert(sizeof(Animation_ZI)==0x30);
    static_assert(offsetof(Animation_ZI,Animation)==0xc);
    static_assert(offsetof(Animation_ZI,Subanimation)==0x14);
    static_assert(offsetof(RegistryMode_ZI,Mode)==0x20);
    static_assert(offsetof(RenderColor_ZI,R)==0x58);
    static_assert(offsetof(RenderColor_ZI,G)==0x5c);
    static_assert(offsetof(RenderColor_ZI,BColor)==0x60);
    static_assert(offsetof(Motion_ZI,Current)==0x164);
    static_assert(offsetof(Motion_ZI,Previous)==0x194);
    static_assert(offsetof(Death_ZI,InfantryValue)==0x30);
    static_assert(offsetof(Death_ZI,Velocity)==0x38);
    auto* source=static_cast<Object_ZI*>(input);
    if(!source) return nullptr;
    const float health=source->Health;
    Animation_ZI animation;
    Init_Record30_Default(&animation);
    Copy_Animation_Request_SX(source,&animation);
    auto* owner=reinterpret_cast<Owner_ZI*>(leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),First_Element_With_Flag_108((&engine::factions::Primary()))));
    auto* type=static_cast<Type_ZI*>(Select_Id_Choice_KR(source->Type,kind,variant,-1));
    if(!type) type=static_cast<Type_ZI*>(Select_Id_Choice_KR(source->Type,1,-1,-1));
    if(!type) type=source->Type;
    game_stl::String category;
    game_stl::Construct_Empty(&category);
    category.Size=8;
    std::memcpy(category.Buffer,"Infantry",9);
    Q mask;
    void* categories=foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category);
    // Signature from call site 0x14029f37c: rcx, rdx=&string, r8=&mask; result ignored.
    (*reinterpret_cast<void (***)(void*,void*,Q*)>(categories))[1](categories,&category,&mask);
    game_stl::Tidy(&category);
    bool infantry=(mask & source->Type->CategoryMask)!=0;
    if(infantry && !leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x19,-1)
        && !leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x40,-1)
        && !leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x14,-1)
        && !reimpl::original<bool (*)(void*,B)>(0x1405051d0)(type,1)
        && !leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x55,-1) && kind!=4)
        registry=static_cast<RegistryMode_ZI*>(registry)->Mode->Strategic;
    auto* object=static_cast<Object_ZI*>(Create_Object_ZI(registry,type,owner->Index,&source->Position,&source->Orientation,0,1));
    object->Flags|=0xc0;
    Refresh_Owner_Color_SZ(object);
    const float alpha=(1.0f);
    if(source->Render) {
        auto* render=static_cast<RenderColor_ZI*>(source->Render);
        float color[4];
        engine::graphics::Color_Set<void* (*)(void*,float,float,float,float)>(color,render->R,render->G,render->BColor,alpha);
        Update_Object_Render_Color_WU(object,1,color,1);

    }
    for(I i=static_cast<I>(object->BehaviorCount)-1;i>=0;--i) {
        void* behavior=object->Behaviors[static_cast<std::int8_t>(i)];
        if(!behavior) continue;
        // Signature from call sites 0x14029f50f/522/535: rcx, edx; rax pointer.
        auto query=(*reinterpret_cast<void* (***)(void*,I)>(behavior))[3];
        if(query(behavior,0x19) || (*reinterpret_cast<void* (***)(void*,I)>(behavior))[3](behavior,0x40)) continue;
        if((*reinterpret_cast<void* (***)(void*,I)>(behavior))[3](behavior,0x14) && type->KeepBehavior20) continue;
        // Signature from call site 0x14029f550: rcx=behavior, rdx=object; return ignored.
        (*reinterpret_cast<void (***)(void*,void*)>(behavior))[15](behavior,object);
        Remove_Object_Attachment_TC(object,behavior);
    }
    if(object->Attachment) {
        Shutdown_Script_YQ(object->Attachment);
        if(object->Attachment) { Release_ZI(object->Attachment); object->Attachment=nullptr; }
    }
    auto* mode=Mode_ZI_Global();
    // Signature from call site 0x14029f599: rcx; rax manager.
    void* manager=reinterpret_cast<void* (*)(void*)>(mode->VTable[69])(mode);
    if(manager) Remove_Object_From_Coordinators_NM(manager,object);
    Set_Object_Health_Clamped(object,health);
    if(animation.Animation!=-1) Change_Object_Animation_YF(object,animation.Animation,animation.Subanimation,0,0,alpha,0,0,0,0);
    else if(type->DefaultAnimation) Change_Object_Animation_YF(object,0,0xffff,0,0,alpha,0,0,0,0);
    game_stl::String name;
    game_stl::Construct_Empty(&name);
    std::memcpy(name.Buffer,"DEATH",5);
    name.Buffer[5]=0; name.Size=5;
    void* behavior=Create_Named_Behavior_NL(&name);
    game_stl::Tidy(&name);
    if(behavior) {
        const Matrix_ZI* current=&source->Transform;
        const Matrix_ZI* previous=current;
        if(source->Locomotor) { current=&static_cast<Motion_ZI*>(source->Locomotor)->Current; previous=&static_cast<Motion_ZI*>(source->Locomotor)->Previous; }
        const float scale=static_cast<float>(*engine::simulation::Synchronizer_Field<I,0x20>());
        Vec_ZI velocity{(current->M[0][3]-previous->M[0][3])*scale,(current->M[1][3]-previous->M[1][3])*scale,(current->M[2][3]-previous->M[2][3])*scale};
        if(!object->Death) {
            // Signature from call site 0x14029f70d: rcx, rdx=object; return ignored.
            (*reinterpret_cast<void (***)(void*,void*)>(behavior))[7](behavior,object);
        }
        if(object->Death) {
            auto* death=static_cast<Death_ZI*>(object->Death);
            death->Velocity=velocity;
            if(infantry) death->InfantryValue=*engine::config::Game_Constants_Field<float,0x11eb8>();
        }
        Attach_Behavior_PU(object,behavior,0);
    }
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object->SignalMember,0x10,0);
    if(type->Kind==0x10) {
        mode=Mode_ZI_Global();
        // Signature from call site 0x14029f781: rcx; rax manager.
        manager=reinterpret_cast<void* (*)(void*)>(mode->VTable[70])(mode);
        if(manager) Attach_Eligible_Path_Object_RO(manager,object);
    }
    if(source->Link && source->Link->BuildMarker!=-1) Destroy_Object_ZI(object,1);
    Reset_Animation_Request_OS(&animation);
    return object;
}
REIMPL_REPLACE(0x14029f270, leaf::Create_Death_Object_ZI);


void Kill_Object_ZI(void* self, I cause, void* killer, void* source, I variant, I owner) {
    struct Build_ZI { B Pad[8]; void* First; void* Second; };
    struct RegistryMode_ZI { B Pad[0x20]; void* Mode; };
    struct Ability_ZI { B Pad[0x378]; I Count; };
    struct Motion_ZI { B Pad[0x2b3]; B Special; };
    struct PointType_ZI { B Pad[0x4d]; B Destructible; };
    struct Projectile_ZI { B Pad[0x58]; I Source; B Pad5c[0xc]; U Value; B Pad6c[0x20]; I Frame; };
    struct Frame_ZI { B Pad[0x10]; I Frame; };
    static_assert(offsetof(Build_ZI,First)==8);
    static_assert(offsetof(Build_ZI,Second)==0x10);
    static_assert(offsetof(RegistryMode_ZI,Mode)==0x20);
    static_assert(offsetof(Ability_ZI,Count)==0x378);
    static_assert(offsetof(Motion_ZI,Special)==0x2b3);
    static_assert(offsetof(PointType_ZI,Destructible)==0x4d);
    static_assert(offsetof(Projectile_ZI,Source)==0x58);
    static_assert(offsetof(Projectile_ZI,Value)==0x68);
    static_assert(offsetof(Projectile_ZI,Frame)==0x8c);
    static_assert(offsetof(Frame_ZI,Frame)==0x10);
    auto* object=static_cast<Object_ZI*>(self);
    object->Flags|=0x40; object->Health=0;
    Detach_Object_Preserving_Transform_XM(object);
    if(killer || owner!=-1) {
        object->Killer=static_cast<std::int8_t>(killer?static_cast<Object_ZI*>(killer)->Owner:owner);
        if(object->Link && object->Link->TeamMarker!=-1) object->Link->Killer=object->Killer;
    }
    Mark_Unopposed_Players_NC(object);
    if(*engine::tutorial::Field<B>(0x299)) Award_Destroyed_Object_Bounty_ZG(object);
    if(object->Marker36b!=-1) ::gameobject::Remove_Update_Object(object);
    for(I i=0;i<2;++i) if(static_cast<I>(collision::Type_Behavior_Index(object->Type,static_cast<std::int32_t>(i)))==0x20) { gameobject::Remove_Radius_Object(object); break; }
    if(object->Type->AbilityValue>0 || (object->Ability && static_cast<Ability_ZI*>(object->Ability)->Count>0)) gameobject::Remove_Radius_Object(object);
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object->SignalMember,0x25,0);
    if(object->TransportMarker!=-1) Destroy_Child_Objects_CA(reinterpret_cast<Q>(Query_ZI(object,5)),object,source);
    if(object->Link && object->Link->BuildMarker!=-1) {
        void* behavior=Query_ZI(object->Link,0x29);
        Build_Object_Lost_ZI(behavior,object->Link,object);
    }
    if(object->Build) {
        auto* build=static_cast<Build_ZI*>(object->Build);
        void* pending=build->Second?build->Second:build->First;
        if(pending) Kill_Object_ZI(pending,cause,killer,source,variant,owner);
    }
    void* type = Resolve_Object_Type_BX(object);
    Record16_ZI record;
    record.Type=type; record.Owner=object->Owner;
    auto& destroyed=Mode_ZI_Global()->Destroyed;
    if(destroyed.Last!=destroyed.End) { std::memcpy(destroyed.Last,&record,sizeof(record)); ++destroyed.Last; }
    else Insert_Words16_SW(&destroyed,destroyed.Last,&record);
    if(object->Render) { Set_Visibility_State_VS(object->Render,0,0); Set_Visibility_State_VS(object->Render,1,0); }
    if(object->HardPoints) {
        const I count=object->HardPoints->Count;
        for(I i=0;i<count;++i) {
            if(!object->HardPoints || i>=object->HardPoints->Count) continue;
            auto* point=reinterpret_cast<HardPoint_ZI*>(object->HardPoints->Items[i]);
            if(!point || static_cast<PointType_ZI*>(point->Type)->Destructible!=1) continue;
            if(point->Type && 0>=point->Health) Spawn_Hard_Point_Effect_ZI(point,0);
            else Damage_Hard_Point_ZI(point,object,6,Get_Mode_Scaled_Value_OT(point->Type));
        }
    }
    auto* mode=Mode_ZI_Global();
    if(mode && Mode_Flag_ZI(mode,31)==1 && object->Type && (object->Type->NamedHero || object->Type->Hero)) Schedule_Hero_Respawn_ZI(object,nullptr,0,0);
    Destroy_Object_ZI(object,1);
    if(Mode_Flag_ZI(static_cast<RegistryMode_ZI*>(object->Registry)->Mode,30)==1) {
        if(cause!=15) {
            I kind=cause;
            bool motionDeath=false;
            if(object->Type && object->Type->DeathMotion && object->Marker1!=-1) {
                motionDeath=object->Locomotor && static_cast<Motion_ZI*>(object->Locomotor)->Special;
                if(!motionDeath) {
                    void* behavior=Query_ZI(object,1);
                    // Signature from call site 0x14039c1bc: rcx only; al predicate.
                    if(behavior) motionDeath=(*reinterpret_cast<B (***)(void*)>(behavior))[36](behavior)!=0;
                }
            }
            if(motionDeath) kind=cause==8?11:12;
            else if(void* behavior=Query_ZI(object,0x54)) if(tiny::Dword_Field_Equals<0x3c,0>(behavior)) kind=20;
            if(!Select_Id_Choice_KR(object->Type,kind,-1,-1)) kind=cause;
            object->DeathObject=Create_Death_Object_ZI(object->Registry,object,kind,variant);
            engine::camera::Update_Cursor_Target(engine::camera::Motion_Field<void,0x0>(),object->DeathObject);
        }
        if(object->Type->ProjectileCount>0) {
            I index=foundation::random_integer(engine::simulation::Random_State_Field<U>(),0,object->Type->ProjectileCount-1);
            auto* projectileType=object->Type->Projectiles[index].Type;
            if(projectileType) {
                Vec_ZI position=object->Position;
                position.Z=object->Type->ProjectileHeight+object->Position.Z;
                mode=Mode_ZI_Global();
                auto* created=static_cast<Object_ZI*>(Create_Object_ZI(projectileType->Strategic?mode->Strategic:mode->Tactical,projectileType,object->Owner,&position,&object->Orientation,1,0));
                if(created->Projectile) {
                    static_cast<Projectile_ZI*>(created->Projectile)->Source=object->Id;
                    static_cast<Projectile_ZI*>(created->Projectile)->Value=static_cast<U>(reinterpret_cast<Q>(projectileType->Effect));
                    static_cast<Projectile_ZI*>(created->Projectile)->Frame=static_cast<Frame_ZI*>(static_cast<RegistryMode_ZI*>(created->Registry)->Mode)->Frame;
                }
            }
        }
    }
    if(object->Owner==Current_Pointer_Field_4C(::players::Primary_Field<void>()) && object->Type->OwnerDeathSound)
        Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),object->Type->OwnerDeathSound,0,0,0);
}
REIMPL_REPLACE(0x14039bdb0, leaf::Kill_Object_ZI);


bool Deploy_Type_Members_ZI(void* self, void* input, void* player, const float* start, const float* end, B registerMembers) {
    struct Behavior_ZI { B Pad[0x18]; B Listener[0x10]; Object_ZI* Object; };
    struct Motion_ZI { B Pad[0x14]; Vec_ZI Velocity; };
    struct Context_ZI { Vec_ZI Position; U Zero; float Constants[4]; U Magic; I Kind; Object_ZI* Target; Q A,BValue,C; I Mask; U Flags; U FlagsHigh; U OtherMagic; U OtherZero; U LastZero; U LastFlags; };
    static_assert(offsetof(Behavior_ZI,Listener)==0x18);
    static_assert(offsetof(Behavior_ZI,Object)==0x28);
    static_assert(offsetof(Motion_ZI,Velocity)==0x14);
    static_assert(offsetof(Context_ZI,Constants)==0x10);
    static_assert(offsetof(Context_ZI,Magic)==0x20);
    static_assert(offsetof(Context_ZI,Kind)==0x24);
    static_assert(offsetof(Context_ZI,Target)==0x28);
    static_assert(offsetof(Context_ZI,A)==0x30);
    static_assert(offsetof(Context_ZI,BValue)==0x38);
    static_assert(offsetof(Context_ZI,C)==0x40);
    static_assert(offsetof(Context_ZI,Mask)==0x48);
    static_assert(offsetof(Context_ZI,Flags)==0x4c);
    static_assert(offsetof(Context_ZI,FlagsHigh)==0x50);
    static_assert(offsetof(Context_ZI,OtherMagic)==0x54);
    static_assert(offsetof(Context_ZI,OtherZero)==0x58);
    static_assert(offsetof(Context_ZI,LastZero)==0x5c);
    static_assert(offsetof(Context_ZI,LastFlags)==0x60);
    auto* objects=static_cast<PtrVector_ZI*>(gameobject::Deployment_Objects_Scratch());
    objects->Count=0;
    Vec_ZI direction{end[0]-start[0],end[1]-start[1],end[2]-start[2]};
    Normalize_Vector3_Fast_BP(&direction);
    Vec_ZI orientation;
    Direction_To_Euler_BV(&orientation,start,end);
    auto* type=static_cast<Type_ZI*>(input);
    auto* owner=static_cast<Owner_ZI*>(player);
    for(I i=0;i<type->SpaceCount;++i) {
        auto* childType=type->SpaceTypes[i].Type;
        if(!childType) continue;
        auto* object=static_cast<Object_ZI*>(Create_Object_ZI(Mode_ZI_Global()->Tactical,childType,owner->Index,start,&orientation,1,0));
        if(!object) continue;
        Add_Pointer_ZI(objects,object);
        object->Flags2|=2;
        if(object->Locomotor) {
            const float speed=collision::Collision_Type_Speed(childType,object);
            static_cast<Motion_ZI*>(object->Locomotor)->Velocity={direction.X*speed,direction.Y*speed,direction.Z*speed};
        }
        if(registerMembers) Attach_Player_Object_List_NM(Mode_ZI_Global()->Tactical,owner->Index,object);
    }
    auto* object=static_cast<Object_ZI*>(Create_Team_ZI(Mode_ZI_Global()->Tactical,objects,type,0,nullptr,0));
    if(!object) return false;
    object->Flags2|=2;
    auto* behavior=static_cast<Behavior_ZI*>(self);
    Attach_Signal_If_Present_QP(statics::Signal_Generator(),object->SignalMember,self?behavior->Listener:nullptr,0x28);
    auto context=[](const Vec_ZI& position,I kind,Object_ZI* target,I mask) {
        Context_ZI value;
        value.Position=position; value.Zero=0;
        constexpr U constants[4]{0,0,0x5d5e0b6b,0x5d5e0b6b};
        std::memcpy(value.Constants,constants,sizeof constants);
        value.Magic=0x5d5e0b6b; value.Kind=kind; value.Target=target;
        value.A=0; value.BValue=0; value.C=0; value.Mask=mask; value.Flags=0x3f; value.FlagsHigh=0;
        value.OtherMagic=0x5d5e0b6b; value.OtherZero=0; value.LastZero=0; value.LastFlags=0x1000001;
        return value;
    };
    if(behavior->Object->Marker1!=-1) {
        auto* mode=Mode_ZI_Global();
        // Signature from call site 0x140595d54: rcx only; rax manager.
        void* manager=reinterpret_cast<void* (*)(void*)>(mode->VTable[69])(mode);
        if(!manager) return true;
        void* coordinator=Create_Movement_Coordinator_UA(manager);
        if(!coordinator || !Can_Move_Object_PU(manager,object)) return true;
        Remove_Object_From_Coordinators_NM(manager,object);
        // Signature from call site 0x140595da4: rcx, rdx=object, r8d=0; return ignored.
        (*reinterpret_cast<void (***)(void*,void*,U)>(coordinator))[3](coordinator,object,0);
        auto query=context({0,0,0},3,behavior->Object,2);
        reimpl::original<void (*)(void*,void*)>(0x1404f8200)(coordinator,&query);
    } else {
        RefList_ZI list;
        gameobject::Construct_Registry_Reference_List(&list);
        if(Attach_Intrusive_Membership_BP(&list,object->ReferenceMember,1)==1) Retain_ZI(object);
        auto query=context({end[0],end[1],end[2]},1,nullptr,0);
        reimpl::original<void (*)(void*,void*,const void*,void*,B,B)>(0x1402a7b80)(Mode_ZI_Global()->Tactical,&list,end,&query,0,0);
        gameobject::Install_Registry_Reference_List_Table(&list);
        while(list.Head.Prev!=&list.Head) {
            void* member=list.Head.Prev->Member;
            auto* memberObject=member?reinterpret_cast<Object_ZI*>(static_cast<B*>(member)-0x18):nullptr;
            if(!memberObject) break;
            void* out;
            member=Take_First_Membership(&list,&out);
            if(member) {
                memberObject=reinterpret_cast<Object_ZI*>(static_cast<B*>(member)-0x18);
                if(memberObject) Release_ZI(memberObject);
            }
        }
        Set_Generic_Multi_Linked_List_Vtable_RW(&list);
    }
    return true;
}
REIMPL_REPLACE(0x140595a30, leaf::Deploy_Type_Members_ZI);


void* Create_Object_ZI(void* input, void* requested, I ownerIndex, const void* location, const void* orientation, B initialize, B dead) {
    auto* registry=static_cast<Registry_ZI*>(input);
    auto* type=static_cast<Type_ZI*>(requested);
    if(!type) return nullptr;
    using Profile=engine::simulation::Work_Profile;
    const Profile::Sample construct;
    void* memory=game_stl::Game_New(0x8a0);
    struct Prefix {void* Memory;bool Complete;};Prefix prefix{memory,false};
    auto* object=engine::lua::With_Cleanup(&prefix,+[](void* raw) noexcept {
        auto* p=static_cast<Prefix*>(raw);if(!p->Complete&&p->Memory){leaf::Destroy_Game_Object_AAT(p->Memory);game_stl::Game_Delete(p->Memory,0x8a0);}
    },[&]{
        auto* result=memory?static_cast<Object_ZI*>(Construct_Placed_Game_Object_ZM(memory,registry,type,ownerIndex,static_cast<const float*>(location),static_cast<const float*>(orientation),initialize,dead)):nullptr;
        prefix.Complete=true;return result;
    });
    construct.Finish(Profile::Construct);
    const Profile::Sample publish;
    void* member=object?object->ReferenceMember:nullptr;
    auto add=[&](RefList_ZI* list,bool retain=true) {
        if(Attach_Intrusive_Membership_BP(list,member,1)==1 && retain) Retain_ZI(object);
    };
    // Until ID publication, no registry lookup can recover this object. The
    // existing body destructor unlinks every partial intrusive membership.
    struct Publication {Object_ZI* Object;bool Complete;};Publication publication{object,false};
    engine::lua::With_Cleanup(&publication,+[](void* raw) noexcept {
        auto* p=static_cast<Publication*>(raw);if(!p->Complete){leaf::Destroy_Game_Object_AAT(p->Object);game_stl::Game_Delete(p->Object,0x8a0);}
    },[&]{
    add(&registry->Objects);
    struct MapEntry_ZI { I Key; U Padding; Object_ZI* Object; };
    struct MapResult_ZI { void* Node; B Inserted; B Pad[7]; };
    static_assert(offsetof(MapEntry_ZI,Object)==8);
    static_assert(sizeof(MapEntry_ZI)==16);
    static_assert(sizeof(MapResult_ZI)==16);
    MapEntry_ZI entry; entry.Key=object->Id; entry.Object=object;
    MapResult_ZI inserted;
    Insert_Integer_Pointer_QJ(registry->Map,&inserted,&entry);
    publication.Complete=true;
    });
    if(leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x4a,-1)) add(&registry->Behavior74,false);
    add(&registry->Owners[ownerIndex]);
    const bool cull=(object->Flags&0x40)?object->Type->CullDead!=0:object->Type->Cull!=0;
    auto cullAdd=[&](void* receiver) {
        // Signature from call sites 0x14029f987/998/9d8/9f5: rcx, rdx=cull member; result ignored.
        (*reinterpret_cast<void (***)(void*,void*)>(receiver))[1](receiver,object->CullMember);
    };
    if(cull) { cullAdd(registry->CullOwners+static_cast<Q>(object->Owner)*0x38); cullAdd(registry->CullAll); }
    U flags=static_cast<U>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),1));
    auto* currentType=object->Type;
    if(registry->CullFiltered && !currentType->Excluded54 && !currentType->Excluded56 && !currentType->Excluded57 && (flags&0xffffffef)) cullAdd(registry->CullFiltered);
    if(Any_Child_Or_Owner_Flag(object)) cullAdd(registry->CullChildren);
    if(Type_Has_Special_Abilities_AA(type)) {
        add(&registry->TargetEffects);
        if(!*engine::modes::Manager_Field<B,0xb0>() && object->Ability) {
            struct Ability_ZI { B Pad[8]; B TargetEffects[8]; };
            static_assert(offsetof(Ability_ZI,TargetEffects)==8);
            auto* effect=static_cast<Ability_ZI*>(object->Ability)->TargetEffects;
            const B affectSelf=object->Type->AffectSelf;
            RefNode_ZI* sentinel=&registry->Objects.Head;
            for(auto* node=registry->Objects.Head.Prev;node!=sentinel;node=node->Prev) {
                auto* target=node->Member?reinterpret_cast<Object_ZI*>(static_cast<B*>(node->Member)-0x18):nullptr;
                if(target->Type->CategoryMask && target && (target!=object || affectSelf)) Apply_Target_Effects_US(effect,target);
            }
        }
    }
    if(type->TimedValue>0) add(&registry->Timed);
    if(type->SpecialList) add(&registry->Special);
    if(object->Marker334!=-1) add(&registry->Marker334);
    if(object->Marker35e!=-1) Add_Pointer_ZI(&registry->Marker35e,object);
    if(type->Value1e20>0 || type->Value1df8>0 || type->Value21f4>0) add(&registry->Values);
    if(object->Marker368!=-1) add(&registry->Marker368);
    if(object->TransferMarker!=-1) add(&registry->Transfer);
    if(object->Marker335!=-1) add(&registry->Marker335);
    if(type->Hero) add(&registry->Heroes);
    if(object->Marker34c!=-1) object->Flag3cb=1;
    if(object->Render) {
        const float time=static_cast<float>(static_cast<Q>(*engine::simulation::Synchronizer_Field<U,0x0>()))/static_cast<float>(*engine::simulation::Synchronizer_Field<I,0x20>());
        Update_Model_Animations_RS(object->Render,time,0);
    }
    const Profile::Sample neighbors;
    Apply_Neighbor_Target_Effects_WC(registry,object);
    neighbors.Finish(Profile::SpawnNeighbors);
    if(!(object->Flags&0x40) && object->TeamMarker==-1) { Notify_Object_Arrival_TP(registry,object); Restore_Type_Ability_States_CI(object); }
    for(I i=0;i<2;++i) if(collision::Type_Behavior_Index(object->Type,i)==0x20) { Append_Radius_Object_JC(object); break; }
    if(object->Type->AbilityValue>0) {
        Append_Radius_Object_JC(object);
        if(object->Render) Set_Visibility_State_VS(object->Render,7,1);
    }
    Update_Object_Render_Color_WU(object,registry->OwnerColor,nullptr,1);
    if(type->VisualName.Size && reimpl::original<U (*)()>(0x14013ecf0)()) {
        void* light=Find_Named_Registry_Object_CR(Text_ZI(type->VisualName));
        if(light) Retain_ZI(light);
        // alLightSource slot 5, 0x14014aa20: clone returns a light pointer, no arguments beyond this.
        void* clone=(*reinterpret_cast<void* (***)(void*)>(light))[5](light);
        if(clone) Retain_ZI(clone);
        auto* position=static_cast<const Vec_ZI*>(location);
        Matrix_ZI transform{{{1,0,0,position->X},{0,1,0,position->Y},{0,0,1,position->Z}}};
        // alLightSource slot 11, 0x14014acd0 -> 0x14013f7c0 reads rdx=matrix; xmm1 is not an argument (rule 2).
        (*reinterpret_cast<void (***)(void*,void*)>(clone))[11](clone,&transform);
        auto* mode=Mode_ZI_Global();
        if(mode) {
            // Signature from call sites 0x14029fe44/56: rcx only, rax subsystem.
            auto subsystem=reinterpret_cast<void* (*)(void*)>(mode->VTable[32]);
            if(subsystem(mode)) {
                void* scene=subsystem(mode);
                // Signature from call site 0x14029fe62: rdx holds the addressing vtable, rcx only; rax.
                void* receiver=(*reinterpret_cast<void* (***)(void*)>(scene))[15](scene);
                if(receiver) {
                    // Signature from call site 0x14029fe73: rcx, rdx=cloned light; return ignored.
                    (*reinterpret_cast<void (***)(void*,void*)>(receiver))[21](receiver,clone);
                }
            }
        }
        Release_ZI(clone); Release_ZI(light);
    }
    if(type->CollisionIndex!=-1) Forward_Slot_Or_Null(&engine::graphics::Surface_FX_Database(),type->CollisionIndex,reinterpret_cast<Q>(&object->Transform));
    if(!object->Type->Strategic && !Query_ZI(object,8) && !Query_ZI(object,12))
        Dispatch_Optional_Signal_UB(statics::Signal_Generator(),registry,0x1c,reinterpret_cast<Q>(object));
    if(registry->Mode && Mode_Flag_ZI(registry->Mode,30) && object->Type->RefreshOwners>0) {
        auto* owner=Owner_At_ZI(object->Owner);
        if(owner) for(I i=0;i<Owner_Count_ZI();++i) {
            auto* other=Owner_At_ZI(i);
            if(other && Flag_Table_Is_Clear_For_Entry(owner,other)) Update_Player_Population_QD(other);
        }
    }
    if(object->Type->OwnerCounterValue>0) if(auto* owner=Owner_At_ZI(object->Owner)) Add_Counter_RZ(owner,1);
    if(collision::Type_Behavior_Index(object->Type,0)==0x40) if(auto* owner=Owner_At_ZI(object->Owner)) Adjust_Owner_Death_Counter_ZI(owner,1);
    gameobject::Update_Scaled_Unknown5C(reinterpret_cast<GameObjectClass*>(object),1.0f);
    float value=Modified_Player_Value_RH(object->Type,object);
    Set_Object_Shield_ZH(object,value);
    for(I i=0;i<(object->HardPoints?object->HardPoints->Count:0);++i) {
        if(void* point=Vector_Element_Or_Null(object,i)) Set_Clamped_Scalar_0_To_Limit(point,Get_Modified_Mode_Value_RI(point));
    }
    if(foundation::load_flag()) engine::application::Observe_Ion_Load_Creation(object);
    publish.Finish(Profile::SpawnPublish);
    return object;
}
REIMPL_REPLACE(0x14029f810, leaf::Create_Object_ZI);


void Destroy_Object_ZI(void* self, B effects) {
    struct Team_ZI { B Pad[0x58]; Type_ZI* Type; };
    struct Ability_ZI { B Pad[0x378]; I Count; };
    struct Radar_ZI { B Pad[0x10]; void* Entry; };
    struct Flagship_ZI { B Pad[0x18]; PtrVector_ZI Members; B Dirty; B Keep; };
    struct Motion_ZI { B Pad[0x2a8]; I State; };
    struct Bounds_ZI { B Pad[0xc]; float X,Y; };
    struct Context_ZI { Vec_ZI Position; U Zero; float Constants[4]; U Magic; I Kind; void* Target; Q A,BValue,C; I Mask; U Flags; U FlagsHigh; U OtherMagic; U OtherZero; U LastZero; U LastFlags; };
    static_assert(offsetof(Team_ZI,Type)==0x58);
    static_assert(offsetof(Ability_ZI,Count)==0x378);
    static_assert(offsetof(Radar_ZI,Entry)==0x10);
    static_assert(offsetof(Flagship_ZI,Members)==0x18);
    static_assert(offsetof(Flagship_ZI,Keep)==0x31);
    static_assert(offsetof(Motion_ZI,State)==0x2a8);
    static_assert(offsetof(Bounds_ZI,X)==0xc);
    static_assert(offsetof(Bounds_ZI,Y)==0x10);
    static_assert(offsetof(Context_ZI,Constants)==0x10);
    static_assert(offsetof(Context_ZI,Magic)==0x20);
    static_assert(offsetof(Context_ZI,Kind)==0x24);
    static_assert(offsetof(Context_ZI,Target)==0x28);
    static_assert(offsetof(Context_ZI,A)==0x30);
    static_assert(offsetof(Context_ZI,BValue)==0x38);
    static_assert(offsetof(Context_ZI,C)==0x40);
    static_assert(offsetof(Context_ZI,Mask)==0x48);
    static_assert(offsetof(Context_ZI,Flags)==0x4c);
    static_assert(offsetof(Context_ZI,FlagsHigh)==0x50);
    static_assert(offsetof(Context_ZI,OtherMagic)==0x54);
    static_assert(offsetof(Context_ZI,OtherZero)==0x58);
    static_assert(offsetof(Context_ZI,LastZero)==0x5c);
    static_assert(offsetof(Context_ZI,LastFlags)==0x60);
    auto* object=static_cast<Object_ZI*>(self);
    const B effectiveEffects=(object->Flags2&0x20)?effects:0;
    if(object->Flags&2) return;
    if(*engine::modes::Manager_Field<B,0x1e4>() && !(object->Flags2&2) && (!object->Link || object->Link->TeamMarker==-1)) {
        Type_ZI* type=object->Type;
        if(object->TeamMarker!=-1 && object->Team) type=static_cast<Team_ZI*>(object->Team)->Type;
        if(type->TrackLoss) if(auto* owner=Owner_At_ZI(object->Owner)) Append_Player_Value_TZ(owner,reinterpret_cast<Q>(type));
    }
    for(I index=0;index<2;++index) {
        const I ability=static_cast<I>(collision::Type_Behavior_Index(object->Type,static_cast<std::int32_t>(index)));
        if(Is_Unit_Ability_Enabled_VU(object,ability,1)) {
            Vec_ZI zero{0,0,0};
            ::leaf::Perform_Ability_ZH(object,ability,0,&zero,-1,0x3fffff);
        }
    }
    for(I i=0;i<2;++i) if(static_cast<I>(collision::Type_Behavior_Index(object->Type,static_cast<std::int32_t>(i)))==0x20) { gameobject::Remove_Radius_Object(object); break; }
    if(object->Type->AbilityValue>0 || (object->Ability && static_cast<Ability_ZI*>(object->Ability)->Count>0)) gameobject::Remove_Radius_Object(object);
    if(object->Radar && static_cast<Radar_ZI*>(object->Radar)->Entry) Remove_Radar_Entry_OE(engine::graphics::Radar_Field<void,0x0>(),static_cast<Radar_ZI*>(object->Radar)->Entry);
    auto* end=object->RecordsLast;
    auto* begin=object->RecordsFirst;
    for(auto* record=begin;record!=end;++record) gameobject::Destroy_Delayed_Damage(record);
    object->RecordsLast=object->RecordsFirst;
    object->Value3a8=0;
    auto* registry=static_cast<Registry_ZI*>(object->Registry);
    if(Mode_Flag_ZI(registry->Mode,30)==1) {
        bool spawn=effectiveEffects!=0;
        if(spawn && !engine::ability::Flag2a(engine::ability::Table_As<void>(),0x2e) && object->TeamMarker!=-1) {
            void* team=Query_ZI(object,0x16);
            for(I i=0;i<collision::Interface_Member_Count(team);++i) {
                void* member=collision::Interface_Member_At(team,i);
                if(member && Has_Unit_Ability_VO(member,0x2e)) { spawn=false; break; }
            }
        } else if(spawn && object->Pending) spawn=false;
        if(spawn) {
            if(!(object->Flags&0x80) && object->Type->DeathSpawn>0) {
                const float countValue=static_cast<float>(*engine::simulation::Synchronizer_Field<I,0x20>())*object->Type->DeathSpawn+static_cast<float>(*engine::simulation::Synchronizer_Field<I,0x0>());
                const I count=Round_Float_To_Int(countValue);
                I owner=object->Owner;
                if(object->CaptureMarker!=-1) owner=reinterpret_cast<Owner_ZI*>(leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),First_Element_With_Flag_108((&engine::factions::Primary()))))->Index;
                Append_Position_Record_QP(Mode_ZI_Global()->Tactical,count,object->Type,static_cast<U>(owner),reinterpret_cast<const U*>(&object->Position),reinterpret_cast<const U*>(&object->Orientation),0,0,1);
            }
            const auto bytes=static_cast<B*>(object->Type->SpawnLast)-static_cast<B*>(object->Type->SpawnFirst);
            const I choices=static_cast<I>(bytes/0x18);
            if(!(object->Flags&0x80) && choices) {
                I count=foundation::random_integer(engine::simulation::Random_State_Field<U>(),object->Type->SpawnMin,object->Type->SpawnMax);
                for(I iteration=0;iteration<count;++iteration) {
                    auto* type=reimpl::original<Type_ZI* (*)(void*)>(0x140378cb0)(object->Type);
                    if(!type) continue;
                    I ownerIndex=object->Owner;
                    auto* owner=Owner_At_ZI(ownerIndex);
                    if(!List_Contains_Pointer(type,owner->Faction)) {
                        const I ownerCount=Owner_Count_ZI();
                        for(I i=0;i<ownerCount;++i) {
                            auto* candidate=Owner_At_ZI(i);
                            if(List_Contains_Pointer(type,candidate->Faction)) { ownerIndex=candidate->Index; break; }
                        }
                    }
                    PtrVector_ZI created;
                    engine::modes::Install_Vector_Table(&created,engine::modes::Vector_Kind::Object_Pointers);
                    created.Items=nullptr; created.Count=0; created.Capacity=0;
                    Create_Type_At_Object_ZI(object->Registry,type,object,ownerIndex,object,&created,0,0,0);
                    if(!created.Count) { Tidy_Pointers_ZI(&created); continue; }
                    RefList_ZI list;
                    gameobject::Construct_Registry_Reference_List(&list);
                    auto add=[&](Object_ZI* member) {
                        if(Attach_Intrusive_Membership_BP(&list,member?member->ReferenceMember:nullptr,1)==1) Retain_ZI(member);
                        Move_Object_And_Children_XN(member,&object->Position.X);
                    };
                    for(I i=0;i<created.Count;++i) {
                        auto* member=created.Items[i];
                        if(member->TeamMarker!=-1) {
                            void* team=Query_ZI(member,0x16);
                            for(I j=0;j<collision::Interface_Member_Count(team);++j) add(static_cast<Object_ZI*>(collision::Interface_Member_At(team,j)));
                        } else add(member);
                    }
                    float radius;
                    if(object->Type->RadiusCount>0) radius=object->Type->RadiusValues[0];
                    else {
                        auto* bounds=static_cast<Bounds_ZI*>(GameObject_Get_Bounds_PA(object));
                        const float x=bounds->X*bounds->X;
                        const float y=bounds->Y*bounds->Y;
                        radius=foundation::Square_Root(x+y);
                    }
                    Context_ZI context;
                    context.Position=object->Position; context.Zero=0;
                    // Native move context at 0x140800850, including both unset coordinates.
                    context.Constants[0]=context.Constants[1]=0.0f;
                    context.Constants[2]=context.Constants[3]=std::bit_cast<float>(0x5d5e0b6bu);
                    context.Magic=0x5d5e0b6b; context.Kind=1; context.Target=nullptr;
                    context.A=0; context.BValue=0; context.C=0; context.Mask=0x20;
                    context.Flags=0x3f; context.FlagsHigh=0; context.OtherMagic=0x5d5e0b6b; context.OtherZero=0; context.LastZero=0; context.LastFlags=0x1000001;
                    Vec_ZI direction;
                    auto firstType=[&]()->Type_ZI* {
                        auto* node=list.Head.Prev;
                        void* member=node==&list.Head?nullptr:node->Member;
                        auto* first=member?reinterpret_cast<Object_ZI*>(static_cast<B*>(member)-0x18):nullptr;
                        return first->Type;
                    };
                    const float searchRadius=(1000.0f);
                    if(object->Render && object->Type->BonesLast-object->Type->BonesFirst>0) {
                        const char* name=Text_ZI(*object->Type->BonesFirst);
                        I index=Find_Owner_String_Index_RW(game::Get_Hierarchy_Model(object->Render),name);
                        Matrix_ZI matrix;
                        alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(object->Render),index,&matrix);
                        direction={matrix.M[0][0],matrix.M[1][0],matrix.M[2][0]};
                    } else {
                        Vec_ZI position=context.Position,output{0,0,0};
                        Find_Free_Position_ZA(object->Registry,&position.X,&output.X,firstType(),searchRadius,0,nullptr);
                        direction={output.X-context.Position.X,output.Y-context.Position.Y,output.Z-context.Position.Z};
                        float square=direction.Y*direction.Y+direction.X*direction.X;
                        square+=direction.Z*direction.Z;
                        if(square>0) {
                            const float half=square* (0.5f);
                            const I bits=std::bit_cast<I>(square);
                            float reciprocal=std::bit_cast<float>(static_cast<U>(0x5f375a86-(bits>>1)));
                            const float three=(1.5f);
                            reciprocal=reciprocal*(three-(reciprocal*half)*reciprocal);
                            reciprocal=reciprocal*(three-(reciprocal*half)*reciprocal);
                            direction.X*=reciprocal; direction.Y*=reciprocal; direction.Z*=reciprocal;
                        }
                    }
                    context.Position.Z+=direction.Z*radius; context.Position.Y+=direction.Y*radius; context.Position.X+=direction.X*radius;
                    if(list.Count>0) {
                        Vec_ZI position=context.Position;
                        Find_Free_Position_ZA(object->Registry,&position.X,&context.Position.X,firstType(),searchRadius,0,nullptr);
                        reimpl::original<void (*)(void*,void*,const void*,void*,B,B)>(0x1402a7b80)(object->Registry,&list,&context,&context,0,0);
                    }
                    gameobject::Install_Registry_Reference_List_Table(&list);
                    while(list.Head.Prev!=&list.Head) {
                        void* member=list.Head.Prev->Member;
                        if(!member || !reinterpret_cast<Object_ZI*>(static_cast<B*>(member)-0x18)) break;
                        void* out;
                        member=Take_First_Membership(&list,&out);
                        if(member) Release_ZI(static_cast<B*>(member)-0x18);
                    }
                    Set_Generic_Multi_Linked_List_Vtable_RW(&list);
                    engine::modes::Install_Vector_Table(&created,engine::modes::Vector_Kind::Object_Pointers);
                    Tidy_Pointers_ZI(&created);
                }
            }
        } else if(object->Flagship && effectiveEffects) {
            auto* group=static_cast<Flagship_ZI*>(object->Flagship);
            if(group->Members.Count>0) {
                auto* member=group->Members.Items[0];
                if(member && member->Thief) {
                    I owner=static_cast<std::int32_t>(::tiny::Get_Dword_Field<0x14>(member->Thief));
                    reimpl::original<void (*)(void*,I,void*)>(0x14038e5a0)(object,owner,nullptr);
                }
            }
        }
        if(object->Flagship) {
            I code=object->Marker382!=-1?0x50:object->Marker381!=-1?0x4f:object->Marker388!=-1?0x56:-1;
            void* behavior=code!=-1?Query_ZI(object,code):nullptr;
            if(behavior) {
                if(object->Marker388!=-1 && object->Locomotor && static_cast<Motion_ZI*>(object->Locomotor)->State) Transfer_Or_Destroy_Flagship_Members_ZI(object->Flagship,object,nullptr);
                else reimpl::original<void (*)(void*,void*)>(0x140444c40)(behavior,object);
            } else if(static_cast<Flagship_ZI*>(object->Flagship)->Keep==1) reimpl::original<bool (*)(void*,void*)>(0x14037a060)(object->Flagship,object);
            else Transfer_Or_Destroy_Flagship_Members_ZI(object->Flagship,object,nullptr);
        }
    }
    if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())==1 && object->Type->CountOwner) if(auto* owner=Owner_At_ZI(object->Owner)) Set_Technology_Level_YD(owner,owner->Count84-1,0,0);
    if(Mode_Flag_ZI(Mode_ZI_Global(),30) && object->Type->RefreshOwners>0) {
        auto* owner=Owner_At_ZI(object->Owner);
        if(owner) for(I i=0;i<Owner_Count_ZI();++i) {
            auto* other=Owner_At_ZI(i);
            if(other && Flag_Table_Is_Clear_For_Entry(owner,other)) Update_Player_Population_QD(other);
        }
    }
    leaf::Queue_Object_Removal_ZJ(object->Registry,object);
    if(object->Link && object->Link->Planet) {
        if(object->Marker391!=-1) Set_Sub_150_Object_Value(object->Link->Planet,object,object->Link,-1);
        else if(object->Marker392!=-1) Set_Sub_168_Object_Value(object->Link->Planet,object,object->Link,-1);
    }
}
REIMPL_REPLACE(0x140391310, leaf::Destroy_Object_ZI);

} // namespace leaf
