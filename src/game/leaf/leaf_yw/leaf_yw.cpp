#include "game/application/content_title.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/ai/build_task.hpp"
#include <stdexcept>
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/statics/static_templates.hpp"
#include "game/players/color_lookup.hpp"
#include "game/leaf/leaf_ge/membership_bridge.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"
#include "game/leaf/leaf_ac/leaf_api_ac.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/players/index_lookup.hpp"
#include "game/render/model_refresh.hpp"
#include "game/lua/lua_api.hpp"
#include "game/config/game_constants.hpp"
#include "game/collision/collision_common.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/cleanup.hpp"
#include <stdexcept>
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/search_paths.hpp"
#include "game/lua/script/named_pool.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/lua/script/diagnostics.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/render/renderable.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/random_state.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/render/color_conversion.hpp"
#include "game/render/color_components.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/graphics_detail.hpp"
#include "game/render/terrain_material.hpp"
#include "game/render/terrain_water.hpp"
#include "game/render/terrain_patch.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/transition_effects.hpp"
#include "game/render/model_access.hpp"
#include "game/render/particle_curves.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/localization/database.hpp"
// Leaf yw: recovered functions; descriptive names are used where original names are unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_yu/leaf_api_yu.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include <cstddef>
#include <cmath>
#include "game/leaf/leaf_yj/leaf_api_yj.hpp"
#include <windows.h>
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include <cstring>
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_pw/leaf_api_pw.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"

