#pragma once
#include "gadget.hpp"
#include "game/render/texture_rect.hpp"
#include "game/render/draw_text.hpp"
namespace engine::ui
{
struct Pushbutton
{
    Gadget Base;
    std::int32_t Alignment;
    std::uint8_t Padding9c[4];
    graphics::Texture_Rect Strips[3];  // left, middle, right
    std::uint32_t Rectangles[3][4][4]; // strip, normal/hover/pressed/disabled, xywh
    TextureClass *Images[4];
    graphics::Draw_Text Caption;
    float Foreground[4], Background[4], TextX, TextY;
};
static_assert(sizeof(Pushbutton) == 0x420 && offsetof(Pushbutton, Strips) == 0xa0);
static_assert(offsetof(Pushbutton, Rectangles) == 0x250 && offsetof(Pushbutton, Images) == 0x310);
static_assert(offsetof(Pushbutton, Caption) == 0x330 && offsetof(Pushbutton, Foreground) == 0x3f8);
static_assert(offsetof(Pushbutton, Background) == 0x408 && offsetof(Pushbutton, TextX) == 0x418);
// Startup binds the real named-audio path. Native hosts supply their audio service.
// Controls and this service are accessed on the UI/render thread.
using Button_Sound_Service = void (*)(const game_stl::String &, std::uint32_t);
Button_Sound_Service &Pushbutton_Sound_Service() noexcept;
void **Pushbutton_Table();
void *Construct_Pushbutton(void *);
void Destroy_Pushbutton(void *);
void *Delete_Pushbutton(void *, std::uint32_t);
void *Clone_Pushbutton(void *);
void *Clear_Pushbutton(void *);
void Rebuild_Pushbutton(void *);
void Set_Pushbutton_Caption(void *, const void *);
void Set_Pushbutton_Opacity(void *, float);
void Set_Pushbutton_Render_Enabled(void *, std::uint8_t);
void Activate_Pushbutton(void *);
void Deactivate_Pushbutton(void *);
void Handle_Pushbutton_Event(void *, const std::int32_t *);
} // namespace engine::ui
