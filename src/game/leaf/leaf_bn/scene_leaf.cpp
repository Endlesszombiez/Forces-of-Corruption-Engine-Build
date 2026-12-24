#include "game/render/scene_frame.hpp"
#include "game/render/terrain_track.hpp"
#include "game/render/mesh_support.hpp"
#include "game/render/render_features.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"

namespace {
// Original field and method names are unknown. Partial layouts only.
struct RenderFlags {
    std::uint8_t Unknown00[0x14];
    std::uint32_t Flags;
    std::uint8_t Unknown18[8];
    std::uint8_t AllowsSpecialPass;
};
static_assert(offsetof(RenderFlags, Flags) == 0x14);
static_assert(offsetof(RenderFlags, AllowsSpecialPass) == 0x20);
struct SceneClock {
    std::uint8_t Unknown00[0x2e0];
    float Time;
};
static_assert(offsetof(SceneClock, Time) == 0x2e0);
struct alTerrainDecal {
    std::uint8_t Unknown00[0x20];
    SceneClock* Scene;
    std::uint8_t Unknown28[0xbc];
    std::uint8_t Expired;
    std::uint8_t UnknownE5[0x63];
    float StartTime;
    float Age;
    float Lifetime;
};
static_assert(offsetof(alTerrainDecal, Scene) == 0x20);
static_assert(offsetof(alTerrainDecal, Expired) == 0xe4);
static_assert(offsetof(alTerrainDecal, StartTime) == 0x148);
static_assert(offsetof(alTerrainDecal, Age) == 0x14c);
static_assert(offsetof(alTerrainDecal, Lifetime) == 0x150);
struct SceneRenderable {
    std::uint8_t Unknown00[0xf0];
    SceneClock* Scene;
    float SceneBindTime;
};
static_assert(offsetof(SceneRenderable, Scene) == 0xf0);
static_assert(offsetof(SceneRenderable, SceneBindTime) == 0xf8);
struct alParticlesConstants {
    std::uint8_t Unknown00[0x1108];
    void* FirstLinkedDefinition;
    void* SecondLinkedDefinition;
};
static_assert(offsetof(alParticlesConstants, FirstLinkedDefinition) == 0x1108);
static_assert(offsetof(alParticlesConstants, SecondLinkedDefinition) == 0x1110);
struct alParticles {
    std::uint8_t Unknown00[0x118];
    alParticlesConstants* Constants;
};
static_assert(offsetof(alParticles, Constants) == 0x118);
struct ParticleCollection {
    std::uint8_t Unknown00[0xd0];
    void** Particles;
    std::uint8_t UnknownD8[0x10];
    std::int32_t CurrentIndex;
};
static_assert(offsetof(ParticleCollection, Particles) == 0xd0);
static_assert(offsetof(ParticleCollection, CurrentIndex) == 0xe8);
} // namespace

namespace leaf {
// Original name unknown. The marker pointer is writable, and is read again
// after strstr just as in the original (the current value is normally "_ALT").
std::int32_t Parse_Alternate_Suffix(const char* text) { return engine::graphics::Parse_Mesh_Alternate(text); }

void Set_Render_Flags(void* self,std::uint32_t flags){engine::graphics::Set_Render_Context_Flags(self,flags);}
REIMPL_REPLACE(0x140149a90, Set_Render_Flags);

void Update_Terrain_Decal_Age(void* self) {
    auto* decal = static_cast<alTerrainDecal*>(self);
    const float lifetime = decal->Lifetime;
    const float age = decal->Scene->Time - decal->StartTime;
    decal->Age = age;
    if (lifetime > 0.0f && age > lifetime) decal->Expired = 1;
}
REIMPL_REPLACE(0x140152650, Update_Terrain_Decal_Age);

void Set_Renderable_Scene(void* self, void* scene) {engine::graphics::Set_Terrain_Track_Source(*static_cast<engine::graphics::Terrain_Spline*>(self),scene);}
REIMPL_REPLACE(0x140153f20, Set_Renderable_Scene);


void* Get_Current_Particles(void* self) {
    auto* collection = static_cast<ParticleCollection*>(self);
    if (collection->CurrentIndex < 0) return nullptr;
    return collection->Particles[collection->CurrentIndex];
}
REIMPL_REPLACE(0x140172d30, Get_Current_Particles);
} // namespace leaf
