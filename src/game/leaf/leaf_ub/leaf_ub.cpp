#include "game/events/imperial_unrest.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/net/internet_player.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/ai/group_scratch.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_qs/leaf_api_qs.hpp"
#include "game/ai/task_force.hpp"
#include "game/render/effect_lifecycle.hpp"
#include "game/foundation/campaign_vectors.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/modes/movement_debug.hpp"
#include "game/leaf/leaf_k/scaled_field_3a0.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/modes/fogged_models.hpp"
#include "game/players/index_lookup.hpp"
#include "game/players/ship_names.hpp"
#include <stdexcept>
#include "game/foundation/movement_classes.hpp"
#include "game/ui/vertical_scrollbar.hpp"
#include "game/ui/editbox.hpp"
#include "game/config/game_constants.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/foundation/thread_text.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/draw_text.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/cull_tree.hpp"
#include "game/render/terrain_frame.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/primitive_topology.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/dynamic_buffers.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/packet_sender.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_hz/leaf_api_hz.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/leaf/leaf_ih/leaf_api_ih.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_t/leaf_api_t.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "leaf_api_ub.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/string_vector_storage.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_qo/leaf_api_qo.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_hz/leaf_api_hz.hpp"
#include "game/core/debug.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_oc/leaf_api_oc.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <intrin.h>

namespace {
using U32=std::uint32_t;
using I32=std::int32_t;
using U64=std::uint64_t;
using String=game_stl::String;
using WString=game_stl::WString;
template<class T> using Vector=game_stl::Vector<T>;
template<class F> F Slot(void* object,std::size_t slot) { return reinterpret_cast<F>((*static_cast<void***>(object))[slot]); }
// Original class names unknown. These layouts follow the named routines' loads/stores.
struct Pair32 { U32 First,Second; };
static_assert(sizeof(Pair32)==8);
static_assert(offsetof(Pair32,First)==0);
static_assert(offsetof(Pair32,Second)==4);
struct Transition { std::uint8_t Pad00[0x88]; I32 Active; std::uint8_t Pad8c[0x18]; I32 State; };
static_assert(offsetof(Transition,Active)==0x88);
static_assert(offsetof(Transition,State)==0xa4);
struct EditSpan { std::uint8_t Prefix[0xf0]; WString Text; };
static_assert(offsetof(EditSpan,Text)==0xf0);
struct AudioState { std::uint8_t Active; std::uint8_t Pad01[0xf]; std::uint8_t Streams[0x58]; std::uint8_t Samples[0x428]; std::uint8_t Resources[0xab0]; std::uint8_t AudioStreams[8]; };
static_assert(offsetof(AudioState,Active)==0);
static_assert(offsetof(AudioState,Streams)==0x10);
static_assert(offsetof(AudioState,Samples)==0x68);
static_assert(offsetof(AudioState,Resources)==0x490);
static_assert(offsetof(AudioState,AudioStreams)==0xf40);
struct RecordName { U32 Id; U32 Pad04; WString Wide; String Narrow; U32 Vector4[4]; U32 Values[5]; std::uint8_t Flag; };
static_assert(offsetof(RecordName,Id)==0);
static_assert(offsetof(RecordName,Wide)==8);
static_assert(offsetof(RecordName,Narrow)==0x28);
static_assert(offsetof(RecordName,Vector4)==0x48);
static_assert(offsetof(RecordName,Values)==0x58);
static_assert(offsetof(RecordName,Flag)==0x6c);
struct KeyedText { String Text; U32 Value; U32 Padding; };
static_assert(sizeof(KeyedText)==0x28);
static_assert(offsetof(KeyedText,Text)==0);
static_assert(offsetof(KeyedText,Value)==0x20);
struct Link18 { Link18* Next; Link18* Prev; U64 Value; };
static_assert(sizeof(Link18)==0x18);
static_assert(offsetof(Link18,Next)==0);
static_assert(offsetof(Link18,Prev)==8);
struct MutexOwner { Link18* Head; U64 Unknown08; void* Strings; std::uint8_t Pad18[0x10]; std::uint8_t Handles[0x10]; };
static_assert(offsetof(MutexOwner,Head)==0);
static_assert(offsetof(MutexOwner,Strings)==0x10);
static_assert(offsetof(MutexOwner,Handles)==0x28);
struct EventOwner { void* VTable; U64 Unknown08; void* Parent; Vector<void*> Children; };
static_assert(offsetof(EventOwner,Parent)==0x10);
static_assert(offsetof(EventOwner,Children)==0x18);
struct TLSBlock { std::uint8_t Pad00[0x88]; String Upper; U32 Flags; std::uint8_t Padac[0x28]; I32 Epoch; };
static_assert(offsetof(TLSBlock,Upper)==0x88);
static_assert(offsetof(TLSBlock,Flags)==0xa8);
static_assert(offsetof(TLSBlock,Epoch)==0xd4);
TLSBlock* Thread_Block() {
    auto** tls=reinterpret_cast<TLSBlock**>(__readgsqword(0x58));
    return tls[*reimpl::at<U32>(0x140b3b9a0)];
}
struct Packet { std::uint8_t Pad00[0x78]; U32 Kind; U32 Pad7c; U32 Sequence; };
static_assert(offsetof(Packet,Kind)==0x78);
static_assert(offsetof(Packet,Sequence)==0x80);
struct NetworkOwner { std::uint8_t Pad00[0x218]; U32 Sequence; U32 Id; };
static_assert(offsetof(NetworkOwner,Sequence)==0x218);
static_assert(offsetof(NetworkOwner,Id)==0x21c);
}
namespace leaf {
void* Assign_CString_UB(void* self,const char* value) {
    return Assign_String_TA(self,value,std::strlen(value));
}
REIMPL_REPLACE(0x1401dc3a0,leaf::Assign_CString_UB);
void Dispatch_Optional_Signal_UB(void*,void* object,U32 signal,std::uintptr_t data) {
    if(object) Dispatch_Signal_To_Listeners_TO(object,signal,data);
}
REIMPL_REPLACE(0x140220ed0,leaf::Dispatch_Optional_Signal_UB);
void* Append_Pair32_UB(void* self,const void* value) {
    auto* v=static_cast<Vector<Pair32>*>(self);
    if(v->Last==v->End) return Insert_Pair32_Allocated_SY(self,v->Last,value);
    const auto* p=static_cast<const Pair32*>(value);
    v->Last->First=p->First; v->Last->Second=p->Second;
    return ++v->Last;
}
REIMPL_REPLACE(0x14051fa20,leaf::Append_Pair32_UB);
void Set_Transition_State2_UB(void* self,std::uint8_t notify) {
    auto* p=static_cast<Transition*>(self);
    if(p->Active!=0 && p->State==0) {
        p->State=2;
        if(notify) { Set_Global_Mode_RV(2); Set_Object_Float34_TF(0.25f); } // 0x1408054d0
    }
}
REIMPL_REPLACE(0x1402ce9c0,leaf::Set_Transition_State2_UB);
void* Reset_IME_Span_UB(void* self,void* first) {
    Register_UI_Object(self); Reset_Owner_Span_SG(self,first);
    return Assign_Wide_Text_TC(&static_cast<EditSpan*>(self)->Text,L"",0);
}
REIMPL_REPLACE(0x1401f6700,leaf::Reset_IME_Span_UB);
void Close_Active_Audio_UB(void* self) {
    auto* p=static_cast<AudioState*>(self);
    if(p->Active) {
        reimpl::original<void(*)(void*)>(0x140228500)(p->Samples);
        Reset_Resource_Records_TD(p->Resources);
        Pause_And_Close_Stream_Pair(p->Streams);
        Close_All_Audio_Streams_OE(p->AudioStreams);
    }
}
REIMPL_REPLACE(0x14021cde0,leaf::Close_Active_Audio_UB);
void* Make_Cell_Name_UB(void* self,I32 x,I32 y) {
    // CELL_ + two signed int32 values + separator + NUL needs at most 29 bytes.
    char buffer[32];
    Format_Narrow_Unbounded_Flagged_IY(buffer,"CELL_%d_%d",x,y);
    auto* out=static_cast<String*>(self);
    out->Pointer=nullptr; out->Size=0; out->Capacity=15;
    Assign_String_TA(out,buffer,std::strlen(buffer)); return self;
}
REIMPL_REPLACE(0x1404dc570,leaf::Make_Cell_Name_UB);
// Native implementation in game/io/archive_manager.cpp.
void* Assign_Dword_Vector_UB(void* self,const void* source) {
    auto* p=static_cast<Vector<U32>*>(self); auto* q=static_cast<const Vector<U32>*>(source);
    if(p!=q) {
        auto* first=q->First; const auto bytes=reinterpret_cast<std::uintptr_t>(q->Last)-reinterpret_cast<std::uintptr_t>(first);
        if(p->capacity()<(bytes>>2)) Discard_And_Grow_Dwords_ST(p,bytes>>2);
        auto* dest=p->First; std::memmove(dest,first,bytes); p->Last=dest+(bytes>>2);
    }
    return self;
}
REIMPL_REPLACE(0x1401a4930,leaf::Assign_Dword_Vector_UB);
void Resize_Animation_Flags_UB(void* self,U64 count) {
    auto* p=static_cast<Vector<std::uint8_t>*>(self); auto old=p->size();
    if(count<old) p->Last=p->First+count;
    else if(count>old) {
        if(count>p->capacity()) { Grow_Animation_Flags_TA(p,count); return; }
        auto* last=p->Last;
        for(U64 i=count-old;i;--i,++last) *last=static_cast<std::uint8_t>((*last&0x85)|5);
        p->Last=last;
    }
}
REIMPL_REPLACE(0x140148ba0,leaf::Resize_Animation_Flags_UB);
void Resize_Zero_Words_UB(void* self,U64 count) {
    auto* p=static_cast<Vector<std::uint16_t>*>(self); auto old=p->size();
    if(count<old) p->Last=p->First+count;
    else if(count>old) {
        if(count>p->capacity()) { Grow_Zeroed_Words_SX(p,count); return; }
        auto* last=p->Last; std::memset(last,0,(count-old)*2); p->Last=last+(count-old);
    }
}
REIMPL_REPLACE(0x140170cd0,leaf::Resize_Zero_Words_UB);
void* Assign_Name_Record_UB(void* self,const void* source) {
    auto* p=static_cast<RecordName*>(self); auto* q=static_cast<const RecordName*>(source);
    p->Id=q->Id;
    if(&p->Wide!=&q->Wide) Assign_Wide_Text_TC(&p->Wide,q->Wide.c_str(),q->Wide.Size);
    if(&p->Narrow!=&q->Narrow) Assign_String_TA(&p->Narrow,q->Narrow.c_str(),q->Narrow.Size);
    std::memmove(p->Vector4,q->Vector4,sizeof p->Vector4);
    for(int i=0;i<5;++i) p->Values[i]=q->Values[i]; p->Flag=q->Flag; return self;
}
REIMPL_REPLACE(0x140058330,leaf::Assign_Name_Record_UB);
bool Append_Dynamic_String_UB(void* self,const void* value) {
    static thread_local bool active=false;
    struct Scope{bool& Active;explicit Scope(bool& a):Active(a){if(a)throw std::logic_error("Reentrant string-vector append");a=true;}~Scope(){Active=false;}}scope(active);
    auto* p=static_cast<DynamicVectorClass<std::string>*>(self);auto* text=static_cast<const String*>(value);
    String pending{};pending.Capacity=15;struct Cleanup{String& Value;~Cleanup(){game_stl::Tidy(&Value);}}cleanup{pending};
    Assign_String_TA(&pending,text->c_str(),text->Size);
    I32 index=p->ActiveCount;I32 cap=p->VectorMax;
    if(index<0||cap<0||index>cap)throw std::length_error("Invalid string-vector state");
    if(index==cap){const auto growth=(std::max)(cap/10,10);if(cap>0x7fffffff-growth)throw std::length_error("String vector too long");foundation::set_string_vector_capacity(p,static_cast<U32>(cap+growth),0,1);index=p->ActiveCount;}
    auto* out=reinterpret_cast<String*>(p->Vector+index);std::swap(*out,pending);p->ActiveCount=index+1;
    return true;
}

REIMPL_REPLACE(0x140214940,leaf::Append_Dynamic_String_UB);
void* Assign_Dynamic_Keyed_Text_UB(void* self,const void* source) {
    auto* p=static_cast<DynamicVectorClass<KeyedText>*>(self); auto* q=static_cast<const DynamicVectorClass<KeyedText>*>(source);
    if(p!=q) {
        ::engine::resources::Clear_Campaign_Override_Values(p);
        p->VectorMax=q->VectorMax; p->IsAllocated=q->IsAllocated;
        auto cap=p->VectorMax;
        if(cap) {
            Resize_String_Value_Array_TS(p,cap,0,1);
            for(I32 i=0;i<q->ActiveCount;++i) {
                auto* dest=p->Vector+i; auto* src=q->Vector+i;
                if(dest!=src) Assign_String_TA(&dest->Text,src->Text.c_str(),src->Text.Size);
                dest->Value=src->Value;
            }
            p->ActiveCount=q->ActiveCount;
        }
    }
    return self;
}
REIMPL_REPLACE(0x140478180,leaf::Assign_Dynamic_Keyed_Text_UB);
void Set_Deferred_Callback_UB(I32 index,void* callback) {engine::ai::Set_Task_Event_Name(index,static_cast<const char*>(callback));}

REIMPL_REPLACE(0x140689200,leaf::Set_Deferred_Callback_UB);
void Attach_Refcounted_Child_UB(void* self,void* child) {
    auto* p=static_cast<EventOwner*>(self); auto* q=static_cast<EventOwner*>(child);
    // Signatures from call sites 0x1405f6011,6023,6035,604f,6071: rcx only;
    // the first release also leaves the incoming rdx (child) defined.
    if(q->Parent!=self) {
        if(q->Parent) Slot<void(*)(void*,void*)>(q->Parent,1)(q->Parent,child);
        q->Parent=self;
        if(self) Slot<void(*)(void*)>(self,0)(self);
    }
    void* value=child;
    if(child) Slot<void(*)(void*)>(child,0)(child);
    if(p->Children.Last==p->Children.End) Insert_Reference_SV(&p->Children,p->Children.Last,&value);
    else { *p->Children.Last=child; if(child) Slot<void(*)(void*)>(child,0)(child); ++p->Children.Last; }
    if(child) Slot<void(*)(void*)>(child,1)(child);
}
REIMPL_REPLACE(0x1405f5ff0,leaf::Attach_Refcounted_Child_UB);
void* Uppercase_Thread_String_UB(const void* source) {return foundation::Uppercase_Thread_Text(static_cast<const game_stl::String*>(source));}
REIMPL_REPLACE(0x140200ad0,leaf::Uppercase_Thread_String_UB);
void Send_Network_Byte_String_UB(void* self,std::uint8_t code,const char* text) {
    auto* owner=static_cast<NetworkOwner*>(self); void* sender=net::Primary_Handler_As<void>();
    if(!sender) return;
    auto* packet=static_cast<Packet*>(Acquire_Packet_PO(net::Primary_Packet_Pool(),0)); if(!packet) return;
    // Signature from call site 0x14033980f: rcx only, r8 is vtable scratch.
    Slot<void(*)(void*)>(packet,0)(packet);
    packet->Kind=1;const U32 sequence=owner->Sequence;owner->Sequence=sequence+1;packet->Sequence=sequence;
    net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind4),packet);
    auto* stream=reinterpret_cast<BitStreamClass*>(packet);
    stream->Write_Bits(owner->Id,32);stream->Write_Bits(code,8);stream->Write_CString(text);
    Broadcast_And_Remove_Packet_TC(self,packet,sender);
}
REIMPL_REPLACE(0x1403397c0,leaf::Send_Network_Byte_String_UB);
void Send_Network_Code4_UB(void* self) {
    auto* owner=static_cast<NetworkOwner*>(self); void* sender=net::Primary_Handler_As<void>();
    if(!sender) return;
    auto* packet=static_cast<Packet*>(Acquire_Packet_PO(net::Primary_Packet_Pool(),0));if(!packet) return;
    // Signature from call site 0x14033a41e: rcx only, rdx is vtable scratch.
    Slot<void(*)(void*)>(packet,0)(packet);
    packet->Kind=1;const U32 sequence=owner->Sequence;owner->Sequence=sequence+1;packet->Sequence=sequence;
    net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind4),packet);
    auto* stream=reinterpret_cast<BitStreamClass*>(packet);stream->Write_Bits(owner->Id,32);stream->Write_Bits(4,8);
    Broadcast_And_Remove_Packet_TC(self,packet,sender);
}
REIMPL_REPLACE(0x14033a3e0,leaf::Send_Network_Code4_UB);
} // namespace leaf

