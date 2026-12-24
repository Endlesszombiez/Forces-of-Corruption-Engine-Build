#include "game/modes/terrain_grid.hpp"
#include "game/collision/object_extents.hpp"
#include "game/statics/record12_storage.hpp"
#include "game/foundation/name_references.hpp"
#include "game/audio/speech_database.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_socket.hpp"
#include "game/platform/steam_callbacks.hpp"
#include "game/platform/steam_lifecycle.hpp"
#include "game/platform/steam_context.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/scene.hpp"
#include "game/render/scene_object_lists.hpp"
#include "game/render/terrain_source.hpp"
#include "game/render/terrain_material.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/net/connection.hpp"
#include "game/timing/clock.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include <windows.h>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>

namespace {
// Original names unknown. These records are the element layouts established by
// the copy/growth loops at the corresponding entry points.
struct Reference40_SH { std::uint8_t Padding[0x40]; void* Vtable; };
static_assert(offsetof(Reference40_SH, Vtable)==0x40);
struct Reference18_SH { std::uint8_t Padding[0x18]; void* Vtable; };
static_assert(offsetof(Reference18_SH, Vtable)==0x18);
struct Indexed_Reference_SH { std::uint32_t Index; std::uint8_t Padding[4]; void* Reference; };
static_assert(sizeof(Indexed_Reference_SH)==0x10);
static_assert(offsetof(Indexed_Reference_SH, Index)==0);
static_assert(offsetof(Indexed_Reference_SH, Reference)==8);
struct Triple_SH { std::uint32_t Words[3]; };
static_assert(sizeof(Triple_SH)==12);
struct Six_Words_SH { std::uint32_t Words[6]; };
static_assert(sizeof(Six_Words_SH)==24);
struct Named40_SH { game_stl::String Name; std::uint64_t Value; };
static_assert(sizeof(Named40_SH)==40);
static_assert(offsetof(Named40_SH, Name)==0);
static_assert(offsetof(Named40_SH, Value)==32);
struct Key_Vector40_SH { std::uint64_t Key; std::uint8_t Vector[32]; };
static_assert(sizeof(Key_Vector40_SH)==40);
static_assert(offsetof(Key_Vector40_SH, Key)==0);
static_assert(offsetof(Key_Vector40_SH, Vector)==8);
struct Named64_SH { std::uint32_t Id; std::uint8_t Pad4[4]; game_stl::String Name; std::uint64_t Value; std::uint32_t Count; std::uint8_t Flag; std::uint8_t Pad35[3]; std::uint32_t Tail; std::uint8_t Pad3c[4]; };
static_assert(sizeof(Named64_SH)==64);
static_assert(offsetof(Named64_SH, Id)==0);
static_assert(offsetof(Named64_SH, Name)==8);
static_assert(offsetof(Named64_SH, Value)==0x28);
static_assert(offsetof(Named64_SH, Count)==0x30);
static_assert(offsetof(Named64_SH, Flag)==0x34);
static_assert(offsetof(Named64_SH, Tail)==0x38);
struct Record160_SH { std::uint8_t Members[160]; };
static_assert(sizeof(Record160_SH)==160);
struct Kind_Entry_SH { std::uint8_t Pad0[0x40]; std::uint64_t Key; };
static_assert(offsetof(Kind_Entry_SH, Key)==0x40);
struct Kind_Table_SH { void* Vtable; Kind_Entry_SH** Entries; std::int32_t Count; };
static_assert(offsetof(Kind_Table_SH, Entries)==8);
static_assert(offsetof(Kind_Table_SH, Count)==0x10);

// RefCountClass slots 0/1 return the 32-bit reference count and read RCX only
// (1401f92b0/1401f92c0). Confirmed in virtual_methods.tsv for DrawTextClass
// secondary vtable 140858130 (+0x40), PlayerClass 14085ae20 (+0x18),
// alD3dMesh 14081b0d8 (constructor 140186730, used by 140136fb0),
// SteamCallbacksImpl 1408039d0 and PacketClass 1408558a8 (+0x60).
void Reference_Call_SH(void* object, std::size_t slot) {
    using Fn=std::uint32_t(*)(void*);
    (*static_cast<Fn**>(object))[slot](object);
}
void* Reference40_Interface_SH(void* object) { return &static_cast<Reference40_SH*>(object)->Vtable; }
void* Reference18_Interface_SH(void* object) { return &static_cast<Reference18_SH*>(object)->Vtable; }
std::uint64_t Growth_SH(std::uint64_t capacity, std::uint64_t wanted, std::uint64_t maximum, bool saturate) {
    if(capacity>maximum-(capacity>>1)) {
        if(saturate) return maximum;
        leaf::Throw_Bad_Array_New_Length_Entry();
    }
    const auto result=std::max(wanted,capacity+(capacity>>1));
    if(result>maximum) leaf::Throw_Bad_Array_New_Length_Entry();
    return result;
}
}
namespace leaf {
// Legacy entry adapter; the SDK now receives the typed native warning hook.
// Its payload is severity and the message in RDX.
void Steam_Debug_Message_SH(std::int32_t severity, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    engine::steam::Warning_Message(severity,reinterpret_cast<const char*>(pass_rdx));
}
REIMPL_REPLACE(0x14006c2c0, leaf::Steam_Debug_Message_SH);
void Steam_Peer_Disconnect_SH(void* self, const std::uint64_t* address) {
    auto* text=reimpl::original<char*(*)(const void*)>(0x140202430)(address);
    Debug_Printf_RZ("SteamAsyncSocketImpl::On_Peer_Disconnect -- Address: %s",text);
    const auto id=Validate_Steam_Id(self,address);
    const auto high=static_cast<std::uint32_t>(id>>32);
    const auto kind=high&0xf00000u;
    const auto low=static_cast<std::uint32_t>(id);
    if(kind==0 || kind>=0xb00000u || static_cast<std::uint32_t>((static_cast<std::int32_t>(high)>>24)-1)>3) return;
    if(kind==0x100000u && (low==0 || (high&0xfffffu)>4)) return;
    if(kind==0x700000u && (low==0 || (high&0xfffffu)!=0)) return;
    if(kind==0x300000u && low==0) return;
    Close_Steam_Peer_PF(self,id);
}
REIMPL_REPLACE(0x14006c1f0, leaf::Steam_Peer_Disconnect_SH);
// Entry implemented by game/net/connection_manager.cpp.

void* Grow_Zero_Dwords_SH(void* self, std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<std::uint32_t>*>(self);
    if(count>0x3fffffffffffffff) Throw_Container_Length_RX();
    const auto old=v->size();
    const auto capacity=Growth_SH(v->capacity(),count,0x3fffffffffffffff,false);
    auto* data=static_cast<std::uint32_t*>(game_stl::Allocate_Bytes(capacity*4));
    for(auto i=old;i!=count;++i) data[i]=0;
    std::memmove(data,v->First,static_cast<std::size_t>(v->Last-v->First)*4);
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*4);
    v->First=data; v->Last=data+count; v->End=data+capacity;
    return v->End;
}
REIMPL_REPLACE(0x140137f70, leaf::Grow_Zero_Dwords_SH);
std::uintptr_t Grow_Uninitialized_Triples_SH(void* self, std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<Triple_SH>*>(self);
    if(count>0x1555555555555555) Throw_Container_Length_RX();
    const auto capacity=Growth_SH(v->capacity(),count,0x1555555555555555,true);
    auto* data=static_cast<Triple_SH*>(statics::Allocate_Record12_Storage(self,capacity));
    auto* out=data;
    for(auto* src=v->First;src!=v->Last;++src,++out) for(int i=0;i<3;++i) out->Words[i]=src->Words[i];
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*12);
    v->First=data; v->Last=data+count; v->End=data+capacity;
    return capacity*3; // RAX at 1401414c0, even though caller ignores it.
}
REIMPL_REPLACE(0x140141300, leaf::Grow_Uninitialized_Triples_SH);
void* Grow_Zero_References_SH(void* self, std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<void*>*>(self);
    if(count>0x1fffffffffffffff) Throw_Container_Length_RX();
    const auto old=v->size();
    const auto capacity=Growth_SH(v->capacity(),count,0x1fffffffffffffff,true);
    auto** data=static_cast<void**>(Allocate_Count_Qwords_IY(self,capacity));
    for(auto i=old;i!=count;++i) data[i]=nullptr;
    auto** out=data;
    for(auto** src=v->First;src!=v->Last;++src,++out) { *out=*src; if(*src) Reference_Call_SH(Reference40_Interface_SH(*src),0); }
    return Reset_DrawText_Vector_MT(self,data,count,capacity);
}
REIMPL_REPLACE(0x14001e360, leaf::Grow_Zero_References_SH);
void* Insert_Reference_SH(void* self, void* position, const void* value) {
    auto* v=static_cast<game_stl::Vector<void*>*>(self);
    auto** at=static_cast<void**>(position);
    const auto index=at-v->First;
    const auto count=v->size()+1;
    if(count-1==0x1fffffffffffffff) Throw_Container_Length_RX();
    const auto capacity=Growth_SH(v->capacity(),count,0x1fffffffffffffff,false);
    auto** data=static_cast<void**>(game_stl::Allocate_Bytes(capacity*8));
    data[index]=*static_cast<void* const*>(value);
    if(data[index]) Reference_Call_SH(Reference40_Interface_SH(data[index]),0);
    auto** out=data;
    // At end insertion the original runs a single prefix-copy loop.
    if(at==v->Last) {
        for(auto** src=v->First;src!=v->Last;++src,++out) { *out=*src; if(*src) Reference_Call_SH(Reference40_Interface_SH(*src),0); }
    } else {
        for(auto** src=v->First;src!=at;++src,++out) { *out=*src; if(*src) Reference_Call_SH(Reference40_Interface_SH(*src),0); }
        out=data+index+1;
        for(auto** src=at;src!=v->Last;++src,++out) { *out=*src; if(*src) Reference_Call_SH(Reference40_Interface_SH(*src),0); }
    }
    if(v->First) {
        for(auto** src=v->First;src!=v->Last;++src) if(*src) Reference_Call_SH(Reference40_Interface_SH(*src),1);
        game_stl::Deallocate_Bytes(v->First,v->capacity()*8);
    }
    v->First=data; v->Last=data+count; v->End=data+capacity;
    return data+index;
}
REIMPL_REPLACE(0x1400999e0, leaf::Insert_Reference_SH);
void* Insert_Indexed_Reference_SH(void* self, void* position, const void* value) {
    auto* v=static_cast<game_stl::Vector<Indexed_Reference_SH>*>(self);
    auto* at=static_cast<Indexed_Reference_SH*>(position);
    const auto index=at-v->First;
    const auto count=v->size()+1;
    if(count-1==0xfffffffffffffff) Throw_Container_Length_RX();
    const auto capacity=Growth_SH(v->capacity(),count,0xfffffffffffffff,false);
    auto* data=static_cast<Indexed_Reference_SH*>(game_stl::Allocate_Bytes(capacity*16));
    const auto* source=static_cast<const Indexed_Reference_SH*>(value);
    data[index].Index=source->Index; data[index].Reference=source->Reference;
    // alD3dMesh RefCountClass slot 0 (1401f92b0) reads only RCX.
    if(data[index].Reference) Reference_Call_SH(data[index].Reference,0);
    if(at==v->Last) {
        auto* out=data;
        for(auto* src=v->First;src!=v->Last;++src,++out) {
            out->Index=src->Index; out->Reference=src->Reference;
            if(out->Reference) Reference_Call_SH(out->Reference,0);
        }
    } else {
        Copy_Indexed_References_OD(self,v->First,at,data);
        Copy_Indexed_References_OD(self,at,v->Last,data+index+1);
    }
    if(v->First) {
        for(auto* src=v->First;src!=v->Last;++src) if(src->Reference) Reference_Call_SH(src->Reference,1);
        game_stl::Deallocate_Bytes(v->First,v->capacity()*16);
    }
    v->First=data; v->Last=data+count; v->End=data+capacity;
    return data+index;
}
REIMPL_REPLACE(0x140137cc0, leaf::Insert_Indexed_Reference_SH);
void* Insert_Six_Words_SH(void* self, void* position, const void* value) {
    auto* v=static_cast<game_stl::Vector<Six_Words_SH>*>(self);
    auto* at=static_cast<Six_Words_SH*>(position);
    const auto index=at-v->First;
    const auto count=v->size()+1;
    if(count-1==0xaaaaaaaaaaaaaaa) Throw_Container_Length_RX();
    const auto capacity=Growth_SH(v->capacity(),count,0xaaaaaaaaaaaaaaa,true);
    auto* data=static_cast<Six_Words_SH*>(game_stl::Allocate_Bytes(capacity*sizeof(Six_Words_SH)));
    for(int i=0;i<6;++i) data[index].Words[i]=static_cast<const Six_Words_SH*>(value)->Words[i];
    if(at==v->Last) {
        auto* out=data;
        for(auto* src=v->First;src!=v->Last;++src,++out) for(int i=0;i<6;++i) out->Words[i]=src->Words[i];
    } else {
        if(index) std::memcpy(data,v->First,index*sizeof(Six_Words_SH));
        if(at!=v->Last) std::memcpy(data+index+1,at,(v->Last-at)*sizeof(Six_Words_SH));
    }
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*24);
    v->First=data; v->Last=data+count; v->End=data+capacity;
    return data+index;
}
REIMPL_REPLACE(0x140366da0, leaf::Insert_Six_Words_SH);
void* Insert_Named64_SH(void* self, void* position, const void* value) {
    auto* v=static_cast<game_stl::Vector<Named64_SH>*>(self);
    auto* at=static_cast<Named64_SH*>(position);
    const auto index=at-v->First;
    const auto count=v->size()+1;
    if(count-1==0x3ffffffffffffff) Throw_Container_Length_RX();
    const auto capacity=Growth_SH(v->capacity(),count,0x3ffffffffffffff,true);
    auto* data=static_cast<Named64_SH*>(game_stl::Allocate_Bytes(capacity*64));
    auto* out=data+index; const auto* source=static_cast<const Named64_SH*>(value);
    out->Id=source->Id; Copy_String_Construct(&out->Name,&source->Name);
    out->Value=source->Value; out->Count=source->Count; out->Flag=source->Flag; out->Tail=source->Tail;
    if(at==v->Last) {
        Move_Named_Records64_LL(v->First,v->Last,data);
    } else {
        Move_Named_Records64_LL(v->First,at,data);
        Move_Named_Records64_LL(at,v->Last,out+1);
    }
    if(v->First) {
        for(auto* src=v->First;src!=v->Last;++src) foundation::Destroy_Value_String8(src);
        game_stl::Deallocate_Bytes(v->First,v->capacity()*64);
    }
    v->First=data; v->Last=data+count; v->End=data+capacity;
    return out;
}
REIMPL_REPLACE(0x1401be920, leaf::Insert_Named64_SH);
void* Insert_Named40_Move_SH(void* self, void* position, void* value) {
    auto* v=static_cast<game_stl::Vector<Named40_SH>*>(self);
    auto* at=static_cast<Named40_SH*>(position);
    const auto index=at-v->First; const auto count=v->size()+1;
    if(count-1==0x666666666666666) Throw_Container_Length_RX();
    const auto capacity=Growth_SH(v->capacity(),count,0x666666666666666,false);
    auto* data=static_cast<Named40_SH*>(game_stl::Allocate_Bytes(capacity*40));
    auto* source=static_cast<Named40_SH*>(value); auto* out=data+index;
    out->Name.Pointer=nullptr; out->Name.Size=0; out->Name.Capacity=0;
    out->Name=source->Name; game_stl::Construct_Empty(&source->Name); out->Value=source->Value;
    if(at==v->Last) {
        Move_Name_Qword_Records_JC(v->First,v->Last,data);
    } else {
        Move_Name_Qword_Records_JC(v->First,at,data);
        Move_Name_Qword_Records_JC(at,v->Last,out+1);
    }
    if(v->First) {
        statics::Destroy_Range_Strings<0x28>(reinterpret_cast<std::uint8_t*>(v->First),reinterpret_cast<std::uint8_t*>(v->Last));
        game_stl::Deallocate_Bytes(v->First,v->capacity()*40);
    }
    v->First=data; v->Last=data+count; v->End=data+capacity;
    return out;
}
REIMPL_REPLACE(0x140483850, leaf::Insert_Named40_Move_SH);
void* Insert_Key_Vector40_SH(void* self, void* position, const void* value) {
    return foundation::Insert_Name_Reference_Record(self,position,value,true);
}
REIMPL_REPLACE(0x140514b70, leaf::Insert_Key_Vector40_SH);
void* Insert_Record160_SH(void* self, void* position, const void* value) {
    auto* v=static_cast<game_stl::Vector<Record160_SH>*>(self);
    auto* at=static_cast<Record160_SH*>(position);
    const auto index=at-v->First; const auto count=v->size()+1;
    if(count-1==0x199999999999999) Throw_Container_Length_RX();
    const auto capacity=Growth_SH(v->capacity(),count,0x199999999999999,true);
    auto* data=static_cast<Record160_SH*>(game_stl::Allocate_Bytes(capacity*160));
    auto* out=data+index; Copy_Named_Record_QJ(self,out,value);
    if(at==v->Last) {
        reimpl::original<void(*)(void*,void*,void*,void*)>(0x14025d1a0)(v->First,v->Last,data,self);
    } else {
        reimpl::original<void(*)(void*,void*,void*,void*)>(0x14025d1a0)(v->First,at,data,self);
        reimpl::original<void(*)(void*,void*,void*,void*)>(0x14025d1a0)(at,v->Last,out+1,self);
    }
    if(v->First) {
        for(auto* src=v->First;src!=v->Last;++src) Destroy_Object_Dwords_JK(src);
        game_stl::Deallocate_Bytes(v->First,v->capacity()*160);
    }
    v->First=data; v->Last=data+count; v->End=data+capacity;
    return out;
}
REIMPL_REPLACE(0x14025ced0, leaf::Insert_Record160_SH);
} // namespace leaf

