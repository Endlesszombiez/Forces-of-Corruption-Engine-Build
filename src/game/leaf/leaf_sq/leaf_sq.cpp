#include "game/leaf/leaf_jh/leaf_api_jh.hpp"
#include "game/leaf/leaf_ba/leaf_api_ba.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/foundation/trivial_tree28.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/render/lens_flare.hpp"
#include "game/gameobject/type_lifetime.hpp"
#include "game/render/line_sub.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/events/ev_a/invade_event.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/gameobject/game_object.hpp"
#include <memory>
#include "game/ui/custom_image.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/texture_rect.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/simple_scene.hpp"
#include "game/render/simple_scene_membership.hpp"
#include "game/render/scene_object_lists.hpp"
#include "game/render/stream_drawing.hpp"
#include "game/render/mesh_render.hpp"
#include "game/render/render_features.hpp"
#include "game/render/terrain_shadow.hpp"
#include "game/render/mesh_snapshot.hpp"
#include "game/render/task_context.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/primitive_topology.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/render_statistics.hpp"
#include "game/xml/document.hpp"
#include "game/net/packet_pool.hpp"
// Original names unknown; layouts below follow the original x64 stores.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_qc/leaf_api_qc.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/core/debug.hpp"
#include <algorithm>
#include <bit>
#include <cstring>
#include <cstddef>
#include <cmath>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <d3d9.h>
#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_ka/leaf_api_ka.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"

namespace {
using U64=std::uint64_t;
using U32=std::uint32_t;
using U8=std::uint8_t;
template<class T> using Vector=game_stl::Vector<T>;
U64 Grow_SQ(U64 old,U64 requested,U64 maximum,bool saturate=false) {
    if(old>maximum-(old>>1)) {
        if(saturate) return maximum;
        leaf::Throw_Bad_Array_New_Length_Entry();
    }
    const U64 result=std::max(old+(old>>1),requested);
    if(result>maximum) leaf::Throw_Bad_Array_New_Length_Entry();
    return result;
}
template<class T> T* Allocate_SQ(U64 count) { return static_cast<T*>(game_stl::Allocate_Bytes(count*sizeof(T))); }
template<class T> void Free_SQ(Vector<T>* v) { if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*sizeof(T)); }
// 12-byte XYZ record; 0x140189b30 copies three individual dwords.
struct Triple_SQ { U32 X,Y,Z; };
static_assert(sizeof(Triple_SQ)==12);
static_assert(offsetof(Triple_SQ,X)==0); static_assert(offsetof(Triple_SQ,Y)==4); static_assert(offsetof(Triple_SQ,Z)==8);
// Five dwords, byte flag, and qword; padding is never copied.
struct Flagged_Record_SQ { U32 Values[5]; U8 Flag; U8 Padding[3]; U64 Value; };
static_assert(sizeof(Flagged_Record_SQ)==32);
static_assert(offsetof(Flagged_Record_SQ,Values)==0); static_assert(offsetof(Flagged_Record_SQ,Flag)==20); static_assert(offsetof(Flagged_Record_SQ,Value)==24);
// First three qwords move and are cleared in the source (0x1404d1290).
struct Owned_Vector_SQ { void* First; void* Last; void* End; U64 Tag; };
static_assert(sizeof(Owned_Vector_SQ)==32);
static_assert(offsetof(Owned_Vector_SQ,First)==0); static_assert(offsetof(Owned_Vector_SQ,Last)==8); static_assert(offsetof(Owned_Vector_SQ,End)==16); static_assert(offsetof(Owned_Vector_SQ,Tag)==24);
struct Keyed_String_SQ { U64 Key; game_stl::String Text; U8 Flag; U8 Padding[7]; };
static_assert(sizeof(Keyed_String_SQ)==48);
static_assert(offsetof(Keyed_String_SQ,Key)==0); static_assert(offsetof(Keyed_String_SQ,Text)==8); static_assert(offsetof(Keyed_String_SQ,Flag)==40);
struct Record20_SQ { U32 Values[4]; U8 Flag; U8 Padding[3]; };
static_assert(sizeof(Record20_SQ)==20); static_assert(offsetof(Record20_SQ,Values)==0); static_assert(offsetof(Record20_SQ,Flag)==16);
struct Keyed_Text_SQ { game_stl::String Text; U32 Key; U8 Padding[4]; };
static_assert(sizeof(Keyed_Text_SQ)==40); static_assert(offsetof(Keyed_Text_SQ,Text)==0); static_assert(offsetof(Keyed_Text_SQ,Key)==32);
struct Weighted_Ref_SQ { void* Object; U32 Weight; U8 Padding[4]; };
static_assert(sizeof(Weighted_Ref_SQ)==16); static_assert(offsetof(Weighted_Ref_SQ,Object)==0); static_assert(offsetof(Weighted_Ref_SQ,Weight)==8);
// Signature from call sites in 0x140250830 and 0x1406c6d00: only RCX is defined.
void Add_Ref_SQ(void* p) { using Fn=void(*)(void*); if(p) (*static_cast<Fn**>(p))[0](p); }
void Release_SQ(void* p) { using Fn=void(*)(void*); if(p) (*static_cast<Fn**>(p))[1](p); }
void Move_String_SQ(game_stl::String& dst,game_stl::String& src) {
    dst.Pointer=nullptr; dst.Size=0; dst.Capacity=0;
    std::memcpy(&dst,&src,16); std::memcpy(&dst.Size,&src.Size,16);
    src.Size=0; src.Capacity=15; src.Buffer[0]=0;
}
void Move_WString_SQ(game_stl::WString& dst,game_stl::WString& src) {
    dst.Pointer=nullptr; dst.Size=0; dst.Capacity=0;
    std::memcpy(&dst,&src,16); std::memcpy(&dst.Size,&src.Size,16);
    src.Size=0; src.Capacity=7; src.Buffer[0]=0;
}
}
namespace leaf {
std::uintptr_t Set_Render_State_28_SQ(U8 enabled) { return Set_Render_State_28_SE(enabled); }
REIMPL_REPLACE(0x14013d940,leaf::Set_Render_State_28_SQ);
void Grow_Triple_Vector_SQ(void* self,U64 count) {
    auto* v=static_cast<Vector<Triple_SQ>*>(self);
    if(count>0x1555555555555555ULL) Throw_Container_Length_RX();
    const U64 cap=Grow_SQ(v->capacity(),count,0x1555555555555555ULL);
    auto* data=Allocate_SQ<Triple_SQ>(cap); auto* out=data;
    // The default-construction loop leaves the added triples uninitialized.
    for(auto* in=v->First;in!=v->Last;++in,++out) { out->X=in->X; out->Y=in->Y; out->Z=in->Z; }
    Free_SQ(v); v->First=data; v->Last=data+count; v->End=data+cap;
}
REIMPL_REPLACE(0x140189b30,leaf::Grow_Triple_Vector_SQ);
void Grow_Flagged_Record_Vector_SQ(void* self,U64 count) {
    auto* v=static_cast<Vector<Flagged_Record_SQ>*>(self);
    if(count>0x7ffffffffffffffULL) Throw_Container_Length_RX();
    const auto cap=Grow_SQ(v->capacity(),count,0x7ffffffffffffffULL);
    auto* data=Allocate_SQ<Flagged_Record_SQ>(cap);
    for(auto* out=data+v->size();out!=data+count;++out) { for(auto& value:out->Values) value=0; out->Flag=0; out->Value=0; }
    auto* out=data;
    for(auto* in=v->First;in!=v->Last;++in,++out) { for(int i=0;i<5;++i) out->Values[i]=in->Values[i]; out->Flag=in->Flag; out->Value=in->Value; }
    Free_SQ(v); v->First=data; v->Last=data+count; v->End=data+cap;
}
REIMPL_REPLACE(0x14059f4c0,leaf::Grow_Flagged_Record_Vector_SQ);
void Grow_Owned_Vector_Records_SQ(void* self,U64 count) {
    auto* v=static_cast<Vector<Owned_Vector_SQ>*>(self);
    if(count>0x7ffffffffffffffULL) Throw_Container_Length_RX();
    const auto cap=Grow_SQ(v->capacity(),count,0x7ffffffffffffffULL);
    auto* data=Allocate_SQ<Owned_Vector_SQ>(cap);
    for(auto* p=data+v->size();p!=data+count;++p) { p->First=nullptr; p->Last=nullptr; p->End=nullptr; p->Tag=0; }
    auto* out=data;
    for(auto* in=v->First;in!=v->Last;++in,++out) {
        auto* end=in->End; in->End=nullptr; auto* last=in->Last; in->Last=nullptr; auto* first=in->First; in->First=nullptr;
        out->First=first; out->Last=last; out->End=end; out->Tag=in->Tag;
    }
    if(v->First) { auto* last=v->Last; for(auto* p=v->First;p!=last;++p) reimpl::original<void(*)(void*)>(0x1404d68c0)(p); Free_SQ(v); }
    v->First=data; v->Last=data+count; v->End=data+cap;
}
REIMPL_REPLACE(0x1404d1290,leaf::Grow_Owned_Vector_Records_SQ);
void Grow_Keyed_String_Vector_SQ(void* self,U64 count) {
    auto* v=static_cast<Vector<Keyed_String_SQ>*>(self);
    if(count>0x555555555555555ULL) Throw_Container_Length_RX();
    const auto cap=Grow_SQ(v->capacity(),count,0x555555555555555ULL);
    auto* data=Allocate_SQ<Keyed_String_SQ>(cap);
    for(auto* p=data+v->size();p!=data+count;++p) { p->Key=0; p->Text.Pointer=nullptr; p->Text.Size=0; p->Text.Capacity=15; p->Text.Buffer[0]=0; p->Flag=0; }
    auto* out=data;
    for(auto* in=v->First;in!=v->Last;++in,++out) { out->Key=in->Key; Move_String_SQ(out->Text,in->Text); out->Flag=in->Flag; }
    if(v->First) { auto* last=v->Last; for(auto* p=v->First;p!=last;++p) foundation::Destroy_Value_String8(p); Free_SQ(v); }
    v->First=data; v->Last=data+count; v->End=data+cap;
}
REIMPL_REPLACE(0x1404da290,leaf::Grow_Keyed_String_Vector_SQ);
void Reset_Keyed_Text_Capacity_SQ(void* self,U64 count) {
    auto* v=static_cast<Vector<Keyed_Text_SQ>*>(self);
    if(count>0x666666666666666ULL) Throw_Container_Length_RX();
    const auto cap=Grow_SQ((v->First?v->capacity():0),count,0x666666666666666ULL,true);
    if(v->First) { Destroy_Keyed_Text_Range_LT(v->First,v->Last); Free_SQ(v); v->First=nullptr; v->Last=nullptr; v->End=nullptr; }
    auto* data=Allocate_SQ<Keyed_Text_SQ>(cap); v->First=data; v->Last=data; v->End=data+cap;
}
REIMPL_REPLACE(0x140379430,leaf::Reset_Keyed_Text_Capacity_SQ);
void* Insert_Record20_Reallocate_SQ(void* self,void* position,void* value) {
    auto* v=static_cast<Vector<Record20_SQ>*>(self); auto* pos=static_cast<Record20_SQ*>(position); auto* source=static_cast<Record20_SQ*>(value);
    const auto size=v->size(); const auto index=pos-v->First;
    if(size==0xcccccccccccccccULL) Throw_Container_Length_RX();
    const auto cap=Grow_SQ(v->capacity(),size+1,0xcccccccccccccccULL);
    auto* data=Allocate_SQ<Record20_SQ>(cap); auto* inserted=data+index;
    auto copy=[](Record20_SQ* out,const Record20_SQ* in) { for(int i=0;i<4;++i) out->Values[i]=in->Values[i]; out->Flag=in->Flag; };
    copy(inserted,source); auto* out=data;
    if(pos==v->Last) { for(auto* in=v->First;in!=v->Last;++in,++out) copy(out,in); }
    else { for(auto* in=v->First;in!=pos;++in,++out) copy(out,in); out=inserted+1; for(auto* in=pos;in!=v->Last;++in,++out) copy(out,in); }
    Free_SQ(v); v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x140673130,leaf::Insert_Record20_Reallocate_SQ);
void* Insert_WString_Reallocate_SQ(void* self,void* position,void* value) {
    auto* v=static_cast<Vector<game_stl::WString>*>(self); auto* pos=static_cast<game_stl::WString*>(position);
    const auto size=v->size(); const auto index=pos-v->First;
    if(size==0x7ffffffffffffffULL) Throw_Container_Length_RX();
    const auto cap=Grow_SQ(v->capacity(),size+1,0x7ffffffffffffffULL);
    auto* data=Allocate_SQ<game_stl::WString>(cap); auto* inserted=data+index;
    Move_WString_SQ(*inserted,*static_cast<game_stl::WString*>(value)); auto* out=data;
    if(pos==v->Last) { for(auto* in=v->First;in!=v->Last;++in,++out) Move_WString_SQ(*out,*in); }
    else { for(auto* in=v->First;in!=pos;++in,++out) Move_WString_SQ(*out,*in); out=inserted+1; for(auto* in=pos;in!=v->Last;++in,++out) Move_WString_SQ(*out,*in); }
    if(v->First) { auto* last=v->Last; for(auto* p=v->First;p!=last;++p) Tidy_WString_Member_Entry(p); Free_SQ(v); }
    v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x14007f0b0,leaf::Insert_WString_Reallocate_SQ);
void* Reallocate_String_Replacement_SQ(void* self,U64 added,std::uintptr_t,U64 position,U64 erased,const void* text,U64 length) {
    auto* s=static_cast<game_stl::String*>(self); const auto size=s->Size; const auto old_capacity=s->Capacity;
    constexpr U64 maximum=0x7fffffffffffffffULL;
    if(added>maximum-size) Throw_Vector_Too_Long_RW();
    const auto requested=(size+added)|15; U64 capacity=maximum;
    if(requested<=maximum && old_capacity<=maximum-(old_capacity>>1)) capacity=std::max(requested,old_capacity+(old_capacity>>1));
    auto* data=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));
    s->Capacity=capacity; s->Size=size+added;
    const char* old=old_capacity<16 ? reinterpret_cast<const char*>(s) : s->Pointer;
    std::memmove(data,old,position); std::memmove(data+position,text,length);
    std::memmove(data+position+length,old+position+erased,size-position-erased+1);
    if(old_capacity>=16) game_stl::Deallocate_Bytes(const_cast<char*>(old),old_capacity+1);
    s->Pointer=data; return s;
}
REIMPL_REPLACE(0x140092680,leaf::Reallocate_String_Replacement_SQ);
} // namespace leaf