namespace {
// Scenario preview records, fields established by 140033d50.
struct PreviewType {
 std::uint8_t Pad[0x30];std::uint8_t Animation;std::uint8_t Pad31[0x627];float Scale;
 std::uint8_t Pad65c[0xfe4];float Time;std::uint8_t Pad1644[0x50c];PreviewType* Ground;std::uint8_t Pad1b58[8];PreviewType* Space;
};
static_assert(offsetof(PreviewType,Animation)==0x30);
static_assert(offsetof(PreviewType,Scale)==0x658);
static_assert(offsetof(PreviewType,Time)==0x1640);
static_assert(offsetof(PreviewType,Ground)==0x1b50);
static_assert(offsetof(PreviewType,Space)==0x1b60);
struct PreviewRecord {std::uintptr_t Key;PreviewType* Type;};
static_assert(sizeof(PreviewRecord)==0x10);
static_assert(offsetof(PreviewRecord,Type)==8);
struct PreviewScenario {std::uint8_t Pad[0x938];PreviewRecord* Fallback;std::int32_t FallbackCount;std::uint8_t Pad944[0x14];PreviewRecord* Space;std::int32_t SpaceCount;std::uint8_t Pad964[0x14];PreviewRecord* Ground;std::int32_t GroundCount;};
static_assert(offsetof(PreviewScenario,Fallback)==0x938);
static_assert(offsetof(PreviewScenario,FallbackCount)==0x940);
static_assert(offsetof(PreviewScenario,Space)==0x958);
static_assert(offsetof(PreviewScenario,SpaceCount)==0x960);
static_assert(offsetof(PreviewScenario,Ground)==0x978);
static_assert(offsetof(PreviewScenario,GroundCount)==0x980);
struct PreviewOwner {std::uint8_t Pad[0x818];std::int32_t Index;std::uint8_t Pad81c[4];PreviewScenario* Scenario;void* Shadow;game_stl::Vector<void*> Models;};
static_assert(offsetof(PreviewOwner,Index)==0x818);
static_assert(offsetof(PreviewOwner,Scenario)==0x820);
static_assert(offsetof(PreviewOwner,Shadow)==0x828);
static_assert(offsetof(PreviewOwner,Models)==0x830);
struct PreviewMode {void* Vtable;std::uint8_t Pad8[0x10];void* Scenarios;std::uint8_t Pad20[0x2ac];std::uint8_t Refresh;std::uint8_t Pad2cd[0x6b];void* Scene;};
static_assert(offsetof(PreviewMode,Scenarios)==0x18);
static_assert(offsetof(PreviewMode,Refresh)==0x2cc);
static_assert(offsetof(PreviewMode,Scene)==0x338);
struct PreviewPlayer {std::uint8_t Pad[0x68];void* Settings;};
static_assert(offsetof(PreviewPlayer,Settings)==0x68);
struct PreviewSettings {std::uint8_t Pad[0x2678];game_stl::String Name;};
static_assert(offsetof(PreviewSettings,Name)==0x2678);
struct PreviewShadow {std::uint8_t Pad[0x94];std::uint8_t Enabled;std::uint8_t Pad95[0x1b];float Scale;std::uint8_t Padb4[4];float Color[4];std::uint8_t Padc8[0x18];std::uint32_t Index;};
static_assert(offsetof(PreviewShadow,Enabled)==0x94);
static_assert(offsetof(PreviewShadow,Scale)==0xb0);
static_assert(offsetof(PreviewShadow,Color)==0xb8);
static_assert(offsetof(PreviewShadow,Index)==0xe0);
struct PreviewChild {std::uint8_t Pad[0x30];std::uint8_t Flags;};
static_assert(offsetof(PreviewChild,Flags)==0x30);
struct ComponentLayout;
// GUI panel fields consumed by 140308890; components use call-site slot signatures.
struct PanelRows {
 std::uint8_t Pad[0x560];DynamicVectorClass<ComponentLayout*> Primary;
 void* PrimaryBack;void* PrimaryFrame;void* PrimaryGlow;std::uintptr_t Empty;
 std::uint8_t Pad598[0x10];float PrimaryLeft,PrimaryRight,PrimaryWidth,AlternateLeft,AlternateRight,AlternateWidth;
 std::uint8_t Pad5c0[0x18];DynamicVectorClass<ComponentLayout*> Alternate;
 void* AlternateBack;void* AlternateFrame;void* AlternateGlow;
 std::uint8_t Pad608[0x9b8];void* Camera;std::uint8_t Padfc8[0x38];float BorderX,BorderY,ScaleX,ScaleY;
 std::uint8_t Pad1010[0x110c];std::int32_t Mode;std::uint8_t Pad2120[0x593];std::uint8_t Dirty;
 std::uint8_t Pad26b4[0x1dc];const float* (*Offset)();std::uint8_t Pad2898[0x70];void* Selection;
 std::uint8_t Pad2910[0x124];std::uint8_t Special;std::uint8_t Pad2a35[0x123];std::uint8_t Centered;
};
static_assert(offsetof(PanelRows,Primary)==0x560);
static_assert(offsetof(PanelRows,PrimaryBack)==0x578);
static_assert(offsetof(PanelRows,PrimaryFrame)==0x580);
static_assert(offsetof(PanelRows,PrimaryGlow)==0x588);
static_assert(offsetof(PanelRows,Empty)==0x590);
static_assert(offsetof(PanelRows,PrimaryLeft)==0x5a8);
static_assert(offsetof(PanelRows,PrimaryRight)==0x5ac);
static_assert(offsetof(PanelRows,PrimaryWidth)==0x5b0);
static_assert(offsetof(PanelRows,AlternateLeft)==0x5b4);
static_assert(offsetof(PanelRows,AlternateRight)==0x5b8);
static_assert(offsetof(PanelRows,AlternateWidth)==0x5bc);
static_assert(offsetof(PanelRows,Alternate)==0x5d8);
static_assert(offsetof(PanelRows,AlternateBack)==0x5f0);
static_assert(offsetof(PanelRows,AlternateFrame)==0x5f8);
static_assert(offsetof(PanelRows,AlternateGlow)==0x600);
static_assert(offsetof(PanelRows,Camera)==0xfc0);
static_assert(offsetof(PanelRows,BorderX)==0x1000);
static_assert(offsetof(PanelRows,BorderY)==0x1004);
static_assert(offsetof(PanelRows,ScaleX)==0x1008);
static_assert(offsetof(PanelRows,ScaleY)==0x100c);
static_assert(offsetof(PanelRows,Mode)==0x211c);
static_assert(offsetof(PanelRows,Dirty)==0x26b3);
static_assert(offsetof(PanelRows,Offset)==0x2890);
static_assert(offsetof(PanelRows,Selection)==0x2908);
static_assert(offsetof(PanelRows,Special)==0x2a34);
static_assert(offsetof(PanelRows,Centered)==0x2b58);
struct PanelDimensions {std::uint8_t Pad[0x14];float Width,Height;};
static_assert(offsetof(PanelDimensions,Width)==0x14);
static_assert(offsetof(PanelDimensions,Height)==0x18);
struct EffectDefinition {std::uint8_t Pad[0x20];std::uint32_t Id;std::uint8_t Pad24[4];game_stl::String Name;void* Model;float Scale;std::uint32_t Duration;std::uint8_t Reuse,Follow;};
static_assert(offsetof(EffectDefinition,Id)==0x20);
static_assert(offsetof(EffectDefinition,Name)==0x28);
static_assert(offsetof(EffectDefinition,Model)==0x48);
static_assert(offsetof(EffectDefinition,Scale)==0x50);
static_assert(offsetof(EffectDefinition,Duration)==0x54);
static_assert(offsetof(EffectDefinition,Reuse)==0x58);
static_assert(offsetof(EffectDefinition,Follow)==0x59);
struct EffectNode {EffectNode* Left;EffectNode* Parent;EffectNode* Right;std::uint8_t Color,Nil;std::uint8_t Pad1a[6];std::uint32_t Key;std::uint8_t Pad24[4];EffectDefinition* Value;};
static_assert(offsetof(EffectNode,Left)==0);
static_assert(offsetof(EffectNode,Parent)==8);
static_assert(offsetof(EffectNode,Right)==0x10);
static_assert(offsetof(EffectNode,Nil)==0x19);
static_assert(offsetof(EffectNode,Key)==0x20);
static_assert(offsetof(EffectNode,Value)==0x28);
struct EffectInstance {void* Model;std::uint32_t Duration;std::uint8_t Follow,PadD[3];void* Object;std::uint32_t Id,Frame;};
static_assert(sizeof(EffectInstance)==0x20);
static_assert(offsetof(EffectInstance,Model)==0);
static_assert(offsetof(EffectInstance,Duration)==8);
static_assert(offsetof(EffectInstance,Follow)==0xc);
static_assert(offsetof(EffectInstance,Object)==0x10);
static_assert(offsetof(EffectInstance,Id)==0x18);
static_assert(offsetof(EffectInstance,Frame)==0x1c);
struct EffectOwner {
 void* Coordinates;std::int32_t Mode;std::uint8_t Padc[0x68];float Bounds[4];
 std::uint8_t Pad84[0x60];float AlternateBounds[4];std::uint8_t Padf4[0x44];void* Scene;EffectNode* Head;
 std::uint8_t Pad148[0x378];game_stl::Vector<EffectInstance*> Instances;std::uint8_t Pad4d8[0x45];std::uint8_t Enabled;
};
static_assert(offsetof(EffectOwner,Coordinates)==0);
static_assert(offsetof(EffectOwner,Mode)==8);
static_assert(offsetof(EffectOwner,Bounds)==0x74);
static_assert(offsetof(EffectOwner,AlternateBounds)==0xe4);
static_assert(offsetof(EffectOwner,Scene)==0x138);
static_assert(offsetof(EffectOwner,Head)==0x140);
static_assert(offsetof(EffectOwner,Instances)==0x4c0);
static_assert(offsetof(EffectOwner,Enabled)==0x51d);
struct EffectTracker {std::uint8_t Pad[0x10];EffectInstance* Instance;std::uint32_t Id;std::uint8_t Pad1c[4];};
static_assert(offsetof(EffectTracker,Instance)==0x10);
static_assert(offsetof(EffectTracker,Id)==0x18);
struct TrackedObject {std::uint8_t Pad[0x200];EffectTracker* Tracker;};
static_assert(offsetof(TrackedObject,Tracker)==0x200);
struct Matrix34 {float M[3][4];};
static_assert(sizeof(Matrix34)==0x30);
static_assert(offsetof(Matrix34,M)==0);
struct IntrusiveOwner;
struct IntrusiveLink;
// GameObjectTypeClass fields read by model refresh. All offsets are taken from 1403a4820.
struct RenderType {
 std::uint8_t Pad[0x30];std::uint8_t AnimationMode;std::uint8_t Pad31[0xc];std::uint8_t Cull;
 std::uint8_t Pad3e[0x48];std::uint8_t ModelFlag;std::uint8_t Pad87[0x52];std::uint8_t Occlude;
 std::uint8_t Padda[0x166];std::uint32_t ModelValue;
 std::uint8_t Pad244[0x4c];void* TeamModel;std::uint8_t Pad298[0x68];std::uint32_t Minimum[3],Maximum[3];
 std::uint8_t Pad318[0x328];float AnimationSpeed;std::uint8_t Pad644[0xffc];float AnimationTime;
 std::uint8_t Pad1644[0x17c];std::uint32_t ShadowPosition[2];float ShadowRadius;std::uint32_t ShadowMode;
 std::uint8_t Pad17d0[0x20];game_stl::String ShadowName;
};
static_assert(offsetof(RenderType,AnimationMode)==0x30);
static_assert(offsetof(RenderType,Cull)==0x3d);
static_assert(offsetof(RenderType,ModelFlag)==0x86);
static_assert(offsetof(RenderType,Occlude)==0xd9);
static_assert(offsetof(RenderType,ModelValue)==0x240);
static_assert(offsetof(RenderType,TeamModel)==0x290);
static_assert(offsetof(RenderType,Minimum)==0x300);
static_assert(offsetof(RenderType,Maximum)==0x30c);
static_assert(offsetof(RenderType,AnimationSpeed)==0x640);
static_assert(offsetof(RenderType,AnimationTime)==0x1640);
static_assert(offsetof(RenderType,ShadowPosition)==0x17c0);
static_assert(offsetof(RenderType,ShadowRadius)==0x17c8);
static_assert(offsetof(RenderType,ShadowMode)==0x17cc);
static_assert(offsetof(RenderType,ShadowName)==0x17f0);
struct FrustumOwner {std::uint8_t Pad[0xf4];std::uint8_t Planes[0x60];};
static_assert(offsetof(FrustumOwner,Planes)==0xf4);
struct ModeScene {std::uint8_t Pad[0x40];FrustumOwner* Frustum;};
static_assert(offsetof(ModeScene,Frustum)==0x40);
struct RenderMode {void* Vtable;std::uint8_t Pad8[0x88];ModeScene* Scene;std::uint8_t Pad98[0x2a0];void* ShadowScene;};
static_assert(offsetof(RenderMode,Scene)==0x90);
static_assert(offsetof(RenderMode,ShadowScene)==0x338);
struct RenderManager {std::uint8_t Pad[0x20];RenderMode* Mode;std::uint8_t Pad28[0x616];std::uint8_t Replay;};
static_assert(offsetof(RenderManager,Mode)==0x20);
static_assert(offsetof(RenderManager,Replay)==0x63e);
struct RenderObject;
struct TeamObjects {std::uint8_t Pad[0x10];RenderObject** Entries;std::int32_t Count;};
static_assert(offsetof(TeamObjects,Entries)==0x10);
static_assert(offsetof(TeamObjects,Count)==0x18);
// GameObjectClass; no compiled virtual declaration is introduced.
struct RenderObject {
 void* Vtable;std::uint8_t Pad8[0x50];std::int32_t Player;std::uint8_t Pad5c[0x1c];float Position[3];
 std::uint8_t Pad84[8];float Angle;std::uint8_t Pad90[0x30];TeamObjects* Team;
 std::uint8_t Padc8[0x1d0];RenderType* Type;void* Model;std::uint8_t Pad2a8[0x10];RenderManager* Manager;
 std::uint8_t Pad2c0[0x20];RenderObject* Parent;std::uint8_t Pad2e8[8];std::int32_t AttachIndex;
 std::uint8_t Pad2f4[4];void* ParentModel;std::uint8_t Pad300[0x3e];std::int8_t Slot;
 std::uint8_t Pad33f[0xc];std::int8_t OtherSlot;std::uint8_t Pad34c[0x52];std::uint8_t Registered,Visible,Flags,Flags2;
};
static_assert(offsetof(RenderObject,Player)==0x58);
static_assert(offsetof(RenderObject,Position)==0x78);
static_assert(offsetof(RenderObject,Angle)==0x8c);
static_assert(offsetof(RenderObject,Team)==0xc0);
static_assert(offsetof(RenderObject,Type)==0x298);
static_assert(offsetof(RenderObject,Model)==0x2a0);
static_assert(offsetof(RenderObject,Manager)==0x2b8);
static_assert(offsetof(RenderObject,Parent)==0x2e0);
static_assert(offsetof(RenderObject,AttachIndex)==0x2f0);
static_assert(offsetof(RenderObject,ParentModel)==0x2f8);
static_assert(offsetof(RenderObject,Slot)==0x33e);
static_assert(offsetof(RenderObject,OtherSlot)==0x34b);
static_assert(offsetof(RenderObject,Registered)==0x39e);
static_assert(offsetof(RenderObject,Visible)==0x39f);
static_assert(offsetof(RenderObject,Flags)==0x3a0);
static_assert(offsetof(RenderObject,Flags2)==0x3a1);
struct HierarchyLayout {std::uint8_t Pad[0x150];void (*Callback)(void*,void*,std::uintptr_t,std::uintptr_t);std::uint8_t Pad158[0x48];std::uint32_t Value;};
static_assert(offsetof(HierarchyLayout,Callback)==0x150);
static_assert(offsetof(HierarchyLayout,Value)==0x1a0);
struct ModelFlags {std::uint8_t Pad[0x32];std::uint8_t Flags;};
static_assert(offsetof(ModelFlags,Flags)==0x32);
struct OcclusionPass {void* Vtable;std::uint8_t Pad8[8];std::uint8_t Membership[0x20];};
static_assert(offsetof(OcclusionPass,Membership)==0x10);
struct AttachmentIterator {IntrusiveOwner* Owner;IntrusiveLink* Current;};
static_assert(sizeof(AttachmentIterator)==0x10);
struct BehaviorFlag {std::uint8_t Pad[0x54];std::uint8_t Flag;};
static_assert(offsetof(BehaviorFlag,Flag)==0x54);
struct ComponentLayout;
struct ControlType {
    std::uint8_t Pad[0xd7];std::uint8_t Flag;std::uint8_t Padd8[0x578];std::uint32_t Kind;
    std::uint8_t Pad654[0xff4];std::uint64_t Categories;std::uint8_t Pad1650[0x4ec];std::int32_t ControlsKind;
    std::uint8_t Pad1b40[0x820];std::int32_t Count;
};
static_assert(offsetof(ControlType,Flag)==0xd7);
static_assert(offsetof(ControlType,Kind)==0x650);
static_assert(offsetof(ControlType,Categories)==0x1648);
static_assert(offsetof(ControlType,ControlsKind)==0x1b3c);
static_assert(offsetof(ControlType,Count)==0x2360);
struct ControlObject {std::uint8_t Pad[0x298];ControlType* Type;std::uint8_t Pad2a0[0x10];ControlObject* Parent;std::uint8_t Pad2b8[0x90];std::int8_t Slot;};
static_assert(offsetof(ControlObject,Type)==0x298);
static_assert(offsetof(ControlObject,Parent)==0x2b0);
static_assert(offsetof(ControlObject,Slot)==0x348);
struct ControlSet {ComponentLayout* First;ComponentLayout* Second;void* Color;void* Other[3];void** Extra;void* Special[3];std::int32_t Count;std::uint8_t Pad54;std::uint8_t Flag;std::uint8_t Pad56[2];};
static_assert(sizeof(ControlSet)==0x58);
static_assert(offsetof(ControlSet,First)==0);
static_assert(offsetof(ControlSet,Second)==8);
static_assert(offsetof(ControlSet,Color)==0x10);
static_assert(offsetof(ControlSet,Other)==0x18);
static_assert(offsetof(ControlSet,Extra)==0x30);
static_assert(offsetof(ControlSet,Special)==0x38);
static_assert(offsetof(ControlSet,Count)==0x50);
static_assert(offsetof(ControlSet,Flag)==0x55);
struct ControlNode {ControlNode* Left;ControlNode* Parent;ControlNode* Right;std::uint8_t Color,Nil;std::uint8_t Pad1a[6];std::uintptr_t Key;ControlSet* Value;};
static_assert(sizeof(ControlNode)==0x30);
static_assert(offsetof(ControlNode,Left)==0);
static_assert(offsetof(ControlNode,Parent)==8);
static_assert(offsetof(ControlNode,Right)==0x10);
static_assert(offsetof(ControlNode,Nil)==0x19);
static_assert(offsetof(ControlNode,Key)==0x20);
static_assert(offsetof(ControlNode,Value)==0x28);
struct ControlTree {ControlNode* Head;std::uint64_t Size;};
struct ControlPanel {std::uint8_t Pad[0x2018];ControlTree Tree;std::uint8_t Pad2028[0xf4];std::int32_t Mode;};
static_assert(offsetof(ControlPanel,Tree)==0x2018);
static_assert(offsetof(ControlPanel,Mode)==0x211c);
struct TreeLocation {ControlNode* Parent;std::uint32_t Left;std::uint32_t Padding;};
static_assert(sizeof(TreeLocation)==0x10);
struct ReloadScript {std::uint8_t Pad[0x88];game_stl::String Name;std::uint8_t Pada8[0x7b];std::uint8_t Keep,Active,Pad125,Invalid;};
static_assert(offsetof(ReloadScript,Name)==0x88);
static_assert(offsetof(ReloadScript,Keep)==0x123);
static_assert(offsetof(ReloadScript,Active)==0x124);
static_assert(offsetof(ReloadScript,Invalid)==0x126);
struct ReloadNode {ReloadNode* Next;ReloadNode* Prev;std::uint64_t Key;ReloadScript* Script;};
static_assert(offsetof(ReloadNode,Next)==0);
static_assert(offsetof(ReloadNode,Script)==0x18);
struct ScriptListNode {ScriptListNode* Next;ScriptListNode* Prev;ReloadScript* Script;};
static_assert(offsetof(ScriptListNode,Next)==0);
static_assert(offsetof(ScriptListNode,Script)==0x10);
struct ScriptGroup {ScriptGroup* Next;ScriptGroup* Prev;game_stl::String Key;ScriptListNode* Head;std::uint64_t Size;};
static_assert(offsetof(ScriptGroup,Next)==0);
static_assert(offsetof(ScriptGroup,Prev)==8);
static_assert(offsetof(ScriptGroup,Key)==0x10);
static_assert(offsetof(ScriptGroup,Head)==0x30);
struct GroupBucket {ScriptGroup* First;ScriptGroup* Last;};
struct GroupMap {std::uint8_t Pad[8];ScriptGroup* Head;std::uint64_t Size;GroupBucket* Buckets;std::uint8_t Pad20[0x10];std::uint64_t Mask;};
static_assert(offsetof(GroupMap,Head)==8);
static_assert(offsetof(GroupMap,Size)==0x10);
static_assert(offsetof(GroupMap,Buckets)==0x18);
static_assert(offsetof(GroupMap,Mask)==0x30);
void Tidy_Strings_YW(game_stl::Vector<game_stl::String>& v){if(v.First){for(auto* p=v.First;p!=v.Last;++p)game_stl::Tidy(p);game_stl::Free_Storage(&v);}}
struct IntrusiveLink {void* Vtable;IntrusiveLink* Next;IntrusiveLink* Previous;void* Member;};
static_assert(offsetof(IntrusiveLink,Next)==8);
static_assert(offsetof(IntrusiveLink,Previous)==0x10);
static_assert(offsetof(IntrusiveLink,Member)==0x18);
struct IntrusiveOwner {void* Vtable;IntrusiveLink Sentinel;std::uint64_t Unknown28;std::uint32_t Count;};
static_assert(offsetof(IntrusiveOwner,Sentinel)==8);
static_assert(offsetof(IntrusiveOwner,Count)==0x30);
struct BuildTarget {std::uint8_t Pad[0xf0];void* Script;};
static_assert(offsetof(BuildTarget,Script)==0xf0);
struct PlanBehavior {std::uint8_t Pad[0x10];void* Vtable;std::uint8_t Pad18[0x18c];float Refund;};
static_assert(offsetof(PlanBehavior,Vtable)==0x10);
static_assert(offsetof(PlanBehavior,Refund)==0x1a4);
struct Layer58 {std::uint8_t Pad[0x58];void* Value;};
static_assert(offsetof(Layer58,Value)==0x58);
struct Layer28 {std::uint8_t Pad[0x28];Layer58* Value;};
static_assert(offsetof(Layer28,Value)==0x28);
struct Layer48 {std::uint8_t Pad[0x48];Layer28* Value;};
static_assert(offsetof(Layer48,Value)==0x48);
struct StatisticsRoot {std::uint8_t Pad[0x28];Layer48* Value;};
static_assert(offsetof(StatisticsRoot,Value)==0x28);
struct ProductionPlan {std::uint8_t Pad[0x68];PlanBehavior* Behavior;std::uint8_t Pad70[0x20];StatisticsRoot* Statistics;};
static_assert(offsetof(ProductionPlan,Behavior)==0x68);
static_assert(offsetof(ProductionPlan,Statistics)==0x90);
struct TaskListOwner {std::uint8_t Pad[0x38];void* Tasks;IntrusiveOwner* Members;};
static_assert(offsetof(TaskListOwner,Tasks)==0x38);
static_assert(offsetof(TaskListOwner,Members)==0x40);
struct TaskRoot {std::uint8_t Pad[0x50];TaskListOwner* Owner;};
static_assert(offsetof(TaskRoot,Owner)==0x50);
struct TaskResult {std::uint8_t Pad[0x28];TaskRoot* Root;};
static_assert(offsetof(TaskResult,Root)==0x28);
struct ProductionScript {
    std::uint8_t Pad[0x48];void* Script;std::uint8_t Pad50[8];void* Player;
    std::uint8_t Pad60[8];game_stl::Vector<void*> Callbacks;std::uint8_t Stopped;
    std::uint8_t Pad81[7];ProductionPlan* Plan;std::uint8_t Pad90[0x18];std::uint8_t Selected;
};
static_assert(offsetof(ProductionScript,Script)==0x48);
static_assert(offsetof(ProductionScript,Player)==0x58);
static_assert(offsetof(ProductionScript,Callbacks)==0x68);
static_assert(offsetof(ProductionScript,Stopped)==0x80);
static_assert(offsetof(ProductionScript,Plan)==0x88);
static_assert(offsetof(ProductionScript,Selected)==0xa8);
struct BuildTask {
    std::uint8_t Pad[0x30];std::uint64_t Identity30;std::uint8_t Pad38[8];std::uint64_t Identity40;
    std::uint8_t Pad48[8];std::uint64_t Identity50;std::uint8_t Pad58[0x10];std::uint64_t Value68,Value70;
    std::uint32_t Value78;std::uint8_t Flag7c,Pad7d[3];std::uint64_t Value80;void* Object;
    std::uint8_t Pad90[8];std::uint64_t Value98;BuildTarget* Target;std::uint8_t FlagA8,PadA9[7];
    void* ValueB0;void* ValueB8;IntrusiveOwner* Members;void* Child;std::uint8_t FlagD0,PadD1[3];
    std::uint32_t ValueD4;std::uint8_t FlagD8,FlagD9,FlagDA,PadDB;std::uint32_t ValueDC,ValueE0;
};
static_assert(offsetof(BuildTask,Identity30)==0x30);
static_assert(offsetof(BuildTask,Identity40)==0x40);
static_assert(offsetof(BuildTask,Identity50)==0x50);
static_assert(offsetof(BuildTask,Value68)==0x68);
static_assert(offsetof(BuildTask,Value70)==0x70);
static_assert(offsetof(BuildTask,Value78)==0x78);
static_assert(offsetof(BuildTask,Flag7c)==0x7c);
static_assert(offsetof(BuildTask,Value80)==0x80);
static_assert(offsetof(BuildTask,Object)==0x88);
static_assert(offsetof(BuildTask,Value98)==0x98);
static_assert(offsetof(BuildTask,Target)==0xa0);
static_assert(offsetof(BuildTask,FlagA8)==0xa8);
static_assert(offsetof(BuildTask,ValueB0)==0xb0);
static_assert(offsetof(BuildTask,ValueB8)==0xb8);
static_assert(offsetof(BuildTask,Members)==0xc0);
static_assert(offsetof(BuildTask,Child)==0xc8);
static_assert(offsetof(BuildTask,FlagD0)==0xd0);
static_assert(offsetof(BuildTask,ValueD4)==0xd4);
static_assert(offsetof(BuildTask,FlagD8)==0xd8);
static_assert(offsetof(BuildTask,FlagD9)==0xd9);
static_assert(offsetof(BuildTask,FlagDA)==0xda);
static_assert(offsetof(BuildTask,ValueDC)==0xdc);
static_assert(offsetof(BuildTask,ValueE0)==0xe0);
struct ObjectIdentifier {std::uint8_t Pad[0x11c];std::uint32_t Id;};
static_assert(offsetof(ObjectIdentifier,Id)==0x11c);
struct Point3 { float X,Y,Z; };
static_assert(offsetof(Point3,X)==0);
static_assert(offsetof(Point3,Y)==4);
static_assert(offsetof(Point3,Z)==8);
// Slot signatures below are taken from the call sites cited beside each use.
template<class Fn> Fn Slot_YW(void* object,std::size_t slot) {return (*static_cast<Fn**>(object))[slot];}
struct Color4 { float R,G,B,A; };
static_assert(sizeof(Color4)==0x10);
static_assert(offsetof(Color4,R)==0);
static_assert(offsetof(Color4,G)==4);
static_assert(offsetof(Color4,B)==8);
static_assert(offsetof(Color4,A)==12);
struct ComponentLayout { std::uint8_t Pad[0x80]; void* Resource; std::uint8_t Pad88[0x10]; std::uint64_t Position; std::uint8_t Pada0[8]; std::uint32_t Id; };
static_assert(offsetof(ComponentLayout,Resource)==0x80);
static_assert(offsetof(ComponentLayout,Position)==0x98);
static_assert(offsetof(ComponentLayout,Id)==0xa8);
struct DisplayType { std::uint8_t Pad[0x140]; game_stl::WString DisplayName; std::uint8_t Pad160[0x16c0]; game_stl::String Icon; };
static_assert(offsetof(DisplayType,DisplayName)==0x140);
static_assert(offsetof(DisplayType,Icon)==0x1820);
struct IconObject { std::uint8_t Pad[0x298]; DisplayType* Type; std::uint8_t Pad2a0[0x100]; std::uint8_t Flags; };
static_assert(offsetof(IconObject,Type)==0x298);
static_assert(offsetof(IconObject,Flags)==0x3a0);
struct OwnerId { std::uint32_t Other; std::int32_t Id; };
static_assert(offsetof(OwnerId,Id)==4);
struct PlayerColor {std::uint8_t Pad[0x50];std::int32_t Index;std::uint8_t Pad54[0x14];void* ColorSource;};
static_assert(offsetof(PlayerColor,Index)==0x50);
static_assert(offsetof(PlayerColor,ColorSource)==0x68);
struct IconPair {ComponentLayout* Main;ComponentLayout* Background;std::uint64_t Unwritten;};
static_assert(sizeof(IconPair)==0x18);
struct PanelLayout {
    std::uint8_t Pad[0x560];DynamicVectorClass<void*> Primary;
    std::uint8_t Pad578[0x38];float Width;std::uint8_t Pad5b4[8];float AlternateWidth;
    std::uint8_t Pad5c0[0x18];DynamicVectorClass<void*> Alternate;
    std::uint8_t Pad5f0[0xa10];float ScaleX;
    std::uint8_t Pad1004[0x10b0];std::uint32_t SellState;std::uint64_t SellObject;
    std::uint8_t Pad20c0[0x18];void* SellComponent;std::uint8_t Pad20e0[0x4c];Point3 SellPosition;
};
static_assert(offsetof(PanelLayout,Primary)==0x560);
static_assert(offsetof(PanelLayout,Width)==0x5b0);
static_assert(offsetof(PanelLayout,AlternateWidth)==0x5bc);
static_assert(offsetof(PanelLayout,Alternate)==0x5d8);
static_assert(offsetof(PanelLayout,ScaleX)==0x1000);
static_assert(offsetof(PanelLayout,SellState)==0x20b4);
static_assert(offsetof(PanelLayout,SellObject)==0x20b8);
static_assert(offsetof(PanelLayout,SellComponent)==0x20d8);
static_assert(offsetof(PanelLayout,SellPosition)==0x212c);
struct FontMetrics { std::uint8_t Pad[0x10]; std::int32_t Height; };
static_assert(offsetof(FontMetrics,Height)==0x10);
struct TextMetrics {void* Vtable;FontMetrics* Font;std::uint8_t Pad10[0x30];float Scale;};
static_assert(offsetof(TextMetrics,Font)==8);
static_assert(offsetof(TextMetrics,Scale)==0x40);
struct ComponentSize {std::uint8_t Pad[0x14];float Width,Height;};
static_assert(offsetof(ComponentSize,Width)==0x14);
static_assert(offsetof(ComponentSize,Height)==0x18);
struct TextureSettings {std::uint8_t Storage[0xb0];};
static_assert(sizeof(TextureSettings)==0xb0);
struct SettingsVector {void* Vtable;TextureSettings* Entries;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(SettingsVector,Entries)==8);
static_assert(offsetof(SettingsVector,Count)==0x10);
static_assert(offsetof(SettingsVector,Capacity)==0x14);
struct ScriptName {std::uint8_t Pad[0x28];game_stl::String Name;};
static_assert(offsetof(ScriptName,Name)==0x28);
struct NamedType {std::uint8_t Pad[0x40];game_stl::String Name;};
static_assert(offsetof(NamedType,Name)==0x40);
struct NamedObject {std::uint8_t Pad[0x60];NamedType* Type;};
static_assert(offsetof(NamedObject,Type)==0x60);
struct SaveOwner {
    std::uint8_t Pad[0x28];std::uint64_t Identity;std::uint8_t Pad30[0x30];
    game_stl::Vector<void*> First,Second;game_stl::Vector<std::uint32_t> Integers;
    std::uint8_t Pada8[0x40];ScriptName* Script;NamedObject* Object;std::uint32_t State;
    std::uint8_t Padfc[4];std::uint64_t Value;game_stl::Vector<std::uint32_t> MoreIntegers;
};
static_assert(offsetof(SaveOwner,Identity)==0x28);
static_assert(offsetof(SaveOwner,First)==0x60);
static_assert(offsetof(SaveOwner,Second)==0x78);
static_assert(offsetof(SaveOwner,Integers)==0x90);
static_assert(offsetof(SaveOwner,Script)==0xe8);
static_assert(offsetof(SaveOwner,Object)==0xf0);
static_assert(offsetof(SaveOwner,State)==0xf8);
static_assert(offsetof(SaveOwner,Value)==0x100);
static_assert(offsetof(SaveOwner,MoreIntegers)==0x108);
// Original class names unknown. Fields follow the stores/loads in the named routines.
struct ParticleData {
    std::uint8_t Pad[0x4ac]; std::uint8_t Bounds[0x1c];
    std::uint8_t Pad4c8[0x860-0x4c8]; float Fraction;
    std::uint8_t Pad864[0x14]; float Extent; std::uint8_t Pad87c[3]; std::uint8_t Refresh;
};
static_assert(offsetof(ParticleData,Bounds)==0x4ac);
static_assert(offsetof(ParticleData,Fraction)==0x860);
static_assert(offsetof(ParticleData,Extent)==0x878);
static_assert(offsetof(ParticleData,Refresh)==0x87f);
struct ParticleOwner { std::uint8_t Pad[0x118]; ParticleData* Data; std::uint8_t Pad120[0x148]; std::uint8_t Refresh; };
static_assert(offsetof(ParticleOwner,Data)==0x118);
static_assert(offsetof(ParticleOwner,Refresh)==0x268);
struct WaterPatch { std::int32_t Left,Top,Right,Bottom; float Height; std::uint8_t Pad14[0x24]; };
static_assert(sizeof(WaterPatch)==0x38);
static_assert(offsetof(WaterPatch,Height)==0x10);
struct WaterOwner { void* Terrain; std::uint8_t Pad8[0x30]; std::int32_t X,Y; std::uint8_t Pad40[8]; WaterPatch* Water; std::uint8_t Pad50[0x60]; float CenterZ; std::uint8_t Padb4[8]; float ExtentZ; };
static_assert(offsetof(WaterOwner,X)==0x38);
static_assert(offsetof(WaterOwner,Y)==0x3c);
static_assert(offsetof(WaterOwner,Water)==0x48);
static_assert(offsetof(WaterOwner,CenterZ)==0xb0);
static_assert(offsetof(WaterOwner,ExtentZ)==0xbc);
struct ScriptOwner { std::uint8_t Pad[0x58]; void* State; };
static_assert(offsetof(ScriptOwner,State)==0x58);
struct TypeLink { void* Name; TypeLink* Next; };
static_assert(offsetof(TypeLink,Next)==8);
struct ModelOwner { std::uint8_t Pad[0x658]; float Scale; std::uint8_t Pad65c[0x162c-0x65c]; float Width; };
static_assert(offsetof(ModelOwner,Scale)==0x658);
static_assert(offsetof(ModelOwner,Width)==0x162c);
struct ModelBounds { float Data[4]; float WidthSquared; std::uint8_t Tail[0xc]; };
static_assert(sizeof(ModelBounds)==0x20);
static_assert(offsetof(ModelBounds,WidthSquared)==0x10);
// FormationBlockStatus and ProductionBlockStatus, save slot 14.
struct FormationStatus { std::uint8_t Pad[0x30]; std::uint64_t Identity; std::uint8_t Pad38[8]; game_stl::Vector<std::uint32_t> Entries; void* Value; };
static_assert(offsetof(FormationStatus,Identity)==0x30);
static_assert(offsetof(FormationStatus,Entries)==0x40);
static_assert(offsetof(FormationStatus,Value)==0x58);
struct ProductionStatus { std::uint8_t Pad[0x30]; std::uint64_t Identity; std::uint8_t Pad38[8]; void* Values[5]; std::uint8_t Flag68,Pad69,Flag6a,Pad6b; std::uint32_t Count; };
static_assert(offsetof(ProductionStatus,Identity)==0x30);
static_assert(offsetof(ProductionStatus,Values)==0x40);
static_assert(offsetof(ProductionStatus,Flag68)==0x68);
static_assert(offsetof(ProductionStatus,Flag6a)==0x6a);
static_assert(offsetof(ProductionStatus,Count)==0x6c);
struct ThreatRecords { std::uint32_t Frame; std::uint8_t Pad4[0x1c]; void** First; void** Last; std::uint8_t Pad30[8]; void** Second; };
static_assert(offsetof(ThreatRecords,Frame)==0);
static_assert(offsetof(ThreatRecords,First)==0x20);
static_assert(offsetof(ThreatRecords,Last)==0x28);
static_assert(offsetof(ThreatRecords,Second)==0x38);
struct ThreatNode { ThreatNode* Next; std::uint8_t Pad8[0x10]; ThreatRecords* Records; };
static_assert(offsetof(ThreatNode,Next)==0);
static_assert(offsetof(ThreatNode,Records)==0x18);
struct ThreatOwner { std::uint8_t Pad[0x18]; ThreatNode* Head; std::uint8_t Pad20[0x30]; void** First; void** Last; };
static_assert(offsetof(ThreatOwner,Head)==0x18);
static_assert(offsetof(ThreatOwner,First)==0x50);
static_assert(offsetof(ThreatOwner,Last)==0x58);
struct Point2 { float X,Y; };
static_assert(offsetof(Point2,X)==0);
static_assert(offsetof(Point2,Y)==4);
struct EllipseQuery { std::uint8_t Pad[0x10]; Point2 Start,End; float BeginTime,EndTime; };
static_assert(offsetof(EllipseQuery,Start)==0x10);
static_assert(offsetof(EllipseQuery,End)==0x18);
static_assert(offsetof(EllipseQuery,BeginTime)==0x20);
static_assert(offsetof(EllipseQuery,EndTime)==0x24);
struct SweptFrame { std::uint8_t Pad[0x28]; std::uint32_t Time; };
static_assert(offsetof(SweptFrame,Time)==0x28);
struct SweptOwner { SweptFrame** First; SweptFrame** Last; void* Capacity; std::uint32_t Start,BaseTime; std::uint8_t Pad20[4]; std::uint8_t Dirty; std::uint8_t Pad25[3]; std::int32_t Step; std::uint8_t Pad2c[4]; std::uint8_t Single,Disabled; };
static_assert(offsetof(SweptOwner,First)==0);
static_assert(offsetof(SweptOwner,Last)==8);
static_assert(offsetof(SweptOwner,Start)==0x18);
static_assert(offsetof(SweptOwner,BaseTime)==0x1c);
static_assert(offsetof(SweptOwner,Dirty)==0x24);
static_assert(offsetof(SweptOwner,Step)==0x28);
static_assert(offsetof(SweptOwner,Single)==0x30);
static_assert(offsetof(SweptOwner,Disabled)==0x31);
}

