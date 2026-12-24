#include "game/leaf/leaf_ik/leaf_api_ik.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/leaf/leaf_di/leaf_api_di.hpp"
#include "game/statics/record12_storage.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/modes/fogged_models.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/statics/static_templates.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/leaf/leaf_il/leaf_api_il.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/list_resources.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/net/connection.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
// Original names unknown; layouts and ordering recovered from the assigned disassembly.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/statics/singletons.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ka/leaf_api_ka.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include <cmath>
#include <bit>
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <algorithm>

namespace {
using U64=std::uint64_t;
template<class T> using Vector_SJ=game_stl::Vector<T>;
struct Triple_SJ { std::uint32_t Words[3]; };
static_assert(sizeof(Triple_SJ)==12);
static_assert(offsetof(Triple_SJ,Words)==0x0);
struct Shape_SJ { std::uint32_t Words[15]; std::uint8_t Flags[2]; std::uint8_t Pad[2]; std::uint32_t Tail[5]; };
static_assert(offsetof(Shape_SJ,Flags)==0x3c);
static_assert(offsetof(Shape_SJ,Tail)==0x40);
static_assert(sizeof(Shape_SJ)==0x54);
static_assert(offsetof(Shape_SJ,Words)==0x0);
struct NamePair_SJ { game_stl::String First, Second; std::uint32_t Key; std::uint8_t Pad[4]; };
static_assert(offsetof(NamePair_SJ,Second)==0x20);
static_assert(offsetof(NamePair_SJ,Key)==0x40);
static_assert(sizeof(NamePair_SJ)==0x48);
static_assert(offsetof(NamePair_SJ,First)==0x0);
struct NamedValue_SJ { std::uint32_t Value; std::uint8_t Pad[4]; game_stl::String Name; };
static_assert(offsetof(NamedValue_SJ,Name)==8);
static_assert(sizeof(NamedValue_SJ)==0x28);
static_assert(offsetof(NamedValue_SJ,Value)==0x0);
struct Record116_SJ { std::uint32_t Words[29]; };
static_assert(sizeof(Record116_SJ)==0x74);
static_assert(offsetof(Record116_SJ,Words)==0x0);
struct Record80_SJ { game_stl::String First,Second; U64 Tail[2]; };
static_assert(sizeof(Record80_SJ)==0x50);
static_assert(offsetof(Record80_SJ,First)==0x0);
static_assert(offsetof(Record80_SJ,Second)==0x20);
static_assert(offsetof(Record80_SJ,Tail)==0x40);
struct Reference40_SJ { U64 Key; void* Reference; Vector_SJ<U64> Values; };
static_assert(sizeof(Reference40_SJ)==0x28);
static_assert(offsetof(Reference40_SJ,Key)==0x0);
static_assert(offsetof(Reference40_SJ,Reference)==0x8);
static_assert(offsetof(Reference40_SJ,Values)==0x10);
struct LuaVector_SJ { U64 Words[3]; };
static_assert(sizeof(LuaVector_SJ)==0x18);
static_assert(offsetof(LuaVector_SJ,Words)==0x0);
struct Record24_SJ { U64 First,Second; std::uint32_t Index; std::uint8_t Pad[4]; };
static_assert(offsetof(Record24_SJ,Index)==0x10);
static_assert(sizeof(Record24_SJ)==0x18);
static_assert(offsetof(Record24_SJ,First)==0x0);
static_assert(offsetof(Record24_SJ,Second)==0x8);
struct Record48_SJ { std::uint32_t Words[8]; std::uint8_t Flag; std::uint8_t Pad[7]; U64 Handle; };
static_assert(offsetof(Record48_SJ,Flag)==0x20);
static_assert(offsetof(Record48_SJ,Handle)==0x28);
static_assert(sizeof(Record48_SJ)==0x30);
static_assert(offsetof(Record48_SJ,Words)==0x0);
struct ConnectionRecord_SJ { std::uint32_t Id; std::uint16_t Flag; std::uint8_t Pad6[2]; void* Connection; std::uint32_t Kind; std::uint8_t Disabled; std::uint8_t Pad15[3]; std::uint32_t Index; std::uint8_t Pad1c[4]; };
static_assert(offsetof(ConnectionRecord_SJ,Connection)==8);
static_assert(offsetof(ConnectionRecord_SJ,Kind)==0x10);
static_assert(offsetof(ConnectionRecord_SJ,Disabled)==0x14);
static_assert(offsetof(ConnectionRecord_SJ,Index)==0x18);
static_assert(sizeof(ConnectionRecord_SJ)==0x20);
static_assert(offsetof(ConnectionRecord_SJ,Id)==0x0);
static_assert(offsetof(ConnectionRecord_SJ,Flag)==0x4);
U64 Grow_SJ(U64 capacity,U64 required,U64 maximum,bool saturate) {
    if(capacity>maximum-(capacity>>1)) {
        if(saturate) return maximum;
        leaf::Throw_Bad_Array_New_Length_Entry();
    }
    U64 result=(std::max)(required,capacity+(capacity>>1));
    if(result>maximum) leaf::Throw_Bad_Array_New_Length_Entry();
    return result;
}
template<class T> void Free_SJ(Vector_SJ<T>* v) {
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*sizeof(T));
}
template<class F> F Slot_SJ(void* object,std::size_t slot) {
    return (*reinterpret_cast<F* const*>(object))[slot];
}
// XML parser: filename +10, cursor +38, end +40, line +48 and column +4c.
struct XmlParser_SJ { std::uint8_t Pad0[0x10]; game_stl::String Filename; std::uint8_t Pad30[8]; const char* Cursor; const char* End; std::uint32_t Line,Column; };
static_assert(offsetof(XmlParser_SJ,Filename)==0x10);
static_assert(offsetof(XmlParser_SJ,Cursor)==0x38);
static_assert(offsetof(XmlParser_SJ,End)==0x40);
static_assert(offsetof(XmlParser_SJ,Line)==0x48);
static_assert(offsetof(XmlParser_SJ,Column)==0x4c);
// MultiLinkedListClass<SignalListenerClass>, RTTI 0x1408559c8; RefCountClass +48.
struct SignalList_SJ { void* Vtable; U64 Sentinel; void* First; std::uint8_t Pad18[0x30]; void* RefVtable; };
static_assert(offsetof(SignalList_SJ,Sentinel)==8);
static_assert(offsetof(SignalList_SJ,First)==0x10);
static_assert(offsetof(SignalList_SJ,RefVtable)==0x48);
static_assert(offsetof(SignalList_SJ,Vtable)==0x0);
struct Packet_SJ { void* Vtable; std::uint8_t Pad8[0x70]; std::uint32_t Kind; std::uint8_t Pad7c[4]; std::uint32_t Id,Count; std::uint8_t Pad88[0x10]; U64 Word; };
static_assert(offsetof(Packet_SJ,Kind)==0x78);
static_assert(offsetof(Packet_SJ,Id)==0x80);
static_assert(offsetof(Packet_SJ,Count)==0x84);
static_assert(offsetof(Packet_SJ,Word)==0x98);
static_assert(offsetof(Packet_SJ,Vtable)==0x0);
struct Sender_SJ { U64 Word; void* Transport; };
static_assert(offsetof(Sender_SJ,Transport)==8);
static_assert(offsetof(Sender_SJ,Word)==0x0);
struct HashNode_SJ { HashNode_SJ* Next; HashNode_SJ* Prev; U64 Key; void* Value; };
static_assert(offsetof(HashNode_SJ,Key)==0x10);
static_assert(offsetof(HashNode_SJ,Value)==0x18);
static_assert(offsetof(HashNode_SJ,Next)==0x0);
static_assert(offsetof(HashNode_SJ,Prev)==0x8);
struct HashBucket_SJ { HashNode_SJ* First; HashNode_SJ* Last; };
static_assert(offsetof(HashBucket_SJ,First)==0x0);
static_assert(offsetof(HashBucket_SJ,Last)==0x8);
struct LookupOwner_SJ { std::uint8_t Pad0[0x28]; void* Object; std::uint8_t Pad30[0xd0]; HashNode_SJ* Head; std::uint8_t Pad108[8]; HashBucket_SJ* Buckets; std::uint8_t Pad118[0x10]; U64 Mask; };
static_assert(offsetof(LookupOwner_SJ,Object)==0x28);
static_assert(offsetof(LookupOwner_SJ,Head)==0x100);
static_assert(offsetof(LookupOwner_SJ,Buckets)==0x110);
static_assert(offsetof(LookupOwner_SJ,Mask)==0x128);
}
namespace leaf {
std::uint32_t Parse_Xml_Header_SJ(void* self) {
    auto* p=static_cast<XmlParser_SJ*>(self); auto* cursor=p->Cursor; const auto* end=p->End;
    auto advance=[&] { if(*cursor=='\n') { ++p->Line; p->Column=0; } else ++p->Column; p->Cursor=++cursor; };
    while(*cursor!='<') { if(cursor>=end) break; advance(); }
    if(*cursor=='<' && cursor<end) advance();
    if(*cursor!='?') { Debug_Printf("xml parse error: file %s does not appear to be an xml file, it's missing the standard xml header.\012",p->Filename.c_str()); return 0x80640003; }
    while(*cursor!='>') { if(cursor>=end) return 0x80640008; advance(); }
    if(cursor>=end) return 0x80640008;
    advance(); return 0;
}
REIMPL_REPLACE(0x140239e90,Parse_Xml_Header_SJ);
void* Delete_Signal_List_SJ(void* self,std::uint32_t flags) {
    return engine::signals::Delete_Signal_List(self,flags);
}
REIMPL_REPLACE(0x140241790,Delete_Signal_List_SJ);

void* Lookup_Object_Value_SJ(void* self,std::uintptr_t argument) {
    auto* s=static_cast<LookupOwner_SJ*>(self); void* object=Find_Global_Child_SF(s->Object); if(!object) return nullptr;
    // signature from call site 0x1406b906b: RCX receiver, RDX argument, R8 vtable; RAX result used at full width.
    U64 key=Slot_SJ<U64(*)(void*,std::uintptr_t,void*)>(object,0x180/8)(object,argument,*static_cast<void**>(object));
    if(!key) return nullptr;
    auto hash=(static_cast<std::uint32_t>(key)^0xdeadbeefU)&0x7fffffffU;
    auto value=static_cast<std::int32_t>((hash%0x1f31d)*0x41a7-(hash/0x1f31d)*0xb14);
    if(value<0) value=static_cast<std::int32_t>(static_cast<std::uint32_t>(value)+0x7fffffffU);
    auto& bucket=s->Buckets[static_cast<U64>(static_cast<std::int64_t>(value))&s->Mask]; auto* n=bucket.Last;
    if(n==s->Head) return nullptr;
    while(key<n->Key) { if(n==bucket.First) return nullptr; n=n->Prev; }
    if(key>n->Key) return nullptr;
    if(!n) n=s->Head;
    return n==s->Head?nullptr:n->Value;
}
REIMPL_REPLACE(0x1406b9040,Lookup_Object_Value_SJ);
void* Concat_Prefix_String_SJ(void* output,const char* prefix,const void* suffix) {
    auto* out=static_cast<game_stl::String*>(output); auto* tail=static_cast<const game_stl::String*>(suffix);
    U64 count=std::strlen(prefix), tailSize=tail->Size;
    if(0x7fffffffffffffffULL-tailSize<count) Throw_Vector_Too_Long_RW();
    const char* text=tail->c_str(); U64 size=count+tailSize;
    out->Pointer=nullptr; out->Size=0; out->Capacity=0;
    U64 capacity=15; char* data=out->Buffer;
    if(size>15) { capacity=size|15; if(capacity>0x7fffffffffffffffULL) capacity=0x7fffffffffffffffULL; else capacity=(std::max)(capacity,U64{0x16}); data=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1)); out->Pointer=data; }
    out->Size=size; out->Capacity=capacity;
    std::memmove(data,prefix,count); std::memmove(data+count,text,tailSize); data[size]=0; return output;
}
REIMPL_REPLACE(0x140325360,Concat_Prefix_String_SJ);
void* Reallocate_Wide_Replace_SJ(void* self,U64 added,std::uintptr_t unused,U64 offset,U64 removed,const wchar_t* source,U64 count) {
    (void)unused; auto* s=static_cast<game_stl::WString*>(self); U64 oldSize=s->Size,oldCapacity=s->Capacity;
    constexpr U64 maximum=0x7ffffffffffffffeULL;
    if(maximum-oldSize<added) Throw_Vector_Too_Long_RW();
    U64 capacity=(oldSize+added)|7;
    if(capacity>maximum || oldCapacity>maximum-(oldCapacity>>1)) capacity=maximum;
    else capacity=(std::max)(capacity,oldCapacity+(oldCapacity>>1));
    auto* data=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(s,capacity+1));
    s->Capacity=capacity; s->Size=oldSize+added;
    auto* old=oldCapacity<8?s->Buffer:s->Pointer;
    std::memmove(data,old,offset*2); std::memmove(data+offset,source,count*2);
    std::memmove(data+offset+count,old+offset+removed,((oldSize-offset)-removed)*2+2);
    if(oldCapacity>=8) game_stl::Deallocate_Bytes(old,oldCapacity*2+2);
    s->Pointer=data; return self;
}
REIMPL_REPLACE(0x140201430,Reallocate_Wide_Replace_SJ);
void Reset_Records80_Storage_SJ(void* self,U64 requested) {
    auto* v=static_cast<Vector_SJ<Record80_SJ>*>(self); constexpr U64 maximum=0x333333333333333;
    if(requested>maximum) Throw_Container_Length_RX(); U64 cap=Grow_SJ((v->First?v->capacity():0),requested,maximum,true);
    if(v->First) { statics::Destroy_Range_Two_Strings<0x20,0,0x50>(reinterpret_cast<std::uint8_t*>(v->First),reinterpret_cast<std::uint8_t*>(v->Last)); Free_SJ(v); v->First=v->Last=v->End=nullptr; }
    auto* data=static_cast<Record80_SJ*>(game_stl::Allocate_Bytes(cap*0x50)); v->First=v->Last=data; v->End=data+cap;
}
REIMPL_REPLACE(0x140379710,Reset_Records80_Storage_SJ);
void* Insert_Triple_SJ(void* self,void* position,const void* value) {
    auto* v=static_cast<Vector_SJ<Triple_SJ>*>(self); auto* pos=static_cast<Triple_SJ*>(position);
    auto size=v->size(); constexpr U64 maximum=0x1555555555555555;
    if(size==maximum) Throw_Container_Length_RX(); auto index=pos-v->First; auto cap=Grow_SJ(v->capacity(),size+1,maximum,true);
    auto* data=static_cast<Triple_SJ*>(statics::Allocate_Record12_Storage(self,cap)); auto* inserted=data+index;
    *inserted=*static_cast<const Triple_SJ*>(value); auto* out=data;
    if(pos==v->Last) { for(auto* in=v->First;in!=v->Last;++in,++out) *out=*in; }
    else { for(auto* in=v->First;in!=pos;++in,++out) *out=*in; out=inserted+1; for(auto* in=pos;in!=v->Last;++in,++out) *out=*in; }
    Free_SJ(v); v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x1406527d0,Insert_Triple_SJ);
