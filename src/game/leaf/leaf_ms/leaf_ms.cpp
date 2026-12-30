#include "game/render/draw_primitive_registry.hpp"
#include "game/gameobject/go_d/go_d.hpp"
namespace leaf_ds {void AIPerceptionSystemClass_Clear_Entries(void*);}
#include "game/modes/manager.hpp"
#include "game/render/draw_text.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/render/render_state.hpp"
#include "game/render/render_references.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/texture.hpp"
#include "game/render/device_state.hpp"
// Indirect-call recovery group ms. Names describe behavior where originals are unknown.
#include "game/leaf/leaf_a/float4_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/io/file_class.hpp"
#include <d3d9.h>
#include "game/render/frame_tape.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
template<class Fn> Fn Slot(void* object, std::size_t slot) {
    return (*reinterpret_cast<Fn* const*>(object))[slot];
}
// Terrain data: 140131980 stores the alD3dTerrainRender from 14013eb30 at +d8.
struct Terrain {
    std::uint8_t Unknown00[0x10];
    std::int32_t Width;
    std::int32_t Height;
    std::uint8_t Unknown18[0x84];
    float Scale;
    float InverseScale;
    std::uint8_t UnknownA4[0x34];
    void* Renderer;
};
static_assert(offsetof(Terrain, Width) == 0x10);
static_assert(offsetof(Terrain, Height) == 0x14);
static_assert(offsetof(Terrain, Scale) == 0x9c);
static_assert(offsetof(Terrain, InverseScale) == 0xa0);
static_assert(offsetof(Terrain, Renderer) == 0xd8);
// alD3dTexture2D: 14018d9f0 creates Native through D3DXCreateTextureFromFileInMemoryEx.
struct Texture2D {
    std::uint8_t Unknown00[0x78];
    IDirect3DTexture9* Native;
    std::uint8_t Locked;
    std::uint8_t Unknown81[7];
    D3DLOCKED_RECT Rectangle;
};
static_assert(offsetof(Texture2D, Native) == 0x78);
static_assert(offsetof(Texture2D, Locked) == 0x80);
static_assert(offsetof(Texture2D, Rectangle) == 0x88);
// alDrawPrimitive, RTTI 14081b9a0; primary reference count and intrusive membership.
struct Primitive {
    void* VTable;
    std::uint32_t References;
    std::uint8_t Unknown0C[4];
    void* MembershipVTable;
    void* Membership;
    std::uint32_t Kind;
    std::uint8_t Flag;
};
static_assert(offsetof(Primitive, VTable) == 0);
static_assert(offsetof(Primitive, References) == 8);
static_assert(offsetof(Primitive, MembershipVTable) == 0x10);
static_assert(offsetof(Primitive, Membership) == 0x18);
static_assert(offsetof(Primitive, Kind) == 0x20);
static_assert(offsetof(Primitive, Flag) == 0x24);
// DrawTextClass: 14025b070 stores a newly constructed TextureRectClass at +c0.
struct Text {
    std::uint8_t Unknown00[0xb0];
    float Color[4];
    void* Rectangle;
};
static_assert(offsetof(Text, Color) == 0xb0);
static_assert(offsetof(Text, Rectangle) == 0xc0);
// TextureClass, constructor 140271bb0 takes an alD3dTexture at +10.
struct Texture {
    void* VTable;
    std::uint8_t Unknown08[8];
    void* RenderTexture;
};
static_assert(offsetof(Texture, VTable) == 0);
static_assert(offsetof(Texture, RenderTexture) == 0x10);
// Float source used by 140692780, with optional evaluator at +80.
struct FloatSource {
    std::uint8_t Unknown00[0x60];
    void* Dynamic;
    std::uint8_t Unknown68[0x10];
    float Value;
    std::uint8_t Unknown7C[4];
    void* Evaluator;
};
static_assert(offsetof(FloatSource, Dynamic) == 0x60);
static_assert(offsetof(FloatSource, Value) == 0x78);
static_assert(offsetof(FloatSource, Evaluator) == 0x80);
struct AttackAbility {
    std::uint8_t Unknown00[0x190];
    std::int32_t OwnerId;
};
static_assert(offsetof(AttackAbility, OwnerId) == 0x190);
// Secondary SignalListenerClass this is primary+18. 140665530 constructs
// PlanetReachabilityClass (140663530) at primary+30; +28 is the GameObject.
struct TargetListener {
    std::uint8_t Unknown00[0x10];
    void* Object;
    void* Reachability;
};
static_assert(offsetof(TargetListener, Object) == 0x10);
static_assert(offsetof(TargetListener, Reachability) == 0x18);
struct UnitListener {
    std::uint8_t Unknown00[0x10];
    void* Object;
    std::uint32_t Mask;
    std::int32_t Index;
};
static_assert(offsetof(UnitListener, Object) == 0x10);
static_assert(offsetof(UnitListener, Index) == 0x1c);
// GameObjectClass signal-generator subobject used by 1407251f0/140665530.
struct SignalObject {
    std::uint8_t Unknown00[0x38];
    std::uint8_t SignalGenerator[1];
};
static_assert(offsetof(SignalObject, SignalGenerator) == 0x38);
// LandPerceptionSystemClass: 1406b8b40 and 1406b9b60 append
// TacticalUnitAITargetLocationClass objects from 140724c40 to this vector.
struct LandPerception {
    std::uint8_t Unknown00[0xe0];
    void** First;
    void** Last;
};
static_assert(offsetof(LandPerception, First) == 0xe0);
static_assert(offsetof(LandPerception, Last) == 0xe8);
// GameModeManagerClass global 140b153e0: mode stack used by the child-mode
// lookups in leaf_c/leaf_f and by 140287e70.
struct ModeManager {
    std::uint8_t Unknown00[0x18];
    std::uint32_t Kind;
    std::uint8_t Unknown1C[0x1c];
    void* Active;
    std::uint8_t Unknown40[8];
    void** Modes;
    std::int32_t Count;
};
static_assert(offsetof(ModeManager, Kind) == 0x18);
static_assert(offsetof(ModeManager, Active) == 0x38);
static_assert(offsetof(ModeManager, Modes) == 0x48);
static_assert(offsetof(ModeManager, Count) == 0x50);
// Engine runtime type chain returned by alD3dTexture slot 4.
using RuntimeType = engine::graphics::Texture_Runtime_Type;
static_assert(offsetof(RuntimeType, Base) == 8);
std::uint32_t Texture_Kind(void* object) {
    // alD3dTexture slot 6: alD3dTexture2D 14018d9d0 and Cube 140199300.
    return Slot<std::uint32_t (*)(void*)>(object, 6)(object);
}
}

