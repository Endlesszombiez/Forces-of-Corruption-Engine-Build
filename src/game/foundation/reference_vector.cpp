#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "core/hook.hpp"
#include <new>
#include <stdexcept>
namespace {
using U64=std::uint64_t;
using game_stl::Vector;
U64 Growth_TB(U64 capacity,U64 requested,U64 maximum) { if(capacity>maximum-(capacity>>1)) return maximum; const auto grown=capacity+(capacity>>1); return grown<requested?requested:grown; }
// Reference-counted receivers: signature from call sites 140144a27/a83/b03/b93,
// 140144abf/b3f/bcc/bf2 and 140607e77/ed3/f59/ff8/f12/f98/8031.
// Only RCX is defined after preceding calls; return values are ignored (slots 0 and 1).
void Ref_TB(void* object) { if(object) (*reinterpret_cast<void(***)(void*)>(object))[0](object); }
void Release_TB(void* object) { if(object) (*reinterpret_cast<void(***)(void*)>(object))[1](object); }
void** Copy_Refs_TB(void** first,void** last,void** out,bool clear) {
    auto* begin=out;
    try { for(;first!=last;++first,++out) { *out=*first; Ref_TB(*out); } }
    catch(...) { for(auto* p=begin;p!=out;++p) { Release_TB(*p); if(clear) *p=nullptr; } throw; }
    return out;
}
}
namespace leaf {
void* Insert_Ref_Vector_TB(void* self,void* position,const void* value) {
    auto* v=static_cast<Vector<void*>*>(self); auto* pos=static_cast<void**>(position); const auto index=v->First?pos-v->First:0;const U64 size=v->size();const U64 maximum=0x1fffffffffffffffULL;
    if(size==maximum) throw std::length_error("Reference vector size exceeded");
    const auto oldcap=v->capacity(); if(oldcap>maximum-(oldcap>>1)) throw std::bad_array_new_length();
    const auto cap=Growth_TB(oldcap,size+1,maximum);if(cap>maximum) throw std::bad_array_new_length();
    auto* data=static_cast<void**>(game_stl::Allocate_Bytes(cap*8));auto* inserted=data+index;auto* cleanup=inserted+1;
    // Catch funclet 1407e26c0: release constructed range, deallocate, rethrow.
    try { *inserted=*static_cast<void* const*>(value); Ref_TB(*inserted); cleanup=inserted;
        auto* first=v->First;auto* last=v->Last;
        if(pos==last) Copy_Refs_TB(first,last,data,false);
        else { Copy_Refs_TB(first,pos,data,false);cleanup=data; Copy_Refs_TB(pos,v->Last,inserted+1,false); }
    } catch(...) { for(auto* p=cleanup;p!=inserted+1;++p) Release_TB(*p);game_stl::Deallocate_Bytes(data,cap*8);throw; }
    auto* old=v->First;
    if(old) { auto* last=v->Last;for(auto* p=old;p!=last;++p) Release_TB(*p);game_stl::Deallocate_Bytes(v->First,v->capacity()*8); }
    v->First=data;v->Last=data+size+1;v->End=data+cap;return inserted;
}
REIMPL_REPLACE(0x140144900,leaf::Insert_Ref_Vector_TB);
}
