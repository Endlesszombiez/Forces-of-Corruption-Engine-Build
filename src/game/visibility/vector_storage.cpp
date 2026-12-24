#include "grid.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
namespace {
template<class T>std::uint64_t Size(const game_stl::Vector<T>& v){return v.First?v.Last-v.First:0;}
template<class T>std::uint64_t Capacity(const game_stl::Vector<T>& v){return v.First?v.End-v.First:0;}
void* Allocate_Dwords(std::uint64_t n){if(n>=0x4000000000000000ULL)throw std::bad_array_new_length();return game_stl::Allocate_Bytes(n*4);}
}
namespace leaf {
void Grow_Pair_Vector_SR(void* self,std::uint64_t requested){
    auto& v=*static_cast<game_stl::Vector<engine::visibility::Span>*>(self);constexpr std::uint64_t maximum=0x1fffffffffffffffULL;
    if(requested>maximum)throw std::length_error("Pair vector size exceeded");
    const auto size=Size(v),oldcap=Capacity(v);if(requested<size)throw std::length_error("Pair vector growth below active size");
    if(oldcap>maximum-(oldcap>>1))throw std::bad_array_new_length();
    const auto capacity=(std::max)(requested,oldcap+(oldcap>>1));auto* fresh=static_cast<engine::visibility::Span*>(game_stl::Allocate_Bytes(capacity*8));
    for(auto* p=fresh+size;p!=fresh+requested;++p)*p={};
    if(size)std::memcpy(fresh,v.First,size*8);if(v.First)game_stl::Deallocate_Bytes(v.First,oldcap*8);
    v={fresh,fresh+requested,fresh+capacity};
}
REIMPL_REPLACE(0x1404c06c0,leaf::Grow_Pair_Vector_SR);
void* Reallocate_Exactly_Dwords_JK(void* self,std::uint64_t requested){
    auto& v=*static_cast<engine::visibility::Indices*>(self);const auto size=Size(v),oldcap=Capacity(v);
    auto* fresh=static_cast<std::uint32_t*>(Allocate_Dwords(requested));if(size)std::memmove(fresh,v.First,size*4);
    if(v.First)game_stl::Deallocate_Bytes(v.First,oldcap*4);v={fresh,fresh+size,fresh+requested};
    // The existing registered IY reset returns the capacity-end pointer.
    return v.End;
}
REIMPL_REPLACE(0x1401a4bb0,leaf::Reallocate_Exactly_Dwords_JK);
void* Insert_Dword_Reallocate_TA(void* self,void* position,const std::uint32_t* value){
    auto& v=*static_cast<engine::visibility::Indices*>(self);auto* pos=static_cast<std::uint32_t*>(position);const auto size=Size(v),oldcap=Capacity(v),index=v.First?static_cast<std::uint64_t>(pos-v.First):0;
    constexpr std::uint64_t maximum=0x3fffffffffffffffULL;if(size==maximum)throw std::length_error("Dword vector size exceeded");
    const auto capacity=oldcap>maximum-(oldcap>>1)?maximum:(std::max)(size+1,oldcap+(oldcap>>1));
    auto* fresh=static_cast<std::uint32_t*>(Allocate_Dwords(capacity));auto* inserted=fresh+index;*inserted=*value;
    if(index)std::memmove(fresh,v.First,index*4);if(size>index)std::memmove(inserted+1,pos,(size-index)*4);
    if(v.First)game_stl::Deallocate_Bytes(v.First,oldcap*4);v={fresh,fresh+size+1,fresh+capacity};return inserted;
}
REIMPL_REPLACE(0x140045480,leaf::Insert_Dword_Reallocate_TA);
}
