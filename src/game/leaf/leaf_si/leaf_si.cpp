#include "game/events/special_ability_event.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/leaf/leaf_ak/leaf_api_ak.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/modes/action_runtime.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/dispatcher_resources.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/render_statistics.hpp"
#include "game/xml/document.hpp"
// Recovered leaf_si routines. Original names are unknown unless noted.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <algorithm>
namespace {
// Split bounds constructor 1401a3100, two dword vectors.
struct Bounds_SI { std::uint64_t Root; std::uint32_t Seed; std::uint8_t Pad0c[0x34]; game_stl::Vector<std::uint32_t> A,B; };
static_assert(offsetof(Bounds_SI,Root)==0);
static_assert(offsetof(Bounds_SI,Seed)==8);
static_assert(offsetof(Bounds_SI,A)==0x40);
static_assert(offsetof(Bounds_SI,B)==0x58);
// State owner and its associated type, from 14034b8d0.
struct TypeFlags_SI { std::uint8_t Pad[0x3e0]; std::uint8_t Flags; };
static_assert(offsetof(TypeFlags_SI,Flags)==0x3e0);
struct State_SI { void** Vtable; std::uint8_t Pad08[0x78]; TypeFlags_SI* Type; void* Parent; std::uint8_t Pad90[0x30]; std::uint8_t Flags; std::uint8_t Padc1[0x87]; std::uint8_t Dimensions[0x10]; std::uint8_t Pad158[0x498]; std::int32_t State; };
static_assert(offsetof(State_SI,Type)==0x80);
static_assert(offsetof(State_SI,Parent)==0x88);
static_assert(offsetof(State_SI,Flags)==0xc0);
static_assert(offsetof(State_SI,Dimensions)==0x148);
static_assert(offsetof(State_SI,State)==0x5f0);
struct Name40_SI { game_stl::String Name; std::uint64_t Value; };
static_assert(sizeof(Name40_SI)==0x28);
static_assert(offsetof(Name40_SI,Value)==0x20);
struct Triple_SI { std::uint64_t A,B,C; };
static_assert(sizeof(Triple_SI)==0x18);
std::uint64_t Grow_SI(std::uint64_t cap,std::uint64_t count,std::uint64_t maximum,bool clamp) {
 if(cap>maximum-(cap>>1)) { if(clamp) return maximum; leaf::Throw_Bad_Array_New_Length_Entry(); }
 return (std::max)(count,cap+(cap>>1));
}
}
namespace leaf {
void* Destroy_Selection_SI(void* object,std::uint32_t flags) {
    auto* event=static_cast<SpecialAbilityEventClass*>(object);
    if(flags&1) delete event;
    else event->~SpecialAbilityEventClass();
    return object;
}
REIMPL_REPLACE(0x1404b42a0,leaf::Destroy_Selection_SI);
void* Construct_Bounds_SI(void* object,std::int32_t count) {
 auto* s=static_cast<Bounds_SI*>(object); s->Seed=0x5d5e0b6b; s->Root=0;
 s->B.First=nullptr; s->A={}; s->B.Last=nullptr; s->B.End=nullptr;
 auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
 if(count) { if(n>0x3fffffffffffffff) Throw_Container_Length_RX(); Reallocate_Exactly_Dwords_JK(&s->A,n); }
 if(static_cast<std::uint64_t>(s->B.End-s->B.First)<n) { if(n>0x3fffffffffffffff) Throw_Container_Length_RX(); Reallocate_Exactly_Dwords_JK(&s->B,n); }
 Reset_Split_Bounds_CT(s); return s;
}
REIMPL_REPLACE(0x1401a3100,leaf::Construct_Bounds_SI);
bool Update_State_Label_SI(void* object) {
 auto* s=static_cast<State_SI*>(object);
 if(s->State==4 || (s->Flags&2)) return false;
 if(s->Parent && leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(s->Parent))) return false;
 if(!s->Type || !(s->Type->Flags&2)) return false;
 s->State=3;
 bool a=Value_At_Least_52_RV(engine::ui::Command_Bar_At<void,0x140b27f60>(),s->Dimensions);
 bool b=Value_At_Least_52_SG(engine::ui::Command_Bar_At<void,0x140b27f60>(),s->Dimensions);
 std::uint32_t index=a?(b?3u:2u):(b?1u:0u);
 auto fn=reinterpret_cast<void(*)(void*,void*)>(s->Vtable[24]);
 void* label=reimpl::original<void*(*)(void*,std::uint32_t)>(0x14034c950)(s,index);
 // signature from call site 14034b982/14034b9b4/14034b9f3: rcx=self, rdx=label; other argument registers volatile after helper.
 fn(s,label); return true;
}
REIMPL_REPLACE(0x14034b8d0,leaf::Update_State_Label_SI);
void Discard_And_Reserve_Names_SI(void* object,std::uint64_t count) {
 auto* v=static_cast<game_stl::Vector<Name40_SI>*>(object);
 constexpr std::uint64_t max=0x666666666666666;
 if(count>max) Throw_Container_Length_RX();
 auto capacity=Grow_SI(v->capacity(),count,max,true);
 if(v->First) {
 statics::Destroy_Range_Strings<0x28>(reinterpret_cast<std::uint8_t*>(v->First),reinterpret_cast<std::uint8_t*>(v->Last));
 game_stl::Free_Storage(v);
 }
 if(capacity>max) Throw_Bad_Array_New_Length_Entry();
 v->First=static_cast<Name40_SI*>(game_stl::Allocate_Bytes(capacity*40)); v->Last=v->First; v->End=v->First+capacity;
}
REIMPL_REPLACE(0x140379110,leaf::Discard_And_Reserve_Names_SI);
std::uint64_t Resize_Triples_SI(void* object,std::uint64_t count) {
 auto* v=static_cast<game_stl::Vector<Triple_SI>*>(object);
 if(count>0xaaaaaaaaaaaaaaa) Throw_Container_Length_RX();
 auto size=v->size(); auto capacity=Grow_SI(v->capacity(),count,0xaaaaaaaaaaaaaaa,true);
 auto* data=static_cast<Triple_SI*>(static_cast<void*>(statics::Allocate<24>(v,capacity)));
 auto* end=data+size;
 for(auto n=count-size;n;--n) *end++={};
 Destroy_Span18_Range_Entry(end,end);
 Move_Triples_QF(v->First,v->Last,data,v);
 return Reset_Record18_Vector_KN(v,data,count,capacity);
}
REIMPL_REPLACE(0x140652cf0,leaf::Resize_Triples_SI);
void Resize_Triples_Alternate_SI(void* object,std::uint64_t count) {
 auto* v=static_cast<game_stl::Vector<Triple_SI>*>(object);
 if(count>0xaaaaaaaaaaaaaaa) Throw_Container_Length_RX();
 auto size=v->size(); auto cap=Grow_SI(v->capacity(),count,0xaaaaaaaaaaaaaaa,false);
 if(cap>0xaaaaaaaaaaaaaaa) Throw_Bad_Array_New_Length_Entry();
 auto* data=static_cast<Triple_SI*>(game_stl::Allocate_Bytes(cap*24));
 auto* end=data+size; for(auto n=count-size;n;--n) *end++={};
 Destroy_Span18_Range_Entry(end,end);
 reimpl::original<void(*)(void*,void*,void*,void*)>(0x1405100a0)(v,v->First,v->Last,data);
 if(v->First) { Destroy_Span18_Range_Entry(v->First,v->Last); game_stl::Free_Storage(v); }
 v->First=data; v->Last=data+count; v->End=data+cap;
}
REIMPL_REPLACE(0x14050c990,leaf::Resize_Triples_Alternate_SI);
void* Insert_Name_Int_SI(void* object,void* position,const void* source) {
 auto* v=static_cast<game_stl::Vector<Name40_SI>*>(object); auto* pos=static_cast<Name40_SI*>(position);
 auto index=pos-v->First; auto size=v->size();
 if(size==0x666666666666666) Throw_Container_Length_RX();
 auto cap=Grow_SI(v->capacity(),size+1,0x666666666666666,true);
 auto* data=static_cast<Name40_SI*>(static_cast<void*>(statics::Allocate<40>(v,cap)));
 auto* inserted=data+index; Copy_String_Construct(inserted,source);
 std::memcpy(&inserted->Value,&static_cast<const Name40_SI*>(source)->Value,4);
 using Move=void*(*)(void*,void*,void*,void*);
 if(pos==v->Last) Move_Name_Dword_Records_JC(v->First,v->Last,data);
 else { Move_Name_Dword_Records_JC(v->First,pos,data); Move_Name_Dword_Records_JC(pos,v->Last,inserted+1); }
 Reset_Vector_Records40_JN(v,data,size+1,cap); return inserted;
}
REIMPL_REPLACE(0x1405f8460,leaf::Insert_Name_Int_SI);
void* Concat_Wide_Moving_SI(void* destination,std::uintptr_t,void* left,void* right) {
 auto* out=static_cast<game_stl::WString*>(destination); auto* a=static_cast<game_stl::WString*>(left); auto* b=static_cast<game_stl::WString*>(right);
 out->Pointer=nullptr; out->Size=0; out->Capacity=0;
 auto na=a->Size, nb=b->Size, total=na+nb;
 if(a->Capacity-na>=nb && a->Capacity>=b->Capacity) {
 *out=*a; a->Size=0; a->Capacity=7; a->Buffer[0]=0;
 auto* data=out->Capacity>=8?out->Pointer:out->Buffer;
 std::memmove(data+na,b->c_str(),nb*2+2); out->Size=total;
 } else if(b->Capacity-nb>=na) {
 *out=*b; b->Size=0; b->Buffer[0]=0; b->Capacity=7;
 auto* data=out->Pointer; // Original uses heap pointer unconditionally on this branch.
 std::memmove(data+na,data,nb*2+2); std::memmove(data,a->c_str(),na*2); out->Size=total;
 } else {
 if(0x7ffffffffffffffe-na<nb) Throw_Vector_Too_Long_RW();
 auto cap=total|7; cap=cap>0x7ffffffffffffffe?0x7ffffffffffffffe:(std::max)(cap,std::uint64_t{10});
 auto* data=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(out,cap+1)); out->Pointer=data; out->Size=total; out->Capacity=cap;
 std::memmove(data,a->c_str(),na*2); std::memmove(data+na,b->c_str(),nb*2+2);
 }
 return out;
}
REIMPL_REPLACE(0x1404e57e0,leaf::Concat_Wide_Moving_SI);
}

