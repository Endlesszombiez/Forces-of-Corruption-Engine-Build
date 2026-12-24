#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
namespace leaf {
void* Insert_Dword_SX(void* self,void* position,const void* value) {
    auto* vector=static_cast<game_stl::Vector<std::uint32_t>*>(self);
    auto* pos=static_cast<std::uint32_t*>(position);
    const auto index=vector->First?pos-vector->First:0;
    const auto size=vector->size();constexpr auto maximum=UINT64_MAX/4;
    if(size==maximum)throw std::length_error("vector<T> too long");
    const auto old=vector->capacity();
    const auto capacity=old>maximum-(old>>1)?maximum:(std::max)(old+(old>>1),size+1);
    if(capacity>=0x4000000000000000ull)throw std::bad_array_new_length();
    auto* data=static_cast<std::uint32_t*>(game_stl::Allocate_Bytes(capacity*4));
    auto* inserted=data+index;*inserted=*static_cast<const std::uint32_t*>(value);
    if(pos==vector->Last){if(size)std::memmove(data,vector->First,size*4);}
    else {std::memmove(data,vector->First,index*4);std::memmove(inserted+1,pos,(vector->Last-pos)*4);}
    if(vector->First)game_stl::Deallocate_Bytes(vector->First,vector->capacity()*4);
    vector->First=data;vector->Last=data+size+1;vector->End=data+capacity;return inserted;
}
REIMPL_REPLACE(0x14025cd90,Insert_Dword_SX);
}
