#include "thread_text.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <cctype>
#include <cstring>
namespace foundation {
namespace {
struct Text_Slot {
 game_stl::String Text;
 Text_Slot(){game_stl::Construct_Empty(&Text);}
 ~Text_Slot(){game_stl::Tidy(&Text);}
};
}
game_stl::String* Trim_Thread_Text(const char* text){
 thread_local Text_Slot slot;
 auto& out=slot.Text;
 const auto length=static_cast<std::int32_t>(std::strlen(text));
 // Clear after measuring: passing this slot's own c_str() deliberately empties it.
 out.Size=0;const_cast<char*>(out.c_str())[0]=0;
 const char* begin=text;
 while(*begin){auto c=static_cast<unsigned char>(*begin);
  if(c>32||((0x100002200ULL>>(c&63))&1)==0){if(c!=10)break;}++begin;
 }
 if(*begin){const char* last=text+length-1;while(last>begin){auto c=static_cast<unsigned char>(*last);
   if(c>32||((0x100002600ULL>>(c&63))&1)==0)break;--last;
  }
  leaf::Assign_String_TA(&out,begin,static_cast<std::uint64_t>(last-begin+1));
 }
 return &out;
}
game_stl::String* Uppercase_Thread_Text(const game_stl::String* source){
 thread_local Text_Slot slot;
 auto& out=slot.Text;if(&out!=source)leaf::Assign_String_TA(&out,source->c_str(),source->Size);
 auto* begin=const_cast<char*>(out.c_str());auto* end=begin+out.Size;
 // Preserve length-based conversion, including bytes following embedded NULs.
 for(;begin!=end;++begin)*begin=static_cast<char>(std::toupper(static_cast<int>(*begin)));
 return &out;
}
}
