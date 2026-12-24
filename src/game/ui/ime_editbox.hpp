#pragma once
#include "editbox.hpp"
#include "game/text/mutable_text.hpp"
#include "game/io/dynamic_vector.hpp"
namespace engine::ui {
struct IME_Editbox {
 Editbox Base;std::uint16_t Flags;std::uint8_t Composing,Padding293[5];text::Buffer Buffer;
 std::uint16_t Mode;std::uint8_t Padding2c2[2];std::uint32_t Cursor;std::uint8_t Dirty,Padding2c9[3];
 std::uint32_t Selection,FirstVisible;std::uint8_t Padding2d4[4];graphics::Draw_Primitive Primitives[4];
 DynamicVectorClass<void*> Draws,Texts,ExtraTexts;
};
static_assert(sizeof(IME_Editbox)==0x420 && offsetof(IME_Editbox,Buffer)==0x298 && offsetof(IME_Editbox,Cursor)==0x2c4);
static_assert(offsetof(IME_Editbox,Selection)==0x2cc && offsetof(IME_Editbox,Primitives)==0x2d8 && offsetof(IME_Editbox,Draws)==0x3d8);
void** IME_Editbox_Table();
void* Construct_IME_Editbox(void*);
void* Clone_IME_Editbox(void*);
void* Delete_IME_Editbox(void*,std::uint32_t);
void Release_IME_Editbox_Members(void*);
void Reattach_IME_Editbox(void*);
void Reserve_IME_Render_Publication(void* vector);
void Publish_IME_Render(void* vector,void* primitive);
}