namespace {
struct Intrusive_Node_SH { Intrusive_Node_SH* Next; Intrusive_Node_SH* Prev; void* Owner; void* Object; };
static_assert(offsetof(Intrusive_Node_SH, Next)==0);
static_assert(offsetof(Intrusive_Node_SH, Prev)==8);
static_assert(offsetof(Intrusive_Node_SH, Object)==0x18);
struct Intrusive_List_SH { void* Vtable; Intrusive_Node_SH Sentinel; std::uint8_t Pad28[0x20]; };
static_assert(sizeof(Intrusive_List_SH)==0x48);
static_assert(offsetof(Intrusive_List_SH, Sentinel)==8);
struct Scene_SH {
    void* Vtable; std::uint8_t Pad8[8]; void* Vtable10; std::uint8_t Pad18[8]; void* Vtable20;
    std::uint8_t Pad28[0xa0]; Intrusive_List_SH Lists[3]; std::uint8_t Pad1a0[0x20];
    game_stl::Vector<std::uint8_t> Records; std::uint8_t Pad1d8[0x30]; void* Resource; std::uint8_t Tail[0x10];
};
static_assert(offsetof(Scene_SH,Vtable)==0);
static_assert(offsetof(Scene_SH,Vtable10)==0x10);
static_assert(offsetof(Scene_SH,Vtable20)==0x20);
static_assert(offsetof(Scene_SH,Lists)==0xc8);
static_assert(offsetof(Scene_SH,Records)==0x1c0);
static_assert(offsetof(Scene_SH,Resource)==0x208);
static_assert(offsetof(Scene_SH,Tail)==0x210);
struct Key_List_Node_SH { Key_List_Node_SH* Next; Key_List_Node_SH* Prev; std::uint32_t Value; std::int32_t Expiry; std::uint32_t Hash; std::uint8_t Pad1c[4]; leaf_h::RecordKey Key; };
static_assert(sizeof(Key_List_Node_SH)==0x40);
static_assert(offsetof(Key_List_Node_SH,Next)==0);
static_assert(offsetof(Key_List_Node_SH,Prev)==8);
static_assert(offsetof(Key_List_Node_SH,Value)==0x10);
static_assert(offsetof(Key_List_Node_SH,Expiry)==0x14);
static_assert(offsetof(Key_List_Node_SH,Hash)==0x18);
static_assert(offsetof(Key_List_Node_SH,Key)==0x20);
struct Key_List_SH { Key_List_Node_SH* Head; std::uint64_t Size; };
static_assert(offsetof(Key_List_SH,Head)==0);
static_assert(offsetof(Key_List_SH,Size)==8);
struct String_List_Node_SH { String_List_Node_SH* Next; String_List_Node_SH* Prev; game_stl::String Name; void* Value; };
static_assert(offsetof(String_List_Node_SH,Next)==0);
static_assert(offsetof(String_List_Node_SH,Name)==0x10);
static_assert(offsetof(String_List_Node_SH,Value)==0x30);
struct Mutex_SH { HANDLE Handle; const char* Owner; };
static_assert(offsetof(Mutex_SH,Handle)==0);
static_assert(offsetof(Mutex_SH,Owner)==8);
struct String_List_Owner_SH { std::uint8_t Pad0[0x10]; String_List_Node_SH* Head; std::uint64_t Count; std::uint8_t Pad20[8]; Mutex_SH Lock; };
static_assert(offsetof(String_List_Owner_SH,Head)==0x10);
static_assert(offsetof(String_List_Owner_SH,Count)==0x18);
static_assert(offsetof(String_List_Owner_SH,Lock)==0x28);
}
namespace leaf {
void Assign_References18_SH(void* self, void** first, void** last) {
    auto* v=static_cast<game_stl::Vector<void*>*>(self);
    auto count=static_cast<std::uint64_t>(last-first);
    auto size=v->size(); auto** begin=v->First;
    if(count>size) {
        if(count>v->capacity()) {
            if(count>0x1fffffffffffffff) Throw_Container_Length_RX();
            const auto capacity=Growth_SH(v->capacity(),count,0x1fffffffffffffff,true);
            size=0;
            if(v->First) {
                auto** end=v->Last;
                for(auto** i=begin;i!=end;++i) if(*i) Reference_Call_SH(Reference18_Interface_SH(*i),1);
                game_stl::Deallocate_Bytes(v->First,v->capacity()*8);
                v->First=nullptr; v->Last=nullptr; v->End=nullptr;
            }
            begin=static_cast<void**>(Allocate_Count_Qwords_IY(self,capacity));
            v->First=begin; v->Last=begin; v->End=begin+capacity;
        }
        auto** middle=first+size;
        Copy_References_18_OS(first,middle,begin);
        auto** out=v->Last;
        for(auto** src=middle;src!=last;++src,++out) {
            *out=*src;
            // signature from call site 140291573: RCX=reference+0x18.
            if(*src) Reference_Call_SH(Reference18_Interface_SH(*src),0);
        }
        v->Last=out;
    } else {
        auto** new_end=begin+count;
        Copy_References_18_OS(first,last,begin);
        auto** end=v->Last;
        for(auto** i=new_end;i!=end;++i) if(*i) Reference_Call_SH(Reference18_Interface_SH(*i),1);
        v->Last=new_end;
    }
}
REIMPL_REPLACE(0x140291420, leaf::Assign_References18_SH);
void* Destroy_Scene_SH(void* self) {
 return engine::graphics::Destroy_Scene(self);
}
void* Delete_Scene_SH(void* self, std::uint32_t flags) {
 return engine::graphics::Delete_Scene(self,flags);
}
bool Set_Timed_Object_Key_SH(void* self, const std::uint32_t* value, const void* key, const char* text, float duration) {
    auto* list=static_cast<Key_List_SH*>(self); std::int32_t expiry=0;
    if(duration>0.0f) {
        const auto now=Get_Registry_Value10();
        const float ticks=Get_Global_Count_As_Float_RV()*duration+0.5f; // 0x1408007c0
        expiry=static_cast<std::int32_t>(static_cast<std::int64_t>(ticks))+now;
    } else if(duration==-1.0f) expiry=-1; // 0x140891814
    auto hash=[text]() { return text ? crc32_bytes_Entry(text,static_cast<std::uint32_t>(std::strlen(text)),0) : 0u; };
    for(auto* node=list->Head->Next;node!=list->Head;node=node->Next) {
        if(!leaf_h::Record_Key_Not_Equal(&node->Key,static_cast<const leaf_h::RecordKey*>(key))) {
            node->Value=*value; node->Expiry=expiry; node->Hash=hash(); return true;
        }
    }
    const auto copied_value=*value;
    leaf_h::RecordKey copy; Copy_Object_Key_Record_Entry(&copy,key);
    const auto copied_hash=hash(); auto* head=list->Head;
    if(list->Size==0x3ffffffffffffff) {
        reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));
        __assume(0);
    }
    auto* node=static_cast<Key_List_Node_SH*>(game_stl::Game_New(0x40));
    node->Value=copied_value; node->Expiry=expiry; node->Hash=copied_hash;
    Copy_Object_Key_Record_Entry(&node->Key,&copy);
    ++list->Size; auto* previous=head->Prev;
    node->Prev=previous; node->Next=head; head->Prev=node; previous->Next=node;
    Clear_Object_Key_Record(&copy); return true;
}
REIMPL_REPLACE(0x1403fe9e0, leaf::Set_Timed_Object_Key_SH);
std::uint32_t Contains_Locked_String_Value_SH(void* self, void* value) {
    auto* owner=static_cast<String_List_Owner_SH*>(self);
    if(owner->Count==0) return 0;
    auto* lock=&owner->Lock;
    const auto waited=(*reimpl::at<DWORD(WINAPI*)(HANDLE,DWORD)>(reimpl::Import::KERNEL32_WaitForSingleObject))(lock->Handle,10000);
    if(waited==0) lock->Owner=nullptr;
    else Debug_Printf_RZ("ThreadLockMutexClass -- Failed to obtain mutex within 10 seconds (current owner is %s)\012",lock->Owner ? lock->Owner : "Unknown");
    bool found=false;
    for(auto* node=owner->Head->Next;node!=owner->Head;node=node->Next) {
        game_stl::String copy; Copy_String_Construct(&copy,&node->Name);
        found=node->Value==value;
        if(copy.Capacity>=16) game_stl::Deallocate_Bytes(copy.Pointer,copy.Capacity+1);
        if(found) break;
    }
    const auto* old_owner=lock->Owner; lock->Owner=nullptr;
    if(!(*reimpl::at<BOOL(WINAPI*)(HANDLE)>(reimpl::Import::KERNEL32_ReleaseMutex))(lock->Handle)) {
        const auto error=(*reimpl::at<DWORD(WINAPI*)()>(reimpl::Import::KERNEL32_GetLastError))();
        Debug_Printf_RZ("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",error,"RunDebugBuild",old_owner);
    }
    return found?1u:0u;
}
REIMPL_REPLACE(0x14021aeb0, leaf::Contains_Locked_String_Value_SH);
} // namespace leaf

