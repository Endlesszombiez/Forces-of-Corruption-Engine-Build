#include "game/modes/mode_vectors.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/render/model_link.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/ai/evaluator_manager.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/ai/template_manager.hpp"
#include "game/ai/goal_manager.hpp"
#include "game/ai/proposal_manager.hpp"
#include <stdexcept>
#include <string>
#include "game/render/particle_sampling.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/signals/runtime.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/wide_strings.hpp"
#include "game/foundation/string_case.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "leaf_api_tc.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/render/ref_count.hpp"
#include <cstddef>
#include <cstring>
#include <intrin.h>

namespace {
using U64 = std::uint64_t;
using U32 = std::uint32_t;
using I32 = std::int32_t;
using game_stl::Vector;
// Original names unknown; record strides and fields are from the assigned routines.
struct Record16_TC { U64 Words[2]; };
struct Record24_TC { U64 Words[3]; };
static_assert(sizeof(Record16_TC)==16);
static_assert(sizeof(Record24_TC)==24);
struct Owned40_TC { U64 A, B; void* Owned[2]; U64 Tag; };
static_assert(sizeof(Owned40_TC)==40);
static_assert(offsetof(Owned40_TC,Owned)==0x10);
struct Timed_Reference_TC { void* Reference[2]; float Time; U32 Pad; };
static_assert(sizeof(Timed_Reference_TC)==24);
static_assert(offsetof(Timed_Reference_TC,Time)==0x10);
struct Float_Pair_TC { float X,Y; };
struct Curve_TC { std::uint8_t Pad[8]; std::uint8_t Valid; std::uint8_t Pad09[7]; Vector<Float_Pair_TC> Points; };
static_assert(offsetof(Curve_TC,Valid)==8);
static_assert(offsetof(Curve_TC,Points)==0x10);
struct Socket_TC { void* Vtable; U32 State; U32 Pad; U64 Handle; std::uint8_t Address[24]; };
static_assert(offsetof(Socket_TC,State)==8);
static_assert(offsetof(Socket_TC,Handle)==0x10);
static_assert(offsetof(Socket_TC,Address)==0x18);
struct Command_TC { std::uint8_t Pad[0xa8]; U32 Kind; };
static_assert(offsetof(Command_TC,Kind)==0xa8);
struct Tree_Node_TC { Tree_Node_TC *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Pad[6]; U64 Key,Value; };
static_assert(offsetof(Tree_Node_TC,Color)==0x18);
static_assert(offsetof(Tree_Node_TC,Nil)==0x19);
static_assert(offsetof(Tree_Node_TC,Key)==0x20);
static_assert(offsetof(Tree_Node_TC,Value)==0x28);
struct Tree_TC { Tree_Node_TC* Head; U64 Size; };
static_assert(offsetof(Tree_TC,Size)==8);
struct Tree_Location_TC { Tree_Node_TC* Parent; U32 Left; U32 Pad; };
static_assert(sizeof(Tree_Location_TC)==16);
struct Deque_TC { void* Proxy; void** Map; U64 Map_Size,Offset; };
static_assert(offsetof(Deque_TC,Map)==8);
static_assert(offsetof(Deque_TC,Map_Size)==0x10);
static_assert(offsetof(Deque_TC,Offset)==0x18);
struct Multi_List_TC { void* Vtable; U64 Sentinel; void* First; std::uint8_t Pad[0x30]; };
static_assert(sizeof(Multi_List_TC)==0x48);
static_assert(offsetof(Multi_List_TC,Sentinel)==8);
static_assert(offsetof(Multi_List_TC,First)==0x10);
struct List_Array_TC { Multi_List_TC* Data; U64 Count; };
static_assert(offsetof(List_Array_TC,Count)==8);
U64 Growth_TC(U64 cap,U64 size,U64 maximum) { return cap>maximum-cap/2 ? maximum : (cap+cap/2<size ? size : cap+cap/2); }
// RefCountClass slots 0/1. Signature from call sites 140045a79/140045aaf:
// only rcx is defined; no return is consumed.
void Reference_TC(void* p,unsigned slot) { if(p) (*reinterpret_cast<void(***)(void*)>(p))[slot](p); }
}

namespace leaf {
void* Assign_Wide_Text_TC(void* self,const wchar_t* source,U64 count) {
    return foundation::Assign_Wide_String(static_cast<game_stl::WString*>(self),source,count);
}
REIMPL_REPLACE(0x1400228a0,leaf::Assign_Wide_Text_TC);

void* Concatenate_Wide_Text_TC(void* self,const void* prefix,const wchar_t* suffix) {
    auto* out=static_cast<game_stl::WString*>(self); auto* in=static_cast<const game_stl::WString*>(prefix);
    const U64 first=in->Size; U64 second=0; while(suffix[second]) ++second;
    constexpr U64 maximum=0x7ffffffffffffffeULL;
    if(second>maximum-first) Throw_Vector_Too_Long_RW();
    const auto* data=in->c_str(); const U64 size=first+second;
    out->Pointer=nullptr; out->Size=0; out->Capacity=0;
    U64 cap=7; wchar_t* dest=out->Buffer;
    if(size>7) { cap=size|7; if(cap>maximum) cap=maximum; else if(cap<10) cap=10; dest=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(out,cap+1)); out->Pointer=dest; }
    out->Capacity=cap; out->Size=size; std::memmove(dest,data,first*2); std::memmove(dest+first,suffix,second*2); dest[size]=0; return out;
}
REIMPL_REPLACE(0x14004a500,leaf::Concatenate_Wide_Text_TC);

void* Insert_Record24_TC(void* self,void* position,const void* value) {
    auto* v=static_cast<Vector<Record24_TC>*>(self); auto* pos=static_cast<Record24_TC*>(position);
    constexpr U64 maximum=0xaaaaaaaaaaaaaaaULL; const auto size=v->size(); const auto index=pos-v->First;
    if(size==maximum) Throw_Container_Length_RX();
    const auto oldcap=v->capacity(); if(oldcap>maximum-oldcap/2) { reimpl::original<void(*)()>(0x1400225f0)(); __assume(0); }
    const auto cap=oldcap+oldcap/2<size+1?size+1:oldcap+oldcap/2;
    if(cap>maximum) { reimpl::original<void(*)()>(0x1400225f0)(); __assume(0); }
    auto* data=static_cast<Record24_TC*>(game_stl::Allocate_Bytes(cap*24)); auto* inserted=data+index;
    *inserted=*static_cast<const Record24_TC*>(value);
    auto* out=data; for(auto* in=v->First;in!=pos;++in,++out) *out=*in;
    if(pos!=v->Last) { out=inserted+1; for(auto* in=pos;in!=v->Last;++in,++out) *out=*in; }
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*24);
    v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x1403f2ea0,leaf::Insert_Record24_TC);

