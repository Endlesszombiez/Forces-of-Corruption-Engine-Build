#pragma once
#include "draw_primitive.hpp"
namespace engine::graphics {
struct Fill_Rect {
 Draw_Primitive Base;
 void** Reference_Vtable;std::uint32_t References;std::uint8_t Padding4c[4];
};
static_assert(sizeof(Fill_Rect)==0x50 && offsetof(Fill_Rect,Reference_Vtable)==0x40);
static_assert(offsetof(Fill_Rect,References)==0x48);
void* Construct_Fill_Rect(void*,float,float,float,float,const void*);
bool Destroy_Fill_Rect(void*);
void* Delete_Fill_Rect(void*,std::uint32_t);
void* Delete_Fill_Rect_Reference(void*,std::uint32_t);
// Bind the complete DrawRect primary and +40 reference interfaces.
void Bind_Draw_Rect(void*);
// Geometry changes bypass the base render-pass guard. Return the saved table,
// the residual RAX in the shipped bare-RET refresh contract.
std::uintptr_t Set_Fill_Rect_Position(void*,float,float);
std::uintptr_t Translate_Fill_Rect(void*,float,float);
std::uintptr_t Set_Fill_Rect_Extent(void*,float,float);
}