namespace {
struct Material_Data_SH {
    std::uint8_t Pad0[0x208]; void* Textures[3]; std::uint8_t Pad220[0x60]; float Transform[2][4]; float Specular[3]; std::uint8_t Pad2ac[0x34]; float Time;
};
static_assert(offsetof(Material_Data_SH,Textures)==0x208);
static_assert(offsetof(Material_Data_SH,Transform)==0x280);
static_assert(offsetof(Material_Data_SH,Specular)==0x2a0);
static_assert(offsetof(Material_Data_SH,Time)==0x2e0);
struct Material_SH { void* Vtable; Material_Data_SH* Data; std::uint8_t Pad10[0x80]; void* Effect; std::uint8_t Pad98[4]; std::int32_t Texture_Indices[3]; };
static_assert(offsetof(Material_SH,Data)==8);
static_assert(offsetof(Material_SH,Effect)==0x90);
static_assert(offsetof(Material_SH,Texture_Indices)==0x9c);
struct Packet_Key_SH { std::uint8_t Pad0[0x80]; std::int32_t Id; std::uint8_t Pad84[0x14]; std::uint8_t Address[6]; };
static_assert(offsetof(Packet_Key_SH,Id)==0x80);
static_assert(offsetof(Packet_Key_SH,Address)==0x98);
struct Peer_Record_SH { std::uint8_t Pad0[0x70]; std::uint8_t Address[6]; std::uint8_t Pad76[0x162]; };
static_assert(sizeof(Peer_Record_SH)==0x1d8);
static_assert(offsetof(Peer_Record_SH,Address)==0x70);
struct Dynamic_Array_SH { void* Vtable; void** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(Dynamic_Array_SH)==0x18);
static_assert(offsetof(Dynamic_Array_SH,Vtable)==0);
static_assert(offsetof(Dynamic_Array_SH,Data)==8);
static_assert(offsetof(Dynamic_Array_SH,Count)==0x10);
static_assert(offsetof(Dynamic_Array_SH,Capacity)==0x14);
struct Duplicate_Owner_SH { std::uint8_t Pad0[0xd0]; Peer_Record_SH* Peers; std::int32_t Peer_Count; std::uint8_t Paddc[0x54]; Mutex_SH Lock; std::uint8_t Pad140[0xc0]; Dynamic_Array_SH History; };
static_assert(offsetof(Duplicate_Owner_SH,Peers)==0xd0);
static_assert(offsetof(Duplicate_Owner_SH,Peer_Count)==0xd8);
static_assert(offsetof(Duplicate_Owner_SH,Lock)==0x130);
static_assert(offsetof(Duplicate_Owner_SH,History)==0x200);
struct Player_SH { std::uint8_t Pad0[0x28]; game_stl::WString Name; std::uint32_t Pad48; std::int32_t Id; std::uint8_t Pad50[0x11]; std::uint8_t Host; std::uint8_t Active; std::uint8_t Pad63[0x120]; std::uint8_t Ready; std::uint8_t Pad184[0x284]; std::uint8_t Download; };
static_assert(offsetof(Player_SH,Name)==0x28);
static_assert(offsetof(Player_SH,Id)==0x4c);
static_assert(offsetof(Player_SH,Host)==0x61);
static_assert(offsetof(Player_SH,Active)==0x62);
static_assert(offsetof(Player_SH,Ready)==0x183);
static_assert(offsetof(Player_SH,Download)==0x408);
struct Type_Name_SH { std::uint8_t Pad0[0xf8]; game_stl::String Name; };
static_assert(offsetof(Type_Name_SH,Name)==0xf8);
struct Game_Object_SH { std::uint8_t Pad0[0x58]; std::uint32_t Id; std::uint8_t Pad5c[0x23c]; Type_Name_SH* Type; };
static_assert(offsetof(Game_Object_SH,Id)==0x58);
static_assert(offsetof(Game_Object_SH,Type)==0x298);
struct Game_SH { void* Vtable; std::uint8_t Pad8[0x10]; void* Registry; };
static_assert(offsetof(Game_SH,Registry)==0x18);
struct Player_Power_SH { std::uint8_t Pad0[0x198]; Key_List_SH Keys; };
static_assert(offsetof(Player_Power_SH,Keys)==0x198);
struct Bounds_Node_SH { float Rectangle[4]; Bounds_Node_SH* Left; Bounds_Node_SH* Right; Bounds_Node_SH* Object; std::uint8_t Pad28[0x10]; };
static_assert(offsetof(Bounds_Node_SH,Rectangle)==0);
static_assert(offsetof(Bounds_Node_SH,Left)==0x10);
static_assert(offsetof(Bounds_Node_SH,Right)==0x18);
static_assert(offsetof(Bounds_Node_SH,Object)==0x20);
struct Bounds_Object_SH { std::uint8_t Pad0[0x28]; float Rectangle[4]; };
static_assert(offsetof(Bounds_Object_SH,Rectangle)==0x28);
struct Tracking_SH { game_stl::Vector<Game_Object_SH*> Objects; Bounds_Node_SH* Root; };
static_assert(offsetof(Tracking_SH,Objects)==0);
static_assert(offsetof(Tracking_SH,Root)==0x18);
std::int32_t Player_Count_SH() { return static_cast<std::int32_t>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3); }
}
namespace leaf {
std::uintptr_t Apply_Crust_Material_SH(void* self, void* context) {
    auto* material=static_cast<Material_SH*>(self); const float time=material->Data->Time;
    Set_Effect_Texture_PG(material->Effect,material->Texture_Indices[0],material->Data->Textures[0]);
    float specular[4]={material->Data->Specular[0],material->Data->Specular[1],material->Data->Specular[2],1.0f};
    Set_Effect_Vector_RZ(material->Effect,"CrustSpecular",specular);
    auto* effect_name=static_cast<const char*>(Get_Ptr_78_If_70_Set_Entry(material->Effect));
    if(foundation::Compare_Case_Insensitive(effect_name,"t2")==0) {
        float matrix[16], transformed[16];
        Copy_Record_Reset_Tail_Entry(matrix,*static_cast<void**>(context));
        Build_Texture_Matrix_KV(material->Data->Transform[0],time,matrix,transformed);
        Set_Effect_Matrix_SA(material->Effect,"BaseFFTM",transformed);
    } else {
        Set_Effect_Texture_PG(material->Effect,material->Texture_Indices[1],material->Data->Textures[1]);
        Set_Effect_Texture_PG(material->Effect,material->Texture_Indices[2],material->Data->Textures[2]);
        float u[4],v[4],crust_u[4],crust_v[4];
        Texture_Transform_Rows_CK(material->Data->Transform[0],time,u,v);
        Texture_Transform_Rows_CK(material->Data->Transform[1],time,crust_u,crust_v);
        Set_Effect_Vector_RZ(material->Effect,"BaseTexU",u);
        Set_Effect_Vector_RZ(material->Effect,"BaseTexV",v);
        Set_Effect_Vector_RZ(material->Effect,"CrustTexU",crust_u);
        Set_Effect_Vector_RZ(material->Effect,"CrustTexV",crust_v);
    }
    // signature from call site 140193ad5: RCX=effect RDX=context R8D=0,
    // slot 8; 140193ae4: RCX=effect EDX=0, slot 9, tail result in RAX.
    using Begin=void(*)(void*,void*,std::uint32_t);
    auto* effect=material->Effect; (*static_cast<Begin**>(effect))[8](effect,context,0);
    using End=std::uintptr_t(*)(void*,std::uint32_t);
    effect=material->Effect; return (*static_cast<End**>(effect))[9](effect,0);
}
REIMPL_REPLACE(0x1401938f0, leaf::Apply_Crust_Material_SH);
bool Is_Duplicate_Packet_SH(void* self, void* packet) {
    auto* owner=static_cast<Duplicate_Owner_SH*>(self); auto* source=static_cast<Packet_Key_SH*>(packet);
    const auto hash=Hash_Six_Byte_Key_RY(source->Address); const auto id=source->Id;
    auto* lock=&owner->Lock;
    if((*reimpl::at<DWORD(WINAPI*)(HANDLE,DWORD)>(reimpl::Import::KERNEL32_WaitForSingleObject))(lock->Handle,10000)==0) lock->Owner=reimpl::at<const char>(0x14085ec48);
    else Debug_Printf_RZ("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012",reimpl::at<const char>(0x14085ec48),lock->Owner?lock->Owner:"Unknown");
    bool peer=false;
    for(std::int32_t i=0;i<owner->Peer_Count;++i) if(Hash_Six_Byte_Key_RY(owner->Peers[i].Address)==hash) { peer=true; break; }
    auto* previous=lock->Owner; lock->Owner=nullptr;
    if(!(*reimpl::at<BOOL(WINAPI*)(HANDLE)>(reimpl::Import::KERNEL32_ReleaseMutex))(lock->Handle)) {
        const auto error=(*reimpl::at<DWORD(WINAPI*)()>(reimpl::Import::KERNEL32_GetLastError))();
        Debug_Printf_RZ("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",error,"RunDebugBuild",previous);
    }
    auto* history=&owner->History;
    if(peer) for(std::int32_t i=0;i<history->Count;++i) {
        const auto entry=reinterpret_cast<std::uintptr_t>(history->Data[i]);
        if(static_cast<std::uint32_t>(entry)==hash && static_cast<std::int32_t>(entry>>32)==id) {
            auto* text=reimpl::original<char*(*)(const void*)>(0x140202430)(source->Address);
            Debug_Printf_RZ("BroadcasterClass detected duplicate packet id %d from %s\012",id,text); return true;
        }
    }
    for(auto i=history->Count-1;i>=0;--i) {
        if(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(history->Data[i]))==hash && i<history->Count) {
            Move_Qword_Range_JK(history,i,i+1,static_cast<std::uint32_t>(history->Count-i-1)); --history->Count;
        }
    }
    if(history->Count>=0x3fe) { Move_Qword_Range_JK(history,0,0x200,static_cast<std::uint32_t>(history->Count-0x200)); history->Count-=0x200; }
    const auto capacity=static_cast<std::int32_t>(history->Capacity<<1)>>1;
    if(history->Count>=capacity) Resize_Pointer_Vector_BV(history,static_cast<std::uint32_t>(capacity+std::max(capacity/10,10)),0,1);
    history->Data[history->Count]=reinterpret_cast<void*>((static_cast<std::uint64_t>(static_cast<std::uint32_t>(id))<<32)|hash);
    ++history->Count; return false;
}
REIMPL_REPLACE(0x1403365c0, leaf::Is_Duplicate_Packet_SH);
std::uint32_t Disable_Player_Power_SH(void* self, void* object) {
    // signature from call site 1406eff8c: RCX=self and untouched RDX=object,
    // slot 5 returns AL. 1406effae: RCX=game, slot 30 returns AL.
    using Enabled=bool(*)(void*,void*);
    if(!(*static_cast<Enabled**>(self))[5](self,object)) return 0;
    auto* game=*engine::modes::Manager_Field<Game_SH*,0x38>();
    using Game_Enabled=bool(*)(void*);
    if(!game || !(*reinterpret_cast<Game_Enabled**>(game))[30](game)) return 0;
    bool changed=false;
    for(std::int32_t i=0;i<Player_Count_SH();++i) {
        auto* player=static_cast<Player_SH*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
        if(!player || !Child_Id_Lookup_Then_Flag_Clear(object,player,0)) continue;
        // signature from call site 1406f003b: RCX=game EDX=player id;
        // R8 is explicitly loaded with the vtable before the call.
        using Find=Player_Power_SH*(*)(void*,std::int32_t,void*);
        auto* state=(*reinterpret_cast<Find**>(game))[68](game,player->Id,game->Vtable);
        if(!state) continue;
        leaf_h::RecordKey key;
        auto* match=static_cast<leaf_h::RecordKey*>(Init_Object_Key_From_Name(self,&key,object,0));
        std::int32_t removed=0;
        for(auto* node=state->Keys.Head->Next;node!=state->Keys.Head;) {
            const bool equal=leaf_h::Record_Key_Equal(&node->Key,match); auto* next=node->Next;
            if(equal) {
                node->Prev->Next=next; node->Next->Prev=node->Prev; --state->Keys.Size;
                Clear_Object_Key_Record(&node->Key); game_stl::Game_Delete(node,0x40); ++removed;
            }
            node=next;
        }
        changed=changed || removed>0; Clear_Object_Key_Record(&key);
        Debug_Printf_RZ("Base Power DISABLED for player %S by object %s\012",player->Name.c_str(),static_cast<Game_Object_SH*>(object)->Type->Name.c_str());
    }
    return changed?1u:0u;
}
REIMPL_REPLACE(0x1406eff70, leaf::Disable_Player_Power_SH);
void Update_Tracking_Bounds_SH(void* self, std::int32_t start, std::int32_t end, float expansion, bool(*callback)(void*,void*,void*)) {
    auto* tracking=static_cast<Tracking_SH*>(self);
    if(!tracking->Root) return;
    float facing[2]={1.0f,0.0f}; float from[3]={},to[3]={};
    auto* game=*engine::modes::Manager_Field<Game_SH*,0x38>();
    // signature from call site 1406b5d22: RCX=game, EDX=start, R8D=end
    // remain entry values; XMM3=expansion remains defined. Slot 71 returns RAX.
    using Get_Tree=void*(*)(void*,std::int32_t,std::int32_t,float);
    void* tree=(*reinterpret_cast<Get_Tree**>(game))[71](game,start,end,expansion);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(tracking->Objects.size());++i) {
        auto* current=tracking->Objects.First[i];
        auto* live=static_cast<Game_Object_SH*>(collision::Find_Object_By_Id((*engine::modes::Manager_Field<Game_SH*,0x38>())->Registry,current->Id));
        if(!live) continue;
        const char* error=nullptr;
        if(!reimpl::original<bool(*)(void*,std::uint32_t,std::int32_t,float*)>(0x140538830)(tree,tracking->Objects.First[i]->Id,start,from)) error=" *1* - A call to Get_Position failed in the object tracking tree for an object of type %s\012";
        else if(!reimpl::original<bool(*)(void*,std::uint32_t,std::int32_t,float*)>(0x140538830)(tree,tracking->Objects.First[i]->Id,end,to)) error=" *2* - A call to Get_Position failed in the object tracking tree for an object of type %s\012";
        else if(!Get_Path_Direction_LA(tree,tracking->Objects.First[i]->Id,end,facing)) error=" *3* - A call to Get_Facing failed in the object tracking tree for an object of type %s\012";
        else { current=tracking->Objects.First[i]; Build_Swept_Object_Bounds_PQ(current,current->Id,from,to,facing,expansion,callback); }
        if(error) Debug_Printf_RZ(error,live->Type->Name.c_str());
    }
    auto* root=tracking->Root;
    if(root->Object) std::memcpy(root->Rectangle,reinterpret_cast<Bounds_Object_SH*>(root->Object)->Rectangle,16);
    else {
        Evaluate_Value_Tree(self,root->Left); Evaluate_Value_Tree(self,root->Right);
        float rectangle[8]; auto* result=Union_Positive_Rectangles_CA(rectangle,reinterpret_cast<const float*>(root->Left),reinterpret_cast<const float*>(root->Right));
        std::memcpy(root->Rectangle,result,16);
    }
}
REIMPL_REPLACE(0x1406b5cb0, leaf::Update_Tracking_Bounds_SH);
} // namespace leaf

