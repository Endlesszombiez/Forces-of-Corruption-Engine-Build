#pragma once
#include <cstdint>
#include <cstddef>
namespace engine::graphics {
// Recovered alScene render-setting fields; this view borrows a full scene.
struct Scene_Render_Settings_View {
 std::byte Prefix[0x1e4];float Background[3],Fog_Start,Fog_End,Fog_Color[3];std::uint8_t Fog_Enabled;
};
struct Scene_Color_State {float Background[3]{.5f,.5f,.5f},Fog[3]{1,1,1};std::uint32_t Packed_Background=0;};
Scene_Color_State& Scene_Colors() noexcept;
// Packed background (original a70050) is distinct from frame clear color.
std::uint32_t Packed_Scene_Background() noexcept;
void Store_Scene_Background(const float*);
void Get_Scene_Background(float*) noexcept;
std::uintptr_t Set_Scene_Fog_Color(const float*);
void Get_Scene_Fog_Color(float*) noexcept;
std::int32_t Set_Scene_Fog_Range(float,float);
void Get_Scene_Fog_Range(float*,float*) noexcept;
void Apply_Scene_Render_Settings(void*);
}
