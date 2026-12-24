#include "game/modes/terrain_grid.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/leaf/leaf_jh/leaf_api_jh.hpp"
#include "game/players/color_lookup.hpp"
#include "game/statics/record12_storage.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/component_categories.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/leaf/leaf_ik/leaf_api_ik.hpp"
#include <memory>
#include "game/gameobject/delayed_damage.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/primitive_effects.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/device_state.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/net/connection.hpp"
#include "game/net/packet_sender.hpp"
#include "game/net/network_statistics.hpp"
#include "game/net/callbacks.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_sm.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_pr/leaf_api_pr.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_qc/leaf_api_qc.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>

namespace {
// Original names unknown. Field layouts below are established by the assigned disassembly.
template<class T> struct Dynamic_SM {
    void* Vtable;
    T* Data;
    std::int32_t Count;
    std::uint32_t CapacityFlags;
};
static_assert(offsetof(Dynamic_SM<void*>,Data)==8);
static_assert(offsetof(Dynamic_SM<void*>,Count)==0x10);
static_assert(offsetof(Dynamic_SM<void*>,CapacityFlags)==0x14);
static_assert(sizeof(Dynamic_SM<void*>)==0x18);
struct Cleanup_SM {
    game_stl::String Names[2];
    Dynamic_SM<game_stl::String> Lists[7];
    game_stl::String MoreNames[16];
    Dynamic_SM<game_stl::String> MoreLists[2];
    Dynamic_SM<Dynamic_SM<game_stl::String>> Nested;
    game_stl::String FirstTailName;
    std::uint8_t TailGap[8];
    game_stl::String TailNames[3];
    std::uint8_t Gap[0x18];
    game_stl::String LastName;
};
static_assert(offsetof(Cleanup_SM,Names)==0);
static_assert(offsetof(Cleanup_SM,Lists)==0x40);
static_assert(offsetof(Cleanup_SM,MoreNames)==0xe8);
static_assert(offsetof(Cleanup_SM,MoreLists)==0x2e8);
static_assert(offsetof(Cleanup_SM,Nested)==0x318);
static_assert(offsetof(Cleanup_SM,FirstTailName)==0x330);
static_assert(offsetof(Cleanup_SM,LastName)==0x3d0);
template<std::size_t N> struct Record_SM { std::uint8_t Storage[N]; };
struct Name40_SM { std::uint32_t Tag; std::uint32_t Pad; game_stl::String Name; };
struct Name56_SM { std::uint32_t Values[5]; std::uint32_t Pad; game_stl::String Name; };
struct Flag12_SM { std::uint32_t First,Second; std::uint8_t Flag; std::uint8_t Pad[3]; };
static_assert(sizeof(Name40_SM)==40);
static_assert(offsetof(Name40_SM,Tag)==0);
static_assert(offsetof(Name40_SM,Name)==8);
static_assert(sizeof(Name56_SM)==56);
static_assert(offsetof(Name56_SM,Values)==0);
static_assert(offsetof(Name56_SM,Name)==0x18);
static_assert(sizeof(Flag12_SM)==12);
static_assert(offsetof(Flag12_SM,First)==0);
static_assert(offsetof(Flag12_SM,Second)==4);
static_assert(offsetof(Flag12_SM,Flag)==8);
using V16_SM=game_stl::Vector<Record_SM<16>>;
std::uint64_t Growth_SM(std::uint64_t old,std::uint64_t requested,std::uint64_t limit,bool saturate) {
    if(old>limit-(old>>1)) {
        if(saturate) return limit;
        leaf::Throw_Bad_Array_New_Length_Entry();
    }
    const auto result=(std::max)(old+(old>>1),requested);
    if(result>limit) leaf::Throw_Bad_Array_New_Length_Entry();
    return result;
}
struct Ref_SM { void** Vtable; };
static_assert(offsetof(Ref_SM,Vtable)==0);
struct RefOwner_SM { std::uint8_t Pad[0x40]; Ref_SM Reference; };
static_assert(offsetof(RefOwner_SM,Reference)==0x40);
struct RefRecord16_SM { std::uint64_t Value; RefOwner_SM* Owner; };
struct RefRecord24_SM { std::uint64_t Value; Ref_SM* Owner; std::uint64_t Tail; };
static_assert(sizeof(RefRecord16_SM)==16);
static_assert(offsetof(RefRecord16_SM,Value)==0);
static_assert(offsetof(RefRecord16_SM,Owner)==8);
static_assert(sizeof(RefRecord24_SM)==24);
static_assert(offsetof(RefRecord24_SM,Value)==0);
static_assert(offsetof(RefRecord24_SM,Owner)==8);
static_assert(offsetof(RefRecord24_SM,Tail)==16);
void Retain_SM(Ref_SM* object) { reinterpret_cast<void(*)(void*)>(object->Vtable[0])(object); }
void Release_SM(Ref_SM* object) { reinterpret_cast<void(*)(void*)>(object->Vtable[1])(object); }
}