namespace {
// 0x60-byte two-string record, only its stride is used by this allocation wrapper.
struct Record96_SQ { U8 Storage[0x60]; };
static_assert(sizeof(Record96_SQ)==0x60);
struct Pair16_SQ { U64 Value; U32 A,B; };
static_assert(sizeof(Pair16_SQ)==16); static_assert(offsetof(Pair16_SQ,Value)==0); static_assert(offsetof(Pair16_SQ,A)==8); static_assert(offsetof(Pair16_SQ,B)==12);
// 0x28 record with a pair at +0, owned-pointer base at +0x10, and qword at +0x20.
struct Owned40_SQ { U64 A,B; U64 Owned[2]; U64 Tag; };
static_assert(sizeof(Owned40_SQ)==40); static_assert(offsetof(Owned40_SQ,A)==0); static_assert(offsetof(Owned40_SQ,B)==8); static_assert(offsetof(Owned40_SQ,Owned)==16); static_assert(offsetof(Owned40_SQ,Tag)==32);
struct Record64_SQ { U8 Storage[64]; };
static_assert(sizeof(Record64_SQ)==64);
struct Packet_Request_SQ { U64 Address; void* Connection; };
static_assert(offsetof(Packet_Request_SQ,Address)==0); static_assert(offsetof(Packet_Request_SQ,Connection)==8);
struct Packet_SQ { void** Vtable; U8 Pad08[0x70]; U32 Type; U8 Pad7c[4]; U32 Code; U8 Pad84[0x14]; U64 Address; };
static_assert(offsetof(Packet_SQ,Vtable)==0); static_assert(offsetof(Packet_SQ,Type)==0x78); static_assert(offsetof(Packet_SQ,Code)==0x80); static_assert(offsetof(Packet_SQ,Address)==0x98);
struct Connection_SQ { std::int32_t State; U8 Pad04[12]; const char* Port; U8 Pad18[0x28]; U64 Address; };
static_assert(offsetof(Connection_SQ,State)==0); static_assert(offsetof(Connection_SQ,Port)==0x10); static_assert(offsetof(Connection_SQ,Address)==0x40);
// alRenderTask intrusive list, stride 0x48, sentinel +8 and first +0x10.
struct Task_List_SQ { void* Vtable; U64 Sentinel; void* First; U8 Pad18[0x30]; };
static_assert(offsetof(Task_List_SQ,Vtable)==0); static_assert(sizeof(Task_List_SQ)==0x48); static_assert(offsetof(Task_List_SQ,Sentinel)==8); static_assert(offsetof(Task_List_SQ,First)==16);
struct Render_Lists_SQ { U8 Pad00[0x20]; U8 BaseTail[0x90]; U32 Count; U8 Padb4[0x6c2e8-0xb4]; Task_List_SQ Lists[12]; };
static_assert(offsetof(Render_Lists_SQ,BaseTail)==0x20); static_assert(offsetof(Render_Lists_SQ,Count)==0xb0); static_assert(offsetof(Render_Lists_SQ,Lists)==0x6c2e8);
}
namespace leaf {
void* Insert_Keyed_Text_Reallocate_SQ(void* self,void* position,void* value) {
    auto* v=static_cast<Vector<Keyed_Text_SQ>*>(self); auto* pos=static_cast<Keyed_Text_SQ*>(position);
    const auto size=v->size(); const auto index=pos-v->First;
    if(size==0x666666666666666ULL) Throw_Container_Length_RX();
    const auto cap=Grow_SQ(v->capacity(),size+1,0x666666666666666ULL);
    auto* data=Allocate_SQ<Keyed_Text_SQ>(cap); auto* inserted=data+index;
    auto* source=static_cast<Keyed_Text_SQ*>(value); Move_String_SQ(inserted->Text,source->Text); inserted->Key=source->Key;
    if(pos==v->Last) Move_Name_Dword_Records_JC(v->First,v->Last,data);
    else { Move_Name_Dword_Records_JC(v->First,pos,data); Move_Name_Dword_Records_JC(pos,v->Last,inserted+1); }
    gameobject::Destroy_Type_String_Records(v,0x28,0);
    v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x14037b120,leaf::Insert_Keyed_Text_Reallocate_SQ);
void Grow_Two_String_Records_SQ(void* self,U64 count,const U8* tag) {
    auto* v=static_cast<Vector<Record96_SQ>*>(self);
    if(count>0x2aaaaaaaaaaaaaaULL) Throw_Container_Length_RX();
    const auto old=v->size(); const auto cap=Grow_SQ(v->capacity(),count,0x2aaaaaaaaaaaaaaULL,true);
    auto* data=Allocate_SQ<Record96_SQ>(cap);
    // 0x14007ca40 ignores R9; preserve the byte explicitly as in 0x14007a015.
    const U8 unused_tag=*tag;
    auto* end=Default_Construct_Records_60_IY(self,data+old,count-old);
    (void)unused_tag;
    reimpl::original<void(*)(void*,void*,void*,void*)>(0x14007cb70)(self,v->First,v->Last,data);
    (void)end;
    if(v->First) { reimpl::original<void(*)(void*,void*,void*)>(0x140079530)(v->First,v->Last,self); Free_SQ(v); }
    v->First=data; v->Last=data+count; v->End=data+cap;
}
REIMPL_REPLACE(0x140079ee0,leaf::Grow_Two_String_Records_SQ);
void Assign_Pair16_Vector_SQ(void* self,void* first,void* last) {
    auto* v=static_cast<Vector<Pair16_SQ>*>(self); auto* in=static_cast<Pair16_SQ*>(first); auto* end=static_cast<Pair16_SQ*>(last);
    const U64 count=static_cast<U64>(end-in); U64 old=v->size();
    if(old<count) {
        if(v->capacity()<count) {
            if(count>0xfffffffffffffffULL) Throw_Container_Length_RX();
            const auto cap=Grow_SQ(v->capacity(),count,0xfffffffffffffffULL,true); old=0;
            if(v->First) { auto* stop=v->Last; for(auto* p=v->First;p!=stop;++p) reimpl::original<U32(*)(void*)>(0x1404bdf30)(p); Free_SQ(v); v->First=nullptr; v->Last=nullptr; v->End=nullptr; }
            auto* data=Allocate_SQ<Pair16_SQ>(cap); v->First=data; v->Last=data; v->End=data+cap;
        }
        auto* split=in+old; auto* out=v->First;
        for(;in!=split;++in,++out) reimpl::original<void*(*)(void*,const void*)>(0x1404bdf40)(out,in);
        out=v->Last;
        for(;in!=end;++in,++out) reimpl::original<void*(*)(void*,void*)>(0x1404bdf00)(out,in);
        v->Last=out;
    } else {
        auto* new_end=v->First+count; auto* out=v->First;
        for(;in!=end;++in,++out) reimpl::original<void*(*)(void*,const void*)>(0x1404bdf40)(out,in);
        auto* stop=v->Last; for(auto* p=new_end;p!=stop;++p) reimpl::original<U32(*)(void*)>(0x1404bdf30)(p);
        v->Last=new_end;
    }
}
REIMPL_REPLACE(0x1400f6000,leaf::Assign_Pair16_Vector_SQ);
void Assign_Reference_Vector_SQ(void* self,void* first,void* last) {
    auto* v=static_cast<Vector<void*>*>(self); auto** in=static_cast<void**>(first); auto** end=static_cast<void**>(last);
    const U64 count=static_cast<U64>(end-in); U64 old=v->size();
    if(old<count) {
        if(v->capacity()<count) {
            if(count>0x1fffffffffffffffULL) Throw_Container_Length_RX();
            const auto cap=Grow_SQ(v->capacity(),count,0x1fffffffffffffffULL,true); old=0;
            if(v->First) { auto** stop=v->Last; for(auto** p=v->First;p!=stop;++p) Release_SQ(*p); Free_SQ(v); v->First=nullptr; v->Last=nullptr; v->End=nullptr; }
            auto** data=static_cast<void**>(Allocate_Count_Qwords_IY(self,cap)); v->First=data; v->Last=data; v->End=data+cap;
        }
        auto** split=in+old; Copy_Reference_Pointers_OT(in,split,v->First); auto** out=v->Last;
        for(;split!=end;++split,++out) { *out=*split; Add_Ref_SQ(*split); }
        v->Last=out;
    } else {
        auto** new_end=v->First+count; Copy_Reference_Pointers_OT(in,end,v->First);
        auto** stop=v->Last; for(auto** p=new_end;p!=stop;++p) Release_SQ(*p); v->Last=new_end;
    }
}
REIMPL_REPLACE(0x140250830,leaf::Assign_Reference_Vector_SQ);
void* Insert_Weighted_Reference_Reallocate_SQ(void* self,void* position,void* value) {
    auto* v=static_cast<Vector<Weighted_Ref_SQ>*>(self); auto* pos=static_cast<Weighted_Ref_SQ*>(position); auto* src=static_cast<Weighted_Ref_SQ*>(value);
    const auto size=v->size(); const auto index=pos-v->First;
    if(size==0xfffffffffffffffULL) Throw_Container_Length_RX();
    const auto cap=Grow_SQ(v->capacity(),size+1,0xfffffffffffffffULL);
    auto* data=Allocate_SQ<Weighted_Ref_SQ>(cap); auto* inserted=data+index;
    inserted->Object=src->Object; Add_Ref_SQ(src->Object); inserted->Weight=src->Weight;
    if(pos==v->Last) { auto* out=data; for(auto* in=v->First;in!=v->Last;++in,++out) { out->Object=in->Object; Add_Ref_SQ(in->Object); out->Weight=in->Weight; } }
    else { Copy_Weighted_References_OD(self,v->First,pos,data); Copy_Weighted_References_OD(self,pos,v->Last,inserted+1); }
    if(v->First) { auto* stop=v->Last; for(auto* p=v->First;p!=stop;++p) Release_SQ(p->Object); Free_SQ(v); }
    v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x1406c6d00,leaf::Insert_Weighted_Reference_Reallocate_SQ);
void Grow_Owned40_Vector_SQ(void* self,U64 count) {
    auto* v=static_cast<Vector<Owned40_SQ>*>(self);
    if(count>0x666666666666666ULL) Throw_Container_Length_RX();
    const auto old=v->size(); const auto cap=Grow_SQ(v->capacity(),count,0x666666666666666ULL,true);
    auto* data=static_cast<Owned40_SQ*>(statics::Allocate<40>(self,cap));
    for(auto* out=data+old;out!=data+count;++out) { out->A=0; out->B=0; Clear_Pair16_Base(out->Owned); out->Tag=0; }
    Copy_Record40_Range_In_Place_QM(self,v->First,v->Last,data);
    return reimpl::original<void(*)(void*,void*,U64,U64)>(0x14068e6f0)(self,data,count,cap);
}
REIMPL_REPLACE(0x14068d400,leaf::Grow_Owned40_Vector_SQ);
void Grow_Name_Hash_Vector_SQ(void* self,U64 count) {
    auto* v=static_cast<Vector<Record64_SQ>*>(self);
    if(count>0x3ffffffffffffffULL) Throw_Container_Length_RX();
    const auto old=v->size(); const auto cap=Grow_SQ(v->capacity(),count,0x3ffffffffffffffULL,true);
    auto* data=static_cast<Record64_SQ*>(Allocate_Count_Records_64_IY(self,cap));
    for(auto* out=data+old;out!=data+count;++out) leaf::Construct_Player_Hint_Map_JH(out);
    auto* out=data; auto* stop=v->Last;
    for(auto* in=v->First;in!=stop;++in,++out) Copy_Name_Nested_Hash_QC(out,in);
    Reset_Name_Map_Vector_KZ(self,data,count,cap);
}
REIMPL_REPLACE(0x1404e1010,leaf::Grow_Name_Hash_Vector_SQ);

// Connection events are implemented in game/net/connection_events.cpp.
void Destroy_Render_Task_Lists_SQ(void* self) {engine::graphics::Destroy_Render_Task_Context(self);}
} // namespace leaf

