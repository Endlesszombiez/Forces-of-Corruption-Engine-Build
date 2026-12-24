#pragma once
#include "gadget.hpp"
#include "game/render/texture_rect.hpp"
namespace engine::ui {
struct Progressbar {Gadget Base;float Fraction;std::uint32_t Padding9c;graphics::Texture_Rect Left,Right;game_stl::Vector<graphics::Texture_Rect> Tiles;std::uint32_t Empty[4],Filled[4];std::uint8_t Visible,Padding1f9[7];};
static_assert(sizeof(Progressbar)==0x200 && offsetof(Progressbar,Left)==0xa0 && offsetof(Progressbar,Right)==0x130 && offsetof(Progressbar,Tiles)==0x1c0 && offsetof(Progressbar,Visible)==0x1f8);
void** Progressbar_Table();
void* Construct_Progressbar(void*);
void* Delete_Progressbar(void*,std::uint32_t);
void* Clone_Progressbar(void*);
void* Clear_Progressbar(void*);
void Rebuild_Progressbar(void*);
void Set_Progressbar_Visible(void*,std::uint8_t);
}