#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_fz/leaf_api_fz.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
namespace {
struct Text432_SI { std::uint8_t Storage[0x1b0]; };
static_assert(sizeof(Text432_SI)==0x1b0);
struct Named48_SI { std::uint64_t Key; game_stl::String Name; std::uint32_t Value; std::uint8_t Flag; std::uint8_t Pad[3]; };
static_assert(sizeof(Named48_SI)==0x30);
static_assert(offsetof(Named48_SI,Name)==8);
struct RefInt24_SI { void* Ref; std::uint64_t Data; std::uint32_t Value; std::uint8_t Pad[4]; };
static_assert(sizeof(RefInt24_SI)==0x18);
static_assert(offsetof(RefInt24_SI,Value)==0x10);
struct Hash64_SI { std::uint8_t Storage[0x40]; };
static_assert(sizeof(Hash64_SI)==0x40);
struct DrawText_SI { std::uint8_t Pad[0x40]; void** References; };
static_assert(offsetof(DrawText_SI,References)==0x40);
void Add_DrawText_Ref_SI(void* p) {
 if(!p) return;
 auto* s=static_cast<DrawText_SI*>(p);
 // signature from call sites 14001e154, 14001e1b7, 14001e23f, 14001e2d7: rcx=secondary reference interface, other argument registers volatile after allocation/calls.
 reinterpret_cast<void(*)(void*)>(s->References[0])(&s->References);
}
}
namespace leaf {
void* Insert_Text_Record_SI(void* object,void* position,const void* source) {
 auto* v=static_cast<game_stl::Vector<Text432_SI>*>(object); auto* pos=static_cast<Text432_SI*>(position);
 auto index=pos-v->First; auto size=v->size(); constexpr std::uint64_t max=0x97b425ed097b42;
 if(size==max) Throw_Container_Length_RX(); auto cap=Grow_SI(v->capacity(),size+1,max,true);
 auto* data=static_cast<Text432_SI*>(game_stl::Allocate_Bytes(cap*0x1b0)); auto* inserted=data+index;
 Copy_Text_Record_KP(inserted,source);
 using Move=void*(*)(void*,void*);
 if(pos==v->Last) { auto* end=v->Last; auto* dest=data; for(auto* src=v->First;src!=end;++src,++dest) reimpl::original<Move>(0x1401fd6d0)(dest,src); }
 else {
 auto* dest=data; for(auto* src=v->First;src!=pos;++src,++dest) reimpl::original<Move>(0x1401fd6d0)(dest,src);
 auto* end=v->Last; dest=inserted+1; for(auto* src=pos;src!=end;++src,++dest) reimpl::original<Move>(0x1401fd6d0)(dest,src);
 }
 if(v->First) { auto* end=v->Last; for(auto* src=v->First;src!=end;++src) Destroy_Text_Record_KP(src); game_stl::Deallocate_Bytes(v->First,v->capacity()*0x1b0); }
 v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x1401fd280,leaf::Insert_Text_Record_SI);
void* Insert_Reference_Int_SI(void* object,void* position,const void* source) {
 auto* v=static_cast<game_stl::Vector<RefInt24_SI>*>(object); auto* pos=static_cast<RefInt24_SI*>(position); auto index=pos-v->First; auto size=v->size();
 constexpr std::uint64_t max=0xaaaaaaaaaaaaaaa; if(size==max) Throw_Container_Length_RX();
 auto cap=Grow_SI(v->capacity(),size+1,max,false); if(cap>max) Throw_Bad_Array_New_Length_Entry();
 auto* data=static_cast<RefInt24_SI*>(game_stl::Allocate_Bytes(cap*24)); auto* inserted=data+index;
 Copy_Registered_String_QE(inserted,source); inserted->Value=static_cast<const RefInt24_SI*>(source)->Value;
 if(pos==v->Last) { auto* end=v->Last; auto* dest=data; for(auto* src=v->First;src!=end;++src,++dest) { Copy_Registered_String_QE(dest,src); dest->Value=src->Value; } }
 else { Copy_Name_Int_Range_Alternate_QL(v,v->First,pos,data); Copy_Name_Int_Range_Alternate_QL(v,pos,v->Last,inserted+1); }
 if(v->First) { auto* end=v->Last; for(auto* src=v->First;src!=end;++src) Release_Owned_Pointer_Base(&src->Ref); game_stl::Deallocate_Bytes(v->First,v->capacity()*24); }
 v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x140513810,leaf::Insert_Reference_Int_SI);
void* Insert_Named_Record_SI(void* object,void* position,const void* source) {
 auto* v=static_cast<game_stl::Vector<Named48_SI>*>(object); auto* pos=static_cast<Named48_SI*>(position); auto index=pos-v->First; auto size=v->size();
 constexpr std::uint64_t max=0x555555555555555; if(size==max) Throw_Container_Length_RX();
 auto cap=Grow_SI(v->capacity(),size+1,max,false); if(cap>max) Throw_Bad_Array_New_Length_Entry();
 auto* data=static_cast<Named48_SI*>(game_stl::Allocate_Bytes(cap*48)); auto* inserted=data+index;
 reimpl::original<void(*)(void*,void*,const void*)>(0x1404c5a50)(v,inserted,source);
 if(pos==v->Last) Copy_Named_Records(v,v->First,v->Last,data);
 else { Copy_Named_Records_Return_End(v,v->First,pos,data); Copy_Named_Records_Return_End(v,pos,v->Last,inserted+1); }
 if(v->First) { auto* end=v->Last; for(auto* src=v->First;src!=end;++src) statics::Destroy_String_Member<8>(reinterpret_cast<std::uint8_t*>(src)); game_stl::Deallocate_Bytes(v->First,v->capacity()*48); }
 v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x1404c57f0,leaf::Insert_Named_Record_SI);
void* Insert_Name_Qword_SI(void* object,void* position,const void* source) {
 auto* v=static_cast<game_stl::Vector<Name40_SI>*>(object);auto* pos=static_cast<Name40_SI*>(position);auto index=v->First?pos-v->First:0;auto size=v->size();
 constexpr std::uint64_t max=0x666666666666666;if(size==max)Throw_Container_Length_RX();
 auto cap=Grow_SI(v->capacity(),size+1,max,false);if(cap>max)Throw_Bad_Array_New_Length_Entry();
 auto* data=static_cast<Name40_SI*>(game_stl::Allocate_Bytes(cap*40));auto* inserted=data+index;
 try{Copy_String_Construct(inserted,source);inserted->Value=static_cast<const Name40_SI*>(source)->Value;}catch(...){game_stl::Deallocate_Bytes(data,cap*40);throw;}
 if(pos==v->Last)Move_Name_Qword_Records_JC(v->First,v->Last,data);
 else{Move_Name_Qword_Records_JC(v->First,pos,data);Move_Name_Qword_Records_JC(pos,v->Last,inserted+1);}
 if(v->First){statics::Destroy_Range_Strings<40>(reinterpret_cast<std::uint8_t*>(v->First),reinterpret_cast<std::uint8_t*>(v->Last));game_stl::Deallocate_Bytes(v->First,v->capacity()*40);}
 v->First=data;v->Last=data+size+1;v->End=data+cap;return inserted;
}
REIMPL_REPLACE(0x14032fa80,leaf::Insert_Name_Qword_SI);
void Resize_Hash_Array_SI(void* object,std::uint64_t count,const std::uint8_t* value) {
    (void)value;engine::signals::Resize_Deferred_Vector(object,count);
}
REIMPL_REPLACE(0x140221b60,leaf::Resize_Hash_Array_SI);
void* Insert_DrawText_Reference_SI(void* object,void* position,void* const* source) {
 auto* v=static_cast<game_stl::Vector<void*>*>(object); auto* pos=static_cast<void**>(position); auto index=pos-v->First; auto size=v->size();
 constexpr std::uint64_t max=0x1fffffffffffffff; if(size==max) Throw_Container_Length_RX();
 auto cap=Grow_SI(v->capacity(),size+1,max,true); auto* data=static_cast<void**>(Allocate_Count_Qwords_IY(v,cap)); auto* inserted=data+index;
 *inserted=*source; Add_DrawText_Ref_SI(*inserted);
 if(pos==v->Last) { auto* end=v->Last; auto* dest=data; for(auto* src=v->First;src!=end;++src,++dest) { *dest=*src; Add_DrawText_Ref_SI(*dest); } }
 else { auto* dest=data; for(auto* src=v->First;src!=pos;++src,++dest) { *dest=*src; Add_DrawText_Ref_SI(*dest); }
 auto* end=v->Last; dest=inserted+1; for(auto* src=pos;src!=end;++src,++dest) { *dest=*src; Add_DrawText_Ref_SI(*dest); } }
 Reset_DrawText_Vector_MT(v,data,size+1,cap); return inserted;
}
REIMPL_REPLACE(0x14001e080,leaf::Insert_DrawText_Reference_SI);
std::int64_t Allocate_Grid_Slot_SI(void* context,void* object,std::uint8_t* grid) {
 auto** table=*static_cast<void***>(object);
 // signature from call site 1402def73: rcx=object, rdx=the incoming object and r8=the incoming grid remain defined; result is a pointer in RAX.
 auto* dimensions=reinterpret_cast<void*(*)(void*,void*,void*)>(table[76])(object,object,grid);
 bool wide=Value_At_Least_52_RV(context,dimensions), high=Value_At_Least_52_SG(context,dimensions);
 std::int64_t index=0;
 for(;;) {
 bool fail=false; int col=static_cast<int>(index%6), row=static_cast<int>(index/6);
 if(!wide&&!high) { if(grid[index]!=1) { grid[index]=1; break; } }
 else if(!wide) { fail=row>=5||grid[index]==1||grid[index+6]==1; if(!fail) { grid[index]=1; grid[index+6]=1; break; } }
 else if(!high) { fail=col>=5||grid[index]==1||grid[index+1]==1; if(!fail) { grid[index]=1; grid[index+1]=1; break; } }
 else { fail=col>=5||row>=5||grid[index]==1||grid[index+1]==1||grid[index+6]==1||grid[index+7]==1; if(!fail) { grid[index]=grid[index+1]=grid[index+6]=grid[index+7]=1; break; } }
 while(fail||grid[index]==1) { if(index>=36) { index=-1; goto finished; } ++index; fail=false; }
 if(index>=36) { index=-1; break; }
 }
finished:
 return Set_Pointer_Slot_RX(object,reinterpret_cast<void*>(index),1);
}
REIMPL_REPLACE(0x1402def40,leaf::Allocate_Grid_Slot_SI);
}

