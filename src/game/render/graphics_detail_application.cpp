#include "graphics_detail_application.hpp"
#include "render_features.hpp"
#include "hierarchy_model.hpp"
#include "particle_geometry.hpp"
#include "texture_loading.hpp"
#include "texture_quality.hpp"
#include "texture_policy.hpp"
namespace engine::graphics {
namespace {
float Detail_Fraction(float value) noexcept {
    // COMISS below/unordered selects+0; MINSS with1 otherwise retains-0.
    return value>=0.0f?(value<1.0f?value:1.0f):0.0f;
}
}
std::int32_t Apply_Graphics_Render_Options(const Graphics_Detail& detail) {
    Set_Stencil_Rendering(detail.Soft_Shadows);Set_Distortion_Rendering(detail.Heat);
    Set_Bloom_Rendering(detail.Bloom);Set_Hierarchy_Local_Lights(static_cast<std::uint8_t>(detail.Dynamic_Lighting));
    *Particle_Detail_Field()=Detail_Fraction(detail.Particles);
    Hierarchy_Options().Mesh_Detail=Detail_Fraction(detail.Mesh);
    const auto texture=Low_Memory_Mode()?2:detail.Texture;
    if(static_cast<std::int32_t>(Texture_Quality())!=texture)Set_Texture_Quality(texture);
    return texture;
}
}
