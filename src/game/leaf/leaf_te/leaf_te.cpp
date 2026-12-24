#include "game/ui/story_summary.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/render/weather_system.hpp"
#include <stdexcept>
#include "game/ability/ability_runtime.hpp"
#include "game/lua/script/debugger_state.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/event_value.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/camera_fitting.hpp"
#include "game/render/mesh_snapshot.hpp"
#include "game/render/primitive_topology.hpp"
#include "game/render/effect_bindings.hpp"
#include "game/render/render_statistics.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "leaf_api_te.hpp"
#include "game/core/debug.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_mn/leaf_api_mn.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_an/leaf_api_an.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include <d3d9.h>
#include <windows.h>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// Original names unknown unless noted. Layouts follow the loads/stores in
// the assigned functions; padding is deliberately never copied.
struct Record40 { std::uint64_t Object; std::uint32_t Values[7]; std::uint32_t Padding; };
static_assert(sizeof(Record40)==0x28);
static_assert(offsetof(Record40,Object)==0);
static_assert(offsetof(Record40,Values)==8);
struct NameValue24 { std::uint64_t Name[2]; std::uint32_t Value; std::uint32_t Padding; };
static_assert(sizeof(NameValue24)==0x18);
static_assert(offsetof(NameValue24,Name)==0);
static_assert(offsetof(NameValue24,Value)==0x10);
struct KeyTriple48 { std::uint32_t Values[3]; std::uint32_t Padding; std::uint8_t Key[0x20]; };
static_assert(sizeof(KeyTriple48)==0x30);
static_assert(offsetof(KeyTriple48,Values)==0);
static_assert(offsetof(KeyTriple48,Key)==0x10);
struct Record48 { std::uint8_t Storage[0x30]; };
static_assert(sizeof(Record48)==0x30);
struct FloatPair { float X,Y; };
static_assert(sizeof(FloatPair)==8);
static_assert(offsetof(FloatPair,X)==0);
static_assert(offsetof(FloatPair,Y)==4);
struct Float3 { float X,Y,Z; };
static_assert(sizeof(Float3)==12);
static_assert(offsetof(Float3,X)==0);
static_assert(offsetof(Float3,Y)==4);
static_assert(offsetof(Float3,Z)==8);
struct DrawRecord36 { Float3 Position,Normal; float Extra,Weight,Blend; };
static_assert(sizeof(DrawRecord36)==0x24);
static_assert(offsetof(DrawRecord36,Position)==0);
static_assert(offsetof(DrawRecord36,Normal)==0xc);
static_assert(offsetof(DrawRecord36,Extra)==0x18);
static_assert(offsetof(DrawRecord36,Weight)==0x1c);
static_assert(offsetof(DrawRecord36,Blend)==0x20);
struct DrawOwner { std::uint8_t Padding[0x1c0]; game_stl::Vector<DrawRecord36> Records; };
static_assert(offsetof(DrawOwner,Records)==0x1c0);
struct NamedValue40 { std::uint32_t Value,Padding; game_stl::String Name; };
static_assert(sizeof(NamedValue40)==0x28);
static_assert(offsetof(NamedValue40,Value)==0);
static_assert(offsetof(NamedValue40,Name)==8);
std::uint64_t Grow_TE(std::uint64_t capacity,std::uint64_t needed,std::uint64_t maximum,bool saturate) {
    if(capacity>maximum-(capacity>>1)) {
        if(saturate) return maximum;
        leaf::Throw_Bad_Array_New_Length_Entry();
    }
    const auto result=(std::max)(needed,capacity+(capacity>>1));
    if(!saturate && result>maximum) leaf::Throw_Bad_Array_New_Length_Entry();
    return result;
}
void Copy_Record_TE(Record40* out,const Record40* in) {
    out->Object=in->Object;
    for(unsigned i=0;i<7;++i) out->Values[i]=in->Values[i];
}
void Copy_Record_TE(NameValue24* out,const NameValue24* in) {
    leaf::Copy_Registered_String_QE(out,in);
    out->Value=in->Value;
}
void Copy_Record_TE(KeyTriple48* out,const KeyTriple48* in) {
    for(unsigned i=0;i<3;++i) out->Values[i]=in->Values[i];
    leaf::Copy_Object_Key_Record_Entry(out->Key,in->Key);
}
// Mutex layout shared by BroadcasterClass and the named callback list.
struct Mutex { HANDLE Handle; const char* Owner; };
static_assert(offsetof(Mutex,Handle)==0);
static_assert(offsetof(Mutex,Owner)==8);
void Lock_TE(Mutex* mutex,const char* owner,bool named) {
    const auto wait=*reimpl::at<decltype(&WaitForSingleObject)>(reimpl::Import::KERNEL32_WaitForSingleObject);
    if(wait(mutex->Handle,10000)==0) mutex->Owner=owner;
    else if(named) Debug_Printf("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012",owner,mutex->Owner?mutex->Owner:"Unknown");
    else Debug_Printf("ThreadLockMutexClass -- Failed to obtain mutex within 10 seconds (current owner is %s)\012",mutex->Owner?mutex->Owner:"Unknown");
}
void Unlock_TE(Mutex* mutex) {
    const char* owner=mutex->Owner;
    mutex->Owner=nullptr;
    const auto release=*reimpl::at<decltype(&ReleaseMutex)>(reimpl::Import::KERNEL32_ReleaseMutex);
    if(!release(mutex->Handle)) {
        const auto error=*reimpl::at<decltype(&GetLastError)>(reimpl::Import::KERNEL32_GetLastError);
        const auto code=error();
        Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",code,"RunDebugBuild",owner);
    }
}
struct Player { game_stl::WString Name; std::uint8_t Padding20[0x50]; std::uint8_t Address[8]; std::uint8_t Padding78[0x48]; std::uint8_t Alternate; std::uint8_t PaddingC1[0x117]; };
static_assert(sizeof(Player)==0x1d8);
static_assert(offsetof(Player,Name)==0);
static_assert(offsetof(Player,Address)==0x70);
static_assert(offsetof(Player,Alternate)==0xc0);
struct Broadcaster { std::uint8_t Padding[0xc8]; std::uint8_t LocalPlayers[8]; Player* Players; std::int32_t Count; std::uint8_t PaddingDC[4]; std::uint8_t AlternatePlayers[0x50]; Mutex Lock; std::uint8_t Padding140[0x60]; void(*OnAdded)(void*); };
static_assert(offsetof(Broadcaster,LocalPlayers)==0xc8);
static_assert(offsetof(Broadcaster,Players)==0xd0);
static_assert(offsetof(Broadcaster,Count)==0xd8);
static_assert(offsetof(Broadcaster,AlternatePlayers)==0xe0);
static_assert(offsetof(Broadcaster,Lock)==0x130);
static_assert(offsetof(Broadcaster,OnAdded)==0x1a0);
struct NamedNode { NamedNode *Next,*Prev; game_stl::String Name; void* Callback; void* Owner; };
static_assert(offsetof(NamedNode,Next)==0);
static_assert(offsetof(NamedNode,Prev)==8);
static_assert(offsetof(NamedNode,Name)==0x10);
static_assert(offsetof(NamedNode,Callback)==0x30);
static_assert(offsetof(NamedNode,Owner)==0x38);
struct CallbackList { std::uint8_t Padding[0x10]; NamedNode* Head; std::uint64_t Count; std::uint8_t Padding20[8]; Mutex Lock; };
static_assert(offsetof(CallbackList,Head)==0x10);
static_assert(offsetof(CallbackList,Count)==0x18);
static_assert(offsetof(CallbackList,Lock)==0x28);
struct DequeBlock { game_stl::WString Text; void* Value; float Color[4]; };
static_assert(sizeof(DequeBlock)==0x38);
static_assert(offsetof(DequeBlock,Text)==0);
static_assert(offsetof(DequeBlock,Value)==0x20);
static_assert(offsetof(DequeBlock,Color)==0x28);
struct Deque { void* Proxy; DequeBlock** Map; std::uint64_t MapSize,Offset,Size; };
static_assert(offsetof(Deque,Map)==8);
static_assert(offsetof(Deque,MapSize)==0x10);
static_assert(offsetof(Deque,Offset)==0x18);
static_assert(offsetof(Deque,Size)==0x20);
struct TreeNode { TreeNode *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Padding1A[2]; std::int32_t Key; std::uint32_t Value; std::uint8_t Padding24[4]; };
static_assert(sizeof(TreeNode)==0x28);
static_assert(offsetof(TreeNode,Left)==0);
static_assert(offsetof(TreeNode,Parent)==8);
static_assert(offsetof(TreeNode,Right)==0x10);
static_assert(offsetof(TreeNode,Color)==0x18);
static_assert(offsetof(TreeNode,Nil)==0x19);
static_assert(offsetof(TreeNode,Key)==0x1c);
static_assert(offsetof(TreeNode,Value)==0x20);
struct Tree { TreeNode* Head; std::uint64_t Size; };
static_assert(offsetof(Tree,Head)==0);
static_assert(offsetof(Tree,Size)==8);
struct TreeLocation { void* Parent; std::uint32_t Left; std::uint32_t Padding; };
static_assert(sizeof(TreeLocation)==0x10);
static_assert(offsetof(TreeLocation,Parent)==0);
static_assert(offsetof(TreeLocation,Left)==8);
// Named resource registry: CRC node at +0x20, associated resource at +0x28.
struct ResourceEntry { std::uint32_t Index,Padding; std::uint8_t Value[1]; };
static_assert(offsetof(ResourceEntry,Index)==0);
static_assert(offsetof(ResourceEntry,Value)==8);
struct Resource { std::uint8_t Padding[0x20]; ResourceEntry** First; ResourceEntry** Last; };
static_assert(offsetof(Resource,First)==0x20);
static_assert(offsetof(Resource,Last)==0x28);
struct ResourceNode { ResourceNode *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Padding1A[6]; std::uint32_t Crc,Padding24; Resource* Value; };
static_assert(sizeof(ResourceNode)==0x30);
static_assert(offsetof(ResourceNode,Left)==0);
static_assert(offsetof(ResourceNode,Parent)==8);
static_assert(offsetof(ResourceNode,Right)==0x10);
static_assert(offsetof(ResourceNode,Color)==0x18);
static_assert(offsetof(ResourceNode,Nil)==0x19);
static_assert(offsetof(ResourceNode,Crc)==0x20);
static_assert(offsetof(ResourceNode,Value)==0x28);
struct ResourceTree { ResourceNode* Head; std::uint64_t Size; };
static_assert(offsetof(ResourceTree,Head)==0);
static_assert(offsetof(ResourceTree,Size)==8);
} // namespace