namespace leaf {
void Destroy_Story_Fields_SM(void* self) {
    auto* s=static_cast<Cleanup_SM*>(self);
    game_stl::Tidy(&s->LastName);
    for(int i=2;i>=0;--i) game_stl::Tidy(&s->TailNames[i]);
    game_stl::Tidy(&s->FirstTailName);
    Destroy_Nested_String_Vector_SG(&s->Nested);
    Tidy_Vector_Of_Strings_IY(&s->MoreLists[1]);
    Tidy_Vector_Of_Strings_IY(&s->MoreLists[0]);
    for(int i=15;i>=0;--i) game_stl::Tidy(&s->MoreNames[i]);
    for(int i=6;i>=0;--i) Tidy_Vector_Of_Strings_IY(&s->Lists[i]);
    game_stl::Tidy(&s->Names[1]);
    game_stl::Tidy(&s->Names[0]);
}
REIMPL_REPLACE(0x14052d9a0,leaf::Destroy_Story_Fields_SM);

std::uint64_t Reallocate_Ref_Records24_SM(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<RefRecord24_SM>*>(self);
    if(count>0xaaaaaaaaaaaaaaa) Throw_Container_Length_RX();
    const auto old=v->size();
    const auto cap=Growth_SM(v->capacity(),count,0xaaaaaaaaaaaaaaa,false);
    auto* data=static_cast<RefRecord24_SM*>(game_stl::Allocate_Bytes(cap*24));
    for(auto n=old;n!=count;++n) data[n]={0,nullptr,0};
    auto* last=v->Last;
    auto* output=data;
    // signature from call site 140584a6b: RCX=stored reference; no other defined argument.
    for(auto* source=v->First;source!=last;++source,++output) {
        output->Value=source->Value;
        output->Owner=source->Owner;
        if(output->Owner) Retain_SM(output->Owner);
        output->Tail=source->Tail;
    }
    if(v->First) {
        last=v->Last;
        // signature from call site 140584adc: RCX=stored reference; slot 1 releases it.
        for(auto* source=v->First;source!=last;++source) if(source->Owner) Release_SM(source->Owner);
        game_stl::Deallocate_Bytes(v->First,v->capacity()*24);
    }
    v->First=data; v->Last=data+count; v->End=data+cap;
    return cap*3;
}
REIMPL_REPLACE(0x140584870,leaf::Reallocate_Ref_Records24_SM);

void* Reallocate_Ref_Records16_SM(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<RefRecord16_SM>*>(self);
    if(count>0xfffffffffffffff) Throw_Container_Length_RX();
    const auto old=v->size();
    const auto cap=Growth_SM(v->capacity(),count,0xfffffffffffffff,false);
    auto* data=static_cast<RefRecord16_SM*>(game_stl::Allocate_Bytes(cap*16));
    for(auto n=old;n!=count;++n) data[n]={0,nullptr};
    auto* last=v->Last;
    auto* output=data;
    // signature from call site 1401047f2: RCX=owner+40; slot 0 retains the member.
    for(auto* source=v->First;source!=last;++source,++output) {
        output->Value=source->Value; output->Owner=source->Owner;
        if(output->Owner) Retain_SM(&output->Owner->Reference);
    }
    if(v->First) {
        last=v->Last;
        // signature from call site 140104860: RCX=owner+40; slot 1 releases the member.
        for(auto* source=v->First;source!=last;++source) if(source->Owner) Release_SM(&source->Owner->Reference);
        game_stl::Deallocate_Bytes(v->First,v->capacity()*16);
    }
    v->First=data; v->Last=data+count; v->End=data+cap;
    return v->End;
}
REIMPL_REPLACE(0x140104630,leaf::Reallocate_Ref_Records16_SM);

void* Insert_Name40_SM(void* self,void* position,void* value) {
    auto* v=static_cast<game_stl::Vector<Name40_SM>*>(self);
    auto* pos=static_cast<Name40_SM*>(position);
    auto* src=static_cast<Name40_SM*>(value);
    const auto index=pos-v->First;
    const auto size=v->size();
    if(size==0x666666666666666) Throw_Container_Length_RX();
    const auto cap=Growth_SM(v->capacity(),size+1,0x666666666666666,false);
    auto* data=static_cast<Name40_SM*>(game_stl::Allocate_Bytes(cap*40));
    auto* result=data+index;
    result->Tag=src->Tag;
    result->Name.Pointer=nullptr; result->Name.Size=0; result->Name.Capacity=0;
    std::memcpy(&result->Name,&src->Name,16);
    std::memcpy(reinterpret_cast<std::uint8_t*>(&result->Name)+16,reinterpret_cast<std::uint8_t*>(&src->Name)+16,16);
    game_stl::Construct_Empty(&src->Name);
    if(pos==v->Last) Move_String_Records40_LU(v->First,v->Last,data);
    else {
        Move_String_Records40_LU(v->First,pos,data);
        Move_String_Records40_LU(pos,v->Last,result+1);
    }
    if(v->First) {
        auto* last=v->Last;
        for(auto* p=v->First;p!=last;++p) foundation::Destroy_Value_String8(p);
        game_stl::Deallocate_Bytes(v->First,v->capacity()*40);
    }
    v->First=data; v->Last=data+size+1; v->End=data+cap;
    return result;
}
REIMPL_REPLACE(0x1403254b0,leaf::Insert_Name40_SM);

void* Insert_Name56_SM(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Name56_SM>*>(self);
    auto* pos=static_cast<Name56_SM*>(position);
    auto* src=static_cast<const Name56_SM*>(value);
    const auto index=pos-v->First;
    const auto size=v->size();
    if(size==0x492492492492492) Throw_Container_Length_RX();
    const auto cap=Growth_SM(v->capacity(),size+1,0x492492492492492,false);
    auto* data=static_cast<Name56_SM*>(game_stl::Allocate_Bytes(cap*56));
    auto release=[cap](Name56_SM* block){game_stl::Deallocate_Bytes(block,cap*56);};
    std::unique_ptr<Name56_SM,decltype(release)> prepared(data,release);
    auto* result=data+index;
    for(int i=0;i<5;++i) result->Values[i]=src->Values[i];
    Copy_String_Construct(&result->Name,&src->Name);
    if(pos==v->Last) Move_Name56_Records_Entry(v->First,v->Last,data);
    else {
        Move_Name56_Records_Entry(v->First,pos,data);
        Move_Name56_Records_Entry(pos,v->Last,result+1);
    }
    if(v->First) {
        auto* last=v->Last;
        for(auto* p=v->First;p!=last;++p) gameobject::Destroy_Delayed_Damage(p);
        game_stl::Deallocate_Bytes(v->First,v->capacity()*56);
    }
    v->First=data; v->Last=data+size+1; v->End=data+cap;prepared.release();
    return result;
}
REIMPL_REPLACE(0x140388100,leaf::Insert_Name56_SM);

void* Insert_Rect32_SM(void* self,void* position,const void* value) {
    using R=Record_SM<32>;
    auto* v=static_cast<game_stl::Vector<R>*>(self);
    auto* pos=static_cast<R*>(position);
    const auto index=pos-v->First, size=static_cast<std::ptrdiff_t>(v->size());
    if(size==0x7ffffffffffffff) Throw_Container_Length_RX();
    const auto cap=Growth_SM(v->capacity(),size+1,0x7ffffffffffffff,false);
    auto* data=static_cast<R*>(game_stl::Allocate_Bytes(cap*32));
    auto* result=data+index;
    Copy_Oriented_Rect_BV(result,value);
    auto* out=data;
    auto* end=v->Last;
    if(pos==end) { for(auto* p=v->First;p!=end;++p,++out) Copy_Oriented_Rect_BV(out,p); }
    else {
        for(auto* p=v->First;p!=pos;++p,++out) Copy_Oriented_Rect_BV(out,p);
        out=result+1; end=v->Last;
        for(auto* p=pos;p!=end;++p,++out) Copy_Oriented_Rect_BV(out,p);
    }
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*32);
    v->First=data; v->Last=data+size+1; v->End=data+cap;
    return result;
}
REIMPL_REPLACE(0x140438330,leaf::Insert_Rect32_SM);

void* Insert_Name_Map64_SM(void* self,void* position,const void* value) {
    using R=Record_SM<64>;
    auto* v=static_cast<game_stl::Vector<R>*>(self);
    auto* pos=static_cast<R*>(position);
    const auto index=pos-v->First, size=static_cast<std::ptrdiff_t>(v->size());
    if(size==0x3ffffffffffffff) Throw_Container_Length_RX();
    const auto cap=Growth_SM(v->capacity(),size+1,0x3ffffffffffffff,true);
    auto* data=static_cast<R*>(Allocate_Count_Records_64_IY(self,cap));
    auto* result=data+index;
    Move_Large_Hash_Map_KZ(self,result,const_cast<void*>(value));
    auto* end=v->Last;
    auto* out=data;
    if(pos==end) {
        for(auto* p=v->First;p!=end;++p,++out) Copy_Name_Nested_Hash_QC(out,p);
    } else {
        for(auto* p=v->First;p!=pos;++p,++out) Move_Large_Hash_Map_KZ(self,out,p);
        out=result+1; end=v->Last;
        for(auto* p=pos;p!=end;++p,++out) Move_Large_Hash_Map_KZ(self,out,p);
    }
    Reset_Name_Map_Vector_KZ(self,data,size+1,cap);
    return result;
}
REIMPL_REPLACE(0x1404e0d70,leaf::Insert_Name_Map64_SM);

