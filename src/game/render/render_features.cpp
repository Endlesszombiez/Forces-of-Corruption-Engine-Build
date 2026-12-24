#include "game/render/terrain_overlay.hpp"
#include "render_features.hpp"
#include "postprocess_resources.hpp"
#include "primitive_effects.hpp"
#include "render_target.hpp"
#include "core/hook.hpp"
namespace engine::graphics {
namespace {std::uint8_t fog_of_war_rendering=1;}
std::uint32_t Fog_Of_War_Rendering()noexcept{return fog_of_war_rendering;}
void Set_Fog_Of_War_Rendering(std::uint8_t value)noexcept{fog_of_war_rendering=value;}
Render_Feature_State& Render_Features() noexcept {static Render_Feature_State state;return state;}
Terrain_Feature_State& Terrain_Features() noexcept {static Terrain_Feature_State state;return state;}
std::uint32_t Terrain_Rendering_Enabled() noexcept {return Terrain_Features().Ground;}
void Set_Terrain_Rendering_Enabled(std::uint8_t value) noexcept {Terrain_Features().Ground=value;}
void Refresh_Render_Resource_Gates() noexcept {
    auto& flags=Render_Features();const auto& resources=Postprocess().Resources;
    auto target=[](alD3dRenderTarget* p){return p&&p->Texture;};
    auto effect=[](Primitive_Effect kind){auto* p=Get_Primitive_Effect(kind);return p&&p->Technique;};
    if(!target(resources.Targets[0])){flags.Stencil=0;flags.Distortion=0;flags.Bloom=0;}
    if(!target(resources.Targets[1]))flags.Distortion=0;
    if(!effect(Primitive_Effect::Stencil_Darken_To_Alpha)||!effect(Primitive_Effect::Stencil_Darken_Blur))flags.Stencil=0;
    if(!effect(Primitive_Effect::Heat))flags.Distortion=0;
    if(!effect(Primitive_Effect::Bloom))flags.Bloom=0;
    if(!target(resources.Targets[3])||!target(resources.Targets[4]))flags.Bloom=0;
    if(!effect(Primitive_Effect::Scene_Heat))flags.Distortion=0;
}
void Set_Stencil_Rendering(std::uint8_t value) noexcept{Render_Features().Stencil=value;}
void Set_Distortion_Rendering(std::uint8_t value) noexcept{Render_Features().Distortion=value;}
void Set_Bloom_Rendering(std::uint8_t value) noexcept{Render_Features().Bloom=value;}
namespace {
std::uint32_t Get_Sort(){return Render_Features().Sort;}
std::uint32_t Get_Stencil(){return Render_Features().Stencil;}
std::uint32_t Get_Distortion(){return Render_Features().Distortion;}
std::uint32_t Get_Bypass(){return Render_Features().Bypass_Distortion;}
std::uint32_t Get_Bloom(){return Render_Features().Bloom;}
}
REIMPL_REPLACE(0x1401378a0,Terrain_Rendering_Enabled);
REIMPL_REPLACE(0x14013ebf0,Get_Sort);
REIMPL_REPLACE(0x14013ec40,Set_Stencil_Rendering);
REIMPL_REPLACE(0x14013ec50,Get_Stencil);
REIMPL_REPLACE(0x14013ec60,Set_Distortion_Rendering);
REIMPL_REPLACE(0x14013ec70,Get_Distortion);
REIMPL_REPLACE(0x14013ec90,Get_Bypass);
REIMPL_REPLACE(0x14013eca0,Set_Bloom_Rendering);
REIMPL_REPLACE(0x14013ecb0,Get_Bloom);
}

REIMPL_REPLACE(0x14013ecc0,engine::graphics::Set_Fog_Of_War_Rendering);
REIMPL_REPLACE(0x14013ecd0,engine::graphics::Fog_Of_War_Rendering);