namespace {
struct NamedEvent { std::uint8_t Pad00[0x18]; String Name; std::uint8_t Pad38[8]; std::uint8_t Default; };
static_assert(offsetof(NamedEvent,Name)==0x18);
static_assert(offsetof(NamedEvent,Default)==0x40);
struct EventValues { std::uint8_t Pad00[0x20]; std::uint8_t Disabled; std::uint8_t Pad21[7]; Vector<KeyedText> Values; };
static_assert(offsetof(EventValues,Disabled)==0x20);
static_assert(offsetof(EventValues,Values)==0x28);
struct CrcRecord { std::uint8_t Pad00[0x18]; U32 Crc; U32 Priority; };
static_assert(offsetof(CrcRecord,Crc)==0x18);
static_assert(offsetof(CrcRecord,Priority)==0x1c);
struct CrcOwner { std::uint8_t Pad00[0x4c0]; Vector<CrcRecord*> Entries; };
static_assert(offsetof(CrcOwner,Entries)==0x4c0);
struct BitVector { Vector<U32> Words; U64 Count; };
static_assert(offsetof(BitVector,Count)==0x18);
struct BitIterator { U32* Word; U64 Bit; };
static_assert(sizeof(BitIterator)==0x10);
static_assert(offsetof(BitIterator,Word)==0);
static_assert(offsetof(BitIterator,Bit)==8);
BitIterator Bit_Position(BitVector* v,U64 count) {
    const U64 displacement=static_cast<std::int64_t>(count)<0 ? U64{0}-(((~count)>>5)*4+4):(count>>5)*4;
    return {reinterpret_cast<U32*>(reinterpret_cast<std::uintptr_t>(v->Words.First)+displacement),count&31};
}
struct ObjectId { std::uint8_t Pad00[0x50]; U32 Id; };
static_assert(offsetof(ObjectId,Id)==0x50);
struct ListIdNode { ListIdNode* Next; ListIdNode* Prev; U32 Id; };
static_assert(offsetof(ListIdNode,Next)==0);
static_assert(offsetof(ListIdNode,Id)==0x10);
struct NamedListOwner { std::uint8_t Pad00[0x100]; void* Lists; };
static_assert(offsetof(NamedListOwner,Lists)==0x100);
struct NotifyState { std::uint8_t Pad00[0x98]; std::uint8_t Enabled; };
static_assert(offsetof(NotifyState,Enabled)==0x98);
struct NotifyNode { NotifyNode* Prev; NotifyNode* Next; U64 Unknown10; void* ObjectLink; };
static_assert(offsetof(NotifyNode,Next)==8);
static_assert(offsetof(NotifyNode,ObjectLink)==0x18);
struct NotifyOwner { std::uint8_t Pad00[0x20]; NotifyState* State; std::uint8_t Pad28[0x158]; NotifyNode Nodes; };
static_assert(offsetof(NotifyOwner,State)==0x20);
static_assert(offsetof(NotifyOwner,Nodes)==0x180);
struct Context28 { std::uint8_t Pad00[0x28]; void* Object; };
static_assert(offsetof(Context28,Object)==0x28);
struct GoalObject { std::uint8_t Pad00[0x28]; void* Owner; };
static_assert(offsetof(GoalObject,Owner)==0x28);
struct ChildState { std::uint8_t Pad00[0x40]; void* System; void* Value; };
static_assert(offsetof(ChildState,System)==0x40);
static_assert(offsetof(ChildState,Value)==0x48);
struct GoalSystem { std::uint8_t Pad00[0x190]; std::uint8_t State[1]; };
static_assert(offsetof(GoalSystem,State)==0x190);
struct TargetType { std::uint8_t Pad00[0x360]; void* Children; };
static_assert(offsetof(TargetType,Children)==0x360);
struct TargetPath { std::uint8_t Pad00[0x90]; Context28* Context; };
static_assert(offsetof(TargetPath,Context)==0x90);
struct TargetOwner { std::uint8_t Pad00[0x58]; void* Target; std::uint8_t Pad60[0x28]; TargetPath* Path; };
static_assert(offsetof(TargetOwner,Target)==0x58);
static_assert(offsetof(TargetOwner,Path)==0x88);
struct Scrollbar { std::uint8_t Base00[0x98]; U32 Count; std::uint8_t Enabled; std::uint8_t Pad9d[3]; U64 Value; std::uint8_t Flag; std::uint8_t Pada9[7]; U64 Initial[3]; std::uint8_t Textures[3][0x90]; U64 Slots[30]; };
static_assert(offsetof(Scrollbar,Count)==0x98);
static_assert(offsetof(Scrollbar,Enabled)==0x9c);
static_assert(offsetof(Scrollbar,Value)==0xa0);
static_assert(offsetof(Scrollbar,Flag)==0xa8);
static_assert(offsetof(Scrollbar,Initial)==0xb0);
static_assert(offsetof(Scrollbar,Textures)==0xc8);
static_assert(offsetof(Scrollbar,Slots)==0x278);
struct TreeNode { std::uint8_t Pad00[0x48]; std::uint16_t Flags; };
static_assert(offsetof(TreeNode,Flags)==0x48);
struct TreeCull { void* VTable; U64 Count; TreeNode* Root; U64 Unknown18; std::uint8_t Flag20; std::uint8_t Pad21[3]; U32 Value24; U64 Range; std::uint8_t Flag30; };
static_assert(offsetof(TreeCull,Count)==8);
static_assert(offsetof(TreeCull,Root)==0x10);
static_assert(offsetof(TreeCull,Unknown18)==0x18);
static_assert(offsetof(TreeCull,Flag20)==0x20);
static_assert(offsetof(TreeCull,Value24)==0x24);
static_assert(offsetof(TreeCull,Range)==0x28);
static_assert(offsetof(TreeCull,Flag30)==0x30);
struct HashState { std::uint8_t Flag; std::uint8_t Pad01[3]; float Load; game_stl::List List; Vector<U64> Buckets; U64 Mask; U64 MaxIndex; };
static_assert(sizeof(HashState)==0x40);
static_assert(offsetof(HashState,Flag)==0);
static_assert(offsetof(HashState,Load)==4);
static_assert(offsetof(HashState,List)==8);
static_assert(offsetof(HashState,Buckets)==0x18);
static_assert(offsetof(HashState,Mask)==0x30);
static_assert(offsetof(HashState,MaxIndex)==0x38);
struct TravelWeights { HashState Weights; HashState Routes; U32 Id; std::uint8_t Enabled; };
static_assert(offsetof(TravelWeights,Weights)==0);
static_assert(offsetof(TravelWeights,Routes)==0x40);
static_assert(offsetof(TravelWeights,Id)==0x80);
static_assert(offsetof(TravelWeights,Enabled)==0x84);
struct Key4c { std::uint8_t Pad00[0x4c]; U32 Id; };
static_assert(offsetof(Key4c,Id)==0x4c);
void Initialize_Hash(HashState* p,U64 node_bytes) {
    p->Load=0;p->Flag=0;p->List.Head=nullptr;p->List.Size=0;
    auto* node=static_cast<game_stl::ListNode*>(game_stl::Game_New(node_bytes));node->Next=node;node->Prev=node;p->List.Head=node;
    p->Buckets={nullptr,nullptr,nullptr};p->Mask=7;p->MaxIndex=8;p->Load=1.0f;
    leaf::Assign_Qword_Storage_KO(&p->Buckets,16,reinterpret_cast<U64>(node));
}
}
namespace leaf {
U32 Load_Float_Tokens_UB(void*,void* reader,void* output) {
    auto* r=static_cast<ChunkReaderClass*>(reader);auto* v=static_cast<Vector<U32>*>(output);std::uint8_t good=1;
    while(r->Open_Chunk()) {
        if(r->Cur_Chunk_Id()==15) {
            v->Last=v->First;std::uint8_t chunk_good=1;
            while(r->Open_Micro_Chunk()) {
                if(r->Cur_Micro_Chunk_Id()==3) {
                    U32 value;chunk_good=static_cast<std::uint8_t>(chunk_good & static_cast<std::uint8_t>(r->Read(&value,4,nullptr)));
                    if(chunk_good) { if(v->Last==v->End) Insert_Dword_Reallocate_TA(v,v->Last,&value);else *v->Last++=value; }
                }
                r->Close_Micro_Chunk();
            }
            good&=chunk_good;
        } else good=0;
        r->Close_Chunk();
    }
    return good;
}
REIMPL_REPLACE(0x140657a00,leaf::Load_Float_Tokens_UB);
void Resize_Bit_Vector_UB(void* self,U64 count,std::uint8_t value) {
    auto* p=static_cast<BitVector*>(self);const U64 old=p->Count;BitIterator out;
    if(old<count) { auto pos=Bit_Position(p,old);Fill_Bit_Gap_TS(p,&out,&pos,static_cast<std::int64_t>(count-old),&value); }
    else if(count<old) { auto last=Bit_Position(p,old);auto first=Bit_Position(p,count);Erase_Bit_Range_SL(p,&out,&first,&last); }
}
REIMPL_REPLACE(0x14067e0c0,leaf::Resize_Bit_Vector_UB);
void* Find_Highest_Priority_Crc_UB(void* self,const void* name) {
    String text;Copy_String_Construct(&text,name);
    if(text.Size<1024) { char buffer[1024];std::strcpy(buffer,text.c_str());foundation::Uppercase(buffer);Assign_String_TA(&text,buffer,std::strlen(buffer)); }
    const U32 crc=crc32_bytes_Entry(text.c_str(),static_cast<U32>(std::strlen(text.c_str())),0);
    auto* p=static_cast<CrcOwner*>(self);CrcRecord* result=nullptr;U32 priority=0;
    auto* end=p->Entries.Last;
    for(auto* n=p->Entries.First;n!=end;++n) if(*n && (*n)->Crc==crc && (!result||(*n)->Priority>priority)) { result=*n;priority=result->Priority; }
    game_stl::Tidy(&text);return result;
}
REIMPL_REPLACE(0x140356a30,leaf::Find_Highest_Priority_Crc_UB);
void Set_Event_Value_UB(void* self,void* event,U32 value) {
    auto* p=static_cast<EventValues*>(self);auto* e=static_cast<NamedEvent*>(event);if(!e||p->Disabled==1) return;
    auto* end=p->Values.Last;
    for(auto* n=p->Values.First;n!=end;++n) {
        const char* name=Get_Name_CStr(event);const auto size=std::strlen(name);
        if(n->Text.Size==size && std::memcmp(n->Text.c_str(),name,size)==0) { n->Value=value;return; }
    }
    KeyedText local;game_stl::Construct_Empty(&local.Text);const char* name=e->Name.c_str();Assign_String_TA(&local.Text,name,std::strlen(name));local.Value=value;
    if(p->Values.Last==p->Values.End) Insert_Keyed_Text_Reallocate_SQ(&p->Values,p->Values.Last,&local);
    else { auto* out=p->Values.Last;out->Text.Pointer=nullptr;out->Text.Size=0;out->Text.Capacity=0;out->Text=local.Text;game_stl::Construct_Empty(&local.Text);out->Value=local.Value;++p->Values.Last; }
    game_stl::Tidy(&local.Text);
}
REIMPL_REPLACE(0x14037dc10,leaf::Set_Event_Value_UB);
bool Named_List_Contains_Object_UB(void* self,void* owner,void* object) {
    auto* p=static_cast<NamedListOwner*>(owner);if(!p||!object||!p->Lists) return false;
    const U32 id=static_cast<ObjectId*>(object)->Id;const char* name=static_cast<NamedEvent*>(self)->Name.c_str();String text;game_stl::Construct_Empty(&text);Assign_String_TA(&text,name,std::strlen(name));
    // Recovered helper's public API takes std::string, whose binary layout is String.
    auto* found=static_cast<ListIdNode**>(Find_Crc_Keyed_Entry(p->Lists,*reinterpret_cast<const std::string*>(&text)));game_stl::Tidy(&text);
    auto* head=*found;auto* n=head->Next;for(;n!=head;n=n->Next) if(n->Id==id) break;return n!=head;
}
REIMPL_REPLACE(0x14048df60,leaf::Named_List_Contains_Object_UB);
void Notify_Enabled_Objects_UB(void* self) {
    auto* p=static_cast<NotifyOwner*>(self);if(!p->State||!p->State->Enabled) return;
    auto* head=&p->Nodes;
    for(auto* n=head->Next;n!=head;n=n->Next) Notify_Behavior22_SY(n->ObjectLink ? static_cast<std::uint8_t*>(n->ObjectLink)-0x18:nullptr);
}
REIMPL_REPLACE(0x1402b6f10,leaf::Notify_Enabled_Objects_UB);
void* Get_Target_Child_Value_UB(void* self) {
    auto* p=static_cast<TargetOwner*>(self);
    if(p->Path) return static_cast<ChildState*>(p->Path->Context->Object)->Value;
    auto* type=reinterpret_cast<TargetType*>(tiny::Get_Qword_Field<0x28>(p->Target));void* children=type->Children;
    void* player=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 0x1405f6ff3: rcx defined; eax consumed.
    const I32 id=Slot<I32(*)(void*)>(player,28)(player);
    return static_cast<ChildState*>(Find_Current_Global_Child_ST(children,id))->Value;
}
REIMPL_REPLACE(0x1405f6fb0,leaf::Get_Target_Child_Value_UB);
void Clear_Galactic_Goals_UB(void* self) {
    auto* p=static_cast<Context28*>(self);void* owner=Find_Global_Child_SF(p->Object);
    void* player=leaf_c::Item_After_Match(reinterpret_cast<leaf_c::PointerArrayOwner*>(engine::modes::Manager_Field<void,0x0>()),owner);
    // Signature from call site 0x1406b888c: rcx only; rdx is the vtable scratch; eax consumed.
    if(player && Slot<I32(*)(void*)>(player,28)(player)==0) {
        auto* object=static_cast<GoalObject*>(p->Object);auto* child=static_cast<ChildState*>(Find_Current_Global_Child_ST(object->Owner,0));
        if(child&&child->System) reimpl::original<void(*)(void*)>(0x140614a70)(static_cast<GoalSystem*>(child->System)->State);
    }
    ::leaf_dt::GalacticGoalSystemClass_Clear_Subobjects_190_38_D8(self);
}
REIMPL_REPLACE(0x1406b8860,leaf::Clear_Galactic_Goals_UB);
void* Construct_Vertical_Scrollbar_UB(void* self) {return engine::ui::Construct_Vertical_Scrollbar(self);}
REIMPL_REPLACE(0x1401ebd30,leaf::Construct_Vertical_Scrollbar_UB);
void* Construct_Tree_Cull_UB(void* self) {return engine::graphics::Construct_Cull_Tree(self);}
void* Create_Travel_Weights_UB(void* source,std::uint8_t enabled) {
    if(!source) return nullptr;auto* p=static_cast<TravelWeights*>(game_stl::Game_New(0x88));
    if(p) { Initialize_Hash(&p->Weights,0x18);Initialize_Hash(&p->Routes,0x20);p->Enabled=1; }
    p->Id=static_cast<Key4c*>(source)->Id;p->Enabled=enabled;Rebuild_Planet_Travel_Weights_TT(p);return p;
}
REIMPL_REPLACE(0x1406625e0,leaf::Create_Travel_Weights_UB);
}