void* Insert_Flag12_SM(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Flag12_SM>*>(self);
    auto* pos=static_cast<Flag12_SM*>(position);
    const auto index=pos-v->First, size=static_cast<std::ptrdiff_t>(v->size());
    if(size==0x1555555555555555) Throw_Container_Length_RX();
    const auto cap=Growth_SM(v->capacity(),size+1,0x1555555555555555,true);
    auto* data=static_cast<Flag12_SM*>(statics::Allocate_Record12_Storage(self,cap));
    const auto copy=[](Flag12_SM* d,const Flag12_SM* s) { d->First=s->First; d->Second=s->Second; d->Flag=s->Flag; };
    auto* result=data+index; copy(result,static_cast<const Flag12_SM*>(value));
    auto* out=data; auto* end=v->Last;
    if(pos==end) { for(auto* p=v->First;p!=end;++p,++out) copy(out,p); }
    else {
        for(auto* p=v->First;p!=pos;++p,++out) copy(out,p);
        out=result+1; end=v->Last;
        for(auto* p=pos;p!=end;++p,++out) copy(out,p);
    }
    statics::Adopt_Record12_Storage(self,data,size+1,cap);
    return result;
}
REIMPL_REPLACE(0x14040b550,leaf::Insert_Flag12_SM);

void* Grow_Two_String80_SM(void* self,std::uint64_t count,const std::uint8_t* tag) {
    using R=Record_SM<80>;
    auto* v=static_cast<game_stl::Vector<R>*>(self);
    if(count>0x333333333333333) Throw_Container_Length_RX();
    const auto old=v->size(),cap=Growth_SM(v->capacity(),count,0x333333333333333,false);
    auto* data=static_cast<R*>(game_stl::Allocate_Bytes(cap*80));
    reimpl::original<void*(*)(void*,void*,std::uint64_t,std::uint8_t)>(0x140250620)(self,data+old,count-old,*tag);
    Move_Tagged_Two_String_Records_KK(self,v->First,v->Last,data);
    if(v->First) {
        reimpl::original<void(*)(void*,void*,void*)>(0x14024c6c0)(v->First,v->Last,self);
        game_stl::Deallocate_Bytes(v->First,v->capacity()*80);
    }
    v->First=data; v->Last=data+count; v->End=data+cap;
    return v->End;
}
REIMPL_REPLACE(0x140250a60,leaf::Grow_Two_String80_SM);

void* Insert_Owned80_SM(void* self,void* position,const void* value) {
    using R=Record_SM<80>;
    auto* v=static_cast<game_stl::Vector<R>*>(self);
    auto* pos=static_cast<R*>(position);
    const auto index=pos-v->First, size=static_cast<std::ptrdiff_t>(v->size());
    if(size==0x333333333333333) Throw_Container_Length_RX();
    const auto cap=Growth_SM(v->capacity(),size+1,0x333333333333333,true);
    auto* data=static_cast<R*>(Allocate_Count_Records_80_IY(self,cap));
    auto* result=data+index;
    Copy_Owned_Record_NL(result,value);
    auto* end=v->Last;
    if(pos==end) {
        auto* out=data;
        for(auto* p=v->First;p!=end;++p,++out) Copy_Owned_Record_NL(out,p);
    } else {
        Move_Plan_Records_NF(self,v->First,pos,data);
        Move_Plan_Records_NF(self,pos,v->Last,result+1);
    }
    Adopt_Marshaller_Record_Storage_Entry(self,data,size+1,cap);
    return result;
}
REIMPL_REPLACE(0x140729200,leaf::Insert_Owned80_SM);

void Insert_Qword_Range_SM(void* self,void* position,const void* first,const void* last) {
    auto* v=static_cast<game_stl::Vector<std::uint64_t>*>(self);
    auto* pos=static_cast<std::uint64_t*>(position);
    auto* source=static_cast<const std::uint64_t*>(first);
    const auto count=static_cast<const std::uint64_t*>(last)-source;
    if(count==0) return;
    auto* old=v->First; auto* end=v->Last;
    const auto bytes=static_cast<std::size_t>(count)*8;
    if(static_cast<std::uint64_t>(count)>static_cast<std::uint64_t>(v->End-end)) {
        const auto size=v->size();
        if(static_cast<std::uint64_t>(count)>0x1fffffffffffffff-size) Throw_Container_Length_RX();
        const auto cap=Growth_SM(v->capacity(),size+count,0x1fffffffffffffff,true);
        auto* data=static_cast<std::uint64_t*>(Allocate_Count_Qwords_IY(self,cap));
        const auto index=pos-old;
        std::memmove(data+index,source,bytes);
        if(count==1 && pos==end) std::memmove(data,old,static_cast<std::size_t>(end-old)*8);
        else {
            std::memmove(data,old,static_cast<std::size_t>(pos-old)*8);
            std::memmove(data+index+count,pos,static_cast<std::size_t>(end-pos)*8);
        }
        Reset_Vector_Qwords_IY(self,data,size+count,cap);
    } else {
        const auto tail=end-pos;
        if(count<tail) {
            auto* middle=end-count;
            std::memmove(end,middle,bytes);
            v->Last=end+count;
            std::memmove(pos+count,pos,static_cast<std::size_t>(middle-pos)*8);
            std::memmove(pos,source,bytes);
        } else {
            std::memmove(pos+count,pos,static_cast<std::size_t>(tail)*8);
            v->Last=pos+count+tail;
            std::memmove(pos,source,bytes);
        }
    }
}
REIMPL_REPLACE(0x1406be0c0,leaf::Insert_Qword_Range_SM);

void* Reset_Storage16_SM(void* self,std::uint64_t count) {
    auto* v=static_cast<V16_SM*>(self);
    if(count>0xfffffffffffffff) Throw_Container_Length_RX();
    const auto cap=Growth_SM(v->capacity(),count,0xfffffffffffffff,true);
    if(v->First) {
        game_stl::Deallocate_Bytes(v->First,v->capacity()*16);
        v->First=nullptr; v->Last=nullptr; v->End=nullptr;
    }
    auto* data=static_cast<Record_SM<16>*>(game_stl::Allocate_Bytes(cap*16));
    v->First=data; v->Last=data; v->End=data+cap;
    return v->End;
}
REIMPL_REPLACE(0x14002d360,leaf::Reset_Storage16_SM);
}

