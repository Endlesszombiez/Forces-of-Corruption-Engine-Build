#include "game/ai/player_restore.hpp"
#include "game/ui/gameplay_options.hpp"
#include "game/leaf/leaf_ka/leaf_api_ka.hpp"
#include "game/ai/perception_lifetime.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/render/particle_state.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/memory_usage.hpp"
#include "game/threading/thread_identity.hpp"
// Recovery group mh. Original names are unknown except RTTI class names.
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include <cwchar>
#include "game/leaf/leaf_mh/leaf_api_mh.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/render/ref_count.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/render/texture_pipeline.hpp"
#include <intrin.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
using U32 = std::uint32_t;
using I32 = std::int32_t;
using U64 = std::uint64_t;
using UP = std::uintptr_t;
using String = game_stl::String;
template<class F> F Slot(void* object, std::size_t slot) {
    return reinterpret_cast<F>((*static_cast<void***>(object))[slot]);
}
// GetCurrentThreadId import, as used by both animation routines.
bool Animation_Enabled() {
    const U32 id = (*reimpl::at<U32(*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
    return id != *engine::threading::Main_Id_Field<U32>() || *engine::graphics::Render_Pass_Active_Field<std::uint8_t>() == 0;
}

// 0x1400c34c0: two wide strings and the three sorting keys.
struct SortRecord {
    game_stl::WString Name;
    std::uint8_t Pad_20[0x58];
    game_stl::WString Description;
    std::uint8_t Pad_98[0x24];
    I32 ValueBC;
    I32 ValueC0;
    std::uint8_t Pad_c4[0x4];
    I32 ValueC8;
    std::uint8_t Pad_cc[0x1c];
    void* Presence;
};
static_assert(offsetof(SortRecord, Name) == 0x0);
static_assert(offsetof(SortRecord, Description) == 0x78);
static_assert(offsetof(SortRecord, ValueBC) == 0xbc);
static_assert(offsetof(SortRecord, ValueC0) == 0xc0);
static_assert(offsetof(SortRecord, ValueC8) == 0xc8);
static_assert(offsetof(SortRecord, Presence) == 0xe8);

// 0x140173450: independently damped scale, position, and four-component state.
struct AnimationOwner {
    std::uint8_t Pad_0[0x2a8];
    float Position;
    float Goal;
    float Velocity;
    std::uint8_t Pad_2b4[0x4];
    float Rate;
    std::uint8_t Pad_2bc[0x14];
    float Scale;
    float ScaleGoal;
    float ScaleVelocity;
    std::uint8_t Pad_2dc[0x4];
    float ScaleRate;
    float Components[12];
};
static_assert(offsetof(AnimationOwner, Position) == 0x2a8);
static_assert(offsetof(AnimationOwner, Goal) == 0x2ac);
static_assert(offsetof(AnimationOwner, Velocity) == 0x2b0);
static_assert(offsetof(AnimationOwner, Rate) == 0x2b8);
static_assert(offsetof(AnimationOwner, Scale) == 0x2d0);
static_assert(offsetof(AnimationOwner, ScaleGoal) == 0x2d4);
static_assert(offsetof(AnimationOwner, ScaleVelocity) == 0x2d8);
static_assert(offsetof(AnimationOwner, ScaleRate) == 0x2e0);
static_assert(offsetof(AnimationOwner, Components) == 0x2e4);

// 0x140174b80: element type enable byte.
struct ElementType {
    std::uint8_t Pad_0[0x1107];
    std::uint8_t NeedsVectors;
};
static_assert(offsetof(ElementType, NeedsVectors) == 0x1107);

// 0x140174b80: element type and cached-vector flag.
struct AnimationElement {
    std::uint8_t Pad_0[0x118];
    ElementType* Type;
    std::uint8_t Pad_120[0x9d];
    std::uint8_t VectorsReady;
};
static_assert(offsetof(AnimationElement, Type) == 0x118);
static_assert(offsetof(AnimationElement, VectorsReady) == 0x1bd);

// 0x140174b80: pointer vector bounds, reloaded after each callback.
struct AnimationList {
    std::uint8_t Pad_0[0xd0];
    AnimationElement** First;
    AnimationElement** Last;
};
static_assert(offsetof(AnimationList, First) == 0xd0);
static_assert(offsetof(AnimationList, Last) == 0xd8);

// alD3dTextureEffectParam, vtable 0x14081b340; clone 0x14018cd10.
struct TextureParam {
    void* Vtable;
    void* Handle;
    U32 NameHash;
    std::uint8_t Pad_14[0x4];
    RefCountClass* Texture;
    String Name;
};
static_assert(offsetof(TextureParam, Vtable) == 0x0);
static_assert(offsetof(TextureParam, Handle) == 0x8);
static_assert(offsetof(TextureParam, NameHash) == 0x10);
static_assert(offsetof(TextureParam, Texture) == 0x18);
static_assert(offsetof(TextureParam, Name) == 0x20);

// alD3dTexture2D: destructor 0x14018d890 and COM GetLevelDesc/Release.
struct Texture2D {
    void* Vtable;
    std::uint8_t Pad_8[0x8];
    void* SecondaryVtable;
    std::uint8_t Pad_18[0x60];
    IDirect3DTexture9* Texture;
};
static_assert(offsetof(Texture2D, Vtable) == 0x0);
static_assert(offsetof(Texture2D, SecondaryVtable) == 0x10);
static_assert(offsetof(Texture2D, Texture) == 0x78);

// Embedded texture image objects have stride 0x90 in 0x1401eca40.
struct PixelRect {
    std::uint8_t Storage[0x90];
};
static_assert(offsetof(PixelRect, Storage) == 0x0);

// GUIGadgetVScrollbarClass, vtable 0x140850688; 0x1401eca40.
struct Scrollbar {
    void* Vtable;
    std::uint8_t Pad_8[0x70];
    std::uint8_t Dirty;
    std::uint8_t Pad_79[0x23];
    std::uint8_t Enabled;
    std::uint8_t Pad_9d[0x13];
    PixelRect* First;
    PixelRect* Last;
    std::uint8_t Pad_c0[0x8];
    PixelRect Thumb;
    PixelRect Up;
    PixelRect Down;
    U32 UpRect[4];
    std::uint8_t Pad_288[0x20];
    U32 DownRect[4];
    std::uint8_t Pad_2b8[0x20];
    U32 TrackRect[4];
    U32 ThumbRect[4];
};
static_assert(offsetof(Scrollbar, Vtable) == 0x0);
static_assert(offsetof(Scrollbar, Dirty) == 0x78);
static_assert(offsetof(Scrollbar, Enabled) == 0x9c);
static_assert(offsetof(Scrollbar, First) == 0xb0);
static_assert(offsetof(Scrollbar, Last) == 0xb8);
static_assert(offsetof(Scrollbar, Thumb) == 0xc8);
static_assert(offsetof(Scrollbar, Up) == 0x158);
static_assert(offsetof(Scrollbar, Down) == 0x1e8);
static_assert(offsetof(Scrollbar, UpRect) == 0x278);
static_assert(offsetof(Scrollbar, DownRect) == 0x2a8);
static_assert(offsetof(Scrollbar, TrackRect) == 0x2d8);
static_assert(offsetof(Scrollbar, ThumbRect) == 0x2e8);

// LuaScriptWrapper: load 0x140258820; LuaScriptClass inherits RefCountClass.
struct ScriptWrapper {
    std::uint8_t Pad_0[0x28];
    std::uint8_t Identity[8];
    std::uint8_t Pad_30[0x8];
    RefCountClass* Script;
    void* Context;
};
static_assert(offsetof(ScriptWrapper, Identity) == 0x28);
static_assert(offsetof(ScriptWrapper, Script) == 0x38);
static_assert(offsetof(ScriptWrapper, Context) == 0x40);

// AIGoalTargetPerceptionFunctionNodeClass: target from the location list in 0x1404dbca0.
struct FunctionNode {
    std::uint8_t Pad_0[0x10];
    game::AITargetLocationClass* Target;
};
static_assert(offsetof(FunctionNode, Target) == 0x10);

// DebugTreeItem: parent reference, child references, and label in 0x1405f5f40.
struct DebugItem {
    void* Vtable;
    std::uint8_t Pad_8[0x8];
    RefCountClass* Parent;
    game_stl::Vector<void*> Children;
    std::uint8_t Pad_30[0x8];
    String Name;
};
static_assert(offsetof(DebugItem, Vtable) == 0x0);
static_assert(offsetof(DebugItem, Parent) == 0x10);
static_assert(offsetof(DebugItem, Children) == 0x18);
static_assert(offsetof(DebugItem, Name) == 0x38);

// AutoResolveClass side state reset by 0x14060c950.
struct ResolveSide {
    std::uint8_t Storage[0xb8];
};
static_assert(offsetof(ResolveSide, Storage) == 0x0);

// AutoResolveClass ring records have stride 0x20.
struct ResolveHistory {
    U64 Value;
    U64 Saved;
    U64 Rest[2];
};
static_assert(offsetof(ResolveHistory, Value) == 0x0);
static_assert(offsetof(ResolveHistory, Saved) == 0x8);
static_assert(offsetof(ResolveHistory, Rest) == 0x10);

// AutoResolveClass, vtable 0x1408755b8; state offsets from 0x14060cf30.
struct AutoResolve {
    std::uint8_t Pad_0[0x8];
    std::uint8_t Active;
    std::uint8_t Pad_9[0x1];
    std::uint8_t FlagA;
    std::uint8_t Pad_b[0x5];
    U64 FirstId;
    U64 SecondId;
    U64 Value20;
    U64 Value28;
    U32 Value30;
    I32 Index34;
    I32 Frame;
    std::uint8_t Flag3C;
    std::uint8_t Flag3D;
    std::uint8_t Flag3E;
    std::uint8_t Pad_3f[0x1];
    I32 Index40;
    std::uint8_t Pad_44[0x4];
    U64 Value48;
    I32 Index50;
    std::uint8_t Pad_54[0x4];
    U64 Value58;
    RefCountClass* Context;
    std::uint8_t Pad_68[0x18];
    ResolveSide Sides[2];
    I32 HistoryIndex;
    std::uint8_t Pad_1f4[0x4];
    U64 HistoryValues[32];
};
static_assert(offsetof(AutoResolve, Active) == 0x8);
static_assert(offsetof(AutoResolve, FlagA) == 0xa);
static_assert(offsetof(AutoResolve, FirstId) == 0x10);
static_assert(offsetof(AutoResolve, SecondId) == 0x18);
static_assert(offsetof(AutoResolve, Value20) == 0x20);
static_assert(offsetof(AutoResolve, Value28) == 0x28);
static_assert(offsetof(AutoResolve, Value30) == 0x30);
static_assert(offsetof(AutoResolve, Index34) == 0x34);
static_assert(offsetof(AutoResolve, Frame) == 0x38);
static_assert(offsetof(AutoResolve, Flag3C) == 0x3c);
static_assert(offsetof(AutoResolve, Flag3D) == 0x3d);
static_assert(offsetof(AutoResolve, Flag3E) == 0x3e);
static_assert(offsetof(AutoResolve, Index40) == 0x40);
static_assert(offsetof(AutoResolve, Value48) == 0x48);
static_assert(offsetof(AutoResolve, Index50) == 0x50);
static_assert(offsetof(AutoResolve, Value58) == 0x58);
static_assert(offsetof(AutoResolve, Context) == 0x60);
static_assert(offsetof(AutoResolve, Sides) == 0x80);
static_assert(offsetof(AutoResolve, HistoryIndex) == 0x1f0);
static_assert(offsetof(AutoResolve, HistoryValues) == 0x1f8);

// GameObjectTypeClass prediction horizon used by 0x140625460.
struct ObjectType {
    std::uint8_t Pad_0[0x1e8];
    float PredictionFrames;
};
static_assert(offsetof(ObjectType, PredictionFrames) == 0x1e8);

// GameObjectClass: id, Euler angles, and type pointer in 0x140625460.
struct MotionObject {
    std::uint8_t Pad_0[0x50];
    U32 Id;
    std::uint8_t Pad_54[0x30];
    float Angles[3];
    std::uint8_t Pad_90[0x18];
    ObjectType* Type;
};
static_assert(offsetof(MotionObject, Id) == 0x50);
static_assert(offsetof(MotionObject, Angles) == 0x84);
static_assert(offsetof(MotionObject, Type) == 0xa8);

// SimpleSpaceLocomotorBehaviorClass object pointer in 0x140625460.
struct Locomotor {
    std::uint8_t Pad_0[0x28];
    MotionObject* Object;
};
static_assert(offsetof(Locomotor, Object) == 0x28);

// 0x140680f90: serialized state; chunk ids determine the named storage field.
struct ChunkState {
    std::uint8_t Pad_0[0x78];
    U32 Value78;
    U32 Value7C;
    U32 Value80;
    U32 Value84;
    U32 Value88;
    U32 Quad8C[4];
    U32 Quad9C[4];
    U32 ValueAC;
    U32 ValueB0;
    U32 ValueB4;
    U32 ValueB8;
    std::uint8_t FlagBC;
    std::uint8_t FlagBD;
    std::uint8_t FlagBE;
};
static_assert(offsetof(ChunkState, Value78) == 0x78);
static_assert(offsetof(ChunkState, Value7C) == 0x7c);
static_assert(offsetof(ChunkState, Value80) == 0x80);
static_assert(offsetof(ChunkState, Value84) == 0x84);
static_assert(offsetof(ChunkState, Value88) == 0x88);
static_assert(offsetof(ChunkState, Quad8C) == 0x8c);
static_assert(offsetof(ChunkState, Quad9C) == 0x9c);
static_assert(offsetof(ChunkState, ValueAC) == 0xac);
static_assert(offsetof(ChunkState, ValueB0) == 0xb0);
static_assert(offsetof(ChunkState, ValueB4) == 0xb4);
static_assert(offsetof(ChunkState, ValueB8) == 0xb8);
static_assert(offsetof(ChunkState, FlagBC) == 0xbc);
static_assert(offsetof(ChunkState, FlagBD) == 0xbd);
static_assert(offsetof(ChunkState, FlagBE) == 0xbe);

// Special ability subclass fields read by 0x14070a990 and 0x140711a00.
struct Ability {
    std::uint8_t Pad_0[0x178];
    std::uint8_t AllAllies;
    std::uint8_t Pad_179[0x7];
    std::uint8_t Enabled;
};
static_assert(offsetof(Ability, AllAllies) == 0x178);
static_assert(offsetof(Ability, Enabled) == 0x180);

// GameObjectClass fields used by income, weatherproof, and political abilities.
struct AbilityTarget {
    std::uint8_t Pad_0[0x50];
    I32 Id;
    std::uint8_t Pad_54[0x4];
    I32 OwnerIndex;
    std::uint8_t Pad_5c[0x5c];
    void* Planet;
};
static_assert(offsetof(AbilityTarget, Id) == 0x50);
static_assert(offsetof(AbilityTarget, OwnerIndex) == 0x58);
static_assert(offsetof(AbilityTarget, Planet) == 0xb8);

// Political-control effect list: 0x40-byte nodes, key at +0x20.
struct EffectNode {
    EffectNode* Next;
    EffectNode* Prev;
    std::uint8_t Pad_10[0x10];
    leaf_h::RecordKey Key;
};
static_assert(offsetof(EffectNode, Next) == 0x0);
static_assert(offsetof(EffectNode, Prev) == 0x8);
static_assert(offsetof(EffectNode, Key) == 0x20);

// PlanetaryDataClass effect list in 0x140709470.
struct Planet {
    std::uint8_t Pad_0[0x250];
    EffectNode* Effects;
    U64 EffectCount;
};
static_assert(offsetof(Planet, Effects) == 0x250);
static_assert(offsetof(Planet, EffectCount) == 0x258);

// Player type flag tested in 0x140711a00.
struct WeatherType {
    std::uint8_t Pad_0[0x20a8];
    std::uint8_t WeatherSensitive;
};
static_assert(offsetof(WeatherType, WeatherSensitive) == 0x20a8);

// PlayerClass type and effect container in 0x140711a00.
struct WeatherOwner {
    std::uint8_t Pad_0[0x68];
    WeatherType* Type;
    std::uint8_t Pad_70[0x3a0];
    std::uint8_t Effects[0x18];
};
static_assert(offsetof(WeatherOwner, Type) == 0x68);
static_assert(offsetof(WeatherOwner, Effects) == 0x410);


// AIGoalTargetPerceptionNodeClass: 0x1404db8d0 fills this vector with
// AIDiagnosticsClass instances constructed at 0x1405f64f0 (vtable 0x1408a8ac8).
struct GoalTargetNode {
    void* Vtable;
    std::uint8_t Pad8[8];
    game_stl::Vector<void*> Diagnostics;
};
static_assert(offsetof(GoalTargetNode, Vtable) == 0);
static_assert(offsetof(GoalTargetNode, Diagnostics) == 0x10);
// GalacticPerceptionSystemClass: 0x1404e2060 fills +0xd0 using
// 0x140665530, which constructs PlanetAITargetLocationClass objects.
struct GalacticPerception {
    std::uint8_t Pad0[0xd0];
    game_stl::Vector<RefCountClass*> Locations;
};
static_assert(offsetof(GalacticPerception, Locations) == 0xd0);

void Set_Rect(PixelRect* image, const U32* rect) {
    leaf::Set_Texture_Pixel_Rect_BQ(image, rect[0], rect[1], rect[2], rect[3]);
}
} // namespace

namespace leaf_ds {void AIPerceptionSystemClass_Clear_Entries(void*);}
namespace leaf {
bool Expired_Event_Gate_MH() {
    if (!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) return true;
    const U32 now = engine::timing::Clock_Ticks() - engine::timing::Clock_Origin();
    return engine::ui::Gameplay_Options().Speed.Available(now);
}
REIMPL_REPLACE(0x1400a2650, leaf::Expired_Event_Gate_MH);

I32 Compare_Lobby_Records_MH(void* left, void* right) {
    auto* a = static_cast<SortRecord*>(left);
    auto* b = static_cast<SortRecord*>(right);
    U32 key = *reimpl::at<U32>(0x140a61f88);
    for (int pass = 0; pass < 2; ++pass) {
        I32 result = 0;
        auto cmp = [](I32 x, I32 y) { return x < y ? -1 : x > y ? 1 : 0; };
        switch (key) {
        case 0: case 1:
            result = ::_wcsicmp(a->Name.c_str(), b->Name.c_str()); break;
        case 2:
            result = ::_wcsicmp(a->Description.c_str(), b->Description.c_str()); break;
        case 3: result = cmp(a->ValueBC, b->ValueBC); break;
        case 4: result = cmp(a->ValueC8, b->ValueC8); break;
        case 5:
            result = cmp(a->ValueC0, b->ValueC0);
            if (!result) result = a->Presence ? (b->Presence ? 0 : -1) : (b->Presence ? 1 : 0);
            break;
        default: return 0;
        }
        if (*reimpl::at<I32>(pass == 0 ? 0x140a61f90 : 0x140a61f94) == 1)
            result = static_cast<I32>(0u - static_cast<U32>(result));
        if (result) return result;
        key = *reimpl::at<U32>(0x140a61f8c);
    }
    return 0;
}
REIMPL_REPLACE(0x1400c34c0, leaf::Compare_Lobby_Records_MH);

void Smooth_Animation_State_MH(void* object, float dt) {
    if (!Animation_Enabled()) return;
    auto* self = static_cast<AnimationOwner*>(object);
    const float one = (1.0f);
    const float cubic = (0x1.e147aep-3f);
    const float quadratic = (0x1.eb851ep-2f);
    auto damp = [=](float& value, float goal, float& velocity, float rate) {
        const float omega = rate + rate;
        const float delta = value - goal;
        const float x = omega * dt;
        const float decay = one / (((x * cubic + quadratic) * x + one) * x + one);
        const float step = (delta * omega + velocity) * dt;
        velocity = (velocity - step * omega) * decay;
        value = (step + delta) * decay + goal;
    };
    const float previous = self->Scale;
    damp(self->Scale, self->ScaleGoal, self->ScaleVelocity, self->ScaleRate);
    // ucomiss + je treats unordered as equal at 0x14017353f.
    if (!std::isnan(self->Scale) && !std::isnan(previous) && self->Scale != previous)
        engine::graphics::Refresh_Particle_Activation(object);
    damp(self->Position, self->Goal, self->Velocity, self->Rate);
    Smooth_Damp_Four_Components_CN(self->Components, dt);
}
REIMPL_REPLACE(0x140173450, leaf::Smooth_Animation_State_MH);

void Refresh_Animation_Vectors_MH(void* object, I32 index) {
    if (!Animation_Enabled()) return;
    auto* self = static_cast<AnimationList*>(object);
    auto update = [](AnimationElement* element) {
        if (!element->VectorsReady && element->Type->NeedsVectors)
            leaf::Init_Vectors_1c4_1d0(element);
    };
    if (index != -1) { update(self->First[index]); return; }
    if (self->Last - self->First == 0) return;
    U32 i = 0;
    do { update(self->First[i]); ++i; }
    while (static_cast<U64>(i) < static_cast<U64>(self->Last - self->First));
}
REIMPL_REPLACE(0x140174b80, leaf::Refresh_Animation_Vectors_MH);



UP GUIGadgetVScrollbarClass_Update_Images_MH(void* object) {
    auto* self = static_cast<Scrollbar*>(object);
    Set_Rect(&self->Up, self->UpRect);
    Set_Rect(&self->Down, self->DownRect);
    U32 i = 0;
    if (self->Last - self->First != 0) do {
        Set_Rect(self->First + i, self->TrackRect); ++i;
    } while (static_cast<U64>(i) < static_cast<U64>(self->Last - self->First));
    Set_Rect(&self->Thumb, self->ThumbRect);
    // GUIGadgetVScrollbarClass slot 10, 0x1401ed700 (self, byte), residual RAX.
    const UP result = Slot<UP(*)(void*, std::uint8_t)>(self, 10)(self, self->Enabled);
    self->Dirty = 1;
    return result;
}
REIMPL_REPLACE(0x1401eca40, leaf::GUIGadgetVScrollbarClass_Update_Images_MH);

std::uint8_t LuaScriptWrapper_Load_MH(void* object, void* context, void* input) {
    auto* self = static_cast<ScriptWrapper*>(object);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t result = 1;
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 0: {
            // LuaScriptClass / RefCountClass slot 1, 0x1401f92c0.
            if (self->Script) { self->Script->Release(); self->Script = nullptr; }
            const bool success = reader->Read(&self->Script, 8, nullptr);
            if (self->Script) Add_Unique_Reference_Notification_BV(reinterpret_cast<U64>(&self->Script), 0x10, reinterpret_cast<U64>(self->Script), 0, 0);
            result &= static_cast<std::uint8_t>(success); break;
        }
        case 1: {
            U64 saved = 0;
            result &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
            foundation::register_saved_identity(saved, object ? reinterpret_cast<U64>(self->Identity) : 0);
            break;
        }
        default: result = 0; break;
        }
        reader->Close_Chunk();
    }
    self->Context = context;
    foundation::enqueue_completion_callback(reinterpret_cast<void*>(&leaf::Register_Lua_Wrapper_PS), object);
    return result;
}
REIMPL_REPLACE(0x140258820, leaf::LuaScriptWrapper_Load_MH);

