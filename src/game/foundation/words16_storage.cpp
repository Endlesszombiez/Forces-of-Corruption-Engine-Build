#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
namespace {struct Words16 {std::uint32_t Values[4];};static_assert(sizeof(Words16)==16);}
namespace leaf {
void* Insert_Words16_SW(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Words16>*>(self);
    auto* pos=static_cast<Words16*>(position);
    auto count=v->size();
    if(count==0xfffffffffffffff) throw std::length_error("16-byte vector size exceeded");
    const auto old_capacity=v->capacity();
    if(old_capacity>0xfffffffffffffff-(old_capacity>>1))throw std::bad_array_new_length();
    const auto capacity=(std::max)(count+1,old_capacity+(old_capacity>>1));
    const auto offset=(reinterpret_cast<std::uintptr_t>(pos)-reinterpret_cast<std::uintptr_t>(v->First))&~std::uintptr_t{15};
    auto* data=static_cast<Words16*>(game_stl::Allocate_Bytes(capacity*16));
    auto* result=reinterpret_cast<Words16*>(reinterpret_cast<std::uintptr_t>(data)+offset);
    std::memcpy(result,value,16);
    auto* dst=data; auto* last=v->Last;
    if(pos==last) { for(auto* src=v->First;src!=last;++src,++dst) std::memcpy(dst,src,16); }
    else {
        for(auto* src=v->First;src!=pos;++src,++dst) std::memcpy(dst,src,16);
        dst=result+1; last=v->Last;
        for(auto* src=pos;src!=last;++src,++dst) std::memcpy(dst,src,16);
    }
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*16);
    v->First=data; v->Last=data+count+1; v->End=data+capacity;
    return result;
}
REIMPL_REPLACE(0x140117a40,leaf::Insert_Words16_SW);
}