namespace leaf {
void* Destroy_Terrain_SH(void* self) {
 auto* source=static_cast<engine::graphics::Terrain_Source*>(self);
 source->Release_Owned();source->~Terrain_Source();return *static_cast<void**>(self);
}
REIMPL_REPLACE(0x140131360, leaf::Destroy_Terrain_SH);
}

namespace {
struct Movement_State_SH;
struct Movement_Type_SH { std::uint8_t Pad0[0x2140]; float Arrival_Distance; };
static_assert(offsetof(Movement_Type_SH,Arrival_Distance)==0x2140);
struct Positioned_Object_SH {
    void* Vtable; std::uint8_t Pad8[0x70]; float Position[3]; float Angles[3]; std::uint8_t Pad90[0x60];
    struct Team_State_SH* Team; std::uint8_t Padf8[8]; void* Team_Interface; std::uint8_t Pad108[0x40]; Movement_State_SH* Movement;
    std::uint8_t Pad150[0x148]; Movement_Type_SH* Type; std::uint8_t Pad2a0[0x10]; Positioned_Object_SH* Link;
    std::uint8_t Pad2b8[0x8e]; std::int8_t Marker346; std::uint8_t Pad347; std::int8_t Marker348;
};
static_assert(offsetof(Positioned_Object_SH,Vtable)==0);
static_assert(offsetof(Positioned_Object_SH,Position)==0x78);
static_assert(offsetof(Positioned_Object_SH,Angles)==0x84);
static_assert(offsetof(Positioned_Object_SH,Team)==0xf0);
static_assert(offsetof(Positioned_Object_SH,Team_Interface)==0x100);
static_assert(offsetof(Positioned_Object_SH,Movement)==0x148);
static_assert(offsetof(Positioned_Object_SH,Type)==0x298);
static_assert(offsetof(Positioned_Object_SH,Link)==0x2b0);
static_assert(offsetof(Positioned_Object_SH,Marker346)==0x346);
static_assert(offsetof(Positioned_Object_SH,Marker348)==0x348);
struct Team_State_SH { std::uint8_t Pad0[0x148]; Positioned_Object_SH* Leader; std::int32_t Count; };
static_assert(offsetof(Team_State_SH,Leader)==0x148);
static_assert(offsetof(Team_State_SH,Count)==0x150);
struct Movement_State_SH { std::uint8_t Pad0[0x10]; Positioned_Object_SH* Target; std::uint8_t Pad18[0xc]; float Speed; float Acceleration; float Residual; };
static_assert(offsetof(Movement_State_SH,Target)==0x10);
static_assert(offsetof(Movement_State_SH,Speed)==0x24);
static_assert(offsetof(Movement_State_SH,Acceleration)==0x28);
static_assert(offsetof(Movement_State_SH,Residual)==0x2c);
struct Movement_Behavior_SH { void* Vtable; std::uint8_t Pad8[0x20]; Positioned_Object_SH* Object; };
static_assert(offsetof(Movement_Behavior_SH,Vtable)==0);
static_assert(offsetof(Movement_Behavior_SH,Object)==0x28);
struct Speech_Events_SH { std::uint8_t Pad0[0x1bc8]; void* Enemy60; std::uint8_t Pad1bd0[0x20]; void* Enemy30; std::uint8_t Pad1bf8[0x20]; void* Enemy15; std::uint8_t Pad1c20[0x20]; void* Enemy5; std::uint8_t Pad1c48[0x70]; void* Friendly60; std::uint8_t Pad1cc0[0x20]; void* Friendly30; std::uint8_t Pad1ce8[0x20]; void* Friendly15; std::uint8_t Pad1d10[0x20]; void* Friendly5; };
static_assert(offsetof(Speech_Events_SH,Enemy60)==0x1bc8);
static_assert(offsetof(Speech_Events_SH,Enemy30)==0x1bf0);
static_assert(offsetof(Speech_Events_SH,Enemy15)==0x1c18);
static_assert(offsetof(Speech_Events_SH,Enemy5)==0x1c40);
static_assert(offsetof(Speech_Events_SH,Friendly60)==0x1cb8);
static_assert(offsetof(Speech_Events_SH,Friendly30)==0x1ce0);
static_assert(offsetof(Speech_Events_SH,Friendly15)==0x1d08);
static_assert(offsetof(Speech_Events_SH,Friendly5)==0x1d30);
struct Speech_Player_SH { std::uint8_t Pad0[0x68]; Speech_Events_SH* Events; };
static_assert(offsetof(Speech_Player_SH,Events)==0x68);
struct Grid_Cell_SH { std::uint8_t Data[0x1c]; };
static_assert(sizeof(Grid_Cell_SH)==0x1c);
struct Grid_SH { std::int32_t Width; std::int32_t Height; float Scale_X; float Scale_Y; float Offset_X; float Offset_Y; Grid_Cell_SH* Cells; };
static_assert(offsetof(Grid_SH,Width)==0);
static_assert(offsetof(Grid_SH,Height)==4);
static_assert(offsetof(Grid_SH,Scale_X)==8);
static_assert(offsetof(Grid_SH,Scale_Y)==0xc);
static_assert(offsetof(Grid_SH,Offset_X)==0x10);
static_assert(offsetof(Grid_SH,Offset_Y)==0x14);
static_assert(offsetof(Grid_SH,Cells)==0x18);
Grid_Cell_SH* Grid_Cell_At_SH(float x,float y) {
    const auto* grid=reinterpret_cast<Grid_SH*>(&engine::modes::Terrain_Grid());
    const auto ix=static_cast<std::int32_t>((x+grid->Offset_X)/grid->Scale_X);
    const auto iy=static_cast<std::int32_t>((y+grid->Offset_Y)/grid->Scale_Y);
    if(ix<0 || ix>=grid->Width || iy<0 || iy>=grid->Height) return nullptr;
    return grid->Cells+static_cast<std::int32_t>(static_cast<std::uint32_t>(iy)*static_cast<std::uint32_t>(grid->Width)+static_cast<std::uint32_t>(ix));
}
}
namespace leaf {
bool Advance_Movement_SH(void* self) {
    auto* behavior=static_cast<Movement_Behavior_SH*>(self); auto* object=behavior->Object;
    auto* state=object->Movement; auto* target=state->Target;
    if(!target) return false;
    float position[3]={object->Position[0],object->Position[1],object->Position[2]};
    float dx=target->Position[0]-position[0],dy=target->Position[1]-position[1],dz=target->Position[2]-position[2];
    const float distance=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
    const float previous=state->Residual;
    const float limit=collision::Collision_Type_Speed(behavior->Object->Type,behavior->Object);
    float speed=state->Acceleration+state->Speed;
    speed=speed>0.0f?speed:0.0f; speed=speed<limit?speed:limit; state->Speed=speed;
    if(speed>0.0f) {
        const float length=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
        if(length>0.0f) { const float inverse=1.0f/length; dx*=inverse;dy*=inverse;dz*=inverse; }
        dx*=state->Speed;dy*=state->Speed;dz*=state->Speed;
        position[0]=position[0]+dx;position[1]=position[1]+dy;position[2]=position[2]+dz;
        Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(behavior->Object),position,0);
        state->Residual=Excess_Distance_To_Target(self);
    }
    object=behavior->Object;
    if(object->Type->Arrival_Distance>=distance) return true;
    if(state->Speed==limit && state->Residual>0.0f) {
        const float frames=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
        const float current_residual=state->Residual;
        const float rate=collision::Collision_Type_Speed(object->Type,object);
        struct Owner_Index_SH { std::uint8_t Pad[0x58]; std::int32_t Index; };
        static_assert(offsetof(Owner_Index_SH,Index)==0x58);
        auto* player=static_cast<Player_SH*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),reinterpret_cast<Owner_Index_SH*>(behavior->Object)->Index));
        auto* current=static_cast<Speech_Player_SH*>(Current_Pointer(::players::Primary_Field<void>()));
        const bool friendly=Get_Table_Dword_SD(current,player->Id)==1;
        const float old_time=((previous/rate)/frames-1.0f)-1.0f;
        const float new_time=((current_residual/rate)/frames-1.0f)-1.0f;
        void* event=nullptr;
        if(old_time>5.0f && 5.0f>=new_time) event=friendly?current->Events->Friendly5:current->Events->Enemy5;
        if(old_time>15.0f && 15.0f>=new_time) event=friendly?current->Events->Friendly15:current->Events->Enemy15;
        if(old_time>30.0f && 30.0f>=new_time) event=friendly?current->Events->Friendly30:current->Events->Enemy30;
        if(old_time>60.0f && 60.0f>=new_time) event=friendly?current->Events->Friendly60:current->Events->Enemy60;
        if(event) Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),event);
    }
    return false;
}
REIMPL_REPLACE(0x14042b560, leaf::Advance_Movement_SH);
bool Is_Target_In_Range_SH(void* self, const float* position, void* target_pointer, void* attachment) {
    auto* behavior=static_cast<Movement_Behavior_SH*>(self); auto* target=static_cast<Positioned_Object_SH*>(target_pointer);
    float x,y,z;
    // signature from call sites 140568413/140568637: RCX=target EDX=0x16,
    // query slot 2 returns a pointer. 140568435/140568663: slot 46 takes
    // RCX=behavior RDX=position R8=resolved target R9D=0, returns AL.
    auto forward=[&](void* receiver) {
        using Fn=bool(*)(void*,const float*,void*,std::uint32_t);
        return (*static_cast<Fn**>(self))[46](self,position,receiver,0);
    };
    if(attachment) {
        struct Attachment_SH { std::uint8_t Pad0[0x18]; std::int32_t Index; };
        static_assert(offsetof(Attachment_SH,Index)==0x18);
        // The original local occupies 0x30..0x40 and Get_Attachment_Position
        // writes only the 12-byte position into this output.
        float result[4];
        auto* out=static_cast<float*>(Get_Attachment_Position_BU(target,result,static_cast<Attachment_SH*>(attachment)->Index));
        x=out[0];y=out[1];z=out[2];
    } else {
        if(Is_Below_Global_Threshold_RX(behavior->Object->Type) && target->Marker348!=-1) {
            void* interface_object=collision::Query_Interface(target,0x16);
            void* child=Nearest_Contained_Object_CF(interface_object,position);
            if(child) return forward(child);
        }
        x=target->Position[0];y=target->Position[1];z=target->Position[2];
    }
    float delta[3]={x-position[0],y-position[1],z-position[2]};
    const float distance=foundation::Square_Root(delta[0]*delta[0]+delta[1]*delta[1]);
    // signature from call site 1405684d3: RCX=self, slot 41 returns XMM0.
    using Range=float(*)(void*);
    float range=(*static_cast<Range**>(self))[41](self);
    auto* object=behavior->Object;
    if(!object) return false;
    bool team_range=false; auto* team=object->Team;
    if(team && team->Leader && team->Count!=0 && object->Team_Interface) {
        auto* leader=team->Leader; auto* leader_link=leader->Link?leader->Link:leader;
        auto* target_link=target && target->Link?target->Link:target;
        if(leader_link==target_link || (leader_link && !target_link)) {
            struct Team_Interface_SH { std::uint8_t Pad0[8]; std::uint8_t Table; };
            static_assert(offsetof(Team_Interface_SH,Table)==8);
            auto* interface_object=Find_Entry_By_Id_38(&static_cast<Team_Interface_SH*>(object->Team_Interface)->Table,team->Count);
            if(interface_object) {
                // signature from call site 140568591/1405685a6:
                // RCX=interface RDX=its vtable, slot 26 returns float.
                using Get=float(*)(void*,void*);
                auto** vtable=*static_cast<void***>(interface_object);
                if((*reinterpret_cast<Get**>(interface_object))[26](interface_object,vtable)>0.0f) {
                    vtable=*static_cast<void***>(interface_object);
                    range=(*reinterpret_cast<Get**>(interface_object))[26](interface_object,vtable); team_range=true;
                    leader=team->Leader;
                    if(target!=leader) {
                        delta[2]=0.0f;
                        y=y+(leader->Position[1]-target->Position[1]); x=x+(leader->Position[0]-target->Position[0]);
                        target=leader;delta[0]=x-position[0];delta[1]=y-position[1];
                    }
                }
            }
        }
    }
    if(gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(target)) && !team_range) {
        auto* interface_object=collision::Query_Interface(target->Link,0x16);
        if(interface_object) {
            auto* child=Nearest_Contained_Object_CF(interface_object,position);
            if(child && child!=target) return forward(child);
        }
    }
    if(0.0f>=range) return false; // unordered proceeds, as COMISS/JAE does.
    if(delta[0]==0.0f && delta[1]==0.0f && delta[2]==0.0f) return true;
    if(target->Marker346==-1) {
        float facing[2]; Degrees_To_Cos_Sin_LB_Entry(target->Angles,facing);
        const float projection=std::fabs(facing[1]*-delta[1]+facing[0]*-delta[0]);
        if(projection>0.7071f) range+=collision::Collision_Object_Width(target);
        else range+=collision::Collision_Object_Height(target);
    } else {
        Normalize_Vector3_Fast_BP(delta);
        auto* cell=Grid_Cell_At_SH(x,y);
        while(cell && reimpl::original<bool(*)(void*,void*)>(0x14059efa0)(cell,target)) {
            x=x-delta[0]*20.0f; y=y-delta[1]*20.0f; cell=Grid_Cell_At_SH(x,y);
        }
    }
    return range>=distance;
}
REIMPL_REPLACE(0x1405683a0, leaf::Is_Target_In_Range_SH);
} // namespace leaf