namespace {
struct Vec3_SQ { float X,Y,Z; };
static_assert(sizeof(Vec3_SQ)==12); static_assert(offsetof(Vec3_SQ,X)==0); static_assert(offsetof(Vec3_SQ,Y)==4); static_assert(offsetof(Vec3_SQ,Z)==8);
// Effect anchor stride 0x54, frame +0x24, interpolation kind +0x28, ramps +0x44/+0x48.
struct Anchor_SQ { U8 Pad00[0x24]; std::int32_t Frame,Kind; U8 Pad2c[0x18]; float Rise,Fall; U8 Pad4c[8]; };
static_assert(sizeof(Anchor_SQ)==0x54); static_assert(offsetof(Anchor_SQ,Frame)==0x24); static_assert(offsetof(Anchor_SQ,Kind)==0x28); static_assert(offsetof(Anchor_SQ,Rise)==0x44); static_assert(offsetof(Anchor_SQ,Fall)==0x48);
struct Anchor_Owner_SQ { U8 Pad00[0x20]; Anchor_SQ* Anchors; std::int32_t Count; U8 Pad2c[0x7c]; Vec3_SQ Default; };
static_assert(offsetof(Anchor_Owner_SQ,Anchors)==0x20); static_assert(offsetof(Anchor_Owner_SQ,Count)==0x28); static_assert(offsetof(Anchor_Owner_SQ,Default)==0xa8);
struct Packed_Color_SQ { U8 Pad00[0x20]; void* Terrain; std::int32_t Mode; U8 Pad2c[4]; float NormalX,NormalY; U8 Pad38[0x6c]; Vec3_SQ Position; float Alpha; U8 Padb4[4]; Vec3_SQ Color; float AlternateAlpha; U8 Padc8[0x34]; U32 Packed; };
static_assert(offsetof(Packed_Color_SQ,Terrain)==0x20); static_assert(offsetof(Packed_Color_SQ,Mode)==0x28); static_assert(offsetof(Packed_Color_SQ,NormalX)==0x30); static_assert(offsetof(Packed_Color_SQ,NormalY)==0x34); static_assert(offsetof(Packed_Color_SQ,Position)==0xa4); static_assert(offsetof(Packed_Color_SQ,Alpha)==0xb0); static_assert(offsetof(Packed_Color_SQ,Color)==0xb8); static_assert(offsetof(Packed_Color_SQ,AlternateAlpha)==0xc4); static_assert(offsetof(Packed_Color_SQ,Packed)==0xfc);
struct Flare_SQ { float R,G,B,Radius; float OffsetX,OffsetY,OffsetZ; U32 Kind; };
static_assert(sizeof(Flare_SQ)==32);
static_assert(offsetof(Flare_SQ,R)==0); static_assert(offsetof(Flare_SQ,G)==4); static_assert(offsetof(Flare_SQ,B)==8); static_assert(offsetof(Flare_SQ,Radius)==12); static_assert(offsetof(Flare_SQ,OffsetX)==16); static_assert(offsetof(Flare_SQ,OffsetY)==20); static_assert(offsetof(Flare_SQ,OffsetZ)==24); static_assert(offsetof(Flare_SQ,Kind)==28);
// UI subobjects occupy +0x98 and +0x150; only their vtables are interpreted here.
struct Scrolling_UI_SQ { U8 Pad00[0x98]; U8 Bounds[0xb8]; U8 Image[0x158]; U8 Active,Enabled; };
static_assert(offsetof(Scrolling_UI_SQ,Bounds)==0x98); static_assert(offsetof(Scrolling_UI_SQ,Image)==0x150); static_assert(offsetof(Scrolling_UI_SQ,Active)==0x2a8); static_assert(offsetof(Scrolling_UI_SQ,Enabled)==0x2a9);
struct Bounds_Input_SQ { float Unused,Width,Height; };
static_assert(offsetof(Bounds_Input_SQ,Width)==4); static_assert(offsetof(Bounds_Input_SQ,Height)==8);
struct Dialog_Event_SQ { U32 Kind; U8 Pad04[4]; game_stl::String Button; };
static_assert(offsetof(Dialog_Event_SQ,Kind)==0); static_assert(offsetof(Dialog_Event_SQ,Button)==8);
// LineSubClass (RTTI 0x140865c98/0x140865d30/0x140865d40), fields from its clone constructor.
struct Line_SQ {
    void* Vtable; U8 Pad08[8]; void* Vtable10; U8 Pad18[8]; void* Vtable20;
    U8 Pad28[0xa0]; float Width; Vec3_SQ Start,End; U8 Pade4[0x30]; U8 Flag114; U8 Pad115[3]; U32 State,Kind; U8 Flag120; U8 Pad121[3]; float Color[4]; U8 Pad134[4]; U64 Value138,Value140;
    char Texture[0x400]; char Alternate[0x400]; U64 Value948,Value950,Value958,Value960; U32 Capacity; U8 Pad96c[4]; U64 Value970,Value978,Value980; U8 Pad988[4]; U32 Flags;
};
static_assert(sizeof(Line_SQ)==0x990);
static_assert(offsetof(Line_SQ,Vtable)==0); static_assert(offsetof(Line_SQ,Vtable10)==0x10); static_assert(offsetof(Line_SQ,Vtable20)==0x20); static_assert(offsetof(Line_SQ,Width)==0xc8); static_assert(offsetof(Line_SQ,Start)==0xcc); static_assert(offsetof(Line_SQ,End)==0xd8); static_assert(offsetof(Line_SQ,Flag114)==0x114); static_assert(offsetof(Line_SQ,State)==0x118); static_assert(offsetof(Line_SQ,Kind)==0x11c); static_assert(offsetof(Line_SQ,Flag120)==0x120); static_assert(offsetof(Line_SQ,Color)==0x124); static_assert(offsetof(Line_SQ,Value138)==0x138); static_assert(offsetof(Line_SQ,Value140)==0x140); static_assert(offsetof(Line_SQ,Texture)==0x148); static_assert(offsetof(Line_SQ,Alternate)==0x548); static_assert(offsetof(Line_SQ,Value948)==0x948); static_assert(offsetof(Line_SQ,Value950)==0x950); static_assert(offsetof(Line_SQ,Value958)==0x958); static_assert(offsetof(Line_SQ,Value960)==0x960); static_assert(offsetof(Line_SQ,Capacity)==0x968); static_assert(offsetof(Line_SQ,Value970)==0x970); static_assert(offsetof(Line_SQ,Value978)==0x978); static_assert(offsetof(Line_SQ,Value980)==0x980); static_assert(offsetof(Line_SQ,Flags)==0x98c);
}
namespace leaf {
void* Sample_Anchor_Position_SQ(void* self,void* result,std::int32_t frame) {
    auto* s=static_cast<Anchor_Owner_SQ*>(self); auto* out=static_cast<Vec3_SQ*>(result); Vec3_SQ value{};
    const auto count=s->Count;
    if(count==0) { *out=value; return out; }
    auto fallback=[&]() -> void* { out->X=s->Default.X; out->Y=s->Default.Y; out->Z=s->Default.Z; return out; };
    if(count==1) {
        if(!s->Anchors || !Resolve_Object_Location_SK(self,s->Anchors,&value,false)) return fallback();
    } else {
        std::int32_t i=0; while(s->Anchors[i].Frame<=frame) { ++i; if(i==count) { const auto index=count-1; if(index<0 || index>=count || !Resolve_Object_Location_SK(self,s->Anchors+index,&value,false)) return fallback(); *out=value; return out; } }
        auto* previous=s->Anchors+i-1; auto* next=s->Anchors+i;
        const auto numerator=static_cast<std::int32_t>(static_cast<U32>(frame)-static_cast<U32>(previous->Frame));
        const auto denominator=static_cast<std::int32_t>(static_cast<U32>(next->Frame)-static_cast<U32>(previous->Frame));
        const float t=Integrated_Ramp_CA(reinterpret_cast<std::uintptr_t>(self),static_cast<float>(numerator)/static_cast<float>(denominator),previous->Rise,next->Fall);
        if(previous->Kind==0) Interpolate_Hermite_Anchors_KS(self,previous,next,t,&value.X,0);
        else if(previous->Kind==1) Interpolate_Effect_Anchors_CM(self,previous,next,t,&value.X,0);
        else if(previous->Kind==2 && !Resolve_Object_Location_SK(self,previous,&value,false)) value=s->Default;
    }
    out->X=value.X; out->Z=value.Z; out->Y=value.Y; return out;
}
REIMPL_REPLACE(0x14049de50,leaf::Sample_Anchor_Position_SQ);
void Update_Packed_Color_SQ(void* self) {static_cast<engine::graphics::Terrain_Shadow_Blob*>(self)->Update_Color();}
// Native implementation registered by terrain_shadow.cpp.
void Parse_Lens_Flare_Entries_SQ(void* self,void* cursor){engine::graphics::Parse_Lens_Flare(self,cursor);}
REIMPL_REPLACE(0x1404831a0,leaf::Parse_Lens_Flare_Entries_SQ);
void Update_Scrolling_Image_SQ(void* self,void* input) {
    engine::ui::Update_Custom_Image(self,input);
}
REIMPL_REPLACE(0x1401ebb60,leaf::Update_Scrolling_Image_SQ);
void Invade_Dialog_Callback_SQ(void* event) {
    auto* e=static_cast<Dialog_Event_SQ*>(event);
    if(!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11514))) return;
    if(e->Kind) {
        if(e->Kind!=1) return;
        if(e->Button.Size==6 && std::memcmp(e->Button.c_str(),"IDC_OK",6)==0) {
            auto* invasion = events::Create_Single_Invasion(
                *reimpl::at<GameObjectClass*>(0x140a61ef0), *reimpl::at<GameObjectClass*>(0x140a61ef8));
            Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), invasion);
        }
    }
    if(*reimpl::at<U8>(0x140a61ee8)) { Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11514),1); *reimpl::at<U8>(0x140a61ee8)=0; *reimpl::at<std::int32_t>(0x140a11514)=-1; }
}
REIMPL_REPLACE(0x1400a7de0,leaf::Invade_Dialog_Callback_SQ);
void* Clone_Line_SQ(void* self) {
    return engine::graphics::Clone_Line_Sub(self);
}
REIMPL_REPLACE(0x14037e930,leaf::Clone_Line_SQ);
} // namespace leaf