void* Insert_Shape_SJ(void* self,void* position,const void* value) {
    auto* v=static_cast<Vector_SJ<Shape_SJ>*>(self); auto* pos=static_cast<Shape_SJ*>(position); auto index=pos-v->First; auto size=v->size();
    constexpr U64 maximum=0x30c30c30c30c30c; if(size==maximum) Throw_Container_Length_RX(); auto cap=Grow_SJ(v->capacity(),size+1,maximum,false);
    auto* data=static_cast<Shape_SJ*>(game_stl::Allocate_Bytes(cap*sizeof(Shape_SJ))); auto* inserted=data+index; auto* src=static_cast<const Shape_SJ*>(value);
    for(unsigned i=0;i<15;++i) inserted->Words[i]=src->Words[i]; inserted->Flags[0]=src->Flags[0]; inserted->Flags[1]=src->Flags[1]; for(unsigned i=0;i<5;++i) inserted->Tail[i]=src->Tail[i];
    if(pos==v->Last) Copy_Shape_Range_Void_KL(v,v->First,v->Last,data);
    else { Copy_Shape_Range_KL(v,v->First,pos,data); Copy_Shape_Range_KL(v,pos,v->Last,inserted+1); }
    Free_SJ(v); v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x1403553b0,Insert_Shape_SJ);
void* Insert_Name_Pair_SJ(void* self,void* position,const void* value) {
    auto* v=static_cast<Vector_SJ<NamePair_SJ>*>(self); auto* pos=static_cast<NamePair_SJ*>(position); auto index=pos-v->First; auto size=v->size(); constexpr U64 maximum=0x38e38e38e38e38e;
    if(size==maximum) Throw_Container_Length_RX(); auto cap=Grow_SJ(v->capacity(),size+1,maximum,false); auto* data=static_cast<NamePair_SJ*>(game_stl::Allocate_Bytes(cap*sizeof(NamePair_SJ))); auto* inserted=data+index; auto* src=static_cast<const NamePair_SJ*>(value);
    bool first_constructed=false;
    try { Copy_String_Construct(&inserted->First,&src->First); first_constructed=true; Copy_String_Construct(&inserted->Second,&src->Second); }
    catch(...) { if(first_constructed)game_stl::Tidy(&inserted->First);game_stl::Deallocate_Bytes(data,cap*sizeof(NamePair_SJ));throw; }
    inserted->Key=src->Key;
    if(pos==v->Last) leaf::Relocate_Name_Pairs_IL(v->First,v->Last,data);
    else { leaf::Relocate_Name_Pairs_IL(v->First,pos,data); leaf::Relocate_Name_Pairs_IL(pos,v->Last,inserted+1); }
    if(v->First) { for(auto* in=v->First;in!=v->Last;++in) { game_stl::Tidy(&in->Second); game_stl::Tidy(&in->First); } Free_SJ(v); }
    v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x140513b00,Insert_Name_Pair_SJ);