namespace {
struct MaskFilter { std::uint8_t Pad00[0x14]; U32 Mask; };
static_assert(offsetof(MaskFilter,Mask)==0x14);
struct FactionType { std::uint8_t Pad00[0x1688]; U32 Faction; };
static_assert(offsetof(FactionType,Faction)==0x1688);
struct TypedObject { std::uint8_t Pad00[0x298]; FactionType* Type; };
static_assert(offsetof(TypedObject,Type)==0x298);
struct PathPoint { float X,Y,Z; std::uint8_t Pad0c[0x20]; };
static_assert(sizeof(PathPoint)==0x2c);
static_assert(offsetof(PathPoint,X)==0);
static_assert(offsetof(PathPoint,Y)==4);
struct PathCornerOwner { std::uint8_t Pad00[0x5c]; float Width; std::uint8_t Pad60[0x38]; PathPoint* Points; };
static_assert(offsetof(PathCornerOwner,Width)==0x5c);
static_assert(offsetof(PathCornerOwner,Points)==0x98);
struct MoveOrder { std::uint8_t Pad00[0x48]; void* Context; Vector<U32> Ids; U32 Point[3]; U32 Deadline; U32 Unknown78; float Radius; U32 Key; };
static_assert(offsetof(MoveOrder,Context)==0x48);
static_assert(offsetof(MoveOrder,Ids)==0x50);
static_assert(offsetof(MoveOrder,Point)==0x68);
static_assert(offsetof(MoveOrder,Deadline)==0x74);
static_assert(offsetof(MoveOrder,Radius)==0x7c);
static_assert(offsetof(MoveOrder,Key)==0x80);
struct WeightEntry { void* Key; double Value; std::uint8_t Flag; std::uint8_t Pad11[7]; };
static_assert(sizeof(WeightEntry)==0x18);
static_assert(offsetof(WeightEntry,Key)==0);
static_assert(offsetof(WeightEntry,Value)==8);
static_assert(offsetof(WeightEntry,Flag)==0x10);
struct WeightPair { U32 Index; float Weight; };
static_assert(sizeof(WeightPair)==8);
static_assert(offsetof(WeightPair,Index)==0);
static_assert(offsetof(WeightPair,Weight)==4);
struct WeightObject { std::uint8_t Pad00[0x50]; void* Owner; std::uint8_t Pad58[0x144]; I32 Key; std::uint8_t NoFlag,Flag; };
static_assert(offsetof(WeightObject,Owner)==0x50);
static_assert(offsetof(WeightObject,Key)==0x19c);
static_assert(offsetof(WeightObject,NoFlag)==0x1a0);
static_assert(offsetof(WeightObject,Flag)==0x1a1);
struct WeightOutput { std::uint8_t Pad00[0x90]; std::uint8_t Flag,NoFlag; std::uint8_t Pad92[6]; Vector<WeightPair> Weights; };
static_assert(offsetof(WeightOutput,Flag)==0x90);
static_assert(offsetof(WeightOutput,NoFlag)==0x91);
static_assert(offsetof(WeightOutput,Weights)==0x98);
struct HashNode64 { HashNode64* Next; HashNode64* Prev; U64 Key; I32 Index; };
static_assert(offsetof(HashNode64,Next)==0);
static_assert(offsetof(HashNode64,Prev)==8);
static_assert(offsetof(HashNode64,Key)==0x10);
static_assert(offsetof(HashNode64,Index)==0x18);
struct HashBucket64 { HashNode64* First; HashNode64* Last; };
static_assert(sizeof(HashBucket64)==0x10);
struct HashOwner64 { std::uint8_t Pad00[0x58]; Vector<std::uint8_t> Records; std::uint8_t Pad70[8]; HashNode64* Head; U64 Count; HashBucket64* Buckets; std::uint8_t Pad90[0x10]; U64 Mask; };
static_assert(offsetof(HashOwner64,Records)==0x58);
static_assert(offsetof(HashOwner64,Head)==0x78);
static_assert(offsetof(HashOwner64,Buckets)==0x88);
static_assert(offsetof(HashOwner64,Mask)==0xa0);
U32 Integer_Hash(U32 key) { U32 seed=(key^0xdeadbeef)&0x7fffffff;U32 result=(seed%0x1f31d)*0x41a7-(seed/0x1f31d)*0xb14;if(static_cast<I32>(result)<0) result+=0x7fffffff;return result; }
struct HashNode32 { HashNode32* Next; HashNode32* Prev; I32 Key; U32 Pad14; void* Value; };
static_assert(offsetof(HashNode32,Next)==0);
static_assert(offsetof(HashNode32,Prev)==8);
static_assert(offsetof(HashNode32,Key)==0x10);
static_assert(offsetof(HashNode32,Value)==0x18);
struct HashBucket32 { HashNode32* First; HashNode32* Last; };
static_assert(sizeof(HashBucket32)==0x10);
struct HashGlobal32 { HashNode32* Head; U64 Count; HashBucket32* Buckets; std::uint8_t Pad18[0x10]; U64 Mask; };
static_assert(offsetof(HashGlobal32,Head)==0);
static_assert(offsetof(HashGlobal32,Buckets)==0x10);
static_assert(offsetof(HashGlobal32,Mask)==0x28);
}
namespace leaf {
bool Match_Faction_Mask_UB(void* self,U32* result,void* object) {
    auto* p=static_cast<MaskFilter*>(self);U32 flags=1;
    if(object) {
        U32 id=static_cast<TypedObject*>(object)->Type->Faction;void* movement_instance=foundation::Get_Movement_Class_Manager();auto** manager=&movement_instance;
        flags=Find_I32_Value_By_Key_JL(*manager,id);
    }
    if(auto* trace=engine::application::barrage_move_trace;trace && trace->cell==self){
        trace->flags=flags;trace->required=p->Mask;
    }
    if((flags&p->Mask)==p->Mask) { *result=1;return true; }return false;
}
REIMPL_REPLACE(0x14038e390,leaf::Match_Faction_Mask_UB);
void Emit_Offset_Path_Corner_UB(void* self,std::int32_t index) {engine::graphics::Emit_Spline_Path_Corner(self,index);}
REIMPL_REPLACE(0x14015a650,leaf::Emit_Offset_Path_Corner_UB);
void Initialize_Move_Order_UB(void* self,void* target,const void* ids,const U32* point,float duration,void* context,U32 key) {
    Set_Ref_Field_28(self,target);auto* p=static_cast<MoveOrder*>(self);p->Context=context;p->Key=key;p->Radius=0;
    Assign_Dword_Vector_UB(&p->Ids,ids);p->Point[0]=point[0];p->Point[1]=point[1];p->Point[2]=point[2];p->Point[2]=0;
    if(duration!=1e18f) p->Deadline=static_cast<U32>(_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>())*duration)))+*engine::simulation::Synchronizer_Field<U32,0x0>();
    if(Any_Unrelated_Object_In_Radius_KL(*engine::modes::Manager_Field<void*,0x38>(),p->Key,reinterpret_cast<const float*>(p->Point))) p->Radius=1000.0f;
}
REIMPL_REPLACE(0x1407235c0,leaf::Initialize_Move_Order_UB);
void Accumulate_Weighted_Objects_UB(void*,void* object,void* key,void* entries,void* output) {
    auto* p=static_cast<WeightObject*>(object);auto* v=static_cast<Vector<WeightEntry>*>(entries);auto* out=static_cast<WeightOutput*>(output);
    for(U32 i=0;i<v->size();++i) {
        auto* n=v->First+i;
        if(!n->Key||n->Value<=0.0) continue; // COMISD 0,value; JAE: unordered proceeds.
        float weight=static_cast<float>(Average_Effect_Values_LA(key,p->Owner,reinterpret_cast<U64>(n->Key)));
        if(p->Key!=-1) weight*=static_cast<float>(Nested_Type_Weight_KT(key,p->Key));
        if(weight>0) {
            p->Flag|=v->First[i].Flag;p->NoFlag|=v->First[i].Flag==0;out->Flag|=v->First[i].Flag;out->NoFlag|=v->First[i].Flag==0;
            WeightPair value{i,weight};if(out->Weights.Last==out->Weights.End) Insert_Qword_SU(&out->Weights,out->Weights.Last,&value);else *out->Weights.Last++=value;
        }
    }
}
REIMPL_REPLACE(0x14072b240,leaf::Accumulate_Weighted_Objects_UB);
void* Get_Key_Vector_UB(void* self,U64 key) {
    auto* p=static_cast<HashOwner64*>(self);auto& bucket=p->Buckets[Integer_Hash(static_cast<U32>(key))&p->Mask];auto* node=bucket.Last;
    if(node!=p->Head) {
        while(key<node->Key) {if(node==bucket.First) goto fallback;node=node->Prev;}
        if(key<=node->Key) {if(!node) node=p->Head;if(node!=p->Head)return p->Records.First+static_cast<std::int64_t>(node->Index)*0x18;}
    }
fallback:
    // A missing group represents the sender alone. Callers keep the vector
    // address and may resize it when handling the removal signal.
    struct Fallback {
        Vector<U64> Keys{};
        ~Fallback(){if(Keys.First)game_stl::Free_Storage(&Keys);}
    };
    static Fallback fallback;
    auto& keys=fallback.Keys;
    keys.Last=keys.First;
    if(keys.Last==keys.End) Insert_Qword_Vector_TB(&keys,keys.Last,&key);
    else *keys.Last++=key;
    return &keys;
}
REIMPL_REPLACE(0x1403bee10,leaf::Get_Key_Vector_UB);
void Process_Add_Breakpoint_UB(void*,void*,void* input) {
    auto* stream=static_cast<BitStreamClass*>(input);const U32 script=stream->Read_Bits(32);const U32 thread=stream->Read_Bits(32);
    String name;game_stl::Construct_Empty(&name);stream->Read_String(*reinterpret_cast<std::string*>(&name));const U32 line=stream->Read_Bits(32);
    String condition;game_stl::Construct_Empty(&condition);stream->Read_String(*reinterpret_cast<std::string*>(&condition));
    Debug_Printf("LuaNetworkDebuggerClass::Process_Add_Breakpoint_Request -- Script ID: %d, Thread ID: %d, Name: %s, Line: %d, Condition: %s\012",script,thread,name.c_str(),line,condition.c_str());
    auto* map=engine::lua::Instance_Registry_Field<HashGlobal32,0x8>();auto& bucket=map->Buckets[Integer_Hash(script)&map->Mask];auto* n=bucket.Last;void* target=nullptr;
    if(n!=map->Head) {while(n->Key>static_cast<I32>(script)){if(n==bucket.First)goto missing;n=n->Prev;}if(n->Key>=static_cast<I32>(script)&&n!=map->Head)target=n->Value;}
missing:
    Queue_Lua_Command_TU(target,static_cast<I32>(thread),&name,line,&condition);game_stl::Tidy(&condition);game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x14024d860,leaf::Process_Add_Breakpoint_UB);

}

