#pragma once
#include "gadget.hpp"
#include "game/render/draw_text.hpp"
#include "game/render/texture_rect.hpp"
namespace engine::ui {
struct Combobox {
    Gadget Base;game_stl::WString Caption;float Color[4],Shadow[4];std::int32_t Selected;std::uint32_t Paddingdc;
    void* Child;std::uint8_t Open,Paddinge9[7];graphics::Texture_Rect Left,Middle,Arrow;
    std::uint32_t Normal[4],Pressed[4],Hover[4];graphics::Draw_Text Renderer;
    std::uint8_t Hovered,AlignLeft,Padding39a[2];float TextWidth,Zero,ArrowWidth,ArrowHeight,Margin,Extra;
};
static_assert(sizeof(Combobox)==0x3b8 && offsetof(Combobox,Caption)==0x98 && offsetof(Combobox,Child)==0xe0);
static_assert(offsetof(Combobox,Left)==0xf0 && offsetof(Combobox,Middle)==0x180 && offsetof(Combobox,Arrow)==0x210);
static_assert(offsetof(Combobox,Normal)==0x2a0 && offsetof(Combobox,Pressed)==0x2b0 && offsetof(Combobox,Hover)==0x2c0);
static_assert(offsetof(Combobox,Renderer)==0x2d0 && offsetof(Combobox,Hovered)==0x398 && offsetof(Combobox,Margin)==0x3ac);
void** Combobox_Table();
void* Construct_Combobox(void*);
void* Delete_Combobox(void*,std::uint32_t);
void* Clone_Combobox(void*);
void Reset_Combobox(void*);
void Rebuild_Combobox(void*);
void Attach_Combobox(void*,void*);
void Layout_Combobox_Text(void*);
}
