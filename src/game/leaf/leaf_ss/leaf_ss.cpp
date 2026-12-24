#include "game/leaf/leaf_ad/leaf_api_ad.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"

#include "game/leaf/leaf_az/leaf_api_az.hpp"
#include "game/players/color_lookup.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include <xmmintrin.h>
#include "game/camera/motion_runtime.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/ui/control_notification.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/name_references.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/text/text_texture.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/foundation/processor_power.hpp"
#include "game/render/primitive_effects.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/primitive_topology.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/core/debug.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
using U64 = std::uint64_t;
// Original record names unknown: exact element widths and fields from the copy loops.
struct Pair32_SS { std::uint32_t Words[2]; };
struct Record20_SS { std::uint32_t Words[5]; };
struct Record52_SS { std::uint32_t Words[13]; };
struct Record16_SS { U64 Key; std::uint32_t Value; std::uint8_t Flag; std::uint8_t Padding[3]; };
static_assert(sizeof(Pair32_SS)==8 && sizeof(Record20_SS)==20 && sizeof(Record52_SS)==52);
static_assert(sizeof(Record16_SS)==16);
static_assert(offsetof(Record16_SS,Key)==0);
static_assert(offsetof(Record16_SS,Value)==8);
static_assert(offsetof(Record16_SS,Flag)==12);
struct RefPair_SS { void* First; void* Second; };
static_assert(sizeof(RefPair_SS)==16);
static_assert(offsetof(RefPair_SS,First)==0);
static_assert(offsetof(RefPair_SS,Second)==8);
struct NameRecord40_SS { std::uint32_t Key; std::uint32_t Padding; std::uint8_t NameRef[32]; };
static_assert(sizeof(NameRecord40_SS)==40);
static_assert(offsetof(NameRecord40_SS,Key)==0);
static_assert(offsetof(NameRecord40_SS,NameRef)==8);
U64 Grow_SS(U64 capacity,U64 count,U64 maximum,bool saturate) {
    if(capacity>maximum-(capacity>>1)) {
        if(saturate) return maximum;
        leaf::Throw_Bad_Array_New_Length_Entry();
    }
    const U64 grown=capacity+(capacity>>1);
    const U64 result=count>grown?count:grown;
    if(result>maximum) leaf::Throw_Bad_Array_New_Length_Entry();
    return result;
}
template<class T> T* Allocate_SS(U64 count) {
    return static_cast<T*>(game_stl::Allocate_Bytes(count*sizeof(T)));
}
void Copy16_SS(Record16_SS* out,const Record16_SS* in) {
    out->Key=0; out->Value=0; out->Flag=0;
    out->Key=in->Key; out->Value=in->Value; out->Flag=in->Flag;
}
// Signature from call site: smart-pointer retain/release calls below define only RCX;
// slot 0 at 0x1402498a7/0x1402498b9, slot 1 at 0x14024992c/0x14024993a.
void Ref_SS(void* object,std::size_t slot) {
    if(object) (*static_cast<void(***)(void*)>(object))[slot](object);
}
}
namespace leaf {
void* Delete_Adjusted_Scene_SS(void* self,std::uint32_t flags) {
    return Delete_Scene_SH(static_cast<std::uint8_t*>(self)-0x10,flags);
}
REIMPL_REPLACE(0x14019a2fc,leaf::Delete_Adjusted_Scene_SS);

void* Insert_Qword_Reallocate_SS(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<U64>*>(self);
    auto* pos=static_cast<U64*>(position);
    const auto index=pos-v->First; const U64 size=v->size();
    if(size==0x1fffffffffffffff) Throw_Container_Length_RX();
    const U64 cap=Grow_SS(v->capacity(),size+1,0x1fffffffffffffff,true);
    auto* data=static_cast<U64*>(Allocate_Count_Qwords_IY(self,cap));
    auto* inserted=data+index; *inserted=*static_cast<const U64*>(value);
    auto* out=data;
    for(auto* in=v->First;in!=pos;++in,++out) *out=*in;
    out=inserted+1;
    for(auto* in=pos;in!=v->Last;++in,++out) *out=*in;
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*8);
    v->First=data; v->Last=data+size+1; v->End=data+cap;
    return inserted;
}
REIMPL_REPLACE(0x14016bfb0,leaf::Insert_Qword_Reallocate_SS);

void* Insert_Pair32_Reallocate_SS(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Pair32_SS>*>(self);
    auto* pos=static_cast<Pair32_SS*>(position); const auto index=pos-v->First; const U64 size=v->size();
    if(size==0x1fffffffffffffff) Throw_Container_Length_RX();
    const U64 cap=Grow_SS(v->capacity(),size+1,0x1fffffffffffffff,false);
    auto* data=Allocate_SS<Pair32_SS>(cap); auto* inserted=data+index;
    auto copy=[](Pair32_SS* d,const Pair32_SS* s){d->Words[0]=s->Words[0];d->Words[1]=s->Words[1];};
    copy(inserted,static_cast<const Pair32_SS*>(value));
    auto* out=data; for(auto* in=v->First;in!=pos;++in,++out) copy(out,in);
    out=inserted+1; for(auto* in=pos;in!=v->Last;++in,++out) copy(out,in);
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*8);
    v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x14050c710,leaf::Insert_Pair32_Reallocate_SS);

void* Insert_Record20_Reallocate_SS(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Record20_SS>*>(self);
    auto* pos=static_cast<Record20_SS*>(position); const auto index=pos-v->First; const U64 size=v->size();
    if(size==0xccccccccccccccc) Throw_Container_Length_RX();
    const U64 cap=Grow_SS(v->capacity(),size+1,0xccccccccccccccc,false);
    auto* data=Allocate_SS<Record20_SS>(cap); auto* inserted=data+index;
    const auto* src=static_cast<const Record20_SS*>(value);
    const auto a=src->Words[1],b=src->Words[2],c=src->Words[3];
    inserted->Words[0]=src->Words[0]; inserted->Words[1]=a; inserted->Words[2]=b; inserted->Words[3]=c; inserted->Words[4]=src->Words[4];
    std::memmove(data,v->First,static_cast<std::size_t>(pos-v->First)*20);
    if(pos!=v->Last) std::memmove(inserted+1,pos,static_cast<std::size_t>(v->Last-pos)*20);
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*20);
    v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x14027d820,leaf::Insert_Record20_Reallocate_SS);

void* Insert_Record16_Reallocate_SS(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Record16_SS>*>(self);
    auto* pos=static_cast<Record16_SS*>(position); const auto index=pos-v->First; const U64 size=v->size();
    if(size==0xfffffffffffffff) Throw_Container_Length_RX();
    const U64 cap=Grow_SS(v->capacity(),size+1,0xfffffffffffffff,true);
    auto* data=static_cast<Record16_SS*>(Allocate_Count_Records_16_IY(self,cap)); auto* inserted=data+index;
    Copy16_SS(inserted,static_cast<const Record16_SS*>(value));
    auto* out=data; for(auto* in=v->First;in!=pos;++in,++out) Copy16_SS(out,in);
    out=inserted+1; for(auto* in=pos;in!=v->Last;++in,++out) Copy16_SS(out,in);
    Reset_Vector_Records16_JN(self,data,size+1,cap); return inserted;
}
REIMPL_REPLACE(0x140619fb0,leaf::Insert_Record16_Reallocate_SS);

void Resize_RefPair_Reallocate_SS(void* self,U64 count) {
    auto* v=static_cast<game_stl::Vector<RefPair_SS>*>(self);
    if(count>0xfffffffffffffff) Throw_Container_Length_RX();
    const U64 size=v->size(),cap=Grow_SS(v->capacity(),count,0xfffffffffffffff,false);
    auto* data=Allocate_SS<RefPair_SS>(cap);
    for(U64 i=size;i!=count;++i) { data[i].First=nullptr;data[i].Second=nullptr; }
    auto* out=data;
    for(auto* in=v->First;in!=v->Last;++in,++out) {
        out->First=in->First; Ref_SS(out->First,0);
        out->Second=in->Second; Ref_SS(out->Second,0);
    }
    if(v->First) {
        for(auto* in=v->First;in!=v->Last;++in) {Ref_SS(in->Second,1);Ref_SS(in->First,1);}
        game_stl::Deallocate_Bytes(v->First,v->capacity()*16);
    }
    v->First=data;v->Last=data+count;v->End=data+cap;
}
REIMPL_REPLACE(0x1402496e0,leaf::Resize_RefPair_Reallocate_SS);

void* Insert_Record52_Reallocate_SS(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Record52_SS>*>(self);
    auto* pos=static_cast<Record52_SS*>(position); const auto index=pos-v->First; const U64 size=v->size();
    if(size==0x4ec4ec4ec4ec4ec) Throw_Container_Length_RX();
    const U64 cap=Grow_SS(v->capacity(),size+1,0x4ec4ec4ec4ec4ec,true);
    auto* data=static_cast<Record52_SS*>(statics::Allocate<0x34>(self,cap));auto* inserted=data+index;
    for(std::size_t i=0;i<13;++i) inserted->Words[i]=static_cast<const Record52_SS*>(value)->Words[i];
    if(pos==v->Last) Move_Records_34_JM(v->First,v->Last,data);
    else {
        using Copy=void*(*)(std::uintptr_t,void*,void*,void*);
        reimpl::original<Copy>(0x140550e20)(reinterpret_cast<std::uintptr_t>(self),v->First,pos,data);
        reimpl::original<Copy>(0x140550e20)(reinterpret_cast<std::uintptr_t>(self),pos,v->Last,inserted+1);
    }
    statics::Change_Vector_Array<0x34>(static_cast<std::uint8_t**>(self),reinterpret_cast<std::uint8_t*>(data),size+1,cap);return inserted;
}
REIMPL_REPLACE(0x14054df80,leaf::Insert_Record52_Reallocate_SS);