namespace {
struct Thread_Name_SQ { U32 Id; U8 Pad04[4]; game_stl::String Name; };
static_assert(sizeof(Thread_Name_SQ)==40); static_assert(offsetof(Thread_Name_SQ,Id)==0); static_assert(offsetof(Thread_Name_SQ,Name)==8);
struct Thread_Receiver_SQ { U8 Pad00[0x30]; void* Receiver; };
static_assert(offsetof(Thread_Receiver_SQ,Receiver)==0x30);
struct Debug_Packet_SQ { U8 Pad00[0x18]; U32 Id; };
static_assert(offsetof(Debug_Packet_SQ,Id)==0x18);
struct Vertex_Stream_SQ { void* Buffer; U32 Unused,First,Count; U8 Pad14[4]; U32 Format; };
static_assert(offsetof(Vertex_Stream_SQ,Buffer)==0); static_assert(offsetof(Vertex_Stream_SQ,First)==12); static_assert(offsetof(Vertex_Stream_SQ,Count)==16); static_assert(offsetof(Vertex_Stream_SQ,Format)==24);
struct Skin_Mesh_SQ { std::int32_t Count; U8 Pad04[4]; Vec3_SQ* Positions; Vec3_SQ* Normals; float (*UV)[2]; U8* Matrices; };
static_assert(offsetof(Skin_Mesh_SQ,Count)==0); static_assert(offsetof(Skin_Mesh_SQ,Positions)==8); static_assert(offsetof(Skin_Mesh_SQ,Normals)==16); static_assert(offsetof(Skin_Mesh_SQ,UV)==24); static_assert(offsetof(Skin_Mesh_SQ,Matrices)==32);
struct Stream_Table_SQ { U32 Format; U8 Pad04[4]; void*** Buffers; };
static_assert(offsetof(Stream_Table_SQ,Format)==0); static_assert(offsetof(Stream_Table_SQ,Buffers)==8);
struct Index_Table_SQ { void*** Buffers; };
static_assert(offsetof(Index_Table_SQ,Buffers)==0);
struct Draw_Counter_SQ { float Draws; U8 Pad04[0x1c]; float Vertices; U8 Pad24[0xc]; };
static_assert(sizeof(Draw_Counter_SQ)==0x30); static_assert(offsetof(Draw_Counter_SQ,Draws)==0); static_assert(offsetof(Draw_Counter_SQ,Vertices)==0x20);
}
namespace leaf {
void Insert_Reversed_References_SQ(void* self,void* position,void* reverse_first,void* reverse_last) {
    auto* v=static_cast<Vector<void*>*>(self); auto** pos=static_cast<void**>(position); auto** from=static_cast<void**>(reverse_first); auto** until=static_cast<void**>(reverse_last);
    const auto count=static_cast<U64>(from-until); if(!count) return;
    auto** old_first=v->First; auto** old_last=v->Last;
    auto reverse_copy=[&](void** out) { while(from!=until) { --from; *out=*from; Add_Ref_SQ(*from); ++out; } return out; };
    if(static_cast<U64>(v->End-old_last)<count) {
        const auto size=static_cast<U64>(old_last-old_first); constexpr U64 maximum=0x1fffffffffffffffULL;
        if(count>maximum-size) Throw_Container_Length_RX();
        const auto total=size+count; const auto cap=Grow_SQ(v->capacity(),total,maximum,true);
        auto** data=static_cast<void**>(Allocate_Count_Qwords_IY(self,cap)); const auto index=pos-old_first;
        reverse_copy(data+index);
        auto** out=data;
        if(count==1 && pos==old_last) { for(auto** p=old_first;p!=old_last;++p,++out) { *out=*p; Add_Ref_SQ(*p); } }
        else { for(auto** p=old_first;p!=pos;++p,++out) { *out=*p; Add_Ref_SQ(*p); } out=data+index+count; for(auto** p=pos;p!=old_last;++p,++out) { *out=*p; Add_Ref_SQ(*p); } }
        Reset_RefCount_Vector_MT(self,data,total,cap);
    } else if(count<static_cast<U64>(old_last-pos)) {
        auto** split=old_last-count; v->Last=Copy_Lua_References_NA(self,split,old_last,old_last);
        while(split!=pos) { --split; auto* current=split[count]; auto* value=*split; if(current!=value) { if(current) { Release_SQ(current); value=*split; } split[count]=value; Add_Ref_SQ(value); } }
        for(auto** p=pos;p!=pos+count;++p) Release_SQ(*p);
        reverse_copy(pos);
    } else {
        v->Last=Copy_Lua_References_NA(self,pos,old_last,pos+count);
        for(auto** p=pos;p!=old_last;++p) Release_SQ(*p);
        reverse_copy(pos);
    }
}
REIMPL_REPLACE(0x1406519b0,leaf::Insert_Reversed_References_SQ);
void Process_Thread_Names_SQ(void* self,void* packet,void* reader) {
    using Read=U32(*)(void*,U32);
    reimpl::original<Read>(0x1402043b0)(reader,32); const auto count=static_cast<std::int32_t>(reimpl::original<Read>(0x1402043b0)(reader,32));
    Vector<Thread_Name_SQ> names{};
    for(std::int32_t i=0;i<count;++i) {
        const auto next=names.size()+1;
        if(next>names.capacity()) Grow_Keyed_Text_SL(&names,next);
        else { auto* item=names.Last; item->Id=0; item->Name.Pointer=nullptr; item->Name.Size=0; item->Name.Capacity=15; ++names.Last; }
        auto* item=names.Last-1; item->Id=reimpl::original<Read>(0x1402043b0)(reader,32);
        reimpl::original<void(*)(void*,void*)>(0x140204930)(reader,&item->Name);
        Debug_Printf("LuaNetworkDebuggerClass::Process_Threads_Response -- Thread: %d, Name: %s\012",item->Id,item->Name.c_str());
    }
    auto* receiver=static_cast<Thread_Receiver_SQ*>(self)->Receiver;
    if(receiver) {
        // Signature from call site: RCX receiver, EDX packet id, R8 vector, return ignored.
        using Notify=void(*)(void*,U32,void*); (*static_cast<Notify**>(receiver))[7](receiver,static_cast<Debug_Packet_SQ*>(packet)->Id,&names);
    }
    if(names.First) { auto* stop=names.Last; for(auto* p=names.First;p!=stop;++p) game_stl::Tidy(&p->Name); Free_SQ(&names); }
}
REIMPL_REPLACE(0x14024f950,leaf::Process_Thread_Names_SQ);
std::uintptr_t Draw_Stream_Passes_SQ(std::int32_t stream,U32 first,std::int32_t indices,U32 start_index,U32 vertex_count,U32 primitive_count,std::int32_t primitive,void* effect) {
    return engine::graphics::Draw_Pooled_Effect_Range(stream,first,indices,start_index,vertex_count,primitive_count,primitive,effect);
}
REIMPL_REPLACE(0x140180730,leaf::Draw_Stream_Passes_SQ);
void Draw_Skinned_Mesh_SQ(void* self,void* indices,U32 count) {engine::graphics::Draw_Indexed_Mesh_Snapshot(self,indices,count);}
} // namespace leaf