namespace leaf {
void Layout_Panel_Rows_YW(void* object,std::uint8_t alternate) {
 auto* s=static_cast<PanelRows*>(object);
 if(alternate){if(s->Alternate.ActiveCount==0)return;}else if(s->Primary.ActiveCount==0){s->Empty=0;return;}
 bool centered=false;std::int32_t templateId;
 if(alternate)templateId=9;
 else if(s->Mode!=1)templateId=0x26f;
 else if(s->Special)templateId=0x2c4;
 else if(s->Selection)templateId=0x340;
 else if(!s->Centered)templateId=0x26e;
 else {templateId=900;centered=true;}
 void* anchor=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(templateId));
 float anchorBuffer[4];
 // signature from call sites 140308903/aa8/ad1: rcx anchor, rdx 16-byte out local; r8 vtable scratch.
 const float* anchorPosition=Slot_YW<const float*(*)(void*,void*)>(anchor,10)(anchor,anchorBuffer);
 const float anchorX=anchorPosition[0],anchorY=anchorPosition[1];
 void* tall=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(alternate?0x1ed:0x1e6));
 void* base=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(alternate?0x1ec:0x1e5));
 void* back=Clone_Component_YP(base,0,nullptr,nullptr);
 if(alternate)s->AlternateBack=back;else s->PrimaryBack=back;
 void* frame=Clone_Component_YP(base,0,nullptr,nullptr);
 if(alternate)s->AlternateFrame=frame;else s->PrimaryFrame=frame;
 void* glow=Clone_Component_YP(base,0,nullptr,nullptr);
 if(alternate){s->AlternateGlow=glow;frame=s->AlternateFrame;back=s->AlternateBack;}else{s->PrimaryGlow=glow;frame=s->PrimaryFrame;back=s->PrimaryBack;}
 const float initialX=alternate?s->AlternateLeft:s->PrimaryLeft;
 auto* entries=alternate?&s->Alternate:&s->Primary;
 auto size=[](void* p){return static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(p));};
 auto padding=[](void* p){return static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(p));};
 auto position=[](void* p){return static_cast<const float*>(leaf::Select_Subfield_300_Or_308_Entry(p));};
 if(base){const float* width=size(base);const float* pad=padding(base);const float x=position(base)[0];const float* box=size(base);
  const float left=((x+box[0]/2.0f+anchorX)-width[0]/2.0f)+pad[0];
  const float right=(left+width[0])-pad[0]*2.0f;
  if(alternate){s->AlternateLeft=left;s->AlternateRight=right;s->AlternateWidth=right-left;}else{s->PrimaryLeft=left;s->PrimaryRight=right;s->PrimaryWidth=right-left;}
 }
 const float* tallSize=size(tall);const float* baseSize=size(base);const float* pad=padding(base);
 float offsetX=0.0f,offsetY=0.0f;
 // signature from call site 140308c90: rcx is the callback target, no defined argument registers.
 if(s->Offset){const float* offset=s->Offset();offsetX=offset[0];offsetY=offset[1];}
 const float rowX=initialX+offsetX;
 const float* basePosition=position(base);const float baseX=basePosition[0];float rowY=basePosition[1];
 const float* box=size(base);rowY+=anchorY;float centerX=baseX+box[0]/2.0f+anchorX;
 float* heights=nullptr;std::int32_t count=0,capacity=0;float total=0.0f,height=0.0f;
 auto append=[&](float value){
  // This local starts with an unset heap flag; all reachable allocations use operator new[].
  if(count>=capacity){std::int32_t grow=capacity/10;if(grow<10)grow=10;const auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(grow));
   if(next==0){if(heights){game_stl::Game_Delete(heights,0);heights=nullptr;capacity=0;count=0;}}
   else {auto* storage=static_cast<float*>(game_stl::Game_New(static_cast<std::uint64_t>(static_cast<std::int64_t>(next))*4));
    if(heights){const auto copy=next<capacity?next:capacity;for(std::int32_t j=0;j<copy;++j)std::memcpy(storage+j,heights+j,4);game_stl::Game_Delete(heights,0);if(count>next)count=next;}else count=0;
    heights=storage;capacity=next;}
  }
  heights[count++]=value;
 };
 auto pointerSlot=[](void* component,std::int32_t slot){return static_cast<std::int64_t>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(component),slot));};
 for(std::int32_t i=0;i<entries->ActiveCount;++i){auto* component=entries->Vector[i];
  if(pointerSlot(component,3)==0){
   if(component->Id==0x1ea){std::uint8_t bounds[184];float other[4];
    // signature from call sites 140308d45/d5b: rcx component, rdx out local, returns float pointer.
    const float a=Slot_YW<const float*(*)(void*,void*)>(component,85)(component,bounds)[1];
    const float b=Slot_YW<const float*(*)(void*,void*)>(component,87)(component,other)[1];
    const float largest=a>b?a:b;height=height>largest?height:largest;
   }else {const float value=(component->Id==0x1ed||component->Id==0x1e6)?tallSize[1]:baseSize[1];height=height>value?height:value;}
   if(pointerSlot(component,0)==1){total+=height;append(height);height=0.0f;}
  }
 }
 total+=height;const auto last=count;centerX+=offsetX;append(height);total+=pad[1];
 Point3 center{centerX,centered?(rowY-total/2.0f)-offsetY:(total/2.0f+rowY)+offsetY,0.0f};
 if(!centered)rowY+=total;
 Point3 point{offsetX+rowX,(rowY-heights[0]/2.0f)+offsetY,0.0f};
 float screen[2]={0.0f,0.0f};Project_World_Point_BW(s->Camera,&center,&screen[0],&screen[1],nullptr);screen[0]*=s->ScaleX;screen[1]*=s->ScaleY;
 Color4 color;engine::graphics::Color_Constructor<void*(*)(void*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(&color,255,255,255,255);
 // signature from call sites 14030927c/2ac/320: rcx component, rdx color, slot 2.
 Slot_YW<void(*)(void*,const Color4*)>(back,2)(back,&color);
 auto texture=[](void* component,std::int32_t n){return static_cast<void*>(const_cast<char*>(statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(component), static_cast<std::uint32_t>(n))));};
 // signature from call sites 14030929c/2db/2f7: rcx component, rdx texture, slots 22/26.
 void* tex=texture(base,0);Slot_YW<void(*)(void*,void*)>(frame,22)(frame,tex);
 Slot_YW<void(*)(void*,const Color4*)>(frame,2)(frame,&color);
 if(glow){Slot_YW<void(*)(void*,std::uint32_t)>(glow,22)(glow,0);tex=texture(base,1);Slot_YW<void(*)(void*,void*)>(glow,26)(glow,tex);
  engine::graphics::Set_Color_From_Bytes(&color,128,128,128,128);Slot_YW<void(*)(void*,const Color4*)>(glow,2)(glow,&color);}
 // signature from call sites 14030932b/34b/38b: rcx component only, pointer result; slots 77/81.
 auto* dimensions=Slot_YW<PanelDimensions*(*)(void*)>(back,77)(back);dimensions->Width=baseSize[0];dimensions->Height=total;
 dimensions=Slot_YW<PanelDimensions*(*)(void*)>(frame,77)(frame);dimensions->Width=s->BorderX*2.0f+baseSize[0];dimensions->Height=s->BorderY*2.0f+total;
 if(glow){dimensions=Slot_YW<PanelDimensions*(*)(void*)>(glow,81)(glow);dimensions->Width=s->BorderX*16.0f+baseSize[0];dimensions->Height=s->BorderY*16.0f+total;}
 Set_Component_Position_OQ(back,screen,nullptr,1);Set_Component_Position_OQ(frame,screen,nullptr,1);if(glow)Set_Component_Position_OQ(glow,screen,nullptr,1);
 float currentY=point.Y;std::int32_t row=0;
 for(std::int32_t i=0;i<entries->ActiveCount;++i){void* component=entries->Vector[i];point.X=static_cast<float>(pointerSlot(component,1))+rowX;point.Y=static_cast<float>(pointerSlot(component,2))+currentY;
  Project_World_Point_BW(s->Camera,&point,&screen[0],&screen[1],nullptr);screen[0]*=s->ScaleX;screen[1]*=s->ScaleY;Set_Component_Position_OQ(component,screen,nullptr,1);
  if(pointerSlot(component,0)==1){++row;if(row>=count)row=last;currentY-=(heights[row-1]+heights[row])/2.0f;}
 }
 if(!alternate&&!s->Special&&!s->Selection)s->Dirty=1;
 game_stl::Game_Delete(heights,0);
}
REIMPL_REPLACE(0x140308890,Layout_Panel_Rows_YW);