void* Insert_NameRecord40_Reallocate_SS(void* self,void* position,const void* value) {
    return foundation::Insert_Name_Reference_Record(self,position,value,false);
}
REIMPL_REPLACE(0x1405143e0,leaf::Insert_NameRecord40_Reallocate_SS);
}
namespace {
#define SS_FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// Script record fields established by default construction in 140241bb0.
struct ScriptRecord64_SS {
    U64 Owner,Zero08; game_stl::String Name; std::uint32_t Kind;
    std::uint8_t Flag,Padding35[3]; U64 Tail;
};
SS_FIELD(ScriptRecord64_SS,Owner,0);SS_FIELD(ScriptRecord64_SS,Zero08,8);SS_FIELD(ScriptRecord64_SS,Name,0x10);
SS_FIELD(ScriptRecord64_SS,Kind,0x30);SS_FIELD(ScriptRecord64_SS,Flag,0x34);SS_FIELD(ScriptRecord64_SS,Tail,0x38);
static_assert(sizeof(ScriptRecord64_SS)==0x40);
struct LuaRecord80_SS { U64 Zero[5];std::uint32_t Kind;std::uint8_t Padding2c[12];std::uint8_t Flag;std::uint8_t Padding39[7];U64 Tail;std::uint8_t Padding48[8]; };
SS_FIELD(LuaRecord80_SS,Zero,0);SS_FIELD(LuaRecord80_SS,Kind,0x28);SS_FIELD(LuaRecord80_SS,Flag,0x38);SS_FIELD(LuaRecord80_SS,Tail,0x40);static_assert(sizeof(LuaRecord80_SS)==0x50);
struct NameString48_SS { std::uint8_t Reference[16];game_stl::String Name; };
SS_FIELD(NameString48_SS,Reference,0);SS_FIELD(NameString48_SS,Name,0x10);static_assert(sizeof(NameString48_SS)==0x30);
// Thread worker: flags and packet-budget owner from 1402060b0.
struct PacketThread_SS {std::uint8_t Pad00[8];volatile std::uint8_t Running;std::uint8_t Finished;std::uint8_t Pad0a[0xd6];void* Budget;};
SS_FIELD(PacketThread_SS,Running,8);SS_FIELD(PacketThread_SS,Finished,9);SS_FIELD(PacketThread_SS,Budget,0xe0);
// Broadcaster player entry and mutex, verified by the search stride and comparisons.
struct PlayerEntry_SS {game_stl::WString Name;std::uint8_t Pad20[0xa6];std::uint8_t Active;std::uint8_t Padc7[0x111];};
SS_FIELD(PlayerEntry_SS,Name,0);SS_FIELD(PlayerEntry_SS,Active,0xc6);static_assert(sizeof(PlayerEntry_SS)==0x1d8);
struct Mutex_SS {HANDLE Handle;const char* Owner;};SS_FIELD(Mutex_SS,Handle,0);SS_FIELD(Mutex_SS,Owner,8);
struct Broadcaster_SS {std::uint8_t Pad00[0xd0];PlayerEntry_SS* Players;std::int32_t Count;std::uint8_t Paddc[0x54];Mutex_SS Mutex;};
SS_FIELD(Broadcaster_SS,Players,0xd0);SS_FIELD(Broadcaster_SS,Count,0xd8);SS_FIELD(Broadcaster_SS,Mutex,0x130);
// Native D3DX effect descriptor layouts. The parameter local has 0x38 bytes, the
// annotation local 0x40 bytes, and the effect local 0x18 bytes in 1401aef10.
struct EffectDesc_SS {const char* Creator;std::uint32_t Parameters,Techniques,Functions;};
struct ParameterDesc_SS {const char* Name;const char* Semantic;std::uint32_t Class,Type,Rows,Columns,Elements,Annotations,Members,Flags,Bytes;};
SS_FIELD(EffectDesc_SS,Parameters,8);SS_FIELD(ParameterDesc_SS,Name,0);SS_FIELD(ParameterDesc_SS,Semantic,8);SS_FIELD(ParameterDesc_SS,Annotations,0x24);
static_assert(sizeof(EffectDesc_SS)==0x18 && sizeof(ParameterDesc_SS)==0x38);
struct Effect_SS {std::uint8_t Pad00[0x48];game_stl::String Name;void* Native;};SS_FIELD(Effect_SS,Name,0x48);SS_FIELD(Effect_SS,Native,0x68);
template<class F> F Slot_SS(void* o,std::size_t slot) {return reinterpret_cast<F>((*static_cast<void***>(o))[slot]);}
}
namespace leaf {
void Resize_ScriptRecord64_Reallocate_SS(void* self,U64 count) {
    auto* v=static_cast<game_stl::Vector<ScriptRecord64_SS>*>(self);
    if(count>0x3ffffffffffffff) Throw_Container_Length_RX();
    const U64 size=v->size(),cap=Grow_SS(v->capacity(),count,0x3ffffffffffffff,true);
    auto* data=Allocate_SS<ScriptRecord64_SS>(cap);
    for(U64 i=size;i!=count;++i) {auto& r=data[i];r.Owner=0;r.Zero08=0;r.Name.Pointer=nullptr;r.Name.Size=0;r.Name.Capacity=15;r.Name.Buffer[0]=0;r.Kind=0;r.Flag=0;r.Tail=0;}
    try{Copy_Script_Record_Range_OE(self,v->First,v->Last,data);}
    catch(...){for(auto* p=data+size;p!=data+count;++p)Destroy_Lua_Record_RI(p);game_stl::Deallocate_Bytes(data,cap*64);throw;}
    if(v->First) {
        for(auto* p=v->First,*last=v->Last;p!=last;++p) Destroy_Lua_Record_RI(p);
        game_stl::Deallocate_Bytes(v->First,v->capacity()*64);
    }
    v->First=data;v->Last=data+count;v->End=data+cap;
}
REIMPL_REPLACE(0x140241bb0,leaf::Resize_ScriptRecord64_Reallocate_SS);
void Resize_LuaRecord80_Reallocate_SS(void* self,U64 count) {
    auto* v=static_cast<game_stl::Vector<LuaRecord80_SS>*>(self);
    if(count>0x333333333333333) Throw_Container_Length_RX();
    const U64 size=v->size(),cap=Grow_SS(v->capacity(),count,0x333333333333333,false);
    auto* data=Allocate_SS<LuaRecord80_SS>(cap);
    for(U64 i=size;i!=count;++i) {auto& r=data[i];for(auto& z:r.Zero)z=0;r.Kind=0;r.Flag=1;r.Tail=0;}
    Destroy_Lua_Record_Range_MC(data+count,data+count);
    Copy_Lua_Record_Range_NT(self,v->First,v->Last,data);
    if(v->First) {Destroy_Lua_Record_Range_MC(v->First,v->Last);game_stl::Deallocate_Bytes(v->First,v->capacity()*80);}
    v->First=data;v->Last=data+count;v->End=data+cap;
}
REIMPL_REPLACE(0x1406be530,leaf::Resize_LuaRecord80_Reallocate_SS);
void* Insert_NameString48_Reallocate_SS(void* self,void* position,void* value) {
    auto* v=static_cast<game_stl::Vector<NameString48_SS>*>(self);auto* pos=static_cast<NameString48_SS*>(position);const auto index=pos-v->First;const U64 size=v->size();
    if(size==0x555555555555555) Throw_Container_Length_RX();
    const U64 cap=Grow_SS(v->capacity(),size+1,0x555555555555555,false);
    auto* data=Allocate_SS<NameString48_SS>(cap);auto* inserted=data+index;auto* src=static_cast<NameString48_SS*>(value);
    U64 constructed=0;
    try {
        for(U64 i=0;i<size+1;++i){
            auto* source=i==static_cast<U64>(index)?src:v->First+(i<static_cast<U64>(index)?i:i-1);
            auto* target=data+i;
            Copy_Registered_String_QE(target,source);
            try {Copy_String_Construct(&target->Name,&source->Name);}
            catch(...) {foundation::Destroy_Name_Reference(target);throw;}
            ++constructed;
        }
    } catch(...) {
        while(constructed)Destroy_String_Member_QE(data+--constructed);
        game_stl::Deallocate_Bytes(data,cap*48);throw;
    }
    // Commit consumes only the inserted source text; every staged reference is registered at its final address.
    game_stl::Tidy(&src->Name);
    if(v->First) {for(auto* p=v->First;p!=v->Last;++p) Destroy_String_Member_QE(p);game_stl::Deallocate_Bytes(v->First,v->capacity()*48);}
    v->First=data;v->Last=data+size+1;v->End=data+cap;return inserted;
}
REIMPL_REPLACE(0x1405148d0,leaf::Insert_NameString48_Reallocate_SS);



void Initialize_Processor_Power_SS() {foundation::Initialize_Processor_Power();}

bool Broadcaster_Player_Active_By_Name_SS(void* self,const void* name) {
    auto* b=static_cast<Broadcaster_SS*>(self);auto* key=static_cast<const game_stl::WString*>(name);auto* mutex=&b->Mutex;
    const auto wait=(*reimpl::at<DWORD(WINAPI*)(HANDLE,DWORD)>(reimpl::Import::KERNEL32_WaitForSingleObject))(mutex->Handle,10000);
    if(wait==0) mutex->Owner=reimpl::at<const char>(0x14085ec20);
    else Debug_Printf("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012","BroadcasterClass::Get_Player_By_Name",mutex->Owner?mutex->Owner:"Unknown");
    auto* entries=b->Players;PlayerEntry_SS* match=nullptr;
    for(std::int32_t i=0;i<b->Count;++i) {
        auto* e=entries+i;
        if(e->Name.Size!=key->Size) continue;
        U64 j=0;for(;j<key->Size;++j) if(e->Name.c_str()[j]!=key->c_str()[j]) break;
        if(j==key->Size) {match=e;break;}
    }
    const char* owner=mutex->Owner;mutex->Owner=nullptr;
    if(!(*reimpl::at<BOOL(WINAPI*)(HANDLE)>(reimpl::Import::KERNEL32_ReleaseMutex))(mutex->Handle)) {
        const auto error=(*reimpl::at<DWORD(WINAPI*)()>(reimpl::Import::KERNEL32_GetLastError))();
        Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",error,"RunDebugBuild",owner);
    }
    return match&&match->Active!=0;
}
REIMPL_REPLACE(0x1403360b0,leaf::Broadcaster_Player_Active_By_Name_SS);

void Dump_Effect_Parameters_SS(void* self) {
    auto* e=static_cast<Effect_SS*>(self);if(!e->Native) return;
    Debug_Printf("Dump_Params for effect: %s\012",e->Name.c_str());
    EffectDesc_SS desc;
    // ID3DXBaseEffect slots 3 GetDesc, 4 GetParameterDesc, 8 GetParameter, 18 GetAnnotation.
    Slot_SS<std::int32_t(*)(void*,EffectDesc_SS*)>(e->Native,3)(e->Native,&desc);
    for(std::uint32_t i=0;i<desc.Parameters;++i) {
        void* handle=Slot_SS<void*(*)(void*,void*,std::uint32_t)>(e->Native,8)(e->Native,nullptr,i);
        ParameterDesc_SS param;
        Slot_SS<std::int32_t(*)(void*,void*,ParameterDesc_SS*)>(e->Native,4)(e->Native,handle,&param);
        Debug_Printf("Parameter %d: %s, semantic = %s, handle = 0x%p\012",i,param.Name,param.Semantic,handle);
        for(std::uint32_t j=0;j<param.Annotations;++j) {
            void* annotation=Slot_SS<void*(*)(void*,void*,std::uint32_t)>(e->Native,18)(e->Native,handle,j);
            struct AnnotationLocal {ParameterDesc_SS Desc;std::uint8_t Tail[8];} local;
            Slot_SS<std::int32_t(*)(void*,void*,ParameterDesc_SS*)>(e->Native,4)(e->Native,annotation,&local.Desc);
            Debug_Printf("  annotation %d: %s\012",j,local.Desc.Name);
        }
    }
}
REIMPL_REPLACE(0x1401aef10,leaf::Dump_Effect_Parameters_SS);
}
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/statics/tiny_templates.hpp"
namespace {
struct SignalStatus_SS {std::uint8_t Pad00[0x10];std::uint8_t Canceled,Complete;std::uint8_t Pad12[6];void* Reference;void* Wrapper;};
SS_FIELD(SignalStatus_SS,Canceled,0x10);SS_FIELD(SignalStatus_SS,Complete,0x11);SS_FIELD(SignalStatus_SS,Reference,0x18);SS_FIELD(SignalStatus_SS,Wrapper,0x20);
struct ObjectType_SS {std::uint8_t Pad00[0xf8];game_stl::String Name;};SS_FIELD(ObjectType_SS,Name,0xf8);
struct ObjectWithType_SS {std::uint8_t Pad00[0x298];ObjectType_SS* Type;};SS_FIELD(ObjectWithType_SS,Type,0x298);
struct MeshSampler_SS {void* Vtable;std::uint8_t Pad08[0xe8];void** Mesh;};SS_FIELD(MeshSampler_SS,Vtable,0);SS_FIELD(MeshSampler_SS,Mesh,0xf0);
struct Matrix34_SS {float Row[3][4];};SS_FIELD(Matrix34_SS,Row,0);
struct PlayerDialog_SS {std::uint8_t Pad00[0x70];std::uint8_t Key[0x20];std::int32_t ColorIndex;std::uint8_t Pad94[0x24];std::int32_t State;};
SS_FIELD(PlayerDialog_SS,Key,0x70);SS_FIELD(PlayerDialog_SS,ColorIndex,0x90);SS_FIELD(PlayerDialog_SS,State,0xb8);
struct Bandwidth_SS {std::uint8_t Key[8];std::uint32_t LastActive,IncomingBytes,OutgoingBytes;std::int32_t IncomingRate,OutgoingRate,PeakIncoming,PeakOutgoing;std::uint32_t Tail;};
SS_FIELD(Bandwidth_SS,LastActive,8);SS_FIELD(Bandwidth_SS,IncomingBytes,0xc);SS_FIELD(Bandwidth_SS,OutgoingBytes,0x10);SS_FIELD(Bandwidth_SS,IncomingRate,0x14);SS_FIELD(Bandwidth_SS,OutgoingRate,0x18);SS_FIELD(Bandwidth_SS,PeakIncoming,0x1c);SS_FIELD(Bandwidth_SS,PeakOutgoing,0x20);static_assert(sizeof(Bandwidth_SS)==0x28);
struct BandwidthTable_SS {void* Vtable;Bandwidth_SS* Items;std::int32_t Count;std::uint32_t Capacity;};SS_FIELD(BandwidthTable_SS,Items,8);SS_FIELD(BandwidthTable_SS,Count,0x10);
struct SelectionManager_SS {std::uint8_t Pad00[0x90];void* Camera;};SS_FIELD(SelectionManager_SS,Camera,0x90);
struct SelectedObject_SS {std::uint8_t Pad00[0x78];float Position[3];std::uint8_t Pad84[0x31c];std::uint8_t Flags;};SS_FIELD(SelectedObject_SS,Position,0x78);SS_FIELD(SelectedObject_SS,Flags,0x3a0);
struct ComponentBounds_SS {std::uint8_t Pad00[8];float Position[3];float Width,Height;};SS_FIELD(ComponentBounds_SS,Position,8);SS_FIELD(ComponentBounds_SS,Width,0x14);SS_FIELD(ComponentBounds_SS,Height,0x18);
struct SelectionView_SS {std::uint8_t Pad00[0xfc0];void* Camera;std::uint8_t Padfc8[0x40];float ScaleX,ScaleY;std::uint8_t Pad1010[0x10c8];void* Component;float OffsetX,OffsetY;std::uint8_t Pad20e8[0xb8];void* Selected;};
SS_FIELD(SelectionView_SS,Camera,0xfc0);SS_FIELD(SelectionView_SS,ScaleX,0x1008);SS_FIELD(SelectionView_SS,ScaleY,0x100c);SS_FIELD(SelectionView_SS,Component,0x20d8);SS_FIELD(SelectionView_SS,OffsetX,0x20e0);SS_FIELD(SelectionView_SS,OffsetY,0x20e4);SS_FIELD(SelectionView_SS,Selected,0x21a0);
struct LookupService_SS {void* Vtable;std::uint8_t Pad08[8];void* Resolver;};SS_FIELD(LookupService_SS,Resolver,0x10);
struct TypeCache_SS {std::uint8_t Pad00[0x10];LookupService_SS* Service;std::uint8_t Pad18[0x90];game_stl::Vector<U64> Categories[5];};SS_FIELD(TypeCache_SS,Service,0x10);SS_FIELD(TypeCache_SS,Categories,0xa8);
}
namespace leaf {
void Extract_Path_Basename_SS(void*,const void* path,void* output) {
    auto* text=static_cast<const game_stl::String*>(path);if(!text->Size) return;
    game_stl::String copy;Copy_String_Construct(&copy,text);
    char* chars=copy.Capacity>=16?copy.Pointer:copy.Buffer;
    if(chars[copy.Size-1]=='\\'||chars[copy.Size-1]=='/') chars[--copy.Size]=0;
    U64 index=UINT64_MAX;
    for(U64 i=copy.Size;i>0;--i) if(chars[i-1]=='\\') {index=i-1;break;}
    if(index==UINT64_MAX) for(U64 i=copy.Size;i>0;--i) if(chars[i-1]=='/') {index=i-1;break;}
    if(index!=UINT64_MAX) {
        game_stl::String result;const U64 offset=index+1;
        if(offset>text->Size) reimpl::original<void(*)()>(0x1400501e0)();
        game_stl::Construct_Empty(&result);
        const U64 size=text->Size-offset;
        if(size<16) {result.Size=size;std::memmove(result.Buffer,text->c_str()+offset,static_cast<std::size_t>(size));result.Buffer[size]=0;}
        else {
            if(size>INT64_MAX) leaf::Throw_Vector_Too_Long_RW();
            U64 cap=size|15;if(cap>INT64_MAX) cap=INT64_MAX;else if(cap<22) cap=22;
            char* data=static_cast<char*>(game_stl::Allocate_Bytes(cap+1));
            result.Size=size;result.Capacity=cap;std::memmove(data,text->c_str()+offset,static_cast<std::size_t>(size));data[size]=0;result.Pointer=data;
        }
        Move_Assign_String_KX_Entry(output,&result);game_stl::Tidy(&result);
    }
    game_stl::Tidy(&copy);
}
REIMPL_REPLACE(0x140078b40,leaf::Extract_Path_Basename_SS);

void FreeStore_Receive_Movement_Signal_SS(void* self,void*,std::uint32_t signal) {
    auto* s=static_cast<SignalStatus_SS*>(self);
    switch(signal) {
    case 10:case 18:s->Complete=1;break;
    case 11: {
        s->Canceled=1;
        auto* object=reinterpret_cast<ObjectWithType_SS*>(tiny::Get_Qword_Field<0x60>(s->Wrapper));
        Debug_Printf("FreeStoreMovementBlockStatus::Receive_Signal -- Object Move Canceled.  Unable to path to %s.",object->Type->Name.c_str());break;
    }
    case 16:case 27:
        s->Canceled=1;
        // Signature from call site 0x14071fecf: RCX is the smart member, slot 1,
        // all remaining integer registers are volatile from the prior call.
        if(s->Reference) {Slot_SS<void(*)(void*)>(s->Reference,1)(s->Reference);s->Reference=nullptr;}
        break;
    case 17:s->Canceled=0;s->Complete=0;break;
    default:break;
    }
}
REIMPL_REPLACE(0x14071fe60,leaf::FreeStore_Receive_Movement_Signal_SS);

void* Sample_Mesh_World_Position_SS(void* self,float* position,float* normal,std::uint8_t alternate) {
    auto* s=static_cast<MeshSampler_SS*>(self);
    float point[3],direction[3];
    Sample_Optional_Mesh_Triangle_SG(*s->Mesh,point,normal?direction:nullptr,alternate);
    // Signature from call site 0x14014ce4b/0x14014cef3/0x14014cf81:
    // RCX=self, matrix pointer read from RAX, slot 12. RCX is explicitly
    // restored at 0x14014cefc before the second matrix call.
    auto* matrix=Slot_SS<Matrix34_SS*(*)(void*)>(self,12)(self);
    for(std::size_t i=0;i<3;++i) position[i]=(point[1]*matrix->Row[i][1]+point[0]*matrix->Row[i][0])+(point[2]*matrix->Row[i][2]+matrix->Row[i][3]);
    if(normal) {
        matrix=Slot_SS<Matrix34_SS*(*)(void*)>(self,12)(self);
        for(std::size_t i=0;i<3;++i) normal[i]=(direction[1]*matrix->Row[i][1]+direction[0]*matrix->Row[i][0])+direction[2]*matrix->Row[i][2];
    }
    return matrix;
}
REIMPL_REPLACE(0x14014ce10,leaf::Sample_Mesh_World_Position_SS);

void Refresh_Player_List_Dialog_SS(void* self) {
    auto* d=static_cast<PlayerDialog_SS*>(self);float color[4];
    auto* source=static_cast<float*>(players::Lookup_Color(d->ColorIndex));
    Copy_Float4(color,source);
    game_stl::String name;game_stl::Construct_Empty(&name);name.Size=15;
    std::memcpy(name.Buffer,"IDC_PLAYER_LIST",15);name.Buffer[15]=0;
    const auto hash=Hash_Six_Byte_Key_RY(d->Key);
    engine::ui::Remove_Named_Listbox_Row(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a116b0),reinterpret_cast<const std::string*>(&name),hash,1);
    game_stl::Tidy(&name);
    if(d->State==0) {
        game_stl::Construct_Empty(&name);name.Size=15;std::memcpy(name.Buffer,"IDC_PLAYER_LIST",15);name.Buffer[15]=0;
        Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a116b0),reinterpret_cast<const std::string*>(&name),self,Hash_Six_Byte_Key_RY(d->Key),color,color,0,0,1,0);
        game_stl::Tidy(&name);
    }
    tiny::Do_Nothing();
}
REIMPL_REPLACE(0x1400b3950,leaf::Refresh_Player_List_Dialog_SS);