void* AIGoalTargetPerceptionFunctionNodeClass_Get_Target_Name_MH(void* object, void* output) {
    auto* self = static_cast<FunctionNode*>(object);
    auto* result = static_cast<String*>(output);
    String temporary;
    String* source;
    if (self->Target) {
        // AITargetLocationClass slot 10: Location/TacticalUnit 0x140665690,
        // TacticalRegion 0x1407254b0, (self, String*) -> String*.
        source = self->Target->Get_Name(&temporary);
    } else {
        std::memcpy(temporary.Buffer, "GLOBAL", 6);
        temporary.Buffer[6] = 0; temporary.Size = 6; temporary.Capacity = 15;
        source = &temporary;
    }
    result->Pointer = nullptr; result->Size = 0; result->Capacity = 0;
    std::memcpy(result, source, sizeof(String));
    source->Size = 0; source->Capacity = 15; source->Buffer[0] = 0;
    game_stl::Tidy(&temporary);
    return output;
}
REIMPL_REPLACE(0x1404dd850, leaf::AIGoalTargetPerceptionFunctionNodeClass_Get_Target_Name_MH);

void* DebugTreeItem_Delete_MH(void* object, U32 flags) {
    auto* self = static_cast<DebugItem*>(object);
    reimpl::use_original_vtable(self, 0x1408a8a08);
    game_stl::Tidy(&self->Name);
    Tidy_Reference_Vector_MC(&self->Children);
    // DebugTreeItem parent (RefCountClass) slot 1, 0x1401f92c0.
    if (self->Parent) self->Parent->Release();
    reimpl::use_original_vtable(self, 0x1407ff8b8);
    if (flags & 1) game_stl::Game_Delete(self, 0x58);
    return object;
}
REIMPL_REPLACE(0x1405f5f40, leaf::DebugTreeItem_Delete_MH);

