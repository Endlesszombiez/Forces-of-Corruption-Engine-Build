#include "grid_vectors.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
namespace {
std::uint64_t Growth(std::uint64_t old,std::uint64_t requested,std::uint64_t maximum) {
    return old>maximum-(old>>1)?maximum:(std::max)(requested,old+(old>>1));
}
template<class T> T* Grow(game_stl::Vector<T>& v,std::uint64_t requested,const T& value) {
    constexpr auto maximum=~std::uint64_t{0}/sizeof(T);
    if(requested>maximum)throw std::length_error("Value vector size exceeded");
    const auto size=v.First?v.size():0,oldCapacity=v.First?v.capacity():0;
    const auto capacity=Growth(oldCapacity,requested,maximum);
    auto* fresh=static_cast<T*>(game_stl::Allocate_Bytes(capacity*sizeof(T)));
    // Same tail-fill, prefix-copy, old-free, publication order as native TB/TA.
    std::fill(fresh+size,fresh+requested,value);
    if(size)std::memmove(fresh,v.First,size*sizeof(T));
    if(v.First)game_stl::Deallocate_Bytes(v.First,oldCapacity*sizeof(T));
    v={fresh,fresh+requested,fresh+capacity};return v.End;
}
template<class T> void Resize(game_stl::Vector<T>& v,std::uint64_t requested) {
    const auto size=v.First?v.size():0;
    if(requested<size)v.Last=v.First+requested;
    else if(requested>size){
        if(requested>(v.First?v.capacity():0)){const T zero{};Grow(v,requested,zero);}
        else{std::memset(v.Last,0,(requested-size)*sizeof(T));v.Last=v.First+requested;}
    }
}
}
namespace foundation {
void Resize_Grid_Dwords(Grid_Dwords& v,std::uint64_t count){Resize(v,count);}
void Resize_Grid_Pointers(game_stl::Vector<void*>& v,std::uint64_t count){Resize(v,count);}
void Resize_Grid_Dword_Groups(Grid_Dword_Groups& v,std::uint64_t count) {
    constexpr auto maximum=0xaaaaaaaaaaaaaaaULL;
    const auto size=v.First?v.size():0,capacity=v.First?v.capacity():0;
    if(count<size){auto* end=v.First+count;leaf::Destroy_Span18_Range_Entry(end,v.Last);v.Last=end;}
    else if(count>size){
        if(count>maximum)throw std::length_error("Nested dword vector size exceeded");
        if(count>capacity){
            const auto grown=Growth(capacity,count,maximum);
            auto* fresh=static_cast<Grid_Dwords*>(game_stl::Allocate_Bytes(grown*sizeof(Grid_Dwords)));
            for(auto i=size;i<count;++i)fresh[i]={};
            for(std::uint64_t i=0;i<size;++i){fresh[i]=v.First[i];v.First[i]={};}
            if(v.First){leaf::Destroy_Span18_Range_Entry(v.First,v.Last);game_stl::Free_Storage(&v);}
            v={fresh,fresh+count,fresh+grown};
        }else{for(auto i=size;i<count;++i)v.First[i]={};v.Last=v.First+count;}
    }
}
}
namespace leaf {
void* Grow_Dword_Vector_TB(void* self,std::uint64_t requested,const std::int32_t* value) {
    return Grow(*static_cast<game_stl::Vector<std::int32_t>*>(self),requested,*value);
}
REIMPL_REPLACE(0x140652bd0,Grow_Dword_Vector_TB);
void* Grow_Qwords_Zero_TA(void* self,std::uint64_t count) {
    const std::uint64_t zero=0;return Grow(*static_cast<game_stl::Vector<std::uint64_t>*>(self),count,zero);
}
REIMPL_REPLACE(0x1400e5090,Grow_Qwords_Zero_TA);
void Resize_Qwords_Zero_TY(void* self,std::uint64_t count){Resize(*static_cast<game_stl::Vector<std::uint64_t>*>(self),count);}
REIMPL_REPLACE(0x1400e5160,Resize_Qwords_Zero_TY);
}