void* Insert_Named_Value_SJ(void* self,void* position,void* value) {
    auto* v=static_cast<Vector_SJ<NamedValue_SJ>*>(self); auto* pos=static_cast<NamedValue_SJ*>(position); auto index=pos-v->First; auto size=v->size(); constexpr U64 maximum=0x666666666666666;
    if(size==maximum) Throw_Container_Length_RX(); auto cap=Grow_SJ(v->capacity(),size+1,maximum,true); auto* data=static_cast<NamedValue_SJ*>(game_stl::Allocate_Bytes(cap*sizeof(NamedValue_SJ))); auto* inserted=data+index; auto* src=static_cast<NamedValue_SJ*>(value);
    inserted->Value=src->Value; inserted->Name.Pointer=nullptr; inserted->Name.Size=0; inserted->Name.Capacity=0; inserted->Name=src->Name; game_stl::Construct_Empty(&src->Name);
    if(pos==v->Last) Move_String_Records40_LU(v->First,v->Last,data);
    else { Move_String_Records40_LU(v->First,pos,data); Move_String_Records40_LU(pos,v->Last,inserted+1); }
    Replace_Named_Value_Storage_JS(v,data,size+1,cap); return inserted;
}
REIMPL_REPLACE(0x140514250,Insert_Named_Value_SJ);
void* Insert_Record116_SJ(void* self,void* position,const void* value) {
    auto* v=static_cast<Vector_SJ<Record116_SJ>*>(self); auto* pos=static_cast<Record116_SJ*>(position); auto index=pos-v->First; auto size=v->size(); constexpr U64 maximum=0x234f72c234f72c2;
    if(size==maximum) Throw_Container_Length_RX(); auto cap=Grow_SJ(v->capacity(),size+1,maximum,true); auto* data=static_cast<Record116_SJ*>(statics::Allocate<116>(v,cap)); auto* inserted=data+index;
    leaf::Copy_Line_Segment116_JR(inserted,value);
    if(pos==v->Last) { auto* out=data; for(auto* in=v->First;in!=v->Last;++in,++out) leaf::Copy_Line_Segment116_JR(out,in); }
    else { reimpl::original<void(*)(void*,void*,void*,void*)>(0x140380370)(v,v->First,pos,data); reimpl::original<void(*)(void*,void*,void*,void*)>(0x140380370)(v,pos,v->Last,inserted+1); }
    leaf::Rebind_Line_Record_Vector_IK(v,data,size+1,cap); return inserted;
}
REIMPL_REPLACE(0x14037e100,Insert_Record116_SJ);
void Grow_Records24_SJ(void* self,U64 requested) {
    auto* v=static_cast<Vector_SJ<Record24_SJ>*>(self); constexpr U64 maximum=0xaaaaaaaaaaaaaaa;
    if(requested>maximum) Throw_Container_Length_RX(); auto size=v->size(); auto cap=Grow_SJ(v->capacity(),requested,maximum,false); auto* data=static_cast<Record24_SJ*>(game_stl::Allocate_Bytes(cap*sizeof(Record24_SJ)));
    for(U64 i=size;i!=requested;++i) { data[i].First=0; data[i].Second=0; data[i].Index=0xffffffff; }
    auto* out=data; for(auto* in=v->First;in!=v->Last;++in,++out) { out->First=in->First; out->Second=in->Second; out->Index=in->Index; }
    Free_SJ(v); v->First=data; v->Last=data+requested; v->End=data+cap;
}
REIMPL_REPLACE(0x1403eeb10,Grow_Records24_SJ);
void Grow_Reference_Records_SJ(void* self,U64 requested) {
    auto* v=static_cast<Vector_SJ<Reference40_SJ>*>(self); constexpr U64 maximum=0x666666666666666;
    if(requested>maximum) Throw_Container_Length_RX(); auto size=v->size(); auto cap=Grow_SJ(v->capacity(),requested,maximum,false); auto* data=static_cast<Reference40_SJ*>(game_stl::Allocate_Bytes(cap*sizeof(Reference40_SJ)));
    for(U64 i=size;i!=requested;++i) { data[i].Key=0; data[i].Reference=nullptr; data[i].Values={nullptr,nullptr,nullptr}; }
    Copy_Reference_Records_RB(v,v->First,v->Last,data);
    if(v->First) { for(auto* in=v->First;in!=v->Last;++in) Destroy_Reference_Record_RB(in); Free_SJ(v); }
    v->First=data; v->Last=data+requested; v->End=data+cap;
}
REIMPL_REPLACE(0x140584b90,Grow_Reference_Records_SJ);
void Grow_Lua_Vectors_SJ(void* self,U64 requested) {
    auto* v=static_cast<Vector_SJ<LuaVector_SJ>*>(self); constexpr U64 maximum=0xaaaaaaaaaaaaaaa;
    if(requested>maximum) Throw_Container_Length_RX(); auto size=v->size(); auto cap=Grow_SJ(v->capacity(),requested,maximum,false); auto* data=static_cast<LuaVector_SJ*>(game_stl::Allocate_Bytes(cap*sizeof(LuaVector_SJ)));
    for(U64 i=size;i!=requested;++i) data[i].Words[0]=data[i].Words[1]=data[i].Words[2]=0;
    Destroy_Lua_Function_Vectors_MT(data+requested,data+requested);
    reimpl::original<void(*)(void*,void*,void*,void*)>(0x140689520)(v,v->First,v->Last,data);
    if(v->First) { Destroy_Lua_Function_Vectors_MT(v->First,v->Last); Free_SJ(v); }
    v->First=data; v->Last=data+requested; v->End=data+cap;
}
REIMPL_REPLACE(0x1406884c0,Grow_Lua_Vectors_SJ);
void Grow_Records48_SJ(void* self,U64 requested) {
    auto* v=static_cast<Vector_SJ<Record48_SJ>*>(self); constexpr U64 maximum=0x555555555555555;
    if(requested>maximum) Throw_Container_Length_RX(); auto size=v->size(); auto cap=Grow_SJ(v->capacity(),requested,maximum,false); auto* data=static_cast<Record48_SJ*>(game_stl::Allocate_Bytes(cap*sizeof(Record48_SJ)));
    for(U64 i=size;i!=requested;++i) { for(auto& word:data[i].Words) word=0; data[i].Flag=0; data[i].Handle=0; }
    leaf_di::Copy_Records48_Forward(v,v->First,v->Last,data); Free_SJ(v);
    v->First=data; v->Last=data+requested; v->End=data+cap;
}
REIMPL_REPLACE(0x140596320,Grow_Records48_SJ);
void Grow_Connection_Records_SJ(void* self,U64 requested) {
    auto* v=static_cast<Vector_SJ<ConnectionRecord_SJ>*>(self); constexpr U64 maximum=0x7ffffffffffffff;
    if(requested>maximum) Throw_Container_Length_RX(); auto size=v->size(); auto cap=Grow_SJ(v->capacity(),requested,maximum,false); auto* data=static_cast<ConnectionRecord_SJ*>(game_stl::Allocate_Bytes(cap*sizeof(ConnectionRecord_SJ)));
    for(U64 i=size;i!=requested;++i) { reimpl::original<void*(*)(void*,std::int32_t,std::uint16_t)>(0x140202370)(data+i,0,0); data[i].Connection=nullptr; data[i].Kind=0; data[i].Disabled=0; }
    auto* out=data; for(auto* in=v->First;in!=v->Last;++in,++out) std::memcpy(out,in,sizeof(*out));
    Free_SJ(v); v->First=data; v->Last=data+requested; v->End=data+cap;
}
REIMPL_REPLACE(0x14024c9f0,Grow_Connection_Records_SJ);
} // namespace leaf