#include "game/core/debug.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
namespace {
struct XmlAction_SI { void** Vtable; game_stl::String Name; };
static_assert(offsetof(XmlAction_SI,Name)==8);
struct XmlAbility_SI { void** Vtable; std::uint8_t Pad08[0x10]; game_stl::String Name; std::uint32_t Hash; };
static_assert(offsetof(XmlAbility_SI,Name)==0x18);
static_assert(offsetof(XmlAbility_SI,Hash)==0x38);
// XML cursor APIs return negative error codes, zero success, one end.
std::int32_t Xml_Enter_SI(void* cursor) { return engine_xml::Enter(cursor); }
std::int32_t Xml_Leave_SI(void* cursor) { return engine_xml::Leave(cursor); }
struct Budget_SI { game_stl::String Name; std::uint8_t Pad20[0x58]; std::uint8_t Map[0x10]; };
static_assert(offsetof(Budget_SI,Map)==0x78);
struct BudgetNode_SI { std::uint8_t Pad[0x18]; void* Function; };
static_assert(offsetof(BudgetNode_SI,Function)==0x18);
struct AbilityTest_SI { void** Vtable; std::uint8_t Pad08[0x44]; std::uint8_t Disabled,Enabled,Special,Blocked; };
static_assert(offsetof(AbilityTest_SI,Disabled)==0x4c);
static_assert(offsetof(AbilityTest_SI,Enabled)==0x4d);
static_assert(offsetof(AbilityTest_SI,Special)==0x4e);
static_assert(offsetof(AbilityTest_SI,Blocked)==0x4f);
struct AbilityArray_SI { AbilityTest_SI** Data; std::int32_t Count; std::uint8_t Pad[4]; };
struct AbilityOwner_SI { std::uint8_t Pad00[0x78]; AbilityArray_SI A; std::uint8_t Pad88[8]; AbilityArray_SI B; std::uint8_t Pada0[0xe0]; AbilityArray_SI C; std::uint8_t Pad190[8]; AbilityArray_SI D; };
static_assert(offsetof(AbilityOwner_SI,A)==0x78);
static_assert(offsetof(AbilityOwner_SI,B)==0x90);
static_assert(offsetof(AbilityOwner_SI,C)==0x180);
static_assert(offsetof(AbilityOwner_SI,D)==0x198);
struct Component_SI { std::uint8_t Pad[0x28]; void* Object; };
static_assert(offsetof(Component_SI,Object)==0x28);
bool Test_Abilities_SI(AbilityArray_SI& array,void* source,void* target) {
 for(std::int32_t i=0;i<array.Count;++i) {
 auto* p=array.Data[i]; if(!p||!p->Enabled||p->Disabled||p->Blocked) continue;
 auto mode=*engine::modes::Manager_Field<std::int32_t,0x18>(); if(mode!=0&&mode!=3&&!p->Special) continue;
 // signature from call sites 14052e94e/14052e9c0/14052ea60/14052ead0: rcx=ability, rdx=source, r8=target; AL tested.
 if(reinterpret_cast<bool(*)(void*,void*,void*)>(p->Vtable[11])(p,source,target)) return true;
 } return false;
}
// Object-key lists: 0x40 node, key at +20. Duration is a signed registry tick.
struct KeyNode_SI { KeyNode_SI* Next; KeyNode_SI* Prev; std::uint32_t Value; std::int32_t Expiration; std::uint32_t Hash; std::uint8_t Pad1c[4]; leaf_h::RecordKey Key; };
static_assert(sizeof(KeyNode_SI)==0x40);
static_assert(offsetof(KeyNode_SI,Value)==0x10);
static_assert(offsetof(KeyNode_SI,Expiration)==0x14);
static_assert(offsetof(KeyNode_SI,Hash)==0x18);
static_assert(offsetof(KeyNode_SI,Key)==0x20);
struct KeyList_SI { KeyNode_SI* Head; std::uint64_t Size; std::int32_t Minimum,Maximum; std::uint8_t HasMinimum,HasMaximum; };
static_assert(offsetof(KeyList_SI,Minimum)==0x10);
static_assert(offsetof(KeyList_SI,Maximum)==0x14);
static_assert(offsetof(KeyList_SI,HasMinimum)==0x18);
static_assert(offsetof(KeyList_SI,HasMaximum)==0x19);
std::int32_t Expiration_SI(float duration) {
 if(duration>0.0f) { auto tick=leaf::Get_Registry_Value10(); float scale=leaf::Get_Global_Count_As_Float_RV(); auto offset=static_cast<std::int64_t>(scale*duration+(0.5f)); return static_cast<std::int32_t>(static_cast<std::uint32_t>(offset)+static_cast<std::uint32_t>(tick)); }
 return duration==(-0x1p+0f)?-1:0;
}
void Update_Key_List_SI(KeyList_SI* list,const leaf_h::RecordKey* key,std::uint32_t bits,std::int32_t expires,const char* text,std::uint32_t length) {
 auto* node=list->Head->Next;
 for(;node!=list->Head;node=node->Next) if(!leaf_h::Record_Key_Not_Equal(&node->Key,key)) {
 node->Value=bits; node->Expiration=expires; node->Hash=text?leaf::crc32_bytes_Entry(text,length,0):0; return;
 }
 leaf_h::RecordKey copied; leaf::Copy_Object_Key_Record_Entry(&copied,key);
 auto hash=text?leaf::crc32_bytes_Entry(text,length,0):0;
 auto* head=list->Head;
 if(list->Size==0x3ffffffffffffff) reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));
 node=static_cast<KeyNode_SI*>(game_stl::Game_New(64)); node->Value=bits; node->Expiration=expires; node->Hash=hash; leaf::Copy_Object_Key_Record_Entry(&node->Key,&copied);
 ++list->Size; auto* prev=head->Prev; node->Prev=prev; node->Next=head; head->Prev=node; prev->Next=node;
 leaf::Clear_Object_Key_Record(&copied);
}
constinit const char Base_Income_Label_SI[]="TEXT_ECONOMY_BASE_INCOME";
struct EconomySub_SI { std::uint8_t Pad[0x2a0]; float Multiplier; };
static_assert(offsetof(EconomySub_SI,Multiplier)==0x2a0);
struct EconomyObject_SI { std::uint8_t Pad[0xb8]; EconomySub_SI* Sub; std::uint8_t Padc0[0x1d8]; void* Type; };
static_assert(offsetof(EconomyObject_SI,Sub)==0xb8);
static_assert(offsetof(EconomyObject_SI,Type)==0x298);
}
namespace leaf {
void Parse_Action_SI(void* object,void* cursor) {
 engine::modes::Parse_Action(object,cursor);
}
REIMPL_REPLACE(0x1405e9910,leaf::Parse_Action_SI);
void Parse_Ability_SI(void* object,void* cursor) { engine::abilities::Parse(object,cursor); }
REIMPL_REPLACE(0x14048d340,leaf::Parse_Ability_SI);
bool Parse_Budget_Functions_SI(void* object,void* cursor) {
 auto* s=static_cast<Budget_SI*>(object);
 if(Xml_Enter_SI(cursor)<0) return true;
 std::int32_t code;
 do {
 std::string key,value;
 auto status=static_cast<std::int32_t>(Xml_Cursor_Get_Name(cursor,&key));
 if(status<0) { Debug_Printf("Unknown error reading category name for budget function in AI template %s.\012",s->Name.c_str());  return false; }
 std::uint8_t category[0x10]; auto* manager=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Goal_Category));
 // signature from call site 140671d96: rcx=manager, rdx=key, r8=16-byte result, AL tested.
 bool found=(*reinterpret_cast<bool(** const*)(void*,void*,void*)>(manager))[4](manager,&key,category);
 if(!found) { Debug_Printf("Unrecognised category %s for budget function in AI template %s.\012",key.c_str(),s->Name.c_str());  return false; }
 
