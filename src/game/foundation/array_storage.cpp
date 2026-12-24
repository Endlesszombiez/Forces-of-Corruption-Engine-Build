#include "game/foundation/array_storage.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include <cstring>
#include <limits>
#include <stdexcept>
namespace {
struct Storage {unsigned char* First;unsigned char* Last;unsigned char* End;};
Storage Read(const void* p){Storage s;std::memcpy(&s,p,sizeof s);return s;}
void Publish(void* p,Storage s){std::memcpy(p,&s,sizeof s);}
std::uint64_t Span(unsigned char* first,unsigned char* last){return first?static_cast<std::uint64_t>(last-first):0;}
void* Reallocate(void* vector,std::uint64_t capacity,std::uint64_t stride){
    const auto old=Read(vector);const auto bytes=Span(old.First,old.Last);
    const auto maximum=static_cast<std::uint64_t>(PTRDIFF_MAX)/stride;
    if(capacity>maximum || capacity<bytes/stride)throw std::length_error("Array capacity exceeded");
    const auto new_bytes=capacity*stride;
    auto* fresh=static_cast<unsigned char*>(game_stl::Allocate_Bytes(new_bytes));
    if(bytes)std::memcpy(fresh,old.First,static_cast<std::size_t>(bytes));
    if(old.First)game_stl::Deallocate_Bytes(old.First,Span(old.First,old.End));
    Publish(vector,{fresh,fresh?fresh+bytes:nullptr,fresh?fresh+new_bytes:nullptr});
    return fresh?fresh+new_bytes:nullptr;
}
}
namespace foundation {
void* Reallocate_Words(void* vector,std::uint64_t capacity){return Reallocate(vector,capacity,2);}
void* Reallocate_Qwords(void* vector,std::uint64_t capacity){return Reallocate(vector,capacity,8);}
void Append_Qword(void* vector,std::uint64_t value){
    auto s=Read(vector);
    if(s.Last==s.End){Insert_Qword(vector,s.Last,&value);return;}
    std::memcpy(s.Last,&value,8);s.Last+=8;Publish(vector,s);
}
void* Insert_Qword(void* vector,void* position,const std::uint64_t* value){
    const auto old=Read(vector);const auto bytes=Span(old.First,old.Last);const auto size=bytes/8;
    constexpr auto maximum=static_cast<std::uint64_t>(PTRDIFF_MAX)/8;
    if(size>=maximum)throw std::length_error("Array capacity exceeded");
    const auto offset=Span(old.First,static_cast<unsigned char*>(position));
    if(offset>bytes || offset%8)throw std::out_of_range("Array insertion position");
    const auto saved=*value;const auto capacity=Span(old.First,old.End)/8;
    const auto grown=capacity>maximum-capacity/2?maximum:capacity+capacity/2;
    const auto requested=grown>size+1?grown:size+1;
    auto* fresh=static_cast<unsigned char*>(game_stl::Allocate_Bytes(requested*8));
    if(offset)std::memcpy(fresh,old.First,static_cast<std::size_t>(offset));
    std::memcpy(fresh+offset,&saved,8);
    if(bytes>offset)std::memcpy(fresh+offset+8,old.First+offset,static_cast<std::size_t>(bytes-offset));
    if(old.First)game_stl::Deallocate_Bytes(old.First,capacity*8);
    Publish(vector,{fresh,fresh+bytes+8,fresh+requested*8});return fresh+offset;
}
}
REIMPL_REPLACE(0x140153990,foundation::Reallocate_Words);
REIMPL_REPLACE(0x140153a00,foundation::Reallocate_Qwords);
// Same recovered operation, separate original entry and metadata.
namespace {void* Reallocate_Qwords_Memcpy(void* p,std::uint64_t n){return foundation::Reallocate_Qwords(p,n);}}
REIMPL_REPLACE(0x140170840,Reallocate_Qwords_Memcpy);
namespace leaf {
void* Reserve_Copy_Qword_Memcpy_LL_Entry(void* p,std::uint64_t n){return foundation::Reallocate_Qwords(p,n);}
void* Insert_Qword_Vector_TB(void* p,void* position,const std::uint64_t* value){return foundation::Insert_Qword(p,position,value);}
}
REIMPL_REPLACE(0x140045580,leaf::Insert_Qword_Vector_TB);
