#pragma once
#include "gadget.hpp"
#include "named_control.hpp"
#include "dialog_storage.hpp"
#include "game/render/draw_text.hpp"
#include "game/gui/resource_script.hpp"
namespace engine::ui
{
struct Custom_Image
{
    Gadget Base;
    graphics::Texture_Rect Center;
    float Color[4];
    game_stl::Vector<graphics::Texture_Rect> Borders;
    graphics::Texture_Rect Background;
    graphics::Draw_Text Caption;
    std::uint8_t BackgroundActive, ScrollingEnabled, Padding2aa[6];
    game_stl::String ImageName;
    game_stl::WString ImageText;
};
static_assert(sizeof(Custom_Image) == 0x2f0 && offsetof(Custom_Image, Center) == 0x98);
static_assert(offsetof(Custom_Image, Borders) == 0x138 &&
              offsetof(Custom_Image, Background) == 0x150);
static_assert(offsetof(Custom_Image, Caption) == 0x1e0 &&
              offsetof(Custom_Image, ImageName) == 0x2b0);
static_assert(offsetof(Custom_Image, ImageText) == 0x2d0);
void **Custom_Image_Table();
void *Construct_Custom_Image(void *);
void Destroy_Custom_Image(void *);
void *Delete_Custom_Image(void *, std::uint32_t);
void *Clone_Custom_Image(void *);
void *Clear_Custom_Image(void *);
void Rebuild_Custom_Image(void *);
void Set_Custom_Image(void *, void *texture, const float *, std::uint32_t blend,
                      std::uint8_t borders);
void Select_Custom_Image(void *, const void *name, const float *, std::uint32_t blend,
                         std::uint8_t borders);
void Set_Custom_Image_Caption(void *, const void *);
void Set_Custom_Image_Name(void *, const void *);
void Set_Custom_Image_Opacity(void *, float);
void Set_Custom_Image_Visible(void *, std::uint8_t);
void Apply_Custom_Image_Color(void *);
void Shade_Custom_Image(void *);
void Clear_Custom_Image_Tint(void *);
void Clear_Custom_Image_Border_Color(void *);
void Restore_Custom_Image_Border_Color(void *);
void Show_Custom_Image_Background(void *);
void Hide_Custom_Image_Background(void *);
void Update_Custom_Image(void *, void *mouse);
void Handle_Custom_Image_Event(void *, const void *);
void Parse_Custom_Image_Control(Dialog &, gui::script::Token_Node *&,
                                gui::script::Token_Node *end = nullptr);
} // namespace engine::ui

namespace engine::ui
{
template <void (*Action)(void *)>
void Custom_Image_Action(void *manager, std::int32_t id, const std::string *name)
{
    if (auto *control = Find_Named_Control(manager, id, name))
        Action(control);
}
template <void (*Action)(void *, const void *)>
void Custom_Image_Pointer_Action(void *manager, std::int32_t id, const std::string *name,
                                 void *value)
{
    if (auto *control = Find_Named_Control(manager, id, name))
        Action(control, value);
}
} // namespace engine::ui