 status=static_cast<std::int32_t>(Xml_Cursor_Get_Text(cursor,&value));
 void* function=nullptr;
 if(status>=0) {
 auto* owner=engine::ai::Perception_Manager_Slot();
 using Get=void*(*)(void*,void*);
 function=engine::ai::Get_Perception_Function(owner,&value);
 }
 if(status<0||!function) {
 if(status<0) Debug_Printf("Unknown error reading perception function name for budget function in AI template %s.\012",s->Name.c_str());
 else Debug_Printf("Unrecognised perception function %s for budget function in AI template %s.\012",value.c_str(),s->Name.c_str());
   return false;
 }
 std::uint8_t result[0x10]; auto** node=static_cast<BudgetNode_SI**>(Insert_Signed_Zero_QP(s->Map,result,category)); (*node)->Function=function;
 code=static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(cursor));  
 } while(code>=0);
 return Xml_Leave_SI(cursor)>=0;
}
REIMPL_REPLACE(0x140671d30,leaf::Parse_Budget_Functions_SI);
bool Any_Ability_Applies_SI(void* object,void* source,void* target) {
 if(!source||!target) return false;
 auto* s=static_cast<AbilityOwner_SI*>(object);
 if(Test_Abilities_SI(s->A,source,target)||Test_Abilities_SI(s->D,source,target)) return true;
 // signature from call site 14052e9e4: rcx=source, edx=4; RAX is component pointer.
 auto* component=static_cast<Component_SI*>((*reinterpret_cast<void*(** const*)(void*,std::uint32_t)>(source))[2](source,4));
 if(!component||!Get_Owned_Flag_SG(component,component->Object)) return false;
 return Test_Abilities_SI(s->B,source,target)||Test_Abilities_SI(s->C,source,target);
}
REIMPL_REPLACE(0x14052e8d0,leaf::Any_Ability_Applies_SI);
float Base_Income_With_Record_SI(void*,void* object,void* list) {
 auto* s=static_cast<EconomyObject_SI*>(object);
 float income=0;
 if(object&&s->Type) income=static_cast<float>(Int_From_Owner_Or_Object_Sub(s->Type,object));
 // Original dereferences object even after its null test.
 if(s->Sub) income*=s->Sub->Multiplier;
 if(list) {
 leaf_h::RecordKey key; leaf_h::Key_Init_From_Source(&key,reinterpret_cast<const leaf_h::RecordSource*>(object),0,0);
 auto expires=Expiration_SI((-0x1p+0f));
 std::uint32_t bits; std::memcpy(&bits,&income,4);
 Update_Key_List_SI(static_cast<KeyList_SI*>(list),&key,bits,expires,Base_Income_Label_SI,24);
 Clear_Object_Key_Record(&key);
 }
 return income;
}
REIMPL_REPLACE(0x1403f4940,leaf::Base_Income_With_Record_SI);
}

#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/render/model_hierarchy.hpp"
namespace {
struct Vec3_SI { float X,Y,Z; };
static_assert(sizeof(Vec3_SI)==12);
struct Matrix_SI { float M[3][4]; };
static_assert(sizeof(Matrix_SI)==0x30);
struct PickResult_SI { std::uint8_t Hit,Flag; std::uint8_t Pad02[2]; float Fraction; float Normal[3]; float BasisY; float Zeros[2]; float BasisZ; std::uint8_t Tail[12]; };
static_assert(sizeof(PickResult_SI)==0x30);
static_assert(offsetof(PickResult_SI,Fraction)==4);
static_assert(offsetof(PickResult_SI,BasisY)==0x14);
static_assert(offsetof(PickResult_SI,BasisZ)==0x20);
struct PickQuery_SI { PickResult_SI* Result; void* Hit; std::uint8_t Check; std::uint8_t Pad11[3]; std::uint32_t Mask; Vec3_SI Start,End,Delta,Direction; float LengthSquared,Length; };
static_assert(sizeof(PickQuery_SI)==0x50);
static_assert(offsetof(PickQuery_SI,Hit)==8);
static_assert(offsetof(PickQuery_SI,Check)==0x10);
static_assert(offsetof(PickQuery_SI,Mask)==0x14);
static_assert(offsetof(PickQuery_SI,Start)==0x18);
static_assert(offsetof(PickQuery_SI,End)==0x24);
static_assert(offsetof(PickQuery_SI,Delta)==0x30);
static_assert(offsetof(PickQuery_SI,Direction)==0x3c);
static_assert(offsetof(PickQuery_SI,LengthSquared)==0x48);
static_assert(offsetof(PickQuery_SI,Length)==0x4c);
struct PickOwner_SI { void** Vtable; std::uint8_t Pad08[8]; void* Camera; };
static_assert(offsetof(PickOwner_SI,Camera)==0x10);
struct CameraModel_SI { std::uint8_t Pad[0xf4]; std::uint8_t Projection; };
static_assert(offsetof(CameraModel_SI,Projection)==0xf4);
struct Camera_SI { std::uint8_t Pad00[0x40]; CameraModel_SI* Model; };
static_assert(offsetof(Camera_SI,Model)==0x40);
struct PickVector_SI { void* Vtable; void** Items; std::int32_t Count; };
static_assert(offsetof(PickVector_SI,Items)==8);
static_assert(offsetof(PickVector_SI,Count)==0x10);
struct SceneFields_SI { std::uint8_t Pending; std::uint8_t Pad01[3]; std::int32_t Index; float Angle; std::int32_t Bone; Vec3_SI Position; };
static_assert(offsetof(SceneFields_SI,Index)==4);
static_assert(offsetof(SceneFields_SI,Angle)==8);
static_assert(offsetof(SceneFields_SI,Bone)==0xc);
static_assert(offsetof(SceneFields_SI,Position)==0x10);
struct SceneOwner_SI {
 std::uint8_t Pad00[0x1040]; union { void* Scenes[20]; struct { std::uint8_t Pad[0x80]; SceneFields_SI Fields; } State; };
 std::uint8_t Pad10e0[0x103c]; std::int32_t Mode; std::uint8_t Pad2120[0x30]; void* Object;
};
static_assert(offsetof(SceneOwner_SI,Scenes)==0x1040);
static_assert(offsetof(SceneOwner_SI,State.Fields)==0x10c0);
static_assert(offsetof(SceneOwner_SI,Mode)==0x211c);
static_assert(offsetof(SceneOwner_SI,Object)==0x2150);
struct SceneObject_SI { std::uint8_t Pad[0x2a0]; void* Model; };
static_assert(offsetof(SceneObject_SI,Model)==0x2a0);
struct Mode_SI { std::uint8_t Pad[0x44]; std::int32_t Mode; };
static_assert(offsetof(Mode_SI,Mode)==0x44);
}
namespace leaf {
void* Pick_Screen_Objects_SI(void* object,float x,float y,void* camera,void(*callback)(void*),void** output) {
 auto* self=static_cast<PickOwner_SI*>(object); if(!camera) camera=self->Camera; void* last=nullptr; if(!camera) return last;
 auto width=Read_First_Of_Zeroed_Pair(); auto height=Read_Second_Of_Zeroed_Pair(); Vec3_SI origin,direction;
 Camera_Pixel_Ray_RY(camera,static_cast<std::int32_t>(static_cast<float>(width)*x),static_cast<std::int32_t>(static_cast<float>(height)*y),&origin.X,&direction.X);
 PickResult_SI result; result.Hit=1; result.Flag=0; result.Fraction=1; result.Normal[0]=result.Normal[1]=result.Normal[2]=0; result.BasisY=1; result.Zeros[0]=result.Zeros[1]=0; result.BasisZ=1;
 PickQuery_SI query; query.Result=&result; query.Hit=nullptr; query.Mask=1;
 Vec3_SI end{direction.X*500000.0f+origin.X,direction.Y*500000.0f+origin.Y,direction.Z*500000.0f+origin.Z};
 // signature from call site 140266e4a: rcx=self, rdx=camera model + f4; remaining argument registers volatile after Camera_Pixel_Ray.
 auto* entries=static_cast<PickVector_SI*>(reinterpret_cast<void*(*)(void*,void*)>(self->Vtable[13])(self,&static_cast<Camera_SI*>(camera)->Model->Projection));
 auto count=static_cast<std::int64_t>(entries->Count);
 for(std::int64_t i=0;i<count;++i) {
 query.Start=origin; query.End=end; query.Delta={end.X-origin.X,end.Y-origin.Y,end.Z-origin.Z};
 query.LengthSquared=(query.Delta.Y*query.Delta.Y+query.Delta.X*query.Delta.X)+query.Delta.Z*query.Delta.Z;
 query.Length=std::sqrt(query.LengthSquared); float inv=1.0f/query.Length;
 query.Direction={query.Delta.X*inv,query.Delta.Y*inv,query.Delta.Z*inv};
 auto* r=query.Result; r->Hit=0; r->Flag=0; r->Fraction=1; r->Normal[0]=r->Normal[1]=r->Normal[2]=0; r->BasisY=1; r->Zeros[0]=r->Zeros[1]=0; r->BasisZ=1; query.Check=1;
 auto* candidate=entries->Items[i]; auto disabled=::leaf::Target48_Flag30_Or_True_J_Entry(candidate);
 if(candidate&&!disabled) {
 auto* render=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(candidate));
 // signature from call site 140266f9b: rcx=render, rdx=query, r8=render vtable loaded after helper.
 auto** table=*static_cast<void***>(render);
 bool hit=reinterpret_cast<bool(*)(void*,void*,void*)>(table[16])(render,&query,table);
 if(hit) {
 if(output) { auto** hitTable=*static_cast<void***>(query.Hit);
 // signature from call site 140266fb3: only rcx=hit object defined after previous virtual call; full RAX stored.
 *output=reinterpret_cast<void*(*)(void*)>(hitTable[6])(query.Hit); }
 if(!callback) return candidate; callback(candidate); last=candidate;
 }
 }
 }
 return last;
}
REIMPL_REPLACE(0x140266d10,leaf::Pick_Screen_Objects_SI);
void Show_Station_Scene_SI(void* object,std::int32_t index) {
 auto* s=static_cast<SceneOwner_SI*>(object); auto* manager=*engine::modes::Manager_Field<void*,0x38>();
 if(!s->Object||!Can_Produce_Space_QL(s->Object,-1)||!manager) return;
 auto** table=*static_cast<void***>(manager);
 // signature from call site 1403ca010: rcx=manager, EAX tested; other registers volatile.
 if(reinterpret_cast<std::int32_t(*)(void*)>(table[28])(manager)!=0) return;
 auto& state=s->State.Fields; if(state.Pending&&state.Index==index) return;
 Attach_Pending_Scene_OY(s);
 auto* model=game::Get_Hierarchy_Model(static_cast<SceneObject_SI*>(s->Object)->Model);
 auto bone=Find_Owner_String_Index_RW(model,"station_ALT1"); if(bone==-1) return;
 Matrix_SI matrix; alHModel_Copy_Matrix_NF(model,bone,&matrix);
 state.Position={matrix.M[0][3],matrix.M[1][3],matrix.M[2][3]}; state.Index=index;
 if(!s->Scenes[index]) { state.Index=-1; return; }
 table=*static_cast<void***>(manager);
 // signature from call site 1403ca0cf: rcx=manager, RAX used as receiver.
 auto* scene=reinterpret_cast<void*(*)(void*)>(table[32])(manager); auto** sceneTable=*static_cast<void***>(scene);
 // signature from call site 1403ca0ea: rcx=scene, rdx=selected model, r8=scene vtable loaded after getter.
 reinterpret_cast<void(*)(void*,void*,void*)>(sceneTable[5])(scene,s->Scenes[state.Index],sceneTable);
 Set_Flag_Pair(s->Scenes[state.Index],0);
 leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(s->Scenes[state.Index])),1); state.Pending=1;
 if(s->Mode!=1||(engine::graphics::Galactic_Camera<Mode_SI>())->Mode!=3||state.Bone==-1||!s->Object) return;
 Matrix_SI transform{{{1,0,0,0},{0,1,0,0},{0,0,1,0}}};
 state.Angle=*engine::config::Game_Constants_Field<float,0x5fc>()*0.0f+state.Angle;
 float a=state.Position.X,b=state.Position.Y,c=state.Position.Z;
 transform.M[0][3]=((b*0.0f+a)+c*0.0f)+0.0f;
 transform.M[1][3]=((a*0.0f+b)+c*0.0f)+0.0f;
 transform.M[2][3]=((a*0.0f+b*0.0f)+c)+0.0f;
 Rotate_Matrix_Z_BP(&transform,state.Angle);
 auto* selected=s->Scenes[state.Index]; auto** selectedTable=*static_cast<void***>(selected);
 // signature from call site 1403ca252: rcx=model, rdx=matrix; other registers volatile after rotation.
 reinterpret_cast<void(*)(void*,void*)>(selectedTable[5])(selected,&transform);
}
REIMPL_REPLACE(0x1403c9fc0,leaf::Show_Station_Scene_SI);
}

