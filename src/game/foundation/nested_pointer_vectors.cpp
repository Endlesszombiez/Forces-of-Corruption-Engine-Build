#include "owner_groups.hpp"
#include "reference_fixups.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <stdexcept>
namespace foundation {
void Destroy_Pointer_Vector(Pointer_Vector* vector) noexcept{
    if(!vector->First)return;
    const auto bytes=(reinterpret_cast<std::uintptr_t>(vector->End)-reinterpret_cast<std::uintptr_t>(vector->First))&~std::uint64_t{7};
    retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(vector->First),bytes);
    game_stl::Deallocate_Bytes(vector->First,bytes);*vector={};
}
REIMPL_REPLACE(0x140369d70,foundation::Destroy_Pointer_Vector);
void Move_Pointer_Vectors(void*,Pointer_Vector* first,Pointer_Vector* last,Pointer_Vector* out) noexcept{
    for(;first!=last;++first,++out){auto* begin=first->First;auto* end=first->Last;auto* capacity=first->End;*first={};out->First=begin;out->Last=end;out->End=capacity;}
    // Recovered3c17d0 ends with empty-range destruction, which has no elements.
}
REIMPL_REPLACE(0x1403c17d0,foundation::Move_Pointer_Vectors);
void Resize_Owner_Groups(Nested_Pointer_Vector& v,std::uint64_t requested){
    const auto size=v.First?static_cast<std::uint64_t>(v.Last-v.First):0;
    const auto capacity=v.First?static_cast<std::uint64_t>(v.End-v.First):0;
    if(requested<size){auto* end=v.First+requested;leaf::Free_Pointer_Vector_Range_Entry(end,v.Last);v.Last=end;}
    else if(requested>size){if(requested>capacity)leaf::Grow_Triple_Storage_SV(&v,requested);else{auto* end=v.Last;for(auto n=requested-size;n;--n)*end++={};v.Last=end;}}
}
}
namespace leaf {
void Free_Pointer_Vector_Range_Entry(void* begin,void* end){
    for(auto* v=static_cast<foundation::Pointer_Vector*>(begin);v!=end;++v)foundation::Destroy_Pointer_Vector(v);
}
REIMPL_REPLACE(0x1403bcb40,leaf::Free_Pointer_Vector_Range_Entry);
void Grow_Triple_Storage_SV(void* self,std::uint64_t requested){
    auto& v=*static_cast<foundation::Nested_Pointer_Vector*>(self);constexpr std::uint64_t maximum=0xaaaaaaaaaaaaaaaULL;
    if(requested>maximum)throw std::length_error("Nested pointer vector size exceeded");
    const auto size=v.First?static_cast<std::uint64_t>(v.Last-v.First):0,oldcap=v.First?static_cast<std::uint64_t>(v.End-v.First):0;
    if(requested<size)throw std::length_error("Nested pointer vector growth below active size");
    if(oldcap>maximum-(oldcap>>1))throw std::bad_array_new_length();
    const auto capacity=(std::max)(requested,oldcap+(oldcap>>1));
    auto* fresh=static_cast<foundation::Pointer_Vector*>(game_stl::Allocate_Bytes(capacity*24));
    // All fallible work precedes transfer. Header moves cannot throw; inner
    // allocations and their queued destinations do not move with outer storage.
    for(auto* p=fresh+size;p!=fresh+requested;++p)*p={};
    foundation::Move_Pointer_Vectors(self,v.First,v.Last,fresh);
    if(v.First){Free_Pointer_Vector_Range_Entry(v.First,v.Last);game_stl::Deallocate_Bytes(v.First,oldcap*24);}
    v={fresh,fresh+requested,fresh+capacity};
}
REIMPL_REPLACE(0x1403bcbd0,leaf::Grow_Triple_Storage_SV);
}