void* Insert_Record16_TC(void* self,void* position,const void* value) {
    auto* v=static_cast<Vector<Record16_TC>*>(self); auto* pos=static_cast<Record16_TC*>(position);
    const auto size=v->size(); const auto index=pos-v->First; constexpr U64 maximum=0xfffffffffffffffULL;
    if(size==maximum) Throw_Container_Length_RX(); const auto cap=Growth_TC(v->capacity(),size+1,maximum);
    auto* data=static_cast<Record16_TC*>(Allocate_Count_Records_16_IY(v,cap)); auto* inserted=data+index; *inserted=*static_cast<const Record16_TC*>(value);
    std::memmove(data,v->First,static_cast<U64>(pos-v->First)*16);
    if(pos!=v->Last) std::memmove(inserted+1,pos,static_cast<U64>(v->Last-pos)*16);
    reimpl::original<void(*)(void*,void*,U64,U64)>(0x14013cd80)(v,data,size+1,cap); return inserted;
}
REIMPL_REPLACE(0x14013cc80,leaf::Insert_Record16_TC);

void Grow_Word_Vector_TC(void* self,U64 count) {
    auto* v=static_cast<Vector<std::uint16_t>*>(self); constexpr U64 maximum=0x7fffffffffffffffULL;
    if(count>maximum) Throw_Container_Length_RX(); const auto size=v->size(); const auto cap=Growth_TC(v->capacity(),count,maximum);
    auto* data=static_cast<std::uint16_t*>(Allocate_Count_Wchars_IY(v,cap));
    std::memset(data+size,0,(count-size)*2); std::memmove(data,v->First,v->size()*2);
    Assign_Word_Vector_Storage_IZ_Entry(v,data,count,cap);
}
REIMPL_REPLACE(0x140152b50,leaf::Grow_Word_Vector_TC);

void Resize_Owned40_Vector_TC(void* self,U64 count) {
    auto* v=static_cast<Vector<Owned40_TC>*>(self); const auto size=v->size();
    if(count<size) { auto* stop=v->Last; auto* end=v->First+count; for(auto* p=end;p!=stop;++p) Release_Owned_Pointer_Base(p->Owned); v->Last=end; }
    else if(size<count) {
        // The uninitialized home-area byte is ignored by both helpers.
        if(count>v->capacity()) Grow_Owned40_Vector_SQ(v,count);
        else v->Last=reimpl::original<Owned40_TC*(*)(void*,Owned40_TC*,U64)>(0x14068e8a0)(v,v->Last,count-size);
    }
}
REIMPL_REPLACE(0x14068ea00,leaf::Resize_Owned40_Vector_TC);

void Append_Curve_Point_TC(void* self,float x,float y) {
    auto* s=static_cast<Curve_TC*>(self); s->Valid=0; Float_Pair_TC point{x,y}; auto* pos=s->Points.Last;
    if(pos==s->Points.End) Insert_Qword_Reallocate_SS(&s->Points,pos,&point);
    else { *pos=point; ++s->Points.Last; }
    // rbx and rcx load the same end pointer without an intervening call, so
    // the original's middle-insert arm is unreachable.
}
REIMPL_REPLACE(0x1402c7460,leaf::Append_Curve_Point_TC);




void Swap_Resource_Command_TC(void* first,void* second) {
    if(static_cast<Command_TC*>(second)->Kind-0x2dfU<=0x20U) Swap_Command_Objects_SR(engine::ui::Command_Bar_At<void,0x140b27f60>(),first,second);
}
REIMPL_REPLACE(0x1403479f0,leaf::Swap_Resource_Command_TC);
extern "C" void* Owned_Named_Method_1403479f0() noexcept {return reinterpret_cast<void*>(&leaf::Swap_Resource_Command_TC);}

void* Find_Or_Insert_Qword_TC(void* self,const U64* key) {
    auto* tree=static_cast<Tree_TC*>(self); auto* head=tree->Head; auto* node=head->Parent; auto* found=head; Tree_Location_TC where{node,0,0};
    while(!node->Nil) { where.Parent=node; where.Left=*key<=node->Key; if(where.Left) { found=node; node=node->Left; } else node=node->Right; }
    if(found->Nil || *key<found->Key) {
        if(tree->Size==0x555555555555555ULL) { leaf::Throw_Vector_Too_Long_RZ(); __assume(0); }
        auto* fresh=static_cast<Tree_Node_TC*>(game_stl::Game_New(0x30)); fresh->Key=*key; fresh->Value=0; fresh->Left=head; fresh->Parent=head; fresh->Right=head; fresh->Color=0; fresh->Nil=0;
        found=static_cast<Tree_Node_TC*>(Insert_Tree_Node_QI(tree,&where,fresh));
    }
    return &found->Value;
}
REIMPL_REPLACE(0x1402dc650,leaf::Find_Or_Insert_Qword_TC);

void Tidy_Multi_List_Array_TC(void* self) {engine::modes::fighter_cells::Clear_Grid(self);}
REIMPL_REPLACE(0x1404f9b70,leaf::Tidy_Multi_List_Array_TC);

void Grow_Deque_Map_TC(void* self,U64 extra) {
    auto* s=static_cast<Deque_TC*>(self); const auto old=s->Map_Size; U64 size=old?old:1;
    while(size-old<extra || size<8) { if(0xfffffffffffffffULL-size<size) { Throw_Deque_Too_Long_SA(); __assume(0); } size*=2; }
    const auto added=size-old, offset=s->Offset>>1;
    if(size>0x1fffffffffffffffULL) { reimpl::original<void(*)()>(0x1400225f0)(); __assume(0); }
    auto** data=static_cast<void**>(game_stl::Allocate_Bytes(size*8));
    std::memmove(data+offset,s->Map+offset,(old-offset)*8); auto** tail=data+old;
    if(offset<=added) { std::memmove(tail,s->Map,offset*8); std::memset(tail+offset,0,(added-offset)*8); std::memset(data,0,offset*8); }
    else { std::memmove(tail,s->Map,added*8); std::memmove(data,s->Map+added,(offset-added)*8); std::memset(data+offset-added,0,added*8); }
    if(s->Map) game_stl::Deallocate_Bytes(s->Map,s->Map_Size*8); s->Map_Size+=added; s->Map=data;
}
REIMPL_REPLACE(0x14067d950,leaf::Grow_Deque_Map_TC);

bool Append_Timed_Reference_TC(void* self,void* source,float duration) {
    if(duration<=0.0f) { Release_Owned_Pointer_Base(static_cast<void**>(source)); return false; }
    auto* v=static_cast<Vector<Timed_Reference_TC>*>(self); const auto n=static_cast<U32>(v->size());
    float time=0.0f; if(n) time=v->First[n-1].Time; time+=duration;
    Timed_Reference_TC temporary; Copy_Registered_String_QE(&temporary,source); temporary.Time=time;
    if(v->Last==v->End) Insert_Reference_Int_SI(v,v->Last,&temporary);
    else { Copy_Registered_String_QE(v->Last,&temporary); v->Last->Time=temporary.Time; ++v->Last; }
    Release_Owned_Pointer_Base(temporary.Reference); Release_Owned_Pointer_Base(static_cast<void**>(source)); return true;
}
REIMPL_REPLACE(0x1405176d0,leaf::Append_Timed_Reference_TC);
} // namespace leaf

