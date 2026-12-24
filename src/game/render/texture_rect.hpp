#pragma once
#include "draw_primitive.hpp"
#include "game/statics/msvc_stl.hpp"
class TextureClass;
namespace engine::graphics {
struct Texture_Rect {
 Draw_Primitive Base;
 void** Reference_Vtable;std::uint32_t References;std::uint8_t Padding4c[4];
 game_stl::String Name;std::uint8_t Reload;std::uint8_t Padding71[7];
 TextureClass* Texture;float Left,Right,Top,Bottom;
};
static_assert(sizeof(Texture_Rect)==0x90 && offsetof(Texture_Rect,Reference_Vtable)==0x40);
static_assert(offsetof(Texture_Rect,Name)==0x50 && offsetof(Texture_Rect,Reload)==0x70);
static_assert(offsetof(Texture_Rect,Texture)==0x78 && offsetof(Texture_Rect,Left)==0x80);
// Shared native pixel-snapping geometry, without acquiring or releasing texture.
void Set_Texture_Rect_Geometry(void*,float,float,float,float);
void* Construct_Texture_Rect(void*);
void* Construct_Texture_Rect_Resource(void*,float,float,float,float,void*);
void* Construct_Texture_Rect_Name(void*,float,float,float,float,const char*);
void* Copy_Texture_Rect(void*,const void*);
void* Assign_Texture_Rect(void*,const void*);
bool Destroy_Texture_Rect(void*);
void* Delete_Texture_Rect(void*,std::uint32_t);
void* Delete_Texture_Rect_Reference(void*,std::uint32_t);
std::uintptr_t Reload_Texture_Rect(void*);
void Set_Texture_Rect_Name(void*,const void*);
// Retains incoming before releasing previous; leaves other rectangle state intact.
std::uintptr_t Set_Texture_Rect_Resource(void*,void*);
void Set_Texture_Rect_UV(void*,float,float,float,float);
void Set_Texture_Rect_Pixels(void*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t);
}
