#pragma once
#include "raster_font.hpp"
class TextureClass;
namespace engine::text {
struct Text_Record {
 TextureClass* Texture;TextureClass* Shadow;std::int32_t Width,Height;
 Raster_Font* Font;game_stl::WString Text;
 std::uint8_t Extra,Expand,Justify,Padding43;
 std::int32_t Target;float Spacing;std::int32_t Outline;
};
static_assert(sizeof(Text_Record)==0x50 && offsetof(Text_Record,Text)==0x20);
static_assert(offsetof(Text_Record,Extra)==0x40 && offsetof(Text_Record,Outline)==0x4c);
void Fill_Mask(void*,const std::uint8_t*,std::uint8_t*,std::int32_t);
void Alpha_Mask(void*,const std::uint8_t*,std::uint8_t*,std::int32_t,float);
void Expand_Mask(void*,const std::uint8_t*,void*,std::int32_t,float);
// Synchronous GPU rebuilding requires the bound renderer thread.
void Rebuild_Text_Textures(void*);
}