#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_qo/leaf_api_qo.hpp"
#include "game/leaf/leaf_qs/leaf_api_qs.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/render/model_hierarchy.hpp"
#include <windows.h>
#include <xmmintrin.h>

namespace {
struct Grid_Pair_TC { std::uint8_t First[0x38]; std::uint8_t Second[0x38]; };
static_assert(offsetof(Grid_Pair_TC,Second)==0x38);
struct Packet_TC { std::uint8_t Pad[0x98]; U64 Destination; };
static_assert(offsetof(Packet_TC,Destination)==0x98);
struct UI_State_TC { std::uint8_t Pad[0x2b08]; std::uint8_t Enabled; std::uint8_t Pad09[3]; U32 Index,Mask; U32 Pad14; U64 Value; };
static_assert(offsetof(UI_State_TC,Enabled)==0x2b08);
static_assert(offsetof(UI_State_TC,Index)==0x2b0c);
static_assert(offsetof(UI_State_TC,Mask)==0x2b10);
static_assert(offsetof(UI_State_TC,Value)==0x2b18);
struct Line_TC { void* Line; void* Owner; void* Model; std::uint8_t Active; };
static_assert(offsetof(Line_TC,Owner)==8);
static_assert(offsetof(Line_TC,Model)==0x10);
static_assert(offsetof(Line_TC,Active)==0x18);
struct Object_Id_TC { std::uint8_t Pad[0x50]; U32 Id; };
static_assert(offsetof(Object_Id_TC,Id)==0x50);
struct Current_Id_TC { U32 Pad,Id; };
static_assert(offsetof(Current_Id_TC,Id)==4);
struct Pointer_Vector_TC { void* Vtable; void** Data; I32 Size; U32 Capacity; };
static_assert(sizeof(Pointer_Vector_TC)==24);
static_assert(offsetof(Pointer_Vector_TC,Data)==8);
static_assert(offsetof(Pointer_Vector_TC,Size)==0x10);
static_assert(offsetof(Pointer_Vector_TC,Capacity)==0x14);
void Tidy_Pointer_Vector_TC(Pointer_Vector_TC* v) {
    // This private stack temporary has no subsequent virtual dispatch.
    // Release its borrowed-pointer array through the native shared owner policy.
    foundation::free_dynamic_vector_storage(v);
}
}
namespace leaf {
void Grow_Reference_Vector_TC(void* self,U64 count) {
    auto* v=static_cast<Vector<void*>*>(self); constexpr U64 maximum=0x1fffffffffffffffULL;
    if(count>maximum) Throw_Container_Length_RX(); const auto size=v->size(); const auto cap=Growth_TC(v->capacity(),count,maximum);
    auto** data=static_cast<void**>(Allocate_Count_Qwords_IY(v,cap));
    for(U64 i=size;i!=count;++i) data[i]=nullptr;
    auto** constructed=data;
    // 1407e2700 releases [new first, constructed end), frees the new block,
    // then rethrows. The zero-filled suffix has no owned references.
    try { for(auto** in=v->First;in!=v->Last;++in) { *constructed=*in; Reference_TC(*constructed,0); ++constructed; } }
    catch(...) { for(auto** p=data;p!=constructed;++p) Reference_TC(*p,1); game_stl::Deallocate_Bytes(data,cap*8); throw; }
    Reset_RefCount_Vector_MT(v,data,count,cap);
}
REIMPL_REPLACE(0x140045940,leaf::Grow_Reference_Vector_TC);

void* Insert_Wide_String_TC(void* self,void* position,const void* source) {
    auto* v=static_cast<Vector<game_stl::WString>*>(self); auto* pos=static_cast<game_stl::WString*>(position);
    constexpr U64 maximum=0x7ffffffffffffffULL; const auto size=v->size(); const auto index=pos-v->First;
    if(size==maximum) throw std::length_error("vector too long"); const auto oldcap=v->capacity();
    if(oldcap>maximum-oldcap/2) { throw std::length_error("vector too long"); }
    const auto cap=oldcap+oldcap/2<size+1?size+1:oldcap+oldcap/2;
    if(cap>maximum) { throw std::length_error("vector too long"); }
    auto* data=static_cast<game_stl::WString*>(game_stl::Allocate_Bytes(cap*32)); auto* inserted=data+index;
    auto* first=inserted+1; auto* last=first;
    // Funclet 1407e2950 destroys the successfully constructed interval and
    // deallocates the new capacity. Construction itself is outside that interval.
    try {
        foundation::Copy_Wide_String(inserted,static_cast<const game_stl::WString*>(source));
        first=inserted; last=inserted+1;
        auto move=[](game_stl::WString* out,game_stl::WString* in) { out->Pointer=nullptr; out->Size=0; out->Capacity=0; std::memcpy(out,in,32); in->Size=0; in->Capacity=7; in->Buffer[0]=0; };
        if(pos==v->Last) { auto* out=data; for(auto* in=v->First;in!=v->Last;++in,++out) move(out,in); }
        else { auto* out=data; for(auto* in=v->First;in!=pos;++in,++out) move(out,in); first=data; out=inserted+1; for(auto* in=pos;in!=v->Last;++in,++out) move(out,in); }
    } catch(...) { for(auto* p=first;p!=last;++p) game_stl::Tidy(p); game_stl::Deallocate_Bytes(data,cap*32); throw; }
    if(v->First) { auto* stop=v->Last; for(auto* p=v->First;p!=stop;++p) game_stl::Tidy(p); game_stl::Deallocate_Bytes(v->First,v->capacity()*32); }
    v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x1400bbab0,leaf::Insert_Wide_String_TC);

void Broadcast_And_Remove_Packet_TC(void*,void* packet,void* sender) {
    std::uint8_t blocked=0; U64 value[2];
    for(I32 i=0;i<*reimpl::at<I32>(0x140a17340);++i) {
        value[0]=(*reimpl::at<U64*>(0x140a17338))[i]; Copy_Word_RW(&static_cast<Packet_TC*>(packet)->Destination,value);
        Send_Packet_With_Rate_Limit_BS(sender,packet,&blocked,0);
    }
    net::Return_Packet(net::Primary_Packet_Pool(),packet);
}
REIMPL_REPLACE(0x140339720,leaf::Broadcast_And_Remove_Packet_TC);

bool Initialize_Object_Grids_TC(void* self,void* object) {return engine::modes::fighter_cells::Initialize(self,object);}
REIMPL_REPLACE(0x1404faf40,leaf::Initialize_Object_Grids_TC);

void Reset_UI_Resource_State_TC(void* self) {
    auto* s=static_cast<UI_State_TC*>(self); if(!s->Enabled) return;
    auto* object=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x355)); if(!object) return;
    // Signature from call sites 1403cebc5/1403cebd1: rcx receiver and
    // dl=true. r8 contains only the vtable scratch.
    using Fn=void(*)(void*,std::uint8_t);
    (*reinterpret_cast<Fn**>(object))[15](object,1); (*reinterpret_cast<Fn**>(object))[16](object,1);
    s->Mask=0x3fffff; s->Index=0; s->Value=0; s->Enabled=0;
    for(I32 id=0x35b;id<=0x364;++id) if(auto* p=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id))) { Set_Pointer_Slot_RX(p,nullptr,0); Set_Pointer_Slot_RX(p,reinterpret_cast<void*>(~std::uintptr_t{0}),1); }
}
REIMPL_REPLACE(0x1403ceb90,leaf::Reset_UI_Resource_State_TC);