namespace {
struct DequeMap_SJ { U64 Unused; void** Map; U64 MapSize,Offset; };
static_assert(offsetof(DequeMap_SJ,Map)==8);
static_assert(offsetof(DequeMap_SJ,MapSize)==0x10);
static_assert(offsetof(DequeMap_SJ,Offset)==0x18);
struct UiPair_SJ { void* First; void* Second; };
static_assert(offsetof(UiPair_SJ,First)==0x0);
static_assert(offsetof(UiPair_SJ,Second)==0x8);
struct UiNode_SJ { UiNode_SJ* Left; UiNode_SJ* Parent; UiNode_SJ* Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[6]; void* Key; UiPair_SJ* Value; };
static_assert(offsetof(UiNode_SJ,Nil)==0x19);
static_assert(offsetof(UiNode_SJ,Key)==0x20);
static_assert(offsetof(UiNode_SJ,Value)==0x28);
static_assert(offsetof(UiNode_SJ,Left)==0x0);
static_assert(offsetof(UiNode_SJ,Parent)==0x8);
static_assert(offsetof(UiNode_SJ,Right)==0x10);
static_assert(offsetof(UiNode_SJ,Color)==0x18);
struct UiOwner_SJ { std::uint8_t Pad0[0x1008]; float Width,Height; std::uint8_t Pad1010[0xfe8]; UiNode_SJ* Head; };
static_assert(offsetof(UiOwner_SJ,Width)==0x1008);
static_assert(offsetof(UiOwner_SJ,Height)==0x100c);
static_assert(offsetof(UiOwner_SJ,Head)==0x1ff8);
struct ProjectionGlobal_SJ { std::uint8_t Pad0[0x90]; void* Projection; };
static_assert(offsetof(ProjectionGlobal_SJ,Projection)==0x90);
struct ConnectionOwner_SJ { std::uint8_t Pad0[0x10]; Vector_SJ<ConnectionRecord_SJ> Records; std::uint8_t Pad28[4]; std::int32_t Selected; };
static_assert(offsetof(ConnectionOwner_SJ,Records)==0x10);
static_assert(offsetof(ConnectionOwner_SJ,Selected)==0x2c);
struct SignalObject_SJ { std::uint8_t Pad0[0x38]; std::uint8_t Signal; };
static_assert(offsetof(SignalObject_SJ,Signal)==0x38);
struct PathRecord_SJ { std::uint8_t Pad0[0x24]; std::int32_t Kind; SignalObject_SJ* Object; std::uint8_t Pad30[0x38]; };
static_assert(offsetof(PathRecord_SJ,Kind)==0x24);
static_assert(offsetof(PathRecord_SJ,Object)==0x28);
static_assert(sizeof(PathRecord_SJ)==0x68);
struct PathOwner_SJ { std::uint8_t Pad0[0xe8]; Vector_SJ<PathRecord_SJ> Records; std::uint8_t Pad100[0xc0]; std::int32_t State; std::uint8_t Pad1c4[0x48]; float Timeout; void* Validator; std::uint8_t Pad218[8]; void* Element; };
static_assert(offsetof(PathOwner_SJ,Records)==0xe8);
static_assert(offsetof(PathOwner_SJ,State)==0x1c0);
static_assert(offsetof(PathOwner_SJ,Timeout)==0x20c);
static_assert(offsetof(PathOwner_SJ,Validator)==0x210);
static_assert(offsetof(PathOwner_SJ,Element)==0x220);
}
namespace leaf {
void Grow_Deque_Map_SJ(void* self,U64 additional) {
    auto* s=static_cast<DequeMap_SJ*>(self); U64 capacity=s->MapSize?s->MapSize:1;
    while(capacity-s->MapSize<additional || capacity<8) { if(0xfffffffffffffffULL-capacity<capacity) Throw_Deque_Too_Long_SA(); capacity+=capacity; }
    U64 growth=capacity-s->MapSize, offset=s->Offset>>2;
    if(capacity>0x1fffffffffffffffULL) Throw_Bad_Array_New_Length_Entry();
    auto** data=static_cast<void**>(game_stl::Allocate_Bytes(capacity*8));
    U64 tail=s->MapSize-offset; std::memmove(data+offset,s->Map+offset,tail*8); auto** dest=data+offset+tail;
    if(growth<offset) { std::memmove(dest,s->Map,growth*8); std::memmove(data,s->Map+growth,(offset-growth)*8); std::memset(data+offset-growth,0,growth*8); }
    else { std::memmove(dest,s->Map,offset*8); std::memset(dest+offset,0,(growth-offset)*8); std::memset(data,0,offset*8); }
    if(s->Map) game_stl::Deallocate_Bytes(s->Map,s->MapSize*8);
    s->MapSize+=growth; s->Map=data;
}
REIMPL_REPLACE(0x14050fec0,Grow_Deque_Map_SJ);
bool Position_Object_Markers_SJ(void* self,void* object,const void* point,std::uint8_t shifted) {
    if(!object) return false;
    // signature from call site 0x1403060d5: RCX object, EDX 0x16, R8 point, R9B shifted are entry values.
    if(!Slot_SJ<void*(*)(void*,std::uint32_t,const void*,std::uint8_t)>(object,2)(object,0x16,point,shifted)) return false;
    auto* s=static_cast<UiOwner_SJ*>(self); float xy[2]={0,0}; bool front;
    auto* global=*engine::modes::Manager_Field<ProjectionGlobal_SJ*,0x38>();
    Project_World_Point_BW(global->Projection,point,xy,xy+1,&front);
    xy[0]*=s->Width; xy[1]*=s->Height; if(shifted) xy[1]+=s->Height*0.048f;
    // COMISS/JB treats unordered comparisons as outside.
    U64 visible=(xy[0]>=-64.0f && s->Width+64.0f>=xy[0] && xy[1]>=-64.0f && s->Height+64.0f>=xy[1] && !front)?1:0;
    auto* head=s->Head; auto* candidate=head; auto* n=head->Parent;
    while(!n->Nil) { if(reinterpret_cast<std::uintptr_t>(n->Key)<reinterpret_cast<std::uintptr_t>(object)) n=n->Right; else { candidate=n; n=n->Left; } }
    if(candidate->Nil || reinterpret_cast<std::uintptr_t>(object)<reinterpret_cast<std::uintptr_t>(candidate->Key) || candidate==head) return false;
    Set_Component_Position_OQ(candidate->Value->First,xy,nullptr,1); Set_Component_Position_OQ(candidate->Value->Second,xy,nullptr,1);
    void* first=candidate->Value->First;
    // signature from call site 0x14030623e: RCX marker, EDX/R8D/R9D zero; result ignored.
    Slot_SJ<void(*)(void*,std::uint32_t,std::uint32_t,std::uint32_t)>(first,0x110/8)(first,0,0,0);
    Set_Pointer_Slot_RX(candidate->Value->First,reinterpret_cast<void*>(visible),2); Set_Pointer_Slot_RX(candidate->Value->Second,reinterpret_cast<void*>(visible),2); return true;
}
REIMPL_REPLACE(0x1403060a0,Position_Object_Markers_SJ);
void Remove_Connection_Record_SJ(void* self,std::int32_t index) {
    auto* s=static_cast<ConnectionOwner_SJ*>(self); if(index<0 || index>=static_cast<std::int32_t>(s->Records.size())) return;
    auto* record=s->Records.First+index;
    if(record->Kind==1) { void* found=Find_Connection_By_Address(net::Primary_Connections(),record); if(found) net::Manager_Remove(net::Primary_Connections(),found); }
    else {
        void* packet=Acquire_Packet_PO(net::Primary_Packet_Pool(),0);
        if(packet) {
            // signature from call site 0x14024fc9e: RCX packet, RDX its loaded vtable; no result read.
            Slot_SJ<void(*)(void*,void*)>(packet,0)(packet,*static_cast<void**>(packet));
            net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind13),packet);
            static_cast<BitStreamClass*>(packet)->BitStreamClass::Write_Bits(2,0x20);
            leaf::Query_Connection_Reliable(record->Connection,packet,nullptr);
        }
    }
    if(record->Connection) net::Manager_Remove(net::Primary_Connections(),record->Connection);
    if(s->Selected==index) s->Selected=-1;
    auto* end=s->Records.Last;
    for(auto* in=s->Records.First+index+1;in!=end;++in) { auto* out=in-1; Copy_Word_RW(out,in); out->Connection=in->Connection; out->Kind=in->Kind; out->Disabled=in->Disabled; out->Index=in->Index; }
    --s->Records.Last; auto selected=s->Selected;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Records.size());++i) { s->Records.First[i].Index=static_cast<std::uint32_t>(i); selected=s->Selected; if(selected==-1 && s->Records.First[i].Kind==7 && !s->Records.First[i].Disabled) { s->Selected=i; selected=i; } }
    if(selected==-1) Reset_Lua_Debugger_State_CU();
}
REIMPL_REPLACE(0x14024fc30,Remove_Connection_Record_SJ);
void Reconcile_Object_Path_SJ(void* self,void* oldObject,void* newObject) {
    if(!oldObject || !newObject) return; auto* s=static_cast<PathOwner_SJ*>(self); if(s->Records.First==s->Records.Last) return;
    bool found=false; auto* p=s->Records.First+1;
    while(p!=s->Records.Last) {
        if(p->Object!=oldObject) { ++p; continue; } found=true;
        bool keep=false;
        if(p->Kind==3 && p->Object && Has_Mask_Bits_SD(p,2) && s->Validator) {
            // signature from call site 0x140410431: RCX validator, RDX new object, R8 path record; AL tested.
            keep=Slot_SJ<bool(*)(void*,void*,void*)>(s->Validator,7)(s->Validator,newObject,p);
        }
        if(keep) {
            for(auto key:{0x10,0x1a,0x2e}) { void* generator=p->Object?&p->Object->Signal:nullptr; Attach_Signal_If_Present_QP(statics::Signal_Generator(),generator,newObject,key); }
            ++p;
        } else { void* result; Erase_Path_Record_CR(&s->Records,&result,p); p=static_cast<PathRecord_SJ*>(result); }
    }
    if(!found) return; s->Timeout=-1.0f; s->State=5;
    auto* original=static_cast<SignalObject_SJ*>(oldObject);
    for(auto key:{0x10,0x1a,0x2e}) Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),&original->Signal,newObject,static_cast<std::uint32_t>(key));
    if(s->Element) { reinterpret_cast<LocomotorElement*>(s->Element)->~LocomotorElement(); game_stl::Game_Delete(s->Element,0x70); } s->Element=nullptr;
}
REIMPL_REPLACE(0x140410350,Reconcile_Object_Path_SJ);
}

