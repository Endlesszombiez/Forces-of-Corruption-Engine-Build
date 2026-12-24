#pragma once
#include "gadget.hpp"
#include "game/render/texture_rect.hpp"
namespace engine::ui {
struct Vertical_Scrollbar {
    Gadget Base;float Fraction;std::uint8_t Active,Padding9d[3];void* Target;std::uint8_t UpdatingTarget,Paddinga9[7];
    game_stl::Vector<graphics::Texture_Rect> Tiles;graphics::Texture_Rect Thumb,Top,Bottom;
    std::uint32_t Pixels[12][4];float Track[4],TopHit[4],BottomHit[4];std::uint8_t Hover,Padding369[3];std::int32_t Repeat;
};
static_assert(sizeof(Vertical_Scrollbar)==0x370 && offsetof(Vertical_Scrollbar,Tiles)==0xb0 && offsetof(Vertical_Scrollbar,Thumb)==0xc8);
static_assert(offsetof(Vertical_Scrollbar,Top)==0x158 && offsetof(Vertical_Scrollbar,Bottom)==0x1e8 && offsetof(Vertical_Scrollbar,Pixels)==0x278);
static_assert(offsetof(Vertical_Scrollbar,Track)==0x338 && offsetof(Vertical_Scrollbar,Repeat)==0x36c);
void** Vertical_Scrollbar_Table();
void* Construct_Vertical_Scrollbar(void*);
void* Delete_Vertical_Scrollbar(void*,std::uint32_t);
void* Clone_Vertical_Scrollbar(void*);
void* Reset_Vertical_Scrollbar(void*);
void Rebuild_Vertical_Scrollbar(void*);
float Vertical_Scrollbar_Thumb_Y(void*);
}