bool Create_Owned_Line_TC(void* self,void* owner,const float* start,const float* end,const char* texture,const void* color,float width,const char* alternate,U32 flags) {
    auto* s=static_cast<Line_TC*>(self); auto* old=s->Owner;
    // Signature from call sites: 1400473b3 has rcx/rdx/r8/r9 defined
    // (old owner, model, end, texture); 140047477 has rcx/rdx defined.
    if(old && old!=owner && s->Model) { using Fn=void(*)(void*,void*,const float*,const char*); (*reinterpret_cast<Fn**>(old))[6](old,s->Model,end,texture); }
    s->Owner=owner;
    if(!Create_Line_SI(s->Line,start,end,texture,color,width,alternate,flags)) return false;
    if(!s->Active || old!=s->Owner) {
        s->Active=1; void* model=game_stl::Game_New(0x150); if(model) model=ModelClass_Construct_RO(model);
        if(s->Model!=model) { Reference_TC(s->Model,1); s->Model=model; Reference_TC(model,0); }
        engine::graphics::Set_Model_Renderable(s->Model,nullptr);
        engine::graphics::Set_Model_Renderable(s->Model,s->Line);
        using Fn=void(*)(void*,void*); (*reinterpret_cast<Fn**>(s->Owner))[5](s->Owner,s->Model);
    }
    return true;
}
REIMPL_REPLACE(0x140047370,leaf::Create_Owned_Line_TC);

void* Link_Owner_Matching_Objects_TC(void*,void* object) {
    Pointer_Vector_TC items{};engine::modes::Install_Vector_Table(&items,engine::modes::Vector_Kind::Object_Pointers);
    // Signature from call site 1403d508f: rcx object, edx=3.
    using Query=void*(*)(void*,U32); auto* behavior=(*reinterpret_cast<Query**>(object))[2](object,3);
    Collect_Objects_By_Tag_BU(behavior,object,0,&items); void* first=nullptr;
    for(I32 i=0;i<items.Size;++i) {
        auto* current=items.Data[i]; auto* id=static_cast<Current_Id_TC*>(Get_Cached_Owner_Value_KR(current));
        if(static_cast<I32>(id->Id)!=Current_Pointer_Field_4C(::players::Primary_Field<void>())) continue;
        if(!first) { first=current; continue; } if(first==current) continue;
        void* event=game_stl::Game_New(0x68); if(event) event=Construct_FleetManagementEvent_Entry(event);
        Set_Object_Reference_Ids(event,static_cast<Object_Id_TC*>(object)->Id,static_cast<Object_Id_TC*>(first)->Id,static_cast<Object_Id_TC*>(current)->Id,3,0,0x3fffff,0x3fffff);
        Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    }
    Tidy_Pointer_Vector_TC(&items); return first;
}
REIMPL_REPLACE(0x1403d5050,leaf::Link_Owner_Matching_Objects_TC);
} // namespace leaf

#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
namespace {
struct Behavior_Owner_TC { std::uint8_t Pad[0xb8]; void* Behaviors; };
static_assert(offsetof(Behavior_Owner_TC,Behaviors)==0xb8);
struct Signal_Object_TC { std::uint8_t Pad[0x38]; std::uint8_t Generator[0x18]; };
static_assert(offsetof(Signal_Object_TC,Generator)==0x38);
struct Attachment_TC { void* Vtable; RefCountClass Reference; };
static_assert(offsetof(Attachment_TC,Reference)==8);
struct Attachment_Owner_TC {
    std::uint8_t Pad00[0x100]; void* Model;
    std::uint8_t Pad108[0x170]; void** Attachments;
    std::uint8_t Pad280[8]; std::int8_t Count; std::uint8_t Pad289[7]; U32 Active_Count;
    std::uint8_t Pad294[0x24]; void* Manager;
    std::uint8_t Pad2c0[0x72]; std::uint8_t Indices[0x6a];
    std::uint8_t Pad39c[2]; std::uint8_t Active;
};
static_assert(offsetof(Attachment_Owner_TC,Model)==0x100);
static_assert(offsetof(Attachment_Owner_TC,Attachments)==0x278);
static_assert(offsetof(Attachment_Owner_TC,Count)==0x288);
static_assert(offsetof(Attachment_Owner_TC,Active_Count)==0x290);
static_assert(offsetof(Attachment_Owner_TC,Manager)==0x2b8);
static_assert(offsetof(Attachment_Owner_TC,Indices)==0x332);
static_assert(offsetof(Attachment_Owner_TC,Active)==0x39e);
struct Model_Instance_TC { std::uint8_t Pad[0x2a0]; void* Hierarchy; };
static_assert(offsetof(Model_Instance_TC,Hierarchy)==0x2a0);
struct Model_Type_TC { std::uint8_t Pad[0x60]; game_stl::String Name; std::uint8_t Pad80[0x100]; game_stl::String Variant; std::uint8_t Pad1a0[0x30]; void* Variants; };
static_assert(offsetof(Model_Type_TC,Name)==0x60);
static_assert(offsetof(Model_Type_TC,Variant)==0x180);
static_assert(offsetof(Model_Type_TC,Variants)==0x1d0);
struct Hierarchy_State_TC { std::uint8_t Pad[0x10]; Model_Instance_TC* Model; U64 Unused; Model_Type_TC* Type; std::uint8_t Pad28[0x68]; I32 Index; };
static_assert(offsetof(Hierarchy_State_TC,Model)==0x10);
static_assert(offsetof(Hierarchy_State_TC,Type)==0x20);
static_assert(offsetof(Hierarchy_State_TC,Index)==0x90);
struct Grid_Node_TC { std::uint8_t Pad[0x18]; void* Membership; };
static_assert(offsetof(Grid_Node_TC,Membership)==0x18);
struct Grid_Cell_TC { void* Vtable; U64 Sentinel; Grid_Node_TC* First; std::uint8_t Pad18[0x18]; I32 Count; std::uint8_t Pad34[0x14]; };
static_assert(sizeof(Grid_Cell_TC)==0x48);
static_assert(offsetof(Grid_Cell_TC,First)==0x10);
static_assert(offsetof(Grid_Cell_TC,Count)==0x30);
struct Grid_TC { Grid_Cell_TC* Cells; I32 Columns,Rows; float Origin[3]; float Offset[3]; float Cell_Size; };
static_assert(offsetof(Grid_TC,Columns)==8);
static_assert(offsetof(Grid_TC,Rows)==0xc);
static_assert(offsetof(Grid_TC,Origin)==0x10);
static_assert(offsetof(Grid_TC,Offset)==0x1c);
static_assert(offsetof(Grid_TC,Cell_Size)==0x28);
struct Grid_Object_Type_TC { std::uint8_t Pad[0xdfc]; float Height; };
static_assert(offsetof(Grid_Object_Type_TC,Height)==0xdfc);
struct Grid_Object_TC { std::uint8_t Pad[0x298]; Grid_Object_Type_TC* Type; };
static_assert(offsetof(Grid_Object_TC,Type)==0x298);
}
namespace leaf {
void Attach_Scoring_Objects_TC(void* self,void* object) {
    if(!object) return;
    // Signatures from call sites 140486241/140486338: rcx receiver,
    // edx behavior kind 3/4. Only the returned rax pointer is consumed.
    using Query=void*(*)(void*,U32);
    if(!(*reinterpret_cast<Query**>(object))[2](object,3)) return;
    Pointer_Vector_TC items;
    Combine_Pointer_Vectors_KS(static_cast<Behavior_Owner_TC*>(object)->Behaviors,&items);
    for(I32 i=0;i<items.Size;++i) if(items.Data[i]) Listen_To_Scoring_Object_SN(self,items.Data[i]);
    auto* values=static_cast<Pointer_Vector_TC*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(object));
    if(values) {
        for(I32 i=0;i<values->Size;++i) if(values->Data[i]) Listen_To_Scoring_Object_SN(self,values->Data[i]);
        auto* groups=static_cast<Pointer_Vector_TC*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(object));
        if(groups) {
            for(I32 i=0;i<groups->Size;++i) if(auto* group=groups->Data[i]) {
                auto* behavior=(*reinterpret_cast<Query**>(group))[2](group,4);
                if(behavior) for(I32 j=0;j<static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(behavior,group));++j) {
                    auto* child=leaf_h::Holder_Pointer_At_Or_Null(behavior,static_cast<leaf_h::PointerHolderOwner*>(group),static_cast<U32>(j));
                    Listen_To_Scoring_Object_SN(self,child);
                }
            }
            for(I32 kind:{14,2,3,4,38}) { auto* manager=engine::signals::Get_Dispatcher(); Attach_Signal_If_Present_QP(manager,static_cast<Signal_Object_TC*>(object)->Generator,self,kind); }
        }
    }
    Tidy_Pointer_Vector_TC(&items);
}
REIMPL_REPLACE(0x140486220,leaf::Attach_Scoring_Objects_TC);