namespace {
std::int32_t Capacity_SM(std::uint32_t bits) { return static_cast<std::int32_t>(bits*2)>>1; }
void Free_Dynamic_SM(void* data,std::uint32_t flags) {
    if(flags&0x80000000) {
        HeapFree(GetProcessHeap(),0,data);
    } else game_stl::Game_Delete(data,0);
}
void** New_Dynamic_SM(std::int32_t count,std::uint32_t flags) {
    const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
    if(flags&0x80000000) {
        return static_cast<void**>(HeapAlloc(GetProcessHeap(),0,n*8));
    }
    return static_cast<void**>(game_stl::Game_New(n>UINT64_MAX/8?UINT64_MAX:n*8));
}
void Append_Dynamic_SM(Dynamic_SM<void*>& v,void* value) {
    const auto cap=Capacity_SM(v.CapacityFlags);
    if(v.Count>=cap) {
        const auto requested=static_cast<std::int32_t>(static_cast<std::uint32_t>(cap)+(std::max)(cap/10,10));
        if(requested==0) {
            if(v.Data) { Free_Dynamic_SM(v.Data,v.CapacityFlags); v.Data=nullptr; v.CapacityFlags&=0x80000000; v.Count=0; }
        } else if(!v.Data) {
            v.Data=New_Dynamic_SM(requested,v.CapacityFlags);
            v.CapacityFlags=(v.CapacityFlags&0x80000000)|(static_cast<std::uint32_t>(requested)&0x7fffffff);
            v.Count=0;
        } else {
            void** data;
            if(v.CapacityFlags&0x80000000) {
                data=static_cast<void**>(HeapReAlloc(GetProcessHeap(),0,v.Data,static_cast<std::uint64_t>(static_cast<std::int64_t>(requested))*8));
            } else {
                data=New_Dynamic_SM(requested,v.CapacityFlags);
                for(std::int32_t i=0;i<(std::min)(requested,cap);++i) data[i]=v.Data[i];
                game_stl::Game_Delete(v.Data,0);
            }
            v.Data=data;
            v.CapacityFlags=(v.CapacityFlags&0x80000000)|(static_cast<std::uint32_t>(requested)&0x7fffffff);
            v.Count=(std::min)(v.Count,requested);
        }
    }
    v.Data[v.Count++]=value;
}
struct Plot_SM { std::uint8_t Pad[0x640]; game_stl::String Name; };
static_assert(offsetof(Plot_SM,Name)==0x640);
struct Event_SM {
    std::uint8_t Pad[0x18]; game_stl::String Name;
    std::uint8_t Gap[0x1f0]; Plot_SM* Plot;
    std::uint8_t Gap2[0xe0];
    Dynamic_SM<Dynamic_SM<game_stl::String>> Names;
    Dynamic_SM<Dynamic_SM<void*>> Dependencies;
    Dynamic_SM<void*> Dependants;
};
static_assert(offsetof(Event_SM,Name)==0x18);
static_assert(offsetof(Event_SM,Plot)==0x228);
static_assert(offsetof(Event_SM,Names)==0x310);
static_assert(offsetof(Event_SM,Dependencies)==0x328);
static_assert(offsetof(Event_SM,Dependants)==0x340);
struct Player_SM { std::uint8_t Pad[0x28]; game_stl::WString Name; std::uint32_t Pad48; std::int32_t Id; std::uint8_t Gap[0x12]; std::uint8_t Active; };
static_assert(offsetof(Player_SM,Name)==0x28);
static_assert(offsetof(Player_SM,Id)==0x4c);
static_assert(offsetof(Player_SM,Active)==0x62);
std::int32_t Player_Count_SM() {
    return static_cast<std::int32_t>((*::players::Alternate_Field<std::intptr_t,0x8>()-*::players::Alternate_Field<std::intptr_t>())>>3);
}
Player_SM* Player_At_SM(std::int32_t index) {
    return ::players::Native_Index_Lookup<Player_SM*(*)(void*,std::int32_t)>()(::players::Alternate_Field<void>(),index);
}
struct WordRecord40_SM { std::uint64_t Word; std::uint32_t Values[7]; std::uint32_t Pad; };
static_assert(sizeof(WordRecord40_SM)==40);
static_assert(offsetof(WordRecord40_SM,Word)==0);
static_assert(offsetof(WordRecord40_SM,Values)==8);
}

namespace leaf {
void Compute_Event_Dependencies_SM(void* self) {
    auto* event=static_cast<Event_SM*>(self);
    for(std::int32_t i=0;i<event->Names.Count;++i) {
        auto* names=&event->Names.Data[i];
        Dynamic_SM<void*> found{};struct Found_Guard{Dynamic_SM<void*>& Value;~Found_Guard(){if(Value.Data)Free_Dynamic_SM(Value.Data,Value.CapacityFlags);}}guard{found};
        for(std::int32_t j=0;j<names->Count;++j) {
            auto* result=reinterpret_cast<void*>(Find_Upper_Name_Entry(event->Plot,names->Data[j].c_str()));
            if(!result) Debug_Printf("\015\012ERROR!  Story event - Unable to find event %s in event %s, plot %s\015\012",names->Data[j].c_str(),event->Name.c_str(),event->Plot->Name.c_str());
            else Append_Dynamic_SM(found,result);
        }
        auto& deps=event->Dependencies;
        const auto cap=Capacity_SM(deps.CapacityFlags);
        if(deps.Count>=cap) Resize_Story_Event_Vectors_PR(&deps,cap+(std::max)(cap/10,10),0,1);
        auto* dest=&deps.Data[deps.Count++];
        if(dest!=&found) {
            if(dest->Data) { Free_Dynamic_SM(dest->Data,dest->CapacityFlags); dest->Data=nullptr; dest->Count=0; }
            dest->CapacityFlags=found.CapacityFlags;
            const auto n=Capacity_SM(found.CapacityFlags);
            if(n!=0) {
                dest->Data=New_Dynamic_SM(n,found.CapacityFlags);
                dest->CapacityFlags=(dest->CapacityFlags&0x80000000)|(static_cast<std::uint32_t>(n)&0x7fffffff);
                dest->Count=0;
                for(std::int32_t j=0;j<found.Count;++j) dest->Data[j]=found.Data[j];
                dest->Count=found.Count;
            }
        }
    }
    Destroy_Nested_String_Vector_OZ(&event->Names);
    for(std::int32_t i=0;i<event->Dependencies.Count;++i) {
        auto* base=event->Dependencies.Data;
        for(std::int32_t j=0;j<base[i].Count;++j) {
            auto* dependency=static_cast<Event_SM*>(base[i].Data[j]);
            if(!dependency) Story_Log_Printf_NL("ERROR!  Compute_Dependants has come across an invalid dependant for %s in plot %s\015\012",event->Name.c_str(),event->Plot->Name.c_str());
            else {
                auto& dependants=dependency->Dependants;
                std::int32_t k=0;
                for(;k<dependants.Count;++k) if(dependants.Data[k]==self) break;
                if(k==dependants.Count) {
                    const auto cap=Capacity_SM(dependants.CapacityFlags);
                    if(dependants.Count>=cap) Resize_Pointer_Vector_BV(&dependants,static_cast<std::uint32_t>(cap+(std::max)(cap/10,10)),0,1);
                    dependants.Data[dependants.Count]=self;
                    ++dependants.Count;
                }
            }
        }
    }
}
REIMPL_REPLACE(0x140452d70,leaf::Compute_Event_Dependencies_SM);

std::uint32_t Receive_Load_Progress_SM() {
    Dynamic_SM<void*> packets{};
    bool pending=false;
    if(Player_Count_SM()>0) {
        const float threshold=(0x1.f5c29p-1f);
        const float divisor=(0x1.8f999ap+6f);
        const float one=(1.0f);
        for(std::int32_t i=0;i<Player_Count_SM();++i) {
            auto* player=Player_At_SM(i);
            if(!player||!player->Active) continue;
            if(player->Id==Current_Pointer_Field_4C(::players::Alternate_Field<void>())) continue;
            auto* connection=net::Manager_By_Id<void>(net::Primary_Connections(),player->Id);
            if(!connection) continue;
            for(;;) {
                auto* packet=Pop_Filtered_Packet_PG(connection,net::Packet_Filter(net::PacketFilterId::Kind7));
                if(!packet) packet=leaf::Pop_Connection_Reliable(connection,net::Packet_Filter(net::PacketFilterId::Kind7));
                if(!packet) break;
                Append_Dynamic_SM(packets,packet);
                if(net::Consume_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind7),packet)) {
                    Debug_Printf("Received load progress packet from player %ls\012",player->Name.c_str());
                    auto bits=static_cast<BitStreamClass*>(packet)->BitStreamClass::Read_Bits(16);
                    float amount=static_cast<float>(static_cast<std::int16_t>(bits))/divisor;
                    amount=amount<one?amount:one;
                    amount=amount>0.0f?amount:0.0f;
                    if(reimpl::original<bool(*)(float,std::int32_t)>(0x14008e930)(amount,player->Id)&&threshold>amount) pending=true;
                }
            }
        }
        while(packets.Count!=0) {
            net::Return_Packet(net::Primary_Packet_Pool(),packets.Data[0]);
            --packets.Count;
            if(packets.Count>0) {
                if(packets.CapacityFlags&0x80000000) std::memmove(packets.Data,packets.Data+1,static_cast<std::size_t>(packets.Count)*8);
                else for(std::int32_t i=0;i<packets.Count;++i) packets.Data[i]=packets.Data[i+1];
            }
        }
        if(packets.Data) Free_Dynamic_SM(packets.Data,packets.CapacityFlags);
    }
    return pending?1u:0u;
}
REIMPL_REPLACE(0x1400ca620,leaf::Receive_Load_Progress_SM);

