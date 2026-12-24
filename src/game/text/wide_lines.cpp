#include "line_wrap.hpp"
#include "game/foundation/wide_strings.hpp"
#include <windows.h>
#include <algorithm>
#include <cwchar>
#include <stdexcept>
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
void Free_Cookie(game_stl::WString* data) noexcept{
 auto* cookie=reinterpret_cast<std::uint64_t*>(data)-1;
 for(auto count=*cookie;count;--count)game_stl::Tidy(data+count-1);
 game_stl::Game_Delete(cookie,*cookie*32+8);
}
game_stl::WString* Allocate_Lines(std::int32_t count){
 auto* cookie=static_cast<std::uint64_t*>(game_stl::Game_New(static_cast<std::uint64_t>(count)*32+8));*cookie=count;
 auto* data=reinterpret_cast<game_stl::WString*>(cookie+1);
 for(std::int32_t i=0;i<count;++i){data[i].Pointer=nullptr;data[i].Size=0;data[i].Capacity=7;}
 return data;
}
}
void Clear_Wide_Lines(Wide_Lines* v) noexcept{
 if(!v->Vector)return;
 if(v->IsAllocated)HeapFree(GetProcessHeap(),0,v->Vector);else Free_Cookie(v->Vector);
 v->Vector=nullptr;v->VectorMax=0;v->ActiveCount=0;
}
void Resize_Wide_Lines(Wide_Lines* v,std::int32_t capacity,bool activate,bool preserve){
 if(capacity<0 || capacity>0x3fffffff)throw std::length_error("Wide line capacity exceeded");
 if(!capacity)Clear_Wide_Lines(v);
 else{
  auto* old=v->Vector;game_stl::WString* fresh;
  if(v->IsAllocated){fresh=static_cast<game_stl::WString*>(old?HeapReAlloc(GetProcessHeap(),0,old,static_cast<std::size_t>(capacity)*32):HeapAlloc(GetProcessHeap(),0,static_cast<std::size_t>(capacity)*32));if(!fresh)throw std::bad_alloc();}
  else{
   fresh=Allocate_Lines(capacity);
   try{if(old && preserve)for(std::int32_t i=0;i<(std::min)(capacity,static_cast<std::int32_t>(v->VectorMax));++i)foundation::Assign_Wide_String(fresh+i,old[i].c_str(),old[i].Size);}
   catch(...){Free_Cookie(fresh);throw;}
   if(old)Free_Cookie(old);
  }
  v->Vector=fresh;v->VectorMax=capacity;v->ActiveCount=old?(std::min)(v->ActiveCount,capacity):0;
 }
 if(activate)v->ActiveCount=v->VectorMax;
}
void Append_Wide_Line(Wide_Lines* v,const game_stl::WString& input){
 // Stage before growth: input can refer to an element in this same array.
 Text saved(input.c_str(),input.Size);
 if(v->ActiveCount>=v->VectorMax)Resize_Wide_Lines(v,v->VectorMax+(std::max)(v->VectorMax/10,10),false,true);
 foundation::Assign_Wide_String(v->Vector+v->ActiveCount,saved.Value.c_str(),saved.Value.Size);++v->ActiveCount;
}
}