bool Remove_Object_Attachment_TC(void* self,void* attachment) {
    if(!attachment) return false; auto* s=static_cast<Attachment_Owner_TC*>(self); I32 index=-1;
    if(s->Attachments) for(std::int8_t i=0;i<s->Count;++i) if(s->Attachments[i]==attachment) { index=i; break; }
    if(index!=-1 && index<s->Count) { const auto remaining=static_cast<std::int8_t>(s->Count-index-1); if(remaining) std::memmove(s->Attachments+index,s->Attachments+index+1,static_cast<U64>(remaining)*8); --s->Count; }
    // Signature from call site 1403a5573: rcx attachment, al predicate.
    using Predicate=bool(*)(void*);
    if((*reinterpret_cast<Predicate**>(attachment))[4](attachment)) {
        --s->Active_Count;
        if(!s->Active_Count && (!s->Model || !Has_Range_Elements_RZ(static_cast<std::uint8_t*>(s->Model)+8))) { Detach_Game_Object_MF(s->Manager,s); s->Active=0; }
    }
    if(index!=-1) {
        I32 matched=-1;
        for(I32 i=0;i<0x6a;++i) if(s->Indices[i]!=0xff) { if(s->Indices[i]==index) matched=i; else if(s->Indices[i]>index) --s->Indices[i]; }
        if(matched!=-1) s->Indices[matched]=0xff;
    }
    static_cast<Attachment_TC*>(attachment)->Reference.RefCountClass::Release(); return true;
}
REIMPL_REPLACE(0x1403a54c0,leaf::Remove_Object_Attachment_TC);

void* Resolve_Model_Hierarchy_TC(void* self) {
    auto* s=static_cast<Hierarchy_State_TC*>(self); if(!s->Type || !s->Model || !s->Model->Hierarchy) return nullptr;
    auto* hierarchy=game::Get_Hierarchy_Model(s->Model->Hierarchy); if(!hierarchy) return nullptr;
    const auto& name=s->Type->Name;
    if(name.Size && s->Type->Variants) {
        auto index=s->Index;
        if(index<0) {
            // Only a missing index needs mutable text. Mod paths can exceed
            // the old fixed buffer. Preserve the first .ALO terminator.
            std::string buffer(name.c_str(),name.Size);
            foundation::Uppercase(buffer.data());
            auto* dot=foundation::Find_Substring(buffer.c_str(),".ALO"); if(dot) *dot=0;
            index=static_cast<I32>(Find_Resource_Name_Index_BS(hierarchy,buffer.data())); s->Index=index;
            if(index<0) hierarchy=nullptr;
        }
        if(index>=0) { auto* child=Pair16_Value_At(hierarchy,index); if(child && Find_Owner_String_Index_RW(child,s->Type->Variant.c_str())>=0) hierarchy=child; }
    }
    return hierarchy;
}
REIMPL_REPLACE(0x1403858b0,leaf::Resolve_Model_Hierarchy_TC);

void Accumulate_Grid_Selection_TC(void* self) {
    auto* s=static_cast<Grid_TC*>(self); const auto count=static_cast<I32>(static_cast<U32>(s->Columns)*static_cast<U32>(s->Rows));
    for(I32 i=0;i<count;++i) {
        auto* cell=s->Cells+i; if(!cell->Count) continue;
        auto* member=cell->First->Membership;
        const I32 row=i/s->Columns;
        void* object=member?static_cast<void*>(static_cast<std::uint8_t*>(member)-0x18):nullptr;
        const auto* point=engine::modes::fighter_cells::Cell_Center_Point(s,object,i%s->Columns,row);
        float position[3]; std::memcpy(position,point,12);
        Place_Dragged_Selection_SO(engine::ui::Command_Bar_At<void,0x140b27f60>(),cell,position);
    }
}
REIMPL_REPLACE(0x1404fadb0,leaf::Accumulate_Grid_Selection_TC);

