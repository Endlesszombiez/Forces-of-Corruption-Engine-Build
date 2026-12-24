#include "game/modes/land_pathfinder.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/ai/group_scratch.hpp"
#include "game/production/pending_records.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/leaf/leaf_ik/leaf_api_ik.hpp"
#include "game/render/model_link.hpp"
#include "game/story/queued_events.hpp"
#include "game/players/index_lookup.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/ui/control_notification.hpp"
#include <cmath>
#include <stdexcept>
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/application/runtime.hpp"
#include "game/render/terrain_material.hpp"
#include "game/render/terrain_shadow.hpp"
#include "game/render/primitive_effects.hpp"
#include "game/render/effect_techniques.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/packet_sender.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
// Leaf group ty; original names are unknown unless stated otherwise.
#include "game/players/registry_access.hpp"
#include "game/statics/static_templates.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include <intrin.h>
#include <windows.h>
#include <cstddef>
#include <cstring>
#include <cstdlib>
namespace {
template<class F> F Slot_TY(void* p,std::size_t slot) { return (*static_cast<F**>(p))[slot]; }
struct Vector24Record_TY { std::uint8_t Data[24]; };
struct Polygon_TY { std::uint8_t Data[48]; };
using Pair16_TY=engine::ai::Group_Pair_Record;
static_assert(sizeof(Vector24Record_TY)==24);
static_assert(sizeof(Polygon_TY)==48);
static_assert(sizeof(Pair16_TY)==16);
// 140223970: thread owner, joined before scalar deletion.
struct ThreadOwner_TY { std::uint8_t Pad[0x130]; void* Thread; };
static_assert(offsetof(ThreadOwner_TY,Thread)==0x130);
// 1402090b0: two reference lists and a critical section.
struct PacketOwner_TY { std::uint8_t Pad[8]; std::uint8_t ListA[0x48]; std::uint8_t ListB[0x50]; CRITICAL_SECTION Lock; };
static_assert(offsetof(PacketOwner_TY,ListA)==8);
static_assert(offsetof(PacketOwner_TY,ListB)==0x50);
static_assert(offsetof(PacketOwner_TY,Lock)==0xa0);
struct RenderOwner_TY { std::uint8_t Pad[0x38]; void* Render; };
static_assert(offsetof(RenderOwner_TY,Render)==0x38);
struct RenderState_TY { std::uint8_t Pad[0x140]; std::uint8_t Enabled; };
static_assert(offsetof(RenderState_TY,Enabled)==0x140);
struct RefVectorOwner_TY { std::uint8_t Pad[0x28]; game_stl::Vector<void*> Items; };
static_assert(offsetof(RefVectorOwner_TY,Items)==0x28);
struct TwoPointers_TY { std::uint8_t Pad[0x18]; std::uint64_t A,B; };
static_assert(offsetof(TwoPointers_TY,A)==0x18);
static_assert(offsetof(TwoPointers_TY,B)==0x20);
struct TextTriple_TY { game_stl::String A,B,C; std::uint64_t D,E; };
static_assert(offsetof(TextTriple_TY,A)==0);
static_assert(offsetof(TextTriple_TY,B)==0x20);
static_assert(offsetof(TextTriple_TY,C)==0x40);
static_assert(offsetof(TextTriple_TY,D)==0x60);
static_assert(offsetof(TextTriple_TY,E)==0x68);
struct EffectSettings_TY { std::uint8_t Pad[0x368]; float Value; std::uint8_t Gap[4]; game_stl::String Name; };
static_assert(offsetof(EffectSettings_TY,Value)==0x368);
static_assert(offsetof(EffectSettings_TY,Name)==0x370);
}
namespace leaf {
std::int32_t Unlock_Vertex_Buffer_TY() { return Unlock_Current_Vertex_Buffer_LX(); }
REIMPL_REPLACE(0x14013d6f0,leaf::Unlock_Vertex_Buffer_TY);
void* Construct_C_String_TY(void* self,const char* text) {
 auto* s=static_cast<game_stl::String*>(self); s->Capacity=15; s->Pointer=nullptr; s->Size=0;
 Assign_String_TA(s,text,std::strlen(text)); return self;
}
REIMPL_REPLACE(0x14008c6e0,leaf::Construct_C_String_TY);
void Join_And_Delete_Thread_TY(void* self) {
 auto* o=static_cast<ThreadOwner_TY*>(self); if(!o->Thread) return;
 Stop_Thread_SU(o->Thread);
 // Signature from call site 14022399e: rcx reloaded thread, edx=1; scalar deleting destructor slot 0.
 if(o->Thread) Slot_TY<void*(*)(void*,std::uint32_t)>(o->Thread,0)(o->Thread,1);
 o->Thread=nullptr;
}
REIMPL_REPLACE(0x140223970,leaf::Join_And_Delete_Thread_TY);
void Draw_Enabled_Render_TY(void* self) {
 auto* o=static_cast<RenderOwner_TY*>(self); if(!o->Render) return;
 // Signature from call sites 14028c535/547: rcx receiver, eax result, no other defined arguments.
 auto type=Slot_TY<std::uint32_t(*)(void*)>(o->Render,28)(o->Render);
 if(type!=1 && Slot_TY<std::uint32_t(*)(void*)>(o->Render,28)(o->Render)!=2) return;
 // Signature from call site 14028c559: rcx receiver; rax returned object.
 auto* render=Slot_TY<RenderState_TY*(*)(void*)>(o->Render,61)(o->Render);
 if(render->Enabled) Draw_Cached_Vertices_TF(render);
}
REIMPL_REPLACE(0x14028c520,leaf::Draw_Enabled_Render_TY);
void Copy_Dword_Range_TY(void* self,const std::uint32_t* first,const std::uint32_t* last) {
 auto* v=static_cast<game_stl::Vector<std::uint32_t>*>(self); auto* storage=v->First;
 const auto bytes=reinterpret_cast<std::uintptr_t>(last)-reinterpret_cast<std::uintptr_t>(first);
 if((bytes>>2)>v->capacity()) { Discard_And_Grow_Dwords_ST(v,bytes>>2); storage=v->First; }
 std::memmove(storage,first,bytes); v->Last=reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uintptr_t>(storage)+bytes);
}
REIMPL_REPLACE(0x140536e60,leaf::Copy_Dword_Range_TY);
void Append_Reference_TY(void* self,void* value) {
 auto* o=static_cast<RefVectorOwner_TY*>(self);
 // Signatures from call sites 14066eee0/efa/ef1c: slot 0 AddRef, slot 1 Release; second AddRef also receives defined rdx destination slot.
 // rdx is also defined as the incoming value at the first call (rule 6).
 if(value) Slot_TY<void(*)(void*,void*)>(value,0)(value,value);
 if(o->Items.Last!=o->Items.End) {
  *o->Items.Last=value;
  if(value) Slot_TY<void(*)(void*,void*)>(value,0)(value,o->Items.Last);
  ++o->Items.Last;
 } else Insert_Ref_Vector_TB(&o->Items,o->Items.Last,&value);
 if(value) Slot_TY<void(*)(void*)>(value,1)(value);
}
REIMPL_REPLACE(0x14066eec0,leaf::Append_Reference_TY);
void* Collect_Two_Pointers_TY(void* self,void* output) {
 auto* o=static_cast<TwoPointers_TY*>(self); auto* v=static_cast<game_stl::Vector<std::uint64_t>*>(output);
 v->First=nullptr;v->Last=nullptr;v->End=nullptr;
 if(o->A) Insert_Qword_Vector_TB(v,nullptr,&o->A);
 if(o->B) { if(v->Last!=v->End) *v->Last++=o->B; else Insert_Qword_Vector_TB(v,v->Last,&o->B); }
 return output;
}
REIMPL_REPLACE(0x1406ac6f0,leaf::Collect_Two_Pointers_TY);
void* Concatenate_And_Move_String_TY(void* output,void* left,const void* right) {
 auto* b=static_cast<const game_stl::String*>(right);
 auto* a=static_cast<game_stl::String*>(Append_String_TY(left,b->c_str(),b->Size));
 auto* result=static_cast<game_stl::String*>(output);
 result->Pointer=nullptr;result->Size=0;result->Capacity=0;
 std::memcpy(result,a,sizeof(*a)); a->Size=0;a->Buffer[0]=0;a->Capacity=15;return output;
}
REIMPL_REPLACE(0x14043e9e0,leaf::Concatenate_And_Move_String_TY);
void* Copy_Text_Triple_TY(void* self,const void* source) {
 auto* d=static_cast<TextTriple_TY*>(self);auto* s=static_cast<const TextTriple_TY*>(source);
 d->D=s->D;d->E=s->E;
 if(&d->A!=&s->A) Assign_String_TA(&d->A,s->A.c_str(),s->A.Size);
 if(&d->B!=&s->B) Assign_String_TA(&d->B,s->B.c_str(),s->B.Size);
 if(&d->C!=&s->C) Assign_String_TA(&d->C,s->C.c_str(),s->C.Size);
 return self;
}
REIMPL_REPLACE(0x140478af0,leaf::Copy_Text_Triple_TY);
void Clip_Polygon_Range_TY(void* self,const float* plane) {
 auto* v=static_cast<game_stl::Vector<Polygon_TY>*>(self);
 std::uint32_t i=0;
 if(v->size()!=0) do { Clip_Polygon_To_Plane_TU(v->First+i,plane); ++i; } while(i<v->size());
}
REIMPL_REPLACE(0x14019bd20,leaf::Clip_Polygon_Range_TY);


void Resize_Pairs_Zero_TY(void* self,std::uint64_t count) {
 auto* v=static_cast<game_stl::Vector<Pair16_TY>*>(self);auto size=v->size();
 if(count<size) { v->Last=v->First+count;return; }
 if(count>size) { if(count>v->capacity()) { Grow_Zero_Vector16_TD(v,count);return; }
 auto* old=v->Last; if(count!=size) { std::memset(old,0,(count-size)*16);old+=count-size; } v->Last=old; }
}
REIMPL_REPLACE(0x140058950,leaf::Resize_Pairs_Zero_TY);
void* Copy_Record24_Vector_TY(void* self,const void* source) {
 auto* d=static_cast<game_stl::Vector<Vector24Record_TY>*>(self);auto* s=static_cast<const game_stl::Vector<Vector24Record_TY>*>(source);
 if(d!=s) { auto* begin=s->First;auto bytes=reinterpret_cast<std::uintptr_t>(s->Last)-reinterpret_cast<std::uintptr_t>(begin);
 auto* storage=d->First; if(d->capacity()<bytes/24) { Reset_Record24_Capacity_SY(d,bytes/24);storage=d->First; }
 std::memmove(storage,begin,bytes);d->Last=reinterpret_cast<Vector24Record_TY*>(reinterpret_cast<std::uintptr_t>(storage)+bytes); }
 return self;
}
REIMPL_REPLACE(0x1406bf2d0,leaf::Copy_Record24_Vector_TY);
void Parse_Effect_Setting_TY(void* self,std::int32_t field,const void* input_v) {
 auto* input=static_cast<const game_stl::String* const*>(input_v);
 auto* o=static_cast<EffectSettings_TY*>(self);
 if(field==0) { o->Value=static_cast<float>(std::atof((*input)->c_str())); }
 else if(field==1 && &o->Name!=*input) Assign_String_TA(&o->Name,(*input)->c_str(),(*input)->Size);
}
REIMPL_REPLACE(0x1404666d0,leaf::Parse_Effect_Setting_TY);
}

