#pragma once
#include "gadget.hpp"
#include "game/render/texture_rect.hpp"
#include "game/render/draw_text.hpp"
namespace engine::ui {
struct Radio {
    Gadget Base;std::uint8_t Selected,Padding99[3];std::uint32_t Group;std::uint8_t Centered,Paddinga1[7];
    graphics::Texture_Rect Image;graphics::Draw_Text Caption;
    std::uint32_t SelectedPixels[4],Normal[4],Disabled[4],Hover[4];
};
static_assert(sizeof(Radio)==0x240 && offsetof(Radio,Group)==0x9c && offsetof(Radio,Centered)==0xa0);
static_assert(offsetof(Radio,Image)==0xa8 && offsetof(Radio,Caption)==0x138 && offsetof(Radio,SelectedPixels)==0x200);
// Former shared static ratio140a7bb48 and its initialization adapter.
float& Radio_Caption_Gap();
void Initialize_Radio_Caption_Gap();
void** Radio_Table();
void* Construct_Radio(void*);
void* Delete_Radio(void*,std::uint32_t);
void* Clone_Radio(void*);
void Reset_Radio(void*);
void Rebuild_Radio(void*);
void Activate_Radio(void*);
void Deactivate_Radio(void*);
void Set_Radio_Visible(void*,std::uint8_t);
void Set_Radio_Caption(void*,const void*);
void Handle_Radio_Event(void*,const void*);
}
