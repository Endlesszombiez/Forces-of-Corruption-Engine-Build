#include "font_manager.hpp"
#include "game/render/vulkan_display.hpp"
#include <cmath>
#include "raster_font.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/window_state.hpp"
#include "core/hook.hpp"
#include <immintrin.h>
#include <cstring>
#include <stdexcept>
#include <memory>
namespace engine::text {
namespace {
thread_local bool Embedded_Fallback=false;
struct Fallback_Guard {Fallback_Guard(){Embedded_Fallback=true;}~Fallback_Guard(){Embedded_Fallback=false;}};
void Assign_Name(game_stl::String& target,const game_stl::String& source){
 if(&target==&source)return;
 game_stl::String pending{};pending.Capacity=15;pending.Size=source.Size;
 if(source.Size<16)std::memcpy(pending.Buffer,source.c_str(),static_cast<std::size_t>(source.Size)+1);
 else{pending.Capacity=source.Size|15ULL;pending.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(pending.Capacity+1));std::memcpy(pending.Pointer,source.c_str(),static_cast<std::size_t>(source.Size)+1);}
 game_stl::Tidy(&target);target=pending;
}
game_stl::String Borrow(const std::string& name){
 game_stl::String text{};text.Size=name.size();text.Capacity=15;
 if(text.Size<16)std::memcpy(text.Buffer,name.c_str(),name.size()+1);
 else{text.Pointer=const_cast<char*>(name.c_str());text.Capacity=name.size();}
 return text;
}
int Render_Height(){
 using namespace engine::graphics;
 if(!*Windowed_Field())return static_cast<std::int32_t>(*Fullscreen_Field<std::uint32_t,4>());
 // Render_Window client rectangle: top+24, bottom+2c (Get_Render_Dimensions_LL).
 auto* window=static_cast<const unsigned char*>(Windows().Current);
 if(!window)throw std::runtime_error("Font rendering window unavailable");
 std::uint32_t top,bottom;std::memcpy(&top,window+0x24,4);std::memcpy(&bottom,window+0x2c,4);return static_cast<std::int32_t>(bottom-top);
}
}
Font_Policy& Font_Selection(){static Font_Policy policy;return policy;}
void Append_Excluded_Font(void* raw){
 auto& name=*static_cast<game_stl::String*>(raw);
 auto tidy=[](game_stl::String* p){game_stl::Tidy(p);};
 const std::unique_ptr<game_stl::String,decltype(tidy)> consumed(&name,tidy);
 Font_Selection().Excluded_Names.emplace_back(name.c_str(),static_cast<std::size_t>(name.Size));
}
bool Load_Windows_Font(void* raw,int category,const void* requested,int height,std::uint8_t bold,std::uint8_t italic,std::uint8_t pixels,float stretch){
 if(category<0 || category>=14)throw std::out_of_range("Font language category");
 auto& font=*static_cast<Raster_Font*>(raw);const auto& source=*static_cast<const game_stl::String*>(requested);
 auto& policy=Font_Selection();std::string effective(source.c_str(),static_cast<std::size_t>(source.Size));
 if(category==8 && height<7)height=7;
 Assign_Name(font.Name,source);font.Bold=bold;font.Italic=italic;font.Requested_Height=height;font.Category=category;
 try {
 const auto render_height=Render_Height();
 const auto scaled=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(render_height)*96))*0.0016666667070239782f));
 int actual=pixels?height:static_cast<std::int32_t>(static_cast<std::uint32_t>(scaled)*static_cast<std::uint32_t>(height))/72;
 // Rasterize directly at the selected size. Keep explicit pixel fonts and
 // the stored request unchanged so resize/reload cannot compound the scale.
 if (!pixels && graphics::Interface_Scale() != 1.f)
  actual = static_cast<int>(std::round(actual * graphics::Interface_Scale()));
 if(!Contains_Font(Font_Manager(),effective.c_str()))effective=policy.Default_Name;
 unsigned charset=ANSI_CHARSET;
 if(category==8 || category==5){
  effective=policy.Default_Name;
  if(category==5){OSVERSIONINFOA os{};os.dwOSVersionInfoSize=sizeof(os);
#pragma warning(suppress:4996)
   if(GetVersionExA(&os) && os.dwPlatformId==VER_PLATFORM_WIN32_NT && os.dwMajorVersion==5 && !os.dwMinorVersion)charset=SHIFTJIS_CHARSET;}
 }
 if(policy.Exclude_Category[category])for(const auto& excluded:policy.Excluded_Names)if(effective==excluded){effective=policy.Default_Name;break;}
 if(Load_Font_Face(font,effective.c_str(),actual,bold!=0,italic!=0,charset,stretch)){
  font.Render_Height=render_height;
  char actual_face[128]{};
  if(GetTextFaceA(font.DC,128,actual_face) && foundation::Compare_Case_Insensitive(actual_face,effective.c_str()) && effective!=policy.Default_Name){
   Release_Raster_Font(&font);auto fallback=Borrow(policy.Default_Name);
   return Load_Windows_Font(&font,category,&fallback,height,bold,italic,pixels,stretch);
  }
  return true;
 }
 Release_Raster_Font(&font);
 if(Embedded_Fallback)return false;
 if(effective==policy.Default_Name){
  Fallback_Guard guard;const std::string embedded="EmpireAtWar-Medium";auto fallback=Borrow(embedded);
  return Load_Windows_Font(&font,category,&fallback,height,bold,italic,pixels,stretch);
 }
 auto fallback=Borrow(policy.Default_Name);return Load_Windows_Font(&font,category,&fallback,height,bold,italic,pixels,stretch);
 }catch(...){Release_Raster_Font(&font);throw;}
}
}
namespace leaf {
std::uint32_t Load_Windows_Font_VO(void* p,std::int32_t category,const void* name,std::int32_t height,std::uint8_t bold,std::uint8_t italic,std::uint8_t pixels,float stretch){return engine::text::Load_Windows_Font(p,category,name,height,bold,italic,pixels,stretch);}
void Append_Global_Name_TX(void* name){engine::text::Append_Excluded_Font(name);}
}
REIMPL_REPLACE(0x1402706c0,leaf::Load_Windows_Font_VO);
REIMPL_REPLACE(0x140270020,leaf::Append_Global_Name_TX);

namespace engine::text {
void Clear_Excluded_Fonts(){std::vector<std::string>().swap(Font_Selection().Excluded_Names);}
int Initialize_Font_Exclusions(){Font_Selection();return 0;}
}
REIMPL_REPLACE(0x1407eea70,engine::text::Clear_Excluded_Fonts);
REIMPL_REPLACE(0x140016e80,engine::text::Initialize_Font_Exclusions);