void Send_Load_Progress_SM(float amount) {
    const auto quantized=_mm_cvttss_si32(_mm_set_ss(amount*((0x1.906666p+6f))));
    for(std::int32_t i=0;i<Player_Count_SM();++i) {
        auto* player=Player_At_SM(i);
        if(!player||!player->Active) continue;
        if(player->Id==Current_Pointer_Field_4C(::players::Alternate_Field<void>())) continue;
        auto* packet=Acquire_Packet_PO(net::Primary_Packet_Pool(),0);
        if(!packet) continue;
        // signature from call site 1400ca4e9: RCX=packet, slot 0; other registers volatile.
        reinterpret_cast<void(*)(void*)>((*static_cast<void***>(packet))[0])(packet);
        net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind7),packet);
        static_cast<BitStreamClass*>(packet)->BitStreamClass::Write_Bits(static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(quantized))),16);
        auto* connection=net::Manager_By_Id<void>(net::Primary_Connections(),player->Id);
        if(!connection) continue;
        const float one=(1.0f),epsilon=(0x1.a36e2ep-14f);
        const bool reliable=epsilon>amount-one && epsilon>one-amount;
        const double percentage=static_cast<double>(amount*((100.0f)));
        Debug_Printf(reimpl::at<const char>(reliable?0x140815ba0:0x140815be0),percentage,player->Name.c_str());
        if(reliable) leaf::Query_Connection_Reliable(connection,packet,nullptr);
        else {
            Send_Connection_Message(connection,packet);
            net::Return_Packet(net::Primary_Packet_Pool(),packet);
        }
    }
}
REIMPL_REPLACE(0x1400ca410,leaf::Send_Load_Progress_SM);

void Move_Word_Records40_SM(void* self,std::int32_t destination,std::int32_t source,std::uint32_t count) {
    auto* v=static_cast<Dynamic_SM<WordRecord40_SM>*>(self);
    if(count==0) return;
    if(v->CapacityFlags&0x80000000) {
        std::memmove(v->Data+destination,v->Data+source,static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(count)))*40);
        return;
    }
    if(static_cast<std::int32_t>(count)<=0) return;
    std::int64_t src=source,dst=destination,step=1;
    if(destination>source) {
        src=static_cast<std::int32_t>(static_cast<std::uint32_t>(source)+count)-std::int64_t{1};
        dst=static_cast<std::int32_t>(static_cast<std::uint32_t>(destination)+count)-std::int64_t{1};
        step=-1;
    }
    for(std::uint64_t i=0;i<count;++i,src+=step,dst+=step) {
        auto* d=v->Data+dst; auto* s=v->Data+src;
        Copy_Word_RW(d,s);
        for(int j=0;j<7;++j) d->Values[j]=s->Values[j];
    }
}
REIMPL_REPLACE(0x14021eb10,leaf::Move_Word_Records40_SM);
}