#include <windows.h>
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
namespace {
struct EffectType_SI { std::uint8_t Pad00[0xbe]; std::uint8_t Bonus; std::uint8_t Padbf[0x61]; game_stl::String Name; };
static_assert(offsetof(EffectType_SI,Bonus)==0xbe);
static_assert(offsetof(EffectType_SI,Name)==0x120);
struct EffectTarget_SI { void** Vtable; std::uint8_t Pad08[0x40]; std::int32_t Index; std::uint8_t Pad4c[0x1c]; void* Faction; std::uint8_t Pad70[0x48]; void* Sub; std::uint8_t Padc0[0x1d8]; EffectType_SI* Type; };
static_assert(offsetof(EffectTarget_SI,Index)==0x48);
static_assert(offsetof(EffectTarget_SI,Faction)==0x68);
static_assert(offsetof(EffectTarget_SI,Sub)==0xb8);
static_assert(offsetof(EffectTarget_SI,Type)==0x298);
struct Effect_SI { void** Vtable; std::uint8_t Pad08[0x170]; float Scale,Offset,Bonus; std::uint8_t Pad184[4]; game_stl::String Name; };
static_assert(offsetof(Effect_SI,Scale)==0x178);
static_assert(offsetof(Effect_SI,Offset)==0x17c);
static_assert(offsetof(Effect_SI,Bonus)==0x180);
static_assert(offsetof(Effect_SI,Name)==0x188);
struct EffectSub_SI { std::uint8_t Pad[0x268]; KeyList_SI List; };
static_assert(offsetof(EffectSub_SI,List)==0x268);
struct VisibilityLink_SI { std::uint64_t Unused; void* Model; std::uint64_t Unused10; EffectTarget_SI* Object; };
static_assert(sizeof(VisibilityLink_SI)==0x20);
static_assert(offsetof(VisibilityLink_SI,Model)==8);
static_assert(offsetof(VisibilityLink_SI,Object)==0x18);
struct Visibility_SI { std::uint8_t Pad00[0x58]; VisibilityLink_SI* Links; std::int32_t LinkCount; std::uint8_t Pad64[4]; float Value; std::uint32_t Other; std::uint8_t Pad70[4]; std::int32_t Player; std::uint8_t Pad78[0x20]; std::int32_t PreviousValue; std::uint32_t PreviousOther; std::uint8_t Pada0[0x108]; std::uint32_t Flags; std::uint8_t Pad1ac[0xc]; KeyList_SI** Lists; std::uint8_t Pad1c0[0x109]; std::uint8_t Visible; };
static_assert(offsetof(Visibility_SI,Links)==0x58);
static_assert(offsetof(Visibility_SI,LinkCount)==0x60);
static_assert(offsetof(Visibility_SI,Value)==0x68);
static_assert(offsetof(Visibility_SI,Other)==0x6c);
static_assert(offsetof(Visibility_SI,Player)==0x74);
static_assert(offsetof(Visibility_SI,PreviousValue)==0x98);
static_assert(offsetof(Visibility_SI,PreviousOther)==0x9c);
static_assert(offsetof(Visibility_SI,Flags)==0x1a8);
static_assert(offsetof(Visibility_SI,Lists)==0x1b8);
static_assert(offsetof(Visibility_SI,Visible)==0x2c9);
struct VisibilityOwner_SI { std::uint8_t Pad[0x28]; EffectTarget_SI* Object; };
static_assert(offsetof(VisibilityOwner_SI,Object)==0x28);
bool Faction_Equals_SI(EffectTarget_SI* player,const char* text,std::uint64_t length) {
 game_stl::String name; name.Pointer=nullptr; name.Capacity=15; name.Size=length; std::memcpy(name.Buffer,text,static_cast<std::size_t>(length)); name.Buffer[length]=0;
 auto* faction=leaf::Find_Named_Element_Entry((&engine::factions::Primary()),&name);
 bool match=player->Faction==faction; if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1); return match;
}
}
namespace leaf {
bool Load_Debug_Help_SI() {
 auto* module=reimpl::at<HMODULE>(0x140b09398); if(*module) return false;
 auto* slots=reimpl::at<FARPROC>(0x140b093a0); for(int i=0;i<18;++i) slots[i]=nullptr; *reimpl::at<FARPROC>(0x140b09430)=nullptr;
 *module=(*reimpl::at<HMODULE(*)(LPCSTR)>(reimpl::Import::KERNEL32_LoadLibraryA))(reimpl::at<const char>(0x140855800)); if(!*module) return false;
 auto* names=reimpl::at<const char*>(0x140a15660);
 for(std::size_t i=0;names[i];++i) {
 slots[i]=(*reimpl::at<FARPROC(*)(HMODULE,LPCSTR)>(reimpl::Import::KERNEL32_GetProcAddress))(*module,names[i]);
 if(!slots[i]) Debug_Printf("Failed to get process address for API function '%s'\015\012",names[i]);
 }
 std::uint32_t version=0x20006;
 // signature from call site 14023b75f: rcx=&version, all other argument registers volatile after imports/debug call; return ignored.
 (*reimpl::at<void(*)(void*)>(0x140b09428))(&version);
 auto kernel=(*reimpl::at<HMODULE(*)(LPCSTR)>(reimpl::Import::KERNEL32_GetModuleHandleA))(reimpl::at<const char>(0x1408528f0));
 if(kernel) *reimpl::at<FARPROC>(0x140b09430)=(*reimpl::at<FARPROC(*)(HMODULE,LPCSTR)>(reimpl::Import::KERNEL32_GetProcAddress))(kernel,reimpl::at<const char>(0x140855848));
 return true;
}
REIMPL_REPLACE(0x14023b670,leaf::Load_Debug_Help_SI);
bool Apply_Scaled_Modifier_SI(void* object,void* source,void* target) {
 auto* s=static_cast<Effect_SI*>(object); auto* t=static_cast<EffectTarget_SI*>(target);
 // signature from call site 140707bcd: rcx=effect, rdx=source, r8=target are the untouched incoming arguments.
 if(!reinterpret_cast<bool(*)(void*,void*,void*)>(s->Vtable[5])(s,source,target)) return false;
 // signature from call site 140707be4: rcx=target, edx=3; RAX is component.
 auto* component=reinterpret_cast<void*(*)(void*,std::uint32_t)>(t->Vtable[2])(t,3); if(!component) return false;
 float amount=reimpl::original<float(*)(void*,void*)>(0x1403f8a60)(component,t);
 amount=amount*s->Scale+s->Offset; if(t->Type->Bonus==1) amount*=s->Bonus;
 auto* sub=static_cast<EffectSub_SI*>(t->Sub); if(!sub) return false;
 game_stl::String copy{}; bool copied=s->Name.Size==0; const char* name;
 if(copied) { auto* src=&static_cast<EffectTarget_SI*>(source)->Type->Name;
 copy.Size=src->Size; copy.Capacity=src->Size<16?15:(std::min)(src->Size|15,std::uint64_t{0x7fffffffffffffff});
 if(copy.Size<16) std::memcpy(copy.Buffer,src->c_str(),16);
 else { copy.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(copy.Capacity+1)); std::memmove(copy.Pointer,src->c_str(),copy.Size+1); }
 name=copy.c_str(); } else name=s->Name.c_str();
 leaf_h::RecordKey key; Init_Object_Key_From_Name(s,&key,source,0);
 auto expires=Expiration_SI((-0x1p+0f)); std::uint32_t bits; std::memcpy(&bits,&amount,4);
 Update_Key_List_SI(&sub->List,&key,bits,expires,name,name?static_cast<std::uint32_t>(std::strlen(name)):0);
 Clear_Object_Key_Record(&key); if(copied&&copy.Capacity>=16) game_stl::Deallocate_Bytes(copy.Pointer,copy.Capacity+1);
 Apply_Named_Object_Effect(s,source,target,0,1); Apply_Effect_To_Two_Objects_CG(s,source,target); return true;
}
REIMPL_REPLACE(0x140707b90,leaf::Apply_Scaled_Modifier_SI);
bool Update_Player_Visibility_SI(void* object,void* playerObject) {
 auto* owner=static_cast<VisibilityOwner_SI*>(object); auto* player=static_cast<EffectTarget_SI*>(playerObject);
 if(player!=Current_Pointer(::players::Primary_Field<void>())) return true;
 auto* s=static_cast<Visibility_SI*>(owner->Object->Sub); if(!s) return true;
 std::uint32_t flags=0;
 if(s->Player==Current_Pointer_Field_4C(::players::Primary_Field<void>())) flags=0x9fff;
 else if(Faction_Equals_SI(player,"Rebel",5)) flags=0x11;
 else if(Faction_Equals_SI(player,"Empire",6)) flags=0;
 else if(Faction_Equals_SI(player,"Underworld",10)) flags=0x11;
 auto* list=s->Lists[player->Index]; if(!list) return true;
 Prune_Key_Record_List_JK(list);
 leaf_h::RecordKey key; leaf_h::Key_Init_From_Source(&key,reinterpret_cast<const leaf_h::RecordSource*>(owner->Object),0,0);
 auto expires=Expiration_SI((-0x1p+0f));
 Update_Key_List_SI(list,&key,flags,expires,"",0); Clear_Object_Key_Record(&key);
 auto previous=s->Flags;
 std::uint32_t reduced=0;
 auto* head=list->Head;
 for(auto* node=head->Next;node!=head;node=node->Next) {
 if(node==head->Next) reduced=node->Value;
 else {
 // signature from call site 1403fa838: rcx=&reducer vtable, rdx=&accumulator, r8=&node value (all defined); EAX consumed.
 reduced=leaf::Or_Dword_Inputs_RX(nullptr,&reduced,&node->Value);
 head=list->Head;
 }
 }
 if(list->HasMinimum==1&&static_cast<std::int32_t>(reduced)<list->Minimum) reduced=static_cast<std::uint32_t>(list->Minimum);
 if(list->HasMaximum==1&&static_cast<std::int32_t>(reduced)>list->Maximum) reduced=static_cast<std::uint32_t>(list->Maximum);
 s->Flags=reduced;
 if(!(reduced&0x400)&&(previous&0x400)) s->PreviousValue=static_cast<std::int32_t>(s->Value);
 if(!(reduced&1)&&(previous&1)) s->PreviousOther=s->Other;
 auto count=static_cast<std::int64_t>(s->LinkCount);
 for(std::int64_t i=0;i<count;++i) {
 auto* other=s->Links[i].Object; if(!other) continue; auto* model=s->Links[i].Model; auto* sub=static_cast<Visibility_SI*>(other->Sub); if(!model) continue;
 std::uint8_t visible=s->Visible&&(!sub||sub->Visible);
 Set_Trade_Route_Visible_DJ(model,visible);
 }
 return true;
}
REIMPL_REPLACE(0x1403fa490,leaf::Update_Player_Visibility_SI);
}

