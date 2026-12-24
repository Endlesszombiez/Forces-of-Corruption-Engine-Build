#pragma once
#include "gadget.hpp"
#include "game/render/texture_rect.hpp"
#include "game/render/draw_text.hpp"
namespace engine::ui {
struct Checkbox {
    Gadget Base;std::uint8_t Checked,Padding99[7];
    graphics::Texture_Rect Image;graphics::Draw_Text Caption;
    std::uint32_t Selected[4],Normal[4];
};
static_assert(sizeof(Checkbox)==0x218 && offsetof(Checkbox,Checked)==0x98 && offsetof(Checkbox,Image)==0xa0 && offsetof(Checkbox,Caption)==0x130 && offsetof(Checkbox,Selected)==0x1f8);
void** Checkbox_Table();
void* Construct_Checkbox(void*);
void* Delete_Checkbox(void*,std::uint32_t);
void* Clone_Checkbox(void*);
void Rebuild_Checkbox(void*);
void Activate_Checkbox(void*);
void Set_Checkbox_Visible(void*,std::uint8_t);
void Set_Checkbox_Caption(void*,const void*);
void Handle_Checkbox_Event(void*,void*);
}