namespace {
struct WideAndPairs_TY { game_stl::WString Text; Pair16_TY A,B; };
static_assert(offsetof(WideAndPairs_TY,Text)==0);
static_assert(offsetof(WideAndPairs_TY,A)==0x20);
static_assert(offsetof(WideAndPairs_TY,B)==0x30);
struct TextEntry_TY { std::uint32_t Id; std::uint8_t Pad[0x94]; WideAndPairs_TY* Description; };
static_assert(offsetof(TextEntry_TY,Id)==0);
static_assert(offsetof(TextEntry_TY,Description)==0x98);
struct TextEntryOwner_TY { std::uint8_t Pad[0xa8]; TextEntry_TY** Entries; std::uint8_t Gap[0xe8]; std::int32_t Count; };
static_assert(offsetof(TextEntryOwner_TY,Entries)==0xa8);
static_assert(offsetof(TextEntryOwner_TY,Count)==0x198);
struct PointerMode_TY { std::uint8_t Pad[0x18]; game_stl::String Name; std::int32_t A,B; std::uint8_t Gap[0x1c]; std::int32_t C; std::uint8_t Tail[0x10]; };
// C overlaps the following record's prefix, exactly as 140262a82 writes it.
static_assert(offsetof(PointerMode_TY,Name)==0x18);
static_assert(offsetof(PointerMode_TY,A)==0x38);
static_assert(offsetof(PointerMode_TY,B)==0x3c);
static_assert(offsetof(PointerMode_TY,C)==0x5c);
struct ModeOwner_TY { std::uint8_t Disabled; };
static_assert(offsetof(ModeOwner_TY,Disabled)==0);
struct ModeTable_TY { std::uint8_t Bytes[0x50]; };
static_assert(sizeof(ModeTable_TY)==0x50);
struct AnimationRecord_TY { std::uint8_t Pad[0x40]; game_stl::String Name; std::uint8_t Gap[0xcc]; float Scale; std::uint32_t A,B; std::uint8_t Tail[0x60]; };
static_assert(sizeof(AnimationRecord_TY)==0x198);
static_assert(offsetof(AnimationRecord_TY,Name)==0x40);
static_assert(offsetof(AnimationRecord_TY,Scale)==0x12c);
static_assert(offsetof(AnimationRecord_TY,A)==0x130);
static_assert(offsetof(AnimationRecord_TY,B)==0x134);
struct AnimationOwner_TY { std::uint8_t Pad[0x90]; AnimationRecord_TY* Records; std::uint8_t Gap[8]; std::int32_t Current; };
static_assert(offsetof(AnimationOwner_TY,Records)==0x90);
static_assert(offsetof(AnimationOwner_TY,Current)==0xa0);
struct WideDynamicVector_TY { void* Vtable; game_stl::WString* Data; std::int32_t Count; std::uint32_t Flags; };
static_assert(offsetof(WideDynamicVector_TY,Data)==8);
static_assert(offsetof(WideDynamicVector_TY,Count)==0x10);
static_assert(offsetof(WideDynamicVector_TY,Flags)==0x14);
struct GadgetEntry_TY { std::int32_t Id; std::uint8_t Pad[0xdc]; std::uint8_t Disabled; };
static_assert(offsetof(GadgetEntry_TY,Id)==0);
static_assert(offsetof(GadgetEntry_TY,Disabled)==0xe0);
struct GadgetNode_TY { GadgetNode_TY* Next; GadgetNode_TY* Prev; GadgetEntry_TY* Entry; };
static_assert(offsetof(GadgetNode_TY,Next)==0);
static_assert(offsetof(GadgetNode_TY,Entry)==0x10);
struct GadgetListOwner_TY { std::uint8_t Pad[0x90]; GadgetNode_TY* Head; std::uint64_t Count; };
static_assert(offsetof(GadgetListOwner_TY,Head)==0x90);
static_assert(offsetof(GadgetListOwner_TY,Count)==0x98);
}
namespace leaf {
std::uint32_t Get_Text_Entry_TY(void* self,std::int32_t index,void* text,void* pair_a,void* pair_b) {
 auto* o=static_cast<TextEntryOwner_TY*>(self);auto* out=static_cast<game_stl::WString*>(text);
 if(o->Count>0 && index<o->Count) {
 auto* e=o->Entries[index];auto* d=e->Description;
 if(out!=&d->Text) { Assign_Wide_Text_TC(out,d->Text.c_str(),d->Text.Size);d=e->Description; }
 std::memcpy(pair_a,&d->A,16);std::memcpy(pair_b,&e->Description->B,16);return e->Id;
 }
 out->Size=0;const_cast<wchar_t*>(out->c_str())[0]=0;return 0xffffffff;
}
REIMPL_REPLACE(0x1401ce760,leaf::Get_Text_Entry_TY);
bool Set_Animation_Name_TY(void* self,void* name,std::int32_t index) {
 auto* o=static_cast<AnimationOwner_TY*>(self);auto* s=static_cast<game_stl::String*>(name);
 if(index<0) index=o->Current;
 auto* d=&o->Records[index].Name;d->Size=0;const_cast<char*>(d->c_str())[0]=0;
 d=&o->Records[index].Name;if(d!=s) Assign_String_TA(d,s->c_str(),s->Size);
 if(s->Size==0) { o->Records[index].Scale=1.0f;o->Records[index].A=0;o->Records[index].B=0; }
 game_stl::Tidy(s);return true;
}
REIMPL_REPLACE(0x140276c40,leaf::Set_Animation_Name_TY);
bool Erase_Wide_Dynamic_Element_TY(void* self,std::int32_t index) {
 auto* v=static_cast<WideDynamicVector_TY*>(self);if(index<0 || index>=v->Count) return false;
 const auto remaining=v->Count-index-1;
 if(remaining) {
 if(v->Flags&0x80000000) std::memmove(v->Data+index,v->Data+index+1,static_cast<std::size_t>(remaining)*32);
 else for(std::int32_t i=0;i<remaining;++i) {
 auto* d=v->Data+index+i;auto* src=v->Data+index+i+1;
 if(d!=src) Assign_Wide_Text_TC(d,src->c_str(),src->Size);
 }
 }
 --v->Count;return true;
}
REIMPL_REPLACE(0x1402269d0,leaf::Erase_Wide_Dynamic_Element_TY);
void Get_Gadget_Wide_Name_TY(void* self,std::int32_t id,const std::string* key,void* output) {
 auto* o=static_cast<GadgetListOwner_TY*>(self);auto* out=static_cast<game_stl::WString*>(output);
 out->Size=0;const_cast<wchar_t*>(out->c_str())[0]=0;if(!o->Count) return;
 for(auto* node=o->Head->Next;node!=o->Head;node=node->Next) {
 auto* e=node->Entry;if(e->Disabled || e->Id!=id) continue;
 if(!e) return;auto* object=Find_Entry_By_Name(e,key);if(!object) return;
 // Signature from call site 1401c2438: rcx object, rdx is only vtable scratch; rax string pointer.
 auto* text=Slot_TY<game_stl::WString*(*)(void*)>(object,22)(object);
 if(out!=text) Assign_Wide_Text_TC(out,text->c_str(),text->Size);return;
 }
}
REIMPL_REPLACE(0x1401c23c0,leaf::Get_Gadget_Wide_Name_TY);
std::uint32_t Load_Qword_References_TY(void* input,void* output) {
 auto* r=static_cast<ChunkReaderClass*>(input);auto* v=static_cast<game_stl::Vector<std::uint64_t>*>(output);
 v->Last=v->First;std::uint8_t ok=1;
 if(r->Open_Micro_Chunk()) { do {
 if(r->Cur_Micro_Chunk_Id()==3) { std::uint64_t value;ok&=static_cast<std::uint8_t>(r->Read(&value,8,nullptr));
 if(ok) { if(v->Last==v->End) Insert_Qword_SV(v,v->Last,&value);else *v->Last++=value; } }
 r->Close_Micro_Chunk();
 } while(r->Open_Micro_Chunk()); if(!ok) return 0; }
 std::uint32_t i=0;if(v->size()) do {foundation::enqueue_reference_fixup(reinterpret_cast<std::uintptr_t>(v->First+i),v->First[i],0,0);++i;} while(i<v->size());
 return ok;
}
REIMPL_REPLACE(0x14040a6b0,leaf::Load_Qword_References_TY);
std::uint32_t Load_Global_References_TY(void* input) {
 auto* r=static_cast<ChunkReaderClass*>(input);std::uint8_t ok=1;
 while(r->Open_Chunk()) {
 if(r->Cur_Chunk_Id()==0x11) ok&=static_cast<std::uint8_t>(Load_Qword_References_TY(r,engine::production::Pending_Records()));
 else ok=0;
 r->Close_Chunk();
 } return ok;
}
REIMPL_REPLACE(0x14053c390,leaf::Load_Global_References_TY);
}