void Select_Preview_Scenario_YW(void* object,std::int32_t index) {
 auto* s=static_cast<PreviewOwner*>(object);s->Index=index;
 const auto key=Current_Pointer_Field_4C(::players::Primary_Field<void>());
 auto* global=*engine::modes::Manager_Field<PreviewMode*,0x38>();
 s->Scenario=static_cast<PreviewScenario*>(Resolve_Indexed_Object_Type_RG(global->Scenarios,index,static_cast<std::uint32_t>(key)));
 (*engine::modes::Manager_Field<PreviewMode*,0x38>())->Refresh=1;
 auto* mode=*engine::modes::Manager_Field<PreviewMode*,0x38>();
 // signature from call site 140033dbb/1400340d4: rcx mode, eax mode id.
 auto id=mode?Slot_YW<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
 mode=*engine::modes::Manager_Field<PreviewMode*,0x38>();
 auto append=[&](void* resource){
  // signature from call sites 140034042/62/8d and 14003431c/33c/367: rcx reference, slots 0/1.
  if(resource)Slot_YW<void(*)(void*)>(resource,0)(resource);
  if(s->Models.Last!=s->Models.End){*s->Models.Last=resource;if(resource)Slot_YW<void(*)(void*)>(resource,0)(resource);++s->Models.Last;}
  else Insert_Reference_SV(&s->Models,s->Models.Last,&resource);
  if(resource)Slot_YW<void(*)(void*)>(resource,1)(resource);
  // signature from call sites 140034097/371: rcx mode; 1400340a6/380: rcx scene, rdx resource.
  void* scene=Slot_YW<void*(*)(void*)>(mode,32)(mode);
  Slot_YW<void(*)(void*,void*)>(scene,5)(scene,resource);
 };
 struct ModelResult {void* Resource;bool Valid;};
 auto make=[&](PreviewType* type,std::int32_t kind)->ModelResult{
  auto* player=reimpl::original<PreviewPlayer*(*)(void*)>(0x140294a40)(::players::Primary_Field<void>());
  (void)player->Settings; // Get_Type_Model_YP ignores the original r9 settings argument.
  void* model=Get_Type_Model_YP(type,kind,nullptr);if(!model)return {nullptr,false};
  // signature from call site 140033f83/1400341ee: rcx model, edx=0; r8 vtable scratch.
  void* resource=Slot_YW<void*(*)(void*,std::uint32_t)>(model,4)(model,0);
  if(Pointer_Range_Count_Of_Field_B0(resource,0)){
   const float time=static_cast<float>(static_cast<std::uint64_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()))/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
   Set_Model_Animation_State_RO(resource,0,0,type->Animation,0.0f,type->Time,time,0);
   const auto count=Model_Get_Animation_Frame_Count_LX(resource);
   const auto frame=foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(count-1));
   Set_Animation_Frame_Integer_ML(resource,frame,time);Update_Model_Animations_RS(resource,time,0);
  }
  Set_Renderable_Scale_PB(resource,type->Scale);return {resource,true};
 };
 if(id==1){
  if(!mode)return;
  if(mode->Scene){void* scene=mode->Scene;
   void* memory=game_stl::Game_New(0x148);void* shadow=memory?Construct_Shadow_Blob_TY(memory):nullptr;
   // signature from call sites 140033e52/67: rcx smart pointer, slots 1 release / 0 retain.
   if(s->Shadow!=shadow){if(s->Shadow)Slot_YW<void(*)(void*)>(s->Shadow,1)(s->Shadow);s->Shadow=shadow;if(shadow)Slot_YW<void(*)(void*)>(shadow,0)(shadow);}
   auto* player=reimpl::original<PreviewPlayer*(*)(void*)>(0x140294a40)(::players::Primary_Field<void>());
   auto* settings=static_cast<PreviewSettings*>(player->Settings);
   auto value=Lookup_Name_Index_KL(engine::graphics::Shadow_Materials(),&settings->Name);
   auto* blob=static_cast<PreviewShadow*>(s->Shadow);blob->Index=value;
   Color4 color;auto* result=engine::graphics::Color_Set<Color4*(*)(void*,float,float,float,float)>(&color,0.5f,1.0f,0.5f,0.0f);
   std::memcpy(blob->Color,result,16);
   static_cast<PreviewShadow*>(s->Shadow)->Scale=1.0f;static_cast<PreviewShadow*>(s->Shadow)->Enabled=1;
   Set_Byte_2c_Unless_Owner_Thread(s->Shadow,0);Append_Child_And_Set_Owner_BS(scene,s->Shadow);
  }
  for(std::int32_t i=0;i<s->Scenario->SpaceCount;++i){auto* type=s->Scenario->Space[i].Type;if(type){if(type->Space)type=type->Space;if(auto result=make(type,1);result.Valid)append(result.Resource);}}
  return;
 }
 if(mode){id=Slot_YW<std::int32_t(*)(void*)>(mode,28)(mode);mode=*engine::modes::Manager_Field<PreviewMode*,0x38>();}else id=*engine::modes::Manager_Field<std::int32_t,0x1c>();
 if(id!=2||!mode)return;
 std::int32_t i=-1;std::int64_t record=-1;auto* scenario=s->Scenario;
 if(scenario->GroundCount<=i)return;
 do {
  PreviewType* type;
  if(scenario->GroundCount>0){if(record==-1){record=0;i=0;}type=scenario->Ground[record].Type;if(!type)goto next;}
  else {
   // When SpaceCount is zero the original preserves the scenario pointer as the type.
   type=reinterpret_cast<PreviewType*>(scenario);
   if(scenario->SpaceCount>0){type=nullptr;for(std::int32_t j=0;j<scenario->SpaceCount;++j){auto* candidate=scenario->Space[j].Type;if(candidate&&candidate->Ground){type=candidate->Ground;break;}}
    if(!type){auto* current=s->Scenario;if(current->FallbackCount>0)type=current->Fallback[0].Type;}}
  }
  if(auto result=make(type,2);result.Valid){void* resource=result.Resource;
   if(void* hierarchy=game::Get_Hierarchy_Model(resource)){
    for(std::int32_t j=0;j<engine::graphics::Hierarchy_Count_As<std::int32_t>(hierarchy);++j){
     void* child=Pair16_Value_At(hierarchy,j);if(!child)continue;
     // signature from call site 1400342d8: rcx child; rdx is vtable scratch, pointer return.
     auto* descriptor=Slot_YW<game::RenderTypeDescriptor*(*)(void*)>(child,4)(child);
     while(descriptor){if(descriptor==engine::graphics::Emitter_Type<game::RenderTypeDescriptor>()){static_cast<PreviewChild*>(child)->Flags|=1;break;}descriptor=descriptor->Parent;}
    }
   }
   append(resource);
  }
 next:scenario=s->Scenario;++i;++record;
 }while(i<scenario->GroundCount);
}
REIMPL_REPLACE(0x140033d50,Select_Preview_Scenario_YW);