namespace {
struct PathRecord52 { std::uint8_t Data[0x34]; };
static_assert(sizeof(PathRecord52)==0x34);
struct PathAssignment { Vector<PathRecord52> Points; Vector<U32> Indices; U32 Values[5]; std::uint8_t Flag; };
static_assert(offsetof(PathAssignment,Points)==0);
static_assert(offsetof(PathAssignment,Indices)==0x18);
static_assert(offsetof(PathAssignment,Values)==0x30);
static_assert(offsetof(PathAssignment,Flag)==0x44);
struct RenderBuffer { void* Buffer; U32 Unknown08; U32 Start; U32 Count; U32 Unknown14; U32 FVF; };
static_assert(offsetof(RenderBuffer,Buffer)==0);
static_assert(offsetof(RenderBuffer,Start)==0xc);
static_assert(offsetof(RenderBuffer,Count)==0x10);
static_assert(offsetof(RenderBuffer,FVF)==0x18);
struct Count10 { std::uint8_t Pad00[0x10]; I32 Count; };
static_assert(offsetof(Count10,Count)==0x10);
struct EventContext { std::uint8_t Pad00[0x10]; void* Object; };
static_assert(offsetof(EventContext,Object)==0x10);
struct EventObject { std::uint8_t Pad00[0x58]; I32 Id; std::uint8_t Pad5c[0x23c]; void* Type; };
static_assert(offsetof(EventObject,Id)==0x58);
static_assert(offsetof(EventObject,Type)==0x298);
struct ActionOwner { std::uint8_t Pad00[0x348]; std::uint8_t Settings[0x40]; };
static_assert(offsetof(ActionOwner,Settings)==0x348);
struct NodeValue { std::uint8_t Pad00[0x18]; void* Value; };
static_assert(offsetof(NodeValue,Value)==0x18);
struct ReferencePair { void* Object; void* Reference; };
static_assert(sizeof(ReferencePair)==0x10);
static_assert(offsetof(ReferencePair,Object)==0);
static_assert(offsetof(ReferencePair,Reference)==8);
struct ShipNames { void* VTable; HashState Hash; Vector<ReferencePair> Names; std::uint8_t Loaded; };
static_assert(offsetof(ShipNames,Hash)==8);
static_assert(offsetof(ShipNames,Names)==0x48);
static_assert(offsetof(ShipNames,Loaded)==0x60);
struct NameList { void* VTable; U32 RefCount; U32 Pad0c; String Name; Vector<void*> Names; void* Owner; };
static_assert(sizeof(NameList)==0x50);
static_assert(offsetof(NameList,RefCount)==8);
static_assert(offsetof(NameList,Name)==0x10);
static_assert(offsetof(NameList,Names)==0x30);
static_assert(offsetof(NameList,Owner)==0x48);
struct DrawGroup { void* VTable; float Uniform; U32 Pad0c; DynamicVectorClass<void*> Groups[6]; ChildState* Camera; };
static_assert(offsetof(DrawGroup,Uniform)==8);
static_assert(offsetof(DrawGroup,Groups)==0x10);
static_assert(offsetof(DrawGroup,Camera)==0xa0);
}
namespace leaf {
void* Assign_Path_Records_UB(void* self,const void* source) {
    auto* p=static_cast<PathAssignment*>(self);auto* q=static_cast<const PathAssignment*>(source);
    // 0x14040aa20 ignores the uninitialized home byte loaded into r9 at 0x14040dbda.
    if(p!=q) Assign_Tooltip_Vector_SY(&p->Points,q->Points.First,q->Points.Last);
    Assign_Dword_Vector_UB(&p->Indices,&q->Indices);for(int i=0;i<5;++i)p->Values[i]=q->Values[i];p->Flag=q->Flag;return self;
}
REIMPL_REPLACE(0x14040dbc0,leaf::Assign_Path_Records_UB);
void* Insert_Wide_Character_UB(void* self,void* result,const wchar_t* position,std::uint16_t value) {
    auto* p=static_cast<WString*>(self);const U64 index=static_cast<U64>((reinterpret_cast<std::intptr_t>(position)-reinterpret_cast<std::intptr_t>(p->c_str()))>>1);
    if(index>p->Size) { reimpl::original<void(*)()>(0x1400501e0)();__assume(0); }
    const U64 old=p->Size;
    if(p->Capacity-old<1) Grow_Wide_Insert_Fill_SV(p,1,0,index,1,value);
    else {p->Size=old+1;auto* at=const_cast<wchar_t*>(p->c_str())+index;std::memmove(at+1,at,(old-index)*2+2);*at=static_cast<wchar_t>(value);}
    *static_cast<const wchar_t**>(result)=p->c_str()+index;return result;
}
REIMPL_REPLACE(0x14007f7a0,leaf::Insert_Wide_Character_UB);
U64 Query_Event_State_UB(void* self,void* event) {
    if(!event)return ~U64{0};auto* p=static_cast<EventContext*>(self);auto* e=static_cast<NamedEvent*>(event);auto* object=static_cast<EventObject*>(p->Object);
    auto* context=::players::Native_Index_Lookup<void*(*)(void*,I32)>()(::players::Primary_Field<void>(),object->Id);
    if(context) {
        std::uint8_t flag = 0;
        const char* text = e->Name.c_str();
        const auto length = std::strlen(text);
        bool found;
        if (length == e->Name.Size) {
            found = Find_Record_Flag2C_HZ(context, object->Type, &e->Name, &flag);
        } else {
            // Preserve the original C-string lookup for embedded NULs.
            String name;
            game_stl::Construct_Empty(&name);
            Assign_String_TA(&name, text, length);
            found = Find_Record_Flag2C_HZ(context, object->Type, &name, &flag);
            game_stl::Tidy(&name);
        }
        if (found) return flag == 1 ? 0 : 1;
    }
    return e->Default==1?1:0;
}
REIMPL_REPLACE(0x14037be10,leaf::Query_Event_State_UB);
U32 Draw_Buffer_With_State_UB(I32 topology,U32 effect,U32 pass_r8,I32 pass_r9) {
    Set_Render_Mode_OC(reinterpret_cast<void*>(static_cast<std::uintptr_t>(static_cast<U32>(topology))),effect,static_cast<I32>(pass_r8),pass_r9);
    auto saved=static_cast<std::uint8_t(*)()>(&::engine::graphics::Fog_Enable)();Set_Render_State_28_SE(0);Set_Render_State_MS(0x89,1);
    auto* buffer=*engine::graphics::Primitive_Buffer_Field<RenderBuffer*,0x50>();
    // Signature from call site 0x14017ffac: rcx only; rdx is vtable scratch, return ignored.
    engine::graphics::Unlock_Dynamic_Vertex_Buffer(buffer);
    U32 result;
    if((*engine::graphics::Primitive_Buffer_Field<Count10*,0x60>())->Count>0) {
        engine::graphics::Unlock_Dynamic_Index_Buffer(*engine::graphics::Primitive_Buffer_Field<void*,0x60>());
        result=Draw_Buffer_Range_SX(*engine::graphics::Primitive_Buffer_Field<void*,0x50>(),topology,*engine::graphics::Primitive_Buffer_Field<void*,0x60>(),1);
    } else if(topology==4) {
        topology=0;buffer=*engine::graphics::Primitive_Buffer_Field<RenderBuffer*,0x50>();const I32 count=(static_cast<I32>(buffer->Count)>>2)*2;
        Set_Cached_Indices_LY(*engine::graphics::Postprocess_Field<void*,engine::graphics::Postprocess_Slot::Indices>());Set_Global_FVF_RX(buffer->FVF);Set_Stream_Source_MS(0,buffer->Buffer,0,0x24);
        Draw_Indexed_Primitive_NA(engine::graphics::Primitive_Types[0],static_cast<I32>(buffer->Start),0,buffer->Count,0,static_cast<U32>(count));result=1;buffer->Start+=buffer->Count;buffer->Count=0;
    } else result=Draw_Buffer_36_CT(*engine::graphics::Primitive_Buffer_Field<void*,0x50>(),topology,1);
    Select_Primitive_Effect_PU(reinterpret_cast<void*>(static_cast<std::uintptr_t>(static_cast<U32>(topology))),effect);Set_Render_State_28_SE(saved);return result;
}
REIMPL_REPLACE(0x14017ff60,leaf::Draw_Buffer_With_State_UB);

U32 Load_Action_Set_Map_UB(void* self,void* input,std::uint8_t bypass) {
    if(bypass)return true;auto* p=static_cast<ActionOwner*>(self);auto* r=static_cast<ChunkReaderClass*>(input);std::uint8_t good=1;
    while(r->Open_Chunk()) {
        if(r->Cur_Chunk_Id()==0) {
            U32 key=0;
            while(r->Open_Chunk()) {
                const auto kind=r->Cur_Chunk_Id();
                if(kind==1) {while(r->Open_Micro_Chunk()){if(r->Cur_Micro_Chunk_Id()==0)r->Read(&key,4,nullptr);else good=0;r->Close_Micro_Chunk();}}
                else if(kind==2) {
                    std::uint8_t cursor[16];auto* found=static_cast<NodeValue**>(Insert_Signed_Zero_QP(p->Settings,cursor,&key));void* setting=(*found)->Value;
                    if(!setting){void* storage=game_stl::Game_New(0x2f8);setting=storage?Construct_Action_Settings_SY(storage):nullptr;}
                    Load_Action_Settings_TW(setting,r);std::uint8_t second[16];found=static_cast<NodeValue**>(Insert_Signed_Zero_QP(p->Settings,second,&key));(*found)->Value=setting;
                }else good=0;
                r->Close_Chunk();
            }
        }else good=0;
        good=static_cast<std::uint8_t>(good&static_cast<std::uint8_t>(r->Close_Chunk()));
    }return good!=0;
}
REIMPL_REPLACE(0x1403b9ed0,leaf::Load_Action_Set_Map_UB);
void* Construct_Ship_Name_Manager_UB(void* self) {
    return ::players::ship_names::Construct(self);
}
REIMPL_REPLACE(0x1404e59a0,leaf::Construct_Ship_Name_Manager_UB);
U32 Load_Ship_Name_Manager_UB(void* self,void* input) {
    auto* merge_callback=reinterpret_cast<void*>(&leaf::Merge_Pending_References_QS);
    auto* p=static_cast<ShipNames*>(self);auto* r=static_cast<ChunkReaderClass*>(input);I32 size=0;U64 index=0;std::uint8_t good=1;Clear_Resource_Hash_NT(&p->Hash);
    foundation::enqueue_completion_callback(merge_callback,self);
    while(r->Open_Chunk()) {
        const auto kind=r->Cur_Chunk_Id();
        if(kind==6) {
            while(r->Open_Micro_Chunk()) {
                const auto micro=r->Cur_Micro_Chunk_Id();
                if(micro==7) {auto* base=p->Names.First;I32 id=-1;good=static_cast<std::uint8_t>(good&static_cast<std::uint8_t>(r->Read(&id,4,nullptr)));void* object=id?Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),static_cast<U32>(id)):nullptr;base[index].Object=object;}
                else if(micro==9) {
                    auto* pair=p->Names.First+index;
                    // Signature from call site 0x1404e66cd: rcx only, return ignored.
                    if(pair->Reference){Slot<void(*)(void*)>(pair->Reference,1)(pair->Reference);pair->Reference=nullptr;}
                    auto loaded=static_cast<std::uint8_t>(r->Read(&pair->Reference,8,nullptr));
                    if(pair->Reference)Add_Unique_Reference_Notification_BV(reinterpret_cast<U64>(&pair->Reference),0x10,reinterpret_cast<U64>(pair->Reference),0,0);
                    good=static_cast<std::uint8_t>(good&(loaded&1));++index;
                }else if(micro==10) {
                    r->Read(&size,4,nullptr);const U64 count=static_cast<U64>(static_cast<std::int64_t>(size));const U64 old=p->Names.size();
                    if(count<old){auto* end=p->Names.Last;auto* first=p->Names.First+count;for(auto* pair=first;pair!=end;++pair)if(pair->Reference)Slot<void(*)(void*)>(pair->Reference,1)(pair->Reference);p->Names.Last=first;}
                    else if(count>old){if(p->Names.capacity()<count)Grow_Reference_Pairs_SK(&p->Names,count);else{auto* end=p->Names.Last;for(U64 i=count-old;i;--i,++end){end->Object=nullptr;end->Reference=nullptr;}p->Names.Last=end;}}
                }
                r->Close_Micro_Chunk();
            }
        }else if(kind==8) {
            auto* list=new ::players::ship_names::Name_List;
            good=static_cast<std::uint8_t>(good&static_cast<std::uint8_t>(Load_Story_Text_TV(list,r)));
        }
        r->Close_Chunk();
    }return good;
}
REIMPL_REPLACE(0x1404e64e0,leaf::Load_Ship_Name_Manager_UB);
}