namespace {
// alSimpleScene and its ReferenceListClass<alRenderable> member, from destructor stores.
struct Scene_Node_SQ { void* Prev; Scene_Node_SQ* Next; void* List; void* Object; };
static_assert(offsetof(Scene_Node_SQ,Next)==8); static_assert(offsetof(Scene_Node_SQ,Object)==24);
struct Scene_List_SQ { void* Vtable; Scene_Node_SQ Sentinel; };
static_assert(offsetof(Scene_List_SQ,Vtable)==0); static_assert(offsetof(Scene_List_SQ,Sentinel)==8);
struct Simple_Scene_SQ { void* Vtable; U8 Pad08[8]; void* Vtable10; U8 Pad18[8]; void* Vtable20; U8 Pad28[0x1f8]; Scene_List_SQ Objects; U8 Pad248[0x28]; void* ObserverA; void* ObserverB; void* Resource; };
static_assert(offsetof(Simple_Scene_SQ,Vtable)==0); static_assert(offsetof(Simple_Scene_SQ,Vtable10)==16); static_assert(offsetof(Simple_Scene_SQ,Vtable20)==32); static_assert(offsetof(Simple_Scene_SQ,Objects)==0x220); static_assert(offsetof(Simple_Scene_SQ,ObserverA)==0x270); static_assert(offsetof(Simple_Scene_SQ,ObserverB)==0x278); static_assert(offsetof(Simple_Scene_SQ,Resource)==0x280);
struct Scene_Renderable_SQ { void* Vtable; U8 Pad08[8]; U8 Membership[16]; U8 Observable[0x90]; void* Scene; };
static_assert(offsetof(Scene_Renderable_SQ,Membership)==0x10); static_assert(offsetof(Scene_Renderable_SQ,Observable)==0x20); static_assert(offsetof(Scene_Renderable_SQ,Scene)==0xb0);
struct Choice_Node_SQ { Choice_Node_SQ* Left; Choice_Node_SQ* Parent; Choice_Node_SQ* Right; U8 Color,Nil; U8 Pad1a[2]; std::int32_t Key; float Weight; U8 Pad24[4]; };
static_assert(sizeof(Choice_Node_SQ)==0x28); static_assert(offsetof(Choice_Node_SQ,Left)==0); static_assert(offsetof(Choice_Node_SQ,Parent)==8); static_assert(offsetof(Choice_Node_SQ,Right)==16); static_assert(offsetof(Choice_Node_SQ,Color)==24); static_assert(offsetof(Choice_Node_SQ,Nil)==25); static_assert(offsetof(Choice_Node_SQ,Key)==28); static_assert(offsetof(Choice_Node_SQ,Weight)==32);
struct Choice_Tree_SQ { Choice_Node_SQ* Head; U64 Size; };
struct Choice_Location_SQ { Choice_Node_SQ* Parent; U32 Left; U32 Padding; };
static_assert(offsetof(Choice_Tree_SQ,Head)==0); static_assert(offsetof(Choice_Tree_SQ,Size)==8); static_assert(offsetof(Choice_Location_SQ,Parent)==0); static_assert(offsetof(Choice_Location_SQ,Left)==8);
struct Choice_Config_SQ { U8 Pad00[0x68]; U8 Special; U8 Pad69[15]; float WeightA,WeightB; U8 Pad80[0x18]; U32 OutputA[4]; U8 Pada8[16]; U32 OutputB[4]; };
static_assert(offsetof(Choice_Config_SQ,Special)==0x68); static_assert(offsetof(Choice_Config_SQ,WeightA)==0x78); static_assert(offsetof(Choice_Config_SQ,WeightB)==0x7c); static_assert(offsetof(Choice_Config_SQ,OutputA)==0x98); static_assert(offsetof(Choice_Config_SQ,OutputB)==0xb8);
struct Choice_SQ { U8 Pad00[16]; Choice_Config_SQ* Config; void* A; void* B; U8 Pad28[0x30]; void* SelectedA; void* SelectedB; U8 Pad68[0x50]; std::int32_t State,Previous; };
static_assert(offsetof(Choice_SQ,Config)==16); static_assert(offsetof(Choice_SQ,A)==24); static_assert(offsetof(Choice_SQ,B)==32); static_assert(offsetof(Choice_SQ,SelectedA)==0x58); static_assert(offsetof(Choice_SQ,SelectedB)==0x60); static_assert(offsetof(Choice_SQ,State)==0xb8); static_assert(offsetof(Choice_SQ,Previous)==0xbc);
Choice_Node_SQ* Next_Choice_SQ(Choice_Node_SQ* node) {
    if(!node->Right->Nil) { node=node->Right; while(!node->Left->Nil) node=node->Left; return node; }
    auto* parent=node->Parent; while(!parent->Nil && node==parent->Right) { node=parent; parent=parent->Parent; } return parent;
}
}
namespace leaf {
void* Destroy_Simple_Scene_SQ(void* self){return engine::graphics::Destroy_Simple_Scene(self);}
REIMPL_REPLACE(0x1401b2770,leaf::Destroy_Simple_Scene_SQ);
void Select_Weighted_State_SQ(void* self,U32* out_a,U32* out_b) {
    auto* s=static_cast<Choice_SQ*>(self); std::int32_t state=4;
    if(s->State==4 || reimpl::original<U8(*)(void*)>(0x1403223c0)(audio::Speech_Conversation_Field<void,0x10>())!=1 || !s->Config->Special) {
        Choice_Tree_SQ tree{static_cast<Choice_Node_SQ*>(game_stl::Game_New(40)),0}; auto* head=tree.Head;
        head->Left=head; head->Parent=head; head->Right=head; head->Color=1; head->Nil=1;
        for(std::int32_t key=1;key<=3;++key) {
            Choice_Location_SQ location{tree.Head->Parent,0,0}; auto* candidate=tree.Head; auto* scan=location.Parent;
            while(!scan->Nil) { location.Parent=scan; location.Left=scan->Key>=key; if(location.Left) { candidate=scan; scan=scan->Left; } else scan=scan->Right; }
            if(candidate->Nil || candidate->Key>key) {
                if(tree.Size==0x666666666666666ULL) Throw_Vector_Too_Long_RZ();
                auto* node=static_cast<Choice_Node_SQ*>(game_stl::Game_New(40)); node->Key=key; node->Weight=0; node->Left=tree.Head; node->Parent=tree.Head; node->Right=tree.Head; node->Color=0; node->Nil=0;
                candidate=static_cast<Choice_Node_SQ*>(Insert_Tree_Node_QI(&tree,&location,node));
            }
            candidate->Weight=key==1 ? s->Config->WeightA : key==2 ? s->Config->WeightB : 1.0f-(s->Config->WeightB+s->Config->WeightA);
        }
        Erase_Signed_Key_MV(&tree,&s->Previous); float sum=0;
        for(auto* p=tree.Head->Left;p!=tree.Head;p=Next_Choice_SQ(p)) sum=sum+p->Weight;
        float random=leaf_h::Random_Float_Between(0,sum); state=3;
        for(auto* p=tree.Head->Left;p!=tree.Head;p=Next_Choice_SQ(p)) { random=random-p->Weight; if(random<=0) { if(p->Key) state=p->Key; break; } }
        s->Previous=state; auto* p=tree.Head->Parent;
        while(!p->Nil) { foundation::Erase_Trivial_Tree28(&tree,&tree,p->Right); auto* next=p->Left; game_stl::Game_Delete(p,40); p=next; }
        game_stl::Game_Delete(tree.Head,40);
    }
    if(state>=1 && state<=4) {
        *out_a=s->Config->OutputA[state-1]; *out_b=s->Config->OutputB[state==1 ? 1 : state==2 ? 0 : state-1];
        s->SelectedA=state==1 ? s->A : state==2 ? s->B : nullptr; s->SelectedB=state==1 ? s->B : state==2 ? s->A : nullptr;
    }
    s->State=state;
}
REIMPL_REPLACE(0x1406ac1b0,leaf::Select_Weighted_State_SQ);
}