namespace {
struct Count16_SM { std::uint8_t Pad[0x10]; std::int32_t Count; std::uint32_t Gap; void* Objects; };
static_assert(offsetof(Count16_SM,Count)==0x10);
static_assert(offsetof(Count16_SM,Objects)==0x18);
struct Context28_SM { std::uint8_t Pad[0x28]; Context28_SM* Context; };
static_assert(offsetof(Context28_SM,Context)==0x28);
struct Context40_SM { std::uint8_t Pad[0x40]; Context28_SM* Context; };
static_assert(offsetof(Context40_SM,Context)==0x40);
struct EvalContext_SM { std::uint8_t Pad[0x58]; Context40_SM* Context; };
static_assert(offsetof(EvalContext_SM,Context)==0x58);
struct EvalObject_SM { std::uint8_t Pad[0x98]; void* Object; };
static_assert(offsetof(EvalObject_SM,Object)==0x98);
struct Position_SM { std::uint8_t Pad[0x78]; float X,Y,Z; };
static_assert(offsetof(Position_SM,X)==0x78);
static_assert(offsetof(Position_SM,Y)==0x7c);
static_assert(offsetof(Position_SM,Z)==0x80);
struct OwnerKey_SM { std::uint8_t Pad[0x68]; void* Key; };
static_assert(offsetof(OwnerKey_SM,Key)==0x68);
struct OwnerId_SM { std::uint8_t Pad[0x4c]; std::int32_t Id; };
static_assert(offsetof(OwnerId_SM,Id)==0x4c);
struct ResultList_SM { std::uint8_t Pad[8]; void** Data; std::int32_t Count; };
static_assert(offsetof(ResultList_SM,Data)==8);
static_assert(offsetof(ResultList_SM,Count)==0x10);
struct TreeNode_SM {
    TreeNode_SM *Left,*Parent,*Right;
    std::uint8_t Color,Nil; std::uint8_t Pad[6];
    game_stl::String Key;
    std::uint64_t Value;
};
static_assert(offsetof(TreeNode_SM,Left)==0);
static_assert(offsetof(TreeNode_SM,Parent)==8);
static_assert(offsetof(TreeNode_SM,Right)==0x10);
static_assert(offsetof(TreeNode_SM,Color)==0x18);
static_assert(offsetof(TreeNode_SM,Nil)==0x19);
static_assert(offsetof(TreeNode_SM,Key)==0x20);
static_assert(offsetof(TreeNode_SM,Value)==0x40);
static_assert(sizeof(TreeNode_SM)==0x48);
struct Tree_SM { TreeNode_SM* Head; std::uint64_t Size; };
static_assert(offsetof(Tree_SM,Head)==0);
static_assert(offsetof(Tree_SM,Size)==8);
struct TreeLocation_SM { TreeNode_SM* Parent; std::uint32_t Left; std::uint32_t Pad; };
static_assert(sizeof(TreeLocation_SM)==16);
struct StoryReward_SM { std::uint8_t Pad[0x50]; game_stl::String Name; };
static_assert(offsetof(StoryReward_SM,Name)==0x50);
struct GlobalStory_SM { std::uint8_t Pad[0xa0]; std::uint8_t Map[1]; };
static_assert(offsetof(GlobalStory_SM,Map)==0xa0);
struct ColorDialog_SM { std::uint8_t Pad[0x70]; std::uint8_t Key[8]; std::uint8_t Gap[0x18]; std::int32_t ColorIndex; };
static_assert(offsetof(ColorDialog_SM,Key)==0x70);
static_assert(offsetof(ColorDialog_SM,ColorIndex)==0x90);
struct TerrainOwner_SM { std::uint8_t Pad[0x338]; void* Terrain; };
static_assert(offsetof(TerrainOwner_SM,Terrain)==0x338);
struct TerrainCell_SM { std::uint8_t Pad[0x18]; std::uint16_t X,Y; };
static_assert(sizeof(TerrainCell_SM)==0x1c);
static_assert(offsetof(TerrainCell_SM,X)==0x18);
static_assert(offsetof(TerrainCell_SM,Y)==0x1a);
}

namespace leaf {
bool Evaluate_Frame_Time_SM(void*,void* context,double* output) {
    auto* global=*engine::modes::Manager_Field<Count16_SM*,0x38>();
    std::int32_t count=global?global->Count:0;
    auto* c=static_cast<EvalContext_SM*>(context);
    if(c->Context && c->Context->Context && c->Context->Context->Context) {
        if(Find_Global_Child_SF(c->Context->Context->Context)) {
            auto* found=static_cast<Count16_SM*>(Find_Global_Child_SF(c->Context->Context->Context));
            count=found->Count;
        }
    }
    *output=static_cast<double>(*engine::simulation::Synchronizer_Field<float,0x24>())*static_cast<double>(count);
    return true;
}
REIMPL_REPLACE(0x1406e1f20,leaf::Evaluate_Frame_Time_SM);

bool Evaluate_Nearest_Enemy_SM(void* self,void* context,double* output) {
    auto* object=static_cast<EvalObject_SM*>(self)->Object;
    if(!object) return false;
    auto* holder=static_cast<EvalContext_SM*>(context)->Context->Context;
    auto* found=static_cast<Count16_SM*>(Find_Global_Child_SF(holder->Context));
    if(!found) return false;
    float point[3]={0,0,0};
    auto* list=static_cast<ResultList_SM*>(Filter_Objects_KX(found->Objects,3,-1,-1,point,0.0f,INT32_MAX,-1));
    if(!list) return false;
    const auto count=static_cast<std::int64_t>(list->Count);
    const auto* origin=static_cast<Position_SM*>(object);
    const float x=origin->X,y=origin->Y,z=origin->Z;
    auto* owner=reinterpret_cast<OwnerKey_SM*>(holder->Context->Context->Context);
    void* key=owner->Key;
    double distance=-1.0;
    for(std::int64_t i=0;i<count;++i) {
        auto* target=list->Data[i];
        if(!target) continue;
        // signature from call site 14065be41: RCX=target, EDX=category 3; RAX consumed as pointer.
        auto method=reinterpret_cast<void*(*)(void*,std::uint32_t)>((*static_cast<void***>(target))[2]);
        void* category=method(target,3);
        auto* targetKey=reimpl::original<void*(*)(void*,void*)>(0x1403f85e0)(category,target);
        auto* targetOwner=leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),targetKey);
        auto* thisOwner=reinterpret_cast<OwnerId_SM*>(leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),key));
        if(leaf_f::Get_Flag_Is_One(reinterpret_cast<leaf_f::FlagTableOwner*>(targetOwner),thisOwner->Id)) continue;
        const auto* pos=static_cast<Position_SM*>(target);
        const float dx=pos->X-x,dy=pos->Y-y,dz=pos->Z-z;
        const float squared=(dy*dy+dx*dx)+dz*dz;
        const double candidate=static_cast<double>(foundation::Square_Root(squared));
        if(distance==-1.0 || distance>candidate) distance=candidate;
    }
    const double divisor=static_cast<double>(*engine::config::Game_Constants_Field<float,0x108>());
    if(divisor==0.0) return false;
    distance/=divisor;
    // MINSD returns its second operand on unordered comparisons.
    *output=0.0>distance?0.0:(1.0<distance?1.0:distance);
    return true;
}
REIMPL_REPLACE(0x14065bd10,leaf::Evaluate_Nearest_Enemy_SM);

void* Get_Or_Insert_String_Value_SM(void* self,void* key) {
    auto* tree=static_cast<Tree_SM*>(self);
    auto* text=static_cast<game_stl::String*>(key);
    auto* head=tree->Head;
    auto* node=head->Parent;
    auto* lower=head;
    TreeLocation_SM location{node,0,0};
    if(!node->Nil) {
        const auto size=text->Size,capacity=text->Capacity;
        do {
            location.Parent=node;
            const char* rhs=capacity>=16?text->Pointer:text->Buffer;
            const auto n=node->Key.Size;
            const int cmp=std::memcmp(node->Key.c_str(),rhs,static_cast<std::size_t>((std::min)(size,n)));
            if(cmp>0 || (cmp==0 && n>=size)) {
                lower=node; location.Left=1; node=node->Left;
            } else { location.Left=0; node=node->Right; }
        } while(!node->Nil);
    }
    if(lower->Nil || String_Less_Skip_First_IY(self,key,&lower->Key)) {
        if(tree->Size==0x38e38e38e38e38e) Throw_Vector_Too_Long_RZ();
        auto* inserted=static_cast<TreeNode_SM*>(game_stl::Game_New(0x48));
        Copy_String_Construct(&inserted->Key,key);
        inserted->Value=0; inserted->Left=head; inserted->Parent=head; inserted->Right=head;
        inserted->Color=0; inserted->Nil=0;
        lower=static_cast<TreeNode_SM*>(Insert_Tree_Node_QI(self,&location,inserted));
    }
    return &lower->Value;
}
REIMPL_REPLACE(0x1403f3610,leaf::Get_Or_Insert_String_Value_SM);