namespace {
#pragma pack(push,1)
struct Editbox {
    std::uint8_t Pad000[0x98];
    WString Label;
    U64 ValueB8;
    U32 ValueC0;
    float ColorA[4];
    float ColorB[4];
    std::uint16_t FlagsE4;
    std::uint8_t Pad0e6[0x2];
    U64 Scale;
    WString Text;
    std::uint8_t Pad110[0x4];
    U32 Cursor;
    std::uint8_t Selected;
    std::uint8_t Pad119[0x3];
    U32 SelectionEnd;
    U32 Limit;
    std::uint8_t Pad124[0x4];
    U32 Color;
    std::uint8_t Flag12c;
    std::uint8_t Pad12d[0x3];
    U64 Selection;
    std::uint8_t Flag138;
    std::uint8_t Pad139[0x7];
    WString Composition;
    Vector<void*> Segments;
    std::uint8_t Style[0xc8];
    std::uint8_t Primitive[0x40];
    U64 Value280;
    U32 Value288;
};
#pragma pack(pop)
static_assert(offsetof(Editbox,Label)==0x98);
static_assert(offsetof(Editbox,ValueB8)==0xb8);
static_assert(offsetof(Editbox,ValueC0)==0xc0);
static_assert(offsetof(Editbox,ColorA)==0xc4);
static_assert(offsetof(Editbox,ColorB)==0xd4);
static_assert(offsetof(Editbox,FlagsE4)==0xe4);
static_assert(offsetof(Editbox,Scale)==0xe8);
static_assert(offsetof(Editbox,Text)==0xf0);
static_assert(offsetof(Editbox,Cursor)==0x114);
static_assert(offsetof(Editbox,Selected)==0x118);
static_assert(offsetof(Editbox,SelectionEnd)==0x11c);
static_assert(offsetof(Editbox,Limit)==0x120);
static_assert(offsetof(Editbox,Color)==0x128);
static_assert(offsetof(Editbox,Flag12c)==0x12c);
static_assert(offsetof(Editbox,Selection)==0x130);
static_assert(offsetof(Editbox,Flag138)==0x138);
static_assert(offsetof(Editbox,Composition)==0x140);
static_assert(offsetof(Editbox,Segments)==0x160);
static_assert(offsetof(Editbox,Style)==0x178);
static_assert(offsetof(Editbox,Primitive)==0x240);
static_assert(offsetof(Editbox,Value280)==0x280);
static_assert(offsetof(Editbox,Value288)==0x288);
#pragma pack(push,1)
struct ProfileSource {
    std::uint8_t Pad000[0x20];
    WString Name;
    WString Password;
    std::uint8_t Pad060[0x30];
    U32 Color;
    U32 Faction;
    U32 Team;
    std::uint8_t Pad09c[0x4];
    U32 State;
    std::uint8_t Pad0a4[0x14];
    U32 Id;
    std::uint8_t Pad0bc[0xa];
    std::uint8_t Flag;
    std::uint8_t Pad0c7[0x41];
    U32 Value108;
    U32 Value10c;
};
#pragma pack(pop)
static_assert(offsetof(ProfileSource,Name)==0x20);
static_assert(offsetof(ProfileSource,Password)==0x40);
static_assert(offsetof(ProfileSource,Color)==0x90);
static_assert(offsetof(ProfileSource,Faction)==0x94);
static_assert(offsetof(ProfileSource,Team)==0x98);
static_assert(offsetof(ProfileSource,State)==0xa0);
static_assert(offsetof(ProfileSource,Id)==0xb8);
static_assert(offsetof(ProfileSource,Flag)==0xc6);
static_assert(offsetof(ProfileSource,Value108)==0x108);
static_assert(offsetof(ProfileSource,Value10c)==0x10c);
#pragma pack(push,1)
struct ProfileDestination {
    std::uint8_t Pad000[0x20];
    U32 Color;
    U32 Faction;
    U32 Team;
    U32 State;
    U32 Id;
    std::uint8_t Pad034[0x4];
    WString Name;
    WString Password;
    std::uint8_t Pad078[0x40];
    U32 ValueB8;
    U32 ValueBc;
    std::uint8_t Pad0c0[0x91];
    std::uint8_t Flag;
};
#pragma pack(pop)
static_assert(offsetof(ProfileDestination,Color)==0x20);
static_assert(offsetof(ProfileDestination,Faction)==0x24);
static_assert(offsetof(ProfileDestination,Team)==0x28);
static_assert(offsetof(ProfileDestination,State)==0x2c);
static_assert(offsetof(ProfileDestination,Id)==0x30);
static_assert(offsetof(ProfileDestination,Name)==0x38);
static_assert(offsetof(ProfileDestination,Password)==0x58);
static_assert(offsetof(ProfileDestination,ValueB8)==0xb8);
static_assert(offsetof(ProfileDestination,ValueBc)==0xbc);
static_assert(offsetof(ProfileDestination,Flag)==0x151);

struct ShadowList { void* VTable; NotifyNode Sentinel; std::uint8_t Unknown28[0x20]; };
static_assert(offsetof(ShadowList,Sentinel)==8);
static_assert(sizeof(ShadowList)==0x48);
struct TerrainShadow { std::uint8_t Pad00[0x20]; ShadowList List; Vector<void*> Blobs; };
static_assert(sizeof(TerrainShadow)==0x80);
static_assert(offsetof(TerrainShadow,List)==0x20);
static_assert(offsetof(TerrainShadow,Blobs)==0x68);
struct PointerRecord { U32 Crc; U32 Pad04; String Texture; U64 Hotspot; DynamicVectorClass<void*> Textures; I32 Index; I32 Growth; };
static_assert(sizeof(PointerRecord)==0x50);
static_assert(offsetof(PointerRecord,Crc)==0);
static_assert(offsetof(PointerRecord,Texture)==8);
static_assert(offsetof(PointerRecord,Hotspot)==0x28);
static_assert(offsetof(PointerRecord,Textures)==0x30);
static_assert(offsetof(PointerRecord,Index)==0x48);
static_assert(offsetof(PointerRecord,Growth)==0x4c);
struct PointerManager { std::uint8_t Active; std::uint8_t Pad01[7]; void* Window; PointerRecord Pointers[53]; U32 Value10a0; U32 Pad10a4; U32 Value10a8; U32 Pad10ac; U64 Position; U32 Enabled; std::uint16_t Flags; std::uint8_t Flag10be; std::uint8_t Pad10bf; I32 Selected; };
static_assert(offsetof(PointerManager,Active)==0);
static_assert(offsetof(PointerManager,Window)==8);
static_assert(offsetof(PointerManager,Pointers)==0x10);
static_assert(offsetof(PointerManager,Value10a0)==0x10a0);
static_assert(offsetof(PointerManager,Value10a8)==0x10a8);
static_assert(offsetof(PointerManager,Position)==0x10b0);
static_assert(offsetof(PointerManager,Enabled)==0x10b8);
static_assert(offsetof(PointerManager,Flags)==0x10bc);
static_assert(offsetof(PointerManager,Flag10be)==0x10be);
static_assert(offsetof(PointerManager,Selected)==0x10c0);
}
namespace leaf {
void* Construct_Editbox_UB(void* self) {return engine::ui::Construct_Editbox(self);}
REIMPL_REPLACE(0x1401e4040,leaf::Construct_Editbox_UB);
void Copy_Local_Profile_UB(void* self) {
    auto* p=static_cast<ProfileDestination*>(self);auto* q=static_cast<ProfileSource*>(Get_Local_Player_Locked_BQ(self));if(!q)return;
    if(&p->Name!=&q->Name)Assign_Wide_Text_TC(&p->Name,q->Name.c_str(),q->Name.Size);if(&p->Password!=&q->Password)Assign_Wide_Text_TC(&p->Password,q->Password.c_str(),q->Password.Size);
    p->Id=q->Id;p->State=q->State;p->Color=q->Color;p->Faction=q->Faction;p->Team=q->Team;p->ValueB8=q->Value108;p->ValueBc=q->Value10c;p->Flag=q->Flag;
}
REIMPL_REPLACE(0x14033a4b0,leaf::Copy_Local_Profile_UB);
void* Delete_Terrain_Shadow_UB(void* self,U32 flags) {
    if(!(flags&2)){Destroy_Shadow_List_TD(self);if(flags&1)game_stl::Game_Delete(self,0x80);return self;}
    auto* first=static_cast<TerrainShadow*>(self);auto* count=reinterpret_cast<U64*>(first)-1;auto* end=first+*count;
    while(end!=first){auto* p=--end;if(p->Blobs.First){game_stl::Deallocate_Bytes(p->Blobs.First,static_cast<U64>(reinterpret_cast<std::uintptr_t>(p->Blobs.End)-reinterpret_cast<std::uintptr_t>(p->Blobs.First))&~U64{7});p->Blobs={nullptr,nullptr,nullptr};}
        reimpl::use_original_vtable(&p->List,0x140818ef0);void* out;while(p->List.Sentinel.Next!=&p->List.Sentinel)Take_First_Membership(&p->List,&out);Set_Generic_Multi_Linked_List_Vtable_RW(&p->List);
    }
    if(flags&1)reimpl::call<void>(0x140769ca4,count,*count*0x80+8);return count;
}
REIMPL_REPLACE(0x140138a30,leaf::Delete_Terrain_Shadow_UB);
void* Construct_Pointer_Manager_UB(void* self) {
    return engine::input::Construct_Cursor_Manager(self);
}
REIMPL_REPLACE(0x140262010,leaf::Construct_Pointer_Manager_UB);
}

namespace {
struct QuadWords { U32 Words[4]; };
#pragma pack(push,1)
struct ConfigurationRecord {
    String Name;
    String Description;
    String Category;
    U32 Value60;
    U32 Value64;
    U32 Value68;
    U32 Value6C;
    U32 Value70;
    U32 Value74;
    U64 Value78;
    U32 Value80;
    QuadWords Value84;
    QuadWords Value94;
    U32 ValueA4;
    U64 ValueA8;
    U32 ValueB0;
    U64 ValueB4;
    U32 ValueBC;
    QuadWords ValueC0;
    QuadWords ValueD0;
    U32 ValueE0;
    U32 ValueE4;
    U32 ValueE8;
    U32 ValueEC;
    U32 ValueF0;
    U32 ValueF4;
    std::uint8_t Flag;
    std::uint8_t PadF9[3];
    U32 ValueFC;
    U32 Value100;
    U32 Value104;
    U32 Value108;
    U32 Value10C;
    U32 Value110;
    U32 Value114;
    U32 Value118;
    std::uint8_t Pad11C[4];
    U32 Value120;
    U32 Value124;
    U32 Value128;
    U32 Value12C;
    U32 Value130;
    U32 Value134;
    U32 Value138;
    U32 Value13C;
    U32 Value140;
    U32 Value144;
    String Text;
    U32 Value168;
    U32 Value16C;
    U32 Value170;
    U32 Value174;
    String Resource;
};
#pragma pack(pop)
static_assert(offsetof(ConfigurationRecord,Name)==0x0);
static_assert(offsetof(ConfigurationRecord,Description)==0x20);
static_assert(offsetof(ConfigurationRecord,Category)==0x40);
static_assert(offsetof(ConfigurationRecord,Value60)==0x60);
static_assert(offsetof(ConfigurationRecord,Value64)==0x64);
static_assert(offsetof(ConfigurationRecord,Value68)==0x68);
static_assert(offsetof(ConfigurationRecord,Value6C)==0x6c);
static_assert(offsetof(ConfigurationRecord,Value70)==0x70);
static_assert(offsetof(ConfigurationRecord,Value74)==0x74);
static_assert(offsetof(ConfigurationRecord,Value78)==0x78);
static_assert(offsetof(ConfigurationRecord,Value80)==0x80);
static_assert(offsetof(ConfigurationRecord,Value84)==0x84);
static_assert(offsetof(ConfigurationRecord,Value94)==0x94);
static_assert(offsetof(ConfigurationRecord,ValueA4)==0xa4);
static_assert(offsetof(ConfigurationRecord,ValueA8)==0xa8);
static_assert(offsetof(ConfigurationRecord,ValueB0)==0xb0);
static_assert(offsetof(ConfigurationRecord,ValueB4)==0xb4);
static_assert(offsetof(ConfigurationRecord,ValueBC)==0xbc);
static_assert(offsetof(ConfigurationRecord,ValueC0)==0xc0);
static_assert(offsetof(ConfigurationRecord,ValueD0)==0xd0);
static_assert(offsetof(ConfigurationRecord,ValueE0)==0xe0);
static_assert(offsetof(ConfigurationRecord,ValueE4)==0xe4);
static_assert(offsetof(ConfigurationRecord,ValueE8)==0xe8);
static_assert(offsetof(ConfigurationRecord,ValueEC)==0xec);
static_assert(offsetof(ConfigurationRecord,ValueF0)==0xf0);
static_assert(offsetof(ConfigurationRecord,ValueF4)==0xf4);
static_assert(offsetof(ConfigurationRecord,Flag)==0xf8);
static_assert(offsetof(ConfigurationRecord,ValueFC)==0xfc);
static_assert(offsetof(ConfigurationRecord,Value100)==0x100);
static_assert(offsetof(ConfigurationRecord,Value104)==0x104);
static_assert(offsetof(ConfigurationRecord,Value108)==0x108);
static_assert(offsetof(ConfigurationRecord,Value10C)==0x10c);
static_assert(offsetof(ConfigurationRecord,Value110)==0x110);
static_assert(offsetof(ConfigurationRecord,Value114)==0x114);
static_assert(offsetof(ConfigurationRecord,Value118)==0x118);
static_assert(offsetof(ConfigurationRecord,Value120)==0x120);
static_assert(offsetof(ConfigurationRecord,Value124)==0x124);
static_assert(offsetof(ConfigurationRecord,Value128)==0x128);
static_assert(offsetof(ConfigurationRecord,Value12C)==0x12c);
static_assert(offsetof(ConfigurationRecord,Value130)==0x130);
static_assert(offsetof(ConfigurationRecord,Value134)==0x134);
static_assert(offsetof(ConfigurationRecord,Value138)==0x138);
static_assert(offsetof(ConfigurationRecord,Value13C)==0x13c);
static_assert(offsetof(ConfigurationRecord,Value140)==0x140);
static_assert(offsetof(ConfigurationRecord,Value144)==0x144);
static_assert(offsetof(ConfigurationRecord,Text)==0x148);
static_assert(offsetof(ConfigurationRecord,Value168)==0x168);
static_assert(offsetof(ConfigurationRecord,Value16C)==0x16c);
static_assert(offsetof(ConfigurationRecord,Value170)==0x170);
static_assert(offsetof(ConfigurationRecord,Value174)==0x174);
static_assert(offsetof(ConfigurationRecord,Resource)==0x178);
}
namespace leaf {
void* Assign_Configuration_Record_UB(void* self,const void* source) {
    auto* p=static_cast<ConfigurationRecord*>(self);auto* q=static_cast<const ConfigurationRecord*>(source);
    p->Name.Size=0;*const_cast<char*>(p->Name.c_str())=0;if(&p->Name!=&q->Name)Assign_String_TA(&p->Name,q->Name.c_str(),q->Name.Size);
    p->Description.Size=0;*const_cast<char*>(p->Description.c_str())=0;if(&p->Description!=&q->Description)Assign_String_TA(&p->Description,q->Description.c_str(),q->Description.Size);
    p->Category.Size=0;*const_cast<char*>(p->Category.c_str())=0;if(&p->Category!=&q->Category)Assign_String_TA(&p->Category,q->Category.c_str(),q->Category.Size);
    p->Value60=q->Value60;
    p->Value64=q->Value64;
    p->Value68=q->Value68;
    p->Value6C=q->Value6C;
    p->Value70=q->Value70;
    p->Value74=q->Value74;
    p->Value78=q->Value78;
    p->Value80=q->Value80;
    p->Value84=q->Value84;
    p->Value94=q->Value94;
    p->ValueA4=q->ValueA4;
    p->ValueA8=q->ValueA8;
    p->ValueB0=q->ValueB0;
    p->ValueB4=q->ValueB4;
    p->ValueBC=q->ValueBC;
    p->ValueC0=q->ValueC0;
    p->ValueD0=q->ValueD0;
    p->ValueE0=q->ValueE0;
    p->ValueE4=q->ValueE4;
    p->ValueE8=q->ValueE8;
    p->ValueEC=q->ValueEC;
    p->ValueF0=q->ValueF0;
    p->ValueF4=q->ValueF4;
    p->Flag=q->Flag;
    p->Value100=q->Value100;
    p->Value104=q->Value104;
    p->Value108=q->Value108;
    p->Value10C=q->Value10C;
    p->Value110=q->Value110;
    p->Value114=q->Value114;
    p->Value118=q->Value118;
    p->Value120=q->Value120;
    p->Value124=q->Value124;
    p->Value128=q->Value128;
    p->Value12C=q->Value12C;
    p->Value130=q->Value130;
    p->Value134=q->Value134;
    p->Value138=q->Value138;
    p->ValueFC=q->ValueFC;
    p->Value13C=q->Value13C;
    p->Value140=q->Value140;
    p->Value144=q->Value144;
    p->Value168=q->Value168;
    p->Value16C=q->Value16C;
    p->Value170=q->Value170;
    p->Value174=q->Value174;
    p->Resource.Size=0;*const_cast<char*>(p->Resource.c_str())=0;if(&p->Resource!=&q->Resource)Assign_String_TA(&p->Resource,q->Resource.c_str(),q->Resource.Size);
    if(&p->Text!=&q->Text)Assign_String_TA(&p->Text,q->Text.c_str(),q->Text.Size);return self;
}
REIMPL_REPLACE(0x140272760,leaf::Assign_Configuration_Record_UB);
}