namespace {
struct TlsEpoch_TY { std::uint8_t Pad[0xd4]; std::int32_t Epoch; };
static_assert(offsetof(TlsEpoch_TY,Epoch)==0xd4);
template<class Init> void Static_Guard_TY(std::uintptr_t guard,std::uintptr_t dtor,Init init) {
 auto** tls=reinterpret_cast<TlsEpoch_TY**>(__readgsqword(0x58));
 if(*reimpl::at<std::int32_t>(guard)<=tls[*reimpl::at<std::uint32_t>(0x140b3b9a0)]->Epoch) return;
 reimpl::call<void>(0x14076a054,reimpl::at<void>(guard));
 if(*reimpl::at<std::int32_t>(guard)==-1) {init();reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(dtor));reimpl::call<void>(0x140769ff4,reimpl::at<void>(guard));}
}
struct CurrentPlayer_TY { std::uint8_t Pad[0x183]; std::uint8_t Ready; };
static_assert(offsetof(CurrentPlayer_TY,Ready)==0x183);
struct GridOwner_TY { std::uint8_t Pad[0x38]; std::uint8_t Grid; };
static_assert(offsetof(GridOwner_TY,Grid)==0x38);
struct Editbox_TY { std::uint8_t Pad[0x2c0]; std::uint8_t Active,Changed; };
static_assert(offsetof(Editbox_TY,Active)==0x2c0);
static_assert(offsetof(Editbox_TY,Changed)==0x2c1);
struct RenderLayout_TY { std::uint8_t Pad[0x38]; std::uint32_t ScaleBits; };
static_assert(offsetof(RenderLayout_TY,ScaleBits)==0x38);
struct LayoutOwner_TY { RenderLayout_TY* Layout; std::uint8_t Pad[0x10]; std::int32_t Mode; };
static_assert(offsetof(LayoutOwner_TY,Layout)==0);
static_assert(offsetof(LayoutOwner_TY,Mode)==0x18);
struct RefTextBlock_TY { void* Ref;game_stl::String Name;std::uint32_t Values[22];std::uint8_t Flags[3];std::uint8_t Pad;std::uint32_t Value;void* Ref2;game_stl::String Name2; };
static_assert(offsetof(RefTextBlock_TY,Ref)==0);
static_assert(offsetof(RefTextBlock_TY,Name)==8);
static_assert(offsetof(RefTextBlock_TY,Values)==0x28);
static_assert(offsetof(RefTextBlock_TY,Flags)==0x80);
static_assert(offsetof(RefTextBlock_TY,Value)==0x84);
static_assert(offsetof(RefTextBlock_TY,Ref2)==0x88);
static_assert(offsetof(RefTextBlock_TY,Name2)==0x90);
struct WideMapNode_TY { WideMapNode_TY* Left;WideMapNode_TY* Parent;WideMapNode_TY* Right;std::uint8_t Color,Nil;std::uint8_t Pad[6];std::uint32_t Key;std::uint8_t Gap[4];game_stl::WString Text; };
static_assert(offsetof(WideMapNode_TY,Left)==0);
static_assert(offsetof(WideMapNode_TY,Parent)==8);
static_assert(offsetof(WideMapNode_TY,Right)==0x10);
static_assert(offsetof(WideMapNode_TY,Nil)==0x19);
static_assert(offsetof(WideMapNode_TY,Key)==0x20);
static_assert(offsetof(WideMapNode_TY,Text)==0x28);
static_assert(sizeof(WideMapNode_TY)==0x48);
struct PackedTextKey_TY { std::uint32_t Index,Key;std::uint64_t Extra; };
static_assert(offsetof(PackedTextKey_TY,Index)==0);
static_assert(offsetof(PackedTextKey_TY,Key)==4);
static_assert(sizeof(PackedTextKey_TY)==16);
struct TextDatabase_TY { std::uint8_t Loaded;std::uint8_t Pad[3];std::uint32_t Count;PackedTextKey_TY* Keys;game_stl::WString* Text;std::uint8_t Gap[8];WideMapNode_TY* Head;std::uint64_t Size; };
static_assert(offsetof(TextDatabase_TY,Loaded)==0);
static_assert(offsetof(TextDatabase_TY,Count)==4);
static_assert(offsetof(TextDatabase_TY,Keys)==8);
static_assert(offsetof(TextDatabase_TY,Text)==0x10);
static_assert(offsetof(TextDatabase_TY,Head)==0x20);
static_assert(offsetof(TextDatabase_TY,Size)==0x28);
struct PairSourceRecord_TY { void* Key;std::uint8_t Pad[0x48]; };
static_assert(sizeof(PairSourceRecord_TY)==0x50);
static_assert(offsetof(PairSourceRecord_TY,Key)==0);
struct PairSource_TY { std::uint8_t Pad[0xb8]; std::int32_t* Indices;std::uint8_t Gap[0x28];PairSourceRecord_TY* Records;std::uint8_t Gap2[0x48];game_stl::Vector<void*> Values;game_stl::Vector<void*> Other;std::uint8_t Gap3[0x30];std::int32_t Active; };
static_assert(offsetof(PairSource_TY,Indices)==0xb8);
static_assert(offsetof(PairSource_TY,Records)==0xe8);
static_assert(offsetof(PairSource_TY,Values)==0x138);
static_assert(offsetof(PairSource_TY,Other)==0x150);
static_assert(offsetof(PairSource_TY,Active)==0x198);
}
namespace leaf {
void Mark_Map_Download_Ready_TY() {
 net::Packet_Trace_Flag()=0;
 auto* player=static_cast<CurrentPlayer_TY*>(Current_Pointer(::players::Primary_Field<void>()));
 if(player) {reimpl::original<void*(*)(void*,void*)>(0x140288880)(player,reimpl::at<void>(0x140a11da8));player->Ready=1;}
 Broadcast_Map_Download_State_TF();
}
REIMPL_REPLACE(0x1400c9190,leaf::Mark_Map_Download_Ready_TY);
void* Get_Singleton_Token_TY() {return engine::modes::Land_Position_Finder();}
REIMPL_REPLACE(0x140047780,leaf::Get_Singleton_Token_TY);
void Select_Grid_Position_TY(void* self,void* input) {
 Select_Grid_Position_TK(&static_cast<GridOwner_TY*>(self)->Grid,input,engine::modes::fighter_cells::Placement_Cell(),1);
}
REIMPL_REPLACE(0x1404fafd0,leaf::Select_Grid_Position_TY);
void Clear_Editbox_Changed_TY(void* self) {
 auto* o=static_cast<Editbox_TY*>(self);o->Changed=0;
 if(o->Active) Propagate_Object_Color_TD(self,1);
 else GUIGadgetEditboxClass_Reset_Selection_ML(self);
}
REIMPL_REPLACE(0x1401f42a0,leaf::Clear_Editbox_Changed_TY);
void Set_Render_Layout_TY(void* self,std::int32_t mode) {
 auto* o=static_cast<LayoutOwner_TY*>(self);o->Mode=mode;auto** table=engine::graphics::Phase_Effects<void>();
 if(table[mode]) {
 // Signature from call site 140181626: rcx table entry, edx=0, r8d=0; void slot 8.
 Slot_TY<void(*)(void*,std::uint32_t,std::uint32_t)>(table[mode],8)(table[mode],0,0);
 // Signature from call site 140181632: rcx reloaded entry, edx=0; void slot 9.
 Slot_TY<void(*)(void*,std::uint32_t)>(table[mode],9)(table[mode],0);
 }
 if(mode==6) {o->Layout->ScaleBits=0x3a83126f;Dispatch_Box_Layout_By_Mode(o->Layout);Apply_Camera_Range_TD(o->Layout);}
}
REIMPL_REPLACE(0x1401815f0,leaf::Set_Render_Layout_TY);
void* Copy_Reference_Text_Block_TY(void* self,const void* source) {
 return engine::graphics::Copy_Terrain_Material(self,source);
}
REIMPL_REPLACE(0x140138690,leaf::Copy_Reference_Text_Block_TY);

void* Collect_Matching_Pairs_TY(void* self,void* key) {
 auto* v=&engine::ai::Matching_Group_Pairs_Scratch();if(v->size()) v->Last=v->First;
 auto* o=static_cast<PairSource_TY*>(self);if(!o->Active) return v;
 std::uint32_t count=0,i=0;
 if(o->Values.size()) do {auto* value=o->Values.First[i];if(value) {
 if(count>=o->Other.size()) break;
 if(o->Records[o->Indices[i]].Key==key) {Pair16_TY pair{reinterpret_cast<std::uintptr_t>(o->Other.First[count]),reinterpret_cast<std::uintptr_t>(value)};
 if(v->Last==v->End) Insert_Quad_Vector_TB(v,v->Last,&pair);else *v->Last++=pair;}
 ++count;
 }++i;} while(i<o->Values.size());return v;
}
REIMPL_REPLACE(0x1406c0a00,leaf::Collect_Matching_Pairs_TY);
}

#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/statics/singletons.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/net/bit_stream.hpp"
namespace {
// Minimal GameObject views used by the strategic income and formation routines.
struct PlanetData_TY {std::uint8_t Pad[0x6c];std::uint32_t Owner;std::uint8_t Gap[0x230];float IncomeScale;};
static_assert(offsetof(PlanetData_TY,Owner)==0x6c);
static_assert(offsetof(PlanetData_TY,IncomeScale)==0x2a0);
struct MovementData_TY {std::uint8_t Pad[0x1f0];void* Formation;};
static_assert(offsetof(MovementData_TY,Formation)==0x1f0);
struct WorldObject_TY {
 std::uint8_t Pad[0x58];std::uint32_t Owner;std::uint8_t Gap[0x1c];float Position[3];std::uint8_t Gap2[0x24];MovementData_TY* Movement;
 std::uint8_t Gap3[8];PlanetData_TY* Planet;std::uint8_t Gap4[0x1d8];void* Type;std::uint8_t Gap5[0x10];WorldObject_TY* Linked;
 std::uint8_t Gap6[0x7d];std::int8_t Flag335;std::uint8_t Gap7[7];std::int8_t Flag33d;std::uint8_t Gap8[0xa];std::int8_t Flag348;std::uint8_t Gap9[0x53];std::int8_t Kind39c;
};
static_assert(offsetof(WorldObject_TY,Owner)==0x58);
static_assert(offsetof(WorldObject_TY,Position)==0x78);
static_assert(offsetof(WorldObject_TY,Movement)==0xa8);
static_assert(offsetof(WorldObject_TY,Planet)==0xb8);
static_assert(offsetof(WorldObject_TY,Type)==0x298);
static_assert(offsetof(WorldObject_TY,Linked)==0x2b0);
static_assert(offsetof(WorldObject_TY,Flag335)==0x335);
static_assert(offsetof(WorldObject_TY,Flag33d)==0x33d);
static_assert(offsetof(WorldObject_TY,Flag348)==0x348);
static_assert(offsetof(WorldObject_TY,Kind39c)==0x39c);
struct BehaviorOwner_TY {std::uint8_t Pad[0x28];WorldObject_TY* Object;};
static_assert(offsetof(BehaviorOwner_TY,Object)==0x28);
struct GameMode_TY {std::uint8_t Pad[0x18];void* Registry;};
static_assert(offsetof(GameMode_TY,Registry)==0x18);
struct Registry_TY {std::uint8_t Pad[0x618];std::int32_t Mode;};
static_assert(offsetof(Registry_TY,Mode)==0x618);
struct PlayerIncome_TY {std::uint8_t Pad[0x4c];std::uint32_t Owner;};
static_assert(offsetof(PlayerIncome_TY,Owner)==0x4c);
struct AvailableType_TY {std::uint8_t Pad[0xc1];std::uint8_t Available,Enabled;std::uint8_t Gap[0x7d9];std::uint32_t Level;};
static_assert(offsetof(AvailableType_TY,Available)==0xc1);
static_assert(offsetof(AvailableType_TY,Enabled)==0xc2);
static_assert(offsetof(AvailableType_TY,Level)==0x89c);
struct PlayerTech_TY {std::uint8_t Pad[0x68];void* Faction;std::uint8_t Gap[0x14];std::uint32_t Level;};
static_assert(offsetof(PlayerTech_TY,Faction)==0x68);
static_assert(offsetof(PlayerTech_TY,Level)==0x84);
struct FormationOwner_TY {std::uint8_t Pad[0x10];game_stl::Vector<WorldObject_TY*> Objects;std::uint8_t Map[0x88];game_stl::Vector<void*> A,B,C;};
static_assert(offsetof(FormationOwner_TY,Objects)==0x10);
static_assert(offsetof(FormationOwner_TY,Map)==0x28);
static_assert(offsetof(FormationOwner_TY,A)==0xb0);
static_assert(offsetof(FormationOwner_TY,B)==0xc8);
static_assert(offsetof(FormationOwner_TY,C)==0xe0);
struct ResourceNode_TY {ResourceNode_TY* Next;std::uint8_t Pad[0x28];void* Object;};
static_assert(offsetof(ResourceNode_TY,Next)==0);
static_assert(offsetof(ResourceNode_TY,Object)==0x30);
struct ResourceOwner_TY {std::uint8_t Pad[0x58];ResourceNode_TY* Head;std::uint8_t Gap[0x30];game_stl::Vector<void*> Queue;};
static_assert(offsetof(ResourceOwner_TY,Head)==0x58);
static_assert(offsetof(ResourceOwner_TY,Queue)==0x90);
struct TreeLocation_TY {void* Parent;std::uint32_t Left;std::uint32_t Pad;};
static_assert(offsetof(TreeLocation_TY,Parent)==0);
static_assert(offsetof(TreeLocation_TY,Left)==8);
static_assert(sizeof(TreeLocation_TY)==16);
struct Packet_TY {std::uint8_t Pad[0x78];std::uint32_t Reliable;std::uint8_t Gap[4];std::uint32_t Sequence;};
static_assert(offsetof(Packet_TY,Reliable)==0x78);
static_assert(offsetof(Packet_TY,Sequence)==0x80);
struct NetworkOwner_TY {std::uint8_t Pad[0x98];game_stl::WString Name;std::uint8_t Gap[8];std::uint32_t Value;std::uint8_t Gap2[0x154];std::uint32_t Sequence,Channel,Index;std::uint8_t Gap3[4];std::uint8_t Enabled;std::uint8_t Gap4[7];game_stl::Vector<Pair16_TY> Pairs;float A,B;};
static_assert(offsetof(NetworkOwner_TY,Name)==0x98);
static_assert(offsetof(NetworkOwner_TY,Value)==0xc0);
static_assert(offsetof(NetworkOwner_TY,Sequence)==0x218);
static_assert(offsetof(NetworkOwner_TY,Channel)==0x21c);
static_assert(offsetof(NetworkOwner_TY,Index)==0x220);
static_assert(offsetof(NetworkOwner_TY,Enabled)==0x228);
static_assert(offsetof(NetworkOwner_TY,Pairs)==0x230);
static_assert(offsetof(NetworkOwner_TY,A)==0x248);
static_assert(offsetof(NetworkOwner_TY,B)==0x24c);
struct PlayerState_TY {std::uint8_t Pad[0xb8];std::uint32_t Mode;std::uint8_t Gap[8];std::uint8_t Disabled;};
static_assert(offsetof(PlayerState_TY,Mode)==0xb8);
static_assert(offsetof(PlayerState_TY,Disabled)==0xc4);
struct PacketRecord_TY {std::uint8_t Pad[0x70];std::uint8_t Key[6];std::uint8_t Gap[0x22];std::uint8_t Flag;std::uint8_t Gap2[0x2c];std::uint8_t Sent;};
static_assert(offsetof(PacketRecord_TY,Key)==0x70);
static_assert(offsetof(PacketRecord_TY,Flag)==0x98);
static_assert(offsetof(PacketRecord_TY,Sent)==0xc5);
}
namespace leaf {
float Compute_Order_Range_TY(void* self) {
 auto* o=static_cast<BehaviorOwner_TY*>(self);if(!o->Object) return 0;
 // Signature from call sites 140566f88/fdf: rcx=self, xmm0 range. Slot 40.
 if(GameObject_Can_Move_OT(o->Object)) return Slot_TY<float(*)(void*)>(self,40)(self);
 auto* game=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 140566faa: rcx=mode; eax mode kind. Slot 28.
 auto kind=game?Slot_TY<std::int32_t(*)(void*)>(game,28)(game):*engine::modes::Manager_Field<std::int32_t,0x1c>();
 auto* object=o->Object;if(object->Linked && object->Linked->Flag348!=-1 && kind==2) object=object->Linked;
 auto* movement=object->Movement;float value=Slot_TY<float(*)(void*)>(self,40)(self),extra=0;
 if(!movement || !movement->Formation) return value;
 if(Query_Order_Range_TF(movement->Formation,object,nullptr,&extra)) return extra+value;
 if(kind==1) {if(o->Object->Flag33d!=-1)return value;}else if(kind==2)return value;return 0;
}
REIMPL_REPLACE(0x140566f50,leaf::Compute_Order_Range_TY);
void Update_Persistent_Position_TY(void*,void* source,void* target,std::uint8_t add) {
 if(!source || !target) return;auto* game=*engine::modes::Manager_Field<void*,0x38>();if(!game)return;
 // Signature from call sites 14042f1a6/1e9: boolean slots 30/31; first call retains source,target,add entry arguments.
 if(!Slot_TY<bool(*)(void*,void*,void*,std::uint8_t)>(game,30)(game,source,target,add))return;
 auto* manager=engine::modes::Manager_Field<void,0x0>();
 game=leaf_c::Item_After_Match(static_cast<leaf_c::PointerArrayOwner*>(manager),game);if(!game)return;
 if(Is_Unblocked_Tactical_Owner_NA(manager))return;
 if(!Slot_TY<bool(*)(void*)>(game,31)(game))return;
 auto* key=static_cast<std::uint32_t*>(Next_Mode_Record_PA(manager));if(!key || *key==0x3fffff)return;
 auto* registry=static_cast<GameMode_TY*>(game)->Registry;if(!registry || static_cast<Registry_TY*>(registry)->Mode==9)return;
 auto* obj=static_cast<WorldObject_TY*>(collision::Find_Object_By_Id(registry,*key));if(!obj)return;
 if(!leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(obj->Type),3,-1) || obj->Flag335==-1 || !obj->Planet)return;
 auto* t=static_cast<WorldObject_TY*>(target);auto* s=static_cast<WorldObject_TY*>(source);
 if(add==1) Add_Persistent_Position_ST(obj->Planet,t->Type,t->Position,static_cast<std::uint32_t>(static_cast<std::int32_t>(s->Kind39c)),s->Owner);
 else reimpl::original<bool(*)(void*,void*,const float*)>(0x1404bb3a0)(obj->Planet,t->Type,t->Position);
}
REIMPL_REPLACE(0x14042f160,leaf::Update_Persistent_Position_TY);
float Compute_Total_Income_TY(void* self,void* object,void* target) {
 if(!object || !target)return 0;auto* o=static_cast<WorldObject_TY*>(object);
 float income=o->Type?static_cast<float>(Int_From_Owner_Or_Object_Sub(o->Type,o)):0;
 if(o->Planet)income*=o->Planet->IncomeScale;income+=0.0f;
 income+=Compute_Alignment_Income_SL(self,o,nullptr);auto* planet=o->Planet;
 float base=o->Type?static_cast<float>(Int_From_Owner_Or_Object_Sub(o->Type,o)):0;
 auto* key=First_Element_With_Flag_108((&engine::factions::Primary()));
 auto* p=reinterpret_cast<PlayerIncome_TY*>(leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),key));
 float extra=0;
 if(planet->Owner!=p->Owner) {
 // Signature from call site 1403f849f: rcx global receiver, xmm1=float(zero-extended dword); xmm0 result, slot 2.
 auto* receiver=engine::config::Game_Constants_Field<void,0x128>();auto factor=Slot_TY<float(*)(void*,float)>(receiver,2)(receiver,static_cast<float>(*engine::config::Game_Constants_Field<std::uint32_t,0xf0>()));
 // comiss 0,factor; jae excludes ordered <=0 but includes NaN in the arithmetic.
 if(!(0.0f>=factor))extra=factor*base-base;
 }
 income+=extra;income+=Aggregate_Trade_Route_Modifiers_SZ(self,o,nullptr,1);return income;
}
REIMPL_REPLACE(0x1403f83b0,leaf::Compute_Total_Income_TY);
void Collect_Available_Types_TY(void*,void* output,void* object) {
 if(!object)return;auto* o=static_cast<WorldObject_TY*>(object);
 auto* list=::players::Primary_Field<leaf_c::KeyedArrayOwner>();
 auto* first=static_cast<PlayerTech_TY*>(::players::Native_Index_Lookup<void*(*)(void*,std::uint32_t)>()(list,o->Owner));
 if(!first) {::players::Native_Index_Lookup<void*(*)(void*,std::uint32_t)>()(list,o->Owner);return;}
 auto* faction=first->Faction;
 auto* player=static_cast<PlayerTech_TY*>(::players::Native_Index_Lookup<void*(*)(void*,std::uint32_t)>()(list,o->Owner));if(!faction||!player)return;
 auto level=player->Level;auto* v=static_cast<game_stl::Vector<void*>*>(output);if(v->capacity()<10)Reserve_Copy_Qword_Memcpy_LL_Entry(v,10);
 auto* types=foundation::Type_Directory_Field<void,0x0>();auto count=foundation::Type_Directory_Count(types);
 for(std::int32_t i=0;i<count;++i) {auto* type=static_cast<AvailableType_TY*>(foundation::Type_Directory_Element_As<void>(types,i));
 if(type && List_Contains_Pointer(type,faction) && type->Level<=level && type->Available && !statics::Contains_Pointer<0x1b0,0x1b8>(player,type) && !reimpl::original<bool(*)(void*,void*)>(0x140282550)(player,type) && type->Enabled) {
 void* value=type;if(v->Last==v->End)Insert_Qword_SV(v,v->Last,&value);else *v->Last++=value;
 }}
}
REIMPL_REPLACE(0x140618cb0,leaf::Collect_Available_Types_TY);