#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
namespace {
struct Widget_SI { void** Vtable; };
Widget_SI* Widget_At_SI(std::int32_t id) { return reinterpret_cast<Widget_SI*>(leaf_c::Global_Table72_Value(id)); }
void Hide_Widget_SI(Widget_SI* widget,std::uint8_t hide) {
 // signature from call sites 14031afdc et al: rcx=widget, dl=hide, r8=vtable loaded at the call; return ignored.
 reinterpret_cast<void(*)(void*,std::uint8_t,void*)>(widget->Vtable[15])(widget,hide,widget->Vtable);
}
struct WidgetModels_SI { std::uint64_t Unused; void** Models; std::uint64_t Other; };
struct HudOwner_SI { std::uint8_t Pad00[0x211c]; std::int32_t Mode; std::uint8_t Pad2120[0x580]; std::int32_t Disabled; std::uint8_t Pad26a4[0xc4]; WidgetModels_SI Friendly,Enemy; };
static_assert(offsetof(HudOwner_SI,Mode)==0x211c);
static_assert(offsetof(HudOwner_SI,Disabled)==0x26a0);
static_assert(offsetof(HudOwner_SI,Friendly)==0x2768);
static_assert(offsetof(HudOwner_SI,Enemy)==0x2780);
struct ObjectVector_SI { void* Vtable; void** Data; std::int32_t Count; };
static_assert(offsetof(ObjectVector_SI,Data)==8);
static_assert(offsetof(ObjectVector_SI,Count)==0x10);
struct HudProperties_SI { std::uint8_t Pad[0x1820]; game_stl::String Name; };
static_assert(offsetof(HudProperties_SI,Name)==0x1820);
struct HudFlags_SI { std::uint8_t Pad[8]; std::uint8_t Tests[0x20]; std::uint8_t Disabled; };
static_assert(offsetof(HudFlags_SI,Tests)==8);
static_assert(offsetof(HudFlags_SI,Disabled)==0x28);
struct HudObject_SI { std::uint8_t Pad00[0x100]; HudFlags_SI* Flags; std::uint8_t Pad108[0x1a8]; void* Progress; };
static_assert(offsetof(HudObject_SI,Flags)==0x100);
static_assert(offsetof(HudObject_SI,Progress)==0x2b0);
// LineSubClass, identified by Create_Line diagnostic. Positions and UV arrays are separately allocated.
struct UV_SI { float U,V; };
static_assert(sizeof(UV_SI)==8);
struct Line_SI { std::uint8_t Pad00[0xc8]; float Width; Vec3_SI Start,End; float Matrix[12]; std::uint8_t Pad114[0x10]; std::uint32_t Color[4]; std::uint8_t Pad134[4]; void* Alternate; void* Texture; char Name[0x400]; char AlternateName[0x400]; std::uint8_t Pad948[0x20]; std::int32_t Mode; std::uint8_t Pad96c[0xc]; Vec3_SI* Vertices; UV_SI* UV; std::int32_t Segments; std::uint32_t Flags; };
static_assert(offsetof(Line_SI,Width)==0xc8);
static_assert(offsetof(Line_SI,Start)==0xcc);
static_assert(offsetof(Line_SI,End)==0xd8);
static_assert(offsetof(Line_SI,Matrix)==0xe4);
static_assert(offsetof(Line_SI,Color)==0x124);
static_assert(offsetof(Line_SI,Alternate)==0x138);
static_assert(offsetof(Line_SI,Texture)==0x140);
static_assert(offsetof(Line_SI,Name)==0x148);
static_assert(offsetof(Line_SI,AlternateName)==0x548);
static_assert(offsetof(Line_SI,Mode)==0x968);
static_assert(offsetof(Line_SI,Vertices)==0x978);
static_assert(offsetof(Line_SI,UV)==0x980);
static_assert(offsetof(Line_SI,Segments)==0x988);
static_assert(offsetof(Line_SI,Flags)==0x98c);
void Replace_Texture_SI(void*& destination,void* texture) {
 if(destination==texture) return;
 if(destination) {
 // signature from call sites 14037eb36/14037eb9b: rcx=old texture, rdx=its vtable loaded after the helper; other registers volatile.
 auto** table=*static_cast<void***>(destination); reinterpret_cast<void(*)(void*,void*)>(table[1])(destination,table);
 }
 destination=texture;
 if(texture) {
 // signature from call sites 14037eb4b/14037ebb0: rcx=new texture; other registers volatile after release.
 auto** table=*static_cast<void***>(texture); reinterpret_cast<void(*)(void*)>(table[0])(texture);
 }
}
float Line_Length_SI(Line_SI* s) {
 float x=s->Start.X-s->End.X,y=s->Start.Y-s->End.Y,z=s->Start.Z-s->End.Z;
 return foundation::Square_Root((y*y+x*x)+z*z);
}
void Allocate_Line_SI(Line_SI* s,std::int64_t count) {
 auto n=static_cast<std::uint64_t>(count);
 s->Vertices=static_cast<Vec3_SI*>(game_stl::Game_New(n>UINT64_MAX/12?UINT64_MAX:n*12));
 auto* uv=static_cast<UV_SI*>(game_stl::Game_New(n>UINT64_MAX/8?UINT64_MAX:n*8));
 if(uv) for(std::uint64_t i=0;i<n;++i) uv[i]={0,0}; s->UV=uv;
}
void Line_Quad_SI(Line_SI* s,std::int64_t index,float width,float start,float finish,float u) {
 const float left=-width*0.5f,right=width*0.5f;
 auto* uv=s->UV+index; auto* v=s->Vertices+index;
 uv[0]={0,1}; v[0]={left,0,start}; uv[1]={u,1}; v[1]={left,0,finish}; uv[2]={u,0}; v[2]={right,0,finish}; uv[3]={u,0}; v[3]={right,0,finish}; uv[4]={0,0}; v[4]={right,0,start}; uv[5]={0,1}; v[5]={left,0,start};
}
}
namespace leaf {
void Update_Object_Buttons_SI(void* object,void* associations,void* objects) {
 auto* s=static_cast<HudOwner_SI*>(object); auto* list=static_cast<ObjectVector_SI*>(objects); auto* links=static_cast<ObjectVector_SI*>(associations);
 Matrix_SI transform{{{1,0,0,0},{0,1,0,0},{0,0,1,0}}};
 auto* player=Current_Pointer(::players::Primary_Field<void>()); auto* friendly=Widget_At_SI(0x27d); auto* enemy=Widget_At_SI(0x294);
 int a=0x27e,b=0x295,pa=0x289,pb=0x2a0;
 if(s->Disabled>0) {
 Hide_Widget_SI(friendly,1); Hide_Widget_SI(enemy,1);
 for(int i=0x27e;i<=0x288;++i) { Hide_Widget_SI(Widget_At_SI(i),1); Set_Flag_Pair(s->Friendly.Models[i-0x27e],1); }
 for(int i=0x295;i<=0x29f;++i) { Hide_Widget_SI(Widget_At_SI(i),1); Set_Flag_Pair(s->Enemy.Models[i-0x295],1); } return;
 }
 for(int i=0;i<list->Count;++i) {
 auto* unit=static_cast<HudObject_SI*>(list->Data[i]); auto* associated=links->Data[i]; bool isFriendly=Child_Id_Lookup_Then_Flag_Clear(unit,player,0);
 int id=isFriendly?a:b; int progressId=isFriendly?pa:pb; int first=isFriendly?0x27e:0x295;
 if(id>(isFriendly?0x288:0x29f)) continue;
 auto* parent=isFriendly?friendly:enemy; auto& models=isFriendly?s->Friendly:s->Enemy;
 auto* widget=Widget_At_SI(id); auto* progress=Widget_At_SI(progressId); Hide_Widget_SI(widget,0);
 auto* properties=unit?static_cast<HudProperties_SI*>(GameObject_Get_Effective_Type_OV(unit)):nullptr;
 game_stl::String name; Copy_String_Construct(&name,&properties->Name);
 if(name.Size) {
 // signature from call site 14031b1b4: rcx=widget, rdx=text, r8d=0; return ignored.
 reinterpret_cast<void(*)(void*,const char*,std::uint32_t)>(widget->Vtable[20])(widget,name.c_str(),0);
 }
 Set_Pointer_Slot_RX(widget,unit,0); Set_Pointer_Slot_RX(widget,associated,1);
 auto* table=widget->Vtable; auto* image=reimpl::original<const char*(*)(void*,std::int32_t)>(0x14034be00)(widget,0);
 // signature from call site 14031b1f5: rcx=widget, rdx=image, other argument registers volatile after lookup.
 reinterpret_cast<void(*)(void*,const char*)>(table[22])(widget,image);
 // signature from call site 14031b209: rcx=widget, xmm1=1.0f, r8d=0.
 reinterpret_cast<void(*)(void*,float,std::uint32_t)>(widget->Vtable[30])(widget,1.0f,0);
 Hide_Widget_SI(progress,0); float value=Get_Clamped_Progress_BW(unit); if(unit->Progress) value=Get_Speed_Fraction_RN(unit->Progress); Set_Component_Progress_CB(progress,value);
 bool show=false;
 if(unit->Flags&&!unit->Flags->Disabled) {
 // Helper_Result_Is_Positive's receiver is the embedded flags at +8, keys 2/4/5 and null extra.
 auto* flags=unit->Flags->Tests;
 auto test=[&](int key) { return reimpl::original<bool(*)(void*,std::int32_t,void*)>(0x14037c030)(flags,key,nullptr); };
 if(static_cast<std::uint32_t>(s->Mode-2)<=1&&test(2)) show=true;
 else if(s->Mode==2&&test(4)) show=true;
 else if(s->Mode==3&&test(5)) show=true;
 }
 if(show) {
 auto* text=Text_CStr_Or_Null_Entry(widget); Vec3_SI position;
 leaf::Get_Triple_Via_Object_C8_AK(parent,reinterpret_cast<std::uint64_t>(text),&position.X);
 transform.M[0][3]=position.X; transform.M[1][3]=position.Y; transform.M[2][3]=position.Z;
 auto* model=models.Models[id-first]; auto** modelTable=*static_cast<void***>(model);
 // signature from call site 14031b329: rcx=model, rdx=3x4 matrix; other registers volatile after position helper.
 reinterpret_cast<void(*)(void*,void*)>(modelTable[5])(model,&transform);
 Set_Flag_Pair(models.Models[id-first],0);
 } else Set_Flag_Pair(models.Models[id-first],1);
 if(isFriendly) { ++a; ++pa; } else { ++b; ++pb; }
 if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
 }
 auto finish=[&](Widget_SI* parent,int next,int first,int last,WidgetModels_SI& models) {
 int count=next-first;
 auto fn=reinterpret_cast<void(*)(void*,std::uint32_t,void*)>(parent->Vtable[15]);
 // 14031b416/14031b420/14031b4c6/14031b4d0 load r8 with the slot function itself.
 fn(parent,count==0?1u:0u,parent->Vtable[15]);
 if(count) {
 // signature from call sites 14031b437/14031b4eb: rcx=parent, edx=min(count,6)-1, EAX result ignored.
 reinterpret_cast<void(*)(void*,std::int32_t)>(parent->Vtable[96])(parent,(std::min)(count,6)-1);
 }
 for(int i=next;i<=last;++i) { Hide_Widget_SI(Widget_At_SI(i),1); Set_Flag_Pair(models.Models[i-first],1); }
 };
 finish(friendly,a,0x27e,0x288,s->Friendly);
 for(int i=pa;i<=0x293;++i) Hide_Widget_SI(Widget_At_SI(i),1);
 finish(enemy,b,0x295,0x29f,s->Enemy);
 for(int i=pb;i<=0x2aa;++i) Hide_Widget_SI(Widget_At_SI(i),1);
}
REIMPL_REPLACE(0x14031af30,leaf::Update_Object_Buttons_SI);
bool Create_Line_SI(void* object,const float* start,const float* end,const char* texture,const void* color,float width,const char* alternate,std::uint32_t flags) {
 auto* s=static_cast<Line_SI*>(object); if(!texture) return false;
 if(alternate) { for(std::size_t i=0;;++i) { char c=alternate[i]; s->AlternateName[i]=c; if(!c) break; } Replace_Texture_SI(s->Alternate,Load_Texture_Wrapper_BT(alternate,1,1)); }
 else if(s->Alternate) {
 // signature from call site 14037eb5e: rcx=alternate, no other defined argument after previous virtual call.
 auto** table=*static_cast<void***>(s->Alternate); reinterpret_cast<void(*)(void*)>(table[1])(s->Alternate); s->Alternate=nullptr;
 }
 s->Flags=flags; Replace_Texture_SI(s->Texture,Load_Texture_Wrapper_BT(texture,1,1));
 std::memcpy(s->Color,color,16); s->Start={start[0],start[1],start[2]}; s->End={end[0],end[1],end[2]}; for(std::size_t i=0;;++i) { char c=texture[i]; s->Name[i]=c; if(!c) break; }
 if(!s->Texture) { Debug_Printf("LineSubClass::Create_Line -- Unable to load texture '%s'\012",texture); return false; }
 if(width<=0.0f) width=static_cast<float>(leaf_f::Get_Cached_Value_18(static_cast<leaf_f::CachedPairOwner*>(s->Texture)));
 s->Width=width;
 if(s->Vertices) { game_stl::Game_Delete(s->Vertices,12); s->Vertices=nullptr; }
 if(s->UV) { game_stl::Game_Delete(s->UV,8); s->UV=nullptr; }
 if(s->Mode==0) {
 Allocate_Line_SI(s,6); s->Segments=1; float length=Line_Length_SI(s);
 s->UV[0]={1,1}; s->Vertices[0]={-s->Width*0.5f,0,0}; s->UV[1]={1,0}; s->Vertices[1]={-s->Width*0.5f,0,length}; s->UV[2]={0,0}; s->Vertices[2]={s->Width*0.5f,0,length}; s->UV[3]={0,0}; s->Vertices[3]={s->Width*0.5f,0,length}; s->UV[4]={0,1}; s->Vertices[4]={s->Width*0.5f,0,0}; s->UV[5]={1,1}; s->Vertices[5]={-s->Width*0.5f,0,0};
 } else if(s->Mode==1) {
 float savedWidth=s->Width; float ratio=Line_Length_SI(s)/(savedWidth*200.0f);
 // COMISS 1,ratio / JBE takes NaN to the segmented path.
 if(ratio<1.0f) { s->Segments=1; Allocate_Line_SI(s,6); float length=Line_Length_SI(s); Line_Quad_SI(s,0,savedWidth,0,length,length/savedWidth); }
 else {
 s->Segments=static_cast<std::int32_t>(std::ceil(ratio)); float full=std::floor(ratio);
 if(s->Vertices) { game_stl::Game_Delete(s->Vertices,12); s->Vertices=nullptr; } if(s->UV) { game_stl::Game_Delete(s->UV,8); s->UV=nullptr; }
 auto count=static_cast<std::int32_t>(static_cast<std::uint32_t>(s->Segments)*6u); Allocate_Line_SI(s,count);
 float step=savedWidth*200.0f; float distance=0; std::uint32_t used=0;
 if(full>0) { std::int32_t i=0; do { Line_Quad_SI(s,used,savedWidth,distance+0.0f,distance+step,200); distance=distance+step; used+=6; ++i; } while(static_cast<float>(i)<full); }
 if(static_cast<float>(s->Segments)!=full) { float remaining=Line_Length_SI(s)-step*full; Line_Quad_SI(s,static_cast<std::int32_t>(used),savedWidth,distance+0.0f,distance+remaining,remaining/savedWidth); }
 }
 } else return false;
 Look_At_Matrix_CH(s->Matrix,&s->Start.X,&s->End.X,0.0f); Update_Line_Segments_CF(s); return true;
}
REIMPL_REPLACE(0x14037eaa0,leaf::Create_Line_SI);
}