namespace {
#pragma pack(push,1)
struct InternetPlayer {
    WString Name;
    WString Password;
    WString Display;
    U32 Value60;
    std::uint8_t Pad64[4];
    U64 Value68;
    Pair32 Record70;
    Pair32 Record78;
    Pair32 Record80;
    Pair32 Record88;
    U64 Value90;
    U32 Value98;
    U64 Value9C;
    U32 ValueA4;
    U32 ValueA8;
    U32 ValueAC;
    U32 ValueB0;
    std::uint16_t ValueB4;
    std::uint8_t PadB6[6];
    U64 ValueBC;
    std::uint16_t ValueC4;
    std::uint8_t FlagC6;
    std::uint8_t PadC7[1];
    WString Clan;
    WString ClanTag;
    U64 Value108;
    U32 Value110;
    U32 Value114;
    U64 Value118;
    DynamicVectorClass<void*> Clans;
    U32 Value138;
    std::uint8_t Pad13C[4];
    U64 Value140;
    U64 Value148;
    U64 Value150;
    U64 Value158;
    U32 Value160;
    std::uint16_t Value164;
    std::uint8_t Pad166[2];
    String Address;
    String Host;
    std::uint16_t Value1A8;
    std::uint8_t Flag1AA;
    std::uint8_t Pad1AB[1];
    U32 Value1AC;
    std::uint8_t Flag1B0;
    std::uint8_t Pad1B1[7];
    DynamicVectorClass<void*> Locations;
    U64 Value1D0;
};
#pragma pack(pop)
static_assert(offsetof(InternetPlayer,Name)==0x0);
static_assert(offsetof(InternetPlayer,Password)==0x20);
static_assert(offsetof(InternetPlayer,Display)==0x40);
static_assert(offsetof(InternetPlayer,Value60)==0x60);
static_assert(offsetof(InternetPlayer,Value68)==0x68);
static_assert(offsetof(InternetPlayer,Record70)==0x70);
static_assert(offsetof(InternetPlayer,Record78)==0x78);
static_assert(offsetof(InternetPlayer,Record80)==0x80);
static_assert(offsetof(InternetPlayer,Record88)==0x88);
static_assert(offsetof(InternetPlayer,Value90)==0x90);
static_assert(offsetof(InternetPlayer,Value98)==0x98);
static_assert(offsetof(InternetPlayer,Value9C)==0x9c);
static_assert(offsetof(InternetPlayer,ValueA4)==0xa4);
static_assert(offsetof(InternetPlayer,ValueA8)==0xa8);
static_assert(offsetof(InternetPlayer,ValueAC)==0xac);
static_assert(offsetof(InternetPlayer,ValueB0)==0xb0);
static_assert(offsetof(InternetPlayer,ValueB4)==0xb4);
static_assert(offsetof(InternetPlayer,ValueBC)==0xbc);
static_assert(offsetof(InternetPlayer,ValueC4)==0xc4);
static_assert(offsetof(InternetPlayer,FlagC6)==0xc6);
static_assert(offsetof(InternetPlayer,Clan)==0xc8);
static_assert(offsetof(InternetPlayer,ClanTag)==0xe8);
static_assert(offsetof(InternetPlayer,Value108)==0x108);
static_assert(offsetof(InternetPlayer,Value110)==0x110);
static_assert(offsetof(InternetPlayer,Value114)==0x114);
static_assert(offsetof(InternetPlayer,Value118)==0x118);
static_assert(offsetof(InternetPlayer,Clans)==0x120);
static_assert(offsetof(InternetPlayer,Value138)==0x138);
static_assert(offsetof(InternetPlayer,Value140)==0x140);
static_assert(offsetof(InternetPlayer,Value148)==0x148);
static_assert(offsetof(InternetPlayer,Value150)==0x150);
static_assert(offsetof(InternetPlayer,Value158)==0x158);
static_assert(offsetof(InternetPlayer,Value160)==0x160);
static_assert(offsetof(InternetPlayer,Value164)==0x164);
static_assert(offsetof(InternetPlayer,Address)==0x168);
static_assert(offsetof(InternetPlayer,Host)==0x188);
static_assert(offsetof(InternetPlayer,Value1A8)==0x1a8);
static_assert(offsetof(InternetPlayer,Flag1AA)==0x1aa);
static_assert(offsetof(InternetPlayer,Value1AC)==0x1ac);
static_assert(offsetof(InternetPlayer,Flag1B0)==0x1b0);
static_assert(offsetof(InternetPlayer,Locations)==0x1b8);
static_assert(offsetof(InternetPlayer,Value1D0)==0x1d0);
}
namespace leaf {
void* Construct_Internet_Player_UB(void* self) {
    auto* p=static_cast<InternetPlayer*>(self);
    p->Name.Pointer=nullptr;p->Name.Size=0;p->Name.Capacity=7;Assign_Wide_Text_TC(&p->Name,L"",0);
    p->Password.Pointer=nullptr;p->Password.Size=0;p->Password.Capacity=7;
    p->Display.Pointer=nullptr;p->Display.Size=0;p->Display.Capacity=7;
    p->Value60=0;p->Value68=0;
    leaf_f::Init_Int_Word_Record(reinterpret_cast<leaf_f::IntWordRecord*>(&p->Record70),0,0);
    leaf_f::Init_Int_Word_Record(reinterpret_cast<leaf_f::IntWordRecord*>(&p->Record78),0,0);
    leaf_f::Init_Int_Word_Record(reinterpret_cast<leaf_f::IntWordRecord*>(&p->Record80),0,0);
    leaf_f::Init_Int_Word_Record(reinterpret_cast<leaf_f::IntWordRecord*>(&p->Record88),0,0);
    p->Clan.Size=0;p->Clan.Capacity=7;p->ClanTag.Size=0;p->ClanTag.Capacity=7;p->Clans.Vector=nullptr;p->Clans.ActiveCount=0;p->Clans.VectorMax=0;p->Clans.IsAllocated=0;p->Clan.Pointer=nullptr;p->ClanTag.Pointer=nullptr;
    p->Value90=0;
    p->Value98=0;
    p->Value9C=~U64{0};
    p->ValueA4=0xffffffff;
    p->ValueA8=0;
    p->ValueAC=0xffffffff;
    p->ValueB0=0;
    p->ValueB4=0;
    p->ValueBC=0x1000000;
    p->ValueC4=0;
    p->FlagC6=0;
    p->Value108=0;
    p->Value110=1;
    p->Value114=0xffffffff;
    p->Value118=0;
    p->Value138=0xffffffff;
    p->Value140=0;
    p->Value148=0;
    p->Value150=0;
    p->Value158=0;
    p->Value160=0;
    p->Value164=0;
    p->Value1A8=0;
    p->Flag1AA=0;
    p->Value1AC=0;
    p->Flag1B0=0;
    p->Locations.Vector=nullptr;p->Locations.ActiveCount=0;p->Locations.VectorMax=0;p->Locations.IsAllocated=0;p->Value1D0=0;
    engine::net::Initialize_Player_Vectors(self);
    p->Address.Size=0;p->Address.Capacity=15;p->Host.Size=0;p->Host.Capacity=15;p->Address.Pointer=nullptr;p->Host.Pointer=nullptr;return self;
}
REIMPL_REPLACE(0x14002c1f0,leaf::Construct_Internet_Player_UB);
}

namespace {
struct GridBuffer { I32* Data; };
struct CollisionGrid { GridBuffer* Values; std::uint8_t Pad08[0x10]; GridBuffer* Cells; std::uint8_t Pad20[0x10]; GridBuffer* Regions; std::uint8_t Pad38[0x10]; GridBuffer* Graph; std::uint8_t Pad50[0x18]; U32 Width,Height; std::uint8_t Pad70[0x30]; U32 OriginX,OriginY; std::uint8_t PadA8[0x10]; std::uint8_t Rebuild,Clear; };
static_assert(offsetof(GridBuffer,Data)==0);
static_assert(offsetof(CollisionGrid,Values)==0);
static_assert(offsetof(CollisionGrid,Cells)==0x18);
static_assert(offsetof(CollisionGrid,Regions)==0x30);
static_assert(offsetof(CollisionGrid,Graph)==0x48);
static_assert(offsetof(CollisionGrid,Width)==0x68);
static_assert(offsetof(CollisionGrid,Height)==0x6c);
static_assert(offsetof(CollisionGrid,OriginX)==0xa0);
static_assert(offsetof(CollisionGrid,OriginY)==0xa4);
static_assert(offsetof(CollisionGrid,Rebuild)==0xb8);
static_assert(offsetof(CollisionGrid,Clear)==0xb9);
struct TerrainCell { std::uint8_t Pad00[0x14]; I32 Value; U32 Pad18; };
static_assert(sizeof(TerrainCell)==0x1c);
static_assert(offsetof(TerrainCell,Value)==0x14);
struct FogNode { FogNode *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[6]; I32 Key; U32 Pad24; void* Value; };
static_assert(offsetof(FogNode,Left)==0);
static_assert(offsetof(FogNode,Parent)==8);
static_assert(offsetof(FogNode,Right)==0x10);
static_assert(offsetof(FogNode,Nil)==0x19);
static_assert(offsetof(FogNode,Key)==0x20);
static_assert(offsetof(FogNode,Value)==0x28);
struct FogManager { FogNode* Head; U64 Size; void* Scene; U64 Enabled; };
static_assert(offsetof(FogManager,Head)==0);
static_assert(offsetof(FogManager,Scene)==0x10);
static_assert(offsetof(FogManager,Enabled)==0x18);
struct FogModel { void* Reference; DynamicVectorClass<void*> Storage; };
static_assert(offsetof(FogModel,Reference)==0);
static_assert(offsetof(FogModel,Storage)==8);
struct FogType { std::uint8_t Pad00[0xf8]; String Name; };
static_assert(offsetof(FogType,Name)==0xf8);
struct FogObject { std::uint8_t Pad00[0x50]; I32 Id; std::uint8_t Pad54[0x244]; FogType* Type; };
static_assert(offsetof(FogObject,Id)==0x50);
static_assert(offsetof(FogObject,Type)==0x298);
struct FogCache { std::uint8_t Pad00[0x34]; std::uint8_t Dirty; };
static_assert(offsetof(FogCache,Dirty)==0x34);
}
namespace leaf {
void Rebuild_Collision_Grid_UB(void* self) {
    auto* p=static_cast<CollisionGrid*>(self);
    if(p->Rebuild){Initialize_Collision_Grid_TG(self);const U32 ox=p->OriginX,oy=p->OriginY;auto* values=p->Values->Data;
        if(values){for(U32 y=0;y<p->Height;++y)for(U32 x=0;x<p->Width;++x){I32 value=-1;if(x+1!=p->Width&&y+1!=p->Height)value=(reinterpret_cast<TerrainCell*>(engine::modes::Terrain_Grid().Cells))[(y+oy)* static_cast<U32>(engine::modes::Terrain_Grid().Width)+x+ox].Value;values[p->Width*y+x]=value;}
            void* regions=p->Regions->Data;void* graph=p->Graph->Data;Build_Grid_Regions_QO(self,p->Values->Data,p->Cells->Data,regions);Build_Graph_Components_PV(self,regions,graph);Build_Graph_Components_TM(self);p->Rebuild=0;p->Clear=0;
        }
    }
    if(p->Clear){
        engine::modes::Grid_Pools().Reset();
        auto* cells=p->Cells->Data;for(U32 i=0;i<p->Height*p->Width;++i)cells[i]=-1;
        void* regions=p->Regions->Data;void* graph=p->Graph->Data;Build_Grid_Regions_QO(self,p->Values->Data,p->Cells->Data,regions);Build_Graph_Components_PV(self,regions,graph);Build_Graph_Components_TM(self);p->Clear=0;
    }
}
REIMPL_REPLACE(0x14050fcd0,leaf::Rebuild_Collision_Grid_UB);
void* Remove_Fogged_Model_UB(void* self,void* object) {return engine::modes::fog::Remove(self,object);}
REIMPL_REPLACE(0x1404eacf0,leaf::Remove_Fogged_Model_UB);
}