void Dispatch_Contained_GUI_Index_SS(void* context,void* object,void* type,std::int32_t index) {
    if (!object) return;
    foundation::OwnedTrivialVector<void*> members;
    Append_Contained_Objects_CF(object,members.Storage(),0);
    for (int i=0; i<members.Count(); ++i) {
        auto* unit = members[i];
        if (unit && Tail_To_1403973b0_If_Nonnull(context,unit)==type)
            Dispatch_GUI_Index_AD(unit,index);
    }
}
REIMPL_REPLACE(0x1403e0eb0,leaf::Dispatch_Contained_GUI_Index_SS);



void Update_Selection_Component_Position_SS(void* self,const float* requested) {
    auto* view=static_cast<SelectionView_SS*>(self);if(!view->Component) return;
    float screen[2]={0,0};auto* manager=*engine::modes::Manager_Field<SelectionManager_SS*,0x38>();void* projection=manager->Camera;
    auto* object=reinterpret_cast<SelectedObject_SS*>(leaf_c::Root_Slot(reinterpret_cast<leaf_c::ParentSlotNode*>(view->Component),0));
    if(!object||(object->Flags&2)) {
        if(view->Component) {BaseComponent_Destroy_SF(view->Component);game_stl::Game_Delete(view->Component,200);}
        view->Component=nullptr;view->Selected=nullptr;return;
    }
    float world[3]={object->Position[0],object->Position[1],object->Position[2]};
    Project_World_Point_BW(projection,world,&screen[0],&screen[1],nullptr);
    screen[0]*=view->ScaleX;screen[1]*=view->ScaleY;
    if(requested) {view->OffsetY=requested[1]-screen[1];view->OffsetX=requested[0]-screen[0];screen[0]=requested[0];screen[1]=requested[1];}
    else {screen[0]+=view->OffsetX;screen[1]+=view->OffsetY;}
    struct RayLocal {float Value[3];std::uint8_t Pad[4];} origin,direction;
    Camera_Pixel_Ray_RY(view->Camera,static_cast<std::int32_t>(screen[0]),static_cast<std::int32_t>(screen[1]),origin.Value,direction.Value);
    // Signature from call site 0x1402fd0d3/0x1402fd1d1: RCX is component,
    // slot 76, RAX used as the bounds pointer. Other registers are volatile.
    auto* bounds=Slot_SS<ComponentBounds_SS*(*)(void*)>(view->Component,76)(view->Component);
    origin.Value[2]=0;
    origin.Value[0]+=8192.0f/view->ScaleX+bounds->Width/2.0f;
    origin.Value[1]-=(6144.0f/view->ScaleY)*3.0f+bounds->Height/2.0f;
    Snap_Position_To_Cell_CO(self,origin.Value,bounds->Width,bounds->Height);
    Project_World_Point_BW(view->Camera,origin.Value,&screen[0],&screen[1],nullptr);
    screen[0]*=view->ScaleX;screen[1]*=view->ScaleY;
    Set_Component_Position_OQ(view->Component,screen,nullptr,1);
    if(requested) {bounds=Slot_SS<ComponentBounds_SS*(*)(void*)>(view->Component,76)(view->Component);bounds->Position[0]=origin.Value[0];bounds->Position[1]=origin.Value[1];bounds->Position[2]=origin.Value[2];}
}
REIMPL_REPLACE(0x1402fcf70,leaf::Update_Selection_Component_Position_SS);