#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
namespace {
// Terrain blend material, stride 0xb0 established by 1401b979d/1401b97b6.
struct TerrainMaterial_SI { void* Diffuse; std::uint8_t Pad08[0x20]; float DiffuseColor[3],SpecularColor[3]; std::uint8_t Pad40[0x10]; float TexU[4],TexV[4]; std::uint8_t Pad70[0x18]; void* Normal; std::uint8_t Pad90[0x20]; };
static_assert(sizeof(TerrainMaterial_SI)==0xb0);
static_assert(offsetof(TerrainMaterial_SI,Diffuse)==0);
static_assert(offsetof(TerrainMaterial_SI,DiffuseColor)==0x28);
static_assert(offsetof(TerrainMaterial_SI,SpecularColor)==0x34);
static_assert(offsetof(TerrainMaterial_SI,TexU)==0x50);
static_assert(offsetof(TerrainMaterial_SI,TexV)==0x60);
static_assert(offsetof(TerrainMaterial_SI,Normal)==0x88);
struct TerrainData_SI { std::uint8_t Pad[0xc8]; TerrainMaterial_SI* Materials; };
static_assert(offsetof(TerrainData_SI,Materials)==0xc8);
struct TerrainEffect_SI { std::uint8_t Pad[0xf8]; void* Effect; };
static_assert(offsetof(TerrainEffect_SI,Effect)==0xf8);
struct Terrain_SI { TerrainData_SI* Data; TerrainEffect_SI* Render; };
static_assert(offsetof(Terrain_SI,Data)==0);
static_assert(offsetof(Terrain_SI,Render)==8);
struct TerrainDraw_SI { std::uint32_t Primitives; std::int32_t Triangles; std::uint8_t Pad08[8]; std::int32_t MaterialA,MaterialB; void* Indices; void* Blend; };
static_assert(offsetof(TerrainDraw_SI,Primitives)==0);
static_assert(offsetof(TerrainDraw_SI,Triangles)==4);
static_assert(offsetof(TerrainDraw_SI,MaterialA)==0x10);
static_assert(offsetof(TerrainDraw_SI,MaterialB)==0x14);
static_assert(offsetof(TerrainDraw_SI,Indices)==0x18);
static_assert(offsetof(TerrainDraw_SI,Blend)==0x20);
struct TerrainStats_SI { float Triangles,Draws; std::uint8_t Pad08[0x28]; };
static_assert(sizeof(TerrainStats_SI)==0x30);
static_assert(offsetof(TerrainStats_SI,Triangles)==0);
static_assert(offsetof(TerrainStats_SI,Draws)==4);
}
namespace leaf {
void Draw_Terrain_Blend_SI(void* object,const void* record) {
 auto* s=static_cast<Terrain_SI*>(object); auto* draw=static_cast<const TerrainDraw_SI*>(record);
 auto* a=s->Data->Materials+draw->MaterialA; auto* b=s->Data->Materials+draw->MaterialB;
 alD3dEffect_Set_Texture_OY(s->Render->Effect,"DiffuseTexture0",a->Diffuse);
 alD3dEffect_Set_Texture_OY(s->Render->Effect,"DiffuseTexture1",b->Diffuse);
 alD3dEffect_Set_Texture_OY(s->Render->Effect,"NormalTexture0",a->Normal);
 alD3dEffect_Set_Texture_OY(s->Render->Effect,"NormalTexture1",b->Normal);
 alD3dEffect_Set_Texture_OY(s->Render->Effect,"BlendTexture",draw->Blend);
 float diffuse[4]{a->DiffuseColor[0],a->DiffuseColor[1],a->DiffuseColor[2],1};
 float specular[4]{a->SpecularColor[0],a->SpecularColor[1],a->SpecularColor[2],1};
 Set_Effect_Value_RX(s->Render->Effect,"MaterialDiffuse0",diffuse,16);
 Set_Effect_Value_RX(s->Render->Effect,"MaterialSpecular0",specular,16);
 Set_Effect_Value_RX(s->Render->Effect,"TexU0",a->TexU,16);
 Set_Effect_Value_RX(s->Render->Effect,"TexV0",a->TexV,16);
 diffuse[0]=b->DiffuseColor[0]; diffuse[1]=b->DiffuseColor[1]; diffuse[2]=b->DiffuseColor[2]; diffuse[3]=1;
 specular[0]=b->SpecularColor[0]; specular[1]=b->SpecularColor[1]; specular[2]=b->SpecularColor[2]; specular[3]=1;
 Set_Effect_Value_RX(s->Render->Effect,"MaterialDiffuse1",diffuse,16);
 Set_Effect_Value_RX(s->Render->Effect,"MaterialSpecular1",specular,16);
 Set_Effect_Value_RX(s->Render->Effect,"TexU1",b->TexU,16);
 Set_Effect_Value_RX(s->Render->Effect,"TexV1",b->TexV,16);
 // The wrapper tail-forwards to ID3DXEffect slot 65, CommitChanges(), whose only argument is this.
 // rdx/r8/r9 left by SetValue are unused by that COM method, so they are don't-care here.
 Commit_Backend_RW(s->Render->Effect,0,0,0);
 Set_Cached_Indices_LY(draw->Indices); Draw_Indexed_Primitive_NA(4,0,0,0x400,0,draw->Primitives);
 auto index=*engine::graphics::Statistics_Field<std::int32_t,0>(); auto& stats=engine::graphics::Statistics_Field<TerrainStats_SI,16>()[index];
 stats.Draws=stats.Draws+1.0f; stats.Triangles=static_cast<float>(draw->Triangles)+stats.Triangles;
}
REIMPL_REPLACE(0x1401b9770,leaf::Draw_Terrain_Blend_SI);
}

