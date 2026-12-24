#include "game/modes/land_search.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/production/request_identity.hpp"
#include "game/ui/video_options_text.hpp"
#include "game/ui/advanced_video_options.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/ai/category_scratch.hpp"
#include "game/foundation/byte_compare.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/ai/property_lists.hpp"
#include "game/collision/object_extents.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/render/radar_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/color_conversion.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/terrain_track.hpp"
#include "game/render/terrain_material.hpp"
#include "game/render/render_features.hpp"
#include "game/render/terrain_ribbon.hpp"
#include "game/render/texture_policy.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/localization/database.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/xml/document.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/tiny_templates.hpp"
// Original names unknown unless noted. Layouts are established by the assigned disassembly.
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_yu/leaf_api_yu.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_iu/leaf_api_iu.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_rr/leaf_api_rr.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_kb/leaf_api_kb.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_px/leaf_api_px.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_ui/leaf_api_ui.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/leaf/leaf_jh/leaf_api_jh.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/statics/static_templates.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>
namespace {
using U8=std::uint8_t;
using U32=std::uint32_t;
using I32=std::int32_t;
using U64=std::uint64_t;
using UP=std::uintptr_t;
struct Curve {
    U64 First;
    U64 Last;
    U8 Pad_10[0x10];
    U8 Value;
    U8 Pad_21[0xb];
    U8 Samples[0x20];
    U8 Pad_4c[0x4];
};
static_assert(offsetof(Curve,First)==0x0);
static_assert(offsetof(Curve,Last)==0x8);
static_assert(offsetof(Curve,Value)==0x20);
static_assert(offsetof(Curve,Samples)==0x2c);
static_assert(sizeof(Curve)==0x50);
struct ParticleDefinition {
    U8 Pad_0[0x464];
    U8 RenderState[0x45];
    U8 Pad_4a9[0x4f];
    Curve Red;
    Curve Green;
    Curve Blue;
    U8 Pad_5e8[0x27c];
    float Opacity;
    U8 Flag868;
    U8 Flag869;
    U8 Pad_86a[0x14];
    U8 Flag87e;
    U8 Refresh;
    U32 Value880;
    U32 Value884;
    U32 Value888;
    U32 Value88c;
    U8 Flag890;
    U8 Pad_891[0x3];
    U32 Value894;
    U8 Pad_898[0x18];
    U32 Mode;
    U8 Pad_8b4[0x864];
    U8 RenderHandle;
};
static_assert(offsetof(ParticleDefinition,RenderState)==0x464);
static_assert(offsetof(ParticleDefinition,Red)==0x4f8);
static_assert(offsetof(ParticleDefinition,Green)==0x548);
static_assert(offsetof(ParticleDefinition,Blue)==0x598);
static_assert(offsetof(ParticleDefinition,Opacity)==0x864);
static_assert(offsetof(ParticleDefinition,Flag868)==0x868);
static_assert(offsetof(ParticleDefinition,Flag869)==0x869);
static_assert(offsetof(ParticleDefinition,Flag87e)==0x87e);
static_assert(offsetof(ParticleDefinition,Refresh)==0x87f);
static_assert(offsetof(ParticleDefinition,Value880)==0x880);
static_assert(offsetof(ParticleDefinition,Value884)==0x884);
static_assert(offsetof(ParticleDefinition,Value888)==0x888);
static_assert(offsetof(ParticleDefinition,Value88c)==0x88c);
static_assert(offsetof(ParticleDefinition,Flag890)==0x890);
static_assert(offsetof(ParticleDefinition,Value894)==0x894);
static_assert(offsetof(ParticleDefinition,Mode)==0x8b0);
static_assert(offsetof(ParticleDefinition,RenderHandle)==0x1118);
struct ParticleGroup {
    U8 Pad_0[0x1f0];
    void* Transform;
};
static_assert(offsetof(ParticleGroup,Transform)==0x1f0);
struct Particles {
    U8 Pad_0[0x100];
    ParticleGroup* Group;
    U8 Pad_108[0x10];
    ParticleDefinition* Definition;
    U8 Pad_120[0x148];
    U8 Active;
};
static_assert(offsetof(Particles,Group)==0x100);
static_assert(offsetof(Particles,Definition)==0x118);
static_assert(offsetof(Particles,Active)==0x268);
struct Emitter {
    U8 Pad_0[0xd8];
    char Name[0x220];
};
static_assert(offsetof(Emitter,Name)==0xd8);
static_assert(sizeof(Emitter)==0x2f8);
struct GameMode {
    void** Vtable;
    U8 Pad_8[0x10];
    void* Objects;
};
static_assert(offsetof(GameMode,Vtable)==0x0);
static_assert(offsetof(GameMode,Objects)==0x18);
struct AbilityObject {
    void** Vtable;
    U8 Pad_8[0x50];
    I32 Owner;
};
static_assert(offsetof(AbilityObject,Vtable)==0x0);
static_assert(offsetof(AbilityObject,Owner)==0x58);
struct AbilityEvent {
    U8 Pad_0[0x24];
    I32 Owner;
    U8 Pad_28[0x20];
    U32 Id;
    I32 Action;
};
static_assert(offsetof(AbilityEvent,Owner)==0x24);
static_assert(offsetof(AbilityEvent,Id)==0x48);
static_assert(offsetof(AbilityEvent,Action)==0x4c);
struct TextureSettings {
    U64 Value0;
    game_stl::String Name;
    float Color[6];
    float Size;
    float Scale;
    U32 Value48;
    U32 Value4c;
    float TransformA[12];
    std::uint16_t Flags;
    U8 Enabled;
    U8 Pad_83[0x1];
    U32 Value84;
    void* Texture;
    game_stl::String OtherName;
};
static_assert(offsetof(TextureSettings,Value0)==0x0);
static_assert(offsetof(TextureSettings,Name)==0x8);
static_assert(offsetof(TextureSettings,Color)==0x28);
static_assert(offsetof(TextureSettings,Size)==0x40);
static_assert(offsetof(TextureSettings,Scale)==0x44);
static_assert(offsetof(TextureSettings,Value48)==0x48);
static_assert(offsetof(TextureSettings,Value4c)==0x4c);
static_assert(offsetof(TextureSettings,TransformA)==0x50);
static_assert(offsetof(TextureSettings,Flags)==0x80);
static_assert(offsetof(TextureSettings,Enabled)==0x82);
static_assert(offsetof(TextureSettings,Value84)==0x84);
static_assert(offsetof(TextureSettings,Texture)==0x88);
static_assert(offsetof(TextureSettings,OtherName)==0x90);
struct ParticleDefaults {
    U8 Pad_0[0xe8];
    float Life;
    I32 Index;
    U8 Pad_f0[0xc];
    I32 Mode;
    U32 Flags;
    U8 Pad_104[0xa0];
    U32 Count;
    U32 Enabled;
    U8 Pad_1ac[0x34];
    float Size;
    U32 Value1e4;
    U8 Pad_1e8[0x38];
    void* Texture;
    game_stl::String TextureName;
    float Scale;
    U8 Pad_24c[0x4];
    game_stl::Vector<U32> Values;
    U64 Value268;
    std::uint16_t Value270;
};
static_assert(offsetof(ParticleDefaults,Life)==0xe8);
static_assert(offsetof(ParticleDefaults,Index)==0xec);
static_assert(offsetof(ParticleDefaults,Mode)==0xfc);
static_assert(offsetof(ParticleDefaults,Flags)==0x100);
static_assert(offsetof(ParticleDefaults,Count)==0x1a4);
static_assert(offsetof(ParticleDefaults,Enabled)==0x1a8);
static_assert(offsetof(ParticleDefaults,Size)==0x1e0);
static_assert(offsetof(ParticleDefaults,Value1e4)==0x1e4);
static_assert(offsetof(ParticleDefaults,Texture)==0x220);
static_assert(offsetof(ParticleDefaults,TextureName)==0x228);
static_assert(offsetof(ParticleDefaults,Scale)==0x248);
static_assert(offsetof(ParticleDefaults,Values)==0x250);
static_assert(offsetof(ParticleDefaults,Value268)==0x268);
static_assert(offsetof(ParticleDefaults,Value270)==0x270);
struct Ribbon {
    U8 Pad_0[0x20];
    void* Texture;
    game_stl::String TextureName;
    U8 Pad_48[0x1c];
    U32 Effect;
    U8 Pad_68[0x18];
    U32 First;
    U32 OtherFirst;
    I32 OtherBuffer;
    I32 Buffer;
    U8 Pad_90[0x8];
    U8* Vertices;
    U8* VerticesEnd;
    U8 Pad_a8[0x50];
    U8* Indices;
    U8* IndicesEnd;
};
static_assert(offsetof(Ribbon,Texture)==0x20);
static_assert(offsetof(Ribbon,TextureName)==0x28);
static_assert(offsetof(Ribbon,Effect)==0x64);
static_assert(offsetof(Ribbon,First)==0x80);
static_assert(offsetof(Ribbon,OtherFirst)==0x84);
static_assert(offsetof(Ribbon,OtherBuffer)==0x88);
static_assert(offsetof(Ribbon,Buffer)==0x8c);
static_assert(offsetof(Ribbon,Vertices)==0x98);
static_assert(offsetof(Ribbon,VerticesEnd)==0xa0);
static_assert(offsetof(Ribbon,Indices)==0xf8);
static_assert(offsetof(Ribbon,IndicesEnd)==0x100);
bool Needs_Refresh_YU(Particles* p) { return p->Active || p->Definition->Refresh; }
bool Is_Render_Thread_YU() {
    // IAT 0x1407fd358 is GetCurrentThreadId (RIP operand at 0x140161710).
    return (*reimpl::at<U32(*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<U32>() && *engine::graphics::Render_Pass_Active_Field<U8>();
}
// Texture smart-pointer calls: signature from call sites 0x1401346dc/6f1,
// 0x140157798/7ad and 0x140158e94/ea9: only rcx is an argument.
void Set_Texture_YU(void*& slot,void* value) {
    if(slot!=value) {
        if(slot) (*static_cast<void(***)(void*)>(slot))[1](slot);
        slot=value;
        if(value) (*static_cast<void(***)(void*)>(value))[0](value);
    }
}
struct SweptBounds {
 game_stl::Vector<void*> Bounds;
 U32 Current;
 U32 Frame;
 U32 Mask;
 U8 Reset;
 U8 Pad_25[0x3];
 U32 Step;
 U8 Pad_2c[0x4];
 U8 Initialize;
 U8 Paused;
};
static_assert(offsetof(SweptBounds,Bounds)==0x0);
static_assert(offsetof(SweptBounds,Current)==0x18);
static_assert(offsetof(SweptBounds,Frame)==0x1c);
static_assert(offsetof(SweptBounds,Mask)==0x20);
static_assert(offsetof(SweptBounds,Reset)==0x24);
static_assert(offsetof(SweptBounds,Step)==0x28);
static_assert(offsetof(SweptBounds,Initialize)==0x30);
static_assert(offsetof(SweptBounds,Paused)==0x31);
struct Category {
 U8 Pad_0[0x2c];
 U32 Kind;
};
static_assert(offsetof(Category,Kind)==0x2c);
struct ContextInner {
 U8 Pad_0[0x38];
 void* Provider;
};
static_assert(offsetof(ContextInner,Provider)==0x38);
struct ContextOuter {
 U8 Pad_0[0x28];
 ContextInner* Inner;
};
static_assert(offsetof(ContextOuter,Inner)==0x28);
struct ProductionContext {
 U8 Pad_0[0x48];
 Category** CategoryRef;
 U8 Pad_50[0x8];
 void* Player;
 U8 Pad_60[0x30];
 ContextOuter* Outer;
};
static_assert(offsetof(ProductionContext,CategoryRef)==0x48);
static_assert(offsetof(ProductionContext,Player)==0x58);
static_assert(offsetof(ProductionContext,Outer)==0x90);
struct ProductionFlags {
 U8 Pad_0[0xa8];
 U8 Disabled;
};
static_assert(offsetof(ProductionFlags,Disabled)==0xa8);
struct BudgetContext {
 U8 Pad_0[0x28];
 void* Budget;
};
static_assert(offsetof(BudgetContext,Budget)==0x28);
struct ProductionRequest {
 U8 Pad_0[0x20];
 ProductionContext* Context;
 BudgetContext* Budget;
 U8 Pad_30[0x18];
 float Estimate;
 U8 Pad_4c[0x4];
 ProductionFlags* Flags;
 game_stl::Vector<void*> Types;
 U8 Pad_70[0x60];
 void** Candidates;
 void** CandidatesEnd;
 U8 Pad_e0[0xa0];
 game_stl::Vector<void*> Output;
 U32 Mode;
};
static_assert(offsetof(ProductionRequest,Context)==0x20);
static_assert(offsetof(ProductionRequest,Budget)==0x28);
static_assert(offsetof(ProductionRequest,Estimate)==0x48);
static_assert(offsetof(ProductionRequest,Flags)==0x50);
static_assert(offsetof(ProductionRequest,Types)==0x58);
static_assert(offsetof(ProductionRequest,Candidates)==0xd0);
static_assert(offsetof(ProductionRequest,CandidatesEnd)==0xd8);
static_assert(offsetof(ProductionRequest,Output)==0x180);
static_assert(offsetof(ProductionRequest,Mode)==0x198);
struct ProductionScore {
 U8 Pad_0[0x18];
 float Score;
 U8 Pad_1c[0x9c];
};
static_assert(offsetof(ProductionScore,Score)==0x18);
static_assert(sizeof(ProductionScore)==0xb8);
// Perception slot8 returns its target vector; target slot7 returns reachability.
// Original getter bodies read only RCX. Other volatile registers are not arguments.
void* Production_Player_YU(ProductionContext* context) {
    if(context->Player) return context->Player;
    void* provider=context->Outer->Inner->Provider;
    using Get=void***(*)(void*);
    auto result=(*static_cast<Get**>(provider))[8](provider);
    return **result;
}
void* Production_Queue_YU(void* player) {
    using Get=void*(*)(void*);
    return (*static_cast<Get**>(player))[7](player);
}
struct MovementType {
 U8 Pad_0[0x36];
 U8 TurnAnimation;
 U8 Pad_37[0x9b];
 U8 UseControllerBudget;
 U8 Pad_d3[0x159d];
 float TurnScale;
};
static_assert(offsetof(MovementType,TurnAnimation)==0x36);
static_assert(offsetof(MovementType,UseControllerBudget)==0xd2);
static_assert(offsetof(MovementType,TurnScale)==0x1670);
struct MovementState {
 U8 Pad_0[0x48];
 U32 Mode;
 U8 Pad_4c[0x9c];
 float Speed;
 float AlternateSpeed;
};
static_assert(offsetof(MovementState,Mode)==0x48);
static_assert(offsetof(MovementState,Speed)==0xe8);
static_assert(offsetof(MovementState,AlternateSpeed)==0xec);
struct MovingObject {
 U8 Pad_0[0x84];
 float Angles[3];
 U8 Pad_90[0x18];
 MovementState* Movement;
 U8 Pad_b0[0x1e8];
 MovementType* Type;
};
static_assert(offsetof(MovingObject,Angles)==0x84);
static_assert(offsetof(MovingObject,Movement)==0xa8);
static_assert(offsetof(MovingObject,Type)==0x298);
struct MovementController {
 U8 Pad_0[0x28];
 MovingObject* Object;
};
static_assert(offsetof(MovementController,Object)==0x28);
struct MovementPath {
 U8 Pad_0[0x6d];
 U8 Flag;
};
static_assert(offsetof(MovementPath,Flag)==0x6d);
struct OptionEvent {
 U32 Kind;
 U8 Pad_4[0x4];
 game_stl::String Control;
};
static_assert(offsetof(OptionEvent,Kind)==0x0);
static_assert(offsetof(OptionEvent,Control)==0x8);
struct TaskObject {
 U8 Pad_0[0x11c];
 U32 Id;
};
static_assert(offsetof(TaskObject,Id)==0x11c);
struct TaskRecord {
 TaskObject* Object;
 U64 Value;
 U8 Flag;
 U8 Pad_11[0x7];
};
static_assert(offsetof(TaskRecord,Object)==0x0);
static_assert(offsetof(TaskRecord,Value)==0x8);
static_assert(offsetof(TaskRecord,Flag)==0x10);
static_assert(sizeof(TaskRecord)==0x18);
struct TaskNode {
 U8 Pad_0[0x8];
 TaskNode* Next;
 U8 Pad_10[0x8];
 U64 Identity;
};
static_assert(offsetof(TaskNode,Next)==0x8);
static_assert(offsetof(TaskNode,Identity)==0x18);
struct TaskList {
 U8 Pad_0[0x8];
 TaskNode Head;
 U8 Pad_28[0x8];
 U32 Count;
};
static_assert(offsetof(TaskList,Head)==0x8);
static_assert(offsetof(TaskList,Count)==0x30);
struct TaskState {
 U8 Pad_0[0x10];
 TaskList* Tasks;
 void* Active;
 U32 Value20;
 U8 Pad_24[0x4];
 U64 Value28;
 U32 Value30;
 U8 Pad_34[0x4];
 game_stl::Vector<TaskRecord> Records;
 U32 Value50;
 U32 Value54;
};
static_assert(offsetof(TaskState,Tasks)==0x10);
static_assert(offsetof(TaskState,Active)==0x18);
static_assert(offsetof(TaskState,Value20)==0x20);
static_assert(offsetof(TaskState,Value28)==0x28);
static_assert(offsetof(TaskState,Value30)==0x30);
static_assert(offsetof(TaskState,Records)==0x38);
static_assert(offsetof(TaskState,Value50)==0x50);
static_assert(offsetof(TaskState,Value54)==0x54);
struct RadarSurface {
 U8 Pad_0[0x130];
 U32 Color;
 U8 Pad_134[0x4];
 U8 FirstRect[16];
 U8 SecondRect[16];
 U8 Pad_158[0x310];
 void* OwnerData;
};
static_assert(offsetof(RadarSurface,Color)==0x130);
static_assert(offsetof(RadarSurface,FirstRect)==0x138);
static_assert(offsetof(RadarSurface,SecondRect)==0x148);
static_assert(offsetof(RadarSurface,OwnerData)==0x468);
struct RadarDatabase {
 RadarSurface* Surface;
 U8 Pad_8[0x4];
 U8 OwnerData;
 U8 Pad_d[0x4b];
 U64 Cursor;
 U8 Pad_60[0x28];
 game_stl::String TextureA;
 void* TextureAResource;
 float ColorA[4];
 U8 Pad_c0[0x4];
 U8 FirstRect[16];
 U8 SecondRect[16];
 U8 Pad_e4[0x14];
 game_stl::String TextureB;
 void* TextureBResource;
 float ColorB[4];
 U8 Pad_130[0x388];
 U64 Value4b8;
 U8 Pad_4c0[0x2d];
 U8 Loaded;
 U8 Pad_4ee[0x2];
 game_stl::String Filename;
 U64 Timestamp;
 U32 Value518;
};
static_assert(offsetof(RadarDatabase,Surface)==0x0);
static_assert(offsetof(RadarDatabase,OwnerData)==0xc);
static_assert(offsetof(RadarDatabase,Cursor)==0x58);
static_assert(offsetof(RadarDatabase,TextureA)==0x88);
static_assert(offsetof(RadarDatabase,TextureAResource)==0xa8);
static_assert(offsetof(RadarDatabase,ColorA)==0xb0);
static_assert(offsetof(RadarDatabase,FirstRect)==0xc4);
static_assert(offsetof(RadarDatabase,SecondRect)==0xd4);
static_assert(offsetof(RadarDatabase,TextureB)==0xf8);
static_assert(offsetof(RadarDatabase,TextureBResource)==0x118);
static_assert(offsetof(RadarDatabase,ColorB)==0x120);
static_assert(offsetof(RadarDatabase,Value4b8)==0x4b8);
static_assert(offsetof(RadarDatabase,Loaded)==0x4ed);
static_assert(offsetof(RadarDatabase,Filename)==0x4f0);
static_assert(offsetof(RadarDatabase,Timestamp)==0x510);
static_assert(offsetof(RadarDatabase,Value518)==0x518);
struct XmlCursor {
 U64 Value0;
 void* Document;
 game_stl::String Filename;
 void* Storage;
 U8 Pad_38[0x20];
};
static_assert(offsetof(XmlCursor,Value0)==0x0);
static_assert(offsetof(XmlCursor,Document)==0x8);
static_assert(offsetof(XmlCursor,Filename)==0x10);
static_assert(offsetof(XmlCursor,Storage)==0x30);
static_assert(sizeof(XmlCursor)==0x58);
struct SimpleCurve {
 U32 Value[9];
 U8 Flag24;
 U8 Pad_25[0x3];
 U32 Value28;
 U8 Flag2c;
 U8 Pad_2d[0x3];
 U32 Tail[5];
 U8 Flag44;
 U8 Pad_45[0x3];
};
static_assert(offsetof(SimpleCurve,Value)==0x0);
static_assert(offsetof(SimpleCurve,Flag24)==0x24);
static_assert(offsetof(SimpleCurve,Value28)==0x28);
static_assert(offsetof(SimpleCurve,Flag2c)==0x2c);
static_assert(offsetof(SimpleCurve,Tail)==0x30);
static_assert(offsetof(SimpleCurve,Flag44)==0x44);
static_assert(sizeof(SimpleCurve)==0x48);
struct ByteCurveRecord {
 game_stl::Vector<U64> Keys;
 U64 Setting18;
 U64 Setting20;
 U32 Setting28;
 U8 Samples[32];
 U8 Pad_4c[0x4];
};
static_assert(offsetof(ByteCurveRecord,Keys)==0x0);
static_assert(offsetof(ByteCurveRecord,Setting18)==0x18);
static_assert(offsetof(ByteCurveRecord,Setting20)==0x20);
static_assert(offsetof(ByteCurveRecord,Setting28)==0x28);
static_assert(offsetof(ByteCurveRecord,Samples)==0x2c);
static_assert(sizeof(ByteCurveRecord)==0x50);
struct FloatCurveRecord {
 game_stl::Vector<U64> Keys;
 U64 Setting18;
 U64 Setting20;
 U32 Setting28;
 float Samples[32];
 U8 Pad_ac[0x4];
};
static_assert(offsetof(FloatCurveRecord,Keys)==0x0);
static_assert(offsetof(FloatCurveRecord,Setting18)==0x18);
static_assert(offsetof(FloatCurveRecord,Setting20)==0x20);
static_assert(offsetof(FloatCurveRecord,Setting28)==0x28);
static_assert(offsetof(FloatCurveRecord,Samples)==0x2c);
static_assert(sizeof(FloatCurveRecord)==0xb0);
struct ParticleCopyDefinition {
 U8 Pad_0[0x10];
 U8 DataBlocks[8][8][16];
 U32 Value410;
 U8 Flag414;
 U8 Pad_415[0x3];
 U32 Value418;
 SimpleCurve SimpleA;
 SimpleCurve SimpleB;
 SimpleCurve SimpleC;
 U8 Pad_4f4[0x4];
 ByteCurveRecord Red;
 ByteCurveRecord Green;
 ByteCurveRecord Blue;
 ByteCurveRecord Alpha;
 FloatCurveRecord CurveA;
 FloatCurveRecord CurveB;
 FloatCurveRecord CurveC;
 U32 Value848;
 U32 Value84c;
 U32 Value850;
 U32 Value854;
 U8 Pad_858[0x4];
 U32 Value85c;
 U32 Value860;
 U32 Value864;
 U8 Value868;
 U8 Value869;
 U8 Pad_86a[0x2];
 U32 Value86c;
 U32 Value870;
 U8 Pad_874[0x4];
 U32 Value878;
 U8 Value87c;
 U8 Value87d;
 U8 Value87e;
 U8 Value87f;
 U32 Value880;
 U32 Value884;
 U32 Value888;
 U8 Pad_88c[0x4];
 U8 Value890;
 U8 Pad_891[0x3];
 U32 Value894;
 U32 Value898;
 U32 Value89c;
 U8 Value8a0;
 U8 Pad_8a1[0x7];
 U32 Value8a8;
 U32 Value8ac;
 U32 Value8b0;
 U32 Value8b4;
 U32 Value8b8;
 U32 Value8bc;
 U8 Pad_8c0[0x4];
 U32 Value8c4;
 U8 Pad_8c8[0x8];
 char Name[0x208];
 U8 Pad_ad8[0x600];
 U32 Value10d8;
 U8 Value10dc;
 U8 Pad_10dd[0x3];
 U32 Value10e0;
 U8 Pad_10e4[0x4];
 U32 Value10e8;
 U32 Value10ec;
 U32 Value10f0;
 U8 Value10f4;
 U8 Pad_10f5[0x3];
 U32 Value10f8;
 U32 Value10fc;
 U8 Pad_1100[0x5];
 U8 Value1105;
};
static_assert(offsetof(ParticleCopyDefinition,DataBlocks)==0x10);
static_assert(offsetof(ParticleCopyDefinition,Value410)==0x410);
static_assert(offsetof(ParticleCopyDefinition,Flag414)==0x414);
static_assert(offsetof(ParticleCopyDefinition,Value418)==0x418);
static_assert(offsetof(ParticleCopyDefinition,SimpleA)==0x41c);
static_assert(offsetof(ParticleCopyDefinition,SimpleB)==0x464);
static_assert(offsetof(ParticleCopyDefinition,SimpleC)==0x4ac);
static_assert(offsetof(ParticleCopyDefinition,Red)==0x4f8);
static_assert(offsetof(ParticleCopyDefinition,Green)==0x548);
static_assert(offsetof(ParticleCopyDefinition,Blue)==0x598);
static_assert(offsetof(ParticleCopyDefinition,Alpha)==0x5e8);
static_assert(offsetof(ParticleCopyDefinition,CurveA)==0x638);
static_assert(offsetof(ParticleCopyDefinition,CurveB)==0x6e8);
static_assert(offsetof(ParticleCopyDefinition,CurveC)==0x798);
static_assert(offsetof(ParticleCopyDefinition,Value848)==0x848);
static_assert(offsetof(ParticleCopyDefinition,Value84c)==0x84c);
static_assert(offsetof(ParticleCopyDefinition,Value850)==0x850);
static_assert(offsetof(ParticleCopyDefinition,Value854)==0x854);
static_assert(offsetof(ParticleCopyDefinition,Value85c)==0x85c);
static_assert(offsetof(ParticleCopyDefinition,Value860)==0x860);
static_assert(offsetof(ParticleCopyDefinition,Value864)==0x864);
static_assert(offsetof(ParticleCopyDefinition,Value868)==0x868);
static_assert(offsetof(ParticleCopyDefinition,Value869)==0x869);
static_assert(offsetof(ParticleCopyDefinition,Value86c)==0x86c);
static_assert(offsetof(ParticleCopyDefinition,Value870)==0x870);
static_assert(offsetof(ParticleCopyDefinition,Value878)==0x878);
static_assert(offsetof(ParticleCopyDefinition,Value87c)==0x87c);
static_assert(offsetof(ParticleCopyDefinition,Value87d)==0x87d);
static_assert(offsetof(ParticleCopyDefinition,Value87e)==0x87e);
static_assert(offsetof(ParticleCopyDefinition,Value87f)==0x87f);
static_assert(offsetof(ParticleCopyDefinition,Value880)==0x880);
static_assert(offsetof(ParticleCopyDefinition,Value884)==0x884);
static_assert(offsetof(ParticleCopyDefinition,Value888)==0x888);
static_assert(offsetof(ParticleCopyDefinition,Value890)==0x890);
static_assert(offsetof(ParticleCopyDefinition,Value894)==0x894);
static_assert(offsetof(ParticleCopyDefinition,Value898)==0x898);
static_assert(offsetof(ParticleCopyDefinition,Value89c)==0x89c);
static_assert(offsetof(ParticleCopyDefinition,Value8a0)==0x8a0);
static_assert(offsetof(ParticleCopyDefinition,Value8a8)==0x8a8);
static_assert(offsetof(ParticleCopyDefinition,Value8ac)==0x8ac);
static_assert(offsetof(ParticleCopyDefinition,Value8b0)==0x8b0);
static_assert(offsetof(ParticleCopyDefinition,Value8b4)==0x8b4);
static_assert(offsetof(ParticleCopyDefinition,Value8b8)==0x8b8);
static_assert(offsetof(ParticleCopyDefinition,Value8bc)==0x8bc);
static_assert(offsetof(ParticleCopyDefinition,Value8c4)==0x8c4);
static_assert(offsetof(ParticleCopyDefinition,Name)==0x8d0);
static_assert(offsetof(ParticleCopyDefinition,Value10d8)==0x10d8);
static_assert(offsetof(ParticleCopyDefinition,Value10dc)==0x10dc);
static_assert(offsetof(ParticleCopyDefinition,Value10e0)==0x10e0);
static_assert(offsetof(ParticleCopyDefinition,Value10e8)==0x10e8);
static_assert(offsetof(ParticleCopyDefinition,Value10ec)==0x10ec);
static_assert(offsetof(ParticleCopyDefinition,Value10f0)==0x10f0);
static_assert(offsetof(ParticleCopyDefinition,Value10f4)==0x10f4);
static_assert(offsetof(ParticleCopyDefinition,Value10f8)==0x10f8);
static_assert(offsetof(ParticleCopyDefinition,Value10fc)==0x10fc);
static_assert(offsetof(ParticleCopyDefinition,Value1105)==0x1105);
struct ParticleCopyOwner {
 U8 Pad_0[0x118];
 ParticleCopyDefinition* Definition;
 U8 Pad_120[0xd4];
 U32 Value1f4;
};
static_assert(offsetof(ParticleCopyOwner,Definition)==0x118);
static_assert(offsetof(ParticleCopyOwner,Value1f4)==0x1f4);
void Destroy_Xml_Cursor_YU(XmlCursor* cursor) {
    if(!cursor) return;
    if(cursor->Document) leaf::Delete_XML_Node_VN(cursor->Document,1);
    if(cursor->Storage) game_stl::Game_Delete(cursor->Storage,0); // sized delete ignores rdx
    game_stl::Tidy(&cursor->Filename);game_stl::Game_Delete(cursor,0x58);
}
// The source record's padding is deliberately not copied, matching the scalar stores.
void Copy_Simple_Curve_YU(SimpleCurve& out,const SimpleCurve& in) {
    for(int i=0;i<9;++i) out.Value[i]=in.Value[i];out.Flag24=in.Flag24;out.Value28=in.Value28;out.Flag2c=in.Flag2c;
    for(int i=0;i<5;++i) out.Tail[i]=in.Tail[i];out.Flag44=in.Flag44;
}
struct OrientedRect {
 float AxisX[2];
 float AxisY[2];
 float Center[2];
 float Extent[2];
};
static_assert(offsetof(OrientedRect,AxisX)==0x0);
static_assert(offsetof(OrientedRect,AxisY)==0x8);
static_assert(offsetof(OrientedRect,Center)==0x10);
static_assert(offsetof(OrientedRect,Extent)==0x18);
static_assert(sizeof(OrientedRect)==0x20);
struct PathObstacle {
 U8 Pad_0[0x50];
 U32 Id;
};
static_assert(offsetof(PathObstacle,Id)==0x50);
struct PathPoint {
 float Position[3];
 float ExpandedPosition[3];
 U32 Corner;
 U8 Pad_1c[0x4];
 PathObstacle* Obstacle;
 U64 Value28;
 float Direction[2];
 game_stl::Vector<U8> Links;
};
static_assert(offsetof(PathPoint,Position)==0x0);
static_assert(offsetof(PathPoint,ExpandedPosition)==0xc);
static_assert(offsetof(PathPoint,Corner)==0x18);
static_assert(offsetof(PathPoint,Obstacle)==0x20);
static_assert(offsetof(PathPoint,Value28)==0x28);
static_assert(offsetof(PathPoint,Direction)==0x30);
static_assert(offsetof(PathPoint,Links)==0x38);
static_assert(sizeof(PathPoint)==0x50);
struct PathBuilder {
 U8 Pad_0[0x8];
 game_stl::Vector<PathPoint*> Points;
 U8 Pad_20[0xb0];
 U8* Map;
 U8 Pad_d8[0x88];
 game_stl::Vector<U64> Included;
 game_stl::Vector<U64> Other;
 U32 EndObstacle;
};
static_assert(offsetof(PathBuilder,Points)==0x8);
static_assert(offsetof(PathBuilder,Map)==0xd0);
static_assert(offsetof(PathBuilder,Included)==0x160);
static_assert(offsetof(PathBuilder,Other)==0x178);
static_assert(offsetof(PathBuilder,EndObstacle)==0x190);
struct ObstacleRects {
 U32 Id;
 OrientedRect Original;
 OrientedRect Expanded;
};
static_assert(offsetof(ObstacleRects,Id)==0x0);
static_assert(offsetof(ObstacleRects,Original)==0x4);
static_assert(offsetof(ObstacleRects,Expanded)==0x24);
static_assert(sizeof(ObstacleRects)==0x44);
void Normalize_Path_Direction_YU(float& x,float& y,bool yFirst) {
    const float square=yFirst?y*y+x*x:x*x+y*y;
    if(square>0) {
        I32 bits=std::bit_cast<I32>(square);
        float inverse=std::bit_cast<float>(0x5f375a86-static_cast<U32>(bits>>1));
        float half=square*0.5f;
        inverse=inverse*(1.5f-(half*inverse)*inverse);
        inverse=inverse*(1.5f-(half*inverse)*inverse);
        x=x*inverse;y=inverse*y;
    }
}
// Galactic summary layouts, from 0x140118bd0 field accesses; no virtual calls.
struct SummaryFaction {
    game_stl::String Name;
    U8 Pad20[0x48];
    game_stl::WString Display;
    U8 Pad88[0x2020];
    U8 Included;
};
static_assert(offsetof(SummaryFaction,Name)==0);
static_assert(offsetof(SummaryFaction,Display)==0x68);
static_assert(offsetof(SummaryFaction,Included)==0x20a8);
struct SummaryPlayer {
    U8 Pad0[0x4c]; I32 Id; U8 Pad50[0x18]; SummaryFaction* Faction;
    float Credits; U8 Pad74[0x10]; U32 Technology;
};
static_assert(offsetof(SummaryPlayer,Id)==0x4c);
static_assert(offsetof(SummaryPlayer,Faction)==0x68);
static_assert(offsetof(SummaryPlayer,Credits)==0x70);
static_assert(offsetof(SummaryPlayer,Technology)==0x84);
struct SummaryObject { U8 Pad0[0x58]; I32 Owner; };
static_assert(offsetof(SummaryObject,Owner)==0x58);
struct SummaryFilter { U8 Pad0[8]; SummaryObject** Objects; I32 Count; };
static_assert(offsetof(SummaryFilter,Objects)==8);
static_assert(offsetof(SummaryFilter,Count)==0x10);
struct SummaryScreen { U8 Pad0[0x18]; void* Objects; U8 Pad20[0x7c]; U32 Era; };
static_assert(offsetof(SummaryScreen,Objects)==0x18);
static_assert(offsetof(SummaryScreen,Era)==0x9c);
struct SummaryNode {
    SummaryNode* Left; SummaryNode* Parent; SummaryNode* Right;
    U8 Color; U8 IsNil; U8 Pad1a[6]; SummaryFaction* Key; U32 Count; U8 Pad2c[4];
};
static_assert(offsetof(SummaryNode,Left)==0);
static_assert(offsetof(SummaryNode,Parent)==8);
static_assert(offsetof(SummaryNode,Right)==0x10);
static_assert(offsetof(SummaryNode,Color)==0x18);
static_assert(offsetof(SummaryNode,IsNil)==0x19);
static_assert(offsetof(SummaryNode,Key)==0x20);
static_assert(offsetof(SummaryNode,Count)==0x28);
static_assert(sizeof(SummaryNode)==0x30);
struct SummaryTree { SummaryNode* Head; U64 Size; };
static_assert(offsetof(SummaryTree,Head)==0);
static_assert(offsetof(SummaryTree,Size)==8);
struct SummaryLocation { SummaryNode* Parent; U32 Left; U8 Padding[4]; };
static_assert(offsetof(SummaryLocation,Parent)==0);
static_assert(offsetof(SummaryLocation,Left)==8);
struct SummaryPopulation { U8 Pad0[0x68]; U32 Population; U8 Pad6c[0x13c]; };
static_assert(offsetof(SummaryPopulation,Population)==0x68);
static_assert(sizeof(SummaryPopulation)==0x1a8);
void Set_Summary_Text_YU(game_stl::WString& text,const char* name,U64 fixedSize=0) {
    game_stl::WString copy;copy.Pointer=nullptr;copy.Size=0;copy.Capacity=7;
    U64 length=0;while(text.c_str()[length])++length;
    leaf::Assign_Wide_Text_TC(&copy,text.c_str(),length);
    game_stl::String narrow;
    if(fixedSize) {
        narrow.Pointer=static_cast<char*>(game_stl::Game_New(0x20));narrow.Size=fixedSize;narrow.Capacity=0x1f;
        std::memcpy(narrow.Pointer,name,fixedSize);narrow.Pointer[fixedSize]=0;
    } else {
        narrow.Pointer=nullptr;narrow.Size=0;narrow.Capacity=0xf;
        U64 count=0;while(name[count])++count;leaf::Assign_String_TA(&narrow,name,count);
    }
    leaf::Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a12230),reinterpret_cast<const std::string*>(&narrow),&copy);
    game_stl::Tidy(&narrow);game_stl::Tidy(&copy);
}
} // namespace
namespace leaf {
void* Merge_Transformed_Meshes_YU(void* transforms,void* sources,void* height,U8 flag) {
    return Merge_Transformed_Meshes_YL(transforms,sources,height,flag);
}
REIMPL_REPLACE(0x14013ed30,leaf::Merge_Transformed_Meshes_YU);
UP Set_Particle_Color_YU(void* self,U32 color) {
    auto* p=static_cast<Particles*>(self);
    auto* d=p->Definition; d->Red.Value=static_cast<U8>(color); Sample_Byte_Curve_KV(&d->Red,d->Red.Samples,32);
    d=p->Definition; d->Green.Value=static_cast<U8>(color>>8); Sample_Byte_Curve_KV(&d->Green,d->Green.Samples,32);
    d=p->Definition; d->Blue.Value=static_cast<U8>(color>>16); Sample_Byte_Curve_KV(&d->Blue,d->Blue.Samples,32);
    if(Needs_Refresh_YU(p)) return Refresh_Particles_YI(p,1);
    return reinterpret_cast<UP>(p->Definition);
}
REIMPL_REPLACE(0x140162350,leaf::Set_Particle_Color_YU);
UP Reset_Particle_Color_Curves_YU(void* self) {
    auto* p=static_cast<Particles*>(self);
    auto* d=p->Definition; d->Red.Last=d->Red.First; Sample_Byte_Curve_KV(&d->Red,d->Red.Samples,32);
    d=p->Definition; d->Green.Last=d->Green.First; Sample_Byte_Curve_KV(&d->Green,d->Green.Samples,32);
    d=p->Definition; d->Blue.Last=d->Blue.First; Sample_Byte_Curve_KV(&d->Blue,d->Blue.Samples,32);
    if(Needs_Refresh_YU(p)) return Refresh_Particles_YI(p,1);
    return reinterpret_cast<UP>(p->Definition);
}
REIMPL_REPLACE(0x140162510,leaf::Reset_Particle_Color_Curves_YU);
UP Add_Named_Emitter_YU(void* self,const char* path) {
    auto* emitter=static_cast<Emitter*>(game_stl::Game_New(0x2f8));
    if(emitter) emitter=static_cast<Emitter*>(Construct_Emitter_YI(emitter));
    char name[1024]; Normalize_Asset_Basename_BY(name,path);
    char* out=emitter->Name; const char* in=name;
    do { *out++=*in; } while(*in++);
    return Add_Unique_Emitter_PA(self,emitter);
}
REIMPL_REPLACE(0x1401432b0,leaf::Add_Named_Emitter_YU);
UP Update_Particle_Render_State_YU(void* self) {
    auto* p=static_cast<Particles*>(self); auto* d=p->Definition;
    if(!d->RenderState[0x44]) return 0;
    void* transform=p->Group->Transform;
    if(transform) {
        // Signature from call site 0x140169a7a: rcx and rdx both hold transform.
        using Fn=const U32*(*)(void*,void*);
        auto* values=(*static_cast<Fn**>(transform))[12](transform,transform);
        U32 matrix[12]; for(int i=0;i<12;++i) matrix[i]=values[i];
        Set_Matrix_And_Enable_SQ(matrix); d=p->Definition;
    }
    reimpl::original<void(*)(void*,UP)>(0x1401a5980)(d->RenderState,reinterpret_cast<UP>(&d->RenderHandle));
    if(Needs_Refresh_YU(p)) return Refresh_Particles_YI(p,1);
    return reinterpret_cast<UP>(p->Definition);
}
REIMPL_REPLACE(0x140169a40,leaf::Update_Particle_Render_State_YU);
UP Set_Ability_Autofire_YU(void* self) {
    auto* e=static_cast<AbilityEvent*>(self);
    auto* mode=*engine::modes::Manager_Field<GameMode*,0x38>();
    auto* object=static_cast<AbilityObject*>(::collision::Find_Object_By_Id(mode->Objects,e->Id));
    if(!object) return 0;
    if(object->Owner!=e->Owner) return reinterpret_cast<UP>(object);
    // GameObjectClass slot 2 (Get_Behavior); signature from call site 0x1405d6d04: rcx, edx=0x2c.
    using Fn=void*(*)(void*,U32);
    void* behavior=reinterpret_cast<Fn>(object->Vtable[2])(object,0x2c);
    if(!behavior) return 0;
    if(e->Action==1) return reimpl::original<bool(*)(void*)>(0x14042a140)(behavior);
    if(e->Action==2) return Begin_Superweapon_Cooldown_YK(behavior);
    return reinterpret_cast<UP>(behavior);
}
REIMPL_REPLACE(0x1405d6cd0,leaf::Set_Ability_Autofire_YU);
bool Set_Particle_Property_YU(void* self,I32 property,const void* value) {
    if(!value || Is_Render_Thread_YU()) return false;
    auto* p=static_cast<Particles*>(self); auto* d=p->Definition;
    auto load=[&]() {U32 bits;std::memcpy(&bits,value,4);return bits;};
    const U8 byte=*static_cast<const U8*>(value);
    switch(property) {
    case 0x17: {float f; std::memcpy(&f,value,4); d->Opacity= f>=0.0f ? (f<1.0f?f:1.0f) : 0.0f; break;}
    case 0x23: d->Flag868=byte; break;
    case 0x34: d->Mode=load(); Refresh_Particles_YI(p,1); return true;
    case 0x3b: d->Flag87e=byte; return true;
    case 0x3d: d->Refresh=byte; Refresh_Particles_YI(p,1); return true;
    case 0x3e: d->Value880=load(); Refresh_Particles_YI(p,1); return true;
    case 0x3f: d->Value884=load(); return true;
    case 0x40: d->Value888=load(); return true;
    case 0x41: d->Flag890=byte; return true;
    case 0x42: d->Value894=load(); return true;
    case 0x47: d->Value88c=load(); return true;
    case 0x48: d->Flag869=byte; return true;
    default: return false;
    }
    if(Needs_Refresh_YU(p)) Refresh_Particles_YI(p,1);
    return true;
}
REIMPL_REPLACE(0x1401616f0,leaf::Set_Particle_Property_YU);
void* Construct_Texture_Settings_YU(void* self) {
 return engine::graphics::Construct_Terrain_Material(self,engine::graphics::Terrain_Material_Textures());
}
REIMPL_REPLACE(0x1401345f0,leaf::Construct_Texture_Settings_YU);
void Reset_Particle_Defaults_YU(void* self) {engine::graphics::Default_Terrain_Track(*static_cast<engine::graphics::Terrain_Spline*>(self));}
REIMPL_REPLACE(0x140157600,leaf::Reset_Particle_Defaults_YU);
void Draw_Ribbon_YU(void* self) {const auto* r=static_cast<const engine::graphics::Terrain_Ribbon*>(self);const auto quality=r->Mode==8&&engine::graphics::Render_Features().Stencil?engine::graphics::Shader_Quality():0;engine::graphics::Draw_Terrain_Ribbon(self,engine::graphics::Terrain_Ribbon_Debug()!=0,quality);}
REIMPL_REPLACE(0x140158da0,leaf::Draw_Ribbon_YU);

void Update_Swept_Bounds_YU(void* self) {
    auto* s=static_cast<SweptBounds*>(self);
    // Signature from call sites 0x1405d8637 and 0x1405d8694: rcx=mode, rax pointer.
    using Get=void*(*)(void*);
    auto get=[](){auto* mode=*engine::modes::Manager_Field<GameMode*,0x38>();return reinterpret_cast<Get>(mode->Vtable[71])(mode);};
    void* objects=get(); if(!objects) return;
    if(s->Initialize) {
        if(s->Reset) {Reset_Swept_Bounds_YN(s);return;}
        if(!*engine::simulation::Synchronizer_Field<U8,0x35>()) {
            s->Frame=*engine::simulation::Synchronizer_Field<U32,0x0>();s->Current=0;
            if(get()) {
                for(U32 i=0;i<static_cast<U64>(s->Bounds.Last-s->Bounds.First);++i) {
                    U32 count=static_cast<U32>(s->Bounds.Last-s->Bounds.First);
                    U32 relative=(i>=s->Current)?i-s->Current:count-s->Current+i;
                    U32 frame=s->Step*relative+s->Frame;
                    Update_Tracking_Bounds_SH(s->Bounds.First[i],static_cast<I32>(frame),static_cast<I32>(frame+s->Step),0.0f,nullptr);
                }
            }
        }
    }
    if(s->Reset) {Reset_Swept_Bounds_YN(s);return;}
    if(s->Paused) return;
    U32 frame=s->Frame+s->Step;
    if(*engine::simulation::Synchronizer_Field<U32,0x0>()<frame) return;
    U32 old=s->Current;s->Frame=frame;
    s->Current=static_cast<U32>(static_cast<U64>(old+1)%static_cast<U64>(s->Bounds.Last-s->Bounds.First));
    game_stl::Vector<U32> ids{};Collect_Matching_Mask_Ids_TZ(objects,s->Mask,&ids);
    U64 count=static_cast<U64>(s->Bounds.Last-s->Bounds.First);
    if(old<count) {
        U32 relative=old>=s->Current?old-s->Current:static_cast<U32>(count)-s->Current+old;
        U32 start=s->Step*relative+s->Frame;
        Build_Swept_Bounds_YD(s->Bounds.First[old],static_cast<I32>(start),static_cast<I32>(start+s->Step),&ids,0.0f,nullptr);
    }
    if(ids.First) game_stl::Deallocate_Bytes(ids.First,static_cast<U64>(reinterpret_cast<UP>(ids.End)-reinterpret_cast<UP>(ids.First))&~U64{3});
}
REIMPL_REPLACE(0x1405d8620,leaf::Update_Swept_Bounds_YU);
void Estimate_Selected_Production_YU(void* self) {
    auto* s=static_cast<ProductionRequest*>(self);
    auto* types=engine::ai::Production_Types();
    if(&s->Types!=types) {
        auto first=s->Types.First;U64 count=static_cast<U64>(s->Types.Last-first);
        if(static_cast<U64>(types->End-types->First)<count) Reset_Qword_Capacity_SW(types,count);
        std::memmove(types->First,first,count*8);types->Last=types->First+count;
    }
    U32 omitted=0;
    for(I32 i=0;i<static_cast<I32>(s->Types.Last-s->Types.First);++i) {
        auto* ignored=engine::ai::Selection_Cache_Buffer<game_stl::Vector<I32>>(engine::ai::Selection_Buffer::IgnoredIndices);
        if(static_cast<I32>(omitted)<static_cast<I32>(ignored->Last-ignored->First) && ignored->First[omitted]==i) {++omitted;types->First[i]=nullptr;}
    }
    if(!s->Flags->Disabled && !s->Mode) {
        auto* context=s->Context;bool hasPlayer=context->Player!=nullptr;
        void* productionPlayer=Production_Player_YU(context);
        void* queue=Production_Queue_YU(productionPlayer);
        U32 category=hasPlayer?(*s->Context->CategoryRef)->Kind:5;
        s->Estimate=Estimate_Production_Time_YN(queue,types,category,&s->Output,engine::ai::Property_Estimate_Mode());return;
    }
    if(s->Flags->Disabled) s->Estimate=0;
    Resize_Qwords_Zero_TY(&s->Output,0);
}
REIMPL_REPLACE(0x1406bfcf0,leaf::Estimate_Selected_Production_YU);
void Score_Production_Times_YU(void* unused,void* request) {
    auto* s=static_cast<ProductionRequest*>(request);
    void* player=s->Context->Player;
    if(!player) {
        void* provider=s->Context->Outer->Inner->Provider;
        // Signature from call site 0x140725ca4: rcx=provider, rdx=request,
        // untouched from entry; rax is a pointer to a pointer to the player.
        using Get=void***(*)(void*,void*);
        player=**((*static_cast<Get**>(provider))[8](provider,request));
    }
    // Signature from call site 0x140725cb0: rcx=player, rax queue pointer.
    // On the direct path rdx still holds request. The fallback's rdx is volatile.
    using Get=void*(*)(void*,void*);
    void* queue=(*static_cast<Get**>(player))[7](player,s->Context->Player?request:nullptr);
    float minimum=1.0e18f,maximum=0.0f,sum=0.0f;I32 count=0;
    for(I32 i=0;i<static_cast<I32>(s->CandidatesEnd-s->Candidates);++i) {
        void* type=s->Candidates[i];float time=0;
        auto bit=[&](I32 flag){return leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),flag,-1);};
        bool special=bit(0x5b)||bit(0x5c);
        if(!special && s->Context->Player) special=bit(0x5f)||bit(0x60);
        bool usable;
        if(!special) {
            U32 category=s->Context->Player?(*s->Context->CategoryRef)->Kind:5;
            time=Average_Production_Time_YO(queue,type,category,engine::ai::Property_Estimate_Mode());usable=time!=1.0e18f;
        } else {
            void* owner=s->Context->Player;
            // Signature from call site 0x140725ebe: rcx=player, rax object pointer.
            using Owner=void*(*)(void*);
            void* object=(*static_cast<Owner**>(owner))[6](owner);
            usable=Can_Produce_Type_WC(s->Budget->Budget,type,object,0,1,nullptr,nullptr);
            if(!usable) time=1.0e18f;
        }
        if(usable) {
            time-=Slot2_Child_Or_Scaled_890(type,nullptr);++count;sum+=time;
            minimum=time<minimum?time:minimum;maximum=time>maximum?time:maximum;
        }
        (*engine::ai::Selection_Cache_Buffer<ProductionScore*>(engine::ai::Selection_Buffer::GoalRecords))[i].Score=time;
    }
    float range=0,mean=0;
    if(maximum>0 && count) {
        range=maximum-minimum;
        if(range>=0.0001f || -range>=0.0001f) mean=(sum/static_cast<float>(count)-minimum)/range;
        else range=0;
    }
    float scale=range/120.0f;scale=scale<2.0f?scale:2.0f;
    for(I32 i=0;i<static_cast<I32>(s->CandidatesEnd-s->Candidates);++i) {
        auto& score=(*engine::ai::Selection_Cache_Buffer<ProductionScore*>(engine::ai::Selection_Buffer::GoalRecords))[i].Score;
        if(score!=1.0e18f) {
            if(range==0) score=0;
            else {float f=(-((score-minimum)/range-mean)*scale)/2.0f;score=(-0.5f>f)?-0.5f:(0.5f<f?0.5f:f);}
        }
    }
    (void)unused;
}
REIMPL_REPLACE(0x140725c50,leaf::Score_Production_Times_YU);