namespace {
// PacketSequencerClass fields read by Service (14023ccc0).
struct Service_Packet_SH { std::uint8_t Pad0[0x60]; void* Reference; std::uint8_t Pad68[0x18]; std::int32_t Id; std::int32_t Retries; std::uint32_t First_Send; std::uint32_t Last_Send; std::uint32_t Received; };
struct Packet_Node_SH { Packet_Node_SH* Next; Packet_Node_SH* Previous; Service_Packet_SH* Packet; };
struct Sequencer_SH {
    std::uint64_t Address; void* Socket; Packet_Node_SH* Pending; std::uint64_t Pending_Count;
    std::uint8_t Pad20[0x10]; Packet_Node_SH* Acks; std::uint64_t Ack_Count;
    std::uint32_t Average, Timeout, Resend, Sum, Samples, Last_Sample; std::uint32_t Outstanding, Retry_Count, Now;
    std::uint8_t Pad64[0x54]; CRITICAL_SECTION Pending_Lock, Ack_Lock;
    void (*Callback)(std::uint32_t,void*); void* Userdata; std::uint8_t Timed_Out, Stopped;
};
static_assert(offsetof(Service_Packet_SH,Reference)==0x60);
static_assert(offsetof(Service_Packet_SH,Id)==0x80);
static_assert(offsetof(Service_Packet_SH,Retries)==0x84);
static_assert(offsetof(Service_Packet_SH,First_Send)==0x88);
static_assert(offsetof(Service_Packet_SH,Last_Send)==0x8c);
static_assert(offsetof(Service_Packet_SH,Received)==0x90);
static_assert(sizeof(Packet_Node_SH)==24);
static_assert(offsetof(Packet_Node_SH,Next)==0);
static_assert(offsetof(Packet_Node_SH,Previous)==8);
static_assert(offsetof(Packet_Node_SH,Packet)==16);
static_assert(offsetof(Sequencer_SH,Socket)==8);
static_assert(offsetof(Sequencer_SH,Pending)==0x10);
static_assert(offsetof(Sequencer_SH,Pending_Count)==0x18);
static_assert(offsetof(Sequencer_SH,Acks)==0x30);
static_assert(offsetof(Sequencer_SH,Ack_Count)==0x38);
static_assert(offsetof(Sequencer_SH,Average)==0x40);
static_assert(offsetof(Sequencer_SH,Timeout)==0x44);
static_assert(offsetof(Sequencer_SH,Resend)==0x48);
static_assert(offsetof(Sequencer_SH,Sum)==0x4c);
static_assert(offsetof(Sequencer_SH,Samples)==0x50);
static_assert(offsetof(Sequencer_SH,Last_Sample)==0x54);
static_assert(offsetof(Sequencer_SH,Outstanding)==0x58);
static_assert(offsetof(Sequencer_SH,Retry_Count)==0x5c);
static_assert(offsetof(Sequencer_SH,Now)==0x60);
static_assert(offsetof(Sequencer_SH,Pending_Lock)==0xb8);
static_assert(offsetof(Sequencer_SH,Ack_Lock)==0xe0);
static_assert(offsetof(Sequencer_SH,Callback)==0x108);
static_assert(offsetof(Sequencer_SH,Userdata)==0x110);
static_assert(offsetof(Sequencer_SH,Timed_Out)==0x118);
static_assert(offsetof(Sequencer_SH,Stopped)==0x119);
void Unlink_Packet_SH(Packet_Node_SH* node) { node->Previous->Next=node->Next; node->Next->Previous=node->Previous; }
void Remove_Packet_Key_SH(void* packet) { net::Return_Packet(net::Primary_Packet_Pool(),packet); }
}
namespace leaf {

} // namespace leaf