void Spawn_Panel_Model_YW(void* object,std::uint32_t id,const float* position,void* tracked) {
 auto* s=static_cast<EffectOwner*>(object);if(*engine::modes::Manager_Field<std::uint8_t,0x1e4>()||!s->Enabled)return;
 const float x=position[0],y=position[1];auto* head=s->Head;auto* node=head->Parent;auto* found=head;
 while(!node->Nil){if(node->Key<id)node=node->Right;else{found=node;node=node->Left;}}
 if(found->Nil||id<found->Key||found==head||!s->Scene||!found->Value)return;
 auto* definition=found->Value;
 if(!definition->Model){char path[0x150];std::strcpy(path,".\\Data\\Art\\Models\\");std::strcat(path,definition->Name.c_str());
  void* model=Load_Model_Animations_YP(path,nullptr);if(model!=definition->Model){
   // Signature from 140355f32/f47: rcx only (rdx vtable scratch for release).
   if(definition->Model)Slot_YW<void(*)(void*)>(definition->Model,1)(definition->Model);definition->Model=model;if(model)Slot_YW<void(*)(void*)>(model,0)(model);
  }
  if(!definition->Model)return;
 }
 Matrix34 transform;transform.M[0][0]=1;transform.M[0][1]=0;transform.M[0][2]=0;transform.M[1][0]=0;transform.M[1][1]=1;transform.M[1][2]=0;transform.M[2][0]=0;transform.M[2][1]=0;transform.M[2][2]=1;
 float converted[4]; // Frame local spans 16 bytes; helper writes x and y.
 leaf::Normalize_Viewport_Point_YW(s->Coordinates,converted,x,y);
 const float* bounds=s->Mode==1?s->AlternateBounds:s->Bounds;
 const float width=std::fabs(bounds[2]-bounds[0]),height=std::fabs(bounds[3]-bounds[1]);
 converted[0]=(converted[0]*width)*0.5f+(bounds[0]+bounds[2])*0.5f;
 converted[1]=(converted[1]*height)*0.5f+(bounds[1]+bounds[3])*0.5f;
 transform.M[0][3]=converted[0];transform.M[1][3]=converted[1];transform.M[2][3]=(-10.0f);
 const float sx=definition->Scale*width,sy=definition->Scale*height,sz=((height+width)*definition->Scale)*0.5f;
 for(unsigned row=0;row<3;++row){transform.M[row][0]*=sx;transform.M[row][1]*=sy;transform.M[row][2]*=sz;}
 void* model;
 if(definition->Reuse){
  if(s->Instances.First!=s->Instances.Last){auto* instance=*s->Instances.First;
   // Signature from 140356168: rcx model, rdx=&matrix.
   Slot_YW<void(*)(void*,const Matrix34*)>(instance->Model,5)(instance->Model,&transform);(*s->Instances.First)->Duration=definition->Duration;(*s->Instances.First)->Follow=definition->Follow;return;
  }
  model=definition->Model;
 }else{
  // Signature from 140356192: rcx resource, edx=0, rax model.
  model=Slot_YW<void*(*)(void*,std::uint32_t)>(definition->Model,4)(definition->Model,0);
 }
 void* hierarchy=game::Get_Hierarchy_Model(model);
 const float time=static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
 Set_Model_Animation_State_RO(model,0,0,1,0,1,time,0);
 // Signatures from 14035620f/21f/247: rcx hierarchy/scene, rdx matrix/hierarchy.
 Slot_YW<void(*)(void*,const Matrix34*)>(hierarchy,11)(hierarchy,&transform);
 Slot_YW<void(*)(void*,void*)>(s->Scene,21)(s->Scene,hierarchy);
 if(s->Instances.First!=s->Instances.Last)Slot_YW<void(*)(void*,const Matrix34*)>(hierarchy,11)(hierarchy,&transform);
 auto* instance=static_cast<EffectInstance*>(game_stl::Game_New(0x20));
 if(instance){instance->Model=model;
  // Signature from 14035626a: rcx resource only.
  if(model)Slot_YW<void(*)(void*)>(model,0)(model);instance->Duration=definition->Duration;instance->Follow=definition->Follow;instance->Object=nullptr;instance->Id=definition->Id;instance->Frame=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
 }
 if(s->Instances.Last==s->Instances.End)Insert_Qword_SV(&s->Instances,s->Instances.Last,&instance);else{*s->Instances.Last=instance;++s->Instances.Last;}
 if(instance->Follow&&tracked){instance->Object=tracked;auto* obj=static_cast<TrackedObject*>(tracked);auto* tracker=obj->Tracker;
  if(!tracker)tracker=reimpl::original<EffectTracker*(*)(void*)>(0x140390d90)(tracked);
  if(tracker){
   // A second completion at this planet replaces its previous radar ping.
   // The scene removal releases the model. The owning list also owns the
   // instance allocation, as in Clear_Radar_Entries_PA.
   if(auto* old=tracker->Instance){
    tracker->Instance=nullptr;tracker->Id=0;
    auto* end=s->Instances.Last;
    Remove_Radar_Entry_OE(s,old);
    if(s->Instances.Last!=end){
     old->Object=nullptr;
     game_stl::Game_Delete(old,sizeof(EffectInstance));
    }
   }
   tracker->Instance=instance;tracker->Id=instance->Id;
  }
 }
}
REIMPL_REPLACE(0x140355e00,Spawn_Panel_Model_YW);
void GameObjectClass_Refresh_Model_YW(void* object) {
 auto* s=static_cast<RenderObject*>(object);if(!s->Type)return;
 if(s->Type->Cull){auto* mode=s->Manager->Mode;
  if(Classify_Point_Six_Planes_CK(mode->Scene->Frustum->Planes,s->Position)==1)return;
  if(engine::visibility::Fog_Of_War_Enabled()&&!*events::Scheduled_Field<std::uint8_t,0xbe>()){
   auto id=leaf_c::Current_Pointer_Field_4C(::players::Primary_Field<leaf_c::PointerList>());if(Check_Mode_Grid_Points_PC(mode,id,object,0))return;
  }
  if(s->Slot!=-1&&!reimpl::original<bool(*)(void*)>(0x1403751f0)(s->Type))return;
 }
 auto* mode=s->Manager->Mode;auto* player=static_cast<PlayerColor*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),s->Player));
 // Signature from 1403a491d: rcx mode only; eax is the mode id.
 auto id=Slot_YW<std::int32_t(*)(void*)>(mode,28)(mode);
 void* model=Get_Type_Model_YP(s->Type,id,object);
 void* global=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from 1403a4949: rcx global only, al tested against 1.
 if(global&&Slot_YW<std::uint8_t(*)(void*)>(global,31)(global)==1&&s->Team&&reinterpret_cast<std::uintptr_t>(s->Team)!=UINTPTR_MAX-7&&s->Team->Count>0){
  for(std::int32_t i=0;i<s->Team->Count;++i){auto* member=s->Team->Entries[i];if(member&&member->Type&&member->Type->TeamModel){model=member->Type->TeamModel;break;}}
 }
 (void)player; // The original loads the player's ColorSource into r9; Get_Type_Model ignores r9.
 if(!model||model==s->Model)return;
 if(s->Model){void* old=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(s->Model));if(old){
  // Signature from 1403a49d5: rcx old model only; rdx is vtable scratch.
  for(auto* type=Slot_YW<TypeLink*(*)(void*)>(old,4)(old);type;type=type->Next)if(type==engine::graphics::Emitter_Type<TypeLink>())return;
 }}
 if(!GameObjectClass_Get_Render_Scene_OZ(object))return;
 if(s->Model){auto* parent=s->Parent;auto index=s->AttachIndex;Remove_Attached_Model_PT(object);s->Parent=parent;s->AttachIndex=index;}
 if(s->Model){
  // Signature from 1403a4a41: rcx model only.
  Slot_YW<void(*)(void*)>(s->Model,1)(s->Model);s->Model=nullptr;
 }
 mode=s->Manager->Mode;id=Slot_YW<std::int32_t(*)(void*)>(mode,28)(mode); // 1403a4a59, rcx only.
 bool suppressed=leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(s->Type),17,id);
 if(!suppressed)suppressed=leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(s->Type),17,-1);
 if(suppressed&&!engine::graphics::Allow_Suppressed_Model_Refresh())return;
 // Signature from 1403a4aab: rcx model prototype, rdx game object, rax new model.
 void* fresh=Slot_YW<void*(*)(void*,void*)>(model,4)(model,object);
 if(s->Model!=fresh){if(s->Model)Slot_YW<void(*)(void*)>(s->Model,1)(s->Model);s->Model=fresh;if(fresh)Slot_YW<void(*)(void*)>(fresh,0)(fresh);} // 1403a4ac5/ada, rcx only.
 auto* hierarchy=static_cast<HierarchyLayout*>(game::Get_Hierarchy_Model(s->Model));
 if(hierarchy){hierarchy->Value=s->Type->ModelValue;hierarchy->Callback=&leaf::Update_Render_Color_Callback_VV;
  auto* minimum=reinterpret_cast<const float*>(s->Type->Minimum);if(minimum[0]!=0||minimum[1]!=0||minimum[2]!=0)Set_Model_Bounds_QD(hierarchy,s->Type->Minimum,s->Type->Maximum);
 }
 if(s->Visible==1){auto scene=GameObjectClass_Get_Render_Scene_OZ(object);if(scene&&s->Model){
  auto* flags=reinterpret_cast<ModelFlags*>(tiny::Get_Qword_Field<0x48>(s->Model));if(flags)flags->Flags^=(s->Type->ModelFlag^flags->Flags)&1;
  bool attached=false;
  if(s->Parent){auto parentScene=GameObjectClass_Get_Render_Scene_OZ(s->Parent);auto ownScene=GameObjectClass_Get_Render_Scene_OZ(object);
   if(parentScene==ownScene){attached=true;if(s->Parent->Model){s->ParentModel=game::Get_Hierarchy_Model(s->Parent->Model);if(s->ParentModel){void* child=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(s->Model));Attach_Indexed_Object_UA(s->ParentModel,child,s->AttachIndex);}}}
  }
  if(!attached){void* receiver=reinterpret_cast<void*>(scene);
   // Signature from 1403a4c20: rcx scene, rdx model.
   Slot_YW<void(*)(void*,void*)>(receiver,5)(receiver,s->Model);
   if(s->Parent&&!s->Registered){Add_Item_To_Set_E8(s->Manager,object);s->Registered=1;}
  }
 }}
 global=*engine::modes::Manager_Field<void*,0x38>();id=global?Slot_YW<std::int32_t(*)(void*)>(global,28)(global):*engine::modes::Manager_Field<std::int32_t,0x1c>(); // 1403a4c62, rcx only.
 if(id!=2||!leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(s->Type),97,-1)){
  auto relation=Get_Dominant_Relation_WC(object);
  if(Pointer_Range_Count_Of_Field_B0(s->Model,relation)){
   float time=static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
   Set_Model_Animation_State_RO(s->Model,relation,0,s->Type->AnimationMode,0,s->Type->AnimationTime,time,0);
   auto frames=Model_Get_Animation_Frame_Count_LX(s->Model);auto* random=(s->Manager&&s->Manager->Replay==1 ? engine::simulation::Random_State_Field<std::uint32_t>() : foundation::Free_Random_State_Field<std::uint32_t>());
   auto frame=foundation::random_integer(random,0,static_cast<std::int32_t>(frames-1));Set_Animation_Frame_Integer_ML(s->Model,frame,time);
  }
 }
 if(s->Model){
  bool occlude=s->Type->Occlude&&*engine::config::Game_Constants_Field<std::uint8_t,0x11e0>()&&!(s->Flags&0xc0);Color4 color;void* modelHierarchy=nullptr;
  if(occlude){player=static_cast<PlayerColor*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),s->Player));Float4_Set_One(&color.R);
   const auto* source=leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())?static_cast<const Color4*>(Lookup_Owner_Table_Element_SE(player)):static_cast<const Color4*>(Select_Field_By_Current(player->ColorSource,0));
   color=*source;engine::graphics::Set_Color_Alpha(&color,128);Set_Hierarchy_Model_Flag_OS(s->Model,1);
  }else{Set_Hierarchy_Model_Flag_OS(s->Model,0);engine::graphics::Color_Constructor<void*(*)(void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(&color,255,255,255,255);}
  if(s->Model)modelHierarchy=game::Get_Hierarchy_Model(s->Model);
  if(modelHierarchy){AttachmentIterator iterator;Get_Attachment_List_Iterator(modelHierarchy,&iterator);
   while(iterator.Current!=&iterator.Owner->Sentinel){auto* link=iterator.Current;auto* pass=link->Member?reinterpret_cast<OcclusionPass*>(static_cast<std::uint8_t*>(link->Member)-0x10):nullptr;
    if(!::tiny::Dword_Field_Equals<0x30, 1>(pass))iterator.Current=iterator.Current->Next;
    else{link=iterator.Current;pass=link->Member?reinterpret_cast<OcclusionPass*>(static_cast<std::uint8_t*>(link->Member)-0x10):nullptr;
     if(pass){iterator.Current=iterator.Current->Next;if(Detach_Intrusive_Membership_BP(iterator.Owner,&pass->Membership))Slot_YW<void(*)(void*)>(pass,1)(pass);} // 1403a4ea0/4fb0, rcx pass only.
    }
   }
   if(occlude){void* pass=Get_Occlusion_Render_Pass_PW(&color.R,1);Attach_Occlusion_Pass_MM(modelHierarchy,pass);pass=Get_Occlusion_Render_Pass_PW(&color.R,2);Attach_Occlusion_Pass_MM(modelHierarchy,pass);}
  }

 }
 if(!s->Model)return;
 auto shadow=leaf::Classify_Model_Shadow_AC(s->Type);if(!s->Visible)shadow=0;
 if((s->Flags2&8)||!shadow){leaf::Set_Bits_0x31_In_Sub48(s->Model,0);Detach_Animated_Resource_NY(s->Model);}
 else if(shadow==2){leaf::Set_Bits_0x31_In_Sub48(s->Model,1);Detach_Animated_Resource_NY(s->Model);}
 else if(shadow==1){leaf::Set_Bits_0x31_In_Sub48(s->Model,0);mode=s->Manager->Mode;
  id=Slot_YW<std::int32_t(*)(void*)>(mode,28)(mode); // Signature from 1403a5046: rcx mode only.
  if(id==1&&s->Manager->Mode&&s->Manager->Mode->ShadowScene){
   std::uint32_t position[2]={s->Type->ShadowPosition[0],s->Type->ShadowPosition[1]};Attach_Shadow_UT(s->Model,s->Manager->Mode->ShadowScene,position,s->Type->ShadowRadius,s->Type->ShadowMode);
   Set_Typed_Name_Index_SW(s->Model,s->Type->ShadowName.c_str());
   const float angle=((3.1415927410125732f*2.0f)/360.0f)*s->Angle; // RIP constants 1408007dc/7d4/7f4.
   Update_Projected_Position_BZ(s->Model,s->Position,angle,static_cast<std::int32_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()),0);
   if(!*events::Scheduled_Field<std::uint8_t,0xbe>()&&s->OtherSlot!=-1){
    // Signature from 1403a5139: rcx game object, edx=25; result pointer.
    auto* behavior=Slot_YW<BehaviorFlag*(*)(void*,std::int32_t)>(object,2)(object,25);if(behavior&&!behavior->Flag)Set_Flag_Pair(s->Model,1);
   }
  }
 }
 auto first=Is_Global_At_Least_Limit_SB(s->Type);leaf::Set_Flag_0x2_In_Sub48(s->Model,static_cast<std::uint8_t>(first));
 auto second=Compare_Global_Threshold_SC(s->Type);leaf::Set_Flag_0x4_In_Sub48(s->Model,static_cast<std::uint8_t>(second));
}
REIMPL_REPLACE(0x1403a4820,GameObjectClass_Refresh_Model_YW);
void* Create_Selection_Controls_YW(void* object,void* target) {
    auto* s=static_cast<ControlPanel*>(object);auto* obj=static_cast<ControlObject*>(target);
    auto* set=static_cast<ControlSet*>(game_stl::Game_New(0x58));auto kind=obj->Type->ControlsKind;
    if(kind==-1){
        if(s->Mode==2){auto type=obj->Type->Kind;kind=type<=1?0:((type-5<=1||type==4)?2:1);if(type>1)leaf_c::Global_Table72_Value(kind==2?0xf7:0xf6);}
        else {
            auto* table=foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category);
            auto category=[&](const char* name){
                game_stl::String key;
                game_stl::Construct_Empty(&key);
                Assign_String_TA(&key,name,std::strlen(name));
                std::uint64_t mask=0;
                foundation::Parse_UInt64_Mask(table,&key,&mask);
                game_stl::Tidy(&key);
                return mask;
            };
            const auto infantry=category("Infantry"),vehicle=category("Vehicle");
            const auto categories=obj->Type->Categories;
            if(infantry&categories)kind=0;
            else if(vehicle&categories)kind=1;
            else kind=::gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(target))?0:2;
        }
    }
    if(kind>=0&&kind<=2)leaf_c::Global_Table72_Value(0xf5+kind);
    set->Flag=obj->Type->Flag;
    if(!set->Flag&&obj->Parent)set->Flag=obj->Parent->Slot!=-1;
    if(obj->Slot!=-1)set->Flag=0;
    auto copy=[&](std::int32_t id,ComponentLayout*& destination){
        auto* base=reinterpret_cast<ComponentLayout*>(leaf_c::Global_Table72_Value(id));destination=static_cast<ComponentLayout*>(Create_Component_YP(base->Resource));
        // Signatures from 1402ddd29/35 and 1402ddd96/da3: rcx component, edx=0 / dl=1, r8 scratch.
        Slot_YW<void(*)(void*,std::uint32_t)>(destination,1)(destination,0);
        Slot_YW<void(*)(void*,std::uint8_t)>(destination,15)(destination,1);
        destination->Position=base->Position;destination->Id=base->Id;
    };
    copy(kind==1?0xfb:kind==2?0xfc:0xfa,set->First);copy(kind==1?0xfe:kind==2?0xff:0xfd,set->Second);
    void* base=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x101));set->Color=Clone_Component_YP(base,1,nullptr,nullptr);
    const auto* color=reimpl::original<const Color4*(*)(void*)>(0x14034c9e0)(base);
    // Signature from 1402dde44: rcx component, edx/r8d/r9d RGB, stack alpha byte and flag byte.
    Slot_YW<void(*)(void*,std::int32_t,std::int32_t,std::int32_t,std::uint8_t,std::uint8_t)>(set->Color,37)(set->Color,static_cast<std::int32_t>(color->R*255.0f),static_cast<std::int32_t>(color->G*255.0f),static_cast<std::int32_t>(color->B*255.0f),static_cast<std::uint8_t>(static_cast<std::int32_t>(color->A*255.0f)),1);
    for(std::int32_t i=0;i<3;++i)set->Other[i]=Clone_Component_YP(reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x102+i)),1,nullptr,nullptr);
    // EaW supplies the common selection bars and icons but can omit
    // the three FoC overlays. Keep those slots empty for the record lifetime.
    auto overlay=[](int id)->void* {
        auto* prototype=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
        if(!prototype&&engine::application::Base_Title())return nullptr;
        return Clone_Component_YP(prototype,1,nullptr,nullptr);
    };
    set->Special[0]=overlay(0x37e);
    set->Special[2]=overlay(0x37f);
    set->Special[1]=overlay(0x380);
    set->Extra=nullptr;
    if(obj->Type){set->Count=obj->Type->Count;if(set->Count){
        void* prototype=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x105));
        auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(set->Count));auto bytes=count>UINT64_MAX/8?UINT64_MAX:count*8;
        set->Extra=static_cast<void**>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(bytes));
        for(std::int32_t i=0;i<set->Count;++i){set->Extra[i]=Clone_Component_YP(prototype,1,nullptr,nullptr);
            // Signature from 1402ddf95: rcx component, dl=1.
            Slot_YW<void(*)(void*,std::uint8_t)>(set->Extra[i],15)(set->Extra[i],1);
        }
    }}
    auto* head=s->Tree.Head;auto* node=head->Parent;auto* candidate=head;TreeLocation location{node,0,0};auto key=reinterpret_cast<std::uintptr_t>(target);
    while(!node->Nil){location.Parent=node;if(node->Key<key){location.Left=0;node=node->Right;}else{candidate=node;location.Left=1;node=node->Left;}}
    if(candidate->Nil||key<candidate->Key){
        if(s->Tree.Size==0x555555555555555)Throw_Vector_Too_Long_RZ();
        auto* fresh=static_cast<ControlNode*>(game_stl::Game_New(0x30));fresh->Key=key;fresh->Value=nullptr;fresh->Left=head;fresh->Parent=head;fresh->Right=head;fresh->Color=0;fresh->Nil=0;
        candidate=static_cast<ControlNode*>(Insert_Tree_Node_QI(&s->Tree,&location,fresh));
    }
    candidate->Value=set;return set;
}
REIMPL_REPLACE(0x1402ddac0,Create_Selection_Controls_YW);