bool Update_Movement_Turn_YU(void* self,U32* result) {
    auto* s=static_cast<MovementController*>(self);auto* state=s->Object->Movement;
    if(!state) {*result=0x80650001;return true;}
    float budget=state->Speed;
    if(!(budget>0)) {
        if(!(state->AlternateSpeed>0) && state->Mode==16) budget=Positive_Value_3b0_Or_Scaled_38C_Entry(s->Object->Type);
        else budget=Scaled_Field_38C_By_Mode(s->Object->Type);
    }
    float controllerBudget=budget*s->Object->Type->TurnScale;
    float position[3];for(int i=0;i<3;++i) position[i]=s->Object->Angles[i];
    float target[3];Compute_Current_Path_Heading_UR(s,target,0);
    Turn_Object_Using_Angle_Budget_CS(s,target,&budget);bool turning=budget>0;
    Turn_Controller_Using_Angle_Budget_CS(s,target,&controllerBudget);
    auto* path=static_cast<MovementPath*>(collision::Collision_Last_Ticket(state));
    U32 group=static_cast<U32>(::gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(s->Object)));
    bool ended=Is_Animation_At_End_ST(s->Object);
    if(path && leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(path)) && s->Object->Type->UseControllerBudget) turning=controllerBudget>0;
    *result=0x650000;
    auto stop=[&](){tiny::Set_Dword_Field<0x48>(state,0x11);return false;};
    if(turning && !ended && !path) return stop();
    // Jump table 0x1406204c4/4cc: 3,4,21..24 bypass the rest unless ended.
    if((group==3 || group==4 || (group>=21 && group<=24)) && !ended) return true;
    if((path && !path->Flag)||turning) return stop();
    if(s->Object->Type->TurnAnimation) {if(!Update_Turning_Animation_YN(s)) return stop();}
    else if(Object_Animation_Frame_Count_ML(s->Object,3) && !reimpl::original<bool(*)(void*,U32)>(0x14061df80)(s,group)) {
        float delta[3];Subtract_Euler_Once_CE(target,delta,position);
        double absolute=foundation::Absolute(static_cast<double>(delta[2]));
        float speed=reimpl::original<float(*)(void*)>(0x14061d520)(s);
        float duration=(static_cast<float>(absolute)/speed)*0.03333f; // 0x140866870
        float limit=*engine::config::Game_Constants_Field<float,0x1528>();duration=duration<limit?duration:limit;
        float wrapped=::Wrap_Degrees_180(delta[2]);
        Change_Object_Animation_YF(s->Object,!(wrapped>=0.0f)?4:3,0xffff,0,duration,1.0f,0,0,0,0);
    }
    return true;
}
REIMPL_REPLACE(0x140620190,leaf::Update_Movement_Turn_YU);
void Handle_Graphics_Options_Event_YU(void* event) {
    auto* e=static_cast<OptionEvent*>(event);
    if(!leaf::Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(),std::bit_cast<std::int32_t>(engine::ui::Advanced_Video_Options().Id))) return;
    auto close=[](){engine::ui::Close_Advanced_Video_Options();};
    if(!e->Kind) {close();Initialize_Options_Dialog_VB();return;}
    if(e->Kind==1) {
        auto matches=[&](const char* text,U64 len){return e->Control.Size==len && !std::memcmp(e->Control.c_str(),text,static_cast<std::size_t>(len));};
        if(matches("IDC_CANCEL",10)) {close();Initialize_Video_Options_WD();}
        if(matches("IDC_OK",6)) {if(engine::ui::Advanced_Video_Options().Dirty) Apply_Graphics_Options_WS();close();Initialize_Video_Options_WD();}
        if(matches("IDC_APPLY",9) && engine::ui::Advanced_Video_Options().Dirty) Apply_Graphics_Options_WS();
        if(matches(engine::ui::Video_Options_Text(0x140804568),15)) {
            U8 settings[0x30];Detect_Graphics_Settings_YL(nullptr,settings);Set_Video_Options_Dirty_CW(1);Populate_Graphics_Detail_TP(settings);
        }
    } else if(e->Kind==3 || e->Kind==4 || e->Kind==5) Set_Video_Options_Dirty_CW(1);
}
REIMPL_REPLACE(0x14007fd70,leaf::Handle_Graphics_Options_Event_YU);
U32 Save_Task_State_YU(void* self,ChunkWriterClass* writer) {
    auto* s=static_cast<TaskState*>(self);Refund_Active_Task_YO(s);
    U8 success=static_cast<U8>(writer->Begin_Chunk(1));U8 taskSuccess=1;
    auto micro=[&](U8 id,const void* value,I32 bytes) {
        U8 ok=static_cast<U8>(writer->Begin_Micro_Chunk(id));
        ok=static_cast<U8>(ok & static_cast<U8>(writer->Write(value,bytes,nullptr)));
        ok=static_cast<U8>(ok & static_cast<U8>(writer->End_Micro_Chunk()));return ok;
    };
    if(s->Tasks) {
        auto* list=s->Tasks;auto* node=list->Head.Next;U32 count=list->Count;
        taskSuccess=static_cast<U8>(micro(6,&count,4)&1);
        while(node!=&list->Head) {
            U64 identity=node->Identity;
            // 0x1401fed10 is the folded no-op; original defines rcx=rdx=0, r8=identity.
            reimpl::original<void(*)(UP,UP,U64)>(0x1401fed10)(0,0,identity);
            taskSuccess=static_cast<U8>(taskSuccess & micro(5,&identity,8));node=node->Next;
        }
    }
    success=static_cast<U8>(success & static_cast<U8>(writer->End_Chunk()) & taskSuccess);
    U32 count=static_cast<U32>(s->Records.Last-s->Records.First);
    success=static_cast<U8>(success & static_cast<U8>(writer->Begin_Chunk(0)));
    U64 identity=reinterpret_cast<U64>(s);success=static_cast<U8>(success & micro(8,&identity,8));foundation::note_saved_identity(identity);
    identity=reinterpret_cast<U64>(s);success=static_cast<U8>(success & micro(7,&identity,8));foundation::note_saved_identity(identity);
    if(s->Active) success=static_cast<U8>(success & micro(2,&s->Active,8));
    success=static_cast<U8>(success & micro(3,&s->Value28,8));success=static_cast<U8>(success & micro(4,&s->Value20,4));
    success=static_cast<U8>(success & micro(5,&s->Value30,4));success=static_cast<U8>(success & micro(6,&engine::production::Next_Queue_Request_ID(),4));
    success=static_cast<U8>(success & micro(14,&count,4));success=static_cast<U8>(success & micro(15,&s->Value50,4));success=static_cast<U8>(success & micro(16,&s->Value54,4));
    success=static_cast<U8>(success & static_cast<U8>(writer->End_Chunk()));
    for(I32 i=0;i<static_cast<I32>(s->Records.Last-s->Records.First);++i) {
        success=static_cast<U8>(success & static_cast<U8>(writer->Begin_Chunk(10)));
        auto* record=s->Records.First+i;U32 id=record->Object?record->Object->Id:0;
        U8 ok=static_cast<U8>(micro(11,&id,4)&1);ok=static_cast<U8>(ok & micro(12,&record->Value,8));ok=static_cast<U8>(ok & micro(13,&record->Flag,1));
        success=static_cast<U8>(success & ok & static_cast<U8>(writer->End_Chunk()));
    }
    return success;
}
REIMPL_REPLACE(0x14053c7f0,leaf::Save_Task_State_YU);