namespace leaf {
void* Insert_Record40_TE(void* self,void* position,const void* value) {
    auto* vector=static_cast<game_stl::Vector<Record40>*>(self);
    auto* at=static_cast<Record40*>(position);
    const auto index=at-vector->First;
    const auto size=vector->size();
    if(size==0x666666666666666ULL) Throw_Container_Error_SB();
    const auto capacity=Grow_TE(vector->capacity(),size+1,0x666666666666666ULL,false);
    auto* storage=static_cast<Record40*>(game_stl::Allocate_Bytes(capacity*40));
    auto* result=storage+index;
    // Funclet 0x1407e3aa0 frees the allocation if relocation throws.
    // All element construction here consists solely of scalar copies.
    try {
        Copy_Record_TE(result,static_cast<const Record40*>(value));
        auto* output=storage;
        auto* stop=at==vector->Last?vector->Last:at;
        for(auto* source=vector->First;source!=stop;++source,++output) Copy_Record_TE(output,source);
        if(at!=vector->Last) {
            output=result+1;
            for(auto* source=at,*end=vector->Last;source!=end;++source,++output) Copy_Record_TE(output,source);
        }
    } catch(...) { statics::Deallocate<0x28>(self,storage,capacity); throw; }
    if(vector->First) game_stl::Deallocate_Bytes(vector->First,vector->capacity()*40);
    *vector={storage,storage+size+1,storage+capacity};
    return result;
}
REIMPL_REPLACE(0x1402983f0,leaf::Insert_Record40_TE);

void* Insert_Name_Value_TE(void* self,void* position,const void* value) {
    auto* vector=static_cast<game_stl::Vector<NameValue24>*>(self);
    auto* at=static_cast<NameValue24*>(position);
    const auto index=at-vector->First;
    const auto size=vector->size();
    if(size==0xaaaaaaaaaaaaaaaULL) Throw_Container_Length_RX();
    const auto capacity=Grow_TE(vector->capacity(),size+1,0xaaaaaaaaaaaaaaaULL,false);
    auto* storage=static_cast<NameValue24*>(game_stl::Allocate_Bytes(capacity*24));
    auto* result=storage+index;
    auto* cleanup_first=result+1;
    auto* cleanup_last=result+1;
    // Outer handler 0x1407e4510: destroy the inserted range, then free storage.
    try {
        Copy_Record_TE(result,static_cast<const NameValue24*>(value));
        cleanup_first=result;
        if(at==vector->Last) {
            auto* output=storage;
            // The inner copy state destroys only the successfully copied prefix.
            try {
                for(auto* source=vector->First,*end=vector->Last;source!=end;++source,++output) Copy_Record_TE(output,source);
            } catch(...) {
                for(auto* p=storage;p!=output;++p) Release_Owned_Pointer_Base(reinterpret_cast<void**>(p));
                throw;
            }
        } else {
            Copy_Name_Int_Range_QL(self,vector->First,at,storage);
            cleanup_first=storage;
            Copy_Name_Int_Range_QL(self,at,vector->Last,result+1);
        }
    } catch(...) {
        for(auto* p=cleanup_first;p!=cleanup_last;++p) Release_Owned_Pointer_Base(reinterpret_cast<void**>(p));
        statics::Deallocate<0x18>(self,storage,capacity);
        throw;
    }
    if(vector->First) {
        for(auto* p=vector->First,*end=vector->Last;p!=end;++p) Release_Owned_Pointer_Base(reinterpret_cast<void**>(p));
        game_stl::Deallocate_Bytes(vector->First,vector->capacity()*24);
    }
    *vector={storage,storage+size+1,storage+capacity};
    return result;
}
REIMPL_REPLACE(0x1405145e0,leaf::Insert_Name_Value_TE);


void* Insert_Qword_TE(void* self,void* position,const void* value) {
    auto* vector=static_cast<game_stl::Vector<std::uint64_t>*>(self);
    auto* at=static_cast<std::uint64_t*>(position);
    const auto index=at-vector->First;
    const auto size=vector->size();
    if(size==0x1fffffffffffffffULL) Throw_Container_Length_RX();
    const auto capacity=Grow_TE(vector->capacity(),size+1,0x1fffffffffffffffULL,true);
    auto* storage=static_cast<std::uint64_t*>(Allocate_Count_Qwords_IY(self,capacity));
    auto* result=storage+index;
    *result=*static_cast<const std::uint64_t*>(value);
    auto* output=storage;
    auto* stop=at==vector->Last?vector->Last:at;
    for(auto* source=vector->First;source!=stop;++source,++output) *output=*source;
    if(at!=vector->Last) {
        output=result+1;
        for(auto* source=at,*end=vector->Last;source!=end;++source,++output) *output=*source;
    }
    if(vector->First) game_stl::Deallocate_Bytes(vector->First,vector->capacity()*8);
    *vector={storage,storage+size+1,storage+capacity};
    return result;
}
REIMPL_REPLACE(0x14016bdd0,leaf::Insert_Qword_TE);

void* Insert_Qword_And_Reset_TE(void* self,void* position,const void* value) {
    auto* vector=static_cast<game_stl::Vector<std::uint64_t>*>(self);
    auto* at=static_cast<std::uint64_t*>(position);
    const auto index=at-vector->First;
    const auto size=vector->size();
    if(size==0x1fffffffffffffffULL) Throw_Container_Length_RX();
    const auto capacity=Grow_TE(vector->capacity(),size+1,0x1fffffffffffffffULL,true);
    auto* storage=static_cast<std::uint64_t*>(Allocate_Count_Qwords_IY(self,capacity));
    auto* result=storage+index;
    *result=*static_cast<const std::uint64_t*>(value);
    auto* output=storage;
    auto* stop=at==vector->Last?vector->Last:at;
    for(auto* source=vector->First;source!=stop;++source,++output) *output=*source;
    if(at!=vector->Last) {
        output=result+1;
        for(auto* source=at,*end=vector->Last;source!=end;++source,++output) *output=*source;
    }
    Reset_Vector_Qwords_IY(self,storage,size+1,capacity);
    return result;
}
REIMPL_REPLACE(0x1404f99a0,leaf::Insert_Qword_And_Reset_TE);

void* Grow_Float_Pairs_TE(void* self,std::uint64_t count) {
    auto* vector=static_cast<game_stl::Vector<FloatPair>*>(self);
    if(count>0x1fffffffffffffffULL) Throw_Container_Length_RX();
    const auto size=vector->size();
    const auto capacity=Grow_TE(vector->capacity(),count,0x1fffffffffffffffULL,true);
    auto* storage=static_cast<FloatPair*>(Allocate_Count_Qwords_IY(self,capacity));
    auto* output=storage+size;
    for(auto remaining=count-size;remaining!=0;--remaining,++output) { output->X=1.0f; output->Y=1.0f; }
    output=storage;
    for(auto* source=vector->First,*end=vector->Last;source!=end;++source,++output) { output->X=source->X; output->Y=source->Y; }
    return Reset_Vector_Qwords_IY(self,storage,count,capacity);
}
REIMPL_REPLACE(0x1405c4480,leaf::Grow_Float_Pairs_TE);

void Grow_Reference_Lists_TE(void* self,std::uint64_t count,const std::uint8_t* value) {
    auto* vector=static_cast<game_stl::Vector<game_stl::List>*>(self);
    if(count>0xfffffffffffffffULL) Throw_Container_Length_RX();
    const auto size=vector->size();
    const auto capacity=Grow_TE(vector->capacity(),count,0xfffffffffffffffULL,false);
    auto* storage=static_cast<game_stl::List*>(game_stl::Allocate_Bytes(capacity*16));
    // The construction helper ignores the byte loaded from *value. Its
    // recovered signature is (owner, destination, count).
    (void)*static_cast<const volatile std::uint8_t*>(value);

    auto* tail=storage+size;
    auto* constructed_end=tail;
    // Handler 0x1407e3910 destroys the newly constructed suffix through
    // 0x14025acd0, then deallocates through 0x140058900 and rethrows.
    try {
        constructed_end=engine::lua::Construct_Event_Lists(tail,count-size);
        Copy_Reference_Lists_MN(self,vector->First,vector->Last,storage);
    } catch(...) {
        Destroy_Reference_List_Range_MC(tail,constructed_end);
        statics::Deallocate<0x10>(self,storage,capacity);
        throw;
    }
    if(vector->First) {
        Destroy_Reference_List_Range_MC(vector->First,vector->Last);
        game_stl::Deallocate_Bytes(vector->First,vector->capacity()*16);
    }
    *vector={storage,storage+count,storage+capacity};
}
REIMPL_REPLACE(0x140259cf0,leaf::Grow_Reference_Lists_TE);

void* Concat_String_TE(void* destination,const void* text,const char* suffix) {
    auto* out=static_cast<game_stl::String*>(destination);
    const auto* in=static_cast<const game_stl::String*>(text);
    const auto length=in->Size;
    const auto extra=static_cast<std::uint64_t>(std::strlen(suffix));
    constexpr auto maximum=0x7fffffffffffffffULL;
    if(extra>maximum-length) Throw_Vector_Too_Long_RW();
    const char* source=in->c_str();
    const auto size=length+extra;
    out->Pointer=nullptr; out->Size=0; out->Capacity=0;
    char* buffer=out->Buffer;
    std::uint64_t capacity=15;
    if(size>15) {
        capacity=size|15;
        if(capacity>maximum) capacity=maximum;
        else capacity=(std::max)(capacity,std::uint64_t{22});
        buffer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));
        out->Pointer=buffer;
    }
    out->Size=size; out->Capacity=capacity;
    std::memmove(buffer,source,length);
    std::memmove(buffer+length,suffix,extra);
    buffer[size]=0;
    return destination;
}
REIMPL_REPLACE(0x1400663e0,leaf::Concat_String_TE);