U32 AutoResolveClass_Reset_MH(void* object) {
    auto* self = static_cast<AutoResolve*>(object);
    if (self->Active) return 0x80670003;
    self->Value20 = 0; self->Value28 = 0; self->Value48 = 0; self->Value30 = 0;
    self->Active = 1; self->Flag3D = 0;
    self->FirstId = ~U64{0}; self->SecondId = ~U64{0}; self->FlagA = 0;
    self->Index40 = -1; self->Index34 = -1;
    // Reference-counted combat context, RefCountClass slot 1, 0x1401f92c0.
    if (self->Context) { self->Context->Release(); self->Context = nullptr; }
    self->Flag3E = 0;
    Reset_Owner_Handles(&self->Sides[0]); Reset_Owner_Handles(&self->Sides[1]);
    self->Index50 = -1; self->Value58 = 0;
    self->Frame = *engine::simulation::Synchronizer_Field<I32,0x0>(); self->Flag3C = 0;
    U32 index = (static_cast<U32>(self->HistoryIndex) + 1) & 0x80000007u;
    if (static_cast<I32>(index) < 0) index = ((index - 1) | 0xfffffff8u) + 1;
    self->HistoryIndex = static_cast<I32>(index);
    // Ring begins at +0x1f8; the copied pair is +8/+16 within each record.
    const auto base = static_cast<std::int64_t>(self->HistoryIndex) * 4;
    self->HistoryValues[base] = 0;
    self->HistoryValues[base + 2] = self->HistoryValues[base + 1];
    return 0;
}
REIMPL_REPLACE(0x14060cf30, leaf::AutoResolveClass_Reset_MH);

