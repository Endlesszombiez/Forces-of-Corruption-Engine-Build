#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
namespace leaf {
void* Append_String_TY(void* self,const void* source,std::uint64_t length) {
 auto* s=static_cast<game_stl::String*>(self); auto old=s->Size;
 if(length>s->Capacity-old) return Grow_String_Append_SW(s,length,0,source,length);
 s->Size=old+length; auto* end=const_cast<char*>(s->c_str())+old;
 std::memmove(end,source,length); end[length]=0; return self;
}
REIMPL_REPLACE(0x14005d900,leaf::Append_String_TY);
void* Grow_String_Append_SW(void* self,std::uint64_t added,std::uintptr_t /*unused*/,const void* text,std::uint64_t length) {
    auto* s=static_cast<game_stl::String*>(self);
    const auto size=s->Size,old_capacity=s->Capacity;
    constexpr std::uint64_t maximum=0x7fffffffffffffff;
    if(added>maximum-size) throw std::length_error("string too long");
    const auto rounded=(size+added)|15;
    const auto capacity=(rounded>maximum || old_capacity>maximum-(old_capacity>>1))?maximum:(std::max)(rounded,old_capacity+(old_capacity>>1));
    auto* data=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));
    s->Size=size+added;s->Capacity=capacity;
    if(old_capacity<16) { std::memmove(data,s->Buffer,size);std::memmove(data+size,text,length);data[size+length]=0; }
    else { auto* old=s->Pointer;std::memmove(data,old,size);std::memmove(data+size,text,length);data[size+length]=0;game_stl::Deallocate_Bytes(old,old_capacity+1); }
    s->Pointer=data;return self;
}
REIMPL_REPLACE(0x14004f860,leaf::Grow_String_Append_SW);
}
