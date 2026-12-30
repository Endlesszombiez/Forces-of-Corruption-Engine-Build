#pragma once
#include <cstdint>
namespace engine::graphics {
namespace opaque { struct Work; }
void Render_Queued_Passes(void* context,std::uint32_t passes,int shader_level,opaque::Work& groups);
void Render_Queued_Passes(void* context,std::uint32_t passes,int(*shader_level)(),opaque::Work& groups);
// Supply the initialized shader setting. The legacy settings owner is separate;
// this renderer neither reads executable storage nor guesses that setting.
void Render_Queued_Passes(void* context,std::uint32_t passes,int shader_level);
// Legacy adapter samples its live settings after geometry fill and lighting setup.
void Render_Queued_Passes(void* context,std::uint32_t passes,int(*shader_level)());
void Render_And_Clear_Queued_Passes(void* context,int shader_level);
void Draw_Scene_Background(int shader_level);
}