void* SimpleSpaceLocomotorBehaviorClass_Get_Angles_MH(void* object, void* output) {
    auto* self = static_cast<Locomotor*>(object);
    auto* result = static_cast<float*>(output);
    void* mode = game::Active_Game_Mode();
    // GameModeClass slot 71: land 0x1403b8080, space 0x1403b8070,
    // galactic/base 0x14017d070. All take self only and return a pointer.
    void* history = Slot<void*(*)(void*)>(mode, 71)(mode);
    if (history) {
        const I32 frame = *engine::simulation::Synchronizer_Field<I32,0x0>();
        const auto horizon = _mm_cvttss_si64(_mm_set_ss(self->Object->Type->PredictionFrames));
        float future[3] = {};
        if (leaf::Find_Triple_By_Id_KA_Entry(history, static_cast<I32>(self->Object->Id), static_cast<I32>(static_cast<U32>(horizon) + static_cast<U32>(frame)), future)) {
            float current[3] = {};
            if (leaf::Find_Triple_By_Id_KA_Entry(history, static_cast<I32>(self->Object->Id), frame, current)) {
                if (current[0] != future[0] || current[1] != future[1] || current[2] != future[2]) {
                    float angles[3]; Direction_To_Euler_BV(angles, current, future);
                    result[1] = angles[1]; result[2] = angles[2]; result[0] = self->Object->Angles[0];
                    return output;
                }
            }
        }
    }
    std::memcpy(result, self->Object->Angles, 12);
    return output;
}
REIMPL_REPLACE(0x140625460, leaf::SimpleSpaceLocomotorBehaviorClass_Get_Angles_MH);