void Reset_Formation_TY(void* self) {
 auto* o=static_cast<FormationOwner_TY*>(self);Clear_Formation_Primary_PN(&o->Objects);Clear_Formation_Secondary_PN(&o->Objects);
 std::uint32_t i=0;if(static_cast<std::uint32_t>(o->Objects.size()))do {
 auto* object=i<o->Objects.size()?o->Objects.First[i]:nullptr;if(object->Movement)object->Movement->Formation=nullptr;++i;
 }while(i<static_cast<std::uint32_t>(o->Objects.size()));
 o->Objects.Last=o->Objects.First;Clear_Formation_Path_Map_KY(o->Map);
 o->A.Last=o->A.First;o->B.Last=o->B.First;o->C.Last=o->C.First;
 Detach_Typed_Memberships_SW(reinterpret_cast<std::uintptr_t>(statics::Signal_Generator()),self);
}
REIMPL_REPLACE(0x140410b80,leaf::Reset_Formation_TY);

void* Get_Network_Player_Snapshot_TY(void* self) {
 Static_Guard_TY(0x140b2bc70,0x1407efb70,[]{});
 auto* o=static_cast<NetworkOwner_TY*>(self);auto* player=static_cast<PlayerState_TY*>(Get_Local_Player_Locked_BQ(self));
 if(!player || player->Disabled || !o->Enabled)return nullptr;
 *reimpl::at<std::uint8_t>(0x140a17444)=1;*reimpl::at<std::uint32_t>(0x140a1743c)=o->Value;
 auto* text=reimpl::at<game_stl::WString>(0x140a173d0);if(text!=&o->Name)Assign_Wide_Text_TC(text,o->Name.c_str(),o->Name.Size);
 *reimpl::at<std::uint32_t>(0x140a17448)=o->Index;*reimpl::at<std::uint8_t>(0x140a17445)=1;
 Assign_Pair_Vector_PJ(reimpl::at<void>(0x140a17458),&o->Pairs);
 *reimpl::at<float>(0x140a1744c)=o->A;*reimpl::at<float>(0x140a17450)=o->B;return reimpl::at<void>(0x140a17390);
}
REIMPL_REPLACE(0x1403354a0,leaf::Get_Network_Player_Snapshot_TY);
void Send_Record_Flag_TY(void* self,void* record) {
 auto* sender=net::Primary_Handler_As<void>();if(!sender||!record)return;
 auto* packet=static_cast<Packet_TY*>(Acquire_Packet_PO(net::Primary_Packet_Pool(),0));if(!packet)return;
 // Signature from call site 140334c33: rcx packet; rdx vtable scratch, no further arguments. Slot 0 AddRef.
 Slot_TY<void(*)(void*)>(packet,0)(packet);packet->Reliable=1;
 auto* o=static_cast<NetworkOwner_TY*>(self);packet->Sequence=o->Sequence++;
 net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind4),packet);
 auto* bits=reinterpret_cast<BitStreamClass*>(packet);bits->Write_Bits(o->Channel,32);bits->Write_Bits(0x11,8);
 auto* r=static_cast<PacketRecord_TY*>(record);bits->Write_Bits(Hash_Six_Byte_Key_RY(r->Key),32);bits->Write_Bits(r->Flag,8);
 Broadcast_And_Remove_Packet_TC(self,packet,sender);
}
REIMPL_REPLACE(0x140334be0,leaf::Send_Record_Flag_TY);
void Send_Record_Selected_TY(void* self,void* record) {
 auto* player=static_cast<PlayerState_TY*>(Get_Local_Player_Locked_BQ(self));if(!player||player->Mode!=1||!record)return;
 auto* sender=net::Primary_Handler_As<void>();if(!sender)return;
 auto* packet=static_cast<Packet_TY*>(Acquire_Packet_PO(net::Primary_Packet_Pool(),0));if(!packet)return;
 // Signature from call site 1403369ae: rcx packet; rdx vtable scratch; slot 0 AddRef.
 Slot_TY<void(*)(void*)>(packet,0)(packet);packet->Reliable=1;
 auto* o=static_cast<NetworkOwner_TY*>(self);packet->Sequence=o->Sequence++;
 net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind4),packet);
 auto* bits=reinterpret_cast<BitStreamClass*>(packet);bits->Write_Bits(o->Channel,32);bits->Write_Bits(0xc,8);
 auto* r=static_cast<PacketRecord_TY*>(record);bits->Write_Bits(Hash_Six_Byte_Key_RY(r->Key),32);
 Broadcast_And_Remove_Packet_TC(self,packet,sender);r->Sent=1;
}
REIMPL_REPLACE(0x140336940,leaf::Send_Record_Selected_TY);
}