namespace {
struct IncomeNode { IncomeNode* Next; IncomeNode* Previous; float Value; U32 Expires; U64 Unknown18; std::uint8_t Key[0x20]; };
static_assert(sizeof(IncomeNode)==0x40);
static_assert(offsetof(IncomeNode,Next)==0);
static_assert(offsetof(IncomeNode,Previous)==8);
static_assert(offsetof(IncomeNode,Value)==0x10);
static_assert(offsetof(IncomeNode,Expires)==0x14);
static_assert(offsetof(IncomeNode,Key)==0x20);
struct IncomeList { IncomeNode* Head; U64 Size; };
static_assert(offsetof(IncomeList,Head)==0);
static_assert(offsetof(IncomeList,Size)==8);
struct IncomeData { std::uint8_t Pad00[0x200]; I32 TaxId; float Rate; I32 TaxTime; float Tax; std::uint8_t Pad210[0x58]; IncomeList Modifiers; float Minimum,Maximum; std::uint8_t ClampMinimum,ClampMaximum; std::uint8_t Pad282[0x72]; I32 TaxState; };
static_assert(offsetof(IncomeData,TaxId)==0x200);
static_assert(offsetof(IncomeData,Rate)==0x204);
static_assert(offsetof(IncomeData,TaxTime)==0x208);
static_assert(offsetof(IncomeData,Tax)==0x20c);
static_assert(offsetof(IncomeData,Modifiers)==0x268);
static_assert(offsetof(IncomeData,Minimum)==0x278);
static_assert(offsetof(IncomeData,Maximum)==0x27c);
static_assert(offsetof(IncomeData,ClampMinimum)==0x280);
static_assert(offsetof(IncomeData,ClampMaximum)==0x281);
static_assert(offsetof(IncomeData,TaxState)==0x2f4);
struct IncomeObject { std::uint8_t Pad00[0xb8]; IncomeData* Data; };
static_assert(offsetof(IncomeObject,Data)==0xb8);
struct IncomeClock { std::uint8_t Pad00[0x10]; I32 Time; };
static_assert(offsetof(IncomeClock,Time)==0x10);
struct UnitIdRecord { std::uint8_t Pad00[0x18]; DynamicVectorClass<U32> Ids; };
static_assert(offsetof(UnitIdRecord,Ids)==0x18);
struct UnitFilterObject { std::uint8_t Pad00[0x4c]; U32 Id; std::uint8_t Pad50[0x280]; I32 BitCount; };
static_assert(offsetof(UnitFilterObject,Id)==0x4c);
static_assert(offsetof(UnitFilterObject,BitCount)==0x2d0);
struct UnitFilterOwner { std::uint8_t Pad00[0x28]; UnitFilterObject* Object; };
static_assert(offsetof(UnitFilterOwner,Object)==0x28);
struct UnitOwnerRecord { void* Owner; std::uint8_t Pad08[0x48]; };
static_assert(sizeof(UnitOwnerRecord)==0x50);
static_assert(offsetof(UnitOwnerRecord,Owner)==0);
struct UnitFilter { std::uint8_t Pad00[0x28]; UnitFilterOwner* Owner; std::uint8_t Pad30[0x88]; I32* Indices; std::uint8_t PadC0[0x28]; UnitOwnerRecord* Records; std::uint8_t PadF0[0x30]; Vector<I32> Units; std::uint8_t Pad138[0x60]; I32 Active; };
static_assert(offsetof(UnitFilter,Owner)==0x28);
static_assert(offsetof(UnitFilter,Indices)==0xb8);
static_assert(offsetof(UnitFilter,Records)==0xe8);
static_assert(offsetof(UnitFilter,Units)==0x120);
static_assert(offsetof(UnitFilter,Active)==0x198);
struct UnitMapOwner { std::uint8_t Pad00[0x40]; std::uint8_t Map[0x10]; };
static_assert(offsetof(UnitMapOwner,Map)==0x40);
}
namespace leaf {
float Compute_Production_Income_UB(void* self,void* object,std::uint8_t untaxed) {
    auto* q=static_cast<IncomeObject*>(object);if(!q||!q->Data)return 0.0f;auto* p=q->Data;
    if(static_cast<std::uint8_t>(Remove_Expired_Records_NB(p))==1)return 0.0f;
    auto& list=p->Modifiers;const U32 now=static_cast<U32>(Get_Registry_Value10());
    for(auto* node=list.Head->Next;node!=list.Head;){auto* next=node->Next;if(node->Expires<now){node->Previous->Next=next;node->Next->Previous=node->Previous;--list.Size;Clear_Object_Key_Record(node->Key);game_stl::Game_Delete(node,0x40);}node=next;}
    Base_Income_With_Record_SI(self,object,&list);Compute_Alignment_Income_SL(self,object,&list);Update_Income_Adjustment_SR(self,object,&list,0);Aggregate_Trade_Route_Modifiers_SZ(self,object,&list,0);
    void* plus;plus=engine::modifiers::Float_Plus_Table();float total=0.0f;auto* head=list.Head;
    for(auto* node=head->Next;node!=head;node=node->Next){if(node==head->Next)total=node->Value;else{
        // Plus<float>, slot 0; signature from call site 0x1403f6a00 (rcx,rdx,r8; xmm0 result).
        total=Slot<float(*)(void*,float*,float*)>(&plus,0)(&plus,&total,&node->Value);head=list.Head;
    }}
    if(p->ClampMinimum==1&&p->Minimum>total)total=p->Minimum;
    if(p->ClampMaximum==1&&!(p->Maximum>total)&&total!=p->Maximum)total=p->Maximum;
    if(!untaxed){float tax=0.0f;if(p->TaxId!=-1){if(p->TaxState==-1){auto* clock=*engine::modes::Manager_Field<IncomeClock*,0x38>();if(p->TaxTime<(clock?clock->Time:0))reimpl::original<void(*)(void*)>(0x1403ff1f0)(self);}
        if(!(0.0f>p->Rate)&&!(p->Rate>1.0f)){tax=total*p->Rate;p->Tax=tax;}}
        total-=tax;
        total=engine::unrest::Income(object,total);
    }return total;
}
REIMPL_REPLACE(0x1403f68b0,leaf::Compute_Production_Income_UB);
void* Collect_Owner_Unit_Ids_UB(void* self,void* owner) {
    auto* result=&engine::ai::Owner_Unit_Ids_Scratch();if(result->Last!=result->First)result->Last=result->First;
    auto* p=static_cast<UnitFilter*>(self);if(p->Active){void* registry=engine::modes::Manager_Field<void,0x0>();void* found=Find_Child_By_Id(registry,p->Active);I32 count;
        if(!Is_Unblocked_Tactical_Owner_NA(registry)){auto* map=static_cast<UnitMapOwner*>(Find_Successor_Field_498_Entry(registry,found));if(!map)return result;
            U32 key=p->Owner->Object->Id;std::uint8_t out[16];auto** record=static_cast<UnitIdRecord**>(Insert_Persistent_Units_QP(map->Map,out,&key));count=(*record)->Ids.ActiveCount;
        }else count=p->Owner->Object->BitCount;
        AnimationBits bits;construct_animation_bits(&bits,count);
        for(I32 i=0;i<static_cast<I32>(p->Units.Last-p->Units.First);++i){I32 id=p->Units.First[i];if(id!=-1){auto* byte=bits.Data+(static_cast<std::int64_t>(id)>>3);const auto mask=static_cast<std::uint8_t>(1u<<(static_cast<U32>(id)&7));
            if(!(*byte&mask)&&p->Records[p->Indices[i]].Owner==owner){*byte|=mask;U32 value=static_cast<U32>(id);if(result->Last==result->End)Insert_Dword_Reallocate_TA(result,result->Last,&value);else *result->Last++=value;}
        }}clear_animation_auxiliary_storage(&bits);
    }return result;
}
REIMPL_REPLACE(0x1406c0520,leaf::Collect_Owner_Unit_Ids_UB);
}

namespace {
struct BattleObjectData { std::uint8_t Pad00[0x138]; QuadWords Values; U64 Value148; };
static_assert(offsetof(BattleObjectData,Values)==0x138);
static_assert(offsetof(BattleObjectData,Value148)==0x148);
struct BattleObject { std::uint8_t Pad00[0x50]; U32 Id; std::uint8_t Pad54[0x64]; BattleObjectData* Data; };
static_assert(offsetof(BattleObject,Id)==0x50);
static_assert(offsetof(BattleObject,Data)==0xb8);
struct BattleSides { U32 Object,Attacker,Defender; };
static_assert(offsetof(BattleSides,Object)==0);
static_assert(offsetof(BattleSides,Attacker)==4);
static_assert(offsetof(BattleSides,Defender)==8);
struct BattleRegistry { std::uint8_t Pad00[0x470]; BattleSides* Sides; std::uint8_t Pad478[0x20]; std::uint8_t Selected[0x40]; std::uint8_t Rejected[0x40]; BattleObject* Object; QuadWords Values; U64 Value530; };
static_assert(offsetof(BattleRegistry,Sides)==0x470);
static_assert(offsetof(BattleRegistry,Selected)==0x498);
static_assert(offsetof(BattleRegistry,Rejected)==0x4d8);
static_assert(offsetof(BattleRegistry,Object)==0x518);
static_assert(offsetof(BattleRegistry,Values)==0x520);
static_assert(offsetof(BattleRegistry,Value530)==0x530);
void Append_Battle_Ids(UnitIdRecord* output,const DynamicVectorClass<BattleObject*>& input) {
    I32 count=output->Ids.ActiveCount;auto** item=input.Vector;
    for(U32 remaining=static_cast<U32>(input.ActiveCount);remaining;--remaining,++item){const I32 capacity=static_cast<I32>(output->Ids.VectorMax);U32 id=(*item)->Id;
        if(count>=capacity)foundation::set_dword_vector_capacity(&output->Ids,static_cast<U32>(capacity+std::max(capacity/10,10)),0,1);
        output->Ids.Vector[output->Ids.ActiveCount++]=id;count=output->Ids.ActiveCount;
    }
}
}
namespace leaf {
void Collect_Battle_Sides_UB(void* self,void* first,void* second,void* preferred,std::uint8_t pathfinder) {
    auto* p=static_cast<BattleRegistry*>(self);Reset_Two_Sub_Objects_Entry(p->Selected);auto* sides=p->Sides;auto* object=static_cast<BattleObject*>(collision::Find_Object_By_Id(self,sides->Object));
    if(!first||!second||!object)return;
    std::uint8_t outA[16],outB[24];U32 key=sides->Defender;
    auto* selected=*static_cast<UnitIdRecord**>(Insert_Persistent_Units_QP(p->Selected,outA,&key));key=sides->Defender;auto* rejected=*static_cast<UnitIdRecord**>(Insert_Persistent_Units_QP(p->Rejected,outB,&key));
    DynamicVectorClass<BattleObject*> a,b;engine::modes::Install_Vector_Table(&a,engine::modes::Vector_Kind::Object_Pointers);engine::modes::Install_Vector_Table(&b,engine::modes::Vector_Kind::Object_Pointers);a.Vector=nullptr;a.ActiveCount=0;a.VectorMax=0;a.IsAllocated=0;b.Vector=nullptr;b.ActiveCount=0;b.VectorMax=0;b.IsAllocated=0;
    Partition_Fleet_For_Battle_TV(self,first,&a,&b,nullptr,0);
    if(a.ActiveCount>0)Append_Battle_Ids(selected,a);if(b.ActiveCount>0)Append_Battle_Ids(rejected,b);
    key=sides->Attacker;selected=*static_cast<UnitIdRecord**>(Insert_Persistent_Units_QP(p->Selected,outB,&key));key=sides->Attacker;rejected=*static_cast<UnitIdRecord**>(Insert_Persistent_Units_QP(p->Rejected,outA,&key));a.ActiveCount=0;b.ActiveCount=0;
    Partition_Fleet_For_Battle_TV(self,second,&a,&b,preferred,pathfinder);
    if(a.ActiveCount>0)Append_Battle_Ids(selected,a);if(b.ActiveCount>0)Append_Battle_Ids(rejected,b);
    p->Object=object;if(object->Data){p->Values=object->Data->Values;p->Value530=object->Data->Value148;}
    foundation::free_dynamic_vector_storage(&b);foundation::free_dynamic_vector_storage(&a);
}
REIMPL_REPLACE(0x1402bce30,leaf::Collect_Battle_Sides_UB);
}

namespace {
struct MovementData { std::uint8_t Pad00[0x48]; I32 Mode; std::uint8_t Pad4c[0x110]; float Lateral; std::uint8_t Pad160[0x74]; std::uint8_t Reversing; };
static_assert(offsetof(MovementData,Mode)==0x48);
static_assert(offsetof(MovementData,Lateral)==0x15c);
static_assert(offsetof(MovementData,Reversing)==0x1d4);
struct MovementType { std::uint8_t Pad00[0x36]; std::uint8_t TurnWhenIdle; std::uint8_t Pad37[0x9b]; std::uint8_t Advance; std::uint8_t PadD3[0x15ad]; float Threshold; };
static_assert(offsetof(MovementType,TurnWhenIdle)==0x36);
static_assert(offsetof(MovementType,Advance)==0xd2);
static_assert(offsetof(MovementType,Threshold)==0x1680);
struct MovementObject { std::uint8_t Pad00[0x78]; float Position[3],Angles[3]; std::uint8_t Pad90[0x18]; MovementData* Data; std::uint8_t PadB0[0x1e8]; MovementType* Type; };
static_assert(offsetof(MovementObject,Position)==0x78);
static_assert(offsetof(MovementObject,Angles)==0x84);
static_assert(offsetof(MovementObject,Data)==0xa8);
static_assert(offsetof(MovementObject,Type)==0x298);
struct Movement { std::uint8_t Pad00[0x28]; MovementObject* Object; std::uint8_t Pad30[0x28]; void* DebugPath; };
static_assert(offsetof(Movement,Object)==0x28);
static_assert(offsetof(Movement,DebugPath)==0x58);
struct MovementPath { std::uint8_t Pad00[0x18]; Vector<PathRecord52> Records; std::uint8_t Pad30[0x30]; U32 Index; std::uint8_t Pad64[9]; std::uint8_t Moving; };
static_assert(offsetof(MovementPath,Records)==0x18);
static_assert(offsetof(MovementPath,Index)==0x60);
static_assert(offsetof(MovementPath,Moving)==0x6d);
constexpr float Radians_UB=(3.1415927410125732421875f*2.0f)/360.0f; // RIP 0x1408007dc,7d4,7f4.
}
namespace leaf {
float* Compute_Path_Heading_UB(void* self,float* output,void* path,U32 index,const float* point,std::uint8_t adjust,std::uint8_t force,std::uint8_t advance,void* alternate) {
    auto* p=static_cast<Movement*>(self);auto* route=static_cast<MovementPath*>(path);auto* other=static_cast<MovementPath*>(alternate);
    auto copy_angles=[&](){output[0]=p->Object->Angles[0];output[1]=p->Object->Angles[1];output[2]=p->Object->Angles[2];return output;};
    if(!route)return copy_angles();auto* data=p->Object->Data;
    if(!force){if(!route->Moving){const auto turn=p->Object->Type->TurnWhenIdle;const bool ended=Is_Animation_At_End_ST(p->Object);
        if(data->Mode==16&&!ended&&turn){float pair[2];Degrees_To_Cos_Sin_LB_Entry(p->Object->Angles,pair);float angle=Scaled_Field_38C_By_Mode(p->Object->Type)*Radians_UB;if(static_cast<U32>(Type_Code_Or_Minus_One(self))!=13)angle=-angle;Rotate_Vec2_By_Angle_KS_Entry(pair,angle);float direction[3]={pair[0],pair[1],0},zero[3]={};Direction_To_Euler_BV(output,zero,direction);return output;}
        return copy_angles();
    }else if(leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(route))){auto* value=static_cast<float*>(Vector52_Last_Tail_Or_Global(&route->Records));float direction[3]={value[0],value[1],value[2]};if(direction[0]!=0||direction[1]!=0||direction[2]!=0){float zero[3]={};Direction_To_Euler_BV(output,zero,direction);return output;}return copy_angles();}}
    float direction[3]={};if(!Get_Path_Segment_Delta(route,index,direction)){if(!force)return copy_angles();output[0]=1.0e18f;output[1]=1.0e18f;output[2]=1.0e18f;return output;}
    U32 next_index=other?other->Index:0;const float length=foundation::Square_Root((direction[1]*direction[1]+direction[0]*direction[0])+direction[2]*direction[2]);direction[2]=0;Normalize_Vector3_Fast_BP(direction);
    bool correction=force!=0;
    if(!force&&p->Object->Type->Advance&&advance){auto* value=static_cast<float*>(Get_Entry_Clamped(&route->Records,index));auto* object=p->Object;
        const float dot=(((object->Position[1]-value[1])*direction[1]+direction[0]*(object->Position[0]-value[0]))+(object->Position[2]-value[2])*direction[2])+object->Type->Threshold;
        if(dot>length){if(index+2U<static_cast<U32>(route->Records.Last-route->Records.First)){++index;Get_Path_Segment_Delta(route,index,direction);direction[2]=0;Normalize_Vector3_Fast_BP(direction);correction=true;}
            else if(other){float segment[4];Path_Bisector_OF(other,segment,next_index);float dot2=segment[3]*(point[1]-segment[1])+segment[2]*(point[0]-segment[0]);
                // Initial ja admits unordered; the back-edge jbe also admits unordered.
                if(!(-0.001>static_cast<double>(dot2))){while(next_index+2U<static_cast<U32>(other->Records.Last-other->Records.First)){++next_index;float next[4];auto* result=Path_Bisector_OF(other,next,next_index);for(int i=0;i<4;++i)segment[i]=result[i];dot2=segment[3]*(point[1]-segment[1])+segment[2]*(point[0]-segment[0]);if(-0.001>static_cast<double>(dot2))break;}}
                Get_Path_Segment_Delta(other,next_index,direction);direction[2]=0;Normalize_Vector3_Fast_BP(direction);route=other;index=next_index;correction=true;
            }
        }
    }
    if(correction){float buffer[4];auto* value=Path_Lateral_Correction_MD(self,buffer,route,index,point);direction[0]+=value[0];direction[1]+=value[1];direction[2]+=value[2];}
    else{float x=direction[0],y=direction[1],factor=data->Lateral;direction[1]+=factor*x;direction[2]+=factor*0.0f;direction[0]+=factor*(-y);}
    if(adjust){Normalize_Vector3_Fast_BP(direction);void* game=*engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 0x14061dc8a: rcx only, slot 70, pointer result.
        if(void* steering=Slot<void*(*)(void*)>(game,70)(game)){float buffer[4];auto* value=Compute_Obstacle_Steering_TR(steering,buffer,direction,p->Object);direction[0]+=value[0];direction[1]+=value[1];direction[2]+=value[2];}
    }float zero[3]={};Direction_To_Euler_BV(output,zero,direction);return output;
}
REIMPL_REPLACE(0x14061d890,leaf::Compute_Path_Heading_UB);
void Advance_Movement_Toward_Point_UB(void* self,const float* target,float velocity,float* angular,float* linear,float* yaw) {
    if(0.0f>=*linear||0.0f>=*angular)return;auto* p=static_cast<Movement*>(self);auto* original=p->Object;
    float matrix[12]={1,0,0,0,0,1,0,0,0,0,1,0};Rotate_Matrix_Y_BT(matrix,-(Radians_UB*original->Angles[1]));Rotate_Matrix_Z_BP(matrix,-(Radians_UB*original->Angles[2]));
    const float dx=target[0]-p->Object->Position[0],dy=target[1]-p->Object->Position[1],dz=target[2]-p->Object->Position[2];float displacement[3];for(int i=0;i<3;++i)displacement[i]=((matrix[i*4]*dx+matrix[i*4+1]*dy)+matrix[i*4+2]*dz)+matrix[i*4+3];
    float zero[3]={},angles[3];Direction_To_Euler_BV(angles,zero,displacement);float pitch=::Wrap_Degrees_180(angles[2]);float turn=::Wrap_Degrees_180(angles[1]);auto* data=p->Object->Data;
    if(90.0f>std::fabs(pitch))data->Reversing=0;
    bool reverse=data->Reversing!=0;
    if(!reverse&&data->Mode!=28&&std::fabs(pitch)>170.0f)reverse=::leaf::Scaled_Field_3A0_By_Mode(p->Object->Type)>0.0f;
    if(reverse){turn=turn>0.0f?180.0f:-180.0f;pitch=0.0f;data->Reversing=1;}
    float current=::Wrap_Degrees_180(original->Angles[0]);float scale=Scale_By_Mode_Table_KT_Entry(p->Object->Type);current/=scale;float speed=Scaled_Field_38C_By_Mode(p->Object->Type);
    if(std::fabs(speed*current+pitch)>180.0f)pitch-= (0.0f>pitch?-1.0f:1.0f)*360.0f;
    Advance_Pitch_Yaw_LA(self,pitch,angular);Advance_Angle_Residual_JN(self,turn,yaw);
    if(p->DebugPath){Delete_Line_Holder_PG(p->DebugPath,1);p->DebugPath=nullptr;}
    if(engine::modes::Movement_Debug_Flag()){void* game=*engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 0x1405cae4f: rcx only, slot 32, pointer result.
        void* owner=Slot<void*(*)(void*)>(game,32)(game);float color[4];engine::graphics::Color_Constructor<float*(*)(float*,I32,I32,I32,I32)>(color,255,255,255,255);
        void* storage=game_stl::Game_New(0x20);p->DebugPath=storage?Construct_Line_Holder_OY(storage,0):nullptr;auto* texture=engine::config::Game_Constants_Field<String,0x70>();Create_Owned_Line_TC(p->DebugPath,owner,p->Object->Position,target,texture->c_str(),color,2.0f,nullptr,1);
    }Advance_Velocity_LA(self,velocity,linear);
}
REIMPL_REPLACE(0x1405caaf0,leaf::Advance_Movement_Toward_Point_UB);
}

