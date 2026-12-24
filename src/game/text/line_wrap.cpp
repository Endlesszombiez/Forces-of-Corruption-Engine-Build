#include "line_wrap.hpp"
#include "raster_font.hpp"
#include "game/foundation/wide_strings.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include <windows.h>
#include <algorithm>
#include <array>
#include <bit>
#include <cwchar>
#include <stdexcept>
#include <xmmintrin.h>
namespace engine::text {
namespace {
struct Text {
 game_stl::WString Value{};
 Text(){Value.Capacity=7;}
 Text(const Text&)=delete;
 Text& operator=(const Text&)=delete;
 Text(const wchar_t* source,std::size_t count):Text(){foundation::Assign_Wide_String(&Value,source,count);}
 ~Text(){game_stl::Tidy(&Value);}
};
std::int32_t Dimension(bool height){std::uint32_t x=0,y=0;leaf::Get_Render_Dimensions_LL(&x,&y,nullptr);return std::bit_cast<std::int32_t>(height?y:x);}
float Measure(const wchar_t* source,void* font,std::int32_t divisor,std::uint8_t extra){
 Text temporary(source,std::wcslen(source));if(!font)return 0;
 auto pixels=Measure_Wide_Text(font,&temporary.Value);
 if(extra){const auto add=_mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(Dimension(true))/600.f+.5f));pixels=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(pixels)+static_cast<std::uint32_t>(add));}
 return static_cast<float>(pixels)/static_cast<float>(divisor);
}
}

}
namespace leaf {
void Resize_Dynamic_WStrings_TW(void* self,std::int32_t capacity,bool activate,bool preserve){engine::text::Resize_Wide_Lines(static_cast<engine::text::Wide_Lines*>(self),capacity,activate,preserve);}
void Split_Escaped_Lines_TY(const void* input,void* output){
 const auto& text=*static_cast<const game_stl::WString*>(input);if(text.Size>=0x2000)return;
 std::array<wchar_t,8192> buffer{};auto* dest=buffer.data();auto* source=text.c_str();
 while(*source){if(source[0]==L'\\' && source[1]==L'n'){*dest++=L'\n';source+=2;}else *dest++=*source++;}
 auto* line=buffer.data();while(*line){auto* newline=std::wcschr(line,L'\n');if(newline)*newline=0;
  engine::text::Text value(line,std::wcslen(line));engine::text::Append_Wide_Line(static_cast<engine::text::Wide_Lines*>(output),value.Value);
  if(!newline)break;line=newline+1;
 }
}
void Wrap_Wide_Text_UB(const void* input,float maximum,std::int32_t divisor,void* font,std::uint8_t extra,void* output){
 const auto& text=*static_cast<const game_stl::WString*>(input);if(text.Size>=0x10000)return;
 std::array<wchar_t,65568> buffer;std::wcscpy(buffer.data(),text.c_str());
 while(*buffer.data()){
  const auto length=std::wcslen(buffer.data());const float full=engine::text::Measure(buffer.data(),font,divisor,extra);
  if(full<=maximum){engine::text::Text line(buffer.data(),length);engine::text::Append_Wide_Line(static_cast<engine::text::Wide_Lines*>(output),line.Value);return;}
  engine::text::Text original(buffer.data(),length);bool split_space=false;
  auto* space=std::wcsrchr(buffer.data(),L' ');
  while(space){*space=0;if(!(maximum<engine::text::Measure(buffer.data(),font,divisor,extra))){split_space=true;break;}space=std::wcsrchr(buffer.data(),L' ');}
  if(!split_space){auto count=std::wcslen(buffer.data());while(count>1){buffer[--count]=0;if(!(maximum<engine::text::Measure(buffer.data(),font,divisor,extra)))break;}
   // Oversized first glyph/negative width: emit one UTF-16 unit to make progress,
   // rather than repeatedly appending empty lines (or underflowing the buffer).
   if(!count){buffer[0]=original.Value.c_str()[0];buffer[1]=0;}
  }
  engine::text::Text line(buffer.data(),std::wcslen(buffer.data()));engine::text::Append_Wide_Line(static_cast<engine::text::Wide_Lines*>(output),line.Value);
  const auto consumed=line.Value.Size+(split_space?1:0);std::wcscpy(buffer.data(),original.Value.c_str()+consumed);
 }
}
std::uintptr_t Wrap_Text_Lines_UT(const void* input,float maximum,void* font,std::uint8_t extra,void* output,std::int32_t divisor){
 engine::text::Owned_Wide_Lines lines;Split_Escaped_Lines_TY(input,lines.Storage());
 for(std::int32_t i=0;i<lines.ActiveCount;++i)Wrap_Wide_Text_UB(lines.Vector+i,maximum,divisor?divisor:engine::text::Dimension(false),font,extra,output);
 return 0;
}
}
REIMPL_REPLACE(0x140022240,leaf::Resize_Dynamic_WStrings_TW);
REIMPL_REPLACE(0x14026e070,leaf::Split_Escaped_Lines_TY);
REIMPL_REPLACE(0x14026e460,leaf::Wrap_Wide_Text_UB);
REIMPL_REPLACE(0x14026deb0,leaf::Wrap_Text_Lines_UT);
