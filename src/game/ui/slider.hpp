#pragma once
#include "gadget.hpp"
#include "game/render/texture_rect.hpp"
namespace engine::ui {
struct Slider_Rect {float X,Y,Width,Height;};
struct Slider_Pixels {std::uint32_t X,Y,Width,Height;};
struct Slider {
    Gadget Base;std::uint8_t Mode,Padding99[3];float Progress,Steps;
    std::uint8_t Hover,Paddinga5[3];std::int32_t Repeat;std::uint8_t LeftHot,RightHot,Paddingae[2];
    Slider_Rect Track,LeftHit,RightHit;game_stl::Vector<graphics::Texture_Rect> Tiles;
    graphics::Texture_Rect Thumb,Right,Left,Top,Bottom;
    Slider_Pixels RightNormal,RightHover,RightPressed,LeftNormal,LeftHover,LeftPressed;
    Slider_Pixels TopNormal,TopHover,TopPressed,BottomNormal,BottomHover,BottomPressed,Middle,ThumbPixels,Disabled[4];
    Slider_Rect TopHit,BottomHit;
};
static_assert(sizeof(Slider)==0x508 && offsetof(Slider,Mode)==0x98 && offsetof(Slider,Progress)==0x9c);
static_assert(offsetof(Slider,Repeat)==0xa8 && offsetof(Slider,Track)==0xb0 && offsetof(Slider,Tiles)==0xe0);
static_assert(offsetof(Slider,Thumb)==0xf8 && offsetof(Slider,Right)==0x188 && offsetof(Slider,Left)==0x218);
static_assert(offsetof(Slider,Top)==0x2a8 && offsetof(Slider,Bottom)==0x338 && offsetof(Slider,RightNormal)==0x3c8);
static_assert(offsetof(Slider,Middle)==0x488 && offsetof(Slider,TopHit)==0x4e8 && offsetof(Slider,BottomHit)==0x4f8);
void** Slider_Table();
void* Construct_Slider(void*);
void* Reset_Slider(void*);
void* Delete_Slider(void*,std::uint32_t);
void* Clone_Slider(void*);
void Rebuild_Slider(void*);
}
