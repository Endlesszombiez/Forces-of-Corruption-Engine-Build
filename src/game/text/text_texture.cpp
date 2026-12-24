#include "text_texture.hpp"
#include "text_record.hpp"
#include "game/render/pixel_texture.hpp"
#include "game/render/texture.hpp"
#include "game/render/texture_wrapper.hpp"
#include "game/render/render_thread.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
namespace engine::text {
namespace {
struct Mask_Size {std::uint8_t Padding[0x10];std::int32_t Width,Height;};
using Buffer=std::unique_ptr<std::uint8_t,decltype(&foundation::Deallocate)>;
std::uint8_t Scaled(unsigned value,float scale){return static_cast<std::uint8_t>(static_cast<std::int32_t>(value*scale));}
std::int32_t Texture_Power(std::uint32_t extent) {
 if(extent>=0x40000000u)throw std::length_error("Text texture extent exceeded");
 std::uint32_t power=1;while(power<=extent)power*=2;return static_cast<int>(power);
}
std::unique_ptr<TextureClass> Make_Texture(int width,int height,const void* pixels) {
 std::unique_ptr<alD3dTexture2D> resource(engine::graphics::Create_Pixel_Texture(width,height,pixels,0));
 if(!resource)throw std::runtime_error("Text texture creation failed");
 D3DSURFACE_DESC desc{};
 if(FAILED(resource->Resource->GetLevelDesc(0,&desc)) || desc.Width!=static_cast<unsigned>(width) || desc.Height!=static_cast<unsigned>(height))
  throw std::runtime_error("Text texture dimensions were adjusted by the device");
 auto wrapper=std::make_unique<TextureClass>(resource.get());resource.release();return wrapper;
}
}
void Fill_Mask(void* self,const std::uint8_t* mask,std::uint8_t* pixels,std::int32_t pitch) {
 auto& size=*static_cast<Mask_Size*>(self);
 for(int y=0;y<size.Height;++y)for(int x=0;x<size.Width;++x){auto value=mask[static_cast<std::size_t>(y)*size.Width+x];if(value)std::memset(pixels+static_cast<std::ptrdiff_t>(y)*pitch+x*4,value,4);}
}
void Alpha_Mask(void* self,const std::uint8_t* mask,std::uint8_t* pixels,std::int32_t pitch,float scale) {
 auto& size=*static_cast<Mask_Size*>(self);
 for(int y=0;y<size.Height;++y)for(int x=0;x<size.Width;++x){auto value=mask[static_cast<std::size_t>(y)*size.Width+x];if(value)pixels[static_cast<std::ptrdiff_t>(y)*pitch+x*4+3]=Scaled(value,scale);}
}
void Expand_Mask(void* self,const std::uint8_t* mask,void* output,std::int32_t pitch,float scale) {
 auto& size=*static_cast<Mask_Size*>(self);auto* pixels=static_cast<std::uint8_t*>(output);
 auto at=[&](int x,int y)->unsigned{return x<0 || y<0 || x>=size.Width || y>=size.Height?0:mask[static_cast<std::size_t>(y)*size.Width+x];};
 for(int y=0;y<=size.Height;++y)for(int x=0;x<=size.Width;++x){auto* pixel=pixels+static_cast<std::ptrdiff_t>(y)*pitch+x*4;const auto value=at(x,y);
  if(x<size.Width && y<size.Height){if(value)std::memset(pixel,value,4);else{unsigned maximum=0;for(int dy=-1;dy<=1;++dy)for(int dx=-1;dx<=1;++dx)maximum=std::max(maximum,at(x+dx,y+dy));pixel[3]=Scaled(maximum,scale);}}
  else if(x==size.Width && at(x-1,y))pixel[3]=Scaled(at(x-1,y),scale);
  else if(y==size.Height && at(x,y-1))pixel[3]=Scaled(at(x,y-1),scale);
 }
}
void Rebuild_Text_Textures(void* self) {
 auto& text=*static_cast<Text_Record*>(self);if(!text.Font)return;
 // This is synchronous GPU work, like the existing device/reset operations.
 // Check ownership before mutating shared font spacing or other record state.
 if(!engine::graphics::Is_Render_Thread())throw std::logic_error("Text textures require the renderer thread");
 auto& font=*text.Font;font.Space=0;
 struct Reset {Raster_Font& Font;~Reset(){Font.Space=0;}} reset{font};
 if(!text.Text.Size)return;
 std::uint32_t width=0;Buffer mask(static_cast<std::uint8_t*>(Rasterize_Text(&font,&text.Text,&width)),foundation::Deallocate);
 auto justify=text.Justify;float spacing=text.Spacing;
 if(justify){
  auto* chars=text.Text.c_str();std::uint64_t end=text.Text.Size;while(end && chars[end-1]==32)--end;
  if(!end)justify=0;
  else {const auto last=static_cast<std::uint16_t>(chars[end-1]);const bool punctuation=last<64 && ((0x8000400200000401ULL>>last)&1);
   std::uint64_t spaces=0;for(std::uint64_t i=0;i<text.Text.Size;++i)if(chars[i]==32)++spaces;
   if(punctuation || text.Target<static_cast<std::int64_t>(width) || !spaces)justify=0;
   else if(width<static_cast<unsigned>(text.Target)) {
    spacing=static_cast<float>(text.Target-width)/static_cast<float>(spaces);
    if(!std::isfinite(spacing) || spacing>INT16_MAX)throw std::length_error("Text space advance exceeded");
    font.Space=static_cast<std::int16_t>(spacing);
    Buffer adjusted(static_cast<std::uint8_t*>(Rasterize_Text(&font,&text.Text,&width)),foundation::Deallocate);mask=std::move(adjusted);
   }
  }
 }
 if(!mask || !width)return;
 unsigned extraX=0,extraY=0;
 if(text.Extra)extraY=1;else if(text.Expand || text.Outline==1)extraX=extraY=2;else if(text.Outline==2)extraX=extraY=1;
 if(width>INT_MAX-extraX || font.Height<=0 || font.Height>INT_MAX-static_cast<int>(extraY))throw std::length_error("Text dimensions exceeded");
 const int tw=Texture_Power(width+extraX),th=Texture_Power(font.Height+extraY);
 if(static_cast<std::uint64_t>(tw)*th>INT_MAX/4)throw std::length_error("Text texture allocation exceeded");
 const auto bytes=static_cast<std::size_t>(tw)*th*4;Buffer pixels(static_cast<std::uint8_t*>(foundation::Allocate(bytes)),foundation::Deallocate);std::memset(pixels.get(),0,bytes);
 const int pitch=tw*4;Mask_Size size{};size.Width=static_cast<int>(width);size.Height=font.Height;
 auto* data=pixels.get();
 if(text.Extra){Alpha_Mask(&size,mask.get(),data,pitch,0.5f);Fill_Mask(&size,mask.get(),data+pitch,pitch);}
 else if(text.Expand){
  Expand_Mask(&size,mask.get(),data+pitch+4,pitch,1);
  for(int y=0;y<size.Height+2;++y){auto* out=data+static_cast<std::ptrdiff_t>(y)*pitch;unsigned value=out[4];if(y>0)value=std::max<unsigned>(value,out[4-pitch]);if(y<size.Height)value=std::max<unsigned>(value,out[pitch+4]);out[3]=static_cast<std::uint8_t>(value);}
  for(int x=0;x<size.Width+2;++x){auto* out=data+x*4;unsigned value=out[pitch];if(x>0)value=std::max<unsigned>(value,out[pitch-4]);if(x<size.Width)value=std::max<unsigned>(value,out[pitch+4]);out[3]=static_cast<std::uint8_t>(value);}
 }else{
  if(text.Outline==2){for(int y=0;y<=2;++y)for(int x=0;x<=2;++x)if(x || y)Alpha_Mask(&size,mask.get(),data+y*pitch+x*4,pitch,1);}
  else if(text.Outline==1){Alpha_Mask(&size,mask.get(),data+4,pitch,1);Alpha_Mask(&size,mask.get(),data+pitch,pitch,1);Alpha_Mask(&size,mask.get(),data+pitch+4,pitch,1);}
  Fill_Mask(&size,mask.get(),data,pitch);
 }
 auto main=Make_Texture(tw,th,data);std::unique_ptr<TextureClass> shadow;
 if(text.Extra){
  std::memset(data,0,bytes);std::uint32_t renderWidth=0,renderHeight=0;leaf::Get_Render_Dimensions_LL(&renderWidth,&renderHeight,nullptr);
  const auto depth=static_cast<int>(static_cast<float>(renderHeight)/600.0f+0.5f);
  for(int y=0;y<size.Height;++y)for(int x=0;x<size.Width;++x)if(mask.get()[static_cast<std::size_t>(y)*width+x]){
   unsigned value=255;for(int i=1;i<=depth && y<size.Height-depth;++i)value=std::min<unsigned>(value,mask.get()[static_cast<std::size_t>(y+i)*width+x]);
   const auto shade=Scaled(255-value,0.250980406999588f);std::memset(data+static_cast<std::ptrdiff_t>(y+1)*pitch+x*4,shade,4);
  }
  shadow=Make_Texture(tw,th,data);
 }
 // All allocations and GPU creation have succeeded before publishing the pair.
 main->AddRef();if(shadow)shadow->AddRef();
 if(text.Texture)text.Texture->Release();if(shadow && text.Shadow)text.Shadow->Release();
 text.Texture=main.release();if(shadow)text.Shadow=shadow.release();
 text.Width=static_cast<int>(width)+extraX;text.Height=font.Height+extraY;text.Justify=justify;text.Spacing=spacing;Notify_Text_Record_Rebuilt(&text);
}
}
