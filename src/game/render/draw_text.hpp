#pragma once
#include "draw_primitive.hpp"
#include "game/text/text_record.hpp"
namespace engine::graphics {
struct Texture_Rect;
struct Draw_Text {
 Draw_Primitive Base;void** Reference_Vtable;std::uint32_t References;std::uint8_t Padding4c[4];
 text::Text_Record Record;float Top_Color[4],Bottom_Color[4];Texture_Rect* Shadow;
};
static_assert(sizeof(Draw_Text)==0xc8 && offsetof(Draw_Text,Record)==0x50);
static_assert(offsetof(Draw_Text,Top_Color)==0xa0 && offsetof(Draw_Text,Shadow)==0xc0);
void* Construct_Draw_Text(void*);
void* Construct_Draw_Text_Positioned(void*,const void*,float,float,const float*,void*,std::uint8_t,std::uint8_t);
void* Copy_Draw_Text(void*,const void*);
void* Assign_Draw_Text(void*,const void*);
void* Clone_Draw_Text(void*);
bool Destroy_Draw_Text(void*);
void* Delete_Draw_Text(void*,std::uint32_t);
void* Delete_Draw_Text_Reference(void*,std::uint32_t);
void Set_Draw_Text(void*,const void*,void*,std::uint8_t,std::uint8_t);
void Set_Draw_Text_Position(void*,float,float);
void Offset_Draw_Text_Position(void*,float,float);
void Set_Draw_Text_Extent(void*,float,float);
void Set_Draw_Text_Color(void*,const void*);
void Set_Draw_Text_Top_Color(void*,const void*);
void Set_Draw_Text_Bottom_Color(void*,const float*);
void Set_Draw_Text_Opacity(void*,float);
float Draw_Text_Width(void*);
float Draw_Text_Height(void*);
float* Draw_Text_UV(void*,std::uint32_t*,float*,std::uint32_t*,float*);
std::uintptr_t Draw_Text_Edges(void*,float*,float*,float*,float*);
// Identifies the owned base DrawText table before inspecting the native record.
// Empty native labels have no glyph quad even when queued through the base API.
// Derived owners share resource retargeting while supplying their own prepare.
void Refresh_Draw_Text_Child(void*);
bool Empty_Draw_Text(const Draw_Primitive*);
bool Queue_Draw_Text(void*);
}