void* Find_Filtered_Cached_Object_SS(void* self,std::int32_t category,std::int32_t mask,const void* excluded,const void* included) {
    if(static_cast<std::uint32_t>(category-6)>4) return nullptr;
    auto* cache=static_cast<TypeCache_SS*>(self);
    reimpl::original<void(*)(void*,std::int32_t)>(0x140740430)(self,category);
    auto* list=&cache->Categories[category-6];if(!list->size()) return nullptr;
    const auto* deny=static_cast<const game_stl::Vector<void*>*>(excluded);const auto* allow=static_cast<const game_stl::Vector<void*>*>(included);
    // Signatures from call sites: 0x14073f7b1/0x14073f809 resolver slot 10
    // receives RCX and RDX (key), returns pointer in RAX. At 0x14073f7e0,
    // service slot 8 has only RCX defined and returns the lookup context.
    if(mask==-1&&(!deny||!deny->size())&&(!allow||!allow->size())) {
        void* resolver=cache->Service->Resolver;
        return Slot_SS<void*(*)(void*,U64)>(resolver,10)(resolver,*list->First);
    }
    std::uint32_t index=0;auto* first=list->First;
    do {
        void* lookup=Slot_SS<void*(*)(void*)>(cache->Service,8)(cache->Service);
        if(Lookup_Key_Mask_KM(lookup,first[index],static_cast<std::uint32_t>(mask))) {
            void* resolver=cache->Service->Resolver;
            void* result=Slot_SS<void*(*)(void*,U64,void*)>(resolver,10)(resolver,list->First[index],*static_cast<void**>(resolver));
            bool rejected=false;
            if(deny) for(std::uint32_t i=0;i<deny->size();++i) if(deny->First[i]==result) {rejected=true;break;}
            if(!rejected) {
                if(!allow||!allow->size()) return result;
                for(std::uint32_t i=0;i<allow->size();++i) if(allow->First[i]==result) return result;
            }
        }
        first=list->First;++index;
    } while(index<list->size());
    return nullptr;
}
REIMPL_REPLACE(0x14073f710,leaf::Find_Filtered_Cached_Object_SS);
}
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
namespace {
// Original names unknown; fields follow 0x1404c5da0's stack record and copy.
struct NamedRecord_SS {void* Object;game_stl::String Name;std::uint32_t Value;std::uint8_t Flag;std::uint8_t Pad[3];};
static_assert(sizeof(NamedRecord_SS)==0x30);
static_assert(offsetof(NamedRecord_SS,Object)==0);
static_assert(offsetof(NamedRecord_SS,Name)==8);
static_assert(offsetof(NamedRecord_SS,Value)==0x28);
static_assert(offsetof(NamedRecord_SS,Flag)==0x2c);
struct PackType_SS {std::uint8_t Pad[0x384];float Acceleration;};
struct PackPhysics_SS {std::uint8_t Pad[0x14];float Velocity[3];};
struct PackObject_SS {std::uint8_t Pad[0xa8];PackPhysics_SS* Physics;std::uint8_t Pad2[0x60];void* Pack;std::uint8_t Pad3[0x180];PackType_SS* Type;std::uint8_t Pad4[0x107];std::uint8_t Disabled;};
struct Pack_SS {std::uint8_t Pad[0x10];PackObject_SS** Members;std::int32_t Count;std::uint8_t Pad2[0x88];float Target[3];float Current[3];std::uint8_t Pad3[4];float Speed;};
struct PackBehavior_SS {std::uint8_t Pad[0x28];PackObject_SS* Owner;};
static_assert(offsetof(PackType_SS,Acceleration)==0x384);
static_assert(offsetof(PackPhysics_SS,Velocity)==0x14);
static_assert(offsetof(PackObject_SS,Physics)==0xa8);
static_assert(offsetof(PackObject_SS,Pack)==0x110);
static_assert(offsetof(PackObject_SS,Type)==0x298);
static_assert(offsetof(PackObject_SS,Disabled)==0x3a7);
static_assert(offsetof(Pack_SS,Members)==0x10);
static_assert(offsetof(Pack_SS,Count)==0x18);
static_assert(offsetof(Pack_SS,Target)==0xa4);
static_assert(offsetof(Pack_SS,Current)==0xb0);
static_assert(offsetof(Pack_SS,Speed)==0xc0);
static_assert(offsetof(PackBehavior_SS,Owner)==0x28);
float Sqrt_SS(float value) {return foundation::Square_Root(value);}
struct PathPhysics_SS {std::uint8_t Pad[0xf8];game_stl::Vector<Record20_SS> Unused;};
struct Point_SS {float X,Y,Z;};
struct PathPhysicsView_SS {std::uint8_t Pad[0xf8];game_stl::Vector<Point_SS> Points;std::uint32_t Selected;std::uint8_t Pad2[0x3c];float Value;std::uint8_t Pad3[4];float Speed;};
struct PathObject_SS {std::uint8_t Pad[0x78];Point_SS Position;std::uint8_t Pad2[0x24];PathPhysicsView_SS* Physics;std::uint8_t Pad3[0x1e8];void* Type;};
struct PathController_SS {std::uint8_t Pad[0xb0];game_stl::Vector<Point_SS> Points;std::uint8_t Pad2[0x18];game_stl::Vector<std::uint32_t> Lookup;std::uint8_t Pad3[0x150];float Base,Limit,Slope;};
struct PathRecord_SS {std::uint8_t Pad[0x18];std::uint8_t Entries[0x48];std::uint32_t Index;};
static_assert(offsetof(PathPhysicsView_SS,Points)==0xf8);
static_assert(offsetof(PathPhysicsView_SS,Selected)==0x110);
static_assert(offsetof(PathPhysicsView_SS,Value)==0x150);
static_assert(offsetof(PathPhysicsView_SS,Speed)==0x158);
static_assert(offsetof(PathObject_SS,Position)==0x78);
static_assert(offsetof(PathObject_SS,Physics)==0xa8);
static_assert(offsetof(PathObject_SS,Type)==0x298);
static_assert(offsetof(PathController_SS,Points)==0xb0);
static_assert(offsetof(PathController_SS,Lookup)==0xe0);
static_assert(offsetof(PathController_SS,Base)==0x248);
static_assert(offsetof(PathController_SS,Limit)==0x24c);
static_assert(offsetof(PathController_SS,Slope)==0x250);
static_assert(offsetof(PathRecord_SS,Entries)==0x18);
static_assert(offsetof(PathRecord_SS,Index)==0x60);
}
namespace leaf {
std::uint32_t Read_Named_Records_SS(void* self,void* input) {
    auto* reader=static_cast<ChunkReaderClass*>(input);if(!reader) return 0;
    auto* records=static_cast<game_stl::Vector<NamedRecord_SS>*>(self);std::uint8_t result=1;
    while(reader->Open_Chunk()) {
        if(reader->Cur_Chunk_Id()==1) while(reader->Open_Chunk()) {
            if(reader->Cur_Chunk_Id()==2) while(reader->Open_Chunk()) {
                if(reader->Cur_Chunk_Id()==3) {
                    NamedRecord_SS record;record.Object=nullptr;game_stl::Construct_Empty(&record.Name);record.Value=0;record.Flag=0;std::uint32_t id=0;
                    while(reader->Open_Micro_Chunk()) {
                        switch(reader->Cur_Micro_Chunk_Id()) {
                        case 0:reader->Read(&id,4,nullptr);break;
                        case 1:reader->Read_String(reinterpret_cast<std::string*>(&record.Name),nullptr);break;
                        case 2:reader->Read(&record.Value,4,nullptr);break;
                        case 3:reader->Read(&record.Flag,1,nullptr);break;
                        }
                        reader->Close_Micro_Chunk();
                    }
                    record.Object=Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),id);
                    if(record.Object) {
                        if(records->Last==records->End) Insert_Named_Record_SI(self,records->Last,&record);
                        else {auto* out=records->Last;game_stl::Construct_Empty(&out->Name);out->Object=record.Object;Copy_String_Construct(&out->Name,&record.Name);out->Value=record.Value;out->Flag=record.Flag;++records->Last;}
                    }
                    game_stl::Tidy(&record.Name);
                }
                result&=static_cast<std::uint8_t>(reader->Close_Chunk());
            }
            result&=static_cast<std::uint8_t>(reader->Close_Chunk());
        }
        result&=static_cast<std::uint8_t>(reader->Close_Chunk());
    }
    return result;
}
REIMPL_REPLACE(0x1404c5da0,leaf::Read_Named_Records_SS);