std::uint8_t Load_State_Chunks_MH(void* object, void* input) {
    auto* self = static_cast<ChunkState*>(object);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t result = 1;
    while (reader->Open_Chunk()) {
        void* destination = nullptr;
        I32 bytes = 4;
        switch (reader->Cur_Chunk_Id()) {
        case 0: destination = &self->Value78; break;
        case 1: destination = &self->Value7C; break;
        case 2: destination = &self->Value80; break;
        case 5: destination = &self->Value84; break;
        case 6: destination = &self->Value88; break;
        case 7: destination = &self->ValueB4; break;
        case 8: destination = &self->ValueB8; break;
        case 9: destination = &self->FlagBC; bytes = 1; break;
        case 10: destination = &self->FlagBE; bytes = 1; break;
        case 11: destination = &self->FlagBD; bytes = 1; break;
        case 12: result &= static_cast<std::uint8_t>(reimpl::original<bool(*)(void*, void*)>(0x140681140)(input, self->Quad8C)); break;
        case 13: result &= static_cast<std::uint8_t>(reimpl::original<bool(*)(void*, void*)>(0x140681140)(input, self->Quad9C)); break;
        case 14: destination = &self->ValueB0; break;
        case 15: destination = &self->ValueAC; break;
        default: result = 0; break;
        }
        // Scalar read failures are deliberately ignored by the original.
        if (destination) reader->Read(destination, bytes, nullptr);
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x140680f90, leaf::Load_State_Chunks_MH);

bool IncomeStreamAbilityClass_Remove_MH(void* object, void* source, void* target) {
    if (!source || source != target) return false;
    Remove_Named_Object_Effect(object, source, target, 0);
    void* mode = game::Active_Game_Mode();
    if (!mode) return false;
    // GameModeClass slot 40, all four vtables use 0x140047940: self -> pointer.
    void* income = Slot<void*(*)(void*)>(mode, 40)(mode);
    if (!income) return false;
    game_stl::Vector<void*> entries;
    Collect_List_Entries_By_ID_CS(income, &entries, static_cast<AbilityTarget*>(source)->Id);
    bool removed = false;
    for (auto* entry = entries.First; entry != entries.Last; ++entry) {
        if (*entry) {
            if (removed) break;
            if (reimpl::original<bool(*)(void*, void*)>(0x1405378e0)(income, *entry) == 1) removed = true;
        }
    }
    if (entries.First) game_stl::Deallocate_Bytes(entries.First, entries.capacity() * 8);
    return removed;
}
REIMPL_REPLACE(0x140703be0, leaf::IncomeStreamAbilityClass_Remove_MH);

bool PoliticalControlProtectionAbilityClass_Remove_MH(void* object, void* source, void* target) {
    // PoliticalControlProtectionAbilityClass slot 5, 0x140709450:
    // forwards (self, source, target) to the predicate 0x14048e0c0.
    if (!Slot<bool(*)(void*, void*, void*)>(object, 5)(object, source, target)) return false;
    auto* planet = static_cast<Planet*>(static_cast<AbilityTarget*>(target)->Planet);
    if (!planet) return false;
    leaf_h::RecordKey temporary;
    auto* key = static_cast<leaf_h::RecordKey*>(Init_Object_Key_From_Name(object, &temporary, source, 0));
    I32 removed = 0;
    for (EffectNode* node = planet->Effects->Next; node != planet->Effects;) {
        const bool match = leaf_h::Record_Key_Equal(&node->Key, key);
        EffectNode* next = node->Next;
        if (match) {
            node->Prev->Next = next; node->Next->Prev = node->Prev;
            --planet->EffectCount;
            Clear_Object_Key_Record(&node->Key);
            game_stl::Game_Delete(node, 0x40); ++removed;
        }
        node = next;
    }
    Clear_Object_Key_Record(&temporary);
    Remove_Named_Object_Effect(object, source, target, 0);
    return removed > 0;
}
REIMPL_REPLACE(0x140709470, leaf::PoliticalControlProtectionAbilityClass_Remove_MH);

U32 ReduceProductionPriceAbilityClass_Update_MH(void* object, void* target, I32 skip_add, I32 skip_remove) {
    auto* self = static_cast<Ability*>(object);
    if (!target || !self->Enabled) return 0;
    std::uint8_t result = 0;
    // ReduceProductionPriceAbilityClass slots 31/30, 0x14070ab50/0x14070a340.
    // Both read self, source, target and return success in AL (residual RAX on some paths).
    using Change = UP(*)(void*, void*, void*);
    if (!skip_remove) result = static_cast<std::uint8_t>(Slot<Change>(object, 31)(object, target, target));
    if (!skip_add) result |= static_cast<std::uint8_t>(Slot<Change>(object, 30)(object, target, target));
    return result;
}
REIMPL_REPLACE(0x14070a990, leaf::ReduceProductionPriceAbilityClass_Update_MH);

U32 WeatherproofAbilityClass_Remove_MH(void* object, void* target, void* extra) {
    // WeatherproofAbilityClass slot 5, 0x1406eff20: reads rdx and r8.
    if (!Slot<bool(*)(void*, void*, void*)>(object, 5)(object, target, extra)) return 0;
    auto* owner = static_cast<WeatherOwner*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), static_cast<AbilityTarget*>(target)->OwnerIndex));
    if (!owner) return 0;
    auto remove = [&]() {
        leaf_h::RecordKey key;
        void* initialized = Init_Object_Key_From_Name(object, &key, target, 0);
        const auto result = reimpl::original<bool(*)(void*, const void*)>(0x1403a5920)(owner->Effects, initialized);
        Clear_Object_Key_Record(&key);
        return result;
    };
    if (static_cast<Ability*>(object)->AllAllies != 1) return remove();
    std::uint8_t result = 0;
    auto count = []() { return static_cast<I32>(*::players::Primary_Field<void**, 0x8>() - *::players::Primary_Field<void**>()); };
    for (I32 i = 0; i < count(); ++i) {
        auto* other = static_cast<WeatherOwner*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), i));
        if (other && Flag_Table_Is_Clear_For_Entry(owner, other) && other->Type->WeatherSensitive) result |= static_cast<std::uint8_t>(remove());
    }
    return result;
}
REIMPL_REPLACE(0x140711a00, leaf::WeatherproofAbilityClass_Remove_MH);

