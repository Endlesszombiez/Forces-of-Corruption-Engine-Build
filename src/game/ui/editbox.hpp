#pragma once
#include "gadget.hpp"
#include "dialog_storage.hpp"
#include "game/render/draw_text.hpp"
namespace engine::ui {
struct Editbox {
    Gadget Base;Dialog_Style Style;game_stl::WString Text;std::uint8_t Padding110[4];std::int32_t Cursor;
    std::uint8_t Blink,Padding119[3];std::int32_t BlinkFrame,Maximum;float TextHeight;
    std::uint8_t UndefinedKey,Flag129,Flag12a,AllowScroll,Filename,Padding12d[3];
    std::int32_t FirstVisible,LastVisible;std::uint8_t Password,Padding139[7];game_stl::WString Display;
    game_stl::Vector<graphics::Texture_Rect> Tiles;graphics::Draw_Text Renderer;graphics::Draw_Primitive Caret;
    float MarginX,MarginY;std::int32_t Alignment;std::uint8_t Padding28c[4];
};
static_assert(sizeof(Editbox)==0x290 && offsetof(Editbox,Style)==0x98 && offsetof(Editbox,Text)==0xf0);
static_assert(offsetof(Editbox,Cursor)==0x114 && offsetof(Editbox,Maximum)==0x120 && offsetof(Editbox,FirstVisible)==0x130);
static_assert(offsetof(Editbox,Display)==0x140 && offsetof(Editbox,Tiles)==0x160 && offsetof(Editbox,Renderer)==0x178 && offsetof(Editbox,Caret)==0x240 && offsetof(Editbox,Alignment)==0x288);
float& Edit_Caret_Width();
void Initialize_Edit_Caret_Width();
void** Editbox_Table();
void* Construct_Editbox(void*);
void* Delete_Editbox(void*,std::uint32_t);
void* Clone_Editbox(void*);
void* Reset_Editbox(void*);
void Rebuild_Editbox(void*);
void Layout_Editbox_Text(void*);
void* Prepare_Edit_Display(void*,void*);
void Fit_Edit_Text(void*,void*);
void Refresh_Edit_Caret(void*);
bool Insert_Edit_Character(void*,char);
void Set_Editbox_Text(void*,void*);
}
