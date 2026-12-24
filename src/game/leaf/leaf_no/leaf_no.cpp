#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_jf/leaf_api_jf.hpp"
#include "game/render/game_scene.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/application/startup_settings.hpp"
#include "game/modes/manager.hpp"
#include "game/platform/steam_callbacks.hpp"
#include "game/platform/steam_context.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Recovery group no. Original names unknown except where RTTI identifies them.
#include "core/hook.hpp"
#include "game/leaf/leaf_no/leaf_api_no.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/anim/animation_math.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <limits>

namespace {
// DynamicVectorClass layout, as read by each assigned resize routine.
template<class T> struct VectorNO { void* VTable; T* Data; std::int32_t Count; std::uint32_t CapacityFlags; };
static_assert(offsetof(VectorNO<void*>,Data)==8);
static_assert(offsetof(VectorNO<void*>,Count)==0x10);
static_assert(offsetof(VectorNO<void*>,CapacityFlags)==0x14);
std::int32_t CapacityNO(std::uint32_t word) { return static_cast<std::int32_t>(word << 1) >> 1; }
// GameEntryStruct: six UTF-16 strings; only the constructor's stores are made.
struct GameEntryNO { game_stl::WString A,B,C; std::uint8_t Pad60[0x18]; game_stl::WString D,E; std::uint8_t PadB8[0x20]; game_stl::WString F; std::uint8_t PadF8[0x10]; };
static_assert(sizeof(GameEntryNO)==0x108);
static_assert(offsetof(GameEntryNO,A)==0 && offsetof(GameEntryNO,B)==0x20 && offsetof(GameEntryNO,C)==0x40);
static_assert(offsetof(GameEntryNO,D)==0x78 && offsetof(GameEntryNO,E)==0x98 && offsetof(GameEntryNO,F)==0xd8);
struct ThreeStringsNO { game_stl::String Names[3]; std::uint8_t Pad60[8]; std::int32_t Index; std::uint32_t Flags; };
static_assert(sizeof(ThreeStringsNO)==0x70);
static_assert(offsetof(ThreeStringsNO,Names)==0 && offsetof(ThreeStringsNO,Index)==0x68 && offsetof(ThreeStringsNO,Flags)==0x6c);
// Opaque state record copied in full by 0x140303e90; constructor is recovered.
struct StateNO { std::uint64_t Words[0x31]; };
static_assert(sizeof(StateNO)==0x188 && offsetof(StateNO,Words)==0);
void ConstructNO(GameEntryNO* p) { for(auto* s : {&p->A,&p->B,&p->C,&p->D,&p->E,&p->F}) { s->Pointer=nullptr; s->Size=0; s->Capacity=7; } }
void ConstructNO(ThreeStringsNO* p) { for(auto& s:p->Names) { s.Pointer=nullptr; s.Size=0; s.Capacity=15; } p->Index=-1; p->Flags=0; }
void ConstructNO(StateNO* p) { leaf::Construct_State_Record_LU(p); }
void CopyNO(GameEntryNO* d,const GameEntryNO* s) { leaf::Assign_Wide_Record_CB(d,s); }
void CopyNO(ThreeStringsNO* d,const ThreeStringsNO* s) { leaf::Assign_Three_String_Record_CK(d,s); }
void CopyNO(StateNO* d,const StateNO* s) { *d=*s; }
void CopyNO(std::uint64_t* d,const std::uint64_t* s) { *d=*s; }
void DeleteNO(GameEntryNO* p) { leaf::Destroy_GameEntry_Vector(p,3); }
void DeleteNO(ThreeStringsNO* p) { leaf::Delete_Three_Strings_KZ(p,3); }
void DeleteNO(StateNO* p) { foundation::Deallocate(p); }
void DeleteNO(std::uint64_t* p) { reimpl::call<void>(0x140769c94,p); }
// Heap imports are called through their original IAT entries.
void* HeapNO(void* old,std::uint64_t bytes) {
    using GetHeap=HANDLE(WINAPI*)();
    HANDLE heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();
    if(old) { using Realloc=LPVOID(WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T); return (*reimpl::at<Realloc>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,old,bytes); }
    using Alloc=LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T);
    return (*reimpl::at<Alloc>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes);
}
template<class T,bool Cookie> T* AllocateNO(std::uint64_t count) {
    constexpr auto max=std::numeric_limits<std::uint64_t>::max();
    auto bytes=count>max/sizeof(T)?max:count*sizeof(T);
    if constexpr(Cookie) bytes=bytes>max-8?max:bytes+8;
    auto* memory=reimpl::call<void*>(0x140769c9c,bytes);
    if(!memory) return nullptr;
    T* data;
    if constexpr(Cookie) { auto* header=static_cast<std::uint64_t*>(memory); *header=count; data=reinterpret_cast<T*>(header+1); }
    else data=static_cast<T*>(memory);
    if constexpr(!std::is_same_v<T,std::uint64_t>) for(std::uint64_t i=0;i<count;++i) ConstructNO(data+i);
    return data;
}
// Only the reached planet-row allocation instantiation uses native array-new.
template<> StateNO* AllocateNO<StateNO,false>(std::uint64_t count) {
    constexpr auto max=std::numeric_limits<std::uint64_t>::max();
    const auto bytes=count>max/sizeof(StateNO)?max:count*sizeof(StateNO);
    auto* memory=foundation::Allocate(bytes);
    if(!memory) return nullptr;
    auto* data=static_cast<StateNO*>(memory);
    for(std::uint64_t i=0;i<count;++i) ConstructNO(data+i);
    return data;
}

