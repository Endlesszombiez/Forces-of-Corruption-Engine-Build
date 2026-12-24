#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstdint>
namespace engine::graphics {struct Texture_Rect;}
namespace engine::ui {
struct Control_Image {void* Object;graphics::Texture_Rect* Image;};
static_assert(sizeof(Control_Image)==0x10);
game_stl::Vector<Control_Image>& Control_Images();
std::int32_t& Current_UI_Dialog() noexcept;
std::uintptr_t Clear_Control_Images();
void Destroy_Control_Images();
int Initialize_Control_Images();
void Notify_Control_Images();
struct Control_Image_Layout {
 float X,Y,Width,Height;
 std::uint32_t Screen_Width,Screen_Height,Left,Top,Pixel_Width,Pixel_Height;
 float Color[4];void* Texture;
};
// Uses actual object eligibility/coordinates and native scene/rectangle services.
void Rebuild_Control_Image_Pairs(void* owner,const Control_Image_Layout&);
void Rebuild_Control_Images(void* owner,std::int32_t dialog,const char* control);
float* Query_Control_Extent(void* gui,float* output,std::int32_t dialog,const void* name);
}