namespace {
// Object keys are copied by 1404ad4a0: tag +0, pointer +8, identity +10, discriminator +18.
struct EffectKey_SJ { std::uint32_t Tag; std::uint8_t Pad4[4]; void* Object; U64 Identity; std::uint32_t Kind; std::uint8_t Pad1c[4]; };
static_assert(offsetof(EffectKey_SJ,Object)==8);
static_assert(offsetof(EffectKey_SJ,Identity)==0x10);
static_assert(offsetof(EffectKey_SJ,Kind)==0x18);
static_assert(sizeof(EffectKey_SJ)==0x20);
static_assert(offsetof(EffectKey_SJ,Tag)==0x0);
struct EffectNode_SJ { EffectNode_SJ* Next; EffectNode_SJ* Prev; union { float Amount; std::uint8_t Enabled; }; std::int32_t Expiry; std::uint32_t NameCrc; std::uint8_t Pad1c[4]; EffectKey_SJ Key; };
static_assert(offsetof(EffectNode_SJ,Amount)==0x10);
static_assert(offsetof(EffectNode_SJ,Expiry)==0x14);
static_assert(offsetof(EffectNode_SJ,NameCrc)==0x18);
static_assert(offsetof(EffectNode_SJ,Key)==0x20);
static_assert(sizeof(EffectNode_SJ)==0x40);
static_assert(offsetof(EffectNode_SJ,Next)==0x0);
static_assert(offsetof(EffectNode_SJ,Prev)==0x8);
static_assert(offsetof(EffectNode_SJ,Enabled)==0x10);
struct EffectList_SJ { EffectNode_SJ* Head; U64 Size; };
static_assert(offsetof(EffectList_SJ,Head)==0x0);
static_assert(offsetof(EffectList_SJ,Size)==0x8);
struct EffectState_SJ { std::uint8_t Pad0[0x250]; EffectList_SJ Enabled; std::uint8_t Pad260[8]; EffectList_SJ Amounts; };
static_assert(offsetof(EffectState_SJ,Enabled)==0x250);
static_assert(offsetof(EffectState_SJ,Amounts)==0x268);
struct EffectTarget_SJ { std::uint8_t Pad0[0xb8]; EffectState_SJ* Effects; std::uint8_t Padc0[0x1d8]; void* Type; };
static_assert(offsetof(EffectTarget_SJ,Effects)==0xb8);
static_assert(offsetof(EffectTarget_SJ,Type)==0x298);
struct EffectType_SJ { std::uint8_t Pad0[0x120]; game_stl::String Name; };
static_assert(offsetof(EffectType_SJ,Name)==0x120);
struct EffectConfig_SJ { std::uint8_t Pad0[0x17c]; float Min,Max,Threshold; };
static_assert(offsetof(EffectConfig_SJ,Min)==0x17c);
static_assert(offsetof(EffectConfig_SJ,Max)==0x180);
static_assert(offsetof(EffectConfig_SJ,Threshold)==0x184);
void Copy_Effect_Name_SJ(game_stl::String* out,const game_stl::String* source) {
    const auto* text=source->c_str(); auto size=source->Size;
    if(size<16) { std::memcpy(out->Buffer,text,16); out->Capacity=15; }
    else { auto cap=(std::min)(size|15,U64{0x7fffffffffffffff}); out->Pointer=static_cast<char*>(game_stl::Allocate_Bytes(cap+1)); std::memmove(out->Pointer,text,size+1); out->Capacity=cap; }
    out->Size=size;
}
void Append_Effect_Node_SJ(EffectList_SJ* list,EffectNode_SJ* node) {
    ++list->Size; auto* prev=list->Head->Prev; node->Prev=prev; node->Next=list->Head; list->Head->Prev=node; prev->Next=node;
}
struct FogType_SJ { std::uint8_t Pad0[0xf8]; game_stl::String Name; };
static_assert(offsetof(FogType_SJ,Name)==0xf8);
struct FogRecord_SJ { void* Model; U64 Unknown8; float (*Points)[3]; std::int32_t PointCount; std::uint8_t Pad1c[0xc]; FogType_SJ* Type; };
static_assert(offsetof(FogRecord_SJ,Model)==0);
static_assert(offsetof(FogRecord_SJ,Points)==0x10);
static_assert(offsetof(FogRecord_SJ,PointCount)==0x18);
static_assert(offsetof(FogRecord_SJ,Type)==0x28);
struct FogNode_SJ { FogNode_SJ* Left; FogNode_SJ* Parent; FogNode_SJ* Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[6]; std::uint32_t Id; std::uint8_t Pad24[4]; FogRecord_SJ* Value; };
static_assert(offsetof(FogNode_SJ,Nil)==0x19);
static_assert(offsetof(FogNode_SJ,Id)==0x20);
static_assert(offsetof(FogNode_SJ,Value)==0x28);
static_assert(offsetof(FogNode_SJ,Left)==0x0);
static_assert(offsetof(FogNode_SJ,Parent)==0x8);
static_assert(offsetof(FogNode_SJ,Right)==0x10);
static_assert(offsetof(FogNode_SJ,Color)==0x18);
struct FogMode_SJ { std::uint8_t Pad0[0x18]; void* Registry; };
static_assert(offsetof(FogMode_SJ,Registry)==0x18);
struct FogOwner_SJ { FogNode_SJ* Head; U64 Size; void* Renderer; FogMode_SJ* Mode; };
static_assert(offsetof(FogOwner_SJ,Renderer)==0x10);
static_assert(offsetof(FogOwner_SJ,Mode)==0x18);
static_assert(offsetof(FogOwner_SJ,Head)==0x0);
static_assert(offsetof(FogOwner_SJ,Size)==0x8);
FogNode_SJ* Next_Fog_Node_SJ(FogNode_SJ* n) {
    if(!n->Right->Nil) { n=n->Right; while(!n->Left->Nil) n=n->Left; return n; }
    auto* p=n->Parent; while(!p->Nil && n==p->Right) { n=p; p=p->Parent; } return p;
}
struct CommandRecord_SJ { U64 First; void* Object; U64 Tail[3]; };
static_assert(offsetof(CommandRecord_SJ,Object)==8);
static_assert(sizeof(CommandRecord_SJ)==0x28);
static_assert(offsetof(CommandRecord_SJ,First)==0x0);
static_assert(offsetof(CommandRecord_SJ,Tail)==0x10);
// Dynamic pointer vectors begin at +1188 and +18c0; counts and backing arrays use DynamicVectorClass.
struct CommandOwner_SJ {
    std::uint8_t Pad0[0x1188]; DynamicVectorClass<void*> Secondary[77]; DynamicVectorClass<void*> Primary[77];
    std::uint8_t Pad1ff8[0x38]; void* Selected; std::uint8_t Pad2038[0x60]; void* Tactical; std::uint8_t Pad20a0[0x14]; std::int32_t SelectionMode; void* SelectionContext;
    std::uint8_t Pad20c0[0xe0]; void* Component; std::uint8_t Pad21a8[0x80]; U64 RecordsVtable; CommandRecord_SJ* Records; std::int32_t RecordCount; std::uint32_t RecordCapacity;
};
static_assert(offsetof(CommandOwner_SJ,Secondary)==0x1188);
static_assert(offsetof(CommandOwner_SJ,Primary)==0x18c0);
static_assert(offsetof(CommandOwner_SJ,Selected)==0x2030);
static_assert(offsetof(CommandOwner_SJ,Tactical)==0x2098);
static_assert(offsetof(CommandOwner_SJ,SelectionMode)==0x20b4);
static_assert(offsetof(CommandOwner_SJ,SelectionContext)==0x20b8);
static_assert(offsetof(CommandOwner_SJ,Component)==0x21a0);
static_assert(offsetof(CommandOwner_SJ,Records)==0x2230);
static_assert(offsetof(CommandOwner_SJ,RecordCount)==0x2238);
static_assert(offsetof(CommandOwner_SJ,RecordCapacity)==0x223c);
void Remove_Command_Pointer_SJ(DynamicVectorClass<void*>* v,void* object) {
    if(!v->Vector) return; for(std::int32_t i=0;i<v->ActiveCount;++i) if(v->Vector[i]==object) { if(i!=-1) leaf::Erase_Pointer_Vector_BP(v,i); break; }
}
}
namespace leaf {
void Apply_Amount_Effect_SJ(void* self,void* object) {
    if(!object || !static_cast<EffectTarget_SJ*>(object)->Type) return;
    auto* target=gameobject::Find_Chain_Object_With_Marker(static_cast<GameObjectClass*>(object)); if(!target) return;
    // signature from call site 0x14070848c: RCX target, EDX 3, R8 loaded vtable; full RAX used.
    void* component=Slot_SJ<void*(*)(void*,std::uint32_t,void*)>(target,2)(target,3,*reinterpret_cast<void**>(target));
    if(!component) return; auto* effects=static_cast<EffectTarget_SJ*>(static_cast<void*>(target))->Effects; if(!effects) return;
    auto* config=static_cast<EffectConfig_SJ*>(self); float unit=leaf_h::Random_Unit();
    float amount=leaf_h::Random_Float_Between(config->Threshold>unit?0.0f:config->Min,config->Threshold>unit?config->Max:0.0f);
    amount*=reimpl::original<float(*)(void*,void*)>(0x1403f8a60)(component,target);
    game_stl::String name; Copy_Effect_Name_SJ(&name,&static_cast<EffectType_SJ*>(static_cast<EffectTarget_SJ*>(object)->Type)->Name);
    EffectKey_SJ key; void* actual=Init_Object_Key_From_Name(self,&key,object,0);
    // The duration constant 0x140891814 is -1.0f, so no clock calls occur and expiry is -1.
    auto* n=effects->Amounts.Head->Next;
    while(n!=effects->Amounts.Head && leaf_h::Record_Key_Not_Equal(reinterpret_cast<const leaf_h::RecordKey*>(&n->Key),static_cast<const leaf_h::RecordKey*>(actual))) n=n->Next;
    if(n!=effects->Amounts.Head) { n->Amount=amount; n->Expiry=-1; n->NameCrc=name.c_str()?crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(std::strlen(name.c_str())),0):0; }
    else {
        EffectKey_SJ copied; Copy_Object_Key_Record_Entry(&copied,actual);
        std::uint32_t crc=name.c_str()?crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(std::strlen(name.c_str())),0):0;
        if(effects->Amounts.Size==0x3ffffffffffffffULL) reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));
        n=static_cast<EffectNode_SJ*>(game_stl::Game_New(0x40)); n->Amount=amount; n->Expiry=-1; n->NameCrc=crc; Copy_Object_Key_Record_Entry(&n->Key,&copied); Append_Effect_Node_SJ(&effects->Amounts,n); Clear_Object_Key_Record(&copied);
    }
    Clear_Object_Key_Record(&key); if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    Apply_Effect_To_Two_Objects_CG(self,object,target);
}
REIMPL_REPLACE(0x140708430,Apply_Amount_Effect_SJ);
bool Apply_Enabled_Effect_SJ(void* self,void* object,void* target,std::uintptr_t pass_r9) {
    // signature from call site 0x14070915e: RCX effect, untouched RDX object, R8 target and R9 entry argument; AL tested.
    if(!Slot_SJ<bool(*)(void*,void*,void*,std::uintptr_t)>(self,5)(self,object,target,pass_r9)) return false;
    auto* effects=static_cast<EffectTarget_SJ*>(target)->Effects; if(!effects) return false;
    game_stl::String name; Copy_Effect_Name_SJ(&name,&static_cast<EffectType_SJ*>(static_cast<EffectTarget_SJ*>(object)->Type)->Name);
    EffectKey_SJ key,copied; void* actual=Init_Object_Key_From_Name(self,&key,object,0); Copy_Object_Key_Record_Entry(&copied,actual);
    std::uint32_t crc=name.c_str()?crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(std::strlen(name.c_str())),0):0;
    if(effects->Enabled.Size==0x3ffffffffffffffULL) reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));
    auto* n=static_cast<EffectNode_SJ*>(game_stl::Game_New(0x40)); n->Enabled=1; n->Expiry=-1; n->NameCrc=crc; Copy_Object_Key_Record_Entry(&n->Key,&copied); Append_Effect_Node_SJ(&effects->Enabled,n);
    Clear_Object_Key_Record(&copied); Clear_Object_Key_Record(&key); if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    Apply_Named_Object_Effect(self,object,target,0,1); Apply_Effect_To_Two_Objects_CG(self,object,target); return true;
}
REIMPL_REPLACE(0x140709140,Apply_Enabled_Effect_SJ);
void Update_Fogged_Models_SJ(void* self) {
    auto* s=static_cast<FogOwner_SJ*>(self);if(!s->Mode||!s->Renderer)return;
    struct Context {FogMode_SJ* Mode;void* Registry;std::int32_t Player;};
    Context context{s->Mode,s->Mode->Registry,Current_Pointer_Field_4C(::players::Primary_Field<void>())};
    engine::modes::fog::Update(self,{&context,
        [](void*,void* model){Update_Model_Animations_RS(model,static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()),0);},
        [](void* raw,std::int32_t id){return collision::Find_Object_By_Id(static_cast<Context*>(raw)->Registry,static_cast<std::uint32_t>(id))!=nullptr;},
        [](void* raw,const float* point){auto* c=static_cast<Context*>(raw);return GameModeClass_Grid_Point_OJ(c->Mode,c->Player,point,0)!=0;}});
}
REIMPL_REPLACE(0x1404ec2e0,Update_Fogged_Models_SJ);
void Remove_Command_Object_SJ(void* self,void* object) {
    if(!object) return; auto* s=static_cast<CommandOwner_SJ*>(self);
    if(s->SelectionMode==2) { auto ui=leaf_c::Global_Table72_Value(0x217); if(reinterpret_cast<void*>(leaf_c::Root_Slot(reinterpret_cast<leaf_c::ParentSlotNode*>(ui),0))==object) CommandBar_Set_Selection_OT(self,0,0); }
    if(s->SelectionMode==1) for(std::int32_t i=0x211;i<0x217;++i) { auto ui=leaf_c::Global_Table72_Value(i); if(ui && reinterpret_cast<void*>(leaf_c::Root_Slot(reinterpret_cast<leaf_c::ParentSlotNode*>(ui),1))==object) { s->SelectionMode=0; s->SelectionContext=nullptr; auto panel=leaf_c::Global_Table72_Value(0x210); if(panel) {
        void* receiver=reinterpret_cast<void*>(panel);
        // signature from call site 0x1402e9e02: RCX panel, DL 1, R8 loaded vtable; no return read.
        Slot_SJ<void(*)(void*,std::uint8_t,void*)>(receiver,15)(receiver,1,*static_cast<void**>(receiver));
    } } }
    if(s->Selected==object) s->Selected=nullptr;
    if(s->Component && reinterpret_cast<void*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(s->Component),0))==object) { Set_Pointer_Slot_RX(s->Component,nullptr,0); s->Component=nullptr; }
    if(s->Tactical==object) Reset_Tactical_Components_PT(self);
    void* type=GameObject_Get_Effective_Type_OV(object); if(!type) return;
    auto category=collision::Type_Behavior_Index(type,0); Remove_Command_Pointer_SJ(s->Primary+category,object);
    category=collision::Type_Behavior_Index(type,1); if(category) Remove_Command_Pointer_SJ(s->Primary+category,object); Remove_Command_Pointer_SJ(s->Secondary+category,object);
    auto sourceIndex=s->RecordCount;
    for(std::int32_t i=sourceIndex-1;i>=0;--i,--sourceIndex) {
        if(s->Records[i].Object!=object || i>=s->RecordCount) continue;
        auto moveCount=static_cast<std::uint32_t>(s->RecordCount-i-1);
        if(moveCount) {
            if(s->RecordCapacity&0x80000000U) std::memmove(s->Records+i,s->Records+sourceIndex,static_cast<std::size_t>(static_cast<std::int32_t>(moveCount))*0x28);
            else if(static_cast<std::int32_t>(moveCount)>0) {
                if(i>sourceIndex) { auto from=s->RecordCount-1; auto to=i-1+static_cast<std::int32_t>(moveCount); for(std::uint32_t j=0;j<moveCount;++j) { s->Records[to]=s->Records[from]; --to; --from; } }
                else for(std::uint32_t j=0;j<moveCount;++j) s->Records[i+j]=s->Records[i+j+1];
            }
        }
        --s->RecordCount;
    }
}
REIMPL_REPLACE(0x1402e9d60,Remove_Command_Object_SJ);
}