void Invalidate_Script_Files_YW(void* paths) {
    auto* input=static_cast<game_stl::Vector<game_stl::String>*>(paths);game_stl::Vector<game_stl::String> changed{};
    auto tidy=+[](void* p) noexcept{Tidy_Strings_YW(*static_cast<game_stl::Vector<game_stl::String>*>(p));};
    engine::lua::With_Cleanup(&changed,tidy,[&]{
    for(std::int32_t i=0;i<static_cast<std::int32_t>(input->Last-input->First);++i){
        engine::lua::Path_Text stem;auto& temp=stem.Value;engine::lua::Assign_Module_Stem(&temp,&input->First[i]);
        const void* upper=Uppercase_Thread_String_UB(&temp);
        if(changed.Last==changed.End)Insert_String_Copy_Reallocate_TD(&changed,changed.Last,upper);
        else{leaf::Copy_String_Construct(changed.Last,upper);++changed.Last;}

    }
    auto* head=*engine::lua::Instance_Registry_Field<ReloadNode*,0x8>();
    for(auto* node=head->Next;node!=*engine::lua::Instance_Registry_Field<ReloadNode*,0x8>();node=node->Next){
        auto* script=node->Script;game_stl::Vector<game_stl::String> files{},original{};
        engine::lua::With_Cleanup(&files,tidy,[&]{engine::lua::With_Cleanup(&original,tidy,[&]{
        Collect_Loaded_Script_Filenames_UN(script,&files);
        if(files.First!=files.Last){auto count=static_cast<std::uint64_t>(files.Last-files.First);if(count>0x7ffffffffffffff)throw std::length_error("String vector size exceeded");
            original.First=static_cast<game_stl::String*>(game_stl::Allocate_Bytes(count*0x20));original.Last=original.First;original.End=original.First+count;
            for(auto* p=files.First;p!=files.Last;++p){leaf::Copy_String_Construct(original.Last,p);++original.Last;}
        }
        for(std::int32_t i=0;i<static_cast<std::int32_t>(files.Last-files.First);++i){
            engine::lua::Path_Text stem;auto& temp=stem.Value;engine::lua::Assign_Module_Stem(&temp,&files.First[i]);
            auto* upper=static_cast<game_stl::String*>(Uppercase_Thread_String_UB(&temp));auto* destination=files.First+i;
            if(destination!=upper)Assign_String_TA(destination,upper->c_str(),upper->Size);
        }
        const auto count=static_cast<std::int32_t>(changed.Last-changed.First);std::int32_t missing=0;
        for(std::int32_t i=0;i<count;++i){
            auto* change=changed.First+i;const auto n=static_cast<std::int32_t>(files.Last-files.First);std::int32_t j=0;
            for(;j<n;++j)if(files.First[j].Size==change->Size&&std::memcmp(files.First[j].c_str(),change->c_str(),change->Size)==0)break;
            if(j==n)++missing; // All changed paths are examined, including those after a match.
        }
        if(missing!=count){script->Invalid=1;auto callback=engine::lua::Callbacks().Files;
            if(callback){
                // Signature from call sites 140243c9e/140243cc3: rcx=text only, target loaded from global.
                callback(script->Name.c_str());
                for(std::int32_t i=0;i<static_cast<std::int32_t>(original.Last-original.First);++i)(engine::lua::Callbacks().Files)(original.First[i].c_str());
            }
        }
        });});
    }
    if(engine::lua::Peek_Named_Script_Pool()){
    auto* map=engine::lua::Named_Script_Pool_Field<GroupMap>();auto* group=map->Head->Next;
    while(group!=map->Head){
        auto* member=group->Head->Next;
        // The disassembly tests each entry's invalid flag before updating it.
        for(;member!=group->Head;member=member->Next){auto* script=member->Script;if(script->Invalid){script->Active=0;script->Invalid=1;if(!script->Keep)Shutdown_Script_YQ(script);}}
        auto* old=group;group=group->Next;
        engine::lua::Erase_Script_Pool_Group(engine::lua::Named_Script_Pool(),reinterpret_cast<engine::lua::Script_Pool_Group*>(old));
    }
    }
    });
}
REIMPL_REPLACE(0x140243880,Invalidate_Script_Files_YW);
void Stop_Scripted_Production_YW(void* object) {
    auto* s=static_cast<ProductionScript*>(object);if(s->Stopped)return;
    auto* result=static_cast<TaskResult*>(Get_Target_Child_Value_UB(object));auto* owner=result->Root->Owner;
    auto* members=owner->Members;auto* end=&members->Sentinel;auto* node=end->Next;
    while(node!=end){
        auto task=node->Member?reinterpret_cast<BuildTask*>(static_cast<std::uint8_t*>(node->Member)-0x40):nullptr;
        if(task->Target->Script==object){
            Cancel_Build_Task_UQ(task);
            task=node->Member?reinterpret_cast<BuildTask*>(static_cast<std::uint8_t*>(node->Member)-0x40):nullptr;
            if(task){node=node->Next;if(Detach_Intrusive_Membership_BP(members,&task->Identity40)){
                // Signature from call site 1405f6b05: rcx=subobject +30 only.
                Slot_YW<void(*)(void*)>(&task->Identity30,1)(&task->Identity30);
            }}
        }else node=node->Next;
    }
    Remove_Tasks_For_Key_WE(owner->Tasks,object);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Callbacks.Last-s->Callbacks.First);++i){
        void* callback=s->Callbacks.First[i];
        // Signature from call site 1405f6b5f: rcx callback, xmm1=1.0f.
        Slot_YW<void(*)(void*,float)>(callback,22)(callback,1.0f);
    }
    s->Stopped=1;
    if(s->Plan){
        auto* plan=s->Plan;Add_Production_Statistics_TO(plan->Statistics->Value->Value->Value->Value,plan,s->Selected);
        plan=s->Plan;
        if(auto* behavior=plan->Behavior){
            void* player=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(s->Player));Player_Add_Credits_NF(player,behavior->Refund,1);
            plan=s->Plan;
        }
        Remove_GUI_Registrations_US(plan);Set_Plan_Behavior_OP(s->Plan,nullptr);plan=s->Plan;
        if(auto* behavior=plan->Behavior){
            // Signature from call site 1405f6c1e: rcx=behavior +10 only.
            Slot_YW<void(*)(void*)>(&behavior->Vtable,1)(&behavior->Vtable);plan->Behavior=nullptr;
        }
        s->Plan=nullptr;
    }
    if(static_cast<ScriptOwner*>(s->Script)->State)Shutdown_Script_YQ(s->Script);
    if(s->Script){
        // Signature from call site 1405f6c4c: rcx=script only.
        Slot_YW<void(*)(void*)>(s->Script,1)(s->Script);s->Script=nullptr;
    }
}
REIMPL_REPLACE(0x1405f6a50,Stop_Scripted_Production_YW);