std::uintptr_t Shutdown_Game_Systems_TC() {
    Destroy_Perception_Evaluators_ML(); Destroy_Perception_Evaluators_ML();
    engine::ai::Clear_Personality_Manager(engine::ai::Get_Personality_Manager());
    engine::ai::Destroy_Personality_Manager();
    if(auto* proposal=engine::ai::Proposal_Registry_Slot()) engine::ai::Clear_Proposal_Manager(proposal);
    if(auto* goal=engine::ai::Goal_Registry_Slot()) engine::ai::Clear_Proposal_Manager(goal);
    if(auto* p=engine::ai::Template_Registry_Slot()) engine::ai::Clear_Proposal_Manager(p);
    if(auto* p=engine::ai::Plan_Registry_Slot()) engine::ai::Clear_Proposal_Manager(p);
    auto** manager=&engine::ai::Perception_Manager_Slot(); if(*manager) engine::ai::Shutdown_Perception_Manager(*manager);
    Clear_Global_Hash_Map_SE(); if(auto* p=*&engine::ai::Evaluator_Registry_Slot()) DatabaseObjectManagerClass_Clear_MM(p);
    return Clear_Global_Resource_Hash_SF();
}
REIMPL_REPLACE(0x140475540,leaf::Shutdown_Game_Systems_TC);
} // namespace leaf