namespace {
struct Component80_SJ {
    U64 Header; float Position[3]; float Width,Height; std::uint8_t Pad1c[0x14]; float Scale; std::uint8_t Pad34[4]; std::uint32_t Color; std::uint8_t Pad3c[0x14];
};
static_assert(offsetof(Component80_SJ,Position)==8);
static_assert(offsetof(Component80_SJ,Width)==0x14);
static_assert(offsetof(Component80_SJ,Height)==0x18);
static_assert(offsetof(Component80_SJ,Scale)==0x30);
static_assert(offsetof(Component80_SJ,Color)==0x38);
static_assert(sizeof(Component80_SJ)==0x50);
struct ComponentType_SJ { std::uint8_t Pad0[0x2f8]; float Offset[2]; std::uint8_t Pad300[0xe2]; std::int8_t PositionFlags; std::uint8_t Pad3e3; std::uint8_t Flags; };
static_assert(offsetof(ComponentType_SJ,Offset)==0x2f8);
static_assert(offsetof(ComponentType_SJ,PositionFlags)==0x3e2);
static_assert(offsetof(ComponentType_SJ,Flags)==0x3e4);
struct ComponentSource_SJ { std::uint8_t Pad0[0xc8]; void* Model; };
static_assert(offsetof(ComponentSource_SJ,Model)==0xc8);
struct ComponentOwner_SJ {
    std::uint8_t Pad0[0x30]; float MouseX,MouseY; std::uint8_t Pad38[0x48]; ComponentType_SJ* Type; ComponentSource_SJ* Source;
    std::uint8_t Pad90[0x10]; std::int32_t Bone; std::uint8_t Pada4[8]; float Extra; std::uint8_t Padb0[0xc]; std::int32_t Level; std::uint8_t Flags; std::uint8_t Padc1[7];
    Vector_SJ<Component80_SJ> Primary,Secondary; Component80_SJ Borders[4],Center,ExtraComponent;
    float Duration; std::int32_t Last,First; std::uint8_t Pad2e4[4]; std::int32_t CenterEnabled; std::uint8_t CenterDisabled; std::uint8_t Pad2ed[7]; float Displacement;
};
static_assert(offsetof(ComponentOwner_SJ,MouseX)==0x30);
static_assert(offsetof(ComponentOwner_SJ,MouseY)==0x34);
static_assert(offsetof(ComponentOwner_SJ,Type)==0x80);
static_assert(offsetof(ComponentOwner_SJ,Source)==0x88);
static_assert(offsetof(ComponentOwner_SJ,Bone)==0xa0);
static_assert(offsetof(ComponentOwner_SJ,Extra)==0xac);
static_assert(offsetof(ComponentOwner_SJ,Level)==0xbc);
static_assert(offsetof(ComponentOwner_SJ,Flags)==0xc0);
static_assert(offsetof(ComponentOwner_SJ,Primary)==0xc8);
static_assert(offsetof(ComponentOwner_SJ,Secondary)==0xe0);
static_assert(offsetof(ComponentOwner_SJ,Borders)==0xf8);
static_assert(offsetof(ComponentOwner_SJ,Center)==0x238);
static_assert(offsetof(ComponentOwner_SJ,ExtraComponent)==0x288);
static_assert(offsetof(ComponentOwner_SJ,Duration)==0x2d8);
static_assert(offsetof(ComponentOwner_SJ,Last)==0x2dc);
static_assert(offsetof(ComponentOwner_SJ,First)==0x2e0);
static_assert(offsetof(ComponentOwner_SJ,CenterEnabled)==0x2e8);
static_assert(offsetof(ComponentOwner_SJ,CenterDisabled)==0x2ec);
static_assert(offsetof(ComponentOwner_SJ,Displacement)==0x2f4);
std::int32_t Truncate_Float_SJ(float x) { return _mm_cvtt_ss2si(_mm_set_ss(x)); }
struct PathType_SJ { std::uint8_t Pad0[0x39c]; float MaxBank; };
static_assert(offsetof(PathType_SJ,MaxBank)==0x39c);
struct PathObject_SJ { std::uint8_t Pad0[0xa8]; void* Active; std::uint8_t Padb0[0x1e8]; PathType_SJ* Type; };
static_assert(offsetof(PathObject_SJ,Active)==0xa8);
static_assert(offsetof(PathObject_SJ,Type)==0x298);
struct PathFollower_SJ { std::uint8_t Pad0[0x28]; PathObject_SJ* Object; };
static_assert(offsetof(PathFollower_SJ,Object)==0x28);
struct PathSample_SJ { float Position[3],Direction[3],Speed; std::uint8_t Pad1c[0x14]; float Time; };
static_assert(offsetof(PathSample_SJ,Direction)==0xc);
static_assert(offsetof(PathSample_SJ,Speed)==0x18);
static_assert(offsetof(PathSample_SJ,Time)==0x30);
static_assert(sizeof(PathSample_SJ)==0x34);
static_assert(offsetof(PathSample_SJ,Position)==0x0);
struct PathCursor_SJ { std::uint8_t Pad0[0x18]; Vector_SJ<PathSample_SJ> Samples; std::uint8_t Pad30[0x30]; std::int32_t Cursor; };
static_assert(offsetof(PathCursor_SJ,Samples)==0x18);
static_assert(offsetof(PathCursor_SJ,Cursor)==0x60);
float Wrap_Bank_SJ(float x) { return ::Wrap_Degrees_180(x); }
float Clamp_Unit_SJ(float x) { if(0.0f>x) return 0.0f; return 1.0f<x?1.0f:x; }
float Sin_Small_SJ(float x) { if((std::bit_cast<std::uint32_t>(x)&0x7f800000U)<=0x1d000000U) return x; return foundation::Sine(x); }
float Cos_Small_SJ(float x) { if((std::bit_cast<std::uint32_t>(x)&0x7f800000U)<=0x1d000000U) return 1.0f; return foundation::Cosine(x); }
}
namespace leaf {
void Update_Component_Positions_SJ(void* self) {
    auto* s=static_cast<ComponentOwner_SJ*>(self); if(s->Flags&2) return;
    auto* source=s->Source; if(source && leaf_c::Has_Flag2_In_Chain(reinterpret_cast<leaf_c::FlagNode*>(source))) return;
    if(s->Primary.First==s->Primary.Last && s->Secondary.First==s->Secondary.Last) return;
    float position[3];
    if(s->Type && s->Type->PositionFlags<0) {
        void* camera=*engine::ui::Command_Bar_At<void*,0x140b28f20>();
        if(camera) {
            // signature from call sites 0x14034db11/19: RCX camera; acquire and release slots, return ignored.
            Slot_SJ<void(*)(void*)>(camera,0)(camera); Slot_SJ<void(*)(void*)>(camera,1)(camera);
        }
        float direction[4]; Camera_Pixel_Ray_RY(camera,Truncate_Float_SJ(s->MouseX),Truncate_Float_SJ(s->MouseY),position,direction); position[2]=0;
    } else {
        if(s->Bone==-1) return;
        float matrix[12]; alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(source->Model),s->Bone,matrix); position[0]=matrix[3]; position[1]=matrix[7]; position[2]=matrix[11];
    }
    const float* offset=s->Type?s->Type->Offset:nullptr; position[0]+=offset[0]; position[1]+=offset[1]; position[2]=0;
    if(s->Primary.First!=s->Primary.Last) { std::memcpy(s->Primary.First[s->First].Position,position,12); std::memcpy(s->Primary.First[s->Last].Position,position,12); }
    if(s->Secondary.First!=s->Secondary.Last) {
        std::memcpy(s->Secondary.First[s->First].Position,position,12); std::memcpy(s->Secondary.First[s->Last].Position,position,12);
        if(s->Type && (s->Type->Flags&0x20)) s->Secondary.First[s->Last].Position[0]-=s->Displacement;
    }
    if(s->CenterEnabled && !s->CenterDisabled) {
        std::memcpy(s->Center.Position,position,12); Add_Object_By_Level_KQ(engine::ui::Command_Bar_At<void,0x140b27f60>(),&s->Center,s->Level,2);
        if(s->Type && (s->Type->Flags&0x40)) {
            for(auto& border:s->Borders) { Copy_Component_Style_OQ(&border,&s->Center); border.Color=0xff; }
            float xy[2]={0,0}; void* camera=*engine::ui::Command_Bar_At<void*,0x140b28f20>();
            if(camera) { // signature from call sites 0x14034ddfa/0x14034de1b: RCX camera only.
                Slot_SJ<void(*)(void*)>(camera,0)(camera); Project_World_Point_BW(camera,position,xy,xy+1,nullptr); Slot_SJ<void(*)(void*)>(camera,1)(camera);
            } else Project_World_Point_BW(nullptr,position,xy,xy+1,nullptr);
            auto x=Truncate_Float_SJ(std::floor(xy[0])); auto y=Truncate_Float_SJ(std::floor(xy[1]));
            float low[4],high[4]; camera=*engine::ui::Command_Bar_At<void*,0x140b28f20>();
            if(camera) { // signature from call sites 0x14034de65/83: RCX camera only.
                Slot_SJ<void(*)(void*)>(camera,0)(camera); Camera_Pixel_Ray_RY(camera,x,y,low,nullptr); Slot_SJ<void(*)(void*)>(camera,1)(camera);
            } else Camera_Pixel_Ray_RY(nullptr,x,y,low,nullptr);
            camera=*engine::ui::Command_Bar_At<void*,0x140b28f20>();
            if(camera) { // signature from call sites 0x14034dead/cd: RCX camera only.
                Slot_SJ<void(*)(void*)>(camera,0)(camera); Camera_Pixel_Ray_RY(camera,x+1,y+1,high,nullptr); Slot_SJ<void(*)(void*)>(camera,1)(camera);
            } else Camera_Pixel_Ray_RY(nullptr,x+1,y+1,high,nullptr);
            float width=std::fabs(high[0]-low[0]),height=std::fabs(high[1]-low[1]);
            float dy=height*0.5f+(s->Borders[0].Scale*s->Borders[0].Height)*0.5f;
            float dx=(s->Borders[0].Scale*s->Borders[0].Width)*0.5f+width*0.5f;
            s->Borders[0].Height=height; s->Borders[1].Height=height; s->Borders[2].Width=width; s->Borders[3].Width=width;
            s->Borders[0].Position[1]-=dy; s->Borders[1].Position[1]=dy+s->Borders[1].Position[1]; s->Borders[2].Position[0]-=dx; s->Borders[3].Position[0]=dx+s->Borders[3].Position[0];
            for(auto& border:s->Borders) Add_Object_By_Level_KQ(engine::ui::Command_Bar_At<void,0x140b27f60>(),&border,s->Level,2);
        }
    }
    // COMISS 0,duration / JB takes the two-endpoint path for unordered duration too.
    if(!(s->Duration<=0.0f)) {
        if(s->Primary.First!=s->Primary.Last) std::memcpy(s->Primary.First[s->First].Position,position,12);
        if(s->Secondary.size()) {
            auto first=s->First<s->Last?s->First:s->Last;
            Add_Object_By_Level_KQ(engine::ui::Command_Bar_At<void,0x140b27f60>(),s->Secondary.First+first,s->Level+1,2);
            auto last=s->First<s->Last?s->Last:s->First;
            Add_Object_By_Level_KQ(engine::ui::Command_Bar_At<void,0x140b27f60>(),s->Secondary.First+last,s->Level+1,2);
        }
    } else if(s->Secondary.size()) Add_Object_By_Level_KQ(engine::ui::Command_Bar_At<void,0x140b27f60>(),s->Secondary.First+s->Last,s->Level+1,2);
    if(s->Extra!=0.0f) { std::memcpy(s->ExtraComponent.Position,position,12); Add_Object_By_Level_KQ(engine::ui::Command_Bar_At<void,0x140b27f60>(),&s->ExtraComponent,s->Level+1,1); }
}
REIMPL_REPLACE(0x14034da70,Update_Component_Positions_SJ);
extern "C" void* Owned_Component_Method_14034da70() noexcept { return reinterpret_cast<void*>(&Update_Component_Positions_SJ); }
bool Evaluate_Path_Motion_SJ(void* self,void* path,std::uint32_t tick,const float* position,const float* angles,float speed,float* outputPosition,float* outputAngles,float* outputSpeed) {
    auto* s=static_cast<PathFollower_SJ*>(self); if(!s->Object->Active) return false;
    // Constants are 2*pi/360; retain the original single-precision operation order.
    float coefficient=(2.0f*3.1415927410125732f)/360.0f;
    float pitch=coefficient*(-angles[1]); float cp=Cos_Small_SJ(pitch);
    float yaw=coefficient*angles[2]; float sy=Sin_Small_SJ(yaw); float cy=Cos_Small_SJ(yaw);
    float dirY=sy*cp,dirX=cy*cp; float dirZ=Sin_Small_SJ(pitch);
    auto straight=[&] { float x=dirX*speed+position[0],y=dirY*speed+position[1],z=dirZ*speed+position[2]; outputPosition[2]=z; outputPosition[1]=y; outputPosition[0]=x; outputAngles[0]=angles[0]; outputAngles[1]=angles[1]; outputAngles[2]=angles[2]; *outputSpeed=speed; };
    auto* cursor=static_cast<PathCursor_SJ*>(path);
    if(!cursor || leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(path))) { straight(); return true; }
    float unusedDirection[3]; Degrees_To_Cos_Sin_LB_Entry(angles,unusedDirection);
    float time=static_cast<float>(static_cast<U64>(tick));
    auto sample=[&](std::int32_t i) { return reinterpret_cast<PathSample_SJ*>(reinterpret_cast<LocomotorSubObject*>(&cursor->Samples)->Key_Or_Default(static_cast<std::uint32_t>(i))); };
    while(time>sample(cursor->Cursor+1)->Time) { Advance_Progress_SG(cursor); if(leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(cursor))) { straight(); return true; } }
    auto* a=sample(cursor->Cursor); auto* b=sample(cursor->Cursor+1); float dt=b->Time-a->Time;
    if(dt<=0.0f) { Advance_Progress_SG(cursor); straight(); return true; }
    float t=Clamp_Unit_SJ((time-a->Time)/dt);
    if(a->Position[0]==b->Position[0] && a->Position[1]==b->Position[1] && a->Position[2]==b->Position[2]) {
        outputPosition[0]=position[0]; outputPosition[1]=position[1]; outputPosition[2]=position[2]; *outputSpeed=0;
        float zero[3]={0,0,0},left[4],right[4],difference[3],result[3];
        Direction_To_Euler_BV(left,zero,a->Direction); zero[0]=zero[1]=zero[2]=0; Direction_To_Euler_BV(right,zero,b->Direction);
        float* delta=Subtract_Euler_Once_CE(right,difference,left); float angle=Wrap_Bank_SJ(delta[2]); zero[0]=zero[1]=0; zero[2]=t*angle;
        Angle_Vec3_Add_Entry(left,result,zero); outputAngles[0]=result[0]; outputAngles[2]=result[2]; outputAngles[1]=result[1]; return true;
    }
    float t2=t*t,t3=t*t2,va[3]={a->Direction[0],a->Direction[1],a->Direction[2]}; normalize_constraint_vector(va);
    float tangentA[3]; for(unsigned i=0;i<3;++i) tangentA[i]=(a->Speed*va[i])*dt;
    float vb[3]={b->Direction[0],b->Direction[1],b->Direction[2]}; normalize_constraint_vector(vb);
    float tangentB[3]; for(unsigned i=0;i<3;++i) tangentB[i]=(b->Speed*vb[i])*dt;
    struct Basis_SJ { float Constant[4],Linear[4],Quadratic[4],Cubic[4]; };
    static_assert(offsetof(Basis_SJ,Linear)==0x10); static_assert(offsetof(Basis_SJ,Quadratic)==0x20); static_assert(offsetof(Basis_SJ,Cubic)==0x30);
    static_assert(offsetof(Basis_SJ,Constant)==0x0);
    auto* basis=reinterpret_cast<const Basis_SJ*>(behaviors::Locomotor_Curve_Basis());
    float constant[3],linear[3],quadratic[3],cubic[3];
    auto combine=[&](const float* weights,unsigned i) { return ((a->Position[i]*weights[0]+b->Position[i]*weights[1])+tangentA[i]*weights[2])+tangentB[i]*weights[3]; };
    for(unsigned i=0;i<3;++i) { constant[i]=combine(basis->Constant,i); linear[i]=combine(basis->Linear,i); quadratic[i]=combine(basis->Quadratic,i); cubic[i]=combine(basis->Cubic,i); }
    outputPosition[0]=((linear[0]*t+constant[0])+quadratic[0]*t2)+cubic[0]*t3;
    outputPosition[1]=((linear[1]*t+constant[1])+quadratic[1]*t2)+cubic[1]*t3;
    outputPosition[2]=(((((linear[2]*t+a->Position[2]*basis->Constant[0])+b->Position[2]*basis->Constant[1])+tangentA[2]*basis->Constant[2])+tangentB[2]*basis->Constant[3])+quadratic[2]*t2)+cubic[2]*t3;
    float velocity[3]; for(unsigned i=0;i<3;++i) velocity[i]=(((quadratic[i]*2.0f)*t+linear[i])+(cubic[i]*3.0f)*t2)/dt;
    float length=foundation::Square_Root((velocity[1]*velocity[1]+velocity[0]*velocity[0])+velocity[2]*velocity[2]);
    if(!(length>0.0001f)) { outputAngles[0]=angles[0]; outputAngles[1]=angles[1]; outputAngles[2]=angles[2]; }
    else { float zero[3]={0,0,0},result[4]; auto* ptr=static_cast<float*>(Direction_To_Euler_BV(result,zero,velocity)); outputAngles[0]=ptr[0]; outputAngles[1]=ptr[1]; outputAngles[2]=ptr[2]; }
    *outputSpeed=foundation::Square_Root((velocity[1]*velocity[1]+velocity[0]*velocity[0])+velocity[2]*velocity[2]);
    float difference[4]; Subtract_Euler_Once_CE(outputAngles,difference,angles); float delta=Wrap_Bank_SJ(difference[2]);
    float scale=Scaled_Field_38C_By_Mode(s->Object->Type); float ratio=static_cast<float>(foundation::Absolute(static_cast<double>(delta/scale))); float amount=Clamp_Unit_SJ(ratio);
    float bank=Wrap_Bank_SJ(angles[0]); float step=Scale_By_Mode_Table_KT_Entry(s->Object->Type);
    float absolute=static_cast<float>(foundation::Absolute(static_cast<double>(delta)));
    if(!(absolute>0.01f)) { if(bank>0.0f) bank=0.0f>bank-step?0.0f:bank-step; else if(0.0f>bank) bank=0.0f<step+bank?0.0f:step+bank; }
    else if(delta>0.0f) bank-=amount*step; else bank+=amount*step;
    float maximum=s->Object->Type->MaxBank; float result=-maximum;
    if(!(result>bank)) result=maximum<bank?maximum:bank;
    outputAngles[0]=result; outputAngles[1]=angles[1]; outputPosition[2]=position[2]; return true;
}
REIMPL_REPLACE(0x14063c340,Evaluate_Path_Motion_SJ);
}
