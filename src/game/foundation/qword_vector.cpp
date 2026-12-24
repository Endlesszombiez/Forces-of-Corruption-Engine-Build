#include "reference_fixups.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
namespace leaf {
void* Insert_Qword_SV(void* self,void* position,const void* value){
    using U64=std::uint64_t;auto& v=*static_cast<game_stl::Vector<U64>*>(self);auto* pos=static_cast<U64*>(position);
    const U64 index=v.First?pos-v.First:0,size=v.First?v.Last-v.First:0,oldcap=v.First?v.End-v.First:0,maximum=0x1fffffffffffffffULL;
    if(size==maximum)throw std::length_error("Qword vector size exceeded");
    if(oldcap>maximum-(oldcap>>1))throw std::bad_array_new_length();
    auto capacity=(std::max)(size+1,oldcap+(oldcap>>1));
    const bool pending=foundation::reference_fixup_destinations_in_range(reinterpret_cast<std::uintptr_t>(v.First),oldcap*8);
    const auto copied=pending?oldcap:size;
    // Preserve inactive destinations too. The usual full-vector caller retains
    // the original capacity; a spare-capacity insertion may need one extra slot.
    if(pending)capacity=(std::max)(capacity,oldcap+1);
    auto* fresh=static_cast<U64*>(game_stl::Allocate_Bytes(capacity*8));auto* inserted=fresh+index;*inserted=*static_cast<const U64*>(value);
    if(index)std::memmove(fresh,v.First,index*8);
    if(copied>index)std::memmove(inserted+1,pos,(copied-index)*8);
    const auto old=reinterpret_cast<std::uintptr_t>(v.First),next=reinterpret_cast<std::uintptr_t>(fresh);
    // Both relocation ranges are disjoint old-address ranges, and fresh storage
    // cannot overlap the live old allocation. Preserve saved/context/flag fields.
    foundation::relocate_reference_fixup_destinations(old,index*8,next);
    foundation::relocate_reference_fixup_destinations(old+index*8,(copied-index)*8,next+(index+1)*8);
    if(v.First)game_stl::Deallocate_Bytes(v.First,oldcap*8);
    v={fresh,fresh+size+1,fresh+capacity};return inserted;
}
REIMPL_REPLACE(0x14001ded0,leaf::Insert_Qword_SV);
}