namespace {
struct Story_Owner_SQ { U8 Pad00[0x638]; void* Player; };
static_assert(offsetof(Story_Owner_SQ,Player)==0x638);
struct Invade_Reward_SQ { U8 Pad00[0x50]; game_stl::String Planet,Filter; U8 Pad90[0x198]; Story_Owner_SQ* Owner; };
static_assert(offsetof(Invade_Reward_SQ,Planet)==0x50); static_assert(offsetof(Invade_Reward_SQ,Filter)==0x70); static_assert(offsetof(Invade_Reward_SQ,Owner)==0x228);
struct Mode_Objects_SQ { U8 Pad00[0x18]; void* Objects; };
static_assert(offsetof(Mode_Objects_SQ,Objects)==0x18);
struct Named_Type_SQ { U8 Pad00[0xf8]; game_stl::String Name; };
static_assert(offsetof(Named_Type_SQ,Name)==0xf8);
struct Path_Owner_SQ { U8 Pad00[0xa8]; void* PathData; };
struct Path_Controller_SQ { U8 Pad00[0x28]; Path_Owner_SQ* Owner; };
struct Path_Record_SQ { Vec3_SQ Position,Angles; float Speed; U8 Pad1c[0x14]; float Time; };
struct Path_Cursor_SQ { U8 Pad00[0x18]; U8 Records[0x48]; std::int32_t Index; };
static_assert(offsetof(Path_Owner_SQ,PathData)==0xa8); static_assert(offsetof(Path_Controller_SQ,Owner)==0x28); static_assert(offsetof(Path_Record_SQ,Position)==0); static_assert(offsetof(Path_Record_SQ,Angles)==12); static_assert(offsetof(Path_Record_SQ,Speed)==24); static_assert(offsetof(Path_Record_SQ,Time)==48); static_assert(offsetof(Path_Cursor_SQ,Records)==24); static_assert(offsetof(Path_Cursor_SQ,Index)==96);
}
namespace leaf {
void Reward_Invade_Planet_SQ(void* self) {
    auto* reward = static_cast<Invade_Reward_SQ*>(self);
    if (!reward->Planet.Size) return;
    const char* name = reward->Planet.c_str();
    Story_Log_Printf_NL("STORY REWARD - Invade planet %.400s\r\n", name);
    auto* mode = *engine::modes::Manager_Field<Mode_Objects_SQ*,0x38>();
    if (!mode || !mode->Objects || !reward->Owner || !reward->Owner->Player) return;
    auto* type = Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(), name);
    auto* planets = static_cast<DynamicVectorClass<GameObjectClass*>*>(
        Collect_Objects_Of_Type_BQ(mode->Objects, type, nullptr));
    if (!planets->Count() || !(*planets)[0]) {
        Story_Log_Printf_NL("INVADE PLANET - Unable to find planet %.400s\r\n", name);
        return;
    }
    auto* target = (*planets)[0];
    auto* player = reward->Owner->Player;
    auto* units = static_cast<DynamicVectorClass<void*>*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(target));
    if (!units || Child_Id_Lookup_Then_Flag_Clear(target, player, 0)) return;
    for (int i = 0; i < units->Count(); ++i) {
        void* unit = (*units)[i];
        if (!unit || !Child_Id_Lookup_Then_Flag_Clear(unit, player, 0)) continue;
        foundation::OwnedTrivialVector<GameObjectClass*> contained;
        Append_Contained_Objects_CF(unit, contained.Storage(), 0);
        for (int j = 0; j < contained.Count(); ++j) {
            auto* object = contained[j];
            if (!object || (static_cast<std::uint16_t>(object->Unknown330[3]) >> 8) == 0xff) continue;
            auto* transport = object->Get_Interface(5);
            if (!transport || !object->TransportData) continue;
            auto* company = static_cast<Named_Type_SQ*>(gameobject::Transport_Definition(transport, object));
            const auto& filter = reward->Filter;
            if (filter.Size) {
                if (!company) continue;
                if (filter.Size != company->Name.Size || std::memcmp(filter.c_str(), company->Name.c_str(), filter.Size)) {
                    Story_Log_Printf_NL("INVADE PLANET - %.400s does not match %.400s\r\n", company->Name.c_str(), filter.c_str());
                    continue;
                }
            }
            // The story reward requires interface 19 and its slot 39 predicate.
            auto* behavior = object->Get_Interface(19);
            if (!behavior) continue;
            Add_Ref_SQ(behavior);
            std::unique_ptr<void, decltype(&Release_SQ)> held(behavior, Release_SQ);
            using Ready = U8(*)(void*);
            if ((*static_cast<Ready**>(behavior))[39](behavior) != 1) continue;
            Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), events::Create_Single_Invasion(object, target));
            return;
        }
    }
}
REIMPL_REPLACE(0x14045f5c0,leaf::Reward_Invade_Planet_SQ);
bool Interpolate_Path_SQ(void* self,void* path,U32 tick,const float* position,const float* angles,float speed,float* out_position,float* out_angles,float* out_speed) {
    if(!path || !static_cast<Path_Controller_SQ*>(self)->Owner->PathData) return false;
    auto* cursor=static_cast<Path_Cursor_SQ*>(path); float direction[2]; Degrees_To_Cos_Sin_LB_Entry(angles,direction);
    auto copy_angles=[&] { for(int k=0;k<3;++k) out_angles[k]=angles[k]; };
    auto extrapolate=[&] { out_position[2]=position[2]+0.0f; out_position[1]=direction[1]*speed+position[1]; out_position[0]=direction[0]*speed+position[0]; copy_angles(); *out_speed=speed; };
    auto finished=[&] { return leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(path)); };
    auto record=[&](std::int32_t index) { return static_cast<Path_Record_SQ*>(reinterpret_cast<void*>(reinterpret_cast<LocomotorSubObject*>(cursor->Records)->Key_Or_Default(static_cast<std::uint32_t>(index)))); };
    if(finished()) { for(int k=0;k<3;++k) out_position[k]=position[k]; copy_angles(); *out_speed=speed; return true; }
    const float time=static_cast<float>(tick);
    while(time>record(static_cast<std::int32_t>(static_cast<U32>(cursor->Index)+1))->Time) { Advance_Progress_SG(path); if(finished()) { extrapolate(); return true; } }
    auto* a=record(cursor->Index); auto* b=record(static_cast<std::int32_t>(static_cast<U32>(cursor->Index)+1)); const float delta=b->Time-a->Time;
    // COMISS zero,delta; JB includes unordered in the interpolation path.
    if(0.0f>=delta) { Advance_Progress_SG(path); extrapolate(); return true; }
    float t=(time-a->Time)/delta; if(0.0f>t) t=0; else t=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(1),_mm_set_ss(t)));
    if(a->Position.X==b->Position.X && a->Position.Y==b->Position.Y && a->Position.Z==b->Position.Z) {
        for(int k=0;k<3;++k) out_position[k]=position[k]; *out_speed=0;
        // Original stack reserves 16 and 184 bytes for the two angle records.
        alignas(16) U8 first[16],second[184]; float zero[3]{};
        Direction_To_Euler_BV(first,zero,&a->Angles); zero[0]=0; zero[1]=0; zero[2]=0; Direction_To_Euler_BV(second,zero,&b->Angles);
        auto* difference=Subtract_Euler_Once_CE(reinterpret_cast<float*>(second),zero,reinterpret_cast<float*>(first));
        zero[2]=t*::Wrap_Degrees_180(difference[2]); zero[0]=0; zero[1]=0;
        float result[3]; Angle_Vec3_Add_Entry(reinterpret_cast<float*>(first),result,zero);
        out_angles[0]=result[0]; out_angles[2]=result[2]; out_angles[1]=result[1]; return true;
    }
    const float t2=t*t,t3=t*t2; float tangent_a[2],tangent_b[2]; Vec3_SQ direction3=a->Angles;
    normalize_constraint_vector(&direction3.X); tangent_a[1]=a->Speed*direction3.Y*delta; tangent_a[0]=a->Speed*direction3.X*delta;
    direction3=b->Angles; normalize_constraint_vector(&direction3.X); tangent_b[1]=b->Speed*direction3.Y*delta; tangent_b[0]=b->Speed*direction3.X*delta;
    float coefficients[2][4]; auto* m=behaviors::Locomotor_Curve_Basis();
    for(int axis=0;axis<2;++axis) for(int row=3;row>=0;--row) { const float p=axis ? a->Position.Y : a->Position.X,q=axis ? b->Position.Y : b->Position.X; coefficients[axis][row]=((p*m[row*4]+q*m[row*4+1])+tangent_a[axis]*m[row*4+2])+tangent_b[axis]*m[row*4+3]; }
    out_position[0]=((coefficients[0][1]*t+coefficients[0][0])+coefficients[0][2]*t2)+coefficients[0][3]*t3; out_position[2]=position[2];
    float velocity[3]; for(int axis=0;axis<2;++axis) velocity[axis]=((coefficients[axis][2]*2.0f*t+coefficients[axis][1])+coefficients[axis][3]*3.0f*t2)/delta;
    out_position[1]=(((((coefficients[1][1]*t+a->Position.Y*m[0])+b->Position.Y*m[1])+tangent_a[1]*m[2])+tangent_b[1]*m[3])+coefficients[1][2]*t2)+coefficients[1][3]*t3;
    using Sqrt=float(*)(float); const float length=foundation::Square_Root(velocity[1]*velocity[1]+velocity[0]*velocity[0]);
    if(length>(0x1.a36e2ep-14f)) { alignas(16) U8 result[184]; float zero[3]{}; velocity[2]=0; auto* result_angles=static_cast<float*>(Direction_To_Euler_BV(result,zero,velocity)); for(int k=0;k<3;++k) out_angles[k]=result_angles[k]; } else copy_angles();
    *out_speed=foundation::Square_Root((velocity[1]*velocity[1]+velocity[0]*velocity[0])+0.0f); return true;
}
REIMPL_REPLACE(0x140641010,leaf::Interpolate_Path_SQ);
}