namespace {
// Steam API context, SteamSocketClass peer map, and SteamCallbacksImpl (RTTI 1408039d0).
struct Steam_Context_SH { void* Pad0; void* User; void* Pad10; void* Utils; void* Pad20[2]; void* Networking; };
struct Steam_Node_SH { Steam_Node_SH* Left; Steam_Node_SH* Parent; Steam_Node_SH* Right; std::uint8_t Color, Nil; std::uint8_t Pad1a[6]; std::uint64_t Key; std::uint32_t Value; std::uint8_t Pad2c[4]; };
struct Steam_Location_SH { Steam_Node_SH* Parent; std::uint32_t Left; std::uint32_t Padding; };
struct Steam_Callback_SH { void* Vtable; std::uint8_t Flags; std::uint8_t Pad9[3]; std::uint32_t Id; void* Owner; void* Function; };
struct Steam_Callbacks_SH { void* Vtable; std::uint32_t References; std::uint8_t Padc[4]; Steam_Callback_SH Request, Failure; void* Socket; };
struct Steam_Socket_SH { void* Vtable; std::uint8_t Pad8[8]; Steam_Node_SH* Head; std::uint64_t Count, Steam_Id, Counter; std::uint32_t State; std::uint8_t Pad34[4]; Steam_Callbacks_SH* Callbacks; };
static_assert(offsetof(Steam_Context_SH,User)==8);
static_assert(offsetof(Steam_Context_SH,Utils)==0x18);
static_assert(offsetof(Steam_Context_SH,Networking)==0x30);
static_assert(sizeof(Steam_Node_SH)==0x30);
static_assert(offsetof(Steam_Node_SH,Left)==0);
static_assert(offsetof(Steam_Node_SH,Parent)==8);
static_assert(offsetof(Steam_Node_SH,Right)==0x10);
static_assert(offsetof(Steam_Node_SH,Color)==0x18);
static_assert(offsetof(Steam_Node_SH,Nil)==0x19);
static_assert(offsetof(Steam_Node_SH,Key)==0x20);
static_assert(offsetof(Steam_Node_SH,Value)==0x28);
static_assert(sizeof(Steam_Location_SH)==16);
static_assert(offsetof(Steam_Location_SH,Parent)==0);
static_assert(offsetof(Steam_Location_SH,Left)==8);
static_assert(sizeof(Steam_Callback_SH)==0x20);
static_assert(offsetof(Steam_Callback_SH,Vtable)==0);
static_assert(offsetof(Steam_Callback_SH,Flags)==8);
static_assert(offsetof(Steam_Callback_SH,Id)==0xc);
static_assert(offsetof(Steam_Callback_SH,Owner)==0x10);
static_assert(offsetof(Steam_Callback_SH,Function)==0x18);
static_assert(sizeof(Steam_Callbacks_SH)==0x58);
static_assert(offsetof(Steam_Callbacks_SH,Vtable)==0);
static_assert(offsetof(Steam_Callbacks_SH,References)==8);
static_assert(offsetof(Steam_Callbacks_SH,Request)==0x10);
static_assert(offsetof(Steam_Callbacks_SH,Failure)==0x30);
static_assert(offsetof(Steam_Callbacks_SH,Socket)==0x50);
static_assert(offsetof(Steam_Socket_SH,Head)==0x10);
static_assert(offsetof(Steam_Socket_SH,Count)==0x18);
static_assert(offsetof(Steam_Socket_SH,Steam_Id)==0x20);
static_assert(offsetof(Steam_Socket_SH,Counter)==0x28);
static_assert(offsetof(Steam_Socket_SH,State)==0x30);
static_assert(offsetof(Steam_Socket_SH,Callbacks)==0x38);
Steam_Context_SH* Steam_Context_Get_SH() {
    return engine::steam::Context_Call<Steam_Context_SH*(*)(void*)>();
}
}
namespace leaf {
bool Initialize_Steam_Socket_SH(void* object) {
    return static_cast<engine::steam::Steam_Socket*>(object)->Initialize();
}
REIMPL_REPLACE(0x14006b550, leaf::Initialize_Steam_Socket_SH);
} // namespace leaf