void* AIGoalTargetPerceptionNodeClass_Delete_MH(void* object, U32 flags) {
    auto* self = static_cast<GoalTargetNode*>(object);
    reimpl::use_original_vtable(self, 0x140879740);
    for (I32 i = 0; i < static_cast<I32>(self->Diagnostics.Last - self->Diagnostics.First); ++i) {
        void* child = self->Diagnostics.First[i];
        // AIDiagnosticsClass slot 0, scalar deleting destructor 0x1405f65a0.
        if (child) Slot<void*(*)(void*, U32)>(child, 0)(child, 1);
    }
    if (self->Diagnostics.First) game_stl::Free_Storage(&self->Diagnostics);
    reimpl::use_original_vtable(self, 0x1408736f8);
    if (flags & 1) game_stl::Game_Delete(self, 0x28);
    return object;
}
REIMPL_REPLACE(0x1404db090, leaf::AIGoalTargetPerceptionNodeClass_Delete_MH);

UP GalacticPerceptionSystemClass_Clear_MH(void* object) {
    const bool pending=engine::ai::Player_Restore::Pending(object);
    leaf_ds::AIPerceptionSystemClass_Clear_Entries(object);
    auto* self = static_cast<GalacticPerception*>(object);
    RefCountClass** end = self->Locations.Last;
    RefCountClass** entry = self->Locations.First;
    if (entry != end) {
        do {
            // PlanetAITargetLocationClass/RefCountClass slot 1, 0x1401f92c0.
            if (*entry) (*entry)->Release();
            ++entry;
        } while (entry != end);
        entry = self->Locations.First;
    }
    self->Locations.Last = entry;
    // Only the post-fixup callback acquires shared travel weights on load.
    if (pending) return 0;
    auto& users = engine::ai::Galactic_Perception_Shared().Users;
    users = static_cast<I32>(static_cast<U32>(users) - 1);
    if (users > 0) return static_cast<U32>(users);
    // Cached pointer bounds are reloaded only after a non-null element's destructor.
    auto clear = [](game_stl::Vector<void*>* vector) -> UP {
        void** begin = vector->First;
        void** last = vector->Last;
        UP count = static_cast<UP>(last - begin);
        if (count != 0) {
            U32 index = 0;
            do {
                void* item = begin[index];
                if (item) {
                    engine::ai::Destroy_Travel_Weights(item);
                    game_stl::Game_Delete(item, 0x88);
                    begin = vector->First; last = vector->Last;
                }
                ++index;
                count = static_cast<UP>(last - begin);
            } while (static_cast<UP>(index) < count);
        }
        vector->Last = begin;
        return count;
    };
    clear(&engine::ai::Galactic_Perception_Shared().Active);
    return clear(&engine::ai::Galactic_Perception_Shared().Inactive);
}
REIMPL_REPLACE(0x1404e4520, leaf::GalacticPerceptionSystemClass_Clear_MH);
} // namespace leaf