std::uint8_t Save_Build_Task_YW(void* object,void* output) {
    auto* s=static_cast<BuildTask*>(object);auto* w=static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok=static_cast<std::uint8_t>(w->Begin_Chunk(18))&1;
    ok&=reimpl::original<std::uint8_t(*)(void*,void*)>(0x14064a2a0)(object,w);ok&=static_cast<std::uint8_t>(w->End_Chunk());ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0));
    auto micro=[&](std::uint8_t id,const void* p,std::int32_t bytes){ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(id));ok&=static_cast<std::uint8_t>(w->Write(p,bytes,nullptr));ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());};
    auto identity=[&](std::uint8_t id,void* p){auto value=reinterpret_cast<std::uint64_t>(p);micro(id,&value,8);foundation::note_saved_identity(value);};
    identity(17,object);identity(13,object?&s->Identity40:nullptr);identity(14,object?&s->Identity50:nullptr);identity(15,object);identity(16,object?&s->Identity30:nullptr);
    micro(1,&s->Value68,8);micro(2,&s->Value70,8);micro(7,&s->Value98,8);micro(8,&s->Target,8);micro(5,&s->Value80,8);micro(3,&s->Value78,4);micro(4,&s->Flag7c,1);
    auto id=s->Object?static_cast<ObjectIdentifier*>(s->Object)->Id:0;micro(6,&id,4);
    micro(9,&s->FlagA8,1);micro(22,&s->FlagD0,1);micro(24,&s->ValueD4,4);micro(25,&s->FlagD8,1);micro(26,&s->FlagD9,1);micro(27,&s->FlagDA,1);micro(28,&s->ValueDC,4);micro(29,&s->ValueE0,4);micro(30,&engine::ai::Build_Task_Production_Id(),4);ok&=static_cast<std::uint8_t>(w->End_Chunk());
    if(s->Target){
        ok&=static_cast<std::uint8_t>(w->Begin_Chunk(10));void* script=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(s->Target->Script));ok&=static_cast<std::uint8_t>(Save_Script_Value_YQ(w,s->ValueB0,script));ok&=static_cast<std::uint8_t>(w->End_Chunk());
        ok&=static_cast<std::uint8_t>(w->Begin_Chunk(11));script=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(s->Target->Script));ok&=static_cast<std::uint8_t>(Save_Script_Value_YQ(w,s->ValueB8,script));ok&=static_cast<std::uint8_t>(w->End_Chunk());
    }
    ok&=static_cast<std::uint8_t>(w->Begin_Chunk(12));std::uint8_t list=1;
    if(auto* members=s->Members){
        auto* node=members->Sentinel.Next;auto count=members->Count;
        list=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(6))&1;list&=static_cast<std::uint8_t>(w->Write(&count,4,nullptr));list&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
        for(;node!=&members->Sentinel;node=node->Next){
            auto value=node->Member?reinterpret_cast<std::uint64_t>(node->Member)-0x40:0;
            reimpl::original<void(*)(std::uint32_t,std::uint32_t,std::uint64_t)>(0x1401fed10)(0,0,value);
            list&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(5));list&=static_cast<std::uint8_t>(w->Write(&value,8,nullptr));list&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
        }
    }
    ok&=static_cast<std::uint8_t>(w->End_Chunk());ok&=list;
    if(s->Child){ok&=static_cast<std::uint8_t>(w->Begin_Chunk(23));ok&=reimpl::original<std::uint8_t(*)(void*,void*)>(0x140695a40)(s->Child,w);ok&=static_cast<std::uint8_t>(w->End_Chunk());}
    return ok;
}
REIMPL_REPLACE(0x14064a470,Save_Build_Task_YW);
void Resize_Texture_Settings_YW(void* object,std::int32_t capacity,std::uint8_t activate,std::uint8_t preserve) {
 engine::graphics::Resize_Terrain_Materials(object,capacity,activate!=0,preserve!=0,engine::graphics::Terrain_Material_Textures());
}
REIMPL_REPLACE(0x140139d10,Resize_Texture_Settings_YW);

void Show_Sell_Component_YW(void* object,void* target) {
    if(engine::graphics::Reduced_Graphics())return;
    auto* s=static_cast<PanelLayout*>(object);s->SellState=0;s->SellObject=0;
    void* base=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x210));
    // Signature from call site 1402dd2bb: rcx=component, dl=1; r8 is vtable scratch.
    if(base)Slot_YW<void(*)(void*,std::uint8_t)>(base,15)(base,1);
    game_stl::WString formatted,name,label;
    formatted.Pointer=nullptr;formatted.Size=0;formatted.Capacity=7;
    name.Pointer=nullptr;name.Size=0;name.Capacity=7;
    label.Pointer=nullptr;label.Size=0;label.Capacity=7;
    Color4 color;Float4_Set_One(&color.R);
    auto* type=static_cast<DisplayType*>(GameObject_Get_Effective_Type_OV(target));
    auto cost=Related_Owner_Cost_NG(type,target);
    if(!s->SellComponent)s->SellComponent=Clone_Component_YP(reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x217)),0,target,nullptr);
    // Signature from call site 1402dd346: rcx=component, edx=0.
    Slot_YW<void(*)(void*,std::uint32_t)>(s->SellComponent,15)(s->SellComponent,0);
    Set_Pointer_Slot_RX(s->SellComponent,target,0);
    auto* localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_BUTTON_SELL"));
    if(&label!=localized)Assign_Wide_Text_TC(&label,localized->c_str(),localized->Size);
    if(&name!=&type->DisplayName)Assign_Wide_Text_TC(&name,type->DisplayName.c_str(),type->DisplayName.Size);
    Format_Wide_String_TZ(&formatted,reimpl::at<const wchar_t>(0x14085ce58),label.c_str(),name.c_str(),cost);
    // Signature from 1402dd408: rcx, rdx=wstring, r8b=1, r9d=0.
    Slot_YW<void(*)(void*,void*,std::uint8_t,std::uint32_t)>(s->SellComponent,41)(s->SellComponent,&formatted,1,0);
    // Signatures from 1402dd41a/438: rcx=component, dl=1; full rax result.
    auto* metrics=Slot_YW<TextMetrics*(*)(void*,std::uint8_t)>(s->SellComponent,78)(s->SellComponent,1);
    const float fontHeight=static_cast<float>(metrics->Font->Height);
    metrics=Slot_YW<TextMetrics*(*)(void*,std::uint8_t)>(s->SellComponent,78)(s->SellComponent,1);
    const float height=fontHeight*(metrics->Scale*s->ScaleX);
    // Signature from 1402dd459/46e: rcx only; result pointer receives width at +14.
    Slot_YW<ComponentSize*(*)(void*)>(s->SellComponent,76)(s->SellComponent)->Width=height;
    Slot_YW<ComponentSize*(*)(void*)>(s->SellComponent,79)(s->SellComponent)->Width=height;
    Update_Selection_Component_Position_SS(object,&s->SellPosition.X);

    game_stl::Tidy(&name);game_stl::Tidy(&label);game_stl::Tidy(&formatted);
}
REIMPL_REPLACE(0x1402dd250,Show_Sell_Component_YW);

void* Create_Object_Icon_YW(void*,void* target,void* foreground,void* background,std::uint8_t inherit) {
    auto* obj=static_cast<IconObject*>(target);auto* fg=static_cast<ComponentLayout*>(foreground);auto* bg=static_cast<ComponentLayout*>(background);
    Color4 black;engine::graphics::Color_Constructor<Color4*(*)(Color4*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(&black,0,0,0,255);
    IconPair* pair=nullptr;
    if(!(obj->Flags&2)) {
        auto* id=static_cast<OwnerId*>(Get_Cached_Owner_Value_KR(target));
        if(id->Id!=-1){
            auto* player=::players::Native_Index_Lookup<PlayerColor*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id->Id);
            if(player){
                Color4 color;Copy_Float4(&color.R,static_cast<const float*>(Select_Field_By_Current(player->ColorSource,0)));
                if(static_cast<std::uint8_t>(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()))==1)color=*static_cast<Color4*>(players::Lookup_Color(player->Index));
                pair=static_cast<IconPair*>(game_stl::Game_New(0x18));pair->Main=static_cast<ComponentLayout*>(Create_Component_YP(fg->Resource));
                // Signatures from 1402e98d6/e2: rcx component, edx=0; r8 is vtable scratch in first call.
                Slot_YW<void(*)(void*,std::uint32_t)>(pair->Main,1)(pair->Main,0);
                Slot_YW<void(*)(void*,std::uint32_t)>(pair->Main,15)(pair->Main,0);
                Set_Pointer_Slot_RX(pair->Main,target,0);Set_Pointer_Slot_RX(pair->Main,nullptr,1);
                pair->Main->Position=fg->Position;pair->Main->Id=fg->Id;
                game_stl::String name;leaf::Copy_String_Construct(&name,&obj->Type->Icon);
                if(auto* effective=static_cast<DisplayType*>(GameObject_Get_Effective_Type_OV(target))){
                    game_stl::String other;leaf::Copy_String_Construct(&other,&effective->Icon);
                    Assign_String_TA(&name,other.c_str(),other.Size);game_stl::Tidy(&other);
                }
                // Signature from 1402e99c9: rcx component, rdx=text, r8d=0.
                if(name.Size)Slot_YW<void(*)(void*,const char*,std::uint32_t)>(pair->Main,20)(pair->Main,name.c_str(),0);
                const auto* inherited=static_cast<const Color4*>(statics::Field_Subobject_Or_Null<0x80,0x358>(foreground));
                if(inherit)color=*inherited;else engine::graphics::Set_Color_Alpha(&color,static_cast<std::uint8_t>(static_cast<std::int32_t>(inherited->A*255.0f)));
                // Signatures from 1402e9a0a/17: rcx component, rdx=&color.
                Slot_YW<void(*)(void*,const Color4*)>(pair->Main,2)(pair->Main,&color);
                Slot_YW<void(*)(void*,const Color4*)>(pair->Main,3)(pair->Main,&color);
                pair->Background=static_cast<ComponentLayout*>(Create_Component_YP(bg->Resource));
                // Signatures from 1402e9a32/3f/4d: rcx component; edx=0 or rdx=&black.
                Slot_YW<void(*)(void*,std::uint32_t)>(pair->Background,1)(pair->Background,0);
                Slot_YW<void(*)(void*,std::uint32_t)>(pair->Background,15)(pair->Background,0);
                Slot_YW<void(*)(void*,const Color4*)>(pair->Background,2)(pair->Background,&black);
                game_stl::Tidy(&name);
            }
        }
    }
    return pair;
}
REIMPL_REPLACE(0x1402e9800,Create_Object_Icon_YW);

void* Create_Panel_Component_YW(void* object,std::int32_t id,const char* text,std::int32_t position,std::uint8_t context,float scale,std::uint8_t alternate,std::uint8_t absolute) {
    auto* s=static_cast<PanelLayout*>(object);void* component=Clone_Component_YP(reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id)),0,reinterpret_cast<void*>(static_cast<std::uintptr_t>(context)),nullptr);
    // Signatures from 1402ebf96/fa9: rcx component, rdx=text,r8d=0; xmm1=scale (rdx vtable scratch).
    Slot_YW<void(*)(void*,const char*,std::uint32_t)>(component,20)(component,text,0);
    Slot_YW<void(*)(void*,float)>(component,8)(component,scale);
    if(absolute){auto* padding=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x1e5))));position-=static_cast<std::int32_t>(*padding);}
    else{
        float size[4];
        // Signature from 1402ebfdd: rcx component, rdx=16-byte local (12 data + padding).
        const auto* dimensions=Slot_YW<const float*(*)(void*,void*)>(component,85)(component,&size);
        const auto half=static_cast<std::int32_t>(*dimensions/2.0f);
        auto width=static_cast<std::int32_t>(alternate?s->AlternateWidth:s->Width);
        if(static_cast<std::int32_t>(static_cast<std::uint32_t>(half)+static_cast<std::uint32_t>(position))>width)position=width-half;
        else if(static_cast<std::int32_t>(static_cast<std::uint32_t>(position)-static_cast<std::uint32_t>(half))<0)position=half;
    }
    Set_Pointer_Slot_RX(component,reinterpret_cast<void*>(static_cast<std::intptr_t>(position)),1);Set_Pointer_Slot_RX(component,nullptr,3);
    auto* vector=alternate?&s->Alternate:&s->Primary;
    if(vector->ActiveCount>=vector->VectorMax){auto grow=vector->VectorMax/10;if(grow<10)grow=10;Resize_Pointer_Vector_BV(vector,vector->VectorMax+grow,0,1);}
    vector->Vector[vector->ActiveCount]=component;++vector->ActiveCount;return component;
}
REIMPL_REPLACE(0x1402ebf50,Create_Panel_Component_YW);

