#include "texture_references.hpp"
#include "ref_count.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <algorithm>
#include <cstring>
#include <new>
#include <stdexcept>
namespace engine::graphics {
namespace {
using Method=void*(*)(void*,std::uint32_t);
const Method methods[]={Delete_Texture_References};
void Ref(void* p,unsigned slot){if(p){if(slot==1)Release_Owned_Render_Reference(static_cast<RefCountClass*>(p));else (*reinterpret_cast<std::uint32_t(***)(void*)>(p))[slot](p);}}
}
void Install_Texture_Reference_Table(void* self) noexcept {static_cast<Texture_References*>(self)->Methods=const_cast<Method*>(methods);}
void Initialize_Texture_References(Texture_References& v) noexcept {v={const_cast<Method*>(methods),nullptr,0,0};}
std::uintptr_t Tidy_Texture_References(void* self){
 auto& v=*static_cast<Texture_References*>(self);
 if(v.Data){
  if(v.Flags&0x80000000u) HeapFree(GetProcessHeap(),0,v.Data);
  else {auto* cookie=reinterpret_cast<std::uint64_t*>(v.Data)-1;for(auto n=*cookie;n;){--n;Ref(v.Data[n],1);v.Data[n]=nullptr;}foundation::Deallocate(cookie);}
 }
 v.Data=nullptr;v.Count=0;v.Flags&=0x80000000u;return 0;
}
void Resize_Texture_References(void* self,std::int32_t count,std::uint8_t set_count,std::uint8_t copy_old){
 if(count<0||count>0x3fffffff)throw std::length_error("Invalid signed31-bit texture frame capacity");
 auto& v=*static_cast<Texture_References*>(self);
 if(!count){Tidy_Texture_References(self);return;}
 const auto capacity=static_cast<std::int32_t>(v.Flags&0x7fffffffu);auto* old=v.Data;const auto active=v.Count;void** data;
 const auto bytes=static_cast<std::size_t>(count)*sizeof(void*);
 if(v.Flags&0x80000000u){
  data=static_cast<void**>(old?HeapReAlloc(GetProcessHeap(),0,old,bytes):HeapAlloc(GetProcessHeap(),0,bytes));
  if(!data)throw std::bad_alloc();
 }else{
  auto* block=static_cast<std::uint64_t*>(foundation::Allocate(bytes+8));*block=static_cast<std::uint64_t>(count);data=reinterpret_cast<void**>(block+1);std::memset(data,0,bytes);
  struct Pending {Texture_References Value;~Pending(){if(Value.Data)Tidy_Texture_References(&Value);}} pending{{v.Methods,data,0,static_cast<std::uint32_t>(count)}};
  if(old&&copy_old)for(std::int32_t i=0;i<(std::min)(count,capacity);++i){Ref(old[i],0);data[i]=old[i];}
  Tidy_Texture_References(self);pending.Value.Data=nullptr;
 }
 v.Data=data;v.Flags=(v.Flags&0x80000000u)|static_cast<std::uint32_t>(count);
 v.Count=set_count?count:old?(std::min)(active,count):0;
}
void* Delete_Texture_References(void* self,std::uint32_t flags){
 auto& v=*static_cast<Texture_References*>(self);v.Methods=const_cast<Method*>(methods);Tidy_Texture_References(self);if(flags&1)foundation::Deallocate_Sized(self,0x18);return self;
}
}
REIMPL_REPLACE(0x140046e90,engine::graphics::Delete_Texture_References);