void Advance_Pack_Position_SS(void* self) {
    auto* behavior=static_cast<PackBehavior_SS*>(self);auto* pack=static_cast<Pack_SS*>(behavior->Owner->Pack);if(!pack) return;
    auto* first=static_cast<PackObject_SS*>(Get_First_Node_Link(pack));if(!first||behavior->Owner->Disabled) return;
    const auto a=Owner_Cell_Contains_Value_1c4_Entry(engine::modes::fighter_cells::Get(),behavior->Owner);
    const auto b=Owner_Cell_Contains_Value_1cc_Entry(engine::modes::fighter_cells::Get(),behavior->Owner);
    const bool stopping=a||b;
    float current[3]={pack->Current[0],pack->Current[1],pack->Current[2]};
    const float dx=pack->Target[0]-current[0],dy=pack->Target[1]-current[1],dz=pack->Target[2]-current[2];
    const float distance=Sqrt_SS(dx*dx+dy*dy+dz*dz);
    if(distance==0) {if(stopping) pack->Speed=0;if(!a) Position_Object_Markers_SJ(engine::ui::Command_Bar_At<void,0x140b27f60>(),behavior->Owner,current,1);}
    else if(distance<pack->Speed||*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>()) {
        float next[3]={pack->Target[0],pack->Target[1],pack->Target[2]};
        if(!a) Position_Object_Markers_SJ(engine::ui::Command_Bar_At<void,0x140b27f60>(),behavior->Owner,next,1);
        for(int i=0;i<3;++i) pack->Current[i]=next[i];
    } else {
        const float ratio=pack->Speed/distance;float next[3]={current[0]+(pack->Target[0]-current[0])*ratio,(pack->Target[1]-current[1])*ratio+current[1],current[2]+(pack->Target[2]-current[2])*ratio};
        Position_Object_Markers_SJ(engine::ui::Command_Bar_At<void,0x140b27f60>(),behavior->Owner,next,1);
        pack->Current[0]=next[0];pack->Current[2]=next[2];pack->Current[1]=next[1];
        const float accel=first->Type->Acceleration;
        if(!stopping||!(pack->Speed*pack->Speed/(accel*2.0f)>=distance)) pack->Speed=accel+pack->Speed;else pack->Speed-=accel;
        float maximum=0;
        for(std::int32_t i=0;i<pack->Count;++i) {auto* v=pack->Members[i]->Physics->Velocity;const float magnitude=Sqrt_SS(v[0]*v[0]+v[1]*v[1]+v[2]*v[2]);if(!(maximum>magnitude)) maximum=magnitude;}
        const float speed=pack->Speed;pack->Speed=0>speed?0:(maximum<speed?maximum:speed);
    }
}
REIMPL_REPLACE(0x140406e30,leaf::Advance_Pack_Position_SS);

void Update_Path_Speed_SS(void* self,void* target) {
    auto* object=static_cast<PathObject_SS*>(target);if(!object||!object->Physics) return;auto* physics=object->Physics;auto* controller=static_cast<PathController_SS*>(self);
    Clear_Triple_SD(physics);std::uint32_t index=0;const auto count=static_cast<std::int32_t>(controller->Points.size());
    if(count) {const auto scaled=static_cast<std::uint32_t>(static_cast<std::int64_t>(Distance_Along_Path_KR(self,target)/ engine::pathfinding::Path_Sample_Interval()));index=scaled<=static_cast<std::uint32_t>(count-1)?scaled:static_cast<std::uint32_t>(count-1);}
    std::uint32_t selected=index<controller->Lookup.size()?controller->Lookup.First[index]:0;const auto available=static_cast<std::uint32_t>(physics->Points.size());physics->Selected=selected<=available?selected:available;
    physics->Speed=collision::Collision_Type_Speed(object->Type,target);
    auto* record=static_cast<PathRecord_SS*>(Keyed_Record_Find_From_Back(physics,1));if(!record) return;
    const auto i=record->Index;const auto start=*static_cast<Point_SS*>(Get_Entry_Clamped(record->Entries,i));const auto* end=static_cast<Point_SS*>(Get_Entry_Clamped(record->Entries,i+1));
    float x=end->X-start.X,y=end->Y-start.Y,z=end->Z-start.Z;const float squares=y*y+x*x+z*z;
    float length=Sqrt_SS(squares);const float norm=Sqrt_SS(squares);if(norm>0) {const float inverse=1.0f/norm;x*=inverse;y*=inverse;z*=inverse;}
    const float projection=(object->Position.Y-start.Y)*y+x*(object->Position.X-start.X)+(object->Position.Z-start.Z)*z;
    length=0>projection?0:(length<projection?length:projection);
    const float before=Path_Length_Before_CD(record->Entries,i);const float value=controller->Slope*(before+length)+controller->Base;
    physics->Value=0>controller->Slope?(controller->Limit>value?controller->Limit:value):(controller->Limit<value?controller->Limit:value);
}
REIMPL_REPLACE(0x140421cc0,leaf::Update_Path_Speed_SS);
}