bool Load_Radar_Database_YU(void* self,const void* filename,U8 reuse) {
 return engine::graphics::Load_Radar_Database(*static_cast<engine::graphics::Radar_Manager*>(self),*static_cast<const game_stl::String*>(filename),reuse!=0);
}
REIMPL_REPLACE(0x140359390,leaf::Load_Radar_Database_YU);
UP Copy_Particle_Definition_YU(void* self,void* source) {
    if(!source) return 0;
    auto* s=static_cast<ParticleCopyOwner*>(self);auto* src=static_cast<ParticleCopyOwner*>(source);
    Release_Record_Buffers(s);
    // Eight 0x80-byte blocks, each copied as eight sequential 16-byte moves.
    for(int i=0;i<8;++i) for(int j=0;j<8;++j) std::memcpy(s->Definition->DataBlocks[i][j],src->Definition->DataBlocks[i][j],16);
    Lowercase_Base_Name_CK(s->Definition->Name,src->Definition->Name);
    s->Definition->Value410=src->Definition->Value410;s->Definition->Flag414=src->Definition->Flag414;s->Definition->Value418=src->Definition->Value418;
    auto simple=[&](SimpleCurve* destination,const SimpleCurve* input) {
        SimpleCurve value;Copy_Simple_Curve_YU(value,*input);
        // rsp+0x70 is 0x50 bytes to the next live object. The helper writes 0x48.
        struct Result {SimpleCurve Value;U8 Tail[8];} result;
        reimpl::original<void*(*)(void*,void*,const void*)>(0x14016f3a0)(destination,&result,&value);
        reimpl::original<void(*)(void*)>(0x1401a4ec0)(&result);
    };
    simple(&s->Definition->SimpleA,&src->Definition->SimpleA);simple(&s->Definition->SimpleB,&src->Definition->SimpleB);simple(&s->Definition->SimpleC,&src->Definition->SimpleC);
    auto byteCurve=[&](ByteCurveRecord* destination,const ByteCurveRecord* input) {
        ByteCurveRecord value,output;
        void* copy=reimpl::original<void*(*)(void*,const void*)>(0x14016ee80)(&value,input);
        Copy_And_Sample_Curve_XQ(destination,&output,copy);
        if(output.Keys.First) game_stl::Deallocate_Bytes(output.Keys.First,static_cast<U64>(reinterpret_cast<UP>(output.Keys.End)-reinterpret_cast<UP>(output.Keys.First))&~U64{7});
    };
    byteCurve(&s->Definition->Red,&src->Definition->Red);byteCurve(&s->Definition->Green,&src->Definition->Green);byteCurve(&s->Definition->Blue,&src->Definition->Blue);byteCurve(&s->Definition->Alpha,&src->Definition->Alpha);
    auto floatCurve=[&](FloatCurveRecord* destination,const FloatCurveRecord* input) {
        FloatCurveRecord value,output;void* copy=Copy_Double_Vector_Record(&value,input);Merge_Curve_Keys_WG(destination,&output,copy);
        if(output.Keys.First) game_stl::Deallocate_Bytes(output.Keys.First,static_cast<U64>(reinterpret_cast<UP>(output.Keys.End)-reinterpret_cast<UP>(output.Keys.First))&~U64{7});
    };
    floatCurve(&s->Definition->CurveA,&src->Definition->CurveA);floatCurve(&s->Definition->CurveB,&src->Definition->CurveB);floatCurve(&s->Definition->CurveC,&src->Definition->CurveC);
    s->Definition->Value868=src->Definition->Value868;
    s->Definition->Value869=src->Definition->Value869;
    s->Definition->Value848=src->Definition->Value848;
    s->Definition->Value84c=src->Definition->Value84c;
    s->Definition->Value850=src->Definition->Value850;
    s->Definition->Value854=src->Definition->Value854;
    s->Definition->Value85c=src->Definition->Value85c;
    s->Definition->Value860=src->Definition->Value860;
    s->Definition->Value864=src->Definition->Value864;
    s->Definition->Value86c=src->Definition->Value86c;
    s->Value1f4=src->Value1f4;
    s->Definition->Value878=src->Definition->Value878;
    s->Definition->Value8a0=src->Definition->Value8a0;
    s->Definition->Value10d8=src->Definition->Value10d8;
    s->Definition->Value10e8=src->Definition->Value10e8;
    s->Definition->Value10ec=src->Definition->Value10ec;
    s->Definition->Value10f0=src->Definition->Value10f0;
    s->Definition->Value10f8=src->Definition->Value10f8;
    s->Definition->Value10fc=src->Definition->Value10fc;
    s->Definition->Value8bc=src->Definition->Value8bc;
    s->Definition->Value8b8=src->Definition->Value8b8;
    s->Definition->Value8c4=src->Definition->Value8c4;
    s->Definition->Value10e0=src->Definition->Value10e0;
    s->Definition->Value10dc=src->Definition->Value10dc;
    s->Definition->Value870=src->Definition->Value870;
    s->Definition->Value87c=src->Definition->Value87c;
    s->Definition->Value87d=src->Definition->Value87d;
    s->Definition->Value87e=src->Definition->Value87e;
    s->Definition->Value898=src->Definition->Value898;
    s->Definition->Value89c=src->Definition->Value89c;
    s->Definition->Value8ac=src->Definition->Value8ac;
    s->Definition->Value8a8=src->Definition->Value8a8;
    s->Definition->Value8b0=src->Definition->Value8b0;
    s->Definition->Value10f4=src->Definition->Value10f4;
    s->Definition->Value87e=src->Definition->Value87e;
    s->Definition->Value8b4=src->Definition->Value8b4;
    s->Definition->Value87f=src->Definition->Value87f;
    s->Definition->Value880=src->Definition->Value880;
    s->Definition->Value884=src->Definition->Value884;
    s->Definition->Value888=src->Definition->Value888;
    s->Definition->Value890=src->Definition->Value890;
    s->Definition->Value894=src->Definition->Value894;
    s->Definition->Value1105=src->Definition->Value1105;
    return Refresh_Particles_YI(s,1);
}
REIMPL_REPLACE(0x1401604c0,leaf::Copy_Particle_Definition_YU);