void Resize_Record_Pairs_TE(void* self,std::uint64_t count) {
    engine::graphics::Resize_Polygons(self,count);
}

void Append_Draw_Record_TE(void* self,const float* position,const float* normal,float weight,float extra,float blend) {
    auto* owner=static_cast<DrawOwner*>(self);
    const Float3 p{position[0],position[1],position[2]};
    const Float3 n{normal[0],normal[1],normal[2]};
    // COMISS sends unordered below -1; MINSS uses 1 for equal/unordered.
    float clamped=-1.0f;
    if(blend>=-1.0f) clamped=blend<1.0f?blend:1.0f;
    DrawRecord36 record{p,n,extra,weight,clamped};
    auto* out=owner->Records.Last;
    if(out!=owner->Records.End) {
        out->Position=p; out->Normal=n; out->Extra=extra; out->Weight=weight; out->Blend=clamped;
        owner->Records.Last=out+1;
    } else Insert_Record36_SK(&owner->Records,out,&record);
}
REIMPL_REPLACE(0x140199940,leaf::Append_Draw_Record_TE);

std::uintptr_t Append_Named_Value_TE(void* self,void* value) {
    auto* vector=static_cast<game_stl::Vector<NamedValue40>*>(self);
    auto* in=static_cast<NamedValue40*>(value);
    auto* out=vector->Last;
    if(out==vector->End) return reinterpret_cast<std::uintptr_t>(Insert_Named_Value_SJ(self,out,value));
    out->Value=in->Value;
    out->Name.Pointer=nullptr; out->Name.Size=0; out->Name.Capacity=0;
    // Keep the two 16-byte transfers separate, including the aliasing order.
    std::memcpy(&out->Name,&in->Name,16);
    std::memcpy(&out->Name.Size,&in->Name.Size,16);
    in->Name.Size=0; in->Name.Capacity=15; in->Name.Buffer[0]=0;
    ++vector->Last;
    return 0;
}
REIMPL_REPLACE(0x14051f740,leaf::Append_Named_Value_TE);

void Resize_Text_Deque_TE(void* self,std::uint64_t count) {
    auto* deque=static_cast<Deque*>(self);
    auto size=deque->Size;
    while(size<count) {
        auto map_size=deque->MapSize;
        if(map_size<=size+1) {
            Grow_Deque_Map_SR(self,1);
            map_size=deque->MapSize; size=deque->Size;
        }
        deque->Offset&=map_size-1;
        const auto index=(size+deque->Offset)&(map_size-1);
        if(!deque->Map[index]) deque->Map[index]=static_cast<DequeBlock*>(game_stl::Game_New(0x38));
        auto* block=deque->Map[index];
        block->Text.Pointer=nullptr; block->Text.Size=0; block->Text.Capacity=7;
        block->Value=nullptr;
        Float4_Set_One(block->Color);
        size=deque->Size+1; deque->Size=size;
    }
    while(count<size) {
        auto* block=deque->Map[(deque->Offset-1+size)&(deque->MapSize-1)];
        // 0x1401f9440 is the recovered no-op float4 destructor.

        Tidy_WString_Member_Entry(&block->Text);
        size=deque->Size-1; deque->Size=size;
        if(!size) deque->Offset=0;
    }
}
REIMPL_REPLACE(0x140320630,leaf::Resize_Text_Deque_TE);

void* Tree_Int_Value_TE(void* self,const std::int32_t* key) {
    auto* tree=static_cast<Tree*>(self);
    auto* head=tree->Head;
    auto* node=head->Parent;
    auto* found=head;
    TreeLocation location{node,0,0};
    while(!node->Nil) {
        location.Parent=node;
        location.Left=static_cast<std::uint32_t>(*key<=node->Key);
        if(location.Left) { found=node; node=node->Left; }
        else node=node->Right;
    }
    if(found->Nil || *key<found->Key) {
        if(tree->Size==0x666666666666666ULL) throw std::length_error("weather modifier tree too long");
        node=static_cast<TreeNode*>(game_stl::Game_New(0x28));
        node->Key=*key; node->Value=0;
        node->Left=head; node->Parent=head; node->Right=head;
        node->Color=0; node->Nil=0;
        found=static_cast<TreeNode*>(Insert_Tree_Node_QI(self,&location,node));
    }
    return &found->Value;
}
REIMPL_REPLACE(0x1404682d0,leaf::Tree_Int_Value_TE);

void* Find_Named_Resource_TE(const char* name,std::uint32_t index) {
    const auto crc=crc32_bytes_Entry(name,static_cast<std::uint32_t>(std::strlen(name)),0);
    auto* tree=static_cast<ResourceTree*>(engine::ui::Story_Summary().Cache);
    auto* head=tree->Head;
    auto* node=head->Parent;
    auto* found=head;
    TreeLocation location{node,0,0};
    while(!node->Nil) {
        location.Parent=node;
        location.Left=static_cast<std::uint32_t>(crc<=node->Crc);
        if(location.Left) { found=node; node=node->Left; }
        else node=node->Right;
    }
    if(found->Nil || crc<found->Crc) {
        if(tree->Size==0x555555555555555ULL) Throw_Vector_Too_Long_RZ();
        node=static_cast<ResourceNode*>(game_stl::Game_New(0x30));
        node->Crc=crc; node->Value=nullptr;
        node->Left=head; node->Parent=head; node->Right=head;
        node->Color=0; node->Nil=0;
        found=static_cast<ResourceNode*>(Insert_Tree_Node_QI(tree,&location,node));
    }
    auto* resource=found->Value;
    if(!resource) return nullptr;
    auto* first=resource->First;
    const auto count=static_cast<std::uint64_t>(resource->Last-first);
    if(static_cast<std::uint32_t>(count)==0) return nullptr;
    if(index<static_cast<std::uint32_t>(count)) {
        if(count<=index) Throw_Invalid_Vector_Subscript_RY();
        if(first[index]->Index==index) return first[index]->Value;
    }
    void* result=nullptr;
    for(;first!=resource->Last;++first) if((*first)->Index==index) result=(*first)->Value;
    return result;
}
REIMPL_REPLACE(0x140108430,leaf::Find_Named_Resource_TE);

void Remove_Owner_Callbacks_TE(void* self,void* owner) {
    if(!owner) return;
    auto* list=static_cast<CallbackList*>(self);
    if(!list->Count) return;
    Lock_TE(&list->Lock,nullptr,false);
    for(auto* node=list->Head->Next;node!=list->Head;) {
        auto* next=node->Next;
        game_stl::String name;
        Copy_String_Construct(&name,&node->Name);
        auto* callback=node->Callback;
        if(node->Owner==owner) {
            // Signature from call site 0x14021b111: RCX is callback,
            // no other argument register is defined after the string copy.
            using Invoke=void(*)(void*);
            (*static_cast<Invoke**>(callback))[4](callback);
            if(callback) {
                // Signature from call site 0x14021b124: destructor slot 0,
                // RCX callback and EDX=1 (scalar deleting destructor).
                using Destroy=void*(*)(void*,std::uint32_t);
                (*static_cast<Destroy**>(callback))[0](callback,1);
            }
            node->Prev->Next=node->Next; node->Next->Prev=node->Prev;
            --list->Count;
            Delete_Named_Node_LT(&list->Head,node);
        }
        if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
        node=next;
    }
    Unlock_TE(&list->Lock);
}
REIMPL_REPLACE(0x14021b050,leaf::Remove_Owner_Callbacks_TE);

void Add_Broadcast_Player_TE(void* self,void* player) {
    auto* broadcaster=static_cast<Broadcaster*>(self);
    auto* value=static_cast<Player*>(player);
    Lock_TE(&broadcaster->Lock,reimpl::at<const char>(0x14085eaa0),true);
    Debug_Printf("Adding player %ls to lan list\012",value->Name.c_str());
    void* list=value->Alternate?static_cast<void*>(broadcaster->AlternatePlayers):static_cast<void*>(broadcaster->LocalPlayers);
    Add_Lan_Player_Record(list,player);
    // Signature from call site 0x140333493: RCX=player; other
    // volatile registers were last defined by the preceding insert call.
    if(broadcaster->OnAdded) broadcaster->OnAdded(player);
    Unlock_TE(&broadcaster->Lock);
}
REIMPL_REPLACE(0x1403333e0,leaf::Add_Broadcast_Player_TE);

void* Find_Broadcast_Player_TE(void* self,const void* address) {
    auto* broadcaster=static_cast<Broadcaster*>(self);
    Lock_TE(&broadcaster->Lock,reimpl::at<const char>(0x14085e9f0),true);
    void* result=nullptr;
    for(std::int32_t i=0;i<broadcaster->Count;++i) {
        if(Equal_Qword_Values_RV(broadcaster->Players[i].Address,address)) {
            result=&broadcaster->Players[i]; break;
        }
    }
    Unlock_TE(&broadcaster->Lock);
    return result;
}
REIMPL_REPLACE(0x140334110,leaf::Find_Broadcast_Player_TE);
} // namespace leaf

namespace {
struct ObjectType { std::uint8_t Padding[0xf8]; game_stl::String Name; std::uint8_t Padding118[0x22d4]; float PositiveValue; };
static_assert(offsetof(ObjectType,Name)==0xf8);
static_assert(offsetof(ObjectType,PositiveValue)==0x23ec);
// GameObjectClass partial layout used by the campaign, discovery and speed paths.
struct GameObject { void** Vtable; std::uint8_t Padding08[0x50]; std::int32_t OwnerIndex; std::uint8_t Padding5C[0x1c]; Float3 Position; std::uint8_t Padding84[0x7c]; void* Discovery; std::uint8_t Padding108[0x190]; ObjectType* Type; std::uint8_t Padding2A0[0x40]; void* Owner; std::uint8_t Padding2E8[0x60]; std::int8_t InterfaceFlag; std::uint8_t Padding349[0x17]; std::int8_t QueryFlag; std::uint8_t Padding361[0x3f]; std::uint8_t DiscoveryFlags; };
static_assert(offsetof(GameObject,Vtable)==0);
static_assert(offsetof(GameObject,OwnerIndex)==0x58);
static_assert(offsetof(GameObject,Position)==0x78);
static_assert(offsetof(GameObject,Discovery)==0x100);
static_assert(offsetof(GameObject,Type)==0x298);
static_assert(offsetof(GameObject,Owner)==0x2e0);
static_assert(offsetof(GameObject,InterfaceFlag)==0x348);
static_assert(offsetof(GameObject,QueryFlag)==0x360);
static_assert(offsetof(GameObject,DiscoveryFlags)==0x3a0);
struct DiscoveryState { std::uint8_t Padding[0x98]; std::uint8_t Discovered; };
static_assert(offsetof(DiscoveryState,Discovered)==0x98);
struct CampaignRecord { GameObject* Object; std::uint8_t Padding08[0x130]; void* Component; std::uint8_t Padding140[0x48]; };
static_assert(sizeof(CampaignRecord)==0x188);
static_assert(offsetof(CampaignRecord,Object)==0);
static_assert(offsetof(CampaignRecord,Component)==0x138);
struct Campaign { std::uint8_t Padding[0xde0]; CampaignRecord* Records; std::int32_t Count; std::uint8_t PaddingDEC[0x1d4]; void* Camera; std::uint8_t PaddingFC8[0x40]; FloatPair Scale; std::uint8_t Padding1010[0x1160]; void** Selected; std::int32_t SelectedCount; std::uint8_t Padding217C[0x8b8]; std::uint8_t Alternate; };
static_assert(offsetof(Campaign,Records)==0xde0);
static_assert(offsetof(Campaign,Count)==0xde8);
static_assert(offsetof(Campaign,Camera)==0xfc0);
static_assert(offsetof(Campaign,Scale)==0x1008);
static_assert(offsetof(Campaign,Selected)==0x2170);
static_assert(offsetof(Campaign,SelectedCount)==0x2178);
static_assert(offsetof(Campaign,Alternate)==0x2a34);
struct IntrusiveNode { void* Unknown; IntrusiveNode* Next; void* Unused; void* Membership; };
static_assert(offsetof(IntrusiveNode,Next)==8);
static_assert(offsetof(IntrusiveNode,Membership)==0x18);
struct ObjectMembership { std::uint8_t Padding[0x18]; std::uint8_t Membership[8]; };
static_assert(offsetof(ObjectMembership,Membership)==0x18);
struct Scene { std::uint8_t Padding[0x40]; IntrusiveNode Objects; };
static_assert(offsetof(Scene,Objects)==0x40);
struct Registry { void** Vtable; std::uint8_t Padding08[0x10]; Scene* SceneObject; };
static_assert(offsetof(Registry,Vtable)==0);
static_assert(offsetof(Registry,SceneObject)==0x18);
struct Retreat { void** Vtable; std::uint8_t Padding08[0x10]; std::int32_t State,Owner; std::uint8_t Padding20[8]; std::int32_t Pending; std::uint8_t Padding2C[0x52]; std::uint8_t Disabled; };
static_assert(offsetof(Retreat,Vtable)==0);
static_assert(offsetof(Retreat,State)==0x18);
static_assert(offsetof(Retreat,Owner)==0x1c);
static_assert(offsetof(Retreat,Pending)==0x28);
static_assert(offsetof(Retreat,Disabled)==0x7e);
// Query constructor 0x1405c8a30 writes through +0x43; stack reserves
// 0x50 bytes from rsp+0x20 to the first saved XMM register at rsp+0x70.
struct Query { std::uint64_t Zero; FloatPair Direction; FloatPair Start,End; float Height,Limit; std::uint64_t Middle[2]; std::uint32_t Kind,Padding3C; std::uint64_t Tail; std::uint8_t Padding48[8]; };
static_assert(sizeof(Query)==0x50);
static_assert(offsetof(Query,Zero)==0);
static_assert(offsetof(Query,Direction)==8);
static_assert(offsetof(Query,Start)==0x10);
static_assert(offsetof(Query,End)==0x18);
static_assert(offsetof(Query,Height)==0x20);
static_assert(offsetof(Query,Limit)==0x24);
static_assert(offsetof(Query,Kind)==0x38);
struct QueryOwner { std::uint8_t Padding[0x40]; std::uint8_t Flags[8]; };
static_assert(offsetof(QueryOwner,Flags)==0x40);
struct Ability { std::uint8_t Padding[0x18]; game_stl::String Name; std::uint8_t Padding38[4]; std::uint32_t Activation; std::uint8_t Padding40; std::uint8_t Despawn; std::uint8_t Padding42[0x13a]; std::uint8_t HaltCredits; std::uint8_t Padding17D[3]; float HaltDuration; };
static_assert(offsetof(Ability,Name)==0x18);
static_assert(offsetof(Ability,Activation)==0x3c);
static_assert(offsetof(Ability,Despawn)==0x41);
static_assert(offsetof(Ability,HaltCredits)==0x17c);
static_assert(offsetof(Ability,HaltDuration)==0x180);
struct SkinMesh { std::int32_t Count; std::uint32_t Padding; Float3* Positions; Float3* Normals; FloatPair* UV; std::uint8_t* MatrixIndices; };
static_assert(offsetof(SkinMesh,Count)==0);
static_assert(offsetof(SkinMesh,Positions)==8);
static_assert(offsetof(SkinMesh,Normals)==0x10);
static_assert(offsetof(SkinMesh,UV)==0x18);
static_assert(offsetof(SkinMesh,MatrixIndices)==0x20);
struct Matrix34 { float Row[3][4]; };
static_assert(sizeof(Matrix34)==0x30);
static_assert(offsetof(Matrix34,Row)==0);
struct VertexStream { void* Buffer; std::uint32_t Unused,First,Count,Padding,Format; };
static_assert(offsetof(VertexStream,Buffer)==0);
static_assert(offsetof(VertexStream,First)==0xc);
static_assert(offsetof(VertexStream,Count)==0x10);
static_assert(offsetof(VertexStream,Format)==0x18);
struct DrawCounter { float Vertices; std::uint8_t Padding[0x2c]; };
static_assert(sizeof(DrawCounter)==0x30);
static_assert(offsetof(DrawCounter,Vertices)==0);
// alD3dEffect, vtable 0x14081d670 (virtual_methods.tsv slot 8).
struct Effect { std::uint8_t Padding[0x68]; void* NativeEffect; void* Active; std::uint8_t Padding78[0x10]; std::int32_t RenderOption; std::uint8_t Padding8C[0x10]; std::uint32_t Result; std::uint8_t PaddingA0[0x10]; std::uint8_t Flag; };
static_assert(offsetof(Effect,NativeEffect)==0x68);
static_assert(offsetof(Effect,Active)==0x70);
static_assert(offsetof(Effect,RenderOption)==0x88);
static_assert(offsetof(Effect,Result)==0x9c);
static_assert(offsetof(Effect,Flag)==0xb0);
// JetPackLocomotorBehaviorClass, vtable 0x1408b2e80, slot 74.
struct Locomotor { void** Vtable; std::uint8_t Padding08[0x20]; GameObject* Object; };
static_assert(offsetof(Locomotor,Vtable)==0);
static_assert(offsetof(Locomotor,Object)==0x28);
} // namespace

namespace leaf {
void Draw_Single_Matrix_Mesh_TE(void* self,void* indices,std::uint32_t count) {engine::graphics::Draw_Mesh_Snapshot(self,indices,count);}

void Position_Campaign_Icons_TE(void* self) {
    auto* campaign=static_cast<Campaign*>(self);
    auto* component=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(campaign->Alternate?0x2c2:0x4d));
    if(!component) return;
    for(std::int32_t i=0;i<campaign->Count;++i) {
        auto* records=campaign->Records;
        auto* object=records[i].Object;
        const float x=object->Position.X,y=object->Position.Y;
        Debug_Printf("%s pos (%f, %f, %f), ",object->Type->Name.c_str(),static_cast<double>(x),static_cast<double>(y),static_cast<double>(object->Position.Z));
        auto* extent=static_cast<FloatPair*>(statics::Field_Subobject_Or_Null<0x80,0x2e0>(component));
        Float3 point{(x/380.0f)*(extent->X/2.0f),(y/460.0f)*(extent->Y/2.0f),0.0f};
        FloatPair screen{0,0};
        Float3 origin;
        // Global table 0x140a174e8 is populated with BaseComponentClass
        // objects by 0x140347da0. Slot 10 is 0x14034c7a0 in Base,
        // Shell/Icon/Button/Text/TextButton/Model/Bar/Select: (this,Vec3*)
        // returns the same Vec3*. This also resolves the incidental XMM1
        // arithmetic value still live beside RDX at call site 0x1403e117d.
        using Origin=Float3*(*)(void*,Float3*);
        (*static_cast<Origin**>(component))[10](component,&origin);
        point.X+=origin.X; point.Y+=origin.Y; point.Z+=origin.Z;
        Project_World_Point_BW(campaign->Camera,&point,&screen.X,&screen.Y,nullptr);
        screen.X*=campaign->Scale.X; screen.Y*=campaign->Scale.Y;
        auto* icon=records[i].Component;
        // BaseComponentClass slot 15: 0x14034cda0, Shell override
        // 0x14034cdb0. Both read this and DL, leaving residual RAX.
        using Flag=std::uintptr_t(*)(void*,std::uint8_t);
        (*static_cast<Flag**>(icon))[15](icon,0);
        Set_Component_Position_OQ(records[i].Component,&screen.X,nullptr,1);
    }
}
REIMPL_REPLACE(0x1403e1020,leaf::Position_Campaign_Icons_TE);

void Add_Owner_Counter_TE(void*,void* owner,std::uint32_t amount) {
    auto* registry=*engine::modes::Manager_Field<Registry*,0x38>();
    auto* sentinel=&registry->SceneObject->Objects;
    auto* candidate=static_cast<GameObject*>(owner);
    for(auto* node=sentinel->Next;node!=sentinel;node=node->Next) {
        auto* object=node->Membership?reinterpret_cast<GameObject*>(static_cast<std::uint8_t*>(node->Membership)-offsetof(ObjectMembership,Membership)):nullptr;
        if(!object || !(object->Type->PositiveValue>0.0f)) continue;
        auto* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->OwnerIndex);
        if(!player) continue;
        if(object->Owner==owner) { Add_Counter_RZ(player,amount); return; }
        if(candidate->InterfaceFlag==-1) continue;
        // Signature from call site 0x140445101: RCX owner, EDX=0x16.
        // R8 is the vtable addressing scratch, not an argument.
        using QueryInterface=void*(*)(void*,std::uint32_t);
        auto* team=(*static_cast<QueryInterface**>(owner))[2](owner,0x16);
        for(std::int32_t i=0;i<collision::Interface_Member_Count(team);++i) {
            auto* member=collision::Interface_Member_At(team,i);
            if(member && object->Owner==member) { Add_Counter_RZ(player,amount); return; }
        }
    }
}
REIMPL_REPLACE(0x140445050,leaf::Add_Owner_Counter_TE);

std::uint32_t Query_Movement_Mask_TE(void* self,void* target,const float* point) {
    if(!target) return 0x3f;
    auto* object=static_cast<GameObject*>(target);
    const auto position=object->Position;
    auto* registry=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 0x1405cfbe5: RCX registry, RDX target
    // and R8 point are this function's untouched entry arguments.
    using GetQuery=void*(*)(void*,void*,const float*);
    auto* source=(*static_cast<GetQuery**>(registry))[71](registry,target,point);
    if(!source) return 0x3f;
    Query query;
    leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(&query));
    query.Zero=0; query.Direction={1.0f,0.0f};
    query.Height=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());
    query.Kind=8; query.Limit=4294967296.0f;
    query.Start={point[0],point[1]}; query.End=query.Start;
    const auto first=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(leaf::Find_Element_By_Key_From_Source_38_Entry(source,&query)));
    query.Start={position.X,position.Y}; query.End=query.Start;
    const auto second=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(leaf::Find_Element_By_Key_From_Source_38_Entry(source,&query)));
    auto result=~(first|second)|0x23u;
    if(object->QueryFlag==-1) result&=~4u;
    if(Has_Mask_Bits_SD(static_cast<QueryOwner*>(self)->Flags,0x80)) result&=0xffffffe3u;
    return result;
}
REIMPL_REPLACE(0x1405cfba0,leaf::Query_Movement_Mask_TE);

std::uint32_t Request_Retreat_TE(void* self,std::int32_t owner,std::uint8_t current) {
    const auto local=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    if(current==1?owner!=local:owner==local) return 1;
    if(owner==-1) return 1;
    // Signature from call site 0x14034096b: RCX self, EDX owner;
    // EAX is tested and returned, so the slot returns a dword.
    using Check=std::uint32_t(*)(void*,std::int32_t);
    const auto result=(*static_cast<Check**>(self))[9](self,owner);
    if(result) return result;
    auto* retreat=static_cast<Retreat*>(self);
    if(retreat->Pending>0) return 2;
    if(retreat->Disabled!=1 && retreat->Owner==-1 && retreat->State==0) {
        auto* block=game_stl::Game_New(0x50);
        auto* event=block?Construct_Retreat_Event(block):nullptr;
        Set_State_And_Flag_RX(event,static_cast<std::uint32_t>(owner),0);
        Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
        return 0;
    }
    return 5;
}
REIMPL_REPLACE(0x140340920,leaf::Request_Retreat_TE);

void Log_Object_Discovery_TE(void* self,void* discoverer) {
    auto* object=static_cast<GameObject*>(self);
    if(!(object->DiscoveryFlags&2)) {
        // Signatures from call sites 0x1403a0151 / 0x1403a0171:
        // RCX self, EDX interface id 4 or 5, full RAX receiver result.
        using Interface=void*(*)(void*,std::uint32_t);
        auto* component=(*static_cast<Interface**>(self))[2](self,4);
        bool visible;
        if(component) visible=All_Collected_Object_Gates_CA(reinterpret_cast<std::uintptr_t>(component),self)!=0;
        else {
            component=(*static_cast<Interface**>(self))[2](self,5);
            if(component) visible=All_Pointer_Items_Pass_Predicate(component,self);
            else {
                if(!object->Discovery) return;
                visible=static_cast<DiscoveryState*>(object->Discovery)->Discovered!=0;
            }
        }
        if(!visible) return;
    }
    if(discoverer) Debug_Printf("%s has been discovered by %s!\012",object->Type->Name.c_str(),static_cast<GameObject*>(discoverer)->Type->Name.c_str());
}
REIMPL_REPLACE(0x1403a0130,leaf::Log_Object_Discovery_TE);

void Validate_Despawn_Ability_TE(void* self) {
    auto* ability=static_cast<Ability*>(self);
    Validate_Special_Ability_NT(self);
    auto warn=[&](const char* format) { engine::abilities::Warn(format,ability->Name.c_str()); };
    if(ability->Activation!=6) { warn("Error: (%s) The only currently supported Activation_Style is Ground_Activated."); ability->Activation=6; }
    if(!ability->Despawn) { warn("Error: (%s) This ability must cause the owner to despawn. Set Causes_Despawn to Yes."); ability->Despawn=1; }
    if(ability->HaltCredits==1 && ability->HaltDuration<=0.0f) { warn("Error: (%s) If you turn on Can_Halt_Credit_Production you must\ngive a valid time value for Duration_Of_Credit_Halt!"); ability->HaltDuration=10.0f; }
}
REIMPL_REPLACE(0x1405b40f0,leaf::Validate_Despawn_Ability_TE);


void Unselect_Campaign_Components_TE(void* self) {
    auto* campaign=static_cast<Campaign*>(self);
    for(std::int32_t i=0;i<campaign->SelectedCount;++i) {
        auto* component=campaign->Selected[i];
        // Signature from call site 0x1403ccd6e: RCX component only;
        // no other argument register is defined after the previous call.
        using Unselect=void(*)(void*);
        (*static_cast<Unselect**>(component))[19](component);
        Debug_Printf("\011Unselecting %s\012",Text_CStr_Or_Null_Entry(campaign->Selected[i]));
    }
    campaign->SelectedCount=0;
}
REIMPL_REPLACE(0x1403ccd40,leaf::Unselect_Campaign_Components_TE);

float Jetpack_Movement_Speed_TE(void* self) {
    auto* locomotor=static_cast<Locomotor*>(self);
    auto* type=locomotor->Object->Type;
    if(!type) return 0.0f;
    // Signature from call site 0x140640c2e: RCX self, EAX movement kind.
    using Kind=std::int32_t(*)(void*);
    const auto kind=(*static_cast<Kind**>(self))[71](self);
    if(kind==1) return collision::Collision_Type_Speed(type,locomotor->Object);
    return Get_Adjusted_Movement_Speed_SA(type,locomotor->Object);
}
REIMPL_REPLACE(0x140640c00,leaf::Jetpack_Movement_Speed_TE);

std::uintptr_t Notify_Global_Receiver_TE(std::uintptr_t,std::uintptr_t,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* receiver=engine::lua::Script_Debug_Observer();
    if(receiver) {
        const auto value=*engine::lua::Debugger_Field<std::uintptr_t,0x140b09e78>();
        if(value && *engine::lua::Debugger_Field<std::uint8_t,0x140b09e71>()) {
            // Signature from call site 0x140252a24: RCX is the global
            // receiver, RDX the global value; preserve incoming R8/R9
            // across the tail jump (CODEX_INDIRECT rules 5, 6 and 9).
            using Notify=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
            return (*static_cast<Notify**>(receiver))[5](receiver,value,pass_r8,pass_r9);
        }
    }
    return 0;
}
REIMPL_REPLACE(0x140252a00,leaf::Notify_Global_Receiver_TE);
} // namespace leaf