void Reward_Story_Elements_SM(void* self) {
    const auto* name=&static_cast<StoryReward_SM*>(self)->Name;
    const auto size=name->Size;
    if(size==0) return;
    if(0x7fffffffffffffff-size<4) Throw_Vector_Too_Long_RW();
    game_stl::String file{};
    const auto length=size+4;
    file.Size=length; file.Capacity=15;
    char* data=file.Buffer;
    if(length>15) {
        auto cap=length|15;
        if(cap>0x7fffffffffffffff) cap=0x7fffffffffffffff;
        else cap=(std::max)(cap,std::uint64_t{22});
        file.Capacity=cap;
        file.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(cap+1));
        data=file.Pointer;
    }
    std::memmove(data,name->c_str(),static_cast<std::size_t>(size));
    data[size]='.'; data[size+1]='x'; data[size+2]='m'; data[size+3]='l'; data[length]=0;
    Story_Log_Printf_NL("STORY REWARD - STORY ELEMENTS %s\015\012",file.c_str());
    auto* global=*engine::modes::Manager_Field<GlobalStory_SM*,0x38>();
    reimpl::original<bool(*)(void*,const void*)>(0x140326430)(global->Map,&file);
    game_stl::Tidy(&file);
}
REIMPL_REPLACE(0x1404624e0,leaf::Reward_Story_Elements_SM);

void Update_Player_List_Color_SM(void* self) {
    auto* dialog=static_cast<ColorDialog_SM*>(self);
    auto* value=static_cast<const float*>(players::Lookup_Color(dialog->ColorIndex));
    float color[4]; Copy_Float4(color,value);
    game_stl::String name{};
    std::memcpy(name.Buffer,"IDC_PLAYER_LIST",15);
    name.Buffer[15]=0; name.Size=15; name.Capacity=15;
    const auto key=Hash_Six_Byte_Key_RY(dialog->Key);
    Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a116b0),
        reinterpret_cast<const std::string*>(&name),self,key,color,color,0,0,1,0);
    game_stl::Tidy(&name);

}
REIMPL_REPLACE(0x1400b3830,leaf::Update_Player_List_Color_SM);

std::uint32_t Load_Terrain_Colors_SM(void* self,void* reader) {
    auto* owner=static_cast<TerrainOwner_SM*>(self);
    const auto height=engine::modes::Terrain_Grid().Width;
    const auto width=engine::modes::Terrain_Grid().Height;
    const auto cells=static_cast<std::int32_t>(static_cast<std::uint32_t>(height)*static_cast<std::uint32_t>(width));
    const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(cells));
    auto* data=reimpl::original<std::uint32_t*(*)(std::uint64_t)>(0x140769c9c)(n>UINT64_MAX/4?UINT64_MAX:n*4);
    const auto success=reimpl::original<bool(*)(void*,void*,std::uint32_t,bool)>(0x140220730)(reader,data,static_cast<std::uint32_t>(cells)*4,false);
    auto* in=data;
    for(std::int32_t x=0;x<width;++x) {
        if(height<=0) continue;
        auto index=static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(height-1)*static_cast<std::uint32_t>(width)+static_cast<std::uint32_t>(x)));
        const auto stride=static_cast<std::int64_t>(static_cast<std::int32_t>(0u-static_cast<std::uint32_t>(width)));
        for(std::int32_t y=0;y<height;++y,index+=stride) {
            auto* cell=reinterpret_cast<TerrainCell_SM*>(engine::modes::Terrain_Grid().Cells)+index;
            if(!cell) continue;
            Set_Owner_Flags_SC(cell,*in++,1);
            if(owner->Terrain) {
                const auto* point=static_cast<const float*>(Scale_Word_Pair_LU(reinterpret_cast<void*>(&engine::modes::Terrain_Grid()),cell));
                const float px=point[0],py=point[1];
                const auto color=Terrain_Cell_Color_CI(self,cell->X,cell->Y);
                std::int32_t gx,gy;
                if(Coordinates_To_Grid_KO(owner->Terrain,px+0.5f,py+0.5f,&gx,&gy)) {
                    reimpl::original<void(*)(void*,std::int32_t,std::int32_t,std::uint32_t)>(0x140136120)(owner->Terrain,gx,gy,color);
                }
            }
        }
    }
    game_stl::Game_Delete(data,0);
    Update_Terrain_Region_RG(owner->Terrain,0,0,width,height,0,0,1);
    engine::modes::Collision_Grid().Dirty=1;
    auto* singleton=reimpl::original<void*(*)()>(0x1403b7cb0)();
    reimpl::original<void(*)(void*)>(0x1405a17d0)(singleton);
    return success?1u:0u;
}
REIMPL_REPLACE(0x1403b9cc0,leaf::Load_Terrain_Colors_SM);
}

#include "game/render/model_hierarchy.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include <d3d9.h>