#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
namespace {
// MultiLinkedListClass<GameObjectClass>, RTTI vtable 0x14085b970.
struct GridList_SS {void* VTable;void* Sentinel;void* First;U64 Zero18,Zero20,Zero28;std::uint32_t Count,Enabled;std::int32_t Tag;std::uint32_t Padding;U64 Zero40;};
struct Grid_SS {GridList_SS* Cells;std::int32_t Columns,Rows;float Center[3],Extent[3],CellSize;std::uint32_t Mode,Mask;std::uint8_t Flag;};
static_assert(sizeof(GridList_SS)==0x48);
static_assert(offsetof(GridList_SS,Sentinel)==8);
static_assert(offsetof(GridList_SS,First)==0x10);
static_assert(offsetof(GridList_SS,Zero18)==0x18);
static_assert(offsetof(GridList_SS,Zero20)==0x20);
static_assert(offsetof(GridList_SS,Zero28)==0x28);
static_assert(offsetof(GridList_SS,Count)==0x30);
static_assert(offsetof(GridList_SS,Enabled)==0x34);
static_assert(offsetof(GridList_SS,Tag)==0x38);
static_assert(offsetof(GridList_SS,Zero40)==0x40);
static_assert(offsetof(Grid_SS,Cells)==0);
static_assert(offsetof(Grid_SS,Columns)==8);
static_assert(offsetof(Grid_SS,Rows)==0xc);
static_assert(offsetof(Grid_SS,Center)==0x10);
static_assert(offsetof(Grid_SS,Extent)==0x1c);
static_assert(offsetof(Grid_SS,CellSize)==0x28);
static_assert(offsetof(Grid_SS,Mode)==0x2c);
static_assert(offsetof(Grid_SS,Mask)==0x30);
static_assert(offsetof(Grid_SS,Flag)==0x34);
struct VertexPool_SS {std::uint32_t FVF;std::uint32_t Pad;void*** Buffers;};
struct IndexPool_SS {void*** Buffers;};
struct RenderFlag_SS {std::uint8_t Pad[0x20];std::uint8_t Enabled;};
struct RenderTarget_SS {std::uint8_t Pad[0x38];void* Texture;};
static_assert(offsetof(VertexPool_SS,FVF)==0);
static_assert(offsetof(VertexPool_SS,Buffers)==8);
static_assert(offsetof(IndexPool_SS,Buffers)==0);
static_assert(offsetof(RenderFlag_SS,Enabled)==0x20);
static_assert(offsetof(RenderTarget_SS,Texture)==0x38);
using EndEffect_SS=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
}
namespace leaf {
void Rebuild_Object_Grid_SS(void* self,const float* bounds,std::int32_t cell_size,std::uint32_t mode,std::uint32_t mask,std::uint8_t flag) {engine::modes::fighter_cells::Rebuild(self,bounds,cell_size,mode,mask,flag);}
REIMPL_REPLACE(0x1404fa7b0,leaf::Rebuild_Object_Grid_SS);

std::uintptr_t Draw_Buffer_Effect_SS(std::int32_t vertex_buffer,std::uint32_t first,std::int32_t index_buffer,std::int32_t start_index,std::uint32_t vertices,std::int32_t count,std::int32_t kind,void* effect) {
    auto* pool=*engine::graphics::Primitive_Buffer_Field<VertexPool_SS*,0x78>();Set_Global_FVF_RX(pool->FVF);Set_Stream_Source_MS(0,*pool->Buffers[vertex_buffer],0,0x24);
    bool indexed=false;
    if(index_buffer!=-1) {indexed=true;Set_Cached_Indices_LY(*(*engine::graphics::Primitive_Buffer_Field<IndexPool_SS*,0x68>())->Buffers[index_buffer]);}
    else if(kind==4) {Set_Cached_Indices_LY(*engine::graphics::Postprocess_Field<void*,engine::graphics::Postprocess_Slot::Indices>());kind=0;start_index=0;count=static_cast<std::int32_t>(static_cast<std::uint32_t>(count)*2);indexed=true;}
    // Signature from call site 0x140180c2a: slot 8, RCX/RDX/R8 defined, EAX pass count.
    const auto passes=Slot_SS<std::int32_t(*)(void*,std::uint32_t,std::uint32_t)>(effect,8)(effect,0,0);
    for(std::int32_t pass=0;pass<passes;++pass) {
        // Signature from call sites 0x140180c5a/0x140180cc8: slot 9, RCX/EDX.
        Slot_SS<void(*)(void*,std::int32_t)>(effect,9)(effect,pass);
        const auto type=engine::graphics::Primitive_Types[kind];
        if(indexed) Draw_Indexed_Primitive_NA(type,static_cast<std::int32_t>(first),0,vertices,static_cast<std::uint32_t>(start_index),static_cast<std::uint32_t>(count));else Draw_Primitive_MF(type,first,static_cast<std::uint32_t>(count));
        // Signature from call sites 0x140180c7d/0x140180cdf: only RCX defined.
        Slot_SS<void(*)(void*)>(effect,10)(effect);
    }
    // Signature from call site 0x140180d0a: slot 11, only RCX defined;
    // volatile integer positions are don't-care, carried in all positions for rule 9.
    return Slot_SS<EndEffect_SS>(effect,11)(effect,0,0,0);
}
REIMPL_REPLACE(0x140180b90,leaf::Draw_Buffer_Effect_SS);


}

#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/io/dynamic_vector.hpp"
#include <cmath>
namespace {
// State key fields and 0x54 stride from 0x14049abe0 and its insertion routines.
struct StateKey_SS {float Position[3];float Tangent[6];std::int32_t Tick;std::uint32_t Kind;std::int32_t Previous,Next;float Weight,Half,Zero1,Zero2,Half2,Half3;std::int32_t Duration;std::uint8_t Flags[3],Padding;};
static_assert(sizeof(StateKey_SS)==0x54);
static_assert(offsetof(StateKey_SS,Position)==0);
static_assert(offsetof(StateKey_SS,Tangent)==0xc);
static_assert(offsetof(StateKey_SS,Tick)==0x24);
static_assert(offsetof(StateKey_SS,Kind)==0x28);
static_assert(offsetof(StateKey_SS,Previous)==0x2c);
static_assert(offsetof(StateKey_SS,Next)==0x30);
static_assert(offsetof(StateKey_SS,Weight)==0x34);
static_assert(offsetof(StateKey_SS,Half)==0x38);
static_assert(offsetof(StateKey_SS,Zero1)==0x3c);
static_assert(offsetof(StateKey_SS,Zero2)==0x40);
static_assert(offsetof(StateKey_SS,Half2)==0x44);
static_assert(offsetof(StateKey_SS,Half3)==0x48);
static_assert(offsetof(StateKey_SS,Duration)==0x4c);
static_assert(offsetof(StateKey_SS,Flags)==0x50);
struct MotionTrack_SS {DynamicVectorClass<StateKey_SS> PositionKeys,RotationKeys;std::uint8_t Pad[0x60];float RotationResult[3],PositionResult[3],Rotation[3],Position[3];std::uint8_t Pad2[0x94];std::int32_t Tick;};
static_assert(offsetof(MotionTrack_SS,PositionKeys)==0);
static_assert(offsetof(MotionTrack_SS,RotationKeys)==0x18);
static_assert(offsetof(MotionTrack_SS,RotationResult)==0x90);
static_assert(offsetof(MotionTrack_SS,PositionResult)==0x9c);
static_assert(offsetof(MotionTrack_SS,Rotation)==0xa8);
static_assert(offsetof(MotionTrack_SS,Position)==0xb4);
static_assert(offsetof(MotionTrack_SS,Tick)==0x154);
void Clear_State_Keys_SS(DynamicVectorClass<StateKey_SS>* keys) {
    if(keys->Vector) engine::camera::Destroy_Motion_Vector(keys,0);
}
void Add_State_Key_SS(MotionTrack_SS* track,StateKey_SS* key,bool position) {
    auto* keys=position?&track->PositionKeys:&track->RotationKeys;
    if(keys->ActiveCount==0) {
        leaf::Append_State_Key_QL(keys,key);auto* result=position?track->PositionResult:track->RotationResult;result[0]=0;result[1]=0;result[2]=0;
        if(keys->ActiveCount>0&&keys->Vector) leaf::Resolve_Object_Location_SK(track,keys->Vector,result,position);
        auto* dest=position?track->Position:track->Rotation;for(int i=0;i<3;++i) dest[i]=result[i];
        if(!position&&*engine::camera::Motion_Field<std::int32_t,0x37c>()!=4) {float rotation[3]={result[0],result[1],result[2]};leaf::Reset_Rotation_Segments_KS(track,rotation);}
    } else {
        std::int32_t index=0;while(keys->Vector[index].Tick<=key->Tick) {++index;if(index==keys->ActiveCount) break;}
        if(index<keys->ActiveCount) leaf::Insert_State_Key_QL(keys,key,index);else leaf::Append_State_Key_QL(keys,key);
        if(position) leaf::Recompute_Position_Tangents_CG(track);else leaf::Recompute_Rotation_Tangents_CG(track);
    }
}
// Original GUI record names unknown. Embedded render objects have 0x90 stride.
struct ScrollOwner_SS {void* VTable;std::uint8_t Pad[0x94];std::int32_t Count;std::uint8_t Pad2[8];game_stl::Vector<void*> Items;};
struct ScrollRender_SS {std::uint8_t Data[0x90];};
struct Scrollbar_SS {std::uint8_t Pad[0x78];std::uint8_t Visible;std::uint8_t Pad2[0x17];std::uint8_t Dragging;std::uint8_t Pad3[7];float Fraction;std::uint8_t Enabled;std::uint8_t Pad4[3];ScrollOwner_SS* Owner;std::uint8_t Pad5[0x20];ScrollRender_SS Thumb,Up,Down;std::uint32_t UpNormal[4],UpHot[4];std::uint8_t Pad6[0x10];std::uint32_t DownNormal[4],DownHot[4];std::uint8_t Pad7[0x74];float Origin;std::uint8_t Pad8[4];float Extent;float UpRect[4],DownRect[4];std::uint8_t Hover;std::uint8_t Pad9[3];std::int32_t Repeat;};
struct ScrollInput_SS {std::uint32_t Type;float Point[2];};
#pragma pack(push,1)
struct ScrollEvent_SS {std::int32_t Type;U64 Value;std::uint8_t Flag;std::uint8_t Pad[3];U64 Other;std::uint32_t Index;std::uint8_t Pad2[4];game_stl::WString Text;};
#pragma pack(pop)
static_assert(offsetof(ScrollEvent_SS,Text)==0x20);
static_assert(sizeof(ScrollEvent_SS)==0x40);
static_assert(offsetof(ScrollOwner_SS,Count)==0x9c);
static_assert(offsetof(ScrollOwner_SS,Items)==0xa8);
static_assert(offsetof(Scrollbar_SS,Visible)==0x78);
static_assert(offsetof(Scrollbar_SS,Dragging)==0x90);
static_assert(offsetof(Scrollbar_SS,Fraction)==0x98);
static_assert(offsetof(Scrollbar_SS,Enabled)==0x9c);
static_assert(offsetof(Scrollbar_SS,Owner)==0xa0);
static_assert(offsetof(Scrollbar_SS,Thumb)==0xc8);
static_assert(offsetof(Scrollbar_SS,Up)==0x158);
static_assert(offsetof(Scrollbar_SS,Down)==0x1e8);
static_assert(offsetof(Scrollbar_SS,UpNormal)==0x278);
static_assert(offsetof(Scrollbar_SS,UpHot)==0x288);
static_assert(offsetof(Scrollbar_SS,DownNormal)==0x2a8);
static_assert(offsetof(Scrollbar_SS,DownHot)==0x2b8);
static_assert(offsetof(Scrollbar_SS,Origin)==0x33c);
static_assert(offsetof(Scrollbar_SS,Extent)==0x344);
static_assert(offsetof(Scrollbar_SS,UpRect)==0x348);
static_assert(offsetof(Scrollbar_SS,DownRect)==0x358);
static_assert(offsetof(Scrollbar_SS,Hover)==0x368);
static_assert(offsetof(Scrollbar_SS,Repeat)==0x36c);
static_assert(offsetof(ScrollInput_SS,Point)==4);
float Scroll_Get_SS(void* object,std::size_t slot) {return Slot_SS<float(*)(void*)>(object,slot)(object);}
void Scroll_Texture_SS(void* object,const std::uint32_t* rect) {leaf::Set_Texture_Pixel_Rect_BQ(object,rect[0],rect[1],rect[2],rect[3]);}
void Scroll_Send_SS(Scrollbar_SS* bar,std::int32_t type) {
    if(!bar->Owner||bar->Repeat<=10||!(bar->Repeat&1)) return;
    ScrollEvent_SS event{};event.Type=type;event.Value=0;event.Flag=0;event.Other=0;event.Index=0;event.Text.Pointer=nullptr;event.Text.Size=0;event.Text.Capacity=7;engine::ui::Control_Wide_Guard owned(event.Text);
    // Signature from call sites 0x1401edb09/0x1401edc25: slot 14, RCX and RDX.
    Slot_SS<void(*)(void*,void*)>(bar->Owner,14)(bar->Owner,&event);
    event.Type=-1;event.Value=0;event.Flag=0;event.Other=0;event.Index=0;event.Text.Size=0;const_cast<wchar_t*>(event.Text.c_str())[0]=0;game_stl::Tidy(&event.Text);
}
}
namespace leaf {
void Reset_Motion_Transition_SS(void* self,float duration,float blend) {
    auto* track=static_cast<MotionTrack_SS*>(self);Clear_State_Keys_SS(&track->RotationKeys);Clear_State_Keys_SS(&track->PositionKeys);
    const float delta[3]={track->Position[0]-track->Rotation[0],track->Position[1]-track->Rotation[1],track->Position[2]-track->Rotation[2]};
    StateKey_SS rotation{};for(int i=0;i<3;++i) rotation.Position[i]=track->Rotation[i];rotation.Tick=track->Tick;rotation.Kind=2;rotation.Previous=-1;rotation.Next=-1;rotation.Half=0.5f;rotation.Half2=0.5f;rotation.Half3=0.5f;rotation.Duration=300;
    Add_State_Key_SS(track,&rotation,false);
    const auto saved=rotation;StateKey_SS position=rotation;for(int i=0;i<3;++i) position.Position[i]=track->Position[i];position.Kind=1;Add_State_Key_SS(track,&position,true);
    position=saved;position.Kind=1;position.Tick=static_cast<std::int32_t>(static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*duration)))+static_cast<std::uint32_t>(track->Tick));
    for(int i=0;i<3;++i) position.Position[i]=delta[i]*blend+track->Rotation[i];Add_State_Key_SS(track,&position,true);
}
REIMPL_REPLACE(0x14049abe0,leaf::Reset_Motion_Transition_SS);