namespace {
struct CombatType { std::uint8_t Pad00[0x3b]; std::uint8_t Excluded; };
static_assert(offsetof(CombatType,Excluded)==0x3b);
struct CombatObject { std::uint8_t Pad00[0x58]; I32 OwnerId; std::uint8_t Pad5c[0x23c]; CombatType* Type; std::uint8_t Pad2a0[0x10]; void* Parent; };
static_assert(offsetof(CombatObject,OwnerId)==0x58);
static_assert(offsetof(CombatObject,Type)==0x298);
static_assert(offsetof(CombatObject,Parent)==0x2b0);
struct CombatBehavior { std::uint8_t Pad00[0x28]; void* Owner; };
static_assert(offsetof(CombatBehavior,Owner)==0x28);
struct CombatSide { I32 Id,Count; std::uint8_t Pad08[0x50]; Vector<void*> Combatants; std::uint8_t Pad70[0x48]; };
static_assert(sizeof(CombatSide)==0xb8);
static_assert(offsetof(CombatSide,Id)==0);
static_assert(offsetof(CombatSide,Count)==4);
static_assert(offsetof(CombatSide,Combatants)==0x58);
struct CombatTypeEntry { void* Type; std::uint8_t Pad08[0x18]; };
static_assert(sizeof(CombatTypeEntry)==0x20);
static_assert(offsetof(CombatTypeEntry,Type)==0);
struct CombatSetup { std::uint8_t Pad00[0x3d]; std::uint8_t Space,AcceptAll; std::uint8_t Pad3f; I32 PlayerId; U32 Pad44; void* Player; std::uint8_t Pad50[0x10]; CombatObject* Object; std::uint8_t Pad68[0x18]; CombatSide Sides[2]; I32 TypeIndex; U32 Pad1f4; CombatTypeEntry Types[1]; };
static_assert(offsetof(CombatSetup,Space)==0x3d);
static_assert(offsetof(CombatSetup,AcceptAll)==0x3e);
static_assert(offsetof(CombatSetup,PlayerId)==0x40);
static_assert(offsetof(CombatSetup,Player)==0x48);
static_assert(offsetof(CombatSetup,Object)==0x60);
static_assert(offsetof(CombatSetup,Sides)==0x80);
static_assert(offsetof(CombatSetup,TypeIndex)==0x1f0);
static_assert(offsetof(CombatSetup,Types)==0x1f8);
struct CombatRegistry { std::uint8_t Pad00[0x68]; I32 Count; };
static_assert(offsetof(CombatRegistry,Count)==0x68);
struct CombatGame { std::uint8_t Pad00[0x18]; CombatRegistry* Registry; std::uint8_t Pad20[0x18]; void* Players; };
static_assert(offsetof(CombatGame,Registry)==0x18);
static_assert(offsetof(CombatGame,Players)==0x38);
// Signatures from call sites in 0x140609270: slot 2 takes rcx + edx;
// r8 is the vtable scratch at 0x1406094b7,4c9,522,762,ab0,ac2,b22,cf2,
// a061,a077. Slots 0/1 take rcx only unless the side search defines more.
void* Combat_Behavior(void* object,U32 kind) { return Slot<void*(*)(void*,U32)>(object,2)(object,kind); }
void Combat_Addref(void* object) { Slot<void(*)(void*)>(object,0)(object); }
void Combat_Release(void* object) { Slot<void(*)(void*)>(object,1)(object); }
void Place_Combatant(CombatSetup* p,void* object) {
    if(!object)return;Combat_Addref(object);
    // Slots 39/40: AL predicate, rcx only (0x14060954e,566 and repeated arms).
    if(!p->AcceptAll&&!Slot<bool(*)(void*)>(object,p->Space?40:39)(object)){Combat_Release(object);return;}
    // Slot 27: EAX id at 0x140609574,7b4,93b,b74,d44,ecc.
    U32 id=Slot<U32(*)(void*)>(object,27)(object);I32 side=0;
    while(side<2&&p->Sides[side].Id!=static_cast<I32>(id)&&p->Sides[side].Id!=-1)++side;
    // The failed search leaves rdx one-past-side, r8d the final id, r9d target.
    if(side==2){Slot<void(*)(void*,void*,U32,U32)>(object,1)(object,&p->TypeIndex,static_cast<U32>(p->Sides[1].Id),id);return;}
    const U32 previous=static_cast<U32>(p->Sides[side].Id);if(p->Sides[side].Id==-1)p->Sides[side].Id=static_cast<I32>(id);
    for(I32 i=0;i<2;++i){U32 current;
        // Signature from call sites 0x1406095d6,816,997,bd6,da6,f26:
        // first iteration retains rdx side cursor, r8d prior id, r9d target.
        if(i==0)current=Slot<U32(*)(void*,void*,U32,U32)>(object,27)(object,&p->Sides[side].Id,previous,id);
        else current=Slot<U32(*)(void*)>(object,27)(object);
        if(p->Sides[i].Id==static_cast<I32>(current)){void* held=object;Combat_Addref(object);auto& list=p->Sides[i].Combatants;void** end=list.Last;bool duplicate=false;
            for(auto** it=list.First;it!=end;++it)if(*it==object){duplicate=true;break;}
            if(!duplicate){if(end==list.End)leaf::Insert_Combatant_Vector_TB(&list,end,&held);else{*end=object;Combat_Addref(object);++list.Last;}++p->Sides[i].Count;}
            Combat_Release(object);break;
        }
    }
    Combat_Release(object);
}
}
namespace leaf {
void Initialize_Combatants_UB(void* self) {
    auto* p=static_cast<CombatSetup*>(self);auto* game=*engine::modes::Manager_Field<CombatGame*,0x38>();if(!game)return;void* registry=engine::modes::Manager_Field<void,0x0>();
    auto* selected=static_cast<CombatGame*>(leaf_c::Item_After_Match(static_cast<leaf_c::PointerArrayOwner*>(registry),game));if(!selected)return;
    // Signature from call sites 0x1406092ea,350: slot 28, rcx only; EAX mode.
    BattleSides* sides=nullptr;I32 mode=Slot<I32(*)(void*)>(game,28)(game);
    auto replace=[&](CombatObject* object){if(p->Object!=object){if(p->Object)Combat_Release(p->Object);p->Object=object;if(object)Combat_Addref(object);}};
    if(mode==2){p->Space=1;sides=static_cast<BattleSides*>(Get_Item_470_If_Count_Positive_Entry(selected->Registry));replace(static_cast<CombatObject*>(collision::Find_Object_By_Id(selected->Registry,sides->Object)));}
    else if(Slot<I32(*)(void*)>(game,28)(game)==1){p->Space=0;sides=static_cast<BattleSides*>(Get_Head_If_Count_Entry(selected->Registry));replace(static_cast<CombatObject*>(collision::Find_Object_By_Id(selected->Registry,sides->Object)));
        if(game->Players&&Entry_Slot_Active_Entry(game->Players,static_cast<I32>(sides->Attacker))){p->Player=reimpl::original<void*(*)(void*,U32)>(0x140493d30)(game->Players,sides->Attacker);if(p->Player)p->PlayerId=static_cast<I32>(sides->Attacker);}
    }
    if(!p->Object||!sides)return;p->Types[p->TypeIndex].Type=p->Object->Type;p->Sides[0].Id=static_cast<I32>(sides->Defender);p->Sides[1].Id=static_cast<I32>(sides->Attacker);p->AcceptAll=1;
    auto* map=static_cast<UnitMapOwner*>(Find_Successor_Field_498_Entry(registry,game));
    for(int pass=0;pass<2;++pass){U32 key=pass?sides->Defender:sides->Attacker;std::uint8_t out[24];auto* record=*static_cast<UnitIdRecord**>(Insert_Persistent_Units_QP(map->Map,out,&key));
        for(I32 i=0;i<record->Ids.ActiveCount;++i){U32 id=record->Ids.Vector[i];if(id==0x3fffff)continue;void* object=collision::Find_Object_By_Id(selected->Registry,id);if(!object)continue;
            void* transport=Combat_Behavior(object,5);void* fleet=Combat_Behavior(object,4);
            if(transport&&!p->Space){auto* behavior=static_cast<CombatBehavior*>(transport);I32 count=reimpl::original<I32(*)(void*,void*)>(0x1404f3ba0)(transport,behavior->Owner);
                for(U32 j=0;static_cast<I32>(j)<count;++j){void* child=reimpl::original<void*(*)(void*,void*,U32)>(0x1404f3b80)(transport,object,j);if(child)Place_Combatant(p,Combat_Behavior(child,19));count=reimpl::original<I32(*)(void*,void*)>(0x1404f3ba0)(transport,behavior->Owner);}
            }else if(fleet&&p->Space){auto* behavior=static_cast<CombatBehavior*>(fleet);I32 count=static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(fleet,behavior->Owner));
                for(U32 j=0;static_cast<I32>(j)<count;++j){void* child=leaf_h::Holder_Pointer_At_Or_Null(fleet,reinterpret_cast<leaf_h::PointerHolderOwner*>(object),j);if(child)Place_Combatant(p,Combat_Behavior(child,19));count=static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(fleet,behavior->Owner));}
            }else Place_Combatant(p,Combat_Behavior(object,19));
        }
    }
    for(I32 i=0;i<game->Registry->Count;++i){auto* object=static_cast<CombatObject*>(Cached_List_Element_At_Entry(game->Registry,i));void* parent=object->Parent;
        if(!object->Type->Excluded&&!Combat_Behavior(object,8)&&!Combat_Behavior(object,12)&&!Combat_Behavior(object,22)&&!Combat_Behavior(object,4)&&(!parent||!Combat_Behavior(parent,5))&&(object->OwnerId==p->Sides[0].Id||object->OwnerId==p->Sides[1].Id)){
            void* combatant=Combat_Behavior(object,19);if(combatant)Combat_Addref(combatant);Accept_Combatant_TT(self,&combatant,0,0);
        }
    }
}
REIMPL_REPLACE(0x140609270,leaf::Initialize_Combatants_UB);
}
