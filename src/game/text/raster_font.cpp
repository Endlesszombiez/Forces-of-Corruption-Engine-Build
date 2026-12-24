#include "raster_font.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
namespace engine::text {
namespace {
void* Destroy_Vector(void* storage) {
 auto* vector=static_cast<DynamicVectorClass<Glyph>*>(storage);
 foundation::resize_trivial_vector(vector,0,false,false); return storage;
}
void* Delete_Vector(void* storage,unsigned flags) {
 Destroy_Vector(storage); if(flags&1)foundation::Deallocate(storage);return storage;
}
using Delete=void*(*)(void*,unsigned);
Delete vector_table[]={Delete_Vector};
using Buffer=std::unique_ptr<std::uint8_t,decltype(&foundation::Deallocate)>;
std::size_t Area(int width,int height) {
 if(width<0 || height<=0 || static_cast<std::uint64_t>(width)*height>INT_MAX)
  throw std::length_error("Font mask dimensions exceeded");
 return static_cast<std::size_t>(width)*height;
}
bool Valid(HGDIOBJ object){return object && object!=HGDI_ERROR;}
}
void* Construct_Raster_Font(void* storage) {
 auto* font=new(storage) Raster_Font{};
 font->Glyphs.VTable=vector_table;font->Name.Capacity=15;return font;
}
void Release_Raster_Font(void* storage) noexcept {
 auto& f=*static_cast<Raster_Font*>(storage);
 if(f.DC) {if(Valid(f.Old_Font))SelectObject(f.DC,f.Old_Font);if(Valid(f.Old_Bitmap))SelectObject(f.DC,f.Old_Bitmap);}
 if(f.Font)DeleteObject(f.Font);if(f.Bitmap)DeleteObject(f.Bitmap);if(f.DC)DeleteDC(f.DC);
 f.Font=nullptr;f.Bitmap=nullptr;f.DC=nullptr;f.Old_Font=f.Old_Bitmap=nullptr;f.Pixels=nullptr;
 f.Glyph_Width=f.Pitch=0;
 for(int i=0;i<f.Glyphs.ActiveCount;++i){foundation::Deallocate(f.Glyphs.Vector[i].Pixels);f.Glyphs.Vector[i].Pixels=nullptr;}
}
void* Destroy_Raster_Font(void* storage) noexcept {
 auto& f=*static_cast<Raster_Font*>(storage);Release_Raster_Font(storage);game_stl::Tidy(&f.Name);
 const bool empty=f.Glyphs.Vector==nullptr;Destroy_Vector(&f.Glyphs);return empty?vector_table:nullptr;
}
bool Load_Font_Face(Raster_Font& target,const char* face,int height,bool bold,bool italic,unsigned charset,float stretch) {
 if(!face || !*face || !std::isfinite(stretch) || stretch<=0)return false;
 Raster_Font pending{};Construct_Raster_Font(&pending);
 auto cleanup=std::unique_ptr<Raster_Font,decltype(&Release_Raster_Font)>(&pending,Release_Raster_Font);
 auto create=[&](int width){return CreateFontA(height,width,0,0,bold?700:400,italic,0,0,charset,0,0,4,2,face);};
 pending.Font=create(0);if(!pending.Font)return false;
 pending.DC=CreateCompatibleDC(nullptr);if(!pending.DC)return false;
 pending.Old_Font=SelectObject(pending.DC,pending.Font);if(!Valid(pending.Old_Font))return false;
 TEXTMETRICA metrics{};if(!GetTextMetricsA(pending.DC,&metrics))return false;
 if(!(stretch<1.000100016593933f && stretch>0.9998999834060669f)) {
  // Original changes height with stretch while retaining the measured average width.
  const double scaled=std::floor(static_cast<double>(static_cast<float>(height)*stretch+0.5f));
  if(scaled<INT_MIN || scaled>INT_MAX)return false;height=static_cast<int>(scaled);
  SelectObject(pending.DC,pending.Old_Font);DeleteObject(pending.Font);pending.Font=nullptr;
  pending.Font=create(metrics.tmAveCharWidth);if(!pending.Font)return false;
  if(!Valid(SelectObject(pending.DC,pending.Font)) || !GetTextMetricsA(pending.DC,&metrics))return false;
 }
 if(metrics.tmMaxCharWidth<=0 || metrics.tmMaxCharWidth>INT_MAX-3 || metrics.tmHeight<=0)return false;
 pending.Height=metrics.tmHeight;pending.Ascent=metrics.tmAscent;
 pending.Pitch=(metrics.tmMaxCharWidth+3)&~3;
 if(static_cast<std::uint64_t>(pending.Pitch)*pending.Height>INT_MAX/3)return false;
 BITMAPINFO info{};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);info.bmiHeader.biWidth=pending.Pitch;
 info.bmiHeader.biHeight=-pending.Height;info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=24;
 pending.Bitmap=CreateDIBSection(pending.DC,&info,DIB_RGB_COLORS,reinterpret_cast<void**>(&pending.Pixels),nullptr,0);
 if(!pending.Bitmap)return false;
 pending.Old_Bitmap=SelectObject(pending.DC,pending.Bitmap);if(!Valid(pending.Old_Bitmap))return false;
 if(SetTextColor(pending.DC,RGB(255,255,255))==CLR_INVALID || SetBkColor(pending.DC,0)==CLR_INVALID)return false;
 Release_Raster_Font(&target);
 target.Font=pending.Font;target.Bitmap=pending.Bitmap;target.DC=pending.DC;
 target.Old_Font=pending.Old_Font;target.Old_Bitmap=pending.Old_Bitmap;target.Pixels=pending.Pixels;
 target.Pitch=pending.Pitch;target.Height=pending.Height;target.Ascent=pending.Ascent;
 pending.Font=nullptr;pending.Bitmap=nullptr;pending.DC=nullptr;return true;
}
void Capture_Glyph(void* storage,std::uint16_t character) {
 auto& f=*static_cast<Raster_Font*>(storage);
 if(!f.DC || !f.Pixels || f.Glyph_Width<0 || f.Glyph_Width>INT16_MAX || f.Glyph_Width>f.Pitch)
  throw std::runtime_error("Font glyph surface unavailable");
 const auto bytes=Area(f.Glyph_Width,f.Height);
 Buffer pixels(static_cast<std::uint8_t*>(foundation::Allocate(bytes)),foundation::Deallocate);
 if(!GdiFlush())throw std::runtime_error("Font GDI flush failed");
 for(int row=0;row<f.Height;++row)for(int x=0;x<f.Glyph_Width;++x)
  pixels.get()[static_cast<std::size_t>(row)*f.Glyph_Width+x]=f.Pixels[static_cast<std::size_t>(row)*f.Pitch*3+x*3];
 const int needed=static_cast<int>(character)+1;
 if(needed>f.Glyphs.VectorMax)foundation::resize_trivial_vector(&f.Glyphs,static_cast<unsigned>(std::max(needed,f.Glyphs.VectorMax+std::max(f.Glyphs.VectorMax/10,10))),false,true);
 for(int i=f.Glyphs.ActiveCount;i<needed;++i)f.Glyphs.Vector[i]=Glyph{};
 f.Glyphs.ActiveCount=std::max(f.Glyphs.ActiveCount,needed);
 auto& glyph=f.Glyphs.Vector[character];foundation::Deallocate(glyph.Pixels);
 glyph.Width=static_cast<std::int16_t>(f.Glyph_Width);glyph.Pixels=pixels.release();
}
void* Get_Glyph(void* storage,std::uint16_t character,std::int32_t* width) {
 auto& f=*static_cast<Raster_Font*>(storage);
 if(character>=f.Glyphs.ActiveCount || !f.Glyphs.Vector[character].Pixels) {
  if(!f.DC || !f.Pixels)throw std::runtime_error("Font glyph context unavailable");
  const wchar_t text=character;SIZE size{};
  if(!GetTextExtentPoint32W(f.DC,&text,1,&size) || size.cx<0 || size.cx>f.Pitch)throw std::runtime_error("Font glyph measurement failed");
  // Clear the complete DIB: ETO_OPAQUE's historical right/bottom-1 rectangle
  // leaves stale edge pixels when the preceding glyph was larger.
  if(!GdiFlush())throw std::runtime_error("Font GDI flush failed");
  std::memset(f.Pixels,0,Area(f.Pitch,f.Height)*3);
  RECT rectangle{0,0,size.cx-1,size.cy-1};
  if(!ExtTextOutW(f.DC,0,0,ETO_OPAQUE,&rectangle,&text,1,nullptr))throw std::runtime_error("Font glyph drawing failed");
  f.Glyph_Width=size.cx;Capture_Glyph(storage,character);
 }
 auto& glyph=f.Glyphs.Vector[character];*width=glyph.Width;return glyph.Pixels;
}
std::int32_t Measure_Wide_Text(void* storage,const void* raw_text) {
 const auto* cursor=static_cast<const game_stl::WString*>(raw_text)->c_str();
 std::uint32_t total=0;
 for(;*cursor;++cursor) {
  const auto& f=*static_cast<const Raster_Font*>(storage);
  const auto character=static_cast<std::uint16_t>(*cursor);
  std::int32_t width=0;
  if(static_cast<std::int32_t>(character)<f.Glyphs.ActiveCount && f.Glyphs.Vector[character].Pixels)
   width=f.Glyphs.Vector[character].Width;
  else if(f.DC) {
   const wchar_t unit=character;SIZE extent{};
   // Original ignored failure and read an indeterminate SIZE. Reject it rather
   // than publishing an arbitrary advance or treating failure as success.
   if(!GetTextExtentPoint32W(f.DC,&unit,1,&extent))throw std::runtime_error("Font text measurement failed");
   width=extent.cx;
  }
  total+=static_cast<std::uint32_t>(width)+static_cast<std::uint32_t>(f.Tracking);
  if(character==32)total+=static_cast<std::uint32_t>(f.Space);
 }
 return std::bit_cast<std::int32_t>(total);
}
void* Rasterize_Text(void* storage,const void* raw_text,std::uint32_t* width) {
 auto& f=*static_cast<Raster_Font*>(storage);auto& text=*static_cast<const game_stl::WString*>(raw_text);
 auto* start=text.c_str();if(!*start)return nullptr;
 std::int64_t advance=0,extent=0;
 for(auto* ch=start;*ch;++ch) {
  int w=0;Get_Glyph(storage,*ch,&w);
  if(advance<0 || advance>INT_MAX-w)throw std::length_error("Font text advance exceeded");
  extent=std::max(extent,advance+w);advance+=static_cast<std::int64_t>(w)+f.Tracking+(*ch==32?f.Space:0);
 }
 // Keep the original trailing tracking/space advance when safe, while allowing
 // negative tracking only when every glyph still fits the published mask.
 const auto logical=std::max(extent,advance);
 if(advance<0 || logical>INT_MAX-1)throw std::length_error("Font text width exceeded");
 const auto stride=static_cast<int>((logical+1)&~std::int64_t{1});
 const auto area=Area(stride,f.Height);
 // Retain the historical three-plane allocation, including zeroed tail bytes.
 if(area>INT_MAX/3)throw std::length_error("Font text allocation exceeded");
 Buffer output(static_cast<std::uint8_t*>(foundation::Allocate(area*3)),foundation::Deallocate);
 std::memset(output.get(),0,area*3);advance=0;
 for(auto* ch=start;*ch;++ch) {
  int w=0;auto* glyph=static_cast<const std::uint8_t*>(Get_Glyph(storage,*ch,&w));
  for(int row=0;row<f.Height;++row)std::memcpy(output.get()+static_cast<std::size_t>(row)*stride+advance,glyph+static_cast<std::size_t>(row)*w,w);
  advance+=static_cast<std::int64_t>(w)+f.Tracking+(*ch==32?f.Space:0);
 }
 *width=static_cast<std::uint32_t>(stride);return output.release();
}
REIMPL_REPLACE(0x14026fe90,Construct_Raster_Font);
REIMPL_REPLACE(0x14026fef0,Destroy_Vector);
REIMPL_REPLACE(0x14026ffe0,Delete_Vector);
}