#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include <objbase.h>
namespace {
struct ShadowBlob_TY {void* Vtable;std::uint32_t References;std::uint8_t Pad[4];void* SecondaryVtable;void* Link;void* Object;std::uint8_t Gap[4];std::uint16_t Flags;std::uint8_t Gap2[0x66];std::uint8_t Enabled;std::uint8_t Gap3[3];void* Texture;std::uint8_t Gap4[0x18];float Color[4];std::uint8_t Gap5[0x18];std::uint32_t Value;std::uint8_t State;std::uint8_t Gap6[3];void* A;void* B;std::uint8_t Gap7[0x18];void* C;};
static_assert(offsetof(ShadowBlob_TY,References)==8);
static_assert(offsetof(ShadowBlob_TY,SecondaryVtable)==0x10);
static_assert(offsetof(ShadowBlob_TY,Link)==0x18);
static_assert(offsetof(ShadowBlob_TY,Object)==0x20);
static_assert(offsetof(ShadowBlob_TY,Flags)==0x2c);
static_assert(offsetof(ShadowBlob_TY,Enabled)==0x94);
static_assert(offsetof(ShadowBlob_TY,Texture)==0x98);
static_assert(offsetof(ShadowBlob_TY,Color)==0xb8);
static_assert(offsetof(ShadowBlob_TY,Value)==0xe0);
static_assert(offsetof(ShadowBlob_TY,State)==0xe4);
static_assert(offsetof(ShadowBlob_TY,A)==0xe8);
static_assert(offsetof(ShadowBlob_TY,B)==0xf0);
static_assert(offsetof(ShadowBlob_TY,C)==0x110);
struct Clan_TY {std::uint32_t Id;std::uint8_t Pad[4];game_stl::String Name;};
static_assert(offsetof(Clan_TY,Id)==0);
static_assert(offsetof(Clan_TY,Name)==8);
static_assert(sizeof(Clan_TY)==0x28);
struct ClanVector_TY {void* Vtable;Clan_TY* Data;std::int32_t Count;std::uint32_t Flags;};
static_assert(offsetof(ClanVector_TY,Data)==8);
static_assert(offsetof(ClanVector_TY,Count)==0x10);
static_assert(offsetof(ClanVector_TY,Flags)==0x14);
struct RatioHolder_TY {std::uint8_t Pad[0x58];void* Ratios;};
static_assert(offsetof(RatioHolder_TY,Ratios)==0x58);
struct ParentPointers_TY {std::uint8_t Pad[8];WorldObject_TY* Object;};
static_assert(offsetof(ParentPointers_TY,Object)==8);
struct LinkedObject_TY {std::uint8_t Pad[0x958];ParentPointers_TY* Links;std::int32_t Count;};
static_assert(offsetof(LinkedObject_TY,Links)==0x958);
static_assert(offsetof(LinkedObject_TY,Count)==0x960);
struct LinkedFlag_TY {std::uint8_t Pad[0x67];std::uint8_t Hidden;};
static_assert(offsetof(LinkedFlag_TY,Hidden)==0x67);
struct ObjectArray_TY {std::uint8_t Pad[0x28];void* Parent;std::uint8_t Gap[0xa0];void** Objects;};
static_assert(offsetof(ObjectArray_TY,Parent)==0x28);
static_assert(offsetof(ObjectArray_TY,Objects)==0xd0);
struct FirewallOwner_TY {std::uint8_t Pad[0x50];void* Locator;void* Services;void* Policy;};
static_assert(offsetof(FirewallOwner_TY,Locator)==0x50);
static_assert(offsetof(FirewallOwner_TY,Services)==0x58);
static_assert(offsetof(FirewallOwner_TY,Policy)==0x60);
struct LineEffect_TY {void* Effect;void* Scene;void* Model;};
static_assert(offsetof(LineEffect_TY,Effect)==0);
static_assert(offsetof(LineEffect_TY,Scene)==8);
static_assert(offsetof(LineEffect_TY,Model)==0x10);
void Clear_Line_Effect_TY(LineEffect_TY* o,const float* initial_r8=nullptr,const float* initial_r9=nullptr,bool entry=false) {
 // Signatures from call sites 1404289db/a95: scene slot 6 receives rcx scene and rdx model. At 9db, r8=start and r9=end are untouched entry parameters.
 auto* old_model=o->Model;bool called=false;
 if(old_model && o->Scene){
 if(entry)Slot_TY<void(*)(void*,void*,const float*,const float*)>(o->Scene,6)(o->Scene,old_model,initial_r8,initial_r9);
 else Slot_TY<void(*)(void*,void*)>(o->Scene,6)(o->Scene,old_model);
 called=true;
 }
 // Signatures from call sites 1404289eb/a01/aa3/ab9: Release slot 1. Before any earlier virtual call, rdx=model, r8=start, r9=end remain defined; afterwards only rcx is defined.
 if(o->Effect){
 if(entry && !called)Slot_TY<void(*)(void*,void*,const float*,const float*)>(o->Effect,1)(o->Effect,old_model,initial_r8,initial_r9);
 else Slot_TY<void(*)(void*)>(o->Effect,1)(o->Effect);
 o->Effect=nullptr;called=true;
 }
 o->Scene=nullptr;
 if(o->Model){
 if(entry && !called)Slot_TY<void(*)(void*,void*,const float*,const float*)>(o->Model,1)(o->Model,old_model,initial_r8,initial_r9);
 else Slot_TY<void(*)(void*)>(o->Model,1)(o->Model);
 o->Model=nullptr;
 }
}
}
namespace leaf {
void* Construct_Shadow_Blob_TY(void* self) {return engine::graphics::Construct_Terrain_Shadow(self);}
// Native implementation registered by terrain_shadow.cpp.
void* Copy_Clan_Vector_TY(void* self,const void* source) {
 auto* d=static_cast<ClanVector_TY*>(self);auto* src=static_cast<const ClanVector_TY*>(source);
 reimpl::use_original_vtable(d,0x1407ff910);d->Data=nullptr;d->Count=0;
 d->Flags=(d->Flags&0x80000000)|(src->Flags&0x7fffffff);
 d->Flags=(d->Flags&0x7fffffff)|(src->Flags&0x80000000);
 auto capacity=static_cast<std::int32_t>(d->Flags<<1)>>1;
 if(capacity) {Resize_Key_Name_Array_TJ(d,capacity,0,1);std::int32_t i=0;
 if(src->Count>0)do {auto* a=d->Data+i;auto* b=src->Data+i;a->Id=b->Id;if(&a->Name!=&b->Name)Assign_String_TA(&a->Name,b->Name.c_str(),b->Name.Size);++i;}while(i<src->Count);
 d->Count=src->Count;
 }return self;
}
REIMPL_REPLACE(0x14007a750,leaf::Copy_Clan_Vector_TY);
float Get_Object_Ratio_TY(void*,std::int32_t index,void* input) {
 auto* o=static_cast<ObjectArray_TY*>(input);auto* target=static_cast<LinkedObject_TY*>(o->Objects[index]);
 if(target->Count) {auto* alternate=target->Links->Object;if(!reinterpret_cast<LinkedFlag_TY*>(alternate)->Hidden)target=reinterpret_cast<LinkedObject_TY*>(alternate);}
 auto* current=static_cast<RatioHolder_TY*>(Find_Current_Global_Child_ST(o->Parent,0));if(!current)return 0;
 return reimpl::original<float(*)(void*,void*)>(0x140588a90)(current->Ratios,target);
}
REIMPL_REPLACE(0x140727cd0,leaf::Get_Object_Ratio_TY);
// Entry implemented by game/net/firewall.cpp.

bool Create_Line_Effect_TY(void* self,void* scene,const float* start,const float* end,const char* texture,const float* color,std::uint32_t mode) {
 auto* o=static_cast<LineEffect_TY*>(self);Clear_Line_Effect_TY(o,start,end,true);if(!scene)return false;
 o->Scene=scene;auto* storage=game_stl::Game_New(0x148);auto* effect=storage?Construct_Waypoint_Line_LU(storage):nullptr;
 // Signatures from 140428a44/a55/b08/b1a: Release/AddRef slots 1/0, rcx receiver only.
 if(o->Effect!=effect) {if(o->Effect)Slot_TY<void(*)(void*)>(o->Effect,1)(o->Effect);o->Effect=effect;if(effect)Slot_TY<void(*)(void*)>(effect,0)(effect);}
 if(!Initialize_Line_Effect_TS(o->Effect,start,end,texture,color,mode)) {Clear_Line_Effect_TY(o);return false;}
 storage=game_stl::Game_New(0x150);auto* model=storage?ModelClass_Construct_RO(storage):nullptr;
 if(o->Model!=model) {if(o->Model)Slot_TY<void(*)(void*)>(o->Model,1)(o->Model);o->Model=model;if(model)Slot_TY<void(*)(void*)>(model,0)(model);}
 engine::graphics::Set_Model_Renderable(o->Model,nullptr);engine::graphics::Set_Model_Renderable(o->Model,o->Effect);
 // Signature from call site 140428b3e: rcx scene, rdx model, void slot 5.
 Slot_TY<void(*)(void*,void*)>(o->Scene,5)(o->Scene,o->Model);return true;
}
REIMPL_REPLACE(0x1404289a0,leaf::Create_Line_Effect_TY);
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/core/debug.hpp"
#include <algorithm>
#include <cwchar>
namespace {
struct TechRange_TY {std::uint8_t Pad[0x22c];std::int32_t Start,End;};
static_assert(offsetof(TechRange_TY,Start)==0x22c);
static_assert(offsetof(TechRange_TY,End)==0x230);
struct TechOffset_TY {std::uint8_t Pad[0x2fb0];std::int32_t Offset;};
static_assert(offsetof(TechOffset_TY,Offset)==0x2fb0);
struct Event_TY {std::uint32_t Kind;std::uint8_t Pad[4];void* Player;void* First;void* Second;game_stl::String Text;};
static_assert(offsetof(Event_TY,Kind)==0);
static_assert(offsetof(Event_TY,Player)==8);
static_assert(offsetof(Event_TY,First)==0x10);
static_assert(offsetof(Event_TY,Second)==0x18);
static_assert(offsetof(Event_TY,Text)==0x20);
struct EventHandler_TY {std::uint8_t Pad[0x660];std::uint8_t Enabled;};
static_assert(offsetof(EventHandler_TY,Enabled)==0x660);
struct EventNode_TY {EventNode_TY* Next;std::uint8_t Pad[0x10];EventHandler_TY* Handler;};
static_assert(offsetof(EventNode_TY,Next)==0);
static_assert(offsetof(EventNode_TY,Handler)==0x18);
struct DynamicEvents_TY {void* Vtable;Event_TY** Data;std::int32_t Count;std::uint32_t Flags;};
static_assert(offsetof(DynamicEvents_TY,Data)==8);
static_assert(offsetof(DynamicEvents_TY,Count)==0x10);
static_assert(offsetof(DynamicEvents_TY,Flags)==0x14);
struct EventOwner_TY {std::uint8_t Pad[0x40];void* Mode;std::uint8_t Gap[0x20];EventNode_TY* Head;std::uint8_t Gap2[0x30];DynamicEvents_TY Events;};
static_assert(offsetof(EventOwner_TY,Mode)==0x40);
static_assert(offsetof(EventOwner_TY,Head)==0x68);
static_assert(offsetof(EventOwner_TY,Events)==0xa0);
struct Pointer28_TY {std::uint8_t Pad[0x28];void* Pointer;};
static_assert(offsetof(Pointer28_TY,Pointer)==0x28);
struct TrackingOwner_TY {std::uint8_t Pad[0x28];std::uint8_t Listener[0x10];Pointer28_TY* Parent;std::uint8_t Gap[0xe0];game_stl::Vector<void*> Objects;};
static_assert(offsetof(TrackingOwner_TY,Listener)==0x28);
static_assert(offsetof(TrackingOwner_TY,Parent)==0x38);
static_assert(offsetof(TrackingOwner_TY,Objects)==0x120);
struct TrackObject_TY {std::uint8_t Pad[0x35b];std::int8_t Flag;};
static_assert(offsetof(TrackObject_TY,Flag)==0x35b);
struct PacketRef_TY {std::uint8_t Pad[0x60];void* Vtable;};
static_assert(offsetof(PacketRef_TY,Vtable)==0x60);
struct PacketNode_TY {PacketNode_TY* Next;PacketNode_TY* Prev;PacketRef_TY* Packet;};
static_assert(offsetof(PacketNode_TY,Next)==0);
static_assert(offsetof(PacketNode_TY,Prev)==8);
static_assert(offsetof(PacketNode_TY,Packet)==0x10);
struct PacketHandler_TY {std::uint8_t Pad[0x88];PacketNode_TY* Head;std::uint64_t Count;void* Worker;std::uint8_t Gap[8];CRITICAL_SECTION Lock;HANDLE Mutex;const char* Owner;};
static_assert(offsetof(PacketHandler_TY,Head)==0x88);
static_assert(offsetof(PacketHandler_TY,Count)==0x90);
static_assert(offsetof(PacketHandler_TY,Worker)==0x98);
static_assert(offsetof(PacketHandler_TY,Lock)==0xa8);
static_assert(offsetof(PacketHandler_TY,Mutex)==0xd0);
static_assert(offsetof(PacketHandler_TY,Owner)==0xd8);
struct TextMetrics_TY {std::uint8_t Pad[0x4c];float Width;std::uint8_t Gap[0x94];float Margin;};
static_assert(offsetof(TextMetrics_TY,Width)==0x4c);
static_assert(offsetof(TextMetrics_TY,Margin)==0xe4);
void Append_Wide_Dynamic_TY(WideDynamicVector_TY* v,const game_stl::WString* text) {
 auto capacity=static_cast<std::int32_t>(v->Flags<<1)>>1;
 if(v->Count>=capacity) leaf::Resize_Dynamic_WStrings_TW(v,capacity+std::max(capacity/10,10),false,true);
 auto* out=v->Data+v->Count++;if(out!=text)leaf::Assign_Wide_Text_TC(out,text->c_str(),text->Size);
}
}
namespace leaf {
void Update_Tech_Sliders_TY() {
 auto* range=*reimpl::at<TechRange_TY*>(0x140a621e0);if(!range)return;
 auto start=range->Start,end=range->End;auto index=*reimpl::at<std::int32_t>(0x140a11d64);
 if(index!=-1) {auto** items=reinterpret_cast<TechOffset_TY**>(engine::factions::Primary().Objects.Vector);if(items[index]){start-=items[index]->Offset;end-=items[index]->Offset;}}
 auto ratio=static_cast<float>(*reimpl::at<std::int32_t>(0x140a621ec)-start)/static_cast<float>(end-start);
 // MINSS returns its second operand for NaN; keep NaN through both clamps.
 auto first=0.0f>ratio?0.0f:(1.0f<ratio?1.0f:ratio);
 ratio=static_cast<float>(*reimpl::at<std::int32_t>(0x140a621f0)-start)/static_cast<float>(end-start);
 auto second=0.0f>ratio?0.0f:(1.0f<ratio?1.0f:ratio);
 game_stl::String key;key.Pointer=static_cast<char*>(game_stl::Game_New(0x30));key.Size=0x27;key.Capacity=0x2f;
 std::memcpy(key.Pointer,"IDC_SKIRMISH_STARTING_TECH_LEVEL_SLIDER\000",0x28);
 Dispatch_Gadget_Float23_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11d60),reinterpret_cast<const std::string*>(&key),first);game_stl::Tidy(&key);
 key.Pointer=static_cast<char*>(game_stl::Game_New(0x30));key.Size=0x22;key.Capacity=0x2f;
 std::memcpy(key.Pointer,"IDC_SKIRMISH_MAX_TECH_LEVEL_SLIDER\000",0x23);
 Dispatch_Gadget_Float23_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11d60),reinterpret_cast<const std::string*>(&key),second);game_stl::Tidy(&key);Update_Tech_Level_Text_TR();
}
REIMPL_REPLACE(0x1400ed280,leaf::Update_Tech_Sliders_TY);
void Dispatch_Or_Queue_Story_Event_TY(void* self,std::int32_t kind,void* player,void* first,void* second) {
 engine::story::Post(self,kind,player,first,second);
}
REIMPL_REPLACE(0x14032e5f0,leaf::Dispatch_Or_Queue_Story_Event_TY);
void Track_Eligible_Object_TY(void* self,void* object) {
 if(!object || static_cast<TrackObject_TY*>(object)->Flag!=-1)return;
 auto* o=static_cast<TrackingOwner_TY*>(self);auto* a=static_cast<Pointer28_TY*>(o->Parent->Pointer);auto* b=static_cast<Pointer28_TY*>(a->Pointer);auto* player=static_cast<PlayerTech_TY*>(b->Pointer);
 if(!Child_Id_Lookup_Then_Flag_Clear(object,player,0))return;
 auto* obj=static_cast<WorldObject_TY*>(object);
 if(!Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()) && ::players::Native_Index_Lookup<void*(*)(void*,std::uint32_t)>()(::players::Primary_Field<void>(),obj->Owner)!=player)return;
 if(!Production_Option_Count_BW(obj->Type,player->Faction))return;
 for(auto** item=o->Objects.First;item!=o->Objects.Last;++item)if(*item==object)return;
 struct Signal_TY {std::uint8_t Pad[0x38];std::uint8_t Signal;};
 static_assert(offsetof(Signal_TY,Signal)==0x38);
 auto* generator=&static_cast<Signal_TY*>(object)->Signal;
 Attach_Signal_If_Present_QP(statics::Signal_Generator(),generator,o->Listener,0x10);
 Attach_Signal_If_Present_QP(statics::Signal_Generator(),generator,o->Listener,0x1a);
 if(o->Objects.Last==o->Objects.End)Insert_Qword_Vector_TB(&o->Objects,o->Objects.Last,reinterpret_cast<const std::uint64_t*>(&object));else *o->Objects.Last++=object;
}
REIMPL_REPLACE(0x1404d3070,leaf::Track_Eligible_Object_TY);