namespace {
HANDLE Process_Heap_SH() { return (*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(); }
void Free_Pointer_Array_SH(Dynamic_Array_SH* array) {
    if(!array->Data) return;
    if(array->Capacity&0x80000000u) (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(Process_Heap_SH(),0,array->Data);
    else game_stl::Game_Delete(array->Data,0);
}
// The two inlined DynamicVectorClass pointer growth loops at 1400c877a/1400c8a5e.
void Append_Pointer_SH(Dynamic_Array_SH* array,void* value) {
    const auto capacity=static_cast<std::int32_t>(array->Capacity*2u)>>1;
    if(array->Count>=capacity) {
        const auto wanted=static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(std::max(capacity/10,10));
        const auto new_capacity=static_cast<std::int32_t>(wanted);
        if(!wanted) {
            if(array->Data) { Free_Pointer_Array_SH(array); array->Capacity&=0x80000000u; array->Data=nullptr; array->Count=0; }
        } else {
            const auto elements=static_cast<std::uint64_t>(static_cast<std::int64_t>(new_capacity));
            const bool heap=(array->Capacity&0x80000000u)!=0;
            const auto bytes=elements*8;
            void** storage;
            if(heap) {
                if(array->Data) storage=static_cast<void**>((*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc))(Process_Heap_SH(),0,array->Data,bytes));
                else storage=static_cast<void**>((*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(Process_Heap_SH(),0,bytes));
            } else {
                const auto allocation=elements>UINT64_MAX/8 ? UINT64_MAX : bytes;
                storage=static_cast<void**>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(allocation));
                if(array->Data) {
                    const auto copy=std::min(capacity,new_capacity);
                    for(std::int32_t i=0;i<copy;++i) storage[i]=array->Data[i];
                    game_stl::Game_Delete(array->Data,0);
                }
            }
            array->Count=array->Data ? std::min(array->Count,new_capacity) : 0;
            array->Data=storage; array->Capacity=(array->Capacity&0x80000000u)|(wanted&0x7fffffffu);
        }
    }
    array->Data[array->Count]=value; ++array->Count;
}
}
namespace leaf {
std::uint32_t Receive_Pregame_Info_SH() {
    Dynamic_Array_SH packets{nullptr,nullptr,0,0}; bool missing=false;
    for(std::int32_t index=0;index<Player_Count_SH();++index) {
        auto* player=static_cast<Player_SH*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),index));
        if(!player || !player->Active) continue;
        const auto id=player->Id;
        if(id!=Current_Pointer_Field_4C(::players::Primary_Field<void>())) {
            auto* connection=net::Manager_By_Id<void>(net::Primary_Connections(),id);
            if(connection) {
                for(;;) {
                    auto* packet=static_cast<BitStreamClass*>(leaf::Pop_Connection_Reliable(connection,net::Packet_Filter(net::PacketFilterId::Kind6)));
                    if(!packet) break;
                    Append_Pointer_SH(&packets,packet);
                    if(!net::Consume_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind6),packet)) continue;
                    const auto seed=packet->Read_Bits(32); const auto download=static_cast<std::uint8_t>(packet->Read_Bits(1)&1);
                    Debug_Printf_RZ("Received pre-game info from player %ls - seed = %08X, download required = %s\012",player->Name.c_str(),seed,(download?"true":"false"));
                    if(!*reimpl::at<std::uint8_t>(0x140a62012) && player->Host) {
                        Debug_Printf_RZ("Other player is host - applying random seed\012",player->Name.c_str(),seed);
                        *engine::modes::Manager_Field<std::uint32_t,0xe0>()=seed;
                    }
                    const auto count=packet->Read_Bits(32);
                    Dynamic_Array_SH types{reimpl::at<void>(0x1408159d8),nullptr,0,0x80000000u};
                    if(count) {
                        types.Data=static_cast<void**>((*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(Process_Heap_SH(),0,static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(count)))*8));
                        types.Count=0; types.Capacity=(types.Capacity&0x80000000u)|(count&0x7fffffffu);
                        if(static_cast<std::int32_t>(count)>0) {
                            for(std::uint64_t remaining=count;remaining;--remaining) {
                                const auto type_id=packet->Read_Bits(32);
                                auto* type=Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),type_id);
                                if(type) Append_Pointer_SH(&types,type);
                            }
                        }
                    }
                    reimpl::original<void(*)(void*,void*)>(0x140288880)(player,&types);
                    player->Download=download; types.Vtable=reimpl::at<void>(0x1408159d8); player->Ready=1;
                    Free_Pointer_Array_SH(&types);
                }
            }
        }
        if(!player->Ready) missing=true;
    }
    while(packets.Count) {
        Remove_Packet_Key_SH(packets.Data[0]);
        const auto remaining=packets.Count-1;
        if(packets.Capacity&0x80000000u) { if(remaining) std::memmove(packets.Data,packets.Data+1,static_cast<std::size_t>(remaining)*8); }
        else for(std::int32_t i=0;i<remaining;++i) packets.Data[i]=packets.Data[i+1];
        --packets.Count;
    }
    Free_Pointer_Array_SH(&packets); return !missing;
}
REIMPL_REPLACE(0x1400c8690, leaf::Receive_Pregame_Info_SH);
} // namespace leaf
