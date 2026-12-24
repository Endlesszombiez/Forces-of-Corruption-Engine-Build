#pragma once
#include "game/io/dynamic_vector.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
namespace engine::text {
struct Glyph { std::int16_t Width; std::uint8_t Padding[6]; std::uint8_t* Pixels; };
struct Raster_Font {
 std::int32_t Category; std::uint8_t Bold,Italic,Padding06[2];
 std::int32_t Requested_Height,Height;
 HFONT Font; HBITMAP Bitmap; HDC DC; HGDIOBJ Old_Font,Old_Bitmap;
 std::int32_t Glyph_Width; std::uint8_t Padding3c[4]; std::uint8_t* Pixels;
 std::int32_t Pitch; std::uint8_t Padding4c[4]; DynamicVectorClass<Glyph> Glyphs;
 game_stl::String Name; std::int32_t Tracking; std::int16_t Space;
 std::uint8_t Padding8e[2]; std::int32_t Ascent; std::int32_t Render_Height;
};
static_assert(sizeof(Glyph)==0x10 && sizeof(Raster_Font)==0x98);
static_assert(offsetof(Raster_Font,Glyph_Width)==0x38 && offsetof(Raster_Font,Pitch)==0x48);
static_assert(offsetof(Raster_Font,Glyphs)==0x50 && offsetof(Raster_Font,Name)==0x68);
static_assert(offsetof(Raster_Font,Tracking)==0x88 && offsetof(Raster_Font,Space)==0x8c);
void* Construct_Raster_Font(void* storage);
void Release_Raster_Font(void* storage) noexcept;
void* Destroy_Raster_Font(void* storage) noexcept;
// Resolved font-face operation; selection policy remains in Load_Windows_Font_VO.
// Failed creation retains the previous font/cache; successful reload clears it.
bool Load_Font_Face(Raster_Font&,const char* face,int height,bool bold,bool italic,unsigned charset,float stretch);
void Capture_Glyph(void* storage,std::uint16_t character);
void* Get_Glyph(void* storage,std::uint16_t character,std::int32_t* width);
// Measures UTF-16 units to NUL without rasterization/cache mutation. Preserves
// trailing tracking, signed spacing and modulo-32 advance; GDI failure throws.
std::int32_t Measure_Wide_Text(void* storage,const void* text);
void* Rasterize_Text(void* storage,const void* text,std::uint32_t* width);
}
