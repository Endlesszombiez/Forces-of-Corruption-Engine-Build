#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/maps/markers.hpp"
#include "game/leaf/leaf_ka/leaf_api_ka.hpp"
#include "game/leaf/leaf_ax/leaf_api_ax.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/name_references.hpp"
#include "game/render/renderable.hpp"
#include "game/gameobject/attachment_transform.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/terrain_normals.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/listbox.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/anim/animation_math.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include <algorithm>
#include <cmath>
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <immintrin.h>

namespace {
// Original names unknown: the insertion helpers copy these plain records.
struct Pair_SK { std::uint32_t Words[2]; };
struct Record36_SK { std::uint32_t Words[9]; };
struct Record144_SK { __m128 Blocks[9]; };
struct Record260_SK { std::uint8_t Bytes[0x104]; };
struct Record104_SK { std::uint8_t Bytes[0x68]; };
struct Record80_SK { std::uint8_t Bytes[0x50]; };
struct NamedRef_SK { void* Key; std::uint8_t NameRef[0x20]; };
struct LuaTuple_SK { std::uint64_t Words[4]; std::uint8_t Flag; std::uint8_t Padding[7]; };
struct IdPointer_SK { std::int32_t Id; std::uint32_t Padding; void* Pointer; };
struct TriplePointer_SK { std::uint32_t Values[3]; std::uint32_t Padding; void* Pointer; };
struct RefPair_SK { void* Key; void* Reference; };
static_assert(sizeof(Pair_SK)==8);
static_assert(sizeof(Record36_SK)==0x24);
static_assert(sizeof(Record144_SK)==0x90);
static_assert(sizeof(Record260_SK)==0x104);
static_assert(sizeof(Record104_SK)==0x68);
static_assert(sizeof(Record80_SK)==0x50);
static_assert(sizeof(NamedRef_SK)==0x28 && offsetof(NamedRef_SK,NameRef)==8);
static_assert(sizeof(LuaTuple_SK)==0x28 && offsetof(LuaTuple_SK,Flag)==0x20);
static_assert(sizeof(IdPointer_SK)==0x10 && offsetof(IdPointer_SK,Pointer)==8);
static_assert(sizeof(TriplePointer_SK)==0x18 && offsetof(TriplePointer_SK,Pointer)==0x10);
static_assert(sizeof(RefPair_SK)==0x10 && offsetof(RefPair_SK,Reference)==8);
std::uint64_t Grow_SK(std::uint64_t capacity,std::uint64_t count,std::uint64_t limit,bool saturate) {
    if(capacity>limit-(capacity>>1)) {
        if(saturate) return limit;
        leaf::Throw_Bad_Array_New_Length_Entry();
    }
    return (std::max)(capacity+(capacity>>1),count);
}
template<class T> std::uint64_t Count_SK(T* last,T* first) {
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(last)-reinterpret_cast<std::uintptr_t>(first))/sizeof(T));
}
// signature from call site 0x1404e56e1 / 0x1404e5743: only rcx is defined;
// slot 0 adds a reference, slot 1 releases it, and neither result is read.
void Add_Ref_SK(void* object) { if(object) (*static_cast<void(***)(void*)>(object))[0](object); }
void Release_SK(void* object) { if(object) (*static_cast<void(***)(void*)>(object))[1](object); }
}
namespace leaf {
void* Insert_Pair_SK(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Pair_SK>*>(self);
    auto* pos=static_cast<Pair_SK*>(position);
    const auto index=Count_SK(pos,v->First), size=Count_SK(v->Last,v->First);
    if(size==0x1fffffffffffffff) Throw_Container_Length_RX();
    const auto capacity=Grow_SK(Count_SK(v->End,v->First),size+1,0x1fffffffffffffff,true);
    auto* first=static_cast<Pair_SK*>(Allocate_Count_Qwords_IY(self,capacity));
    auto* inserted=first+index;
    inserted->Words[0]=static_cast<const Pair_SK*>(value)->Words[0];
    inserted->Words[1]=static_cast<const Pair_SK*>(value)->Words[1];
    auto* target=first;
    auto* stop=pos==v->Last?v->Last:pos;
    for(auto* p=v->First;p!=stop;++p,++target) { target->Words[0]=p->Words[0]; target->Words[1]=p->Words[1]; }
    if(pos!=v->Last) for(auto* p=pos,*end=v->Last;p!=end;++p) { ++inserted; inserted->Words[0]=p->Words[0]; inserted->Words[1]=p->Words[1]; }
    Reset_Vector_Qwords_IY(self,first,size+1,capacity);
    return first+index;
}
REIMPL_REPLACE(0x1405c42a0,leaf::Insert_Pair_SK);
void* Insert_Record36_SK(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Record36_SK>*>(self);
    auto* pos=static_cast<Record36_SK*>(position);
    const auto index=Count_SK(pos,v->First),size=Count_SK(v->Last,v->First);
    if(size==0x71c71c71c71c71c) Throw_Container_Length_RX();
    const auto capacity=Grow_SK(Count_SK(v->End,v->First),size+1,0x71c71c71c71c71c,true);
    auto* first=static_cast<Record36_SK*>(statics::Allocate<36>(self,capacity));
    auto* inserted=first+index;
    for(int k=0;k<9;++k) inserted->Words[k]=static_cast<const Record36_SK*>(value)->Words[k];
    if(pos==v->Last) {
        auto* target=first;
        for(auto* p=v->First;p!=v->Last;++p,++target) for(int k=0;k<9;++k) target->Words[k]=p->Words[k];
    } else {
        reimpl::original<void*(*)(void*,void*,void*,void*)>(0x14019a6b0)(self,v->First,pos,first);
        reimpl::original<void*(*)(void*,void*,void*,void*)>(0x14019a6b0)(self,pos,v->Last,inserted+1);
    }
    reimpl::original<void(*)(void*,void*,std::uint64_t,std::uint64_t)>(0x14019a600)(self,first,size+1,capacity);
    return inserted;
}
REIMPL_REPLACE(0x14019a090,leaf::Insert_Record36_SK);
void* Insert_Record144_SK(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Record144_SK>*>(self);
    auto* pos=static_cast<Record144_SK*>(position);
    const auto index=Count_SK(pos,v->First),size=Count_SK(v->Last,v->First);
    if(size==0x1c71c71c71c71c7) Throw_Container_Length_RX();
    const auto capacity=Grow_SK(Count_SK(v->End,v->First),size+1,0x1c71c71c71c71c7,true);
    auto* first=static_cast<Record144_SK*>(Allocate_Records144_LL(self,capacity));
    auto* inserted=first+index;
    for(int k=0;k<9;++k) _mm_storeu_ps(reinterpret_cast<float*>(&inserted->Blocks[k]),_mm_loadu_ps(reinterpret_cast<const float*>(&static_cast<const Record144_SK*>(value)->Blocks[k])));
    if(pos==v->Last) std::memmove(first,v->First,reinterpret_cast<std::uintptr_t>(v->Last)-reinterpret_cast<std::uintptr_t>(v->First));
    else {
        std::memmove(first,v->First,reinterpret_cast<std::uintptr_t>(pos)-reinterpret_cast<std::uintptr_t>(v->First));
        std::memmove(inserted+1,pos,reinterpret_cast<std::uintptr_t>(v->Last)-reinterpret_cast<std::uintptr_t>(pos));
    }
    reimpl::original<void(*)(void*,void*,std::uint64_t,std::uint64_t)>(0x1401d4920)(self,first,size+1,capacity);
    return inserted;
}
REIMPL_REPLACE(0x1401d2b80,leaf::Insert_Record144_SK);
void* Insert_Record260_SK(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Record260_SK>*>(self);
    auto* pos=static_cast<Record260_SK*>(position);
    const auto index=Count_SK(pos,v->First),size=Count_SK(v->Last,v->First);
    if(size==0xfc0fc0fc0fc0fc) Throw_Container_Length_RX();
    const auto capacity=Grow_SK(Count_SK(v->End,v->First),size+1,0xfc0fc0fc0fc0fc,false);
    if(capacity>0xfc0fc0fc0fc0fc) Throw_Bad_Array_New_Length_Entry();
    auto* first=static_cast<Record260_SK*>(game_stl::Allocate_Bytes(capacity*sizeof(Record260_SK)));
    auto* inserted=first+index;
    // Original copies sixteen-byte blocks followed by its last dword.
    for(int k=0;k<16;++k) _mm_storeu_ps(reinterpret_cast<float*>(inserted->Bytes+16*k),_mm_loadu_ps(reinterpret_cast<const float*>(static_cast<const Record260_SK*>(value)->Bytes+16*k)));
    std::memcpy(inserted->Bytes+0x100,static_cast<const Record260_SK*>(value)->Bytes+0x100,4);
    if(pos==v->Last) std::memmove(first,v->First,reinterpret_cast<std::uintptr_t>(v->Last)-reinterpret_cast<std::uintptr_t>(v->First));
    else {
        std::memmove(first,v->First,reinterpret_cast<std::uintptr_t>(pos)-reinterpret_cast<std::uintptr_t>(v->First));
        std::memmove(inserted+1,pos,reinterpret_cast<std::uintptr_t>(v->Last)-reinterpret_cast<std::uintptr_t>(pos));
    }
    if(v->First) game_stl::Deallocate_Bytes(v->First,Count_SK(v->End,v->First)*sizeof(Record260_SK));
    v->First=first; v->Last=first+size+1; v->End=first+capacity;
    return inserted;
}
REIMPL_REPLACE(0x1401bbae0,leaf::Insert_Record260_SK);
void Reset_Record104_Capacity_SK(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<Record104_SK>*>(self);
    if(count>0x276276276276276) Throw_Container_Length_RX();
    const auto capacity=Grow_SK(Count_SK(v->End,v->First),count,0x276276276276276,true);
    if(v->First) {
        auto* end=v->Last;
        for(auto* p=v->First;p!=end;++p) Destroy_List_Record_KL(p);
        game_stl::Deallocate_Bytes(v->First,Count_SK(v->End,v->First)*sizeof(Record104_SK));
        v->First=nullptr; v->Last=nullptr; v->End=nullptr;
    }
    if(capacity>0x276276276276276) Throw_Bad_Array_New_Length_Entry();
    auto* first=static_cast<Record104_SK*>(game_stl::Allocate_Bytes(capacity*sizeof(Record104_SK)));
    v->First=first; v->Last=first; v->End=first+capacity;
}
REIMPL_REPLACE(0x1400d2f00,leaf::Reset_Record104_Capacity_SK);
void Grow_Id_Pointers_SK(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<IdPointer_SK>*>(self);
    if(count>0xfffffffffffffff) Throw_Container_Length_RX();
    const auto size=Count_SK(v->Last,v->First),capacity=Grow_SK(Count_SK(v->End,v->First),count,0xfffffffffffffff,false);
    if(capacity>0xfffffffffffffff) Throw_Bad_Array_New_Length_Entry();
    auto* first=static_cast<IdPointer_SK*>(game_stl::Allocate_Bytes(capacity*sizeof(IdPointer_SK)));
    for(auto* p=first+size; p!=first+count;++p) { p->Id=-1; p->Pointer=nullptr; }
    auto* target=first;
    for(auto* p=v->First,*end=v->Last;p!=end;++p,++target) { target->Id=p->Id; target->Pointer=p->Pointer; }
    if(v->First) game_stl::Deallocate_Bytes(v->First,Count_SK(v->End,v->First)*sizeof(IdPointer_SK));
    v->First=first; v->Last=first+count; v->End=first+capacity;
}
REIMPL_REPLACE(0x140596140,leaf::Grow_Id_Pointers_SK);
void Grow_Triple_Pointers_SK(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<TriplePointer_SK>*>(self);
    if(count>0xaaaaaaaaaaaaaaa) Throw_Container_Length_RX();
    const auto size=Count_SK(v->Last,v->First),capacity=Grow_SK(Count_SK(v->End,v->First),count,0xaaaaaaaaaaaaaaa,false);
    if(capacity>0xaaaaaaaaaaaaaaa) Throw_Bad_Array_New_Length_Entry();
    auto* first=static_cast<TriplePointer_SK*>(game_stl::Allocate_Bytes(capacity*sizeof(TriplePointer_SK)));
    for(auto* p=first+size;p!=first+count;++p) { p->Values[0]=0; p->Values[1]=0; p->Values[2]=0; p->Pointer=nullptr; }
    auto* target=first;
    for(auto* p=v->First,*end=v->Last;p!=end;++p,++target) { for(int k=0;k<3;++k) target->Values[k]=p->Values[k]; target->Pointer=p->Pointer; }
    if(v->First) game_stl::Deallocate_Bytes(v->First,Count_SK(v->End,v->First)*sizeof(TriplePointer_SK));
    v->First=first; v->Last=first+count; v->End=first+capacity;
}
REIMPL_REPLACE(0x14059f6f0,leaf::Grow_Triple_Pointers_SK);
void Grow_Reference_Pairs_SK(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<RefPair_SK>*>(self);
    if(count>0xfffffffffffffff) Throw_Container_Length_RX();
    const auto size=Count_SK(v->Last,v->First),capacity=Grow_SK(Count_SK(v->End,v->First),count,0xfffffffffffffff,false);
    if(capacity>0xfffffffffffffff) Throw_Bad_Array_New_Length_Entry();
    auto* first=static_cast<RefPair_SK*>(game_stl::Allocate_Bytes(capacity*sizeof(RefPair_SK)));
    for(auto* p=first+size;p!=first+count;++p) { p->Key=nullptr; p->Reference=nullptr; }
    auto* target=first;
    for(auto* p=v->First,*end=v->Last;p!=end;++p,++target) { target->Key=p->Key; target->Reference=p->Reference; Add_Ref_SK(target->Reference); }
    if(v->First) {
        for(auto* p=v->First,*end=v->Last;p!=end;++p) Release_SK(p->Reference);
        game_stl::Deallocate_Bytes(v->First,Count_SK(v->End,v->First)*sizeof(RefPair_SK));
    }
    v->First=first; v->Last=first+count; v->End=first+capacity;
}
REIMPL_REPLACE(0x1404e5520,leaf::Grow_Reference_Pairs_SK);
void Grow_Lua_Tuples_SK(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<LuaTuple_SK>*>(self);
    if(count>0x666666666666666) Throw_Container_Length_RX();
    const auto size=Count_SK(v->Last,v->First),capacity=Grow_SK(Count_SK(v->End,v->First),count,0x666666666666666,false);
    if(capacity>0x666666666666666) Throw_Bad_Array_New_Length_Entry();
    auto* first=static_cast<LuaTuple_SK*>(game_stl::Allocate_Bytes(capacity*sizeof(LuaTuple_SK)));
    auto* end=first+count;
    for(auto* p=first+size;p!=end;++p) { for(auto& word:p->Words) word=0; p->Flag=0; }
    Destroy_Lua_Tuples_PE(end,end);
    Copy_Lua_Tuples_PN(self,v->First,v->Last,first);
    if(v->First) { Destroy_Lua_Tuples_PE(v->First,v->Last); game_stl::Deallocate_Bytes(v->First,Count_SK(v->End,v->First)*sizeof(LuaTuple_SK)); }
    v->First=first; v->Last=first+count; v->End=first+capacity;
}
REIMPL_REPLACE(0x14056cfb0,leaf::Grow_Lua_Tuples_SK);
void Grow_Records80_SK(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<Record80_SK>*>(self);
    if(count>0x333333333333333) Throw_Container_Length_RX();
    const auto size=Count_SK(v->Last,v->First),capacity=Grow_SK(Count_SK(v->End,v->First),count,0x333333333333333,true);
    auto* first=static_cast<Record80_SK*>(Allocate_Count_Records_80_IY(self,capacity));
    for(auto* p=first+size;p!=first+count;++p) engine::ui::Construct_Listbox_Column(p);
    auto* target=first;
    for(auto* p=v->First,*end=v->Last;p!=end;++p,++target) engine::ui::Copy_Listbox_Column(target,p);
    engine::ui::Assign_Listbox_Column_Storage(self,first,count,capacity);
}
REIMPL_REPLACE(0x140126d00,leaf::Grow_Records80_SK);
void Grow_Named_References_SK(void* self,std::uint64_t count) {
    foundation::Resize_Name_Reference_Records(self,count,true);
}
REIMPL_REPLACE(0x140515490,leaf::Grow_Named_References_SK);
}
#include <winsock2.h>
#include <windows.h>
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
namespace {
struct Mutex_SK { HANDLE Handle; const char* Owner; };
static_assert(offsetof(Mutex_SK,Handle)==0 && offsetof(Mutex_SK,Owner)==8);
void Unlock_SK(Mutex_SK* mutex) {
    const char* owner=mutex->Owner; mutex->Owner=nullptr;
    if(!(*reimpl::at<BOOL(WINAPI*)(HANDLE)>(reimpl::Import::KERNEL32_ReleaseMutex))(mutex->Handle)) {
        auto error=(*reimpl::at<DWORD(WINAPI*)()>(reimpl::Import::KERNEL32_GetLastError))();
        leaf::Debug_Printf_RZ("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",error,"RunDebugBuild",owner);
    }
}
struct Socket_SK { void** Vtable; std::uint8_t Pad[8]; std::uintptr_t Socket; };
static_assert(offsetof(Socket_SK,Socket)==0x10);
struct SocketError_SK { std::int32_t Code; std::uint32_t Padding; const char* Text; };
static_assert(sizeof(SocketError_SK)==0x10 && offsetof(SocketError_SK,Text)==8);
struct IdObject_SK { std::uint8_t Pad[0x20]; std::int32_t Id; };
static_assert(offsetof(IdObject_SK,Id)==0x20);
struct IdNode_SK { IdNode_SK* Next; IdNode_SK* Prev; IdObject_SK* Value; };
static_assert(offsetof(IdNode_SK,Next)==0 && offsetof(IdNode_SK,Value)==0x10);
struct IdList_SK { IdNode_SK* Head; std::uint64_t Size; std::uint8_t Pad[0x18]; Mutex_SK Mutex; };
static_assert(offsetof(IdList_SK,Head)==0 && offsetof(IdList_SK,Size)==8 && offsetof(IdList_SK,Mutex)==0x28);
struct NamedType_SK { std::uint8_t Pad[0x140]; game_stl::WString Name; };
static_assert(offsetof(NamedType_SK,Name)==0x140);
struct NameNode_SK { NameNode_SK* Left; NameNode_SK* Parent; NameNode_SK* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad[6]; NamedType_SK* Key; std::uint32_t Value; std::uint32_t Padding; };
static_assert(sizeof(NameNode_SK)==0x30 && offsetof(NameNode_SK,Nil)==0x19 && offsetof(NameNode_SK,Key)==0x20 && offsetof(NameNode_SK,Value)==0x28);
struct NameTree_SK { NameNode_SK* Head; std::uint64_t Size; };
static_assert(offsetof(NameTree_SK,Head)==0 && offsetof(NameTree_SK,Size)==8);
struct NameValue_SK { NamedType_SK* Key; std::uint32_t Value; };
static_assert(offsetof(NameValue_SK,Key)==0 && offsetof(NameValue_SK,Value)==8);
struct TreeResult_SK { NameNode_SK* Node; std::uint8_t Inserted; };
static_assert(offsetof(TreeResult_SK,Node)==0 && offsetof(TreeResult_SK,Inserted)==8);
struct TreeLocation_SK { NameNode_SK* Parent; std::uint32_t Left; std::uint32_t Padding; };
static_assert(sizeof(TreeLocation_SK)==0x10 && offsetof(TreeLocation_SK,Parent)==0 && offsetof(TreeLocation_SK,Left)==8);
struct Effect_SK { void** Vtable; std::uint8_t Pad08[0x10]; game_stl::String Name; std::uint8_t Pad38[0x131]; std::uint8_t Cancelling; };
static_assert(offsetof(Effect_SK,Name)==0x18 && offsetof(Effect_SK,Cancelling)==0x169);
struct ObjectType_SK { std::uint8_t Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(ObjectType_SK,Name)==0xf8);
struct TypedObject_SK { std::uint8_t Pad[0x298]; ObjectType_SK* Type; };
static_assert(offsetof(TypedObject_SK,Type)==0x298);
struct PlayerRecord_SK { std::uint8_t Pad0[0x20]; game_stl::WString Name; std::uint8_t Pad40[0x78]; std::int32_t Kind; std::uint8_t Padbc[0x11c]; };
static_assert(sizeof(PlayerRecord_SK)==0x1d8 && offsetof(PlayerRecord_SK,Name)==0x20 && offsetof(PlayerRecord_SK,Kind)==0xb8);
struct Broadcaster_SK { std::uint8_t Pad0[0xd0]; PlayerRecord_SK* Players; std::int32_t Count; std::uint8_t PadDC[0x54]; Mutex_SK Mutex; };
static_assert(offsetof(Broadcaster_SK,Players)==0xd0 && offsetof(Broadcaster_SK,Count)==0xd8 && offsetof(Broadcaster_SK,Mutex)==0x130);
struct TooltipOwner_SK { std::uint8_t Pad0[0xfc0]; void* Camera; std::uint8_t Padfc8[0x30]; float Width; float Height; std::uint8_t Pad1000[8]; float ScaleX; float ScaleY; std::uint8_t Pad1010[0x110c]; std::int32_t State; std::uint8_t Pad2120[0xc]; float PixelX; float PixelY; std::uint8_t Pad2134[0x2c]; void* Target; };
static_assert(offsetof(TooltipOwner_SK,Camera)==0xfc0 && offsetof(TooltipOwner_SK,Width)==0xff8 && offsetof(TooltipOwner_SK,Height)==0xffc && offsetof(TooltipOwner_SK,ScaleX)==0x1008 && offsetof(TooltipOwner_SK,ScaleY)==0x100c && offsetof(TooltipOwner_SK,State)==0x211c && offsetof(TooltipOwner_SK,PixelX)==0x212c && offsetof(TooltipOwner_SK,PixelY)==0x2130 && offsetof(TooltipOwner_SK,Target)==0x2160);
}
namespace leaf {


bool Contains_Locked_Id_SK(void* self,std::int32_t id) {
    auto* list=static_cast<IdList_SK*>(self);
    if(list->Size==0) return false;
    auto* mutex=&list->Mutex;
    if((*reimpl::at<DWORD(WINAPI*)(HANDLE,DWORD)>(reimpl::Import::KERNEL32_WaitForSingleObject))(mutex->Handle,10000)==0) mutex->Owner=nullptr;
    else Debug_Printf_RZ("ThreadLockMutexClass -- Failed to obtain mutex within 10 seconds (current owner is %s)\012",mutex->Owner?mutex->Owner:"Unknown");
    bool found=false;
    for(auto* p=list->Head->Next;p!=list->Head;p=p->Next) if(p->Value && p->Value->Id==id) { found=true; break; }
    Unlock_SK(mutex); return found;
}
REIMPL_REPLACE(0x14021adb0,leaf::Contains_Locked_Id_SK);
void* Find_Player_In_Game_SK(void* self,const void* name,std::int32_t occurrence) {
    auto* owner=static_cast<Broadcaster_SK*>(self); auto* mutex=&owner->Mutex;
    const auto* wanted=static_cast<const game_stl::WString*>(name);
    if((*reimpl::at<DWORD(WINAPI*)(HANDLE,DWORD)>(reimpl::Import::KERNEL32_WaitForSingleObject))(mutex->Handle,10000)==0) mutex->Owner=reimpl::at<const char>(0x14085ebc8);
    else Debug_Printf_RZ("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012","BroadcasterClass::Get_Player_In_Game",mutex->Owner?mutex->Owner:"Unknown");
    PlayerRecord_SK* result=nullptr; std::int32_t matched=0;
    auto* players=owner->Players; const auto count=owner->Count;
    for(std::int32_t i=0;i<count;++i) {
        auto& p=players[i];
        if(p.Kind!=(occurrence==0?1:2) || p.Name.Size!=wanted->Size) continue;
        bool equal=true;
        for(std::uint64_t k=0;k<p.Name.Size;++k) if(p.Name.c_str()[k]!=wanted->c_str()[k]) { equal=false; break; }
        if(equal && (occurrence==0 || ++matched==occurrence)) { result=&p; break; }
    }
    Unlock_SK(mutex); return result;
}
REIMPL_REPLACE(0x140335830,leaf::Find_Player_In_Game_SK);
void* Insert_Wide_Name_SK(void* self,void* output,const void* value) {
    auto* tree=static_cast<NameTree_SK*>(self); auto* input=static_cast<const NameValue_SK*>(value);
    auto* candidate=tree->Head; auto* node=tree->Head->Parent; TreeLocation_SK location{node,0,0};
    while(!node->Nil) {
        location.Parent=node;
        auto& a=node->Key->Name; auto& b=input->Key->Name;
        const auto n=(std::min)(a.Size,b.Size); bool less=false,decided=false;
        for(std::uint64_t i=0;i<n;++i) if(a.c_str()[i]!=b.c_str()[i]) { less=static_cast<std::uint16_t>(a.c_str()[i])<static_cast<std::uint16_t>(b.c_str()[i]); decided=true; break; }
        if(!decided) less=a.Size<b.Size;
        location.Left=less?0u:1u;
        if(less) node=node->Right; else { candidate=node; node=node->Left; }
    }
    bool inserted=false;
    if(candidate->Nil || Compare_Object_Wide_Names_LK(self,input->Key,candidate->Key)!=0) {
        if(tree->Size==0x555555555555555) Throw_Vector_Too_Long_RZ();
        auto* fresh=static_cast<NameNode_SK*>(game_stl::Game_New(0x30));
        fresh->Key=input->Key; fresh->Value=input->Value;
        fresh->Left=tree->Head; fresh->Parent=tree->Head; fresh->Right=tree->Head; fresh->Color=0; fresh->Nil=0;
        candidate=static_cast<NameNode_SK*>(Insert_Tree_Node_QI(self,&location,fresh)); inserted=true;
    }
    auto* result=static_cast<TreeResult_SK*>(output); result->Inserted=static_cast<std::uint8_t>(inserted); result->Node=candidate; return output;
}
REIMPL_REPLACE(0x14008c550,leaf::Insert_Wide_Name_SK);
void Cancel_Object_Effect_SK(void* self,void* target,void* source) {
    if(!target) return;
    auto* effect=static_cast<Effect_SK*>(self); effect->Cancelling=1;
    Debug_Printf_RZ("%s is CANCELLING %s's %s effect.\012",static_cast<TypedObject_SK*>(source)->Type->Name.c_str(),static_cast<TypedObject_SK*>(target)->Type->Name.c_str(),effect->Name.c_str());
    // signature from call site 0x14048ce4c: rcx=self, rdx=target, r8d=2; result ignored.
    reinterpret_cast<void(*)(void*,void*,std::uint32_t)>(effect->Vtable[15])(self,target,2);
    effect->Cancelling=0;
}
REIMPL_REPLACE(0x14048cdd0,leaf::Cancel_Object_Effect_SK);
void Position_Target_Tooltip_SK(void* self) {
    auto* owner=static_cast<TooltipOwner_SK*>(self);
    void* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x339));
    if(!widget) return;
    if(owner->State!=1 || !owner->Target) {
        // signature from call sites 0x1403dd8c4 / 0x1403dd8e5: rcx=widget, dl=1; result ignored.
        (*static_cast<void(***)(void*,std::uint8_t)>(widget))[15](widget,1); return;
    }
    float origin[4],direction[4],size[2];
    Camera_Pixel_Ray_RY(owner->Camera,_mm_cvttss_si32(_mm_set_ss(owner->PixelX)),_mm_cvttss_si32(_mm_set_ss(owner->PixelY)),origin,direction);
    // signature from call site 0x1403dd92d: rcx=widget, rdx=two-float output; result ignored.
    (*static_cast<void(***)(void*,float*)>(widget))[85](widget,size);
    float position[3]{size[0]/2.0f+20.0f+origin[0],origin[1]-(size[1]/2.0f+20.0f),0};
    if(size[0]/2.0f+position[0]>owner->Width) position[0]-=20.0f*2.0f+size[0];
    if(size[1]/2.0f+position[1]>owner->Height) position[1]+=20.0f*2.0f+size[1];
    float screen[2]{}; Project_World_Point_BW(owner->Camera,position,&screen[0],&screen[1],nullptr);
    screen[0]*=owner->ScaleX; screen[1]*=owner->ScaleY;
    Set_Component_Position_OQ(widget,screen,nullptr,1);
}
REIMPL_REPLACE(0x1403dd890,leaf::Position_Target_Tooltip_SK);
}
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/render/model_hierarchy.hpp"
namespace {
struct Vec3_SK { float X,Y,Z; };
static_assert(sizeof(Vec3_SK)==12 && offsetof(Vec3_SK,Y)==4 && offsetof(Vec3_SK,Z)==8);
struct Matrix_SK { float Rows[3][4]; };
static_assert(sizeof(Matrix_SK)==0x30);
struct GridCell_SK { std::int16_t Height; std::uint16_t Other; };
static_assert(sizeof(GridCell_SK)==4 && offsetof(GridCell_SK,Height)==0);
struct Terrain_SK { std::uint8_t Pad0[0x10]; std::int32_t Width,Height; std::uint8_t Pad18[8]; GridCell_SK* Cells; std::uint8_t Pad28[0x28]; std::uint8_t* Normals; std::uint8_t Pad58[0x44]; float Spacing,InverseSpacing,HeightScale; };
static_assert(offsetof(Terrain_SK,Width)==0x10 && offsetof(Terrain_SK,Height)==0x14 && offsetof(Terrain_SK,Cells)==0x20 && offsetof(Terrain_SK,Normals)==0x50 && offsetof(Terrain_SK,Spacing)==0x9c && offsetof(Terrain_SK,InverseSpacing)==0xa0 && offsetof(Terrain_SK,HeightScale)==0xa4);
std::int32_t Floor_Index_SK(float value) {
    auto i=_mm_cvttss_si32(_mm_set_ss(value));
    if(i!=INT32_MIN && static_cast<float>(i)!=value) { i-=std::signbit(value)?1:0; value=static_cast<float>(i); }
    return _mm_cvttss_si32(_mm_set_ss(value));
}
std::int32_t Clamp_SK(std::int32_t value,std::int32_t limit) { return value<0?0:(value>limit?limit:value); }
float Interpolate_SK(float a,float b,float c,float d,float u,float v) {
    const float left=(b-a)*v+a,right=(d-c)*v+c; return (right-left)*u+left;
}
struct LocationInput_SK { Vec3_SK Absolute; std::uint8_t Pad0c[0xc]; Vec3_SK Offset; std::uint8_t Pad24[8]; std::int32_t ObjectId,ComponentIndex; std::uint8_t Pad34[0x1d]; std::uint8_t TranslationOnly,UseMuzzle; };
static_assert(offsetof(LocationInput_SK,Absolute)==0 && offsetof(LocationInput_SK,Offset)==0x18 && offsetof(LocationInput_SK,ObjectId)==0x2c && offsetof(LocationInput_SK,ComponentIndex)==0x30 && offsetof(LocationInput_SK,TranslationOnly)==0x51 && offsetof(LocationInput_SK,UseMuzzle)==0x52);
struct RegistryHolder_SK { std::uint8_t Pad0[0x18]; void* Registry; };
static_assert(offsetof(RegistryHolder_SK,Registry)==0x18);
struct LocationOwner_SK { std::uint8_t Pad0[0xe0]; Matrix_SK A,B; std::uint8_t EnabledA,EnabledB; std::uint8_t Pad142[2]; float ExtraA,ExtraB; std::uint8_t Pad14c[0x14]; RegistryHolder_SK* Registry; };
static_assert(offsetof(LocationOwner_SK,A)==0xe0 && offsetof(LocationOwner_SK,B)==0x110 && offsetof(LocationOwner_SK,EnabledA)==0x140 && offsetof(LocationOwner_SK,EnabledB)==0x141 && offsetof(LocationOwner_SK,ExtraA)==0x144 && offsetof(LocationOwner_SK,ExtraB)==0x148 && offsetof(LocationOwner_SK,Registry)==0x160);
struct LocationType_SK { std::uint8_t Pad0[0x4dc]; float HeightOffset; };
static_assert(offsetof(LocationType_SK,HeightOffset)==0x4dc);
struct LocationObject_SK { std::uint8_t Pad0[0x78]; Vec3_SK Position; std::uint8_t Pad84[0x214]; LocationType_SK* Type; void* Model; std::uint8_t Pad2a8[0x9b]; std::uint8_t StateA; std::uint8_t Pad344[4]; std::uint8_t StateB; };
static_assert(offsetof(LocationObject_SK,Position)==0x78 && offsetof(LocationObject_SK,Type)==0x298 && offsetof(LocationObject_SK,Model)==0x2a0 && offsetof(LocationObject_SK,StateA)==0x343 && offsetof(LocationObject_SK,StateB)==0x348);
void Identity_SK(Matrix_SK& matrix) { matrix=Matrix_SK{{{1,0,0,0},{0,1,0,0},{0,0,1,0}}}; }
void Translation_SK(Matrix_SK& matrix,const Vec3_SK& p) { matrix.Rows[0][3]=p.X; matrix.Rows[1][3]=p.Y; matrix.Rows[2][3]=p.Z; }

// signature from call sites 0x14049da49, 0x14049db54, 0x14049dc48:
// rcx=model, returned rax addresses a 0x30-byte matrix; other args are volatile.
Matrix_SK* Model_Matrix_SK(void* object) { return (*static_cast<Matrix_SK*(***)(void*)>(object))[7](object); }
}
namespace leaf {
void Sample_Terrain_SK(void* self,float x,float y,float* position,float* normal) {engine::graphics::Sample_Terrain_Surface(self,x,y,position,normal);}
bool Resolve_Object_Location_SK(void* self,const void* input,void* output,bool use_a) {
    if(!input) return false;
    auto* owner=static_cast<LocationOwner_SK*>(self); const auto* location=static_cast<const LocationInput_SK*>(input); auto* out=static_cast<Vec3_SK*>(output);
    out->X=0; out->Y=0; out->Z=0;
    if(location->ObjectId==-1) { out->X=location->Absolute.X; out->Y=location->Absolute.Y; out->Z=location->Absolute.Z; return true; }
    auto* object=static_cast<LocationObject_SK*>(collision::Find_Object_By_Id(owner->Registry->Registry,static_cast<std::uint32_t>(location->ObjectId)));
    auto fallback=[&] { return leaf::Transform_Vector_By_Affine_Block_Entry(self,input,output,use_a); };
    if(!object) return fallback();
    void* model=object->Model;
    if(!model) {
        if(object->StateA==0xff && object->StateB==0xff) return fallback();
        const float z=object->Position.Z+location->Offset.Z,y=object->Position.Y+location->Offset.Y,x=object->Position.X+location->Offset.X;
        out->Z=z; out->Y=y; out->X=x; return true;
    }
    auto& matrix=use_a?owner->A:owner->B;
    auto& enabled=use_a?owner->EnabledA:owner->EnabledB;
    auto& extra=use_a?owner->ExtraA:owner->ExtraB;
    if(location->ComponentIndex!=-1) {
        void* component=Vector_Element_Or_Null(object,location->ComponentIndex);
        if(!component) return fallback();
        Vec3_SK point;
        if(location->TranslationOnly) {
            Sample_Vec3_By_Index(component,&point);
            const float z=point.Z+location->Offset.Z,y=point.Y+location->Offset.Y,x=point.X+location->Offset.X;
            out->Z=z; out->Y=y; out->X=x;
            Identity_SK(matrix); Sample_Vec3_By_Index(component,&point); Translation_SK(matrix,point); extra=0; enabled=1;
        } else {
            Vec3_SK angles; Matrix_SK local;
            engine::gameobject::Attachment_Rotation(component,&angles);
            Euler_Degrees_Matrix_CH(&angles.X,&local.Rows[0][0]); Rotate_Matrix_Z_BP(&local,1.5707963705062866f);
            leaf::Transform_Point_Affine3x4_Entry(&local,const_cast<Vec3_SK*>(&location->Offset),out);
            Sample_Vec3_By_Index(component,&point); Sample_Vec3_By_Index(component,&point);
            const float x=point.X+out->X,y=point.Y+out->Y;
            out->X=x; out->Y=y; out->Z=point.Z+out->Z;
            matrix=local; extra=0; enabled=1;
        }
        return true;
    }
    if(statics::Field_If_Attached_Or_Minus_One<0xc4>(static_cast<const std::uint8_t*>(model))==0x1b || location->UseMuzzle) {
        void* hierarchy=game::Get_Hierarchy_Model(model);
        auto index=Find_Owner_String_Index_RW(hierarchy,"MuzzleA_00");
        if(index==-1) index=Find_Owner_String_Index_RW(hierarchy,"MuzzleA_01");
        if(index==-1) { float bounds[6]; if(auto* renderable=*reinterpret_cast<void**>(static_cast<std::uint8_t*>(model)+0x48)) leaf::Update_Renderable_Bounds_OW(renderable,bounds); out->X=bounds[0]; out->Z=bounds[2]; out->Y=bounds[1]; }
        else { Matrix_SK local; alHModel_Copy_Matrix_NF(hierarchy,index,&local); out->X=local.Rows[0][3]; out->Z=local.Rows[2][3]; out->Y=local.Rows[1][3]; }
        Identity_SK(matrix); Translation_SK(matrix,*out); extra=0; enabled=1;
        out->X=out->X+location->Offset.X; out->Y=location->Offset.Y+out->Y; out->Z=location->Offset.Z+out->Z;
    } else {
        if(location->TranslationOnly) {
            auto* transform=Model_Matrix_SK(model); out->X=transform->Rows[0][3]; out->Y=transform->Rows[1][3]; out->Z=transform->Rows[2][3];
            Identity_SK(matrix); Translation_SK(matrix,*out); enabled=1;
            const float z=location->Offset.Z+out->Z,y=location->Offset.Y+out->Y,x=location->Offset.X+out->X;
            out->Z=z; out->Y=y; out->X=x;
        } else {
            auto* transform=Model_Matrix_SK(model);
            for(int r=0;r<3;++r) for(int c=0;c<4;++c) matrix.Rows[r][c]=transform->Rows[r][c];
            enabled=1; transform=Model_Matrix_SK(model);
            leaf::Transform_Point_Affine3x4_Entry(transform,const_cast<Vec3_SK*>(&location->Offset),out);
        }
        out->Z=object->Type->HeightOffset+out->Z; extra=object->Type->HeightOffset;
    }
    return true;
}
REIMPL_REPLACE(0x14049d640,leaf::Resolve_Object_Location_SK);
}
#include <cmath>
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_qo/leaf_api_qo.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_cz/leaf_api_cz.hpp"
namespace {
struct ParticleCount_SK { std::uint8_t Pad[0xf8]; std::uint32_t Visible; };
static_assert(offsetof(ParticleCount_SK,Visible)==0xf8);
struct TypeChain_SK { void* Id; TypeChain_SK* Parent; };
static_assert(offsetof(TypeChain_SK,Parent)==8);
struct ParticleObject_SK { void** Vtable; std::uint8_t Pad08[0xc8]; void** First; void** Last; std::uint8_t Pade0[0x110]; void* Definition; };
static_assert(offsetof(ParticleObject_SK,First)==0xd0 && offsetof(ParticleObject_SK,Last)==0xd8 && offsetof(ParticleObject_SK,Definition)==0x1f0);
struct DebugNode_SK { DebugNode_SK* Prev; DebugNode_SK* Next; std::uint64_t Unknown; void* Subobject; };
static_assert(offsetof(DebugNode_SK,Next)==8 && offsetof(DebugNode_SK,Subobject)==0x18);
struct DebugOwner_SK { std::uint8_t Pad[0x118]; DebugNode_SK Sentinel; };
static_assert(offsetof(DebugOwner_SK,Sentinel)==0x118);
struct PlanListNode_SK { PlanListNode_SK* Next; PlanListNode_SK* Prev; void* Plan; };
static_assert(sizeof(PlanListNode_SK)==0x18 && offsetof(PlanListNode_SK,Next)==0 && offsetof(PlanListNode_SK,Prev)==8 && offsetof(PlanListNode_SK,Plan)==0x10);
struct PlanTableHolder_SK { std::uint8_t Pad[0x30]; void* Table; };
static_assert(offsetof(PlanTableHolder_SK,Table)==0x30);
struct PlanContext_SK { std::uint8_t Pad[0x28]; PlanTableHolder_SK* Holder; std::uint8_t Pad30[0x10]; void* Manager; };
static_assert(offsetof(PlanContext_SK,Holder)==0x28 && offsetof(PlanContext_SK,Manager)==0x40);
struct PlanService_SK { std::uint8_t Pad[0x28]; PlanContext_SK* Context; std::uint8_t Pad30[8]; PlanListNode_SK* Head; std::uint64_t Size; std::uint32_t Index,Budget; void* Excluded; };
static_assert(offsetof(PlanService_SK,Context)==0x28 && offsetof(PlanService_SK,Head)==0x38 && offsetof(PlanService_SK,Size)==0x40 && offsetof(PlanService_SK,Index)==0x48 && offsetof(PlanService_SK,Budget)==0x4c && offsetof(PlanService_SK,Excluded)==0x50);
struct PlanManager_SK { std::uint8_t Pad[0x190]; std::uint8_t Entries[0x78]; };
static_assert(offsetof(PlanManager_SK,Entries)==0x190);
}
namespace leaf {
void Print_Particle_Systems_SK(void* self) {
    auto* owner=static_cast<DebugOwner_SK*>(self);
    auto* node=owner->Sentinel.Next;
    while(node!=&owner->Sentinel) {
        auto* object=node->Subobject?reinterpret_cast<ParticleObject_SK*>(static_cast<std::uint8_t*>(node->Subobject)-0x10):nullptr;
        node=node->Next;
        // signature from call sites 0x140199d1e / 0x140199d3a: only rcx is defined,
        // slot 4 returns a parent-chain pointer and slot 6 returns text in rax.
        TypeChain_SK* type=object?reinterpret_cast<TypeChain_SK*(*)(void*)>(object->Vtable[4])(object):nullptr;
        while(type && type!=engine::graphics::Particle_Group_Type<TypeChain_SK>()) type=type->Parent;
        if(!type) { auto* name=reinterpret_cast<const char*(*)(void*)>(object->Vtable[6])(object); Debug_Printf_RZ("%s\015\012",name); continue; }
        const auto count=static_cast<std::int32_t>(Count_SK(object->Last,object->First)); std::uint32_t visible=0;
        for(std::int32_t i=0;i<count;++i) visible+=static_cast<ParticleCount_SK*>(Find_Holder_Index_By_Id(object,i,nullptr))->Visible;
        const char* name=reimpl::at<const char>(0x14081ac70);
        if(object->Definition) {
            // signature from call sites 0x140199dcf / 0x140199de1: rcx=definition; rax is text.
            auto** table=*static_cast<void***>(object->Definition);
            if(reinterpret_cast<const char*(*)(void*)>(table[6])(object->Definition)) { table=*static_cast<void***>(object->Definition); name=reinterpret_cast<const char*(*)(void*)>(table[6])(object->Definition); }
        }
        Debug_Printf_RZ("Particle System: %s, %d particle systems, %d visible particles\015\012",name,count,visible);
    }
}
REIMPL_REPLACE(0x140199cb0,leaf::Print_Particle_Systems_SK);
void Service_Plan_Priorities_SK(void* self) {
    auto* owner=static_cast<PlanService_SK*>(self);
    ServicedAISystemClass_Schedule_MM(self);
    void* table=owner->Context->Holder->Table;
    void* child=Find_Global_Child_SF(owner->Context);
    // signature from call site 0x1406bc5e9: rcx=child, rdx=its vtable, eax consumed.
    auto** vtable=*static_cast<void***>(child);
    const auto kind=reinterpret_cast<std::uint32_t(*)(void*,void*)>(vtable[28])(child,vtable);
    auto* plans=static_cast<game_stl::Vector<void*>*>(Gated_Switch_Field_JN(table,kind));
    if(Count_SK(plans->Last,plans->First)==0) return;
    if(owner->Index>=Count_SK(plans->Last,plans->First)) owner->Index=0;
    if(owner->Budget>Count_SK(plans->Last,plans->First)) owner->Budget=static_cast<std::uint32_t>(Count_SK(plans->Last,plans->First));
    for(std::uint32_t i=0;i<owner->Budget;++i) {
        if(!Find_Byte_KN(plans->First[owner->Index],reinterpret_cast<std::uintptr_t>(owner->Context)) && static_cast<std::uint8_t>(Evaluate_Context_Positive_RI(plans->First[owner->Index],owner->Context))) {
            Apply_Plan_Priorities_QO(plans->First[owner->Index],owner->Context);
            Append_Target_Node_QF(&owner->Head,&plans->First[owner->Index]);
        }
        ++owner->Index; if(owner->Index==Count_SK(plans->Last,plans->First)) owner->Index=0;
    }
    bool removed=false;
    for(auto* node=owner->Head->Next;node!=owner->Head;node=node->Next) {
        if(node->Plan!=owner->Excluded && static_cast<std::uint8_t>(Evaluate_Plan_Condition_RJ(node->Plan,owner->Context))) {
            Remove_Plan_Priorities_QO(node->Plan,owner->Context);
            auto* next=node->Next;
            node->Prev->Next=next; next->Prev=node->Prev; --owner->Size;
            game_stl::Game_Delete(node,0x18);
            node=next->Prev; removed=true;
        }
    }
    if(removed) {
        Reset_Entries_And_Set_Flag_74(static_cast<PlanManager_SK*>(owner->Context->Manager)->Entries);
        for(auto* node=owner->Head->Next;node!=owner->Head;node=node->Next) Apply_Plan_Priorities_QO(node->Plan,owner->Context);
    }
}
REIMPL_REPLACE(0x1406bc5c0,leaf::Service_Plan_Priorities_SK);
}
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
namespace {
struct XmlParser_SK { std::uint8_t Pad0[0x10]; game_stl::String Filename; std::uint8_t Pad30[8]; std::uint8_t* Cursor; std::uint8_t* End; std::uint32_t Line,Column; };
static_assert(offsetof(XmlParser_SK,Filename)==0x10 && offsetof(XmlParser_SK,Cursor)==0x38 && offsetof(XmlParser_SK,End)==0x40 && offsetof(XmlParser_SK,Line)==0x48 && offsetof(XmlParser_SK,Column)==0x4c);
struct Attribute_SK { std::uint8_t* Name; std::uint8_t* Value; };
static_assert(sizeof(Attribute_SK)==0x10 && offsetof(Attribute_SK,Name)==0 && offsetof(Attribute_SK,Value)==8);
struct AttributeVector_SK { std::uint8_t Pad0[8]; Attribute_SK* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(AttributeVector_SK,Data)==8 && offsetof(AttributeVector_SK,Count)==0x10 && offsetof(AttributeVector_SK,Capacity)==0x14);
struct XmlNode_SK { std::uint8_t Pad0[0x20]; AttributeVector_SK Attributes; };
static_assert(offsetof(XmlNode_SK,Attributes)==0x20);
bool Xml_Space_SK(std::uint8_t ch) { return ch<=32 && ((UINT64_C(0x100002600)>>(ch&63))&1)!=0; }
void Xml_Advance_SK(XmlParser_SK* parser) { if(*parser->Cursor==10) { ++parser->Line; parser->Column=0; } else ++parser->Column; ++parser->Cursor; }
std::uint32_t Xml_Error_SK(XmlParser_SK* parser,std::uintptr_t message,std::uint32_t result) {
    leaf::Debug_Printf_RZ(reimpl::at<const char>(message),parser->Filename.c_str(),parser->Line,parser->Column); return result;
}
}
namespace leaf {
std::uint32_t Parse_Xml_Attributes_SK(void* self,void* output) {
    auto* parser=static_cast<XmlParser_SK*>(self); auto* node=static_cast<XmlNode_SK*>(output);
    if(!Skip_Xml_Whitespace_CU(self)) return 0x80640008;
    while(*parser->Cursor!='/' && *parser->Cursor!='>' && parser->Cursor<parser->End) {
        Attribute_SK attribute{parser->Cursor,nullptr};
        while(!Xml_Space_SK(*parser->Cursor) && *parser->Cursor!='/' && *parser->Cursor!='=' && *parser->Cursor!='>') {
            if(parser->Cursor>=parser->End) return Xml_Error_SK(parser,0x1408551d0,0x80640008);
            ++parser->Column; ++parser->Cursor;
        }
        if(parser->Cursor>=parser->End) return Xml_Error_SK(parser,0x1408551d0,0x80640008);
        const auto delimiter=*parser->Cursor; *parser->Cursor=0; ++parser->Cursor;
        while(Xml_Space_SK(*parser->Cursor)) {
            if(parser->Cursor>=parser->End) return Xml_Error_SK(parser,0x1408551d0,0x80640008);
            Xml_Advance_SK(parser);
        }
        if(parser->Cursor>=parser->End) return Xml_Error_SK(parser,0x1408551d0,0x80640008);
        if(*parser->Cursor!='=' && delimiter!='=') return Xml_Error_SK(parser,0x140855220,0x80640003);
        // The original does not consume an '=' encountered after whitespace.
        while(Xml_Space_SK(*parser->Cursor) && parser->Cursor<parser->End) Xml_Advance_SK(parser);
        if(parser->Cursor>=parser->End) return Xml_Error_SK(parser,0x1408551d0,0x80640008);
        if(*parser->Cursor!='"') return Xml_Error_SK(parser,0x140855280,0x80640003);
        if(parser->Cursor<parser->End) { ++parser->Column; ++parser->Cursor; }
        attribute.Value=parser->Cursor;
        while(*parser->Cursor!='"' && parser->Cursor<parser->End) Xml_Advance_SK(parser);
        *parser->Cursor=0;
        if(parser->Cursor<parser->End) Xml_Advance_SK(parser);
        auto& attributes=node->Attributes;
        const auto capacity=static_cast<std::int32_t>(attributes.Capacity<<1)>>1;
        if(attributes.Count>=capacity) Resize_Pair64_Vector_NQ(&attributes,capacity+(std::max)(capacity/10,10),0,1);
        attributes.Data[attributes.Count]=attribute; ++attributes.Count;
        while(Xml_Space_SK(*parser->Cursor) && parser->Cursor<parser->End) Xml_Advance_SK(parser);
        if(parser->Cursor>=parser->End) return Xml_Error_SK(parser,0x1408551d0,0x80640008);
    }
    return parser->Cursor<parser->End?0:Xml_Error_SK(parser,0x1408551d0,0x80640008);
}
REIMPL_REPLACE(0x14023a180,leaf::Parse_Xml_Attributes_SK);
}
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/statics/singletons.hpp"
namespace {
// Path record layout from 0x1404215b0 and its 0x68-byte stride.
struct PathRecord_SK { std::uint8_t Pad0[0x24]; std::int32_t Kind; void* Object; std::uint8_t Pad30[0x38]; };
static_assert(sizeof(PathRecord_SK)==0x68 && offsetof(PathRecord_SK,Kind)==0x24 && offsetof(PathRecord_SK,Object)==0x28);
struct SignalObject_SK { std::uint8_t Pad0[0x38]; std::uint8_t Signal[8]; };
static_assert(offsetof(SignalObject_SK,Signal)==0x38);
struct PathOwner_SK { std::uint8_t Pad0[0xf8]; game_stl::Vector<PathRecord_SK> Path; std::uint8_t Pad110[0xc0]; std::int32_t State; std::uint8_t Pad1d4[0x48]; float Time; void* Policy; std::uint8_t Pad228[8]; void* Pending; };
static_assert(offsetof(PathOwner_SK,Path)==0xf8 && offsetof(PathOwner_SK,State)==0x1d0 && offsetof(PathOwner_SK,Time)==0x21c && offsetof(PathOwner_SK,Policy)==0x220 && offsetof(PathOwner_SK,Pending)==0x230);
void Path_Attach_SK(void* signal,void* listener,std::int32_t kind) { leaf::Attach_Signal_If_Present_QP(statics::Signal_Generator(),signal,listener,kind); }
void Path_Detach_SK(void* signal,void* listener,std::int32_t kind) { leaf::Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),signal,listener,static_cast<std::uint32_t>(kind)); }
}
namespace leaf {
void Update_Path_Object_Signal_SK(void* self,void* source,std::int32_t signal,void* replacement) {
    auto* owner=static_cast<PathOwner_SK*>(self);
    auto* object=source?reinterpret_cast<SignalObject_SK*>(static_cast<std::uint8_t*>(source)-0x38):nullptr;
    if(signal==1) {
        if(!object || object==replacement) return;
        bool changed=false; std::uint32_t index=0;
        if(static_cast<std::uint32_t>(Count_SK(owner->Path.Last,owner->Path.First))!=0) do {
            auto* record=index<Count_SK(owner->Path.Last,owner->Path.First)?owner->Path.First+index:static_cast<PathRecord_SK*>(foundation::Movement_Order_Fallback());
            if(record->Object==object) { record->Object=replacement; changed=true; }
            ++index;
        } while(index<static_cast<std::uint32_t>(Count_SK(owner->Path.Last,owner->Path.First)));
        for(auto kind:{16,26,1,46}) Path_Detach_SK(object->Signal,self,kind);
        if(replacement && changed) for(auto kind:{16,26,1,46}) Path_Attach_SK(static_cast<SignalObject_SK*>(replacement)->Signal,self,kind);
        return;
    }
    if(signal!=16 && signal!=26 && signal!=46) return;
    if(!self || !object || Count_SK(owner->Path.Last,owner->Path.First)==0) return;
    auto* record=owner->Path.First+1;
    if(record==owner->Path.Last) return;
    bool changed=false;
    while(record!=owner->Path.Last) {
        if(record->Object!=object) { ++record; continue; }
        changed=true; bool keep=false;
        if(record->Kind==3 && record->Object && Has_Mask_Bits_SD(record,2) && owner->Policy) {
            // signature from call site 0x140421601: rcx=policy, rdx=self, r8=record; al tested.
            auto** vtable=*static_cast<void***>(owner->Policy);
            keep=reinterpret_cast<bool(*)(void*,void*,void*)>(vtable[7])(owner->Policy,self,record);
        }
        if(keep) { for(auto kind:{16,26,46}) { auto* current=static_cast<SignalObject_SK*>(record->Object); Path_Attach_SK(current?current->Signal:nullptr,self,kind); } ++record; }
        else { void* result[2]; auto** erased=Erase_Path_Record_CR(&owner->Path,result,record); record=static_cast<PathRecord_SK*>(*erased); }
    }
    if(changed) {
        owner->Time=-1.0f; owner->State=5;
        for(auto kind:{16,26,46}) Path_Detach_SK(object->Signal,self,kind);
        if(owner->Pending) { reinterpret_cast<LocomotorElement*>(owner->Pending)->~LocomotorElement(); game_stl::Game_Delete(owner->Pending,0x70); }
        owner->Pending=nullptr;
    }
}
REIMPL_REPLACE(0x140421500,leaf::Update_Path_Object_Signal_SK);
}
#include "game/leaf/leaf_fw/leaf_api_fw.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
namespace {
struct Event_SK { void** Vtable; std::uint8_t Pad08[8]; Event_SK* Next; Event_SK* Prev; std::int32_t Kind,Player,Frame; };
static_assert(offsetof(Event_SK,Next)==0x10 && offsetof(Event_SK,Prev)==0x18 && offsetof(Event_SK,Kind)==0x20 && offsetof(Event_SK,Player)==0x24 && offsetof(Event_SK,Frame)==0x28);
struct EventList_SK { Event_SK* Head; Event_SK* Tail; std::int32_t Count; std::uint32_t Padding; };
static_assert(sizeof(EventList_SK)==0x18 && offsetof(EventList_SK,Head)==0 && offsetof(EventList_SK,Tail)==8 && offsetof(EventList_SK,Count)==0x10);
struct EventManager_SK { std::uint8_t Pad0[8]; EventList_SK Pending; std::uint8_t Pad20[8]; EventList_SK Replay; std::uint8_t Pad40[0x58]; std::int32_t KeyCount; std::uint8_t Pad9c[0xc]; std::uint32_t* Keys; std::uint8_t Padb0[8]; std::int32_t KeyIndex; std::uint8_t SuppressKeys,Recording,Replaying; std::uint8_t Padbf[0x8d]; std::uint8_t ExecutePending; };
static_assert(offsetof(EventManager_SK,Pending)==8 && offsetof(EventManager_SK,Replay)==0x28 && offsetof(EventManager_SK,KeyCount)==0x98 && offsetof(EventManager_SK,Keys)==0xa8 && offsetof(EventManager_SK,KeyIndex)==0xb8 && offsetof(EventManager_SK,SuppressKeys)==0xbc && offsetof(EventManager_SK,Recording)==0xbd && offsetof(EventManager_SK,Replaying)==0xbe && offsetof(EventManager_SK,ExecutePending)==0x14c);
struct EventPlayer_SK { std::uint8_t Pad0[0x4c]; std::int32_t Id; };
static_assert(offsetof(EventPlayer_SK,Id)==0x4c);
void Unlink_Event_SK(EventList_SK& list,Event_SK* event) {
    if(list.Count<=0) return;
    if(event->Next) event->Next->Prev=event->Prev;
    if(event->Prev) event->Prev->Next=event->Next;
    if(list.Head==event) list.Head=event->Next;
    if(list.Tail==event) list.Tail=event->Prev;
    --list.Count; event->Next=nullptr; event->Prev=nullptr;
}
void Execute_Event_SK(Event_SK* event) {
    // signature from call sites 0x1402c0d6a/0x1402c0ee8 and 0x1402c0d73/0x1402c0ef1:
    // only rcx=event is defined; slots 4 (execute) and 1 (release), results ignored.
    reinterpret_cast<void(*)(void*)>(event->Vtable[4])(event);
    reinterpret_cast<void(*)(void*)>(event->Vtable[1])(event);
}
}
namespace leaf {
void Process_Frame_Events_SK(void* self,std::int32_t frame) {
    const events::Schedule_Services services{
        [](){return leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>());},
        [](std::int32_t value){return Snap_Value_To_Step(engine::simulation::Synchronizer_Field<void,0>(),value);}};
    events::Process_Frame_Events(self,frame,services);
}
REIMPL_REPLACE(0x1402c0c70,leaf::Process_Frame_Events_SK);
}
#include "game/chunk/chunk_reader.hpp"
namespace {
struct MapRect_SK { std::uint32_t Values[4]; };
static_assert(sizeof(MapRect_SK)==0x10);
struct MapRectVector_SK { std::uint8_t Pad0[8]; MapRect_SK* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(MapRectVector_SK,Data)==8 && offsetof(MapRectVector_SK,Count)==0x10 && offsetof(MapRectVector_SK,Capacity)==0x14);
}
namespace leaf {
std::uint32_t Parse_Map_UI_Objects_SK(void*,const void* filename,void* output) {
 return engine::maps::Parse_Markers(*static_cast<const game_stl::String*>(filename),*static_cast<engine::maps::Markers*>(output))?1u:0u;
}
}
REIMPL_REPLACE(0x14047c670,leaf::Parse_Map_UI_Objects_SK);
namespace {
// DbgHelp callback table, loaded in name-table order by 0x14023b830.
struct Symbols_SK { std::uintptr_t Functions[18]; std::uintptr_t Capture; };
static_assert(offsetof(Symbols_SK,Functions)==0 && offsetof(Symbols_SK,Capture)==0x90);
struct ModuleInfo_SK { void* Base; std::uint32_t Size; std::uint32_t Padding; void* Entry; std::uint64_t FrameTail; };
static_assert(offsetof(ModuleInfo_SK,Base)==0 && sizeof(ModuleInfo_SK)==0x20);
}
namespace leaf {
std::uint8_t Initialize_Symbols_SK() {
    auto& ready=*reimpl::at<std::uint8_t>(0x140b09390);
    auto& busy=*reimpl::at<std::uint8_t>(0x140b09391);
    if(busy) return 0;
    busy=1;
    auto& library=*reimpl::at<HMODULE>(0x140b09398);
    auto* table=reimpl::at<Symbols_SK>(0x140b093a0);
    bool loaded=false;
    if(!library) {
        std::memset(table,0,sizeof(*table));
        library=(*reimpl::at<HMODULE(WINAPI*)(LPCSTR)>(reimpl::Import::KERNEL32_LoadLibraryA))(reimpl::at<const char>(0x140855800));
        if(library) {
            auto** names=reimpl::at<const char*>(0x140a15660);
            for(std::size_t i=0;names[i];++i) {
                table->Functions[i]=reinterpret_cast<std::uintptr_t>((*reimpl::at<FARPROC(WINAPI*)(HMODULE,LPCSTR)>(reimpl::Import::KERNEL32_GetProcAddress))(library,names[i]));
                if(!table->Functions[i]) Debug_Printf_RZ("Failed to get process address for API function '%s'\015\012",names[i]);
            }
            std::uint32_t version=0x20006;
            // signature from call site 0x14023b960: rcx points at version; return ignored.
            reinterpret_cast<void(*)(std::uint32_t*)>(table->Functions[17])(&version);
            auto kernel=(*reimpl::at<HMODULE(WINAPI*)(LPCSTR)>(reimpl::Import::KERNEL32_GetModuleHandleA))(reimpl::at<const char>(0x1408528f0));
            if(kernel) table->Capture=reinterpret_cast<std::uintptr_t>((*reimpl::at<FARPROC(WINAPI*)(HMODULE,LPCSTR)>(reimpl::Import::KERNEL32_GetProcAddress))(kernel,reimpl::at<const char>(0x140855848)));
            loaded=true;
        }
    }
    // signature from call sites 0x14023b9ab/9e5: ecx options; return ignored.
    if(table->Functions[6]) reinterpret_cast<void(*)(std::uint32_t)>(table->Functions[6])(4);
    if(table->Functions[4]) {
        auto process=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetCurrentProcess))();
        // signature from call site 0x14023b9c9: rcx process, edx/r8d zero, eax tested.
        if(!reinterpret_cast<std::int32_t(*)(HANDLE,std::uint32_t,std::uint32_t)>(table->Functions[4])(process,0,0)) {
            (*reimpl::at<DWORD(WINAPI*)()>(reimpl::Import::KERNEL32_GetLastError))();
        } else {
            if(table->Functions[6]) reinterpret_cast<void(*)(std::uint32_t)>(table->Functions[6])(6);
            char filename[272],basename[272]; ModuleInfo_SK info;
            (*reimpl::at<DWORD(WINAPI*)(HMODULE,LPSTR,DWORD)>(reimpl::Import::KERNEL32_GetModuleFileNameA))(nullptr,filename,0x104);
            auto module=(*reimpl::at<HMODULE(WINAPI*)(LPCSTR)>(reimpl::Import::KERNEL32_GetModuleHandleA))(nullptr);
            process=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetCurrentProcess))();
            reimpl::original<BOOL(*)(HANDLE,HMODULE,ModuleInfo_SK*,DWORD)>(0x1407a8851)(process,module,&info,0x18);
            module=(*reimpl::at<HMODULE(WINAPI*)(LPCSTR)>(reimpl::Import::KERNEL32_GetModuleHandleA))(nullptr);
            process=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetCurrentProcess))();
            reimpl::original<DWORD(*)(HANDLE,HMODULE,LPSTR,DWORD)>(0x1407a884b)(process,module,basename,0x104);
            if(table->Functions[5]) {
                process=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetCurrentProcess))();
                // signature from call site 0x14023ba83: rcx process, edx zero, r8/r9 strings, stack base/zero; rax tested.
                auto result=reinterpret_cast<std::uintptr_t(*)(HANDLE,std::uint32_t,const char*,const char*,void*,std::uint32_t)>(table->Functions[5])(process,0,filename,basename,info.Base,0);
                if(result || !(*reimpl::at<DWORD(WINAPI*)()>(reimpl::Import::KERNEL32_GetLastError))()) ready=1;
                else (*reimpl::at<DWORD(WINAPI*)()>(reimpl::Import::KERNEL32_GetLastError))();
            }
        }
    }
    if(ready) Debug_Printf_RZ("Symbol test: %s\012",Describe_Symbol_Address(reinterpret_cast<std::uintptr_t>(reimpl::at<void>(0x14023b830))));
    else if(loaded) Unload_Symbol_Library();
    const auto result=ready; busy=0; return result;
}
}
REIMPL_REPLACE(0x14023b830,leaf::Initialize_Symbols_SK);