U32 Build_Obstacle_Path_YU(void* self) {
    auto* s=static_cast<PathBuilder*>(self);
    Resize_Qwords_Zero_TY(&s->Other,0);Resize_Qwords_Zero_TY(&s->Included,0);s->EndObstacle=0x3fffff;
    game_stl::Vector<U32> ids{};void* spatial=nullptr;bool ready=false,valid=false;
    for(U32 attempt=0;attempt<20;++attempt) {
        for(U32 i=0;i<static_cast<U64>(s->Points.Last-s->Points.First);++i) {
            PathPoint* point=s->Points.First[i];if(point) {statics::Tidy_Vector<0x14>(reinterpret_cast<U8**>(&point->Links));game_stl::Game_Delete(point,0x50);}
        }
        s->Points.Last=s->Points.First;
        reimpl::original<void(*)(UP,U8)>(0x14067a0d0)(reinterpret_cast<UP>(s),attempt==0);
        if(!Expand_Query_Rectangle_NE()) break;
        ready=static_cast<U8>(Build_Reachable_Path_Points_UJ(s))!=0;
        if(ready) {
            if(ids.Last-ids.First!=0) ids.Last=ids.First;
            if(spatial) {Clear_Then_Tidy_Byte_Vector_Entry(spatial);game_stl::Game_Delete(spatial,0x30);}
            spatial=Collect_Swept_Candidates_YM(s,&ids,engine::pathfinding::Query().Expand);
            if(spatial) {valid=true;break;}
        }
        if(attempt==19 && ready) valid=true;
    }
    if(valid) {
        if(s->Map) {statics::Destroy_Hash_Map_Trivial<0x58>(s->Map);game_stl::Game_Delete(s->Map,0x40);s->Map=nullptr;}
        auto* block=static_cast<U8*>(game_stl::Game_New(0x40));
        s->Map=block?static_cast<U8*>(statics::Construct_Hash_Map<0x58>(block)):nullptr;
        if(s->Map) {
            U8* map=s->Map;
            float expansion=collision::Collision_Object_Height(engine::pathfinding::Query().Object)+0.5f;
            float extra=engine::pathfinding::Query().Expand?engine::pathfinding::Query().Clearance:0.0f;
            reimpl::original<void(*)(void*)>(0x14067dd00)(map);
            for(U32 i=0;i<static_cast<U64>(ids.Last-ids.First);++i) {
                auto* mode=*engine::modes::Manager_Field<GameMode*,0x38>();
                auto* obstacle=static_cast<PathObstacle*>(::collision::Find_Object_By_Id(mode->Objects,ids.First[i]));
                if(!obstacle) continue;
                U32 excluded=obstacle->Id;OrientedRect rect;
                collision::Initialize_Collision_Bounds(&rect);
                U32 kind;
                if(!Build_Collision_Path_Bounds_PX(obstacle,reinterpret_cast<float*>(&rect),&kind)) continue;
                rect.Extent[0]+=expansion;rect.Extent[1]+=expansion;
                OrientedRect expanded;Copy_Oriented_Rect_BV(&expanded,&rect);expanded.Extent[0]+=extra;expanded.Extent[1]+=extra;
                float start[2]={engine::pathfinding::Query().Start[0],engine::pathfinding::Query().Start[1]};
                if(Oriented_Rect_Contains_Point_BV(&expanded,start)) {
                    U64 value=reinterpret_cast<U64>(obstacle);
                    if(s->Included.Last==s->Included.End) Insert_Qword_Vector_TB(&s->Included,s->Included.Last,&value);else *s->Included.Last++=value;
                }
                float end[2]={engine::pathfinding::Query().End[0],engine::pathfinding::Query().End[1]};
                if(Oriented_Rect_Contains_Point_BV(&expanded,end)) s->EndObstacle=obstacle->Id;
                using Corner=float*(*)(void*,float*);
                Corner corners[4]={Affine2_Apply_Plus,Affine2_Apply_Minus,Affine2_Apply_Negated_XY,Affine2_Apply_Negated_X};
                for(int corner=0;corner<4;++corner) {
                    float expandedCorner[2];float* point=corners[corner](&expanded,expandedCorner);
                    float position[3]={point[0],point[1],0};
                    if(!Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),engine::pathfinding::Query().Object,position,0)) continue;
                    float query[2]={position[0],position[1]};if(Query_Spatial_Point_UO(spatial,query,excluded)) continue;
                    float originalCorner[2];float* original=corners[corner](&rect,originalCorner);
                    float x,y;
                    if(corner==0) {x=-rect.AxisX[0]-rect.AxisY[0];y=-rect.AxisX[1]-rect.AxisY[1];}
                    else if(corner==1) {x=rect.AxisY[0]+-rect.AxisX[0];y=rect.AxisY[1]+-rect.AxisX[1];}
                    else if(corner==2) {x=rect.AxisY[0]+rect.AxisX[0];y=rect.AxisY[1]+rect.AxisX[1];}
                    else {x=rect.AxisX[0]-rect.AxisY[0];y=rect.AxisX[1]-rect.AxisY[1];}
                    Normalize_Path_Direction_YU(x,y,corner==1||corner==2);
                    auto* record=static_cast<PathPoint*>(game_stl::Game_New(0x50));
                    if(record) {
                        record->Position[0]=original[0];record->Position[1]=original[1];record->Position[2]=0;
                        record->Value28=0;record->Links.First=nullptr;record->Links.Last=nullptr;record->Links.End=nullptr;
                        for(int k=0;k<3;++k) record->ExpandedPosition[k]=position[k];record->Direction[0]=x;record->Direction[1]=y;record->Corner=static_cast<U32>(3-corner);record->Obstacle=obstacle;
                    }
                    if(s->Points.Last==s->Points.End) Insert_Qword_SV(&s->Points,s->Points.Last,&record);else *s->Points.Last++=record;
                }
                OrientedRect copyRect,copyExpanded;Copy_Oriented_Rect_BV(&copyRect,&rect);Copy_Oriented_Rect_BV(&copyExpanded,&expanded);
                ObstacleRects pair;pair.Id=ids.First[i];Copy_Oriented_Rect_BV(&pair.Original,&copyRect);Copy_Oriented_Rect_BV(&pair.Expanded,&copyExpanded);
                U8 result[24];Insert_Integer_Two_Rects_NZ(map,result,&pair);
            }
        }
        Build_Movement_Boundaries_UI(s,s->Map);Connect_Path_Points_UJ(s,spatial,reinterpret_cast<UP>(s->Map));
        if(spatial) {Clear_Then_Tidy_Byte_Vector_Entry(spatial);game_stl::Game_Delete(spatial,0x30);}
        Draw_Terrain_Path_UT(s);Select_Nearest_Path_Endpoints_LB(s);
    }
    if(ids.First) game_stl::Deallocate_Bytes(ids.First,static_cast<U64>(reinterpret_cast<UP>(ids.End)-reinterpret_cast<UP>(ids.First))&~U64{3});
    return valid?1U:0U;
}
REIMPL_REPLACE(0x140675240,leaf::Build_Obstacle_Path_YU);
void Update_Galactic_Summary_YU(void* self) {
    if(!self)return;
    auto* screen=static_cast<SummaryScreen*>(self);float origin[3]={0,0,0};
    auto* objects=static_cast<SummaryFilter*>(Filter_Objects_KX(screen->Objects,3,-1,-1,origin,0.0f,0x7fffffff,-1));
    auto* player=static_cast<SummaryPlayer*>(Current_Pointer(::players::Primary_Field<void>()));
    I32 playerId=player->Id;
    auto* selected=reimpl::at<game_stl::Vector<SummaryObject*>>(0x140a62370);selected->Last=selected->First;
    SummaryTree tree;tree.Size=0;tree.Head=static_cast<SummaryNode*>(game_stl::Game_New(0x30));
    tree.Head->Left=tree.Head;tree.Head->Parent=tree.Head;tree.Head->Right=tree.Head;tree.Head->Color=1;tree.Head->IsNil=1;
    for(I32 i=0;i<objects->Count;++i) {
        SummaryObject* object=objects->Objects[i];
        auto* owner=static_cast<SummaryPlayer*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner));
        SummaryFaction* faction=owner?owner->Faction:nullptr;
        if(faction->Included) {
            SummaryLocation location;location.Parent=tree.Head->Parent;location.Left=0;
            SummaryNode* candidate=tree.Head;SummaryNode* current=tree.Head->Parent;
            while(!current->IsNil) {
                location.Parent=current;
                const auto& a=current->Key->Name;const auto& b=faction->Name;
                U64 length=a.Size<b.Size?a.Size:b.Size;
                I32 comparison=foundation::Compare_Byte_Spans(a.c_str(),b.c_str(),length);
                if(comparison>0||(comparison==0&&a.Size>=b.Size)) {
                    location.Left=1;candidate=current;current=current->Left;
                } else {location.Left=0;current=current->Right;}
            }
            if(!candidate->IsNil&&!static_cast<U8>(String_Less_IY(faction,candidate->Key))) ++candidate->Count;
            else {
                if(tree.Size==0x555555555555555ULL)Throw_Vector_Too_Long_RZ();
                auto* node=static_cast<SummaryNode*>(game_stl::Game_New(0x30));
                node->Key=faction;node->Count=1;node->Left=tree.Head;node->Parent=tree.Head;node->Right=tree.Head;node->Color=0;node->IsNil=0;
                Insert_Tree_Node_QI(&tree,&location,node);
            }
        }
        if(object->Owner==playerId) {
            if(selected->Last==selected->End) {U64 value=reinterpret_cast<U64>(object);Insert_Qword_Vector_TB(selected,selected->Last,&value);}
            else *selected->Last++=object;
        }
    }
    game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;
    Assign_Wide_Text_TC(&text,reimpl::at<wchar_t>(0x1407ff7e8),0);
    float credits=player->Credits;U32 era=tiny::Get_Dword_Field<0>(&screen->Era);
    auto localized=[](UP address) {return static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<char>(address)))->c_str();};
    const wchar_t* label=localized(0x140816500);
    Format_Wide_String_TZ(&text,reimpl::at<wchar_t>(0x140816518),label,era);
    Set_Summary_Text_YU(text,reimpl::at<char>(0x140816528),0x13);
    label=localized(0x140816540);
    Format_Wide_String_TZ(&text,reimpl::at<wchar_t>(0x140816560),label,static_cast<double>(credits));
    Set_Summary_Text_YU(text,reimpl::at<char>(0x140816570),0x13);
    SummaryNode* node=tree.Head->Left;
    for(I32 index=0;node!=tree.Head&&index<2;++index) {
        U32 technology=0;SummaryFaction* faction=node->Key;U32 count=node->Count;
        auto* players=::players::Primary_Field<game_stl::Vector<void*>>();
        for(I32 i=0;i<static_cast<I32>(players->Last-players->First);++i) {
            auto* owner=static_cast<SummaryPlayer*>(collision::Find_Owner_By_Index(players,i));
            if(owner->Faction==faction) {technology=owner->Technology;break;}
        }
        const wchar_t* tech=localized(0x140816588);const wchar_t* planets=localized(0x140816598);
        Format_Wide_String_TZ(&text,reimpl::at<wchar_t>(0x1408165a8),faction->Display.c_str(),planets,count,tech,technology);
        char name[280];Format_Narrow_Unbounded_Flagged_IY(name,"IDC_STATIC_SUMMARY%d",index);
        Set_Summary_Text_YU(text,name);
        if(!node->Right->IsNil) {node=node->Right;while(!node->Left->IsNil)node=node->Left;}
        else {SummaryNode* parent=node->Parent;while(!parent->IsNil&&node==parent->Right){node=parent;parent=parent->Parent;}node=parent;}
    }
    auto& scroll=*reimpl::at<I32>(0x140a62598);
    auto count=selected->Last-selected->First;
    if(static_cast<U64>(count-static_cast<std::int64_t>(scroll))<6)scroll=static_cast<I32>(count)-6;
    if(scroll<0)scroll=0;
    Refresh_Object_Inspection_YN();Refresh_Planet_Slots_YM();
    auto* population=reimpl::at<game_stl::Vector<SummaryPopulation>>(0x140a62538);
    I32 populationCount=static_cast<I32>(population->Last-population->First);U32 total=0;
    for(I32 i=0;i<populationCount;++i)total+=population->First[i].Population;
    Format_Wide_String_TZ(&text,reimpl::at<wchar_t>(0x1408185b8),total);
    Set_Summary_Text_YU(text,reimpl::at<char>(0x1408185c0),0x14);
    game_stl::Tidy(&text);
    node=tree.Head->Parent;
    while(!node->IsNil) {
        statics::Erase_Tree_Trivial<0x30>(&tree,&tree,reinterpret_cast<statics::TreeNodeLayout*>(node->Right));
        SummaryNode* next=node->Left;game_stl::Game_Delete(node,0x30);node=next;
    }
    game_stl::Game_Delete(tree.Head,0x30);
}
REIMPL_REPLACE(0x140118bd0,leaf::Update_Galactic_Summary_YU);
} // namespace leaf

namespace engine::ui {
void Close_Advanced_Video_Options(){
 auto& state=Advanced_Video_Options();if(!state.Active)return;
 leaf::Disable_Entry_By_Id_BP(Primary_GUI_Field<void,0>(),state.Id,1);
 state.Id=-1;state.Active=0;
}
}
REIMPL_REPLACE(0x14007fd30,engine::ui::Close_Advanced_Video_Options);