namespace {
template<class F> F Slot_SM(void* object,std::size_t slot) {
    return (*reinterpret_cast<F**>(object))[slot];
}
// Tree and list layouts from 14034d1d0.
struct ShellList_SM { ShellList_SM* Next; ShellList_SM* Previous; void* Value; };
struct ShellCategory_SM { ShellList_SM* Head; std::uint64_t Size; game_stl::String Name; };
struct ShellNode_SM { ShellNode_SM* Left; ShellNode_SM* Parent; ShellNode_SM* Right; std::uint8_t Color,Nil; std::uint8_t Gap[14]; void* Value; };
struct ShellValue_SM { void* Vtable; std::uint8_t Gap08[0x78]; game_stl::String* Name; std::uint8_t Gap88[0x18]; std::int32_t Index,Enabled; };
struct ShellTarget_SM { std::uint8_t Gap[0xc8]; void* Model; };
static_assert(offsetof(ShellList_SM,Value)==0x10);
static_assert(offsetof(ShellCategory_SM,Name)==0x10);
static_assert(offsetof(ShellNode_SM,Nil)==0x19);
static_assert(offsetof(ShellNode_SM,Value)==0x28);
static_assert(offsetof(ShellValue_SM,Name)==0x80);
static_assert(offsetof(ShellValue_SM,Index)==0xa0);
static_assert(offsetof(ShellValue_SM,Enabled)==0xa4);
static_assert(offsetof(ShellTarget_SM,Model)==0xc8);
struct GroupRecord_SM { void* Object; std::uint64_t Other; };
struct GroupMember_SM { std::uint8_t Gap00[0x58]; std::int32_t Owner; std::uint8_t Gap5c[0x254]; GroupMember_SM* Linked; std::uint8_t Gap2b8[0x90]; std::uint8_t Kind; std::uint8_t Gap349[0x6b]; std::uint8_t Active; };
struct Group_SM { void* Vtable; void* Callback; std::uint8_t Gap10[8]; GroupRecord_SM* FirstRecord; GroupRecord_SM* LastRecord; void* EndRecord; GroupMember_SM** FirstMember; GroupMember_SM** LastMember; void* EndMember; GroupMember_SM* Selected; };
static_assert(offsetof(Group_SM,Callback)==8);
static_assert(offsetof(Group_SM,FirstRecord)==0x18);
static_assert(offsetof(Group_SM,LastRecord)==0x20);
static_assert(offsetof(Group_SM,FirstMember)==0x30);
static_assert(offsetof(Group_SM,LastMember)==0x38);
static_assert(offsetof(Group_SM,Selected)==0x48);
static_assert(offsetof(GroupMember_SM,Owner)==0x58);
static_assert(offsetof(GroupMember_SM,Linked)==0x2b0);
static_assert(offsetof(GroupMember_SM,Kind)==0x348);
static_assert(offsetof(GroupMember_SM,Active)==0x3b4);
struct TextureNode_SM { TextureNode_SM* Next; std::uint8_t Gap[0x28]; void* Object; };
struct TextureOwner_SM { std::uint8_t Gap[0x58]; TextureNode_SM* Head; };
static_assert(offsetof(TextureNode_SM,Object)==0x30);
static_assert(offsetof(TextureOwner_SM,Head)==0x58);
struct Bloom_SM { std::uint8_t Gap[0x21]; std::uint8_t Enabled; std::uint8_t Gap22[2]; float Cutoff,Strength,Size; };
struct BloomTarget_SM { std::uint8_t Gap[0x38]; void* Texture; };
static_assert(offsetof(Bloom_SM,Enabled)==0x21);
static_assert(offsetof(Bloom_SM,Cutoff)==0x24);
static_assert(offsetof(Bloom_SM,Strength)==0x28);
static_assert(offsetof(Bloom_SM,Size)==0x2c);
static_assert(offsetof(BloomTarget_SM,Texture)==0x38);
}
namespace leaf {
void Resolve_Shell_References_SM(void* self) {
    auto* sentinel=reinterpret_cast<ShellList_SM*>(engine::ui::Component_Categories(engine::ui::Command_Bar()).Head);
    for(auto* category=sentinel->Next;category!=sentinel;category=category->Next) {
        auto* payload=static_cast<ShellCategory_SM*>(category->Value);
        if(std::memcmp(payload->Name.c_str(),"Shells\000",7)!=0) continue;
        auto* tree=static_cast<ShellNode_SM**>(self);
        for(auto* node=(*tree)->Left;node!=*tree;) {
            auto* value=static_cast<ShellValue_SM*>(node->Value);
            if(value->Enabled) {
                for(auto* item=payload->Head->Next;item!=payload->Head;item=item->Next) {
                    auto* target=static_cast<ShellTarget_SM*>(item->Value);
                    if(!target) continue;
                    const char* name=value->Name && value->Name->Size?value->Name->c_str():nullptr;
                    if(*name==0 || !target->Model) continue;
                    if(!game::Get_Hierarchy_Model(target->Model)) continue;
                    const auto index=Find_Owner_String_Index_RW(game::Get_Hierarchy_Model(target->Model),name);
                    if(index==-1) continue;
                    value->Index=index;
                    // signature from call site 14034d2fd: rcx=value, rdx=target; result unused, slot 1.
                    Slot_SM<void(*)(void*,void*)>(value,1)(value,target);
                    break;
                }
            }
            if(node->Right->Nil) {
                auto* parent=node->Parent;
                while(!parent->Nil && node==parent->Right) { node=parent; parent=parent->Parent; }
                node=parent;
            } else { node=node->Right; while(!node->Left->Nil) node=node->Left; }
        }
        sentinel=reinterpret_cast<ShellList_SM*>(engine::ui::Component_Categories(engine::ui::Command_Bar()).Head);
    }
}
REIMPL_REPLACE(0x14034d1d0,leaf::Resolve_Shell_References_SM);

void Remove_Group_Object_SM(void* self,void* removed) {
    if(!removed) return;
    auto* group=static_cast<Group_SM*>(self);
    if(group->Selected==removed) group->Selected=nullptr;
    // signature from call site 1406ab4fa: rcx=self, untouched incoming rdx=removed; al tested, slot 3.
    if(!Slot_SM<bool(*)(void*,void*)>(self,3)(self,removed)) return;
    auto* member=group->FirstMember;
    while(member!=group->LastMember && *member!=removed) ++member;
    if(member==group->LastMember) return;
    std::memmove(member,member+1,static_cast<std::size_t>(group->LastMember-member-1)*8);
    --group->LastMember;
    for(auto* record=group->FirstRecord;record!=group->LastRecord;) {
        bool erase=record->Object==nullptr;
        if(!erase) {
            // signature from call site 1406ab586: rcx=record object, rdx=removed; slot 10, result unused.
            Slot_SM<void(*)(void*,void*)>(record->Object,10)(record->Object,removed);
            // signature from call site 1406ab58f: rcx reloaded; al compared to 1, slot 8.
            erase=Slot_SM<std::uint8_t(*)(void*)>(record->Object,8)(record->Object)==1;
            if(erase) {
                // signature from call site 1406ab59c: only rcx defined, result unused, slot 9.
                Slot_SM<void(*)(void*)>(record->Object,9)(record->Object);
                // Deleting destructor slot 0, 1406ab5af: rcx object, edx=1.
                if(record->Object) Slot_SM<void*(*)(void*,std::uint32_t)>(record->Object,0)(record->Object,1);
            }
        }
        if(erase) { std::memmove(record,record+1,static_cast<std::size_t>(group->LastRecord-record-1)*16); --group->LastRecord; }
        else ++record;
    }
    if(group->Selected || group->FirstMember==group->LastMember) return;
    std::int32_t owner=-1;
    for(auto** i=group->FirstMember;i!=group->LastMember;++i) {
        if(!*i) continue;
        if(owner==-1) owner=(*i)->Owner;
        else if(owner!=(*i)->Owner) return;
    }
    if(owner==-1 || group->FirstMember==group->LastMember) return;
    const auto index=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(group->LastMember-group->FirstMember)-1);
    if(static_cast<std::uint64_t>(group->LastMember-group->FirstMember)<=static_cast<std::uint64_t>(static_cast<std::int64_t>(index))) Throw_Invalid_Vector_Subscript_RY();
    group->Selected=group->FirstMember[index];
    ActionDrivenHeroClashClass_Clear_Actions_OZ(self);
    for(auto** i=group->FirstMember;i!=group->LastMember;++i) {
        auto* object=*i;
        if(!object) continue;
        Count_Selected_Behaviors_PU(object,0,1);
        object->Active=0;
        if(object->Linked && object->Linked->Kind!=0xff) object->Linked->Active=0;
    }
    // signature from call site 1406ab6cc: rcx=callback object, rdx=self, result unused, slot 1.
    Slot_SM<void(*)(void*,void*)>(group->Callback,1)(group->Callback,self);
}
REIMPL_REPLACE(0x1406ab4d0,leaf::Remove_Group_Object_SM);




}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65bd10(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Nearest_Enemy_SM(self,context,const_cast<double*>(output)))!=0;}
}