std::uint32_t Save_Script_Owner_YW(void* object,void* script,void* output) {
    auto* s=static_cast<SaveOwner*>(object);auto* w=static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok=static_cast<std::uint8_t>(w->Begin_Chunk(0))&1;
    auto micro=[&](std::uint8_t id,const void* p,std::int32_t bytes){ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(id));ok&=static_cast<std::uint8_t>(w->Write(p,bytes,nullptr));ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());};
    auto count=static_cast<std::int32_t>(s->First.Last-s->First.First);micro(1,&count,4);
    auto second=static_cast<std::int32_t>(s->Second.Last-s->Second.First);micro(3,&second,4);micro(7,&s->State,4);
    ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(5));ok&=static_cast<std::uint8_t>(w->Write_String(s->Script->Name.c_str(),nullptr));ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
    micro(6,&s->Object,8);micro(12,&s->Value,8);
    auto identity=reinterpret_cast<std::uint64_t>(&s->Identity);micro(9,&identity,8);foundation::note_saved_identity(identity);
    ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(11));ok&=static_cast<std::uint8_t>(w->Write_String(s->Object->Type->Name.c_str(),nullptr));ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());ok&=static_cast<std::uint8_t>(w->End_Chunk());
    auto integers=[&](game_stl::Vector<std::uint32_t>& values,std::uint32_t id){
        const auto n=static_cast<std::uint32_t>(values.Last-values.First);std::uint8_t result=static_cast<std::uint8_t>(w->Begin_Chunk(id))&1;
        for(std::uint64_t i=0;i<n;++i){result&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(3));result&=static_cast<std::uint8_t>(w->Write(values.First+i,4,nullptr));result&=static_cast<std::uint8_t>(w->End_Micro_Chunk());}
        result&=static_cast<std::uint8_t>(w->End_Chunk());ok&=result;
    };
    integers(s->Integers,10);integers(s->MoreIntegers,13);
    for(std::int32_t i=0;i<count;++i){ok&=static_cast<std::uint8_t>(w->Begin_Chunk(2));ok&=static_cast<std::uint8_t>(Save_Script_Value_YQ(w,s->First.First[i],script));ok&=static_cast<std::uint8_t>(w->End_Chunk());}
    for(std::int32_t i=0;i<second;++i){ok&=static_cast<std::uint8_t>(w->Begin_Chunk(4));ok&=static_cast<std::uint8_t>(Save_Script_Value_YQ(w,s->Second.First[i],script));ok&=static_cast<std::uint8_t>(w->End_Chunk());}
    return ok;
}
REIMPL_REPLACE(0x1405ffb70,Save_Script_Owner_YW);

std::uintptr_t Set_Particle_Fraction_YW(void* object,float fraction) {
    auto* s=static_cast<ParticleOwner*>(object); s->Data->Fraction=fraction;
    auto* data=s->Data; Point3 high{data->Extent,0,0}; float x=high.X-high.X*data->Fraction;
    Point3 low{x>0.0f?x:0.0f,0,0};
    engine::render::Min_Max_Of_Two_Points(&data->Bounds,&low,&high);
    if(s->Refresh) return Refresh_Particles_YI(object,1);
    data=s->Data;
    if(data->Refresh) return Refresh_Particles_YI(object,1);
    // The early return retains the data pointer loaded by 140161e2c.
    return reinterpret_cast<std::uintptr_t>(data);
}
REIMPL_REPLACE(0x140161db0,Set_Particle_Fraction_YW);

void Configure_Global_Wipe_YW(const char* texture,const float* direction,float amount) {
    if(*engine::graphics::Postprocess_Field<void*,engine::graphics::Postprocess_Slot::Wipe>()) {
        void* image=Find_Load_Texture_YI(*engine::graphics::Asset_Manager_Field<void*>(),texture,1,1,0);
        alD3dTransitionEffectLinearWipe_Set_Gradient_PE(*engine::graphics::Postprocess_Field<void*,engine::graphics::Postprocess_Slot::Wipe>(),image);
        Set_Wipe_Direction_OS(*engine::graphics::Postprocess_Field<void*,engine::graphics::Postprocess_Slot::Wipe>(),direction);
        static_cast<alD3dTransitionEffectLinearWipe*>(*engine::graphics::Postprocess_Field<void*,engine::graphics::Postprocess_Slot::Wipe>())->Set_Duration(amount);
    }
}
REIMPL_REPLACE(0x140181b30,Configure_Global_Wipe_YW);

void Refresh_Water_Patch_YW(void* object) {
    engine::graphics::Refresh_Terrain_Patch_Water(object);
}

void** Invoke_Named_Callback_YW(void* object,void** result,const char* name,void* arguments,std::uint8_t map) {
 auto* state=static_cast<lua50::lua_State*>(static_cast<ScriptOwner*>(object)->State);
 lua_pushstring(state,name);lua_gettable(state,-10001);
 void* callback=Read_Lua_Value_YJ(state,0,1,0);
 if(callback)(*static_cast<void(***)(void*)>(callback))[0](callback);
 return engine::lua::With_Reference(callback,[&]{
  if(callback){auto* link=(*static_cast<TypeLink*(***)(void*)>(callback))[4](callback);
   for(;link;link=link->Next)if(engine::lua::Type_Matches(link,0x140a15820)){Invoke_Script_Callback_YQ(object,result,callback,arguments,map);return result;}
  }
  *result=nullptr;return result;
 });
}
REIMPL_REPLACE(0x1402437c0,Invoke_Named_Callback_YW);

float Get_Model_Width_YW(void* object) {
    auto* s=static_cast<ModelOwner*>(object); if(s->Width!=0.0f) return s->Width;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 140372db7: rcx only; result read as eax.
    std::int32_t id=mode?(*static_cast<std::int32_t(***)(void*)>(mode))[28](mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    void* model=Get_Type_Model_YP(object,id,nullptr);if(!model)return 0.0f;
    ModelBounds bounds;
    // Signature from call site 140372deb: rcx=model, rdx=32-byte frame local.
    (*static_cast<void(***)(void*,ModelBounds*)>(model))[11](model,&bounds);
    const float root=static_cast<float>(foundation::Absolute(static_cast<double>(bounds.WidthSquared)));
    return (root*2.0f)*s->Scale; // .rdata 1408007d4 = 2.0f.
}
REIMPL_REPLACE(0x140372d80,Get_Model_Width_YW);

std::uint8_t FormationBlockStatus_Save_YW(void* object,void* script,void* output) {
    auto* s=static_cast<FormationStatus*>(object);auto* w=static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok=static_cast<std::uint8_t>(w->Begin_Chunk(0))&1;
    ok&=Write_Chunk_With_Callback(object,script,w);ok&=static_cast<std::uint8_t>(w->End_Chunk());
    const auto count=static_cast<std::uint32_t>(s->Entries.Last-s->Entries.First);
    std::uint8_t entries=static_cast<std::uint8_t>(w->Begin_Chunk(2))&1;
    for(std::uint64_t i=0;i<count;++i){entries&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(3));entries&=static_cast<std::uint8_t>(w->Write(s->Entries.First+i,4,nullptr));entries&=static_cast<std::uint8_t>(w->End_Micro_Chunk());}
    entries&=static_cast<std::uint8_t>(w->End_Chunk());ok&=entries;ok&=static_cast<std::uint8_t>(w->Begin_Chunk(1));
    auto identity=object?reinterpret_cast<std::uint64_t>(&s->Identity):0;
    ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(4));ok&=static_cast<std::uint8_t>(w->Write(&identity,8,nullptr));ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
    foundation::note_saved_identity(identity);ok&=static_cast<std::uint8_t>(w->End_Chunk());ok&=static_cast<std::uint8_t>(w->Begin_Chunk(3));
    ok&=static_cast<std::uint8_t>(Save_Script_Value_YQ(w,s->Value,script));ok&=static_cast<std::uint8_t>(w->End_Chunk());return ok;
}
REIMPL_REPLACE(0x140512540,FormationBlockStatus_Save_YW);

void Clear_Expired_Threat_Records_YW(void* object) {
    if(*engine::simulation::Synchronizer_Field<std::uint8_t,0x35>())return;
    auto* s=static_cast<ThreatOwner*>(object);Refresh_Ground_Threat_Map_WU(object);
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(s->Last-s->First);++i) if(s->First[i])Update_Swept_Bounds_YU(s->First[i]);
    for(auto* node=s->Head->Next;node!=s->Head;node=node->Next) {
        auto* records=node->Records;auto count=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()-records->Frame;
        auto available=static_cast<std::uint32_t>(records->Last-records->First);if(count>=available)count=available;
        for(std::uint32_t i=0;i<count;++i){
            if(void* p=records->First[i]){Destroy_Waypoint_Holder_PE(p);game_stl::Game_Delete(p,0x18);records->First[i]=nullptr;}
            if(void* p=records->Second[i]){Destroy_Waypoint_Holder_PE(p);game_stl::Game_Delete(p,0x18);records->Second[i]=nullptr;}
        }
    }
}
REIMPL_REPLACE(0x140539b20,Clear_Expired_Threat_Records_YW);

std::uint32_t Query_Swept_Ellipse_YW(void* object,void* query) {
    auto* s=static_cast<SweptOwner*>(object);auto* q=static_cast<EllipseQuery*>(query);
    if(s->Dirty)Reset_Swept_Bounds_YN(object);
    if(s->Disabled||s->Single)return Query_Moving_Ellipse_Collisions_UN(*s->First,query,&q->Start.X,&q->End.X);
    float time=q->BeginTime;if(time>q->EndTime)return 0;
    const float delta=time-static_cast<float>(s->BaseTime);if(delta<0.0f)return 0;
    const auto count=static_cast<std::uint32_t>(s->Last-s->First);
    const auto raw=static_cast<std::uint32_t>(static_cast<std::int64_t>(delta/static_cast<float>(s->Step)));
    std::uint32_t index=((raw<count?raw:count-1)+s->Start)%count;
    const auto stop=s->Start?s->Start-1:count-1;
    float duration=q->EndTime-time;if(duration==0.0f)duration=1.0f;const float reciprocal=1.0f/duration;
    if(!(q->EndTime>=time))return 0;
    do{
        auto* frame=s->First[index];const float start=(time-q->BeginTime)*reciprocal;
        const float frameTime=static_cast<float>(frame->Time);
        const float endTime=q->EndTime<frameTime?q->EndTime:frameTime; // MINSS uses second operand for unordered/equal.
        float end=(endTime-q->BeginTime)*reciprocal;if(q->EndTime==q->BeginTime)end=1.0f;
        Point2 a,b;
        if(q->Start.X==q->End.X&&q->Start.Y==q->End.Y){a=q->Start;b=q->End;}
        else{
            const float invStart=static_cast<float>(1.0-static_cast<double>(start));
            const float invEnd=static_cast<float>(1.0-static_cast<double>(end));
            a.X=invStart*q->Start.X+start*q->End.X;a.Y=start*q->End.Y+invStart*q->Start.Y;
            b.X=invEnd*q->Start.X+end*q->End.X;b.Y=end*q->End.Y+invEnd*q->Start.Y;
        }
        const auto hit=Query_Moving_Ellipse_Collisions_UN(frame,query,&a.X,&b.X);if(hit)return hit;
        time=endTime+1.0f;if(index==stop)return 0;
        const auto next=index+1;index=next<count?next:0;
    }while(q->EndTime>=time);
    return 0;
}
REIMPL_REPLACE(0x1405d7c00,Query_Swept_Ellipse_YW);

std::uintptr_t TheEvaluatorScriptManagerClass_Remove_YW(void*,void* script) {
    Shutdown_Script_YQ(script);
    // Signature from call site 1405e79cc: tail slot 1, rcx=script;
    // rdx/r8/r9 are volatile after Shutdown, so rule 9 forwards don't-care zeroes.
    return (*static_cast<std::uintptr_t(***)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(script))[1](script,0,0,0);
}
REIMPL_REPLACE(0x1405e79b0,TheEvaluatorScriptManagerClass_Remove_YW);

std::uint8_t ProductionBlockStatus_Save_YW(void* object,void* script,void* output) {
    auto* s=static_cast<ProductionStatus*>(object);auto* w=static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok=static_cast<std::uint8_t>(w->Begin_Chunk(0))&1;
    ok&=Write_Chunk_With_Callback(object,script,w);ok&=static_cast<std::uint8_t>(w->End_Chunk());ok&=static_cast<std::uint8_t>(w->Begin_Chunk(8));
    ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(4));ok&=static_cast<std::uint8_t>(w->Write(&s->Flag68,1,nullptr));ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(5));ok&=static_cast<std::uint8_t>(w->Write(&s->Flag6a,1,nullptr));ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(6));ok&=static_cast<std::uint8_t>(w->Write(&s->Count,4,nullptr));ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
    auto identity=object?reinterpret_cast<std::uint64_t>(&s->Identity):0;
    ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(11));ok&=static_cast<std::uint8_t>(w->Write(&identity,8,nullptr));ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());foundation::note_saved_identity(identity);ok&=static_cast<std::uint8_t>(w->End_Chunk());
    const std::uint32_t ids[]={1,2,3,9,10};
    for(unsigned i=0;i<5;++i){ok&=static_cast<std::uint8_t>(w->Begin_Chunk(ids[i]));ok&=static_cast<std::uint8_t>(Save_Script_Value_YQ(w,s->Values[i],script));ok&=static_cast<std::uint8_t>(w->End_Chunk());}
    return ok;
}
REIMPL_REPLACE(0x140696dd0,ProductionBlockStatus_Save_YW);
}

namespace leaf {
float* Normalize_Viewport_Point_YW(const void* viewport,float* output,float x,float y) {
 using Normalize=float*(*)(const void*,float*,float,float);
 static const Normalize native=[] {
  void* target=nullptr;
  for(auto* entry=reimpl::replacements();entry;entry=entry->next)if(entry->va==0x14026af80) {
   if(target&&target!=entry->target)throw std::logic_error("Conflicting native viewport normalization binding");
   target=entry->target;
  }
  if(!target)throw std::logic_error("Missing native viewport normalization binding");
  return reinterpret_cast<Normalize>(target);
 }();
 return native(viewport,output,x,y);
}
}