namespace {
static_assert(offsetof(State_SI,Vtable)==0);
static_assert(offsetof(RefInt24_SI,Ref)==0);
static_assert(offsetof(XmlAction_SI,Vtable)==0);
static_assert(offsetof(XmlAbility_SI,Vtable)==0);
static_assert(offsetof(Budget_SI,Name)==0);
static_assert(offsetof(AbilityArray_SI,Data)==0);
static_assert(offsetof(AbilityArray_SI,Count)==8);
static_assert(offsetof(AbilityTest_SI,Vtable)==0);
static_assert(offsetof(KeyNode_SI,Next)==0);
static_assert(offsetof(KeyNode_SI,Prev)==8);
static_assert(offsetof(KeyList_SI,Head)==0);
static_assert(offsetof(KeyList_SI,Size)==8);
static_assert(offsetof(PickQuery_SI,Result)==0);
static_assert(offsetof(PickOwner_SI,Vtable)==0);
static_assert(offsetof(PickResult_SI,Hit)==0);
static_assert(offsetof(PickResult_SI,Flag)==1);
static_assert(offsetof(PickResult_SI,Normal)==8);
static_assert(offsetof(PickResult_SI,Zeros)==0x18);
static_assert(offsetof(SceneFields_SI,Pending)==0);
static_assert(offsetof(Effect_SI,Vtable)==0);
static_assert(offsetof(EffectTarget_SI,Vtable)==0);
static_assert(offsetof(Widget_SI,Vtable)==0);
static_assert(offsetof(WidgetModels_SI,Models)==8);
static_assert(offsetof(TerrainStats_SI,Triangles)==0);
}
namespace leaf {void Allocate_Line_Geometry_SI(void* line,std::int64_t count){::Allocate_Line_SI(static_cast<Line_SI*>(line),count);}}