void Update_Scrollbar_Mouse_SS(void* self,void* input) {
    auto* bar=static_cast<Scrollbar_SS*>(self);auto* mouse=static_cast<ScrollInput_SS*>(input);Save_Current_Dword_SD(self);if(!bar->Visible||!bar->Enabled) return;
    if(bar->Repeat>=0) bar->Repeat=static_cast<std::int32_t>(static_cast<std::uint32_t>(bar->Repeat)+1);
    // Signatures from call sites 0x1401ed945..0x1401eda42: RCX only,
    // slots 14/15/16/17 return float in XMM0; slot 2 uses RCX/XMM1/XMM2.
    if(bar->Dragging==1&&(!bar->Owner||bar->Owner->Count<static_cast<std::int32_t>(bar->Owner->Items.size()))) {
        float value=(mouse->Point[1]-bar->Origin)-Scroll_Get_SS(&bar->Thumb,17)*0.5f;if(!(value>0)) value=0;
        if(value>=bar->Extent-Scroll_Get_SS(&bar->Thumb,17)) value=bar->Extent-Scroll_Get_SS(&bar->Thumb,17);
        value+=Scroll_Get_SS(&bar->Up,15)+bar->Origin;
        const float previous=Scroll_Get_SS(&bar->Thumb,15);if(previous==value||std::isunordered(previous,value)) return;
        auto* table=*reinterpret_cast<void***>(&bar->Thumb);const float x=reinterpret_cast<float(*)(void*)>(table[14])(&bar->Thumb);
        reinterpret_cast<void(*)(void*,float,float)>(table[2])(&bar->Thumb,x,value);
        bar->Fraction=GUIGadgetVScrollbarClass_Get_Fraction_OZ(self);Notify_Scroll_Value(self);return;
    }
    if(bar->Hover!=1) {Scroll_Texture_SS(&bar->Up,bar->UpNormal);Scroll_Texture_SS(&bar->Down,bar->DownNormal);return;}
    const float thumb_top=Scroll_Get_SS(&bar->Thumb,15);const float up_top=Scroll_Get_SS(&bar->Up,15);const float top=thumb_top-up_top;const float width=Scroll_Get_SS(&bar->Thumb,16);const float height=Scroll_Get_SS(&bar->Thumb,17);
    const float x=mouse->Point[0],y=mouse->Point[1];
    const bool outside=!(x>=0)||!(y>=top)||x>width||y>height+top;
    if(outside) {
        if(leaf::Point_In_Rect_Inclusive_U(self,mouse->Point,bar->UpRect)) {
            if(bar->Repeat<0) Scroll_Texture_SS(&bar->Up,bar->UpHot);else Scroll_Send_SS(bar,0x1a);
            Scroll_Texture_SS(&bar->Down,bar->DownNormal);return;
        }
        if(leaf::Point_In_Rect_Inclusive_U(self,mouse->Point,bar->DownRect)) {
            if(bar->Repeat<0) Scroll_Texture_SS(&bar->Down,bar->DownHot);else Scroll_Send_SS(bar,0x1b);
            // The original's lower-button path reapplies the upper normal rectangle to Up.
            Scroll_Texture_SS(&bar->Up,bar->UpNormal);return;
        }
    }
    Scroll_Texture_SS(&bar->Up,bar->UpNormal);Scroll_Texture_SS(&bar->Down,bar->DownNormal);
}
REIMPL_REPLACE(0x1401ed890,leaf::Update_Scrollbar_Mouse_SS);
}

#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
namespace leaf {
void Rebuild_Text_Textures_SS(void* self) {engine::text::Rebuild_Text_Textures(self);}
REIMPL_REPLACE(0x14026d3c0,leaf::Rebuild_Text_Textures_SS);
}