namespace {
// Galactic command bar and the player/type fields read by 0x140317d00.
struct Command_Special_SQ { U8 Pad00[0x1de4]; std::int32_t Index; };
struct Command_Type_SQ { game_stl::String Name; U8 Pad20[0xeb]; U8 UsesCandidate; U8 Pad10c[0x29fc]; Command_Special_SQ* Special; };
struct Command_Player_SQ { U8 Pad00[0x4c]; U32 Id; U8 Pad50[0x18]; Command_Type_SQ* Type; U8 Pad70[0x260]; std::int32_t Active; U8 Pad2d4[0xc8]; U8 CanAct; U8 Pad39d[0x23]; U8 Suppress; };
struct Command_Mode_State_SQ { U8 Pad00[32]; U8 Locked; };
struct Command_Mode_SQ { void* Vtable; U8 Pad08[16]; void* Objects; U8 Pad20[8]; Command_Mode_State_SQ* State; void* Action; U8 Pad38[0x130]; std::int32_t Count; };
struct Command_Selection_SQ { U8 Pad00[0x58]; U32 OwnerId; };
struct Command_Gadget_SQ { void* Vtable; U8 Pad08[0xa4]; U32 StateA; U8 Padb0[4]; U32 StateB; U8 Padb8[8]; U8 Flags; };
struct Command_Bar_SQ { U8 Pad00[0x2060]; U8 Selection[4]; U8 Pad2064; U8 Pending; U8 Pad2066[2]; std::int32_t Count; U8 Pad206c[0x44]; U8 Allowed; U8 Pad20b1[0x657]; game_stl::String Factions[3]; };
struct Command_Status_Type_SQ { U8 Pad00[0x4d]; U8 Disabled; };
struct Command_Status_SQ { U8 Pad00[32]; Command_Status_Type_SQ* Type; float Value; U8 Pad2c[0x42]; U8 Disabled; };
struct Command_Object_SQ { U8 Pad00[0x333]; std::int8_t Secondary; U8 Pad334[7]; std::int8_t Primary; };
static_assert(offsetof(Command_Special_SQ,Index)==0x1de4);
static_assert(offsetof(Command_Type_SQ,Name)==0); static_assert(offsetof(Command_Type_SQ,UsesCandidate)==0x10b); static_assert(offsetof(Command_Type_SQ,Special)==0x2b08);
static_assert(offsetof(Command_Player_SQ,Id)==0x4c); static_assert(offsetof(Command_Player_SQ,Type)==0x68); static_assert(offsetof(Command_Player_SQ,Active)==0x2d0); static_assert(offsetof(Command_Player_SQ,CanAct)==0x39c); static_assert(offsetof(Command_Player_SQ,Suppress)==0x3c0);
static_assert(offsetof(Command_Mode_State_SQ,Locked)==32); static_assert(offsetof(Command_Mode_SQ,Vtable)==0); static_assert(offsetof(Command_Mode_SQ,Objects)==24); static_assert(offsetof(Command_Mode_SQ,State)==40); static_assert(offsetof(Command_Mode_SQ,Action)==48); static_assert(offsetof(Command_Mode_SQ,Count)==0x168);
static_assert(offsetof(Command_Selection_SQ,OwnerId)==0x58); static_assert(offsetof(Command_Gadget_SQ,Vtable)==0); static_assert(offsetof(Command_Gadget_SQ,StateA)==0xac); static_assert(offsetof(Command_Gadget_SQ,StateB)==0xb4); static_assert(offsetof(Command_Gadget_SQ,Flags)==0xc0);
static_assert(offsetof(Command_Bar_SQ,Selection)==0x2060); static_assert(offsetof(Command_Bar_SQ,Pending)==0x2065); static_assert(offsetof(Command_Bar_SQ,Count)==0x2068); static_assert(offsetof(Command_Bar_SQ,Allowed)==0x20b0); static_assert(offsetof(Command_Bar_SQ,Factions)==0x2708);
static_assert(offsetof(Command_Status_Type_SQ,Disabled)==0x4d); static_assert(offsetof(Command_Status_SQ,Type)==32); static_assert(offsetof(Command_Status_SQ,Value)==40); static_assert(offsetof(Command_Status_SQ,Disabled)==0x6e); static_assert(offsetof(Command_Object_SQ,Secondary)==0x333); static_assert(offsetof(Command_Object_SQ,Primary)==0x33b);
void Reset_Command_Gadget_SQ(Command_Gadget_SQ* g) { g->Flags&=0xef; g->StateB=0; g->StateA=0; }
// Signature from the slot-16 sites in 0x140317d00: RCX gadget, DL/EDX disable;
// R8 is the loaded vtable at 0x140317eb8, 0x140318568 and the analogous sites.
void Disable_Command_Gadget_SQ(Command_Gadget_SQ* g,U8 disabled) { using Fn=void(*)(void*,U8,void*); (*reinterpret_cast<Fn**>(g))[16](g,disabled,g->Vtable); }
// Signature from call sites 0x140317ee0/140318114/1403184a2: RCX gadget, XMM1 progress, R8D=0.
void Command_Progress_SQ(Command_Gadget_SQ* g,float progress) { using Fn=void(*)(void*,float,U32); (*reinterpret_cast<Fn**>(g))[30](g,progress,0); }
}
namespace leaf {
void Update_Galactic_Command_Bar_SQ(void* self) {
    auto* s=static_cast<Command_Bar_SQ*>(self); auto current_mode=[] { return *engine::modes::Manager_Field<Command_Mode_SQ*,0x38>(); };
    auto* mode=current_mode(); Command_Mode_SQ* campaign=nullptr;
    // Signature from call site 0x140317d4b: RCX mode; EAX kind read.
    using Kind=std::int32_t(*)(void*); if(mode && (*reinterpret_cast<Kind**>(mode))[28](mode)==2) campaign=mode;
    const auto disabled=Byte_30_Of_Ptr_1F0_Or_Zero(current_mode()); auto* manager=engine::modes::Manager_Field<void,0x0>(); auto* table=::players::Primary_Field<void>();
    void* selected=leaf_c::Item_After_Match(static_cast<leaf_c::PointerArrayOwner*>(manager),mode);
    auto player=[&] { return static_cast<Command_Player_SQ*>(Current_Pointer(table)); }; auto* owner=player(); void* candidate=nullptr; std::int32_t index=-1;
    if(owner->Type->Special) index=owner->Type->Special->Index;
    else if(owner->Type->UsesCandidate==1) {
        float point[3]{}; auto* objects=static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX(current_mode()->Objects,0x5c,-1,-1,point,0,0x7fffffff,-1));
        for(std::int32_t i=0;i<objects->ActiveCount;++i) { auto* object=objects->Vector[i]; if(object && Child_Id_Lookup_Then_Flag_Clear(object,owner,0)==1) { candidate=object; break; } }
    }
    auto* selection=static_cast<Command_Selection_SQ*>(Find_Next_Mode_Object_PE(manager)); const bool same=selection && selection->OwnerId==owner->Id;
    auto gadget=[](U32 id) { return static_cast<Command_Gadget_SQ*>(engine::ui::Named_Binding(static_cast<std::int32_t>(id))); };
    auto* g=gadget(0xe5);
    if(selected && !same) { Disable_Command_Gadget_SQ(g,1); Set_Pointer_Slot_RX(g,nullptr,0); Command_Progress_SQ(g,1); }
    else {
        void* found=index>=0 ? reimpl::original<void*(*)(void*,U32,std::int32_t)>(0x14035e4d0)(mode,owner->Id,index) : nullptr;
        // Signature from call site 0x14031802a: RCX mode, EDX owner id, RAX object.
        using Query=void*(*)(void*,U32); void* gate=mode ? (*reinterpret_cast<Query**>(mode))[68](mode,owner->Id) : nullptr;
        const bool enabled=!gate || Singleton_Gate_Check_Entry(gate);
        if((!found && !candidate) || disabled || !enabled) { Disable_Command_Gadget_SQ(g,1); Set_Pointer_Slot_RX(g,nullptr,0); Command_Progress_SQ(g,1); }
        else {
            float progress;
            if(found) { progress=reimpl::original<float(*)(void*,U32,std::int32_t)>(0x14035e510)(campaign,owner->Id,index); candidate=found; }
            else { auto* status=static_cast<Command_Status_SQ*>(reimpl::original<void*(*)(void*)>(0x140394e60)(candidate)); progress=(!status || (status->Type && status->Type->Disabled==1 && status->Value<=0) || status->Disabled) ? 0 : reimpl::original<float(*)(void*,void*)>(0x1402814e0)(player(),status); }
            Set_Pointer_Slot_RX(g,candidate,0); Disable_Command_Gadget_SQ(g,progress<1); if(!(progress>0)) progress=1; Command_Progress_SQ(g,progress);
        }
    }
    U32 texture_index=3;
    for(U32 i=0;i<3;++i) { auto& name=player()->Type->Name; if(name.Size==s->Factions[i].Size && !std::memcmp(name.c_str(),s->Factions[i].c_str(),name.Size)) { texture_index=i; break; } }
    // Signature from call sites 0x140318261/295: RCX gadget, RDX texture, R8D=0; capture table before getter.
    using SetTexture=void(*)(void*,const char*,U32); auto set=(*reinterpret_cast<SetTexture**>(g))[20]; auto* texture=statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(g), texture_index); set(g,texture,0);
    g=gadget(0xe6); Set_Pointer_Slot_RX(g,nullptr,0); set=(*reinterpret_cast<SetTexture**>(g))[20]; texture=::statics::String_Field_Or_Null<0x70>(reinterpret_cast<const std::uint8_t*>(g)); set(g,texture,0);
    Disable_Command_Gadget_SQ(g,!Is_Unblocked_Tactical_Owner_NA(manager) || (s->Count>0 && !s->Pending));
    const bool active=(Is_Unblocked_Tactical_Owner_NA(manager) && owner->Active!=0) || Has_Persistent_Entry_RJ(self,owner,mode);
    g=gadget(0xe7); auto* now=current_mode(); Disable_Command_Gadget_SQ(g,!((!now || !now->State || !now->State->Locked) && owner->CanAct && active)); Set_Pointer_Slot_RX(g,nullptr,0);
    auto* extra=gadget(0x218); if((extra && !leaf_c::Has_Flag2_In_Chain(reinterpret_cast<leaf_c::FlagNode*>(extra))) || (g->Flags&4)) { g->StateB=0; g->Flags&=0xef; g->StateA=0; }
    g=gadget(0xe8); U8 allow=leaf::Pointer_List_Does_Not_Contain_W(engine::tutorial::Field<void>(0x0),owner->Type); if(Is_Unblocked_Tactical_Owner_NA(manager)) allow=0;
    now=current_mode(); float progress=1;
    if(now->State && now->State->Locked) allow=0;
    else if(allow && now->Action) {
        const auto id=Current_Pointer_Field_4C(table);
        // Signature from call site 0x140318421: RCX action, EDX id, R8 loaded vtable, EAX predicate.
        using Query=std::int32_t(*)(void*,U32,void*); auto* action=now->Action;
        if((*static_cast<Query**>(action))[9](action,static_cast<U32>(id),*static_cast<void**>(action))) { allow=0; progress=1.0f-leaf::Scaled_Count_Ratio_BA(action); }
        if(!(+[](void* receiver) -> U8 { return static_cast<U8>(::collision::Session_Has_Owner(receiver)); })(action)) Reset_Command_Gadget_SQ(g);
    }
    if(!allow) Reset_Command_Gadget_SQ(g); s->Allowed=allow; Disable_Command_Gadget_SQ(g,allow==0); Set_Pointer_Slot_RX(g,nullptr,0); Command_Progress_SQ(g,progress);
    auto id=Current_Pointer_Field_4C(table); auto* list=static_cast<Scene_List_SQ*>(static_cast<void*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(current_mode()->Objects),std::bit_cast<std::int32_t>(static_cast<U32>(id)))));
    bool first=true,second=true; auto* node=list->Sentinel.Next;
    if(!disabled) while(node!=&list->Sentinel && (first || second)) {
        auto* object=node->Object ? reinterpret_cast<Command_Object_SQ*>(static_cast<U8*>(node->Object)-24) : nullptr;
        if(object) { id=Current_Pointer_Field_4C(table); if(Relate_Flag_Owner_Pair_Entry(object,static_cast<U32>(id),0)) { if(object->Primary!=-1) first=false; if(object->Secondary!=-1) second=false; } }
        node=node->Next;
    }
    Disable_Command_Gadget_SQ(gadget(0xeb),first); Disable_Command_Gadget_SQ(gadget(0xec),first || second); Disable_Command_Gadget_SQ(gadget(0xed),second); Disable_Command_Gadget_SQ(gadget(0xee),second); Disable_Command_Gadget_SQ(gadget(0xef),second); Disable_Command_Gadget_SQ(gadget(0xf0),first || second);
    if(first) { s->Selection[0]=0; s->Selection[1]=0; s->Selection[3]=0; } if(second) { s->Selection[2]=0; s->Selection[3]=0; s->Selection[0]=0; }
    g=gadget(0xe9); if(g) Disable_Command_Gadget_SQ(g,current_mode()->Count==0);
    if(player()->Suppress) { g=gadget(0x26d); if(g) Disable_Command_Gadget_SQ(g,1); g=gadget(0x26c); if(g) Disable_Command_Gadget_SQ(g,1); }
}
REIMPL_REPLACE(0x140317d00,leaf::Update_Galactic_Command_Bar_SQ);
}