namespace leaf {
std::uintptr_t Destroy_Array_Backwards_MS(void* first, std::uint64_t stride, std::uint64_t count, std::uintptr_t (*destroy)(void*)) {
    // All three callers (1401fb600, 1402c5b30, 140326200) pass 14001eaa0,
    // the string destructor: only RCX is read; no XMM return. Preserve last RAX.
    auto cursor = reinterpret_cast<std::uintptr_t>(first) + stride * count;
    std::uintptr_t result = 0;
    while (count != 0) {
        cursor -= stride;
        result = destroy(reinterpret_cast<void*>(cursor));
        --count;
    }
    return result;
}
REIMPL_REPLACE(0x14001f8b0, leaf::Destroy_Array_Backwards_MS);

std::uintptr_t Set_Terrain_Scale_MS(void* self, float scale) {
    auto* terrain = static_cast<Terrain*>(self);
    const bool has_renderer = terrain->Renderer != nullptr;
    const float inverse = (1.0f) / scale;
    terrain->Scale = scale;
    terrain->InverseScale = inverse;
    if (!has_renderer) return 0;
    Rebuild_Terrain_Normal_Indices_BY(self, 0, terrain->Width, 0, terrain->Height);
    // alD3dTerrainRender slot 5, 14018fad0: three byte flags; residual RAX.
    auto* renderer = terrain->Renderer;
    return Slot<std::uintptr_t (*)(void*, std::uint8_t, std::uint8_t, std::uint8_t)>(renderer, 5)(renderer, 1, 1, 1);
}
REIMPL_REPLACE(0x140132000, leaf::Set_Terrain_Scale_MS);

std::uintptr_t Terrain_Patch_Flag_MS(void* self, std::int32_t x, std::int32_t y) {
    return engine::graphics::Terrain_Patch_Visibility(static_cast<Terrain*>(self)->Renderer,x/31,y/31);
}
REIMPL_REPLACE(0x1401367b0, leaf::Terrain_Patch_Flag_MS);

std::uintptr_t Write_Texture_Pixel_Pointer_MS(void* self, std::uint32_t x, std::uint32_t y, const std::uint32_t* pixel) {
    if (!self) return 0;
    const auto kind = Texture_Kind(self);
    if (kind != 0) return kind;
    using Fn = std::uintptr_t (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    return std::bit_cast<Fn>(&Write_Locked_Pixel)(self, x, y, *pixel);
}
REIMPL_REPLACE(0x14013e430, leaf::Write_Texture_Pixel_Pointer_MS);

std::uintptr_t Write_Texture_Pixel_MS(void* self, std::uint32_t x, std::uint32_t y, std::uint32_t pixel) {
    if (!self) return 0;
    const auto kind = Texture_Kind(self);
    if (kind != 0) return kind;
    using Fn = std::uintptr_t (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    return std::bit_cast<Fn>(&Write_Locked_Pixel)(self, x, y, pixel);
}
REIMPL_REPLACE(0x14013e490, leaf::Write_Texture_Pixel_MS);

std::uintptr_t Read_Texture_Pixel_MS(void* self, std::uint32_t x, std::uint32_t y, std::uint32_t* pixel) {
    if (!self) return 0;
    const auto kind = Texture_Kind(self);
    if (kind != 0) return kind;
    using Fn = std::uintptr_t (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t*);
    return std::bit_cast<Fn>(&Read_Locked_Pixel)(self, x, y, pixel);
}
REIMPL_REPLACE(0x14013e560, leaf::Read_Texture_Pixel_MS);

std::uintptr_t Set_Render_State_MS(std::int32_t state, std::uint32_t value) { return engine::graphics::Set_Render_State(state,value); }
REIMPL_REPLACE(0x140177a30, leaf::Set_Render_State_MS);



std::uint32_t Lock_Texture_Level_Zero_MS(void* self, void** out, const RECT* rectangle) {
    auto* texture = static_cast<Texture2D*>(self);
    // Radar and minimap updates can modify a texture held by a submitted frame.
    engine::graphics::frames::Barrier("display_texture_update");
    // IDirect3DTexture9 slot 19: LockRect, established by 14018d9f0.
    if (texture->Native->LockRect(0, &texture->Rectangle, rectangle, 0) == 0) {
        namespace frames=engine::graphics::frames;
        frames::display_updates.Begin(texture->Native);
        if (frames::body_frames && frames::Native_Device())
            frames::pending_display.Add(texture->Native,rectangle ? frames::Display_Layer::Unknown :
                frames::Display_Writer::Kind(self));
        texture->Locked = 1;
        if (out) *out = &texture->Rectangle;
    }
    return texture->Locked;
}
REIMPL_REPLACE(0x14018dcc0, leaf::Lock_Texture_Level_Zero_MS);

void* Construct_Draw_Primitive_MS(void* self, std::uint32_t kind) {return engine::graphics::Construct_Draw_Primitive_3D(self,kind);}
REIMPL_REPLACE(0x140195430, leaf::Construct_Draw_Primitive_MS);

std::uintptr_t DrawText_Set_Current_Color_MS(void* self, const float* color) {
    engine::graphics::Set_Draw_Text_Bottom_Color(self,color);return reinterpret_cast<std::uintptr_t>(self);
}
REIMPL_REPLACE(0x14025bb60, leaf::DrawText_Set_Current_Color_MS);


void* Create_Planet_Perceptual_Evaluator_MS(void* owner) {
    void* memory = reimpl::call<void*>(0x140769c58, std::uint64_t{0xe8});
    if (!memory) return nullptr;
    void* evaluator = reimpl::original<void* (*)(void*, void*)>(0x140659cf0)(memory, owner);
    if (!evaluator) return nullptr;
    // PlanetPerceptualEvaluatorClass primary slot 8, 14065f7b0: only this.
    Slot<std::uintptr_t (*)(void*)>(evaluator, 8)(evaluator);
    return evaluator;
}
REIMPL_REPLACE(0x14065a8b0, leaf::Create_Planet_Perceptual_Evaluator_MS);

float Get_Mode_Gated_Float_MS(void* self) {
    void* mode = *engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 30: Land/Space 14017dc70, Galactic 14013b7d0; AL.
    if (Slot<bool (*)(void*)>(mode, 30)(mode)) return 0.0f;
    auto* source = static_cast<FloatSource*>(self);
    if (source->Dynamic) return Get_Float_2c_From_Helper(source->Evaluator, self);
    return source->Value;
}
REIMPL_REPLACE(0x140692780, leaf::Get_Mode_Gated_Float_MS);

bool GenericAttackAbility_Matches_Owner_MS(void* self, void* object) {
    if (!object) return false;
    void* mode = *engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 28: Galactic 14017d070, Land 14018ceb0, Space 14018cec0.
    if (Slot<std::uint32_t (*)(void*)>(mode, 28)(mode) != 1) return false;
    const auto id = ::gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object));
    return id == static_cast<AttackAbility*>(self)->OwnerId;
}
REIMPL_REPLACE(0x140700340, leaf::GenericAttackAbility_Matches_Owner_MS);
std::uintptr_t PlanetAITargetLocation_Disconnect_MS(void* self) {
    auto* listener = static_cast<TargetListener*>(self);
    void* object = listener->Object;
    std::uintptr_t result = 0;
    if (object) {
        void* generator = statics::Signal_Generator();
        result = Find_Dword_Key_Or_Return_Self_JZ(generator, static_cast<SignalObject*>(object)->SignalGenerator, self, 0);
        listener->Object = nullptr;
    }
    if (listener->Reachability) {
        // PlanetReachabilityClass slot 1, 1401f92c0: Release, no flags.
        result = Slot<std::uint32_t (*)(void*)>(listener->Reachability, 1)(listener->Reachability);
        listener->Reachability = nullptr;
    }
    return result;
}
REIMPL_REPLACE(0x140665d20, leaf::PlanetAITargetLocation_Disconnect_MS);

std::uintptr_t TacticalUnitAITargetLocation_Disconnect_MS(void* self) {
    auto* listener = static_cast<UnitListener*>(self);
    void* object = listener->Object;
    if (!object) return 0;
    void* generator = statics::Signal_Generator();
    auto result = Find_Dword_Key_Or_Return_Self_JZ(generator, static_cast<SignalObject*>(object)->SignalGenerator, self, 0x10);
    listener->Index = -1;
    object = listener->Object;
    if (object) {
        // GameObjectClass primary slot 1, 140340890 -> 1401f92c0: Release.
        result = Slot<std::uint32_t (*)(void*)>(object, 1)(object);
        listener->Object = nullptr;
    }
    return result;
}
REIMPL_REPLACE(0x140725040, leaf::TacticalUnitAITargetLocation_Disconnect_MS);

std::uintptr_t LandPerceptionSystem_Clear_Targets_MS(void* self) {
    auto* system = static_cast<LandPerception*>(self);
    void** cursor = system->First;
    void** end = system->Last;
    if (cursor != end) {
        do {
            if (*cursor) {
                // TacticalUnitAITargetLocationClass slot 1, 1401f92c0: Release.
                Slot<std::uint32_t (*)(void*)>(*cursor, 1)(*cursor);
            }
            ++cursor;
        } while (cursor != end);
        cursor = system->First;
    }
    system->Last = cursor;
    leaf_ds::AIPerceptionSystemClass_Clear_Entries(self);
    // The original void clear left residual RAX; normalize that undefined value.
    return 0;
}
REIMPL_REPLACE(0x1406b99b0, leaf::LandPerceptionSystem_Clear_Targets_MS);

bool ModeManager_Has_Galactic_Parent_MS(void* self) {
    auto* manager = static_cast<ModeManager*>(self);
    const auto count = manager->Count;
    if (count == 0 || !manager->Active) return false;
    const auto kind = manager->Kind;
    if (((kind - 1u) & 0xfffffffcu) == 0 && kind != 3) return false;
    void* mode = manager->Modes[static_cast<std::int64_t>(count) - 1];
    // GameModeClass slot 28: 14017d070/14018ceb0/14018cec0; no extra args.
    return Slot<std::uint32_t (*)(void*)>(mode, 28)(mode) == 0;
}
REIMPL_REPLACE(0x14028b010, leaf::ModeManager_Has_Galactic_Parent_MS);


std::uintptr_t Set_Cube_Texture_If_Compatible_MS(void* texture) {
    return engine::graphics::Set_Sky_Cube_If_Compatible(texture);
}


}