#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/tiny_templates.hpp"
namespace {
struct TransportType_SS {std::uint8_t Pad[0x13];std::uint8_t Accepts;};
struct TransportFlag_SS {std::uint8_t Pad[0x32];std::uint8_t Preferred;};
struct TransportObject_SS {void* VTable;std::uint8_t Pad[0x48];std::uint32_t Id;std::uint8_t Pad2[4];std::int32_t Owner;std::uint8_t Pad3[0x154];TransportFlag_SS* Flag;std::uint8_t Pad4[0xe0];TransportType_SS* Type;std::uint8_t Pad5[0x10];TransportObject_SS* Container;std::uint8_t Pad6[0x7f];std::uint8_t Status;};
struct TransportSelection_SS {std::uint8_t Pad[0xa0];std::uint8_t Queries[0x70];};
static_assert(offsetof(TransportType_SS,Accepts)==0x13);
static_assert(offsetof(TransportFlag_SS,Preferred)==0x32);
static_assert(offsetof(TransportObject_SS,Id)==0x50);
static_assert(offsetof(TransportObject_SS,Owner)==0x58);
static_assert(offsetof(TransportObject_SS,Flag)==0x1b0);
static_assert(offsetof(TransportObject_SS,Type)==0x298);
static_assert(offsetof(TransportObject_SS,Container)==0x2b0);
static_assert(offsetof(TransportObject_SS,Status)==0x337);
static_assert(offsetof(TransportSelection_SS,Queries)==0xa0);
using TransportVector_SS=DynamicVectorClass<TransportObject_SS*>;
void Init_Transport_Vector_SS(TransportVector_SS* vector) {engine::modes::Install_Vector_Table(vector,engine::modes::Vector_Kind::Object_Pointers);vector->Vector=nullptr;vector->ActiveCount=0;vector->VectorMax=0;vector->IsAllocated=0;}
void Free_Transport_Vector_SS(TransportVector_SS* vector) {
    engine::modes::Install_Vector_Table(vector,engine::modes::Vector_Kind::Object_Pointers);if(!vector->Vector) return;
    if(vector->IsAllocated) {const auto heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector->Vector);}else game_stl::Game_Delete(vector->Vector,0);
    vector->VectorMax=0;vector->Vector=nullptr;vector->ActiveCount=0;
}
void Start_Transport_Vector_SS(TransportVector_SS* vector,TransportObject_SS* first) {Init_Transport_Vector_SS(vector);vector->Vector=static_cast<TransportObject_SS**>(reimpl::call<void*>(0x140769c9c,U64{80}));vector->VectorMax=10;vector->Vector[0]=first;vector->ActiveCount=1;}
void Append_Transport_SS(TransportVector_SS* vector,TransportObject_SS* object) {
    const auto capacity=vector->VectorMax;
    if(vector->ActiveCount>=capacity) {
        const auto increment=capacity/10<10?10:capacity/10;const auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(increment));
        if(!next) {if(vector->Vector) Free_Transport_Vector_SS(vector);}
        else {
            const auto bytes=static_cast<U64>(static_cast<std::int64_t>(next));
            TransportObject_SS** data;
            if(vector->IsAllocated) {const auto heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();if(vector->Vector) data=static_cast<TransportObject_SS**>((*reimpl::at<void*(WINAPI*)(HANDLE,DWORD,void*,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,vector->Vector,bytes*8));else data=static_cast<TransportObject_SS**>((*reimpl::at<void*(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes*8));}
            else {data=static_cast<TransportObject_SS**>(reimpl::call<void*>(0x140769c9c,bytes>UINT64_MAX/8?UINT64_MAX:bytes*8));if(vector->Vector) {const auto count=next<capacity?next:capacity;for(std::int32_t i=0;i<count;++i) data[i]=vector->Vector[i];game_stl::Game_Delete(vector->Vector,0);}}
            if(!vector->Vector) vector->ActiveCount=0;else if(vector->ActiveCount>next) vector->ActiveCount=next;
            vector->Vector=data;vector->VectorMax=next;
        }
    }
    vector->Vector[vector->ActiveCount++]=object;
}
void* Transport_Behavior_SS(void* object,std::uint32_t id) {
    // Signature from call sites 0x1403d56a7/0x1403d57e3/0x1403d5a19/
    // 0x1403d5a78/0x1403d5c6b/0x1403d5fc1: GameObjectClass slot 2,
    // RCX object, EDX behavior id; pointer returned in RAX.
    return Slot_SS<void*(*)(void*,std::uint32_t)>(object,2)(object,id);
}
bool Transport_Ready_SS(void* behavior) {
    // Signature from call sites 0x1403d57fc/0x1403d5a32/0x1403d5a95/
    // 0x1403d5caf/0x1403d6005: slot 39, only RCX defined, AL result.
    return Slot_SS<std::uint8_t(*)(void*)>(behavior,39)(behavior)==1;
}
// Signature from call sites in 0x1403d5640: behavior slots 0 retain and 1
// release have only RCX defined (0x1403d57f4/0x1403d5860 and subsequent loops).
bool Transport_Type_Allowed_SS(TransportObject_SS* destination,TransportObject_SS* object) {return !leaf::Flags_Mask_Test_Or_Call_810(destination->Type,leaf::GameObject_Get_Effective_Type_OV(object));}
bool Transport_Group_Mode_SS(TransportObject_SS* target,void* behavior) {
    if(leaf::Child_Id_Lookup_Then_Flag_Clear(target,leaf::Current_Pointer(::players::Primary_Field<void>()),1)) return false;
    auto* list=static_cast<TransportVector_SS*>(statics::Field_Subobject_Or_Null<0xb8,0xd8>(target));
    return list->ActiveCount>0||tiny::Get_Dword_Through_Second<0xb8,0x130>(behavior,target)!=0;
}
void Issue_Invade_SS(TransportVector_SS* selected,TransportObject_SS* target) {
    void* memory=game_stl::Game_New(0x250);void* event=memory?leaf::Construct_Invade_Event_QQ(memory):nullptr;
    leaf::Copy_Values_Into_Table_Record_Entry(event,selected,target,-1,1);leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
void Issue_Fleet_SS(TransportObject_SS* target,TransportObject_SS* container,TransportObject_SS* object,std::int32_t kind) {
    void* memory=game_stl::Game_New(0x68);void* event=memory?leaf::Construct_FleetManagementEvent_Entry(memory):nullptr;
    leaf::Set_Object_Reference_Ids(event,target->Id,container?container->Id:0x3fffff,object->Id,kind,0,0x3fffff,0x3fffff);leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
}
namespace leaf {
void Issue_Transport_Orders_SS(void* unused,void* source,void* destination) {
    (void)unused;auto* target=static_cast<TransportObject_SS*>(destination);auto* object=static_cast<TransportObject_SS*>(source);
    if(!static_cast<std::uint8_t>(Flag_B9_Or_Linked_2C8_Entry(target->Type,target))) return;
    void* behavior=Transport_Behavior_SS(target,3);std::int32_t remaining=static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::config::Game_Constants_Field<std::int32_t,0x10c8>())-static_cast<std::uint32_t>(Count_Entries_Without_Flag2_Entry(behavior,target)));
    TransportVector_SS candidates;Init_Transport_Vector_SS(&candidates);
    if(Transport_Group_Mode_SS(target,behavior)) {
        auto* groups=static_cast<TransportVector_SS*>(statics::Field_Subobject_Or_Null<0xb8,0xc0>(target));
        for(std::int32_t i=0;i<groups->ActiveCount;++i) {auto* member=groups->Vector[i];void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),member->Owner);void* source_owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner);if(owner==source_owner) Append_Contained_Objects_CF(member,&candidates,0);}
    } else Append_Contained_Objects_CF(object,&candidates,0);
    for(std::int32_t i=0;i<candidates.ActiveCount;++i) {
        auto* candidate=candidates.Vector[i];if(candidate->Status==255) continue;
        if(Child_Id_Lookup_Then_Flag_Clear(target,Current_Pointer(::players::Primary_Field<void>()),1)) continue;
        void* transport=Transport_Behavior_SS(candidate,0x13);if(!transport) continue;Ref_SS(transport,0);
        if(Transport_Ready_SS(transport)&&Transport_Type_Allowed_SS(target,candidate)) {
            auto* list=gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(candidate));auto* carried=reinterpret_cast<TransportObject_SS*>(list->Vector[0]);
            if(carried->Type->Accepts) {
                auto* selection=*engine::modes::Manager_Field<TransportSelection_SS*,0x38>();
                if(reimpl::original<bool(*)(void*,void*,void*,std::uint32_t)>(0x140326a30)(selection->Queries,carried,target,0)) {
                    Ref_SS(transport,1);TransportVector_SS selected;Start_Transport_Vector_SS(&selected,candidate);Issue_Invade_SS(&selected,target);Free_Transport_Vector_SS(&selected);Free_Transport_Vector_SS(&candidates);return;
                }
            }
        }
        Ref_SS(transport,1);
    }
    TransportObject_SS* preferred=nullptr;
    for(std::int32_t i=0;i<candidates.ActiveCount;++i) {auto* candidate=candidates.Vector[i];if(candidate->Status!=255&&candidate->Flag&&candidate->Flag->Preferred) {preferred=candidate;break;}}
    for(std::int32_t i=0;i<candidates.ActiveCount;++i) {
        auto* candidate=candidates.Vector[i];if(candidate->Status==255) continue;
        if(Transport_Group_Mode_SS(target,behavior)) {
            void* held=nullptr;
            if(preferred) {
                held=Transport_Behavior_SS(preferred,0x13);
                if(held) Ref_SS(held,0);
                if(!held||!Transport_Ready_SS(held)||!Transport_Type_Allowed_SS(target,preferred)) {preferred=nullptr;Ref_SS(held,1);held=nullptr;}
            }
            TransportVector_SS selected;
            std::int32_t begin;
            if(preferred) {Start_Transport_Vector_SS(&selected,preferred);begin=0;}
            else {
                held=Transport_Behavior_SS(candidate,0x13);if(!held) continue;Ref_SS(held,0);
                if(!Transport_Ready_SS(held)||!Transport_Type_Allowed_SS(target,candidate)) {Ref_SS(held,1);continue;}
                Start_Transport_Vector_SS(&selected,candidate);begin=i+1;
            }
            for(std::int32_t j=begin;j<candidates.ActiveCount;++j) {
                auto* member=candidates.Vector[j];if(member->Status==255||(preferred&&member==preferred)) continue;
                void* next=Transport_Behavior_SS(member,0x13);Ref_SS(next,0);Ref_SS(held,1);held=next;
                if(held) {Ref_SS(held,0);Ref_SS(held,1);if(Transport_Ready_SS(held)&&Transport_Type_Allowed_SS(target,member)) Append_Transport_SS(&selected,member);}
            }
            Issue_Invade_SS(&selected,target);Free_Transport_Vector_SS(&selected);Ref_SS(held,1);Free_Transport_Vector_SS(&candidates);return;
        }
        if(remaining>0&&Transport_Type_Allowed_SS(target,candidate)&&candidate->Container) {Issue_Fleet_SS(target,candidate->Container,candidate,2);Issue_Fleet_SS(target,nullptr,candidate,5);--remaining;if(!remaining) break;}
    }
    Free_Transport_Vector_SS(&candidates);
}
REIMPL_REPLACE(0x1403d5640,leaf::Issue_Transport_Orders_SS);
}
