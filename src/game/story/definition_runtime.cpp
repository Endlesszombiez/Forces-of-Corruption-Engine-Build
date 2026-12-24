#include "definition_runtime.hpp"
#include "game/story/event_runtime.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/foundation/string_vector_storage.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <windows.h>
#include <algorithm>
#include <stdexcept>
namespace engine::story {
namespace {
void Clear(String_Group& v){foundation::clear_string_vector(reinterpret_cast<DynamicVectorClass<std::string>*>(&v));}
void Capacity(String_Group& v,int n){foundation::set_string_vector_capacity(reinterpret_cast<DynamicVectorClass<std::string>*>(&v),n,0,1);}
int Growth(int capacity){return (std::max)(capacity/10,10);}
void Delete_Groups(String_Group* p){if(p){using F=void*(*)(void*,std::uint32_t);(*reinterpret_cast<F**>(p))[0](p,3);}}
struct Temporary {String_Group Value{};~Temporary(){Clear(Value);}};
}
std::int32_t& Definition_Parse_Depth() noexcept{static std::int32_t depth=0;return depth;}
void Resize_String_Groups(void* self,std::uint32_t requested,std::uint8_t activate,std::uint8_t preserve){
 auto& v=*static_cast<String_Groups*>(self);const auto count=static_cast<std::int32_t>(requested);
 if(count<0||count>0x3fffffff)throw std::length_error("Invalid string group capacity");
 if(!count)leaf::Destroy_Nested_String_Vector_OZ(self);
 else{
  auto* old=v.Vector;String_Group* fresh;
  if(v.IsAllocated){fresh=static_cast<String_Group*>(old?HeapReAlloc(GetProcessHeap(),0,old,static_cast<std::size_t>(count)*24):HeapAlloc(GetProcessHeap(),0,static_cast<std::size_t>(count)*24));} // Preserve native heap-failure publication below.
  else{
   auto* cookie=static_cast<std::uint64_t*>(game_stl::Allocate_Bytes(8+static_cast<std::size_t>(count)*24));*cookie=count;fresh=reinterpret_cast<String_Group*>(cookie+1);
   for(int i=0;i<count;++i){engine::modes::Install_Vector_Table(fresh+i,engine::modes::Vector_Kind::Strings);fresh[i].Vector=nullptr;fresh[i].ActiveCount=0;fresh[i].VectorMax=0;fresh[i].IsAllocated=0;}
   try{if(old&&preserve){const auto n=(std::min)(count,static_cast<int>(v.VectorMax));for(int i=0;i<n;++i)leaf::Assign_Dynamic_Strings_UC(fresh+i,old+i);}}
   catch(...){Delete_Groups(fresh);throw;}
   if(old){auto* prior=reinterpret_cast<std::uint64_t*>(old)-1;if(*prior)Delete_Groups(old);else game_stl::Deallocate_Bytes(prior,8);}
  }
  v.Vector=fresh;v.VectorMax=count;v.ActiveCount=old?(std::min)(v.ActiveCount,count):0;
 }
 if(activate)v.ActiveCount=v.VectorMax;
}
void Append_String_Group(String_Groups& groups,const game_stl::String* input,std::int32_t count){
 Temporary temporary;auto& t=temporary.Value;
 for(int i=0;i<count;++i){const int cap=t.VectorMax;if(t.ActiveCount>=cap)Capacity(t,cap+Growth(cap));auto* out=t.Vector+t.ActiveCount++;leaf::Assign_String_TA(out,input[i].c_str(),input[i].Size);}
 if(groups.ActiveCount>=groups.VectorMax){const int cap=groups.VectorMax;Resize_String_Groups(&groups,static_cast<std::uint32_t>(cap+Growth(cap)),0,1);}
 auto* out=groups.Vector+groups.ActiveCount++;
 leaf::Assign_Dynamic_Strings_UC(out,&t);
}
void Append_Event_Prerequisites(void* event,void* source){
 auto& rows=*reinterpret_cast<String_Groups*>(static_cast<char*>(event)+0x310);auto& input=*static_cast<String_Groups*>(source);
 for(int i=0;i<input.ActiveCount;++i){auto& row=input.Vector[i];Append_String_Group(rows,row.Vector,row.ActiveCount);}
}
}