void Wrap_Gadget_Text_TY(void* self,const void* input,void* output) {
 auto& lines=*static_cast<game_stl::Vector<game_stl::WString>*>(output);const auto& text=*static_cast<const game_stl::WString*>(input);
 for(auto* at=lines.First;at!=lines.Last;++at)game_stl::Tidy(at);lines.Last=lines.First;if(!text.Size)return;
 const auto* metrics=static_cast<TextMetrics_TY*>(self);const float available=metrics->Width-metrics->Margin*4.f;
 auto append=[&](const wchar_t* chars,std::size_t count){game_stl::WString line{};line.Capacity=7;engine::ui::Control_Wide_Guard owned(line);Assign_Wide_Text_TC(&line,chars,count);Insert_Wide_String_TC(&lines,lines.Last,&line);};
 if(Measure_Override_Text_TR(self,const_cast<void*>(input))<available){append(text.c_str(),text.Size);return;}
 if(text.Size>1024)return;if(!std::isfinite(available) || available<=0)throw std::invalid_argument("Invalid listbox wrapping width");
 wchar_t source[1025]{};std::memcpy(source,text.c_str(),text.Size*sizeof(wchar_t));std::size_t pos=0;
 while(pos<text.Size){const auto begin=pos;std::size_t lastSpace=SIZE_MAX;bool emitted=false;
  while(pos<text.Size){game_stl::WString measure{};measure.Capacity=7;engine::ui::Control_Wide_Guard owned(measure);Assign_Wide_Text_TC(&measure,source+begin,pos-begin+1);
   if(available<=Measure_Override_Text_TR(self,&measure)){if(pos==begin)throw std::invalid_argument("Listbox wrapping width cannot fit one character");const auto end=lastSpace==SIZE_MAX?pos:lastSpace;append(source+begin,end-begin);if(lastSpace!=SIZE_MAX)pos=lastSpace+1;emitted=true;break;}
   if(source[pos]==L' ')lastSpace=pos;++pos;
  }
  if(!emitted)append(source+begin,pos-begin);
 }
}
REIMPL_REPLACE(0x1401cd540,leaf::Wrap_Gadget_Text_TY);
}