namespace {
struct Plan_Timing_TC { std::uint8_t Pad[0x70]; I32 Tick; std::uint8_t Pad74[8]; float Time; };
static_assert(offsetof(Plan_Timing_TC,Tick)==0x70);
static_assert(offsetof(Plan_Timing_TC,Time)==0x7c);
struct Plan_Node_TC { std::uint8_t Pad[0x88]; Plan_Timing_TC* Timing; };
static_assert(offsetof(Plan_Node_TC,Timing)==0x88);
struct Plan_Data_TC { std::uint8_t Pad[0xf0]; Plan_Node_TC* Node; };
static_assert(offsetof(Plan_Data_TC,Node)==0xf0);
struct Plan_Object_TC { std::uint8_t Pad[0x88]; void* Factor; std::uint8_t Pad90[0x10]; Plan_Data_TC* Data; };
static_assert(offsetof(Plan_Object_TC,Factor)==0x88);
static_assert(offsetof(Plan_Object_TC,Data)==0xa0);
struct Plan_Entry_TC { std::uint8_t Pad[0x20]; void* Factor; std::uint8_t Pad28[0x10]; Plan_Object_TC* Object; };
static_assert(offsetof(Plan_Entry_TC,Factor)==0x20);
static_assert(offsetof(Plan_Entry_TC,Object)==0x38);
struct Plan_List_Node_TC { U64 Unused; Plan_List_Node_TC* Next; U64 Unused10; Plan_Entry_TC* Entry; };
static_assert(offsetof(Plan_List_Node_TC,Next)==8);
static_assert(offsetof(Plan_List_Node_TC,Entry)==0x18);
struct Plan_List_TC { void* Vtable; U64 Sentinel; Plan_List_Node_TC* First; };
static_assert(offsetof(Plan_List_TC,Sentinel)==8);
static_assert(offsetof(Plan_List_TC,First)==0x10);
struct Production_TC { std::uint8_t Pad[0x10]; Plan_List_TC* List; void* Excluded; U64 Unused20; void* Context; std::uint8_t Pad30[0x20]; float Base; I32 Index; };
static_assert(offsetof(Production_TC,List)==0x10);
static_assert(offsetof(Production_TC,Excluded)==0x18);
static_assert(offsetof(Production_TC,Context)==0x28);
static_assert(offsetof(Production_TC,Base)==0x50);
static_assert(offsetof(Production_TC,Index)==0x54);
float Plan_Remaining_TC(Plan_Object_TC* p,void* context) {
    auto* timing=p->Data->Node->Timing;
    const auto ticks=static_cast<I32>(static_cast<U32>(*engine::simulation::Synchronizer_Field<I32,0x0>())-static_cast<U32>(timing->Tick));
    const float time=timing->Time-static_cast<float>(ticks)/static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>());
    return time-leaf::Slot2_Child_Or_Scaled_890(p->Factor,context);
}
struct Plan_Table_Holder_TC { std::uint8_t Pad[0x30]; void* Table; };
static_assert(offsetof(Plan_Table_Holder_TC,Table)==0x30);
struct Plan_Weights_TC { std::uint8_t Pad[0x190]; std::uint8_t Weights[0x10]; };
static_assert(offsetof(Plan_Weights_TC,Weights)==0x190);
struct Plan_Context_TC { std::uint8_t Pad[0x28]; Plan_Table_Holder_TC* Tables; std::uint8_t Pad30[0x10]; Plan_Weights_TC* Weights; };
static_assert(offsetof(Plan_Context_TC,Tables)==0x28);
static_assert(offsetof(Plan_Context_TC,Weights)==0x40);
struct Plan_State_TC { std::uint8_t Pad[0x28]; Plan_Context_TC* Context; U64 Unused30; game_stl::List Targets; U32 Index,Interval; void* Current; };
static_assert(offsetof(Plan_State_TC,Context)==0x28);
static_assert(offsetof(Plan_State_TC,Targets)==0x38);
static_assert(offsetof(Plan_State_TC,Index)==0x48);
static_assert(offsetof(Plan_State_TC,Interval)==0x4c);
static_assert(offsetof(Plan_State_TC,Current)==0x50);
struct Plan_Target_Node_TC { game_stl::ListNode Links; void* Value; };
static_assert(offsetof(Plan_Target_Node_TC,Value)==0x10);
}
namespace leaf {
float Sum_Production_Timing_TC(void* self,std::uint8_t extra,void* object) {
    auto* s=static_cast<Production_TC*>(self);
    if(!object) { float result=0.0f; if(extra) result=reimpl::original<float(*)(void*)>(0x14053bda0)(s); return result+s->Base; }
    // Signature from call site 14053bb74: rcx context, edx=6, rax query result.
    using Query=std::uintptr_t(*)(void*,U32);
    auto value=(*reinterpret_cast<Query**>(s->Context))[2](s->Context,6);
    float total=Sum_Production_Intervals_CA(value,s->Context,s->Index)+0.0f;
    if(!s->List || (s->Excluded && s->Excluded==object)) return total;
    const float time=Plan_Remaining_TC(static_cast<Plan_Object_TC*>(object),s->Context);
    auto* sentinel=reinterpret_cast<Plan_List_Node_TC*>(&s->List->Sentinel);
    for(auto* p=s->List->First;p!=sentinel;p=p->Next) {
        auto* entry=p->Entry; const float other=entry->Object?Plan_Remaining_TC(entry->Object,s->Context):1.0e18f;
        if(!(time>=other)) continue;
        void* factor=entry->Factor;
        if(Flag62_Zero_Or_Global_Byte(Get_Force_Plan_Player_SB(object))) {
            const float next=reimpl::original<float(*)(void*)>(0x1406490d0)(entry->Object);
            const float current=Slot2_Child_Or_Scaled_890(factor,s->Context);
            total+=(current>next?current:next); // maxss selects source on unordered.
        } else {
            total+=Slot2_Child_Or_Scaled_890(factor,s->Context);
            total+=reimpl::original<float(*)(void*)>(0x1406490d0)(entry->Object);
        }
    }
    if(extra) total+=reimpl::original<float(*)(void*)>(0x14053bda0)(s); return total;
}
REIMPL_REPLACE(0x14053bb20,leaf::Sum_Production_Timing_TC);

void Initialize_Plan_Targets_TC(void* self) {
    auto* s=static_cast<Plan_State_TC*>(self); void* table=s->Context->Tables->Table;
    auto* player=Find_Global_Child_SF(s->Context);
    // Signature from call site 1406bbf06: rcx player, eax type index;
    // rdx is the vtable scratch, not a parameter.
    using Type=U32(*)(void*); const auto type=(*reinterpret_cast<Type**>(player))[28](player);
    auto* targets=static_cast<Vector<void*>*>(Gated_Switch_Field_JN(table,type));
    s->Current=*targets->First; Apply_Plan_Priorities_QO(s->Current,s->Context); Append_Target_Node_QF(&s->Targets,&s->Current);
    U32 index=0;
    if(targets->size()) do {
        auto* target=targets->First[index];
        if(!static_cast<std::uint8_t>(Find_Byte_KN(target,reinterpret_cast<U64>(s->Context))) && static_cast<std::uint8_t>(Evaluate_Context_Positive_RI(target,s->Context))) {
            target=targets->First[index]; Apply_Plan_Priorities_QO(target,s->Context);
            auto* head=s->Targets.Head;
            if(s->Targets.Size==0xaaaaaaaaaaaaaaaULL) { reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0)); __assume(0); }
            auto** data=targets->First; auto* node=static_cast<Plan_Target_Node_TC*>(game_stl::Game_New(24)); node->Value=data[index];
            ++s->Targets.Size; auto* prev=head->Prev; node->Links.Next=head; node->Links.Prev=prev; head->Prev=&node->Links; prev->Next=&node->Links;
        }
        ++index;
    } while(static_cast<U64>(index)<targets->size());
    const auto n=targets->size();
    float count;
    if(static_cast<std::int64_t>(n)>=0) count=static_cast<float>(static_cast<std::int64_t>(n));
    else { count=static_cast<float>(static_cast<std::int64_t>((n>>1)|(n&1))); count+=count; }
    const float interval=count/(static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>())*10.0f);
    const float bounded=interval>1.0f?interval:1.0f;
    s->Index=0; s->Interval=static_cast<U32>(_mm_cvttss_si64(_mm_set_ss(bounded)));
    Normalize_Plan_Weights_QS(s->Context->Weights->Weights);
}
REIMPL_REPLACE(0x1406bbed0,leaf::Initialize_Plan_Targets_TC);
} // namespace leaf

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_nd/leaf_api_nd.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
namespace {
// Particle/emitter names are descriptive; offsets follow 140164b00.
struct Particle_TC {
    float Position[3],Direction[3]; std::uint8_t Pad18[0xc]; float Drift[3];
    std::uint8_t Pad30[0xc]; float Life; U32 State;
    std::uint8_t Pad44[0x1c]; float Origin[3]; U32 Pad6c;
};
static_assert(sizeof(Particle_TC)==0x70);
static_assert(offsetof(Particle_TC,Position)==0);
static_assert(offsetof(Particle_TC,Direction)==0xc);
static_assert(offsetof(Particle_TC,Drift)==0x24);
static_assert(offsetof(Particle_TC,Life)==0x3c);
static_assert(offsetof(Particle_TC,State)==0x40);
static_assert(offsetof(Particle_TC,Origin)==0x60);
struct Emitter_Type_TC {
    std::uint8_t Pad[0x464]; std::uint8_t Distribution[0x41b]; std::uint8_t Fixed;
    std::uint8_t Pad880[0x20]; std::uint8_t Instant; std::uint8_t Pad8a1[0xf]; I32 Mode; float Normal_Offset;
    std::uint8_t Pad8b8[0x844]; float Drift_Speed; std::uint8_t Pad1100[6]; std::uint8_t Local,Keep_Without_Model;
};
static_assert(offsetof(Emitter_Type_TC,Distribution)==0x464);
static_assert(offsetof(Emitter_Type_TC,Fixed)==0x87f);
static_assert(offsetof(Emitter_Type_TC,Instant)==0x8a0);
static_assert(offsetof(Emitter_Type_TC,Mode)==0x8b0);
static_assert(offsetof(Emitter_Type_TC,Normal_Offset)==0x8b4);
static_assert(offsetof(Emitter_Type_TC,Drift_Speed)==0x10fc);
static_assert(offsetof(Emitter_Type_TC,Local)==0x1106);
static_assert(offsetof(Emitter_Type_TC,Keep_Without_Model)==0x1107);
struct Emitter_Model_TC { std::uint8_t Pad[0x1f0]; void* Model; };
static_assert(offsetof(Emitter_Model_TC,Model)==0x1f0);
struct Emitter_TC {
    std::uint8_t Pad[0xc8]; Particle_TC* Particles; std::uint8_t PadD0[0x28]; U32 Live;
    U32 PadFc; Emitter_Model_TC* Owner; std::uint8_t Pad108[0x10]; Emitter_Type_TC* Type;
    std::uint8_t Pad120[0x38]; float Transform[12]; std::uint8_t Pad188[0x10]; float Previous[3],Current[3],Blend;
    std::uint8_t Pad1b4[9]; std::uint8_t Interpolate; std::uint8_t Pad1be[0x1e]; float Minimum[3],Maximum[3];
    std::uint8_t Pad1f4[0xa4]; void* Distribution;
};
static_assert(offsetof(Emitter_TC,Particles)==0xc8);
static_assert(offsetof(Emitter_TC,Live)==0xf8);
static_assert(offsetof(Emitter_TC,Owner)==0x100);
static_assert(offsetof(Emitter_TC,Type)==0x118);
static_assert(offsetof(Emitter_TC,Transform)==0x158);
static_assert(offsetof(Emitter_TC,Previous)==0x198);
static_assert(offsetof(Emitter_TC,Current)==0x1a4);
static_assert(offsetof(Emitter_TC,Blend)==0x1b0);
static_assert(offsetof(Emitter_TC,Interpolate)==0x1bd);
static_assert(offsetof(Emitter_TC,Minimum)==0x1dc);
static_assert(offsetof(Emitter_TC,Maximum)==0x1e8);
static_assert(offsetof(Emitter_TC,Distribution)==0x298);
void Transform_Point_TC(float* out,const float* p,const float* m) {
    const float x=p[0],y=p[1],z=p[2];
    out[0]=(y*m[1]+x*m[0])+(z*m[2]+m[3]);
    out[1]=(y*m[5]+x*m[4])+(z*m[6]+m[7]);
    out[2]=(y*m[9]+x*m[8])+(z*m[10]+m[11]);
}
void Transform_Direction_TC(float* p,const float* m) {
    const float x=p[0],y=p[1],z=p[2];
    p[0]=(m[0]*x+m[1]*y)+m[2]*z;
    p[1]=(m[5]*y+m[4]*x)+m[6]*z;
    p[2]=(m[8]*x+y*m[9])+z*m[10];
}
float Min_TC(float a,float b) { return a<b?a:b; }
float Max_TC(float a,float b) { return a>b?a:b; }
}
namespace leaf {
void Initialize_Particle_Position_TC(void* self,I32 index,I32 mesh_index) {
    auto* s=static_cast<Emitter_TC*>(self); auto* particle=s->Particles+index; auto* type=s->Type;
    float sample[3];
    if(type->Fixed) {
        const auto* value=Sample_Position_Distribution_ND(type->Distribution,sample);
        const float x=value[0]; particle->Origin[0]=x;
        const float y=value[1]; particle->Origin[1]=y;
        const float z=value[2]; particle->Origin[2]=z;
        particle->Position[2]=z; particle->Position[0]=x; particle->Position[1]=y; return;
    }
    void* distribution=s->Distribution?s->Distribution:type->Distribution;
    const auto* value=Sample_Position_Distribution_ND(distribution,sample);
    float position[3]={value[0],value[1],value[2]}; float offset[3]={0,0,0};
    if(s->Interpolate) {
        if(s->Type->Instant) { offset[0]=s->Current[0]; offset[1]=s->Current[1]; offset[2]=s->Current[2]; }
        else { const float a=s->Blend,b=1.0f-a; for(unsigned i=0;i<3;++i) offset[i]=a*s->Current[i]+b*s->Previous[i]; }
    }
    if(!s->Owner) return;
    void* model=s->Owner->Model; type=s->Type; float normal[3]={0,0,0};
    if(!model && !type->Keep_Without_Model) {
        --s->Live; particle->Life=-1.0f; particle->State=0;
        particle->Position[0]=position[0]; particle->Position[1]=position[1]; particle->Position[2]=position[2]; return;
    }
    // Model slot 12 returns a 3x4 transform, as in 14014d210. Signature
    // from call sites 140164de2/140165385: rcx model, returned matrix in rax.
    using Matrix=const float*(*)(void*);
    auto get_matrix=[](void* p) { return (*reinterpret_cast<Matrix**>(p))[12](p); };
    if(model && !type->Fixed && type->Mode) {
        void* mesh=nullptr;
        if(Resolve_Model_Id_OU(model,&mesh) && mesh) {
            const auto mode=s->Type->Mode;
            if(mode==1 || mode==2) {
                if(mode==1) Transform_Random_Point_SL(mesh,position,normal,0);
                else Sample_Mesh_World_Position_SS(mesh,position,normal,0);
                Normalize_Vector3_Fast_BP(normal);
                const float scale=s->Type->Normal_Offset;
                float n[3]={normal[0]*scale,normal[1]*scale,normal[2]*scale};
                const float radius=engine::graphics::Sample_Particle_Size(s,index);
                for(unsigned i=0;i<3;++i) position[i]=position[i]+(n[i]*radius)*0.5f;
            } else if(mode==3 && mesh_index>=0) Transform_Point_Through_Object_Matrix_HH(mesh,mesh_index,position);
        }
        if(s->Type->Local) { float matrix[12],inverse[12]; std::memcpy(matrix,get_matrix(model),48); Invert_Uniform_Scale_Transform_BW(matrix,inverse); Transform_Point_TC(position,position,inverse); }
    }
    float matrix[12]; std::memcpy(matrix,s->Transform,48);
    particle->Drift[0]=position[0]; particle->Drift[1]=position[1]; particle->Drift[2]=position[2]; type=s->Type;
    if(!type->Local) {
        if(!s->Interpolate && !type->Mode) Transform_Point_TC(position,position,matrix);
        if(!type->Local) {
            Transform_Direction_TC(particle->Direction,matrix); type=s->Type;
            // ucomiss/je treats NaN as equal, so NaN disables drift too.
            if(type->Drift_Speed!=0.0f && type->Drift_Speed==type->Drift_Speed) Transform_Direction_TC(particle->Drift,matrix);
            type=s->Type;
        }
    }
    if(type->Drift_Speed==0.0f || type->Drift_Speed!=type->Drift_Speed) {
        particle->Drift[0]=0; particle->Drift[1]=0; particle->Drift[2]=0;
    } else {
        Normalize_Vector3_Fast_BP(particle->Drift); const auto speed=s->Type->Drift_Speed;
        particle->Drift[0]=speed*particle->Drift[0]; particle->Drift[1]=speed*particle->Drift[1]; particle->Drift[2]=speed*particle->Drift[2];
    }
    particle->Position[0]=offset[0]+position[0]; particle->Position[1]=offset[1]+position[1]; particle->Position[2]=offset[2]+position[2];
    if(s->Type->Local) {
        std::memcpy(matrix,s->Transform,48); model=s->Owner->Model;
        float x=particle->Position[0],y=particle->Position[1],z=particle->Position[2];
        if(model) { const auto* m=get_matrix(model); std::memcpy(matrix,m,48); x=particle->Position[0]; y=particle->Position[1]; z=particle->Position[2]; }
        const float bx=((matrix[1]*y+matrix[0]*x)+matrix[2]*z)+matrix[3];
        const float by=((matrix[5]*y+matrix[4]*x)+matrix[6]*z)+matrix[7];
        const float bz=((matrix[9]*y+matrix[8]*x)+matrix[10]*z)+matrix[11];
        s->Minimum[0]=Min_TC(bx,s->Minimum[0]); s->Minimum[1]=Min_TC(by,s->Minimum[1]); s->Minimum[2]=Min_TC(s->Minimum[2],bz);
        s->Maximum[0]=Max_TC(bx,s->Maximum[0]); s->Maximum[1]=Max_TC(s->Maximum[1],by); s->Maximum[2]=Max_TC(bz,s->Maximum[2]);
    } else {
        s->Minimum[0]=Min_TC(particle->Position[0],s->Minimum[0]); s->Minimum[1]=Min_TC(s->Minimum[1],particle->Position[1]); s->Minimum[2]=Min_TC(s->Minimum[2],particle->Position[2]);
        s->Maximum[0]=Max_TC(s->Maximum[0],particle->Position[0]); s->Maximum[1]=Max_TC(s->Maximum[1],particle->Position[1]); s->Maximum[2]=Max_TC(particle->Position[2],s->Maximum[2]);
    }
    const float radius=engine::graphics::Sample_Particle_Size(s,index);
    s->Minimum[0]-=radius; s->Minimum[1]-=radius; s->Maximum[2]=radius+s->Maximum[2]; s->Minimum[2]-=radius; s->Maximum[1]=radius+s->Maximum[1]; s->Maximum[0]=radius+s->Maximum[0];
}
REIMPL_REPLACE(0x140164b00,leaf::Initialize_Particle_Position_TC);
} // namespace leaf