template<class T,bool Cookie,std::uintptr_t Clear> void ResizeNO(void* object,std::uint32_t requested,std::uint8_t setCount,std::uint8_t copyOld) {
    auto* self=static_cast<VectorNO<T>*>(object);
    if(!requested) {
        if constexpr(Clear==0x14001f910) foundation::free_dynamic_vector_storage(object);
        else reimpl::original<void(*)(void*)>(Clear)(object);
    } else {
        const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(requested)));
        const bool hadStorage=self->Data!=nullptr;
        T* data;
        if(self->CapacityFlags&0x80000000u) data=static_cast<T*>(HeapNO(self->Data,count*sizeof(T)));
        else {
            data=AllocateNO<T,Cookie>(count);
            if(hadStorage) {
                if(copyOld) {
                    auto limit=CapacityNO(self->CapacityFlags);
                    if(static_cast<std::int32_t>(requested)<limit) limit=static_cast<std::int32_t>(requested);
                    for(std::int32_t i=0;i<limit;++i) CopyNO(data+i,self->Data+i);
                }
                if constexpr(Cookie) { if(self->Data) DeleteNO(self->Data); }
                else DeleteNO(self->Data);
            }
        }
        self->Data=data;
        self->CapacityFlags=(self->CapacityFlags&0x80000000u)|(requested&0x7fffffffu);
        if(!hadStorage) self->Count=0;
        else if(self->Count>=static_cast<std::int32_t>(requested)) self->Count=static_cast<std::int32_t>(requested);
    }
    if(setCount) self->Count=CapacityNO(self->CapacityFlags);
}
// 3x4 transform at +0x22c, read by 0x1401739e0.
struct TransformOwnerNO { std::uint8_t Pad[0x22c]; float Previous[12]; };
static_assert(offsetof(TransformOwnerNO,Previous)==0x22c);
}
namespace leaf {
void Resize_Game_Entries_NO(void* self,std::uint32_t count,std::uint8_t setCount,std::uint8_t copyOld) { ResizeNO<GameEntryNO,true,0x14007bf50>(self,count,setCount,copyOld); }
REIMPL_REPLACE(0x14007c070,leaf::Resize_Game_Entries_NO);
void Resize_Qword_Vector_NO(void* self,std::uint32_t count,std::uint8_t setCount,std::uint8_t copyOld) { ResizeNO<std::uint64_t,false,0x14001f910>(self,count,setCount,copyOld); }
REIMPL_REPLACE(0x1401b9d30,leaf::Resize_Qword_Vector_NO);
void Resize_State_Vector_NO(void* self,std::uint32_t count,std::uint8_t setCount,std::uint8_t copyOld) { ResizeNO<StateNO,false,0x14001f910>(self,count,setCount,copyOld); }
REIMPL_REPLACE(0x140303e90,leaf::Resize_State_Vector_NO);
void Resize_Three_String_Vector_NO(void* self,std::uint32_t count,std::uint8_t setCount,std::uint8_t copyOld) { ResizeNO<ThreeStringsNO,true,0x14047dfd0>(self,count,setCount,copyOld); }
REIMPL_REPLACE(0x14047efa0,leaf::Resize_Three_String_Vector_NO);
void* Assign_Pointer_Vector_NO(void* object,const void* source) {
    if(object==source) return object;
    auto* self=static_cast<VectorNO<std::uint64_t>*>(object);
    auto* from=static_cast<const VectorNO<std::uint64_t>*>(source);
    foundation::free_dynamic_vector_storage(object);
    self->CapacityFlags^=(self->CapacityFlags^from->CapacityFlags)&0x7fffffffu;
    self->CapacityFlags=((self->CapacityFlags^from->CapacityFlags)&0x7fffffffu)^from->CapacityFlags;
    const auto count=CapacityNO(self->CapacityFlags);
    if(!count) return object;
    if(!self->Data) {
        if(self->CapacityFlags&0x80000000u) self->Data=static_cast<std::uint64_t*>(HeapNO(nullptr,static_cast<std::uint64_t>(static_cast<std::int64_t>(count))*8));
        else self->Data=AllocateNO<std::uint64_t,false>(static_cast<std::uint64_t>(static_cast<std::int64_t>(count)));
        self->Count=0;
    } else {
        std::uint64_t* data;
        if(self->CapacityFlags&0x80000000u) data=static_cast<std::uint64_t*>(HeapNO(self->Data,static_cast<std::uint64_t>(static_cast<std::int64_t>(count))*8));
        else {
            data=AllocateNO<std::uint64_t,false>(static_cast<std::uint64_t>(static_cast<std::int64_t>(count)));
            auto limit=CapacityNO(self->CapacityFlags); if(count<limit) limit=count;
            for(std::int32_t i=0;i<limit;++i) data[i]=self->Data[i];
            reimpl::call<void>(0x140769c94,self->Data);
        }
        self->Data=data; if(self->Count>=count) self->Count=count;
    }
    self->CapacityFlags=((static_cast<std::uint32_t>(count)^self->CapacityFlags)&0x7fffffffu)^self->CapacityFlags;
    std::int32_t active=from->Count;
    for(std::int32_t i=0;i<active;) { self->Data[i]=from->Data[i]; ++i; active=from->Count; }
    self->Count=active; return object;
}
REIMPL_REPLACE(0x1400ccb90,leaf::Assign_Pointer_Vector_NO);
void* Interpolate_Particle_Transform_NO(void* object,void* result,float blend) {
    using ThreadId=DWORD(WINAPI*)();
    auto* out=static_cast<float*>(result);
    if((*reimpl::at<ThreadId>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<DWORD>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) {
        for(int i=0;i<12;++i) out[i]=(i==0 || i==5 || i==10)?1.0f:0.0f;
    } else {
        // Original scratch: rbp-0x20 to the saved xmm12 at rbp+0x80 (0xa0 bytes).
        alignas(16) std::uint8_t scratch[0xa0];
        float current[12],previous[12],a[4],b[4],q[4],rotation[12];
        auto* sampled=static_cast<float*>(Get_Particle_Transform_NL(object,scratch));
        for(int i=0;i<12;++i) current[i]=sampled[i];
        auto* self=static_cast<TransformOwnerNO*>(object);
        for(int i=0;i<12;++i) previous[i]=self->Previous[i];
        // Shared recovered helper; retain previous/current conversion order.
        auto convert=&Matrix4_To_Quaternion_JF_Entry;
        convert(a,previous); convert(b,current);
        const float ax=previous[3],ay=previous[7],az=previous[11];
        const float bx=current[3],by=current[7],bz=current[11];
        interpolate_animation_quaternion(a,b,blend,q);
        quaternion_animation_matrix(q,rotation);
        out[0]=rotation[0]; out[2]=rotation[2]; out[1]=rotation[1]; out[4]=rotation[4];
        out[3]=(bx-ax)*blend+ax; out[5]=rotation[5]; out[6]=rotation[6]; out[8]=rotation[8];
        out[7]=(by-ay)*blend+ay; out[11]=(bz-az)*blend+az; out[10]=rotation[10]; out[9]=rotation[9];
    }
    return result;
}
REIMPL_REPLACE(0x1401739e0,leaf::Interpolate_Particle_Transform_NO);
}

#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/chunk/chunk_reader.hpp"
#include <d3d9.h>
namespace {
// CD3DEnumeration: Direct3D9 pointer is supplied by Direct3DCreate9 in
// 140176160 via global 140a6e690. Minimum depth/stencil bits are +28/+2c.
struct EnumerationNO { IDirect3D9* D3D; std::uint8_t Pad8[0x20]; std::uint32_t DepthBits,StencilBits; };
static_assert(offsetof(EnumerationNO,D3D)==0 && offsetof(EnumerationNO,DepthBits)==0x28 && offsetof(EnumerationNO,StencilBits)==0x2c);
struct DeviceComboNO { UINT Adapter; D3DDEVTYPE Type; D3DFORMAT AdapterFormat,BackBufferFormat; std::uint8_t Pad10[8]; void* DepthFormats; };
static_assert(offsetof(DeviceComboNO,Adapter)==0 && offsetof(DeviceComboNO,Type)==4 && offsetof(DeviceComboNO,AdapterFormat)==8 && offsetof(DeviceComboNO,BackBufferFormat)==0xc && offsetof(DeviceComboNO,DepthFormats)==0x18);
struct FlareNodeNO { FlareNodeNO* Next; FlareNodeNO* Prev; const char* Key; void* Flare; };
struct BucketNO { FlareNodeNO* First; FlareNodeNO* Last; };
struct FlareMapNO { std::uint8_t Pad0[8]; FlareNodeNO* Head; std::uint64_t Size; BucketNO* Buckets; void* BucketEnd; void* BucketCapacity; std::uint64_t Mask,MaxIndex; };
static_assert(sizeof(FlareNodeNO)==0x20);
static_assert(offsetof(FlareNodeNO,Next)==0 && offsetof(FlareNodeNO,Prev)==8 && offsetof(FlareNodeNO,Key)==0x10 && offsetof(FlareNodeNO,Flare)==0x18);
static_assert(offsetof(FlareMapNO,Head)==8 && offsetof(FlareMapNO,Size)==0x10 && offsetof(FlareMapNO,Buckets)==0x18 && offsetof(FlareMapNO,BucketEnd)==0x20 && offsetof(FlareMapNO,Mask)==0x30 && offsetof(FlareMapNO,MaxIndex)==0x38);
// alLensFlare primary slot 1 = uint32 Release(this), 1401f92c0.
void ReleaseFlareNO(void* object) { using Fn=std::uint32_t(*)(void*); if(object) (*static_cast<Fn**>(object))[1](object); }
void DeleteFlareNodeNO(FlareMapNO* map,FlareNodeNO* node) { ReleaseFlareNO(node->Flare); reimpl::call<void>(0x140769c94,node,std::uint64_t{0x20}); --map->Size; }
// LuaUserVar's reference-fixup member, observed at +18 in 1402491c0.
struct LuaUserNO { void* VTable; std::uint8_t Pad8[0x10]; std::uint64_t Reference; };
static_assert(offsetof(LuaUserNO,Reference)==0x18);
}
namespace leaf {

void Clear_Lens_Flare_Map_NO(void* object) {
    auto* map=static_cast<FlareMapNO*>(object);
    if(!map->Size) return;
    if(map->Size<(map->MaxIndex>>3)) {
        auto* head=map->Head; auto* first=head->Next; if(first==head) return;
        auto* previous=first->Prev; auto* buckets=map->Buckets;
        auto* bucket=&buckets[static_cast<std::uint64_t>(Hash_String_To_Seed_MD_Entry(map,&first->Key))&map->Mask];
        auto* last=bucket->Last; auto* bucketFirst=bucket->First; auto* node=first;
        for(;;) {
            auto* erased=node; node=node->Next; DeleteFlareNodeNO(map,erased);
            if(erased==last) {
                auto* remainder=previous;
                if(bucketFirst==first) { bucket->First=head; remainder=head; }
                bucket->Last=remainder;
                while(node!=head) {
                    bucket=&buckets[static_cast<std::uint64_t>(Hash_String_To_Seed_MD_Entry(map,&node->Key))&map->Mask];
                    last=bucket->Last;
                    for(;;) {
                        erased=node; node=node->Next; DeleteFlareNodeNO(map,erased);
                        if(erased==last) break;
                        if(node==head) { bucket->First=node; previous->Next=node; node->Prev=previous; return; }
                    }
                    bucket->First=head; bucket->Last=head;
                }
                previous->Next=node; node->Prev=previous; return;
            }
            if(node==head) { if(bucketFirst==first) bucket->First=node; previous->Next=node; node->Prev=previous; return; }
        }
    } else {
        auto* head=map->Head; head->Prev->Next=nullptr;
        auto* node=head->Next;
        while(node) {auto* next=node->Next; ReleaseFlareNO(node->Flare); reimpl::call<void>(0x140769c94,node,std::uint64_t{0x20});node=next;}
        map->Head->Next=map->Head; map->Head->Prev=map->Head; map->Size=0;
        auto* begin=reinterpret_cast<FlareNodeNO**>(map->Buckets); auto* end=static_cast<FlareNodeNO**>(map->BucketEnd);
        const auto firstAddress=reinterpret_cast<std::uintptr_t>(begin),lastAddress=reinterpret_cast<std::uintptr_t>(end);
        const auto words=lastAddress<firstAddress?0:(lastAddress-firstAddress+7u)>>3;
        for(std::uintptr_t i=0;i<words;++i) begin[i]=map->Head;
    }
}
REIMPL_REPLACE(0x140483600,leaf::Clear_Lens_Flare_Map_NO);
std::uint32_t Load_Lua_User_Value_NO(void* input,void* script,void** destination,void* context) {
    auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint32_t type=0,mode=0;std::uint64_t saved=0,parent=0;
    auto* value=static_cast<LuaUserNO*>(nullptr); std::uint8_t ok=1;
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0:ok&=static_cast<std::uint8_t>(reader->Read(&mode,4,nullptr));break;
        case 1:ok&=static_cast<std::uint8_t>(reader->Read(&type,4,nullptr));break;
        case 2:
            if(value) {
                // LuaUserVar slot 15: uint32 Load(this,script,reader).
                // ThreadValue 140255f40, LuaScriptWrapper 140258820,
                // GameObjectWrapper 14057c8d0 agree on rdx/r8 and zero-extended EAX.
                using Fn=std::uint32_t(*)(void*,void*,void*);
                ok&=static_cast<std::uint8_t>((*reinterpret_cast<Fn**>(value))[15](value,script,input));
            }
            break;
        case 3:ok&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));break;
        case 4:ok&=static_cast<std::uint8_t>(reader->Read(&parent,8,nullptr));break;
        case 5:value=static_cast<LuaUserNO*>(Create_Registered_Lua_Value_MP(type));if(value) ok&=static_cast<std::uint8_t>(1);break;
        default:break;
        }
        reader->Close_Chunk();
    }
    if(parent && context) foundation::register_saved_identity(parent,reinterpret_cast<std::uint64_t>(context));
    if(mode==2) {
        foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&value->Reference),parent,0,0);
        foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(value));
    } else if(mode!=1) return ok;
    if(*destination) {
        // LuaVar/RefCountClass slot 1, 1401f92c0, uint32(this).
        using Fn=std::uint32_t(*)(void*); (*static_cast<Fn**>(*destination))[1](*destination);*destination=nullptr;
    }
    Add_Unique_Reference_Notification_BV(reinterpret_cast<std::uint64_t>(destination),0x10,saved,0,0);
    return ok;
}
REIMPL_REPLACE(0x1402491c0,leaf::Load_Lua_User_Value_NO);
}

#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/chunk/chunk_writer.hpp"
#include <bit>
#include <cstring>
#include <xmmintrin.h>
namespace {
// SteamPeerLobbyClass cached lobby: id +0, password +30, build +b8,
// player counts +c0/+c4, password-required flag +cc; stride d0.
struct LobbyNO { std::uint64_t Id; std::uint8_t Pad8[0x28]; game_stl::String Password; std::uint8_t Pad50[0x68]; std::uint32_t Build; std::uint8_t PadBC[4]; std::uint32_t Players,Limit; std::uint8_t PadC8[4]; std::uint8_t Protected; std::uint8_t PadCD[3]; };
static_assert(sizeof(LobbyNO)==0xd0);
static_assert(offsetof(LobbyNO,Id)==0 && offsetof(LobbyNO,Password)==0x30 && offsetof(LobbyNO,Build)==0xb8 && offsetof(LobbyNO,Players)==0xc0 && offsetof(LobbyNO,Limit)==0xc4 && offsetof(LobbyNO,Protected)==0xcc);
struct CallResultNO { std::uint8_t Pad0[0x10]; std::uint64_t Handle; void* Owner; void* Callback; };
static_assert(offsetof(CallResultNO,Handle)==0x10 && offsetof(CallResultNO,Owner)==0x18 && offsetof(CallResultNO,Callback)==0x20);
struct LobbyOwnerNO { std::uint8_t Pad0[0x110]; CallResultNO JoinResult; std::uint8_t Pad138[0x11c]; std::int32_t State; std::uint8_t Pad258[0xb8]; LobbyNO* First; LobbyNO* Last; };
static_assert(offsetof(LobbyOwnerNO,JoinResult)==0x110 && offsetof(LobbyOwnerNO,State)==0x254 && offsetof(LobbyOwnerNO,First)==0x310 && offsetof(LobbyOwnerNO,Last)==0x318);
struct SteamContextNO { std::uint8_t Pad[0x20]; void* Matchmaking; };
static_assert(offsetof(SteamContextNO,Matchmaking)==0x20);
struct EvalNodeNO { EvalNodeNO* Next; EvalNodeNO* Prev; std::int32_t Token; std::uint32_t Padding; void* Evaluator; };
struct NamedNodeNO { NamedNodeNO* Next; NamedNodeNO* Prev; std::uint64_t Saved; game_stl::String Name; std::uint8_t Flag; };
struct PerceptionNO { std::uint8_t Pad0[0x40]; EvalNodeNO* Evaluators; std::uint8_t Pad48[0x38]; NamedNodeNO* Names; std::uint32_t NextId; };
static_assert(offsetof(EvalNodeNO,Next)==0 && offsetof(EvalNodeNO,Token)==0x10 && offsetof(EvalNodeNO,Evaluator)==0x18);
static_assert(offsetof(NamedNodeNO,Next)==0 && offsetof(NamedNodeNO,Saved)==0x10 && offsetof(NamedNodeNO,Name)==0x18 && offsetof(NamedNodeNO,Flag)==0x38);
static_assert(offsetof(PerceptionNO,Evaluators)==0x40 && offsetof(PerceptionNO,Names)==0x80 && offsetof(PerceptionNO,NextId)==0x88);
// Light pulses: int lifetime, float position/color/strength, int age, output
// color and direction. Exact fields from 14052aa50 (Ghidra mistakes floats for ints).
struct PulseNO { std::int32_t Lifetime; float X,Y; std::uint8_t PadC[4]; float Color[3]; float Strength; std::int32_t Age; float Output[3]; float Direction[3]; };
static_assert(sizeof(PulseNO)==0x3c);
static_assert(offsetof(PulseNO,Lifetime)==0 && offsetof(PulseNO,X)==4 && offsetof(PulseNO,Y)==8 && offsetof(PulseNO,Color)==0x10 && offsetof(PulseNO,Strength)==0x1c && offsetof(PulseNO,Age)==0x20 && offsetof(PulseNO,Output)==0x24 && offsetof(PulseNO,Direction)==0x30);
struct PulseOwnerNO { std::uint8_t Pad[0x38]; PulseNO** Data; std::int32_t Count; std::uint32_t CapacityFlags; };
static_assert(offsetof(PulseOwnerNO,Data)==0x38 && offsetof(PulseOwnerNO,Count)==0x40 && offsetof(PulseOwnerNO,CapacityFlags)==0x44);
struct ViewPositionNO { std::uint8_t Pad[0x18]; float X,Y; };
static_assert(offsetof(ViewPositionNO,X)==0x18 && offsetof(ViewPositionNO,Y)==0x1c);
struct SceneTypeNO { void* Unused; SceneTypeNO* Base; };
static_assert(offsetof(SceneTypeNO,Base)==8);
}
namespace leaf {
std::uint8_t Join_Cached_Lobby_NO(void* object,std::int64_t id,const void* passwordObject,std::uint32_t* reason) {
    auto* self=static_cast<LobbyOwnerNO*>(object);auto* password=static_cast<const game_stl::WString*>(passwordObject);
    *reason=3; auto* first=self->First;
    const auto count=static_cast<std::uint64_t>(self->Last-first);
    for(std::uint64_t index=0;index<count;++index) {
        auto* lobby=first+index;
        if(static_cast<std::int64_t>(static_cast<std::int32_t>(lobby->Id))!=id) continue;
        if(lobby->Build!=*engine::application::Startup_Field<std::uint32_t>(&engine::application::Startup().XML_Checksum)) {*reason=1;return 0;}
        if(lobby->Players==lobby->Limit) {*reason=2;return 0;}
        bool mismatch=false;
        if(lobby->Protected) {
            game_stl::String narrow;
            auto* text=static_cast<game_stl::String*>(Construct_Utf8_From_Wide_BV(&narrow,password->c_str()));
            mismatch=lobby->Password.Size!=text->Size || std::memcmp(lobby->Password.c_str(),text->c_str(),lobby->Password.Size)!=0;
            if(narrow.Capacity>=16) game_stl::Deallocate_Bytes(narrow.Pointer,narrow.Capacity+1);
        }
        if(mismatch) {*reason=4;return 0;}
        *reason=0;const auto lobbyId=self->First[index].Id;
        if(self->State!=1) return 0;
        using ContextFn=SteamContextNO*(*)(void*);
        auto* context=engine::steam::Context_Call<ContextFn>();
        // ISteamMatchmaking slot 14 JoinLobby(uint64 CSteamID) -> SteamAPICall_t.
        // steam_api64 export SteamAPI_ISteamMatchmaking_JoinLobby 3b4052d0
        // forwards this same slot; the call result is stored as a qword handle.
        using Join=std::uint64_t(*)(void*,std::uint64_t);
        const auto handle=(*static_cast<Join**>(context->Matchmaking))[14](context->Matchmaking,lobbyId);
        if(!handle) return 0;
        using ResultFn=void(*)(void*,std::uint64_t);
        if(self->JoinResult.Handle) engine::steam::Callbacks().Unregister_Result(&self->JoinResult,self->JoinResult.Handle);
        self->JoinResult.Handle=handle;self->JoinResult.Callback=reimpl::at<void>(0x140072bf0);self->JoinResult.Owner=self;
        engine::steam::Callbacks().Register_Result(&self->JoinResult,handle);
        self->State=5;return 1;
    }
    return 0;
}
REIMPL_REPLACE(0x14006d460,leaf::Join_Cached_Lobby_NO);
std::uint32_t AIPerceptionSystemClass_Save_NO(void* object,void* output,std::uint8_t flag) {
    auto* self=static_cast<PerceptionNO*>(object);auto* writer=static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok=ServicedAISystemClass_Save(object,output);
    ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x10001));
    for(auto* node=self->Evaluators->Next;node!=self->Evaluators;node=node->Next) {
        ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x10005));ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(1));
        game_stl::String name;
        // EnumConversionClass<PerceptionTokenType>, slot 5 (1401dc0c0).
        auto* tokens=*reinterpret_cast<game::EnumConversionClass<std::int32_t>**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
        auto* text=tokens->Enum_To_String(&name,node->Token);
        ok&=static_cast<std::uint8_t>(writer->Write_String(text->c_str(),nullptr));
        if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
        ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(2));ok&=static_cast<std::uint8_t>(writer->Write(&node->Evaluator,8,nullptr));
        ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());ok&=static_cast<std::uint8_t>(writer->End_Chunk());
    }
    ok&=static_cast<std::uint8_t>(writer->End_Chunk());
    for(auto* node=self->Evaluators->Next;node!=self->Evaluators;node=node->Next) {
        void* evaluator=node->Evaluator;
        ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x10002));ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x10003));
        // PerceptualEvaluatorClass primary slots 2 (type) and 5 (save).
        // GameObjectType/PlanetType: 14017d070 and 14064f020.
        using GetType=std::uint32_t(*)(void*);using Save=std::uint32_t(*)(void*,void*,std::uint8_t);
        auto type=(*static_cast<GetType**>(evaluator))[2](evaluator);
        ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0));ok&=static_cast<std::uint8_t>(writer->Write(&type,4,nullptr));ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());ok&=static_cast<std::uint8_t>(writer->End_Chunk());
        ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x10004));ok&=static_cast<std::uint8_t>((*static_cast<Save**>(evaluator))[5](evaluator,output,flag));
        ok&=static_cast<std::uint8_t>(writer->End_Chunk());ok&=static_cast<std::uint8_t>(writer->End_Chunk());
    }
    auto next=self->NextId;
    ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x10008));ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(6));ok&=static_cast<std::uint8_t>(writer->Write(&next,4,nullptr));ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());ok&=static_cast<std::uint8_t>(writer->End_Chunk());
    for(auto* node=self->Names->Next;node!=self->Names;node=node->Next) {
        ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x10007));ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(3));ok&=static_cast<std::uint8_t>(writer->Write_String(node->Name.c_str(),nullptr));ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
        ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(4));ok&=static_cast<std::uint8_t>(writer->Write(&node->Saved,8,nullptr));ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
        ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(5));ok&=static_cast<std::uint8_t>(writer->Write(&node->Flag,1,nullptr));ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());ok&=static_cast<std::uint8_t>(writer->End_Chunk());
    }
    return ok;
}
REIMPL_REPLACE(0x1404dfd90,leaf::AIPerceptionSystemClass_Save_NO);
std::uintptr_t Update_Light_Pulses_NO(void* object) {
    auto* self=static_cast<PulseOwnerNO*>(object);void* mode=*engine::modes::Manager_Field<void*,0x38>();
    using Get=void*(*)(void*);
    float viewX=0,viewY=0;
    if(mode) {
        // GameModeClass slot 61: Land/Space 1403b8190, Galactic 14017d070.
        auto* position=static_cast<ViewPositionNO*>((*static_cast<Get**>(mode))[61](mode));
        if(position) {viewX=position->X;viewY=position->Y;}
    }
    const float one=1.0f; // 1407ffaf8
    for(std::int32_t i=0;i<self->Count;) {
        auto* pulse=self->Data[i];const float lifetime=static_cast<float>(pulse->Lifetime),age=static_cast<float>(pulse->Age);
        const float peak=lifetime*0.85f; // 1407ffaa0
        float envelope;
        if(peak>=age) envelope=age/peak;else envelope=one-(age-peak)/(lifetime-peak);
        // COMISS 0,envelope sends unordered to MINSS (which selects envelope).
        float intensity=0.0f>envelope?0.0f:(_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(one),_mm_set_ss(envelope))));
        intensity=intensity*pulse->Strength;
        pulse->Output[1]=intensity*pulse->Color[1];pulse->Output[0]=intensity*pulse->Color[0];pulse->Output[2]=intensity*pulse->Color[2];
        const float scale=one/1500.0f; // divisor at 1408906c8
        float y=scale*(pulse->Y-viewY),x=(pulse->X-viewX)*scale,z=scale*0.0f;
        float length=foundation::Square_Root((y*y+x*x)+z*z);
        if(one>length) z=foundation::Square_Root(one-(y*y+x*x));
        else {const float inverse=one/length;x=x*inverse;y=y*inverse;z=z*inverse;}
        pulse->Age=static_cast<std::int32_t>(static_cast<std::uint32_t>(pulse->Age)+1u);
        pulse->Direction[0]=x;pulse->Direction[1]=y;pulse->Direction[2]=z;
        pulse=self->Data[i];
        if(pulse->Age<pulse->Lifetime) {++i;continue;}
        reimpl::call<void>(0x140769c94,pulse,std::uint64_t{0x3c});
        if(i>=0 && i<self->Count) {
            const auto remaining=static_cast<std::uint32_t>(self->Count)-static_cast<std::uint32_t>(i)-1u;
            if(remaining) {
                if(self->CapacityFlags&0x80000000u) std::memmove(self->Data+i,self->Data+i+1,static_cast<std::size_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(remaining)))*8);
                else if(static_cast<std::int32_t>(remaining)>0) {
                    const auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(i)+1u);
                    if(next<i) {auto src=self->Count-1;auto dst=static_cast<std::int32_t>(static_cast<std::uint32_t>(i)-1u+remaining);for(std::uint32_t n=remaining;n;--n) self->Data[dst--]=self->Data[src--];}
                    else for(std::uint32_t n=0;n<remaining;++n) self->Data[static_cast<std::int64_t>(i)+n]=self->Data[static_cast<std::int64_t>(i)+n+1];
                }
            }
            --self->Count;
        }
    }
    // Scratch region rsp+30..rsp+a0 is 0x70 bytes; helper zeroes 0x6c.
    alignas(16) float coefficients[28];Zero_Object_6c_Entry(coefficients);float ambient[3]={0,0,0};
    for(std::int32_t i=0;i<self->Count;++i) {
        auto* pulse=self->Data[i];Accumulate_SH_Irradiance_CH(coefficients,pulse->Direction,pulse->Output,one);
        pulse=self->Data[i];ambient[0]=ambient[0]+pulse->Output[0]*0.4f;ambient[1]=ambient[1]+pulse->Output[1]*0.4f;ambient[2]=ambient[2]+pulse->Output[2]*0.4f; // 140804578
    }
    if(!mode) return 0;
    // GameModeClass slot 32: scene, Land/Space 1403b81a0, Galactic 1404b2070.
    void* scene=(*static_cast<Get**>(mode))[32](mode);if(!scene) return 0;
    // SceneClass/RtsSceneClass slot 4 = runtime class descriptor,
    // 140267a40/1402733d0; descriptor has its base at +8.
    auto* type=static_cast<SceneTypeNO*>((*static_cast<Get**>(scene))[4](scene));if(!type) return 0;
    while(type!=reinterpret_cast<const SceneTypeNO*>(engine::graphics::Rts_Scene_Descriptor())) {type=type->Base;if(!type)return 0;}
    // Private recovered helper, void source return. Original final EAX is
    // the bits of ambient[2] (1402774e5), retained explicitly after the call.
    reimpl::original<void(*)(void*,const std::uint32_t*,const std::uint32_t*)>(0x1402773e0)(scene,reinterpret_cast<const std::uint32_t*>(coefficients),reinterpret_cast<const std::uint32_t*>(ambient));
    return std::bit_cast<std::uint32_t>(ambient[2]);
}
REIMPL_REPLACE(0x14052aa50,leaf::Update_Light_Pulses_NO);
}