#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include <immintrin.h>
namespace {
// Spatial index fields accessed by 1405a4750.
struct SpatialId_TY {std::uint32_t Id,Padding;void* Object;};
static_assert(offsetof(SpatialId_TY,Id)==0);
static_assert(offsetof(SpatialId_TY,Object)==8);
static_assert(sizeof(SpatialId_TY)==16);
struct SpatialFlag_TY {std::uint64_t A,B;std::uint32_t C;std::uint8_t Flag,Padding[3];std::uint64_t D;};
static_assert(offsetof(SpatialFlag_TY,A)==0);
static_assert(offsetof(SpatialFlag_TY,B)==8);
static_assert(offsetof(SpatialFlag_TY,C)==0x10);
static_assert(offsetof(SpatialFlag_TY,Flag)==0x14);
static_assert(offsetof(SpatialFlag_TY,D)==0x18);
static_assert(sizeof(SpatialFlag_TY)==32);
struct BitVector_TY {std::uint32_t* First;std::uint32_t* Last;std::uint32_t* End;std::uint64_t Bits;};
static_assert(offsetof(BitVector_TY,First)==0);
static_assert(offsetof(BitVector_TY,Last)==8);
static_assert(offsetof(BitVector_TY,Bits)==0x18);
struct SpatialIndex_TY {std::uint8_t Pad[0x68];game_stl::Vector<std::uint32_t> A;BitVector_TY Bits;game_stl::Vector<SpatialId_TY> Ids;game_stl::Vector<SpatialFlag_TY> Flags;std::uint8_t Gap[8];std::uint32_t Generation,Zero,IdCapacity,FlagCapacity,Zero2;std::uint8_t Gap2[4];game_stl::Vector<std::uint32_t> B;};
static_assert(offsetof(SpatialIndex_TY,A)==0x68);
static_assert(offsetof(SpatialIndex_TY,Bits)==0x80);
static_assert(offsetof(SpatialIndex_TY,Ids)==0xa0);
static_assert(offsetof(SpatialIndex_TY,Flags)==0xb8);
static_assert(offsetof(SpatialIndex_TY,Generation)==0xd8);
static_assert(offsetof(SpatialIndex_TY,Zero)==0xdc);
static_assert(offsetof(SpatialIndex_TY,IdCapacity)==0xe0);
static_assert(offsetof(SpatialIndex_TY,FlagCapacity)==0xe4);
static_assert(offsetof(SpatialIndex_TY,Zero2)==0xe8);
static_assert(offsetof(SpatialIndex_TY,B)==0xf0);
struct Modifier_TY {float Value;std::uint32_t Expiry,Crc,Padding;std::uint8_t Key[32];};
static_assert(offsetof(Modifier_TY,Value)==0);
static_assert(offsetof(Modifier_TY,Expiry)==4);
static_assert(offsetof(Modifier_TY,Crc)==8);
static_assert(offsetof(Modifier_TY,Key)==0x10);
static_assert(sizeof(Modifier_TY)==0x30);
struct ModifierNode_TY {ModifierNode_TY* Left;ModifierNode_TY* Parent;ModifierNode_TY* Right;std::uint8_t Color,Nil,Pad[6];std::int32_t Key;std::uint8_t Gap[4];game_stl::Vector<Modifier_TY> Values;};
static_assert(offsetof(ModifierNode_TY,Left)==0);
static_assert(offsetof(ModifierNode_TY,Parent)==8);
static_assert(offsetof(ModifierNode_TY,Right)==0x10);
static_assert(offsetof(ModifierNode_TY,Color)==0x18);
static_assert(offsetof(ModifierNode_TY,Nil)==0x19);
static_assert(offsetof(ModifierNode_TY,Key)==0x20);
static_assert(offsetof(ModifierNode_TY,Values)==0x28);
static_assert(sizeof(ModifierNode_TY)==0x40);
struct ModifierTree_TY {ModifierNode_TY* Head;std::uint64_t Size;};
static_assert(offsetof(ModifierTree_TY,Head)==0);
static_assert(offsetof(ModifierTree_TY,Size)==8);
struct InsertPosition_TY {ModifierNode_TY* Parent;std::uint32_t Left;std::uint32_t Padding;};
static_assert(offsetof(InsertPosition_TY,Parent)==0);
static_assert(offsetof(InsertPosition_TY,Left)==8);
struct SignalMember_TY {std::uint8_t Pad[0x38];std::uint8_t Signal;};
static_assert(offsetof(SignalMember_TY,Signal)==0x38);
struct TimedType_TY {std::uint8_t Pad[0xb0];float Duration;};
static_assert(offsetof(TimedType_TY,Duration)==0xb0);
struct TimedInput_TY {std::uint8_t Pad[0x48];TimedType_TY** Type;std::uint8_t Gap[8];void* Reference;};
static_assert(offsetof(TimedInput_TY,Type)==0x48);
static_assert(offsetof(TimedInput_TY,Reference)==0x58);
struct TimedRecord_TY {std::uint8_t Flag,Padding[3];std::int32_t Expiry;};
static_assert(offsetof(TimedRecord_TY,Flag)==0);
static_assert(offsetof(TimedRecord_TY,Expiry)==4);
static_assert(sizeof(TimedRecord_TY)==8);
struct TimedNode_TY {std::uint8_t Pad[0x20];game_stl::Vector<TimedRecord_TY> Values;};
static_assert(offsetof(TimedNode_TY,Values)==0x20);
struct TimedOwner_TY {std::uint8_t Pad[0x1c8];std::uint8_t Tree[16];};
static_assert(offsetof(TimedOwner_TY,Tree)==0x1c8);
struct TimedKey_TY {TimedType_TY* Type;void* Reference;};
static_assert(offsetof(TimedKey_TY,Type)==0);
static_assert(offsetof(TimedKey_TY,Reference)==8);
struct TimedResult_TY {TimedNode_TY* Node;std::uint8_t Rest[8];};
static_assert(offsetof(TimedResult_TY,Node)==0);
}
namespace leaf {
void Reset_Spatial_Index_TY(void* self) {
 auto* o=static_cast<SpatialIndex_TY*>(self);const std::uint64_t count=static_cast<std::uint32_t>(engine::modes::Terrain_Grid().Height)* static_cast<std::uint32_t>(engine::modes::Terrain_Grid().Width);
 std::uint32_t zero=0;o->A.Last=o->A.First;
 if(count) {
 if(o->A.capacity()<count)Grow_Fill_Dword_Vector_TD(&o->A,count,&zero);
 else o->A.Last=leaf::Fill_Dwords_IK(&o->A,o->A.First,count,&zero);
 o->Bits.Last=o->Bits.First;o->Bits.Bits=0;
 struct Iterator_TY {void* Pointer;std::uint64_t Bit;};
 static_assert(offsetof(Iterator_TY,Pointer)==0);static_assert(offsetof(Iterator_TY,Bit)==8);
 Iterator_TY position{o->Bits.First,0},result;std::uint8_t flag=0;
 Fill_Bit_Gap_TS(&o->Bits,&result,&position,static_cast<std::int64_t>(count),&flag);
 o->B.Last=o->B.First;
 if(o->B.capacity()<count)Grow_Filled_Dwords_ST(&o->B,count,&zero);
 else {std::memset(o->B.First,0,count*4);o->B.Last=o->B.First+count;}
 }else {o->Bits.Last=o->Bits.First;o->Bits.Bits=0;o->B.Last=o->B.First;}
 ++o->Generation;o->Zero2=0;o->Zero=0;
 if(o->Ids.size()>10000)o->Ids.Last=o->Ids.First+10000;
 else if(o->Ids.size()<10000) {
 if(o->Ids.capacity()<10000)Grow_Id_Pointers_SK(&o->Ids,10000);
 else {auto* p=o->Ids.Last;for(auto n=10000-o->Ids.size();n;--n,++p){p->Id=0xffffffff;p->Object=nullptr;}o->Ids.Last=p;}
 }
 if(o->Flags.size()>20000)o->Flags.Last=o->Flags.First+20000;
 else if(o->Flags.size()<20000) {
 if(o->Flags.capacity()<20000)Grow_Flagged_Record_Vector_SQ(&o->Flags,20000);
 else {auto* p=o->Flags.Last;for(auto n=20000-o->Flags.size();n;--n,++p){p->A=0;p->B=0;p->C=0;p->Flag=0;p->D=0;}o->Flags.Last=p;}
 }
 o->FlagCapacity=20000;o->IdCapacity=10000;
}
REIMPL_REPLACE(0x1405a4750,leaf::Reset_Spatial_Index_TY);
bool Insert_Timed_Modifier_TY(void* self,const float* value,const std::int32_t* key,const void* object_key,const char* name,float duration) {
 auto* tree=static_cast<ModifierTree_TY*>(self);auto* head=tree->Head;auto* found=head;InsertPosition_TY pos{head->Parent,0,0};
 for(auto* p=head->Parent;!p->Nil;) {pos.Parent=p;if(p->Key>=*key){found=p;pos.Left=1;p=p->Left;}else{pos.Left=0;p=p->Right;}}
 if(found->Nil || *key<found->Key) {
 if(tree->Size==0x3ffffffffffffff)Throw_Vector_Too_Long_RZ();
 auto* node=static_cast<ModifierNode_TY*>(game_stl::Game_New(0x40));node->Key=*key;node->Values={nullptr,nullptr,nullptr};node->Left=head;node->Parent=head;node->Right=head;node->Color=0;node->Nil=0;
 found=static_cast<ModifierNode_TY*>(Insert_Tree_Node_QI(tree,&pos,node));
 }
 if(found->Values.capacity()<16)Rebuild_Key_Vector_KQ(&found->Values,16);
 std::uint32_t expiry=0;
 if(duration>0) {auto base=Get_Registry_Value10();auto ticks=Get_Global_Count_As_Float_RV()*duration+0.5f;expiry=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(ticks)))+static_cast<std::uint32_t>(base);}
 else if(duration==-1.0f)expiry=0xffffffff;
 Modifier_TY record;record.Value=*value;record.Expiry=expiry;Copy_Object_Key_Record_Entry(record.Key,object_key);record.Crc=name?crc32_bytes_Entry(name,static_cast<std::uint32_t>(std::strlen(name)),0):0;
 if(found->Values.Last==found->Values.End)Insert_Key_Triple_TE(&found->Values,found->Values.Last,&record);
 else {auto* out=found->Values.Last;out->Value=record.Value;out->Expiry=record.Expiry;out->Crc=record.Crc;Copy_Object_Key_Record_Entry(out->Key,record.Key);++found->Values.Last;}
 Clear_Object_Key_Record(record.Key);return true;
}
REIMPL_REPLACE(0x14038c850,leaf::Insert_Timed_Modifier_TY);
void Add_Timed_Reference_TY(void* self,void* input,std::uint8_t flag) {
 auto* source=static_cast<TimedInput_TY*>(input);
 // Signatures from call sites: 14058a5f9 slot 6 receives rcx reference, untouched rdx input and r8 flag; 14058a61f receives only rcx after the prior call.
 if(source->Reference && Slot_TY<void*(*)(void*,void*,std::uint8_t)>(source->Reference,6)(source->Reference,input,flag)) {
 auto* object=Slot_TY<SignalMember_TY*(*)(void*)>(source->Reference,6)(source->Reference);
 Attach_Signal_If_Present_QP(statics::Signal_Generator(),object?&object->Signal:nullptr,self?&static_cast<SignalMember_TY*>(self)->Signal:nullptr,0x10);
 }
 TimedKey_TY key{*source->Type,source->Reference};
 // Signature from call site 14058a66b: slot 0, rcx reference and rdx source type pointer; return ignored.
 if(key.Reference)Slot_TY<void(*)(void*,void*)>(key.Reference,0)(key.Reference,source->Type);
 float duration=(*source->Type)->Duration;
 if(duration>0 || duration<0) {
 TimedRecord_TY record;record.Flag=flag;record.Expiry=duration>0?static_cast<std::int32_t>(static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*duration)))+ *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()):-1;
 TimedResult_TY result;auto* returned=static_cast<TimedResult_TY*>(Insert_Reference_Vector_RP(static_cast<TimedOwner_TY*>(self)->Tree,&result,&key));auto& v=returned->Node->Values;
 if(v.Last==v.End)Insert_Qword_And_Reset_TE(&v,v.Last,&record);else {*v.Last++=record;}
 }
 // Signature from call site 14058a713: rcx reference, void slot 1.
 if(key.Reference)Slot_TY<void(*)(void*)>(key.Reference,1)(key.Reference);
}
REIMPL_REPLACE(0x14058a5d0,leaf::Add_Timed_Reference_TY);
}
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_ha/leaf_api_ha.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_nw/leaf_api_nw.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/lua/script/lua_script.hpp"
namespace {
struct ProductionObject_TY {std::uint8_t Pad[0x58];std::uint32_t Owner;std::uint8_t Gap[0x23c];void* Type;void* Model;std::uint8_t Gap2[0x28];DynamicEvents_TY* Hardpoints;};
static_assert(offsetof(ProductionObject_TY,Owner)==0x58);
static_assert(offsetof(ProductionObject_TY,Type)==0x298);
static_assert(offsetof(ProductionObject_TY,Model)==0x2a0);
static_assert(offsetof(ProductionObject_TY,Hardpoints)==0x2d0);
struct ProductionOwner_TY {std::uint8_t Pad[0x28];ProductionObject_TY* Object;};
static_assert(offsetof(ProductionOwner_TY,Object)==0x28);
struct ProductionType_TY {std::uint8_t Pad[0xaa0];game_stl::Vector<game_stl::String> Animations;};
static_assert(offsetof(ProductionType_TY,Animations)==0xaa0);
struct ProductionPlayer_TY {std::uint8_t Pad[0x48];std::uint32_t Id;std::uint8_t Gap[0x38];std::uint32_t Level;};
static_assert(offsetof(ProductionPlayer_TY,Id)==0x48);
static_assert(offsetof(ProductionPlayer_TY,Level)==0x84);
struct ProductionRecord_TY {void* Type;std::uint32_t Zero,Start,End,Padding;};
static_assert(offsetof(ProductionRecord_TY,Type)==0);
static_assert(offsetof(ProductionRecord_TY,Zero)==8);
static_assert(offsetof(ProductionRecord_TY,Start)==0xc);
static_assert(offsetof(ProductionRecord_TY,End)==0x10);
static_assert(sizeof(ProductionRecord_TY)==24);
struct ProductionOutput_TY {std::uint8_t Pad[8];game_stl::Vector<ProductionRecord_TY> Production;game_stl::Vector<void*> Hardpoints;game_stl::Vector<std::uint32_t> Animations;std::uint8_t Gap[0x10];std::uint32_t Player,Mode;};
static_assert(offsetof(ProductionOutput_TY,Production)==8);
static_assert(offsetof(ProductionOutput_TY,Hardpoints)==0x20);
static_assert(offsetof(ProductionOutput_TY,Animations)==0x38);
static_assert(offsetof(ProductionOutput_TY,Player)==0x60);
static_assert(offsetof(ProductionOutput_TY,Mode)==0x64);
struct ModeNumber_TY {std::uint8_t Pad[0x10];std::uint32_t Mode;};
static_assert(offsetof(ModeNumber_TY,Mode)==0x10);
struct HardpointType_TY {std::uint8_t Pad[0x48];std::int32_t Kind;};
static_assert(offsetof(HardpointType_TY,Kind)==0x48);
struct Hardpoint_TY {std::uint8_t Pad[0x20];HardpointType_TY* Type;};
static_assert(offsetof(Hardpoint_TY,Type)==0x20);
struct Cable_TY {std::uint8_t Pad[0x120];std::uint8_t Texture[0x28];float Width;std::uint8_t Gap[4];std::uint32_t Value;std::uint8_t Gap2[0x115];std::uint8_t Flag;std::uint8_t Gap3[0x1e];std::uint8_t Flag2;};
static_assert(offsetof(Cable_TY,Texture)==0x120);
static_assert(offsetof(Cable_TY,Width)==0x148);
static_assert(offsetof(Cable_TY,Value)==0x150);
static_assert(offsetof(Cable_TY,Flag)==0x269);
static_assert(offsetof(Cable_TY,Flag2)==0x288);
struct CableData_TY {std::uint8_t Pad[0x138];std::uint32_t State;std::uint8_t Gap[4];std::int32_t TargetId;std::uint8_t Gap2[4];Cable_TY* Cable;};
static_assert(offsetof(CableData_TY,State)==0x138);
static_assert(offsetof(CableData_TY,TargetId)==0x140);
static_assert(offsetof(CableData_TY,Cable)==0x148);
struct CableObject_TY {std::uint8_t Pad[0x78];float Position[3];std::uint8_t Gap[0x7c];CableData_TY* Data;};
static_assert(offsetof(CableObject_TY,Position)==0x78);
static_assert(offsetof(CableObject_TY,Data)==0x100);
struct CableBehavior_TY {std::uint8_t Pad[0x18];game_stl::String Key;std::uint8_t Gap[0x140];float A,B;std::uint8_t Gap2[0x18];float Width;std::uint8_t Gap3[4];game_stl::String Texture;std::uint32_t Value;};
static_assert(offsetof(CableBehavior_TY,Key)==0x18);
static_assert(offsetof(CableBehavior_TY,A)==0x178);
static_assert(offsetof(CableBehavior_TY,B)==0x17c);
static_assert(offsetof(CableBehavior_TY,Width)==0x198);
static_assert(offsetof(CableBehavior_TY,Texture)==0x1a0);
static_assert(offsetof(CableBehavior_TY,Value)==0x1c0);
struct CableTargetId_TY {std::uint8_t Pad[0x10];std::uint32_t Id;};
static_assert(offsetof(CableTargetId_TY,Id)==0x10);
struct CableTargets_TY {CableTargetId_TY** First;std::uint64_t Count;};
static_assert(offsetof(CableTargets_TY,First)==0);
static_assert(offsetof(CableTargets_TY,Count)==8);
struct NameOwner_TY {std::uint8_t Pad[0x40];game_stl::WString Name;};
static_assert(offsetof(NameOwner_TY,Name)==0x40);
struct NamedObject_TY {std::uint8_t Pad[0xb0];NameOwner_TY* Name;};
static_assert(offsetof(NamedObject_TY,Name)==0xb0);
struct NameWrapper_TY {std::uint8_t Pad[0x60];NamedObject_TY* Object;};
static_assert(offsetof(NameWrapper_TY,Object)==0x60);
// wstring_convert, constructor 14056d1f0 writes through +0x70.
struct Utf8Converter_TY {void* Vtable;void* Facet;std::uint64_t Unknown;void* Locale;game_stl::String Narrow;game_stl::WString Wide;std::uint8_t State[0x18];};
static_assert(offsetof(Utf8Converter_TY,Vtable)==0);
static_assert(offsetof(Utf8Converter_TY,Locale)==0x18);
static_assert(offsetof(Utf8Converter_TY,Narrow)==0x20);
static_assert(offsetof(Utf8Converter_TY,Wide)==0x40);
static_assert(sizeof(Utf8Converter_TY)==0x78);
// RTTI: LuaValue<std::string,6>, vtable 140855a98.
struct LuaName_TY {void* Vtable;std::uint32_t References,Pad;game_stl::String Text;};
static_assert(offsetof(LuaName_TY,References)==8);
static_assert(offsetof(LuaName_TY,Text)==0x10);
static_assert(sizeof(LuaName_TY)==0x30);
struct LuaReturn_TY {std::uint8_t Pad[0x10];game_stl::Vector<void*> Values;};
static_assert(offsetof(LuaReturn_TY,Values)==0x10);
}
namespace leaf {
void Collect_Production_Info_TY(void* self,void* output) {
 auto* o=static_cast<ProductionOwner_TY*>(self);auto* out=static_cast<ProductionOutput_TY*>(output);
 auto* player=static_cast<ProductionPlayer_TY*>(::players::Native_Index_Lookup<void*(*)(void*,std::uint32_t)>()(::players::Primary_Field<void>(),o->Object->Owner));if(!player)return;
 const auto level=player->Level;auto* type=o->Object->Type;auto count=static_cast<std::int32_t>(reimpl::original<std::int64_t(*)(void*,std::int32_t)>(0x140373f40)(type,static_cast<std::int32_t>(level)));out->Player=player->Id;
 for(std::int32_t i=0;i<count;++i) {
 ProductionRecord_TY record;record.Zero=0;record.Type=Category_Value_With_Fallback_BZ(type,level,i);if(!record.Type)continue;
 record.Start=Find_Tier_Value_BW(type,level,record.Type);record.End=reimpl::original<std::uint32_t(*)(void*,std::uint32_t,void*)>(0x140373c30)(type,level,record.Type);if(static_cast<std::int32_t>(record.End)>=0)record.End+=record.Start;
 auto& v=out->Production;if(v.Last==v.End)Insert_Record24_SX(&v,v.Last,&record);else *v.Last++=record;
 }
 auto* mode=*engine::modes::Manager_Field<ModeNumber_TY*,0x38>();out->Mode=mode?mode->Mode:0;
 if(o->Object->Model && game::Get_Hierarchy_Model(o->Object->Model)) {
 for(std::int32_t i=0;i<static_cast<std::int32_t>(static_cast<ProductionType_TY*>(o->Object->Type)->Animations.size());++i) {
 auto* name=static_cast<ProductionType_TY*>(o->Object->Type)->Animations.First[i].c_str();auto* model=game::Get_Hierarchy_Model(o->Object->Model);auto index=static_cast<std::uint32_t>(Find_Owner_String_Index_RW(model,name));
 if(index!=0xffffffff){auto& v=out->Animations;if(v.Last==v.End)Insert_Dword_Reallocate_TA(&v,v.Last,&index);else *v.Last++=index;}
 }
 }
 for(std::int32_t i=0;;++i) {
 auto* points=o->Object->Hardpoints;if(i>=(points?points->Count:0))return;
 auto* point=static_cast<Hardpoint_TY*>(Vector_Element_Or_Null(o->Object,i));if(point->Type->Kind!=3)continue;
 auto& v=out->Hardpoints;if(v.Last==v.End)Insert_Qword_SV(&v,v.Last,&point);else *v.Last++=point;
 }
}
REIMPL_REPLACE(0x140594b30,leaf::Collect_Production_Info_TY);
bool Initialize_Cable_TY(void* self,void* object) {
 auto* behavior=static_cast<CableBehavior_TY*>(self);auto* o=static_cast<CableObject_TY*>(object);auto* data=o->Data;void* target=nullptr;
 if(data) {
 auto* entries=static_cast<CableTargets_TY*>(Find_Crc_Keyed_Entry(data,*reinterpret_cast<const std::string*>(&behavior->Key)));
 auto id=entries->Count?static_cast<std::int32_t>((*entries->First)->Id):data->TargetId;
 if(entries->Count || id>=0)target=collision::Find_Object_By_Id((*engine::modes::Manager_Field<GameMode_TY*,0x38>())->Registry,static_cast<std::uint32_t>(id));
 }
 data=o->Data;if(!data)return false;
 if(!target){data->Cable=nullptr;data->State=0;data->TargetId=-1;return false;}
 Set_Interface_46_Value(static_cast<GameObjectClass*>(object),27);data->State=3;
 auto* storage=game_stl::Game_New(0x298);data->Cable=storage?static_cast<Cable_TY*>(reimpl::original<void*(*)(void*)>(0x1407afc90)(storage)):nullptr;
 data->Cable->Width=behavior->Width;data->Cable->Flag=1;data->Cable->Flag2=0;
 game_stl::String texture;texture.Size=behavior->Texture.Size;
 if(texture.Size<16){texture.Capacity=15;std::memcpy(texture.Buffer,behavior->Texture.c_str(),16);}
 else {texture.Capacity=std::min(texture.Size|15,std::uint64_t{0x7fffffffffffffff});texture.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(texture.Capacity+1));std::memmove(texture.Pointer,behavior->Texture.c_str(),texture.Size+1);}
 reimpl::original<void(*)(void*,const void*)>(0x1407b43b0)(data->Cable->Texture,&texture);game_stl::Tidy(&texture);
 data->Cable->Value=behavior->Value;float position[3]{o->Position[0],o->Position[1],o->Position[2]};
 reimpl::original<std::int32_t(*)(void*,const float*,float,std::uint8_t)>(0x1407b0180)(data->Cable,position,1.0f,1);
 auto* cable=data->Cable;auto* scene=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(object));
 // Signatures from call sites 1406f3742/3754: scene slot 15 receives rcx and returns a pointer; slot 21 receives rcx and rdx cable. R8 is vtable scratch.
 if(scene){auto* sink=Slot_TY<void*(*)(void*)>(scene,15)(scene);if(sink)Slot_TY<void(*)(void*,void*)>(sink,21)(sink,cable);}
 Set_Cable_Collision_PH(self,data->Cable,1,target,1);Advance_Path_Position_QR(self,object,target,data,0);
 // Signature from call site 1406f379c: object slot 2, rcx receiver, edx 1, pointer return.
 auto* cable_interface=Slot_TY<void*(*)(void*,std::uint32_t)>(object,2)(object,1);
 // Signature from call site 1406f37bd: slot 79, rcx interface, rdx target, xmm2 A, xmm3 B; R8 is vtable scratch, return ignored.
 if(cable_interface)Slot_TY<void(*)(void*,void*,float,float)>(cable_interface,79)(cable_interface,target,behavior->A,behavior->B);
 return false;
}
REIMPL_REPLACE(0x1406f34d0,leaf::Initialize_Cable_TY);
void* Get_Wrapper_Name_TY(void* self) {
 game_stl::WString wide{};wide.Capacity=7;auto* o=static_cast<NameWrapper_TY*>(self);
 if(o->Object && o->Object->Name) {
 auto& name=o->Object->Name->Name;const auto size=name.Size;
 if(size<=7){wide.Size=size;std::memmove(wide.Buffer,name.c_str(),size*2);wide.Buffer[size]=0;}
 else {if(size>0x7ffffffffffffffe)Throw_Vector_Too_Long_RW();wide.Capacity=std::max(std::min(size|7,std::uint64_t{0x7ffffffffffffffe}),std::uint64_t{10});auto* p=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&wide,wide.Capacity+1));wide.Size=size;std::memmove(p,name.c_str(),size*2);p[size]=0;wide.Pointer=p;}
 }
 Utf8Converter_TY converter;Construct_Utf8_Converter_NW(&converter);game_stl::String narrow;
 auto* first=reinterpret_cast<const std::uint16_t*>(wide.c_str());Convert_Wide_To_Bytes_TP(&converter,&narrow,first,first+wide.Size);
 if(narrow.Size>2){auto* p=const_cast<char*>(narrow.c_str());--narrow.Size;std::memmove(p,p+1,narrow.Size+1);p[--narrow.Size]=0;}
 auto* value=static_cast<LuaName_TY*>(game_stl::Game_New(0x30));LuaReturn_TY* result=nullptr;
 if(value) {
 value->References=0;engine::lua::Initialize_String_Header(value);Copy_String_Construct(&value->Text,&narrow);result=reinterpret_cast<LuaReturn_TY*>(luascript::Alloc_Lua_Table());
 // Signatures from call sites 140578fdb/8ff0/8ffd/9015: LuaValue slots 0 AddRef and 1 Release. First RDX is vtable scratch; second RDX is the destination slot; other calls have only RCX defined.
 Slot_TY<void(*)(void*)>(value,0)(value);
 if(result->Values.Last==result->Values.End)Insert_Ref_Vector_TB(&result->Values,result->Values.Last,&value);
 else {*result->Values.Last=value;Slot_TY<void(*)(void*,void*)>(value,0)(value,result->Values.Last);++result->Values.Last;}
 Slot_TY<void(*)(void*)>(value,1)(value);
 }
 game_stl::Tidy(&narrow);reimpl::use_original_vtable(&converter,0x1408a23d0);Tidy_WString_Member_Entry(&converter.Wide);game_stl::Tidy(&converter.Narrow);
 // Signature from call site 1405790d4: locale slot 2, rcx only, pointer return; 1405790e7: deleting slot 0, rcx returned facet and edx flags=1.
 if(converter.Locale){auto* facet=Slot_TY<void*(*)(void*)>(converter.Locale,2)(converter.Locale);if(facet)Slot_TY<void*(*)(void*,std::uint32_t)>(facet,0)(facet,1);}
 game_stl::Tidy(&wide);return result;
}
REIMPL_REPLACE(0x140578e00,leaf::Get_Wrapper_Name_TY);
}
namespace {
// Effect descriptor occupies rsp+20..38; parameter descriptor occupies rsp+38..88 in 1401af630.
struct EffectDescription_TY {const char* Creator;std::uint32_t Parameters;std::uint8_t Rest[12];};
static_assert(offsetof(EffectDescription_TY,Parameters)==8);
static_assert(sizeof(EffectDescription_TY)==0x18);
struct ParameterDescription_TY {const char* Name;const char* Semantic;std::uint32_t Class,Type;std::uint8_t Rest[0x38];};
static_assert(offsetof(ParameterDescription_TY,Name)==0);
static_assert(offsetof(ParameterDescription_TY,Semantic)==8);
static_assert(offsetof(ParameterDescription_TY,Type)==0x14);
static_assert(sizeof(ParameterDescription_TY)==0x50);
struct EffectRecord_TY {void* Reference;game_stl::String Name;void* Handle;std::uint32_t Kind;std::uint8_t Flags,Pad[3];};
static_assert(offsetof(EffectRecord_TY,Reference)==0);
static_assert(offsetof(EffectRecord_TY,Name)==8);
static_assert(offsetof(EffectRecord_TY,Handle)==0x28);
static_assert(offsetof(EffectRecord_TY,Kind)==0x30);
static_assert(offsetof(EffectRecord_TY,Flags)==0x34);
static_assert(sizeof(EffectRecord_TY)==0x38);
struct EffectRecords_TY {void* Vtable;EffectRecord_TY* Data;std::int32_t Count;std::uint32_t Flags;};
static_assert(offsetof(EffectRecords_TY,Data)==8);
struct EffectParameters_TY {std::uint8_t Pad[0x68];void* Effect;void* Technique;std::uint8_t Gap[0xd8];EffectRecords_TY Records;std::int32_t Reflection,Refraction;};
static_assert(offsetof(EffectParameters_TY,Effect)==0x68);
static_assert(offsetof(EffectParameters_TY,Technique)==0x70);
static_assert(offsetof(EffectParameters_TY,Records)==0x150);
static_assert(offsetof(EffectParameters_TY,Reflection)==0x168);
static_assert(offsetof(EffectParameters_TY,Refraction)==0x16c);
}
namespace leaf {
void Collect_Effect_Parameters_TY(void* self) {
 (void)engine::graphics::Collect_Effect_Textures(self);
}
// Native implementation registered by its render module.
}