#include "game/foundation/memory.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/gameobject/object_search.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/players/control_source_query.hpp"
#include "game/audio/music_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/render_features.hpp"
#include "game/render/primitive_effects.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/transform_state.hpp"
// Original names unknown except RTTI class names; layouts follow the cited instructions.
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_kc/leaf_api_kc.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mu/leaf_api_mu.hpp"
#include "game/leaf/leaf_nw/leaf_api_nw.hpp"
#include "game/leaf/leaf_oc/leaf_api_oc.hpp"
#include "game/leaf/leaf_ag/leaf_api_ag.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include <cstring>
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include <Windows.h>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* p, std::size_t n) { return (*reinterpret_cast<F* const*>(p))[n]; }
// alParticles, constructor 14015e2d0 writes vtable 1408199c0.
struct ParticleInfo { std::uint8_t Pad[0x410]; std::int32_t SortKey; };
struct Particle { std::uint8_t Pad[0x118]; ParticleInfo* Info; };
FIELD(ParticleInfo,SortKey,0x410); FIELD(Particle,Info,0x118);
std::int32_t Key(void** p) { return static_cast<Particle*>(*p)->Info->SortKey; }
void Ref(void* p, std::size_t n) {
    // alParticles slots 0/1: 1401f92b0 / 1401f92c0, uint32(this), no other parameters.
    Slot<std::uint32_t(*)(void*)>(p,n)(p);
}
void Swap_References(void** a, void** b) {
    void* saved=*a;
    if(saved) Ref(saved,0);
    if(*a!=*b) {
        if(*a) Ref(*a,1);
        *a=*b;
        if(*a) Ref(*a,0);
    }
    if(*b!=saved) {
        if(*b) Ref(*b,1);
        *b=saved;
        if(saved) Ref(saved,0);
    }
    if(saved) Ref(saved,1);
}
struct Partition { void** First; void** Last; };
FIELD(Partition,First,0); FIELD(Partition,Last,8);
template<class T> struct Vector { void* VTable; T* Data; std::int32_t Count; std::uint32_t Flags; };
FIELD(Vector<void*>,VTable,0); FIELD(Vector<void*>,Data,8); FIELD(Vector<void*>,Count,0x10); FIELD(Vector<void*>,Flags,0x14);
std::int32_t Capacity(std::uint32_t flags) { return static_cast<std::int32_t>(flags<<1)>>1; }
HANDLE Heap() { return (*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))(); }
void Free(void* p,std::uint32_t flags) {
    if(flags&0x80000000u) (*reimpl::at<decltype(&HeapFree)>(reimpl::Import::KERNEL32_HeapFree))(Heap(),0,p);
    else reimpl::call<void>(0x140769c94,p);
}
// 140528dcd initialization, 140528f90..14052920d field copies: padding is untouched.
struct Record72 {
    std::uint8_t Enabled,Selected,Pad02[2];
    std::int32_t Id,Delay,Value,Index; std::uint8_t Pad14[4];
    void* Object; std::uint8_t Flag,Pad21[3];
    std::uint32_t Values[7]; std::uint8_t Active,Pad41[7];
};
FIELD(Record72,Enabled,0); FIELD(Record72,Selected,1); FIELD(Record72,Id,4); FIELD(Record72,Delay,8);
FIELD(Record72,Value,0xc); FIELD(Record72,Index,0x10); FIELD(Record72,Object,0x18);
FIELD(Record72,Flag,0x20); FIELD(Record72,Values,0x24); FIELD(Record72,Active,0x40);
static_assert(sizeof(Record72)==0x48);
struct RecordOwner { std::uint8_t Flag,Pad01[7]; void* Player; std::int32_t Value; std::uint8_t Pad14[4]; Vector<Record72> Records; };
FIELD(RecordOwner,Flag,0); FIELD(RecordOwner,Player,8); FIELD(RecordOwner,Value,0x10); FIELD(RecordOwner,Records,0x18);
void Resize_Records(Vector<Record72>& v,std::int32_t n) {
    if(!n) {
        if(v.Data) { Free(v.Data,v.Flags); v.Flags&=0x80000000u; v.Data=nullptr; v.Count=Capacity(v.Flags); }
    } else {
        const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(n));
        const auto bytes=count*0x48;
        Record72* data;
        if(v.Flags&0x80000000u) {
            if(v.Data) data=static_cast<Record72*>((*reimpl::at<decltype(&HeapReAlloc)>(reimpl::Import::KERNEL32_HeapReAlloc))(Heap(),0,v.Data,static_cast<SIZE_T>(bytes)));
            else data=static_cast<Record72*>((*reimpl::at<decltype(&HeapAlloc)>(reimpl::Import::KERNEL32_HeapAlloc))(Heap(),0,static_cast<SIZE_T>(bytes)));
        } else {
            data=static_cast<Record72*>(reimpl::call<void*>(0x140769c9c,count>UINT64_MAX/0x48?UINT64_MAX:bytes));
            if(data) for(std::uint64_t i=0;i<count;++i) {
                auto& r=data[i]; r.Enabled=0; r.Selected=0; r.Id=-1; r.Delay=500;
                r.Index=-1; r.Object=nullptr; r.Flag=0; r.Active=1;
            }
            if(v.Data) {
                const auto end=n<Capacity(v.Flags)?n:Capacity(v.Flags);
                for(std::int32_t i=0;i<end;++i) {
                    auto& d=data[i]; const auto& s=v.Data[i];
                    d.Enabled=s.Enabled; d.Selected=s.Selected; d.Id=s.Id; d.Delay=s.Delay;
                    d.Value=s.Value; d.Index=s.Index; d.Object=s.Object; d.Flag=s.Flag;
                    for(int j=0;j<7;++j) d.Values[j]=s.Values[j];
                    d.Active=s.Active;
                }
                reimpl::call<void>(0x140769c94,v.Data);
            }
        }
        v.Data=data; v.Flags=(v.Flags&0x80000000u)|(static_cast<std::uint32_t>(n)&0x7fffffffu);
    }
    v.Count=Capacity(v.Flags);
}
}
namespace leaf {
void* Partition_Particles_OC(void* output,void** first,void** last,std::uint8_t comparator) {
    auto* result=static_cast<Partition*>(output);
    void** pivot=first+(last-first)/2;
    using Median=void(*)(void**,void**,void**);
    auto median=reimpl::original<Median>(0x140175300);
    if(last-first-1>40) {
        auto step=(last-first)/8;
        median(first,first+step,first+step*2);
        median(pivot-step,pivot,pivot+step);
        median(last-1-step*2,last-1-step,last-1);
        median(first+step,pivot,last-1-step);
    } else median(first,pivot,last-1);
    (void)comparator; // 140175300 overwrites r9 before reading it.
    void** equal_end=pivot+1;
    while(first<pivot && Key(pivot-1)==Key(pivot)) --pivot;
    if(equal_end<last) {
        auto key=Key(pivot);
        while(equal_end<last && Key(equal_end)==key) ++equal_end;
    }
    void** right=equal_end;
    void** left=pivot;
    for(;;) {
        for(;right<last;++right) {
            const auto key=Key(pivot), candidate=Key(right);
            if(key<candidate) continue;
            if(candidate<key) break;
            if(equal_end!=right) Swap_References(equal_end,right);
            ++equal_end;
        }
        for(;first<left;--left) {
            auto* candidate=left-1;
            const auto key=Key(pivot), value=Key(candidate);
            if(value<key) continue;
            if(key<value) break;
            --pivot;
            if(pivot!=candidate) Swap_References(pivot,candidate);
        }
        if(left==first) {
            if(right==last) { result->First=pivot; result->Last=equal_end; return output; }
            if(equal_end!=right) Swap_References(pivot,equal_end);
            ++equal_end;
            Swap_References(pivot,right); ++pivot; ++right;
        } else {
            --left;
            if(right==last) {
                --pivot;
                if(left!=pivot) Swap_References(left,pivot);
                --equal_end; Swap_References(pivot,equal_end);
            } else { Swap_References(right,left); ++right; }
        }
    }
}
REIMPL_REPLACE(0x1401753c0,leaf::Partition_Particles_OC);

bool Load_Record_Owner_OC(void* self,void* input) {
    auto* owner=static_cast<RecordOwner*>(self);
    auto* reader=static_cast<ChunkReaderClass*>(input);
    auto& v=owner->Records;
    const auto old_capacity=Capacity(v.Flags);
    if(v.Data) { Free(v.Data,v.Flags); v.Flags&=0x80000000u; v.Data=nullptr; v.Count=0; }
    Resize_Records72_NW(&v,old_capacity,0,1);
    std::int32_t player=-1,count=0,index=0;
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if(id==3) { Load_Chunk6_Fields_MU(v.Data+index,reader); ++index; }
        else if(id==4) {
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 0: reader->Read(&owner->Flag,1,nullptr); break;
                case 1: reader->Read(&player,4,nullptr); break;
                case 2: reader->Read(&owner->Value,4,nullptr); break;
                case 5: reader->Read(&count,4,nullptr); break;
                default: break;
                }
                reader->Close_Micro_Chunk();
            }
            Resize_Records(v,count);
        }
        reader->Close_Chunk();
    }
    owner->Player=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),player);
    return true;
}
REIMPL_REPLACE(0x140528bf0,leaf::Load_Record_Owner_OC);
}

namespace leaf {
std::uintptr_t Set_Render_Mode_OC(void* unused,std::uint32_t kind,std::int32_t alternate,std::int32_t cull) {
    const int quality=kind==8 && engine::graphics::Render_Features().Stencil?engine::graphics::Shader_Quality():0;
    return engine::graphics::Begin_Primitive_Mode(kind,alternate,cull,quality);
}
REIMPL_REPLACE(0x140182ac0,leaf::Set_Render_Mode_OC);
}

namespace {
void Clear_Pointers(Vector<void*>& v) {
    foundation::free_dynamic_vector_storage(&v);
}
void Resize_Pointers(Vector<void*>& v,std::int32_t n) {
    leaf::Resize_Pointer_Vector_BV(&v,static_cast<std::uint32_t>(n),0,1);
}
void Append_Pointer(Vector<void*>& v,void* value) {
    auto cap=Capacity(v.Flags);
    if(v.Count>=cap) {
        auto growth=cap/10;
        if(growth<10) growth=10;
        Resize_Pointers(v,static_cast<std::int32_t>(static_cast<std::uint32_t>(cap)+static_cast<std::uint32_t>(growth)));
    }
    v.Data[v.Count]=value; ++v.Count;
}
struct NamedReference { game_stl::String ObjectName,OtherName; void* Object; void* Other; };
FIELD(NamedReference,ObjectName,0); FIELD(NamedReference,OtherName,0x20); FIELD(NamedReference,Object,0x40); FIELD(NamedReference,Other,0x48);
static_assert(sizeof(NamedReference)==0x50);
struct BucketName { std::int32_t Bucket; std::uint8_t Pad04[4]; game_stl::String Name; };
FIELD(BucketName,Bucket,0); FIELD(BucketName,Name,8); static_assert(sizeof(BucketName)==0x28);
// Object-type record fields read by 140330450. Dynamic vectors retain their original vtables.
struct TypeReferences {
    std::uint8_t Pad0000[0x22b0];
    game_stl::Vector<NamedReference> Named[4];
    std::uint8_t Pad2310[0x10]; game_stl::Vector<NamedReference> NamedFifth;
    std::uint8_t Pad2338[0x2730-0x2338];
    game_stl::String* NamesA; std::int32_t CountA; std::uint8_t Pad273c[0xc];
    game_stl::String* NamesB; std::int32_t CountB; std::uint8_t Pad2754[0xc];
    game_stl::String* NamesC; std::int32_t CountC; std::uint8_t Pad276c[4];
    Vector<void*> ResolvedA,ResolvedB,ResolvedC;
    std::uint8_t Pad27b8[0x28d8-0x27b8];
    game_stl::String* NamesD; std::int32_t CountD; std::uint8_t Pad28e4[0xc];
    game_stl::String* NamesE; std::int32_t CountE; std::uint8_t Pad28fc[4];
    Vector<void*> ResolvedD,ResolvedE;
    std::uint8_t Pad2930[0x2b20-0x2930];
    game_stl::Vector<BucketName> BucketNamesA,BucketNamesB;
    Vector<void*> BucketsA[8],BucketsB[8];
};
FIELD(TypeReferences,NamedFifth,0x2320); FIELD(TypeReferences,Named,0x22b0); FIELD(TypeReferences,NamesA,0x2730); FIELD(TypeReferences,CountA,0x2738);
FIELD(TypeReferences,NamesB,0x2748); FIELD(TypeReferences,CountB,0x2750); FIELD(TypeReferences,NamesC,0x2760); FIELD(TypeReferences,CountC,0x2768);
FIELD(TypeReferences,ResolvedA,0x2770); FIELD(TypeReferences,ResolvedB,0x2788); FIELD(TypeReferences,ResolvedC,0x27a0);
FIELD(TypeReferences,NamesD,0x28d8); FIELD(TypeReferences,CountD,0x28e0); FIELD(TypeReferences,NamesE,0x28f0); FIELD(TypeReferences,CountE,0x28f8);
FIELD(TypeReferences,ResolvedD,0x2900); FIELD(TypeReferences,ResolvedE,0x2918);
FIELD(TypeReferences,BucketNamesA,0x2b20); FIELD(TypeReferences,BucketNamesB,0x2b38); FIELD(TypeReferences,BucketsA,0x2b50); FIELD(TypeReferences,BucketsB,0x2c10);
struct TypeTable { std::uint8_t Pad[0x10]; TypeReferences** Data; std::int32_t Count; };
FIELD(TypeTable,Data,0x10); FIELD(TypeTable,Count,0x18);
void Resolve_Names(game_stl::String*& names,std::int32_t& count,Vector<void*>& resolved) {
    Clear_Pointers(resolved);
    for(std::int32_t i=0;i<count;++i) {
        void* object=leaf::Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),names[i].c_str());
        if(object) Append_Pointer(resolved,object);
    }
}
void Copy_Name(game_stl::String& d,const game_stl::String& source) {
    d.Size=0; d.Capacity=0;
    if(source.Size<16) { std::memcpy(d.Buffer,source.c_str(),16); d.Capacity=15; }
    else {
        auto capacity=source.Size|15u;
        if(capacity>INT64_MAX) capacity=INT64_MAX;
        d.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));
        std::memmove(d.Pointer,source.c_str(),static_cast<std::size_t>(source.Size+1)); d.Capacity=capacity;
    }
    d.Size=source.Size;
}
struct Scoped_Reference_Name {
    game_stl::String Value{};
    explicit Scoped_Reference_Name(const game_stl::String& source) { Copy_Name(Value,source); }
    ~Scoped_Reference_Name() { game_stl::Tidy(&Value); }
};
// Allocation handlers may invoke this resolver synchronously. Reject recursion
// before clearing any owner storage retained by the outer allocation.
thread_local bool Resolving_Type_References=false;
struct Type_Reference_Operation {
    Type_Reference_Operation() {
        if(Resolving_Type_References) throw std::logic_error("Type reference resolution is already active");
        Resolving_Type_References=true;
    }
    ~Type_Reference_Operation() { Resolving_Type_References=false; }
};

}
namespace leaf {
void Resolve_Type_References_OC(void* self) {
    Type_Reference_Operation operation;
    auto* table=static_cast<TypeTable*>(self);
    const std::int64_t count=table->Count;
    for(std::int64_t i=0;i<count;++i) {
        auto* t=table->Data[i];
        Resolve_Names(t->NamesD,t->CountD,t->ResolvedD);
        Resolve_Names(t->NamesE,t->CountE,t->ResolvedE);
        Resolve_Names(t->NamesA,t->CountA,t->ResolvedA);
        Resolve_Names(t->NamesB,t->CountB,t->ResolvedB);
        Resolve_Names(t->NamesC,t->CountC,t->ResolvedC);
        for(int j=0;j<8;++j) { Clear_Pointers(t->BucketsA[j]); Clear_Pointers(t->BucketsB[j]); }
        for(auto* r=t->BucketNamesA.First;r!=t->BucketNamesA.Last;++r) {
            const auto bucket=r->Bucket;
            Scoped_Reference_Name scoped(r->Name); auto& name=scoped.Value;
            if(static_cast<std::uint32_t>(bucket)<8) {
                void* value=leaf::Find_Name_Value_Sentinel18(audio::Music_Field<void,0x0>(),&name);
                if(value) Append_Pointer(t->BucketsA[bucket],value);
            }
        }
        for(auto* r=t->BucketNamesB.First;r!=t->BucketNamesB.Last;++r) {
            const auto bucket=r->Bucket;
            Scoped_Reference_Name scoped(r->Name); auto& name=scoped.Value;
            void* value=leaf::Find_Name_Value_Sentinel18(audio::Music_Field<void,0x0>(),&name);
            if(value) Append_Pointer(t->BucketsB[bucket],value); // Original deliberately has no bounds check here.
        }
        // Original processes the fifth vector first, then the preceding four.
        const int order[]={4,0,1,2,3};
        for(int which:order) {
            auto& v=which==4?t->NamedFifth:t->Named[which];
            for(std::uint32_t j=0;j<static_cast<std::uint64_t>(v.Last-v.First);++j) {
                auto* record=v.First+j;
                void* object=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(&record->ObjectName));
                v.First[j].Object=object;
                void* other=Find_Name_Value_Sentinel18_Pointer_Entry(audio::Primary_Sound_Manager_Field<void,0x0>(),&record->OtherName);
                v.First[j].Other=other;
            }
        }
    }
}
REIMPL_REPLACE(0x140330450,leaf::Resolve_Type_References_OC);
}

namespace {
struct Record24 { std::uint32_t Values[6]; };
struct Record16 { std::uint32_t Values[4]; };
FIELD(Record24,Values,0); FIELD(Record16,Values,0); static_assert(sizeof(Record24)==24); static_assert(sizeof(Record16)==16);
struct IdentityOwner { std::uint8_t Pad[0x18]; std::uint8_t Identity; };
FIELD(IdentityOwner,Identity,0x18);
// Microchunk payload owner, original class name unknown; fields are named by serialized value kind.
struct MicroOwner {
    std::uint8_t Pad0[0x8];
    Vector<Record24> Records24;
    Vector<Record16> Records16;
    std::uint8_t Pad38[0x30];
    std::uint32_t Position[4];
    std::uint8_t Pad78[0x20];
    std::uint32_t MicroValue_98;
    std::uint32_t MicroValue_9c;
    std::uint8_t Pada0[0x68];
    Vector<void*> Objects;
    std::uint32_t MicroValue_120;
    std::uint32_t MicroValue_124;
    void* ObjectA;
    std::uint32_t MicroValue_130;
    std::uint8_t Pad134[0x4];
    std::uint32_t MicroValue_138;
    std::uint32_t MicroValue_13c;
    void* ObjectB;
    std::uint32_t MicroValue_148;
    std::uint8_t Pad14c[0x5c];
    std::uint32_t MicroValue_1a8;
    std::uint8_t Pad1ac[0x1d];
    std::uint8_t MicroFlag_1c9;
    std::uint8_t Pad1ca[0x6];
    IdentityOwner* IdentityOwner;
    std::uint32_t MicroValue_1d8;
    std::uint8_t Pad1dc[0x4];
    game_stl::String Text;
    std::uint32_t MicroValue_200;
    std::uint32_t MicroValue_204;
    std::uint32_t MicroValue_208;
    std::uint32_t MicroValue_20c;
    std::uint8_t MicroFlag_210;
    std::uint8_t Pad211[0x7];
    void* ObjectC;
    void* ObjectD;
    std::uint32_t MicroValue_228;
    std::uint32_t MicroValue_22c;
    std::uint32_t MicroValue_230;
    std::uint32_t MicroValue_234;
    std::uint32_t MicroValue_238;
    std::uint8_t Pad23c[0x64];
    std::uint32_t MicroValue_2a0;
    std::uint32_t MicroValue_2a4;
    std::uint8_t Pad2a8[0x20];
    std::uint8_t MicroFlag_2c8;
    std::uint8_t MicroFlag_2c9;
    std::uint8_t Pad2ca[0x16];
    std::uint8_t MicroFlag_2e0;
    std::uint8_t MicroFlag_2e1;
    std::uint8_t MicroFlag_2e2;
    std::uint8_t MicroFlag_2e3;
    std::uint8_t MicroFlag_2e4;
    std::uint8_t Pad2e5[0x3];
    std::uint32_t MicroValue_2e8;
    std::uint32_t MicroValue_2ec;
    std::uint32_t MicroValue_2f0;
    std::uint32_t MicroValue_2f4;
    std::uint32_t MicroValue_2f8;
    std::uint8_t Pad2fc[0x4];
    void* Identity;
    std::uint32_t MicroValue_308;
    std::uint32_t MicroValue_30c;
    std::uint32_t MicroValue_310;
    std::uint32_t MicroValue_314;
    std::uint32_t MicroValue_318;
    std::uint32_t MicroValue_31c;
    std::uint8_t Pad320[0x30];
    std::uint32_t MicroValue_350;
};
FIELD(MicroOwner,Records24,0x8);
FIELD(MicroOwner,Records16,0x20);
FIELD(MicroOwner,Position,0x68);
FIELD(MicroOwner,MicroValue_98,0x98);
FIELD(MicroOwner,MicroValue_9c,0x9c);
FIELD(MicroOwner,Objects,0x108);
FIELD(MicroOwner,MicroValue_120,0x120);
FIELD(MicroOwner,MicroValue_124,0x124);
FIELD(MicroOwner,ObjectA,0x128);
FIELD(MicroOwner,MicroValue_130,0x130);
FIELD(MicroOwner,MicroValue_138,0x138);
FIELD(MicroOwner,MicroValue_13c,0x13c);
FIELD(MicroOwner,ObjectB,0x140);
FIELD(MicroOwner,MicroValue_148,0x148);
FIELD(MicroOwner,MicroValue_1a8,0x1a8);
FIELD(MicroOwner,MicroFlag_1c9,0x1c9);
FIELD(MicroOwner,IdentityOwner,0x1d0);
FIELD(MicroOwner,MicroValue_1d8,0x1d8);
FIELD(MicroOwner,Text,0x1e0);
FIELD(MicroOwner,MicroValue_200,0x200);
FIELD(MicroOwner,MicroValue_204,0x204);
FIELD(MicroOwner,MicroValue_208,0x208);
FIELD(MicroOwner,MicroValue_20c,0x20c);
FIELD(MicroOwner,MicroFlag_210,0x210);
FIELD(MicroOwner,ObjectC,0x218);
FIELD(MicroOwner,ObjectD,0x220);
FIELD(MicroOwner,MicroValue_228,0x228);
FIELD(MicroOwner,MicroValue_22c,0x22c);
FIELD(MicroOwner,MicroValue_230,0x230);
FIELD(MicroOwner,MicroValue_234,0x234);
FIELD(MicroOwner,MicroValue_238,0x238);
FIELD(MicroOwner,MicroValue_2a0,0x2a0);
FIELD(MicroOwner,MicroValue_2a4,0x2a4);
FIELD(MicroOwner,MicroFlag_2c8,0x2c8);
FIELD(MicroOwner,MicroFlag_2c9,0x2c9);
FIELD(MicroOwner,MicroFlag_2e0,0x2e0);
FIELD(MicroOwner,MicroFlag_2e1,0x2e1);
FIELD(MicroOwner,MicroFlag_2e2,0x2e2);
FIELD(MicroOwner,MicroFlag_2e3,0x2e3);
FIELD(MicroOwner,MicroFlag_2e4,0x2e4);
FIELD(MicroOwner,MicroValue_2e8,0x2e8);
FIELD(MicroOwner,MicroValue_2ec,0x2ec);
FIELD(MicroOwner,MicroValue_2f0,0x2f0);
FIELD(MicroOwner,MicroValue_2f4,0x2f4);
FIELD(MicroOwner,MicroValue_2f8,0x2f8);
FIELD(MicroOwner,Identity,0x300);
FIELD(MicroOwner,MicroValue_308,0x308);
FIELD(MicroOwner,MicroValue_30c,0x30c);
FIELD(MicroOwner,MicroValue_310,0x310);
FIELD(MicroOwner,MicroValue_314,0x314);
FIELD(MicroOwner,MicroValue_318,0x318);
FIELD(MicroOwner,MicroValue_31c,0x31c);
FIELD(MicroOwner,MicroValue_350,0x350);

void Init(Record24& r) { for(int i=0;i<5;++i) r.Values[i]=0; r.Values[5]=UINT32_MAX; }
void Init(Record16& r) { r.Values[0]=0; r.Values[1]=0; r.Values[2]=UINT32_MAX; r.Values[3]=UINT32_MAX; }
template<class T> void Resize_Serialized(Vector<T>& v,std::int32_t n) {
    if(!n) foundation::free_dynamic_vector_storage(&v);
    else {
        const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(n));
        T* data;
        if(v.Flags&0x80000000u) {
            if(v.Data) data=static_cast<T*>((*reimpl::at<decltype(&HeapReAlloc)>(reimpl::Import::KERNEL32_HeapReAlloc))(Heap(),0,v.Data,static_cast<SIZE_T>(count*sizeof(T))));
            else data=static_cast<T*>((*reimpl::at<decltype(&HeapAlloc)>(reimpl::Import::KERNEL32_HeapAlloc))(Heap(),0,static_cast<SIZE_T>(count*sizeof(T))));
        } else {
            data=static_cast<T*>(reimpl::call<void*>(0x140769c9c,count>UINT64_MAX/sizeof(T)?UINT64_MAX:count*sizeof(T)));
            if(data) for(std::uint64_t i=0;i<count;++i) Init(data[i]);
            if(v.Data) {
                auto limit=n<Capacity(v.Flags)?n:Capacity(v.Flags);
                for(std::int32_t i=0;i<limit;++i) data[i]=v.Data[i];
                reimpl::call<void>(0x140769c94,v.Data);
            }
        }
        v.Data=data; v.Flags=(v.Flags&0x80000000u)|(static_cast<std::uint32_t>(n)&0x7fffffffu);
    }
    v.Count=Capacity(v.Flags);
}
}
namespace leaf {
std::uint32_t Load_Micro_Owner_OC(void* self,void* input) {
    auto* s=static_cast<MicroOwner*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t success=1; std::int32_t count24=0,count16=0,object_index=-1;
    std::int64_t object_slot=-1;
    std::uint32_t position[4]={}; void* identity=nullptr;
    Clear_Pointers(s->Objects);
    while(reader->Open_Micro_Chunk()) {
        switch(reader->Cur_Micro_Chunk_Id()) {
        case 2: reader->Read(&position[0],4,nullptr); break;
        case 3: reader->Read(&position[2],4,nullptr); break;
        case 0x26: reader->Read(&position[1],4,nullptr); break;
        case 0x27: reader->Read(&position[3],4,nullptr); break;
        case 0x1b: reader->Read(&identity,8,nullptr); break;
        case 0x1d: reader->Read_String(reinterpret_cast<std::string*>(&s->Text),nullptr); break;
        case 0x3b: reader->Read(&count24,4,nullptr); break;
        case 0x48: reader->Read(&count16,4,nullptr); break;
        case 0x42: {
            ++object_index; ++object_slot;
            const auto n=static_cast<std::int32_t>(static_cast<std::uint32_t>(object_index)+1u);
            Resize_Pointers(s->Objects,n); s->Objects.Count=Capacity(s->Objects.Flags);
            [[fallthrough]];
        }
        case UINT32_MAX: {
            void** data=s->Objects.Data; std::int32_t id=-1;
            success &=static_cast<std::uint8_t>(reader->Read(&id,4,nullptr));
            void* object=id?reimpl::original<void*(*)(void*,std::int32_t)>(0x140407db0)(foundation::Type_Directory_Field<void,0x0>(),id):nullptr;
            data[object_slot]=object; break;
        }
        case 0x19: {
            std::int32_t id=0; success &=static_cast<std::uint8_t>(reader->Read(&id,4,nullptr));
            s->ObjectA=id?reimpl::original<void*(*)(void*,std::int32_t)>(0x140407db0)(foundation::Type_Directory_Field<void,0x0>(),id):nullptr; break;
        }
        case 0x1a: {
            std::int32_t id=0; success &=static_cast<std::uint8_t>(reader->Read(&id,4,nullptr));
            s->ObjectB=id?reimpl::original<void*(*)(void*,std::int32_t)>(0x140407db0)(foundation::Type_Directory_Field<void,0x0>(),id):nullptr; break;
        }
        case 0x3e: {
            std::int32_t id=0; success &=static_cast<std::uint8_t>(reader->Read(&id,4,nullptr));
            s->ObjectC=id?reimpl::original<void*(*)(void*,std::int32_t)>(0x140407db0)(foundation::Type_Directory_Field<void,0x0>(),id):nullptr; break;
        }
        case 0x3f: {
            std::int32_t id=0; success &=static_cast<std::uint8_t>(reader->Read(&id,4,nullptr));
            s->ObjectD=id?reimpl::original<void*(*)(void*,std::int32_t)>(0x140407db0)(foundation::Type_Directory_Field<void,0x0>(),id):nullptr; break;
        }
        case 0x7: reader->Read(&s->MicroValue_130,4,nullptr); break;
        case 0x8: reader->Read(&s->MicroValue_120,4,nullptr); break;
        case 0x9: reader->Read(&s->MicroValue_124,4,nullptr); break;
        case 0xc: reader->Read(&s->MicroValue_148,4,nullptr); break;
        case 0xd: reader->Read(&s->MicroValue_138,4,nullptr); break;
        case 0xe: reader->Read(&s->MicroValue_13c,4,nullptr); break;
        case 0x12: reader->Read(&s->MicroValue_98,4,nullptr); break;
        case 0x14: reader->Read(&s->MicroValue_9c,4,nullptr); break;
        case 0x15: reader->Read(&s->MicroValue_1a8,4,nullptr); break;
        case 0x1c: reader->Read(&s->MicroValue_1d8,4,nullptr); break;
        case 0x1e: reader->Read(&s->MicroValue_200,4,nullptr); break;
        case 0x1f: reader->Read(&s->MicroValue_204,4,nullptr); break;
        case 0x21: reader->Read(&s->MicroValue_228,4,nullptr); break;
        case 0x22: reader->Read(&s->MicroValue_22c,4,nullptr); break;
        case 0x25: reader->Read(&s->MicroValue_238,4,nullptr); break;
        case 0x30: reader->Read(&s->MicroValue_230,4,nullptr); break;
        case 0x31: reader->Read(&s->MicroValue_234,4,nullptr); break;
        case 0x36: reader->Read(&s->MicroValue_2a0,4,nullptr); break;
        case 0x4d: reader->Read(&s->MicroValue_208,4,nullptr); break;
        case 0x4e: reader->Read(&s->MicroValue_20c,4,nullptr); break;
        case 0x53: reader->Read(&s->MicroValue_2e8,4,nullptr); break;
        case 0x54: reader->Read(&s->MicroValue_2ec,4,nullptr); break;
        case 0x58: reader->Read(&s->MicroValue_308,4,nullptr); break;
        case 0x59: reader->Read(&s->MicroValue_30c,4,nullptr); break;
        case 0x5a: reader->Read(&s->MicroValue_310,4,nullptr); break;
        case 0x5b: reader->Read(&s->MicroValue_314,4,nullptr); break;
        case 0x5c: reader->Read(&s->MicroValue_318,4,nullptr); break;
        case 0x5d: reader->Read(&s->MicroValue_31c,4,nullptr); break;
        case 0x65: reader->Read(&s->MicroValue_2f0,4,nullptr); break;
        case 0x66: reader->Read(&s->MicroValue_350,4,nullptr); break;
        case 0x67: reader->Read(&s->MicroValue_2f4,4,nullptr); break;
        case 0x68: reader->Read(&s->MicroValue_2f8,4,nullptr); break;
        case 0x6b: reader->Read(&s->MicroValue_2a4,4,nullptr); break;
        case 0x11: reader->Read(&s->MicroFlag_1c9,1,nullptr); break;
        case 0x2f: reader->Read(&s->MicroFlag_2c8,1,nullptr); break;
        case 0x35: reader->Read(&s->MicroFlag_210,1,nullptr); break;
        case 0x3c: reader->Read(&s->MicroFlag_2c9,1,nullptr); break;
        case 0x4c: reader->Read(&s->MicroFlag_2e0,1,nullptr); break;
        case 0x51: reader->Read(&s->MicroFlag_2e2,1,nullptr); break;
        case 0x52: reader->Read(&s->MicroFlag_2e3,1,nullptr); break;
        case 0x6a: reader->Read(&s->MicroFlag_2e4,1,nullptr); break;
        case 0x6c: reader->Read(&s->MicroFlag_2e1,1,nullptr); break;
        case 0x55: {
            std::int32_t value=0; success &=static_cast<std::uint8_t>(reader->Read(&value,4,nullptr));
            if(value) s->MicroValue_2f4=3; break;
        }
        case 0x56: {
            std::int32_t value=0; success &=static_cast<std::uint8_t>(reader->Read(&value,4,nullptr));
            if(value>0) s->MicroValue_2f8=3; else if(value<0) s->MicroValue_2f8=UINT32_MAX; break;
        }
        case 0x57:
            success &=static_cast<std::uint8_t>(reader->Read(&s->Identity,8,nullptr));
            if(s->Identity) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&s->Identity),reinterpret_cast<std::uint64_t>(s->Identity),0,0);
            break;
        default: break;
        }
        reader->Close_Micro_Chunk();
    }
    Resize_Serialized(s->Records24,count24);
    Resize_Serialized(s->Records16,count16);
    foundation::register_saved_identity(reinterpret_cast<std::uint64_t>(identity),reinterpret_cast<std::uint64_t>(s->IdentityOwner?&s->IdentityOwner->Identity:nullptr));
    for(int i=0;i<4;++i) s->Position[i]=position[i];
    return success;
}
REIMPL_REPLACE(0x1404b92e0,leaf::Load_Micro_Owner_OC);
}

namespace {
struct FleetType { std::uint8_t Pad[0x64c]; float Radius; };
FIELD(FleetType,Radius,0x64c);
struct FleetLinkType { std::uint8_t Pad[0x2c9]; std::uint8_t Blocks; };
FIELD(FleetLinkType,Blocks,0x2c9);
struct Route { std::uint8_t Pad[0x80]; std::uint32_t Index; std::uint8_t Pad84[0x34]; std::uint32_t* First; std::uint32_t* Last; };
FIELD(Route,Index,0x80); FIELD(Route,First,0xb8); FIELD(Route,Last,0xc0);
struct FleetObject;
struct FleetData { std::uint8_t Pad[0x50]; FleetObject* Target; };
FIELD(FleetData,Target,0x50);
struct FleetObject {
    std::uint8_t Pad[0x58]; std::int32_t Owner;
    std::uint8_t Pad5c[0x1c]; float X,Y,Z;
    std::uint8_t Pad84[0x24]; Route* Path;
    std::uint8_t Padb0[8]; FleetLinkType* LinkType; FleetData* Fleet;
    std::uint8_t Padc8[0x1d0]; FleetType* Type;
    std::uint8_t Pad2a0[0x10]; void* Attached;
    std::uint8_t Pad2b8[0x7d]; std::int8_t InterfaceIndex;
};
FIELD(FleetObject,Owner,0x58); FIELD(FleetObject,X,0x78); FIELD(FleetObject,Y,0x7c); FIELD(FleetObject,Z,0x80);
FIELD(FleetObject,Path,0xa8); FIELD(FleetObject,LinkType,0xb8); FIELD(FleetObject,Fleet,0xc0); FIELD(FleetObject,Type,0x298); FIELD(FleetObject,Attached,0x2b0); FIELD(FleetObject,InterfaceIndex,0x335);
struct FleetBehavior { std::uint8_t Pad[0x28]; FleetObject* Object; };
FIELD(FleetBehavior,Object,0x28);
struct Player { std::uint8_t Pad[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x318]; std::int32_t Mode; };
FIELD(Player,Id,0x4c); FIELD(Player,Mode,0x368);
struct RegistryOwner { std::uint8_t Pad[0x18]; void* Registry; };
FIELD(RegistryOwner,Registry,0x18);
void* Registry() { return static_cast<RegistryOwner*>(leaf::Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0))->Registry; }
void* Player_By_Id(std::int32_t id) { return collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id); }
FleetObject* Route_Object(FleetBehavior* behavior,bool previous) {
    auto* object=behavior->Object;
    if(!object || !object->Path) return nullptr;
    auto* path=object->Path;
    if(path->Last-path->First==0 || (previous && path->Index==0)) return nullptr;
    const std::uint32_t index=path->Index-(previous?1u:0u);
    const auto id=path->First[index];
    auto* result=static_cast<FleetObject*>(::collision::Find_Object_By_Id(Registry(),id));
    return result && result->InterfaceIndex!=-1?result:nullptr;
}
}
namespace leaf {
bool FleetBehaviorClass_Check_Proximity_OC(void* self,void* player) {
    auto* s=static_cast<FleetBehavior*>(self); auto* p=static_cast<Player*>(player);
    if(player!=Current_Pointer(::players::Primary_Field<void>())) return true;
    FleetData* fleet=s->Object->Fleet;
    if(!fleet || s->Object->Attached) return false;
    if(s->Object->Owner==p->Id || p->Mode==1) return true;
    auto* related=static_cast<FleetObject*>(gameobject::Fleet_Next_Path_Object(self,s->Object));
    if(!static_cast<std::uint8_t>(Get_Object_Gate(s->Object)) && related && Player_By_Id(related->Owner)==player) return true;
    Vector<void*> contained; engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers);
    contained.Data=nullptr; contained.Count=0; contained.Flags=0x80000000u;
    Append_Contained_Objects_CF(s->Object,&contained,1);
    auto free_local=[](void* data,std::uint32_t flags) { if(flags&0x80000000u) HeapFree(GetProcessHeap(),0,data); else foundation::Deallocate(data); };
    auto finish=[&](bool result) { if(contained.Data) free_local(contained.Data,contained.Flags); return result; };
    for(std::int32_t i=0;i<contained.Count;++i) {
        auto* object=static_cast<FleetObject*>(contained.Data[i]);
        if(object && Has_Super_Category_NF(object->Type)==true) return finish(true);
    }
    if(static_cast<std::uint8_t>(Get_Object_Gate(s->Object))==1) return finish(false);
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 28 Get_Mode: Galactic 14017d070, Land 14018ceb0,
    // Space 14018cec0 all take only this and return int32 in EAX.
    const auto mode_id=mode?Slot<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(mode_id!=0) return finish(false);
    auto* source=reinterpret_cast<Vector<void*>*>(Collect_Objects_By_Owner_Id(Registry(),p->Id));
    if(!source) return finish(false);
    Vector<void*> candidates; candidates.Data=nullptr; candidates.Count=0; candidates.Flags=0x80000000u;
    // In the self-assignment edge case the original leaves the temporary empty.
    if(&candidates!=source) {
        candidates.Flags=source->Flags;
        auto capacity=Capacity(candidates.Flags);
        if(capacity) {
            const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity));
            candidates.Flags=(candidates.Flags&0x80000000u)|(static_cast<std::uint32_t>(capacity)&0x7fffffffu);
            if(candidates.Flags&0x80000000u) candidates.Data=static_cast<void**>(HeapAlloc(GetProcessHeap(),0,static_cast<SIZE_T>(n*8)));
            else candidates.Data=static_cast<void**>(foundation::Allocate(n>UINT64_MAX/8?UINT64_MAX:n*8));
            for(std::int32_t i=0;i<source->Count;++i) candidates.Data[i]=source->Data[i];
            candidates.Count=source->Count;
        }
    }
    if(::players::Find_First_Player_With_Flag(::players::Primary_Field<void>())) {
        float point[6]; // rsp+40..58, up to the next local in the original frame.
        point[0]=0.0f; point[1]=0.0f; point[2]=0.0f;
        auto* extra=static_cast<Vector<void*>*>(Filter_Objects_KX(Registry(),3,-1,-1,point,0.0f,INT32_MAX,-1));
        if(extra) for(std::int32_t i=0;i<extra->Count;++i) {
            auto* object=extra->Data[i];
            if(object && Int32_2F4_Of_Sub_B8_Or_Minus1(object)==5) Append_Pointer(candidates,object);
        }
    }
    bool result=false;
    const auto count=candidates.Count;
    for(std::int32_t i=0;i<count;++i) {
        auto* object=static_cast<FleetObject*>(candidates.Data[i]);
        if(!object || Int32_2F4_Of_Sub_B8_Or_Minus1(object)==0) continue;
        const auto kind=Int32_2F4_Of_Sub_B8_Or_Minus1(object);
        auto* own=s->Object;
        const float dx=own->X-object->X,dy=own->Y-object->Y,dz=own->Z-object->Z;
        const float distance=(dx*dx+dy*dy)+dz*dz;
        const float radius=kind==5?*engine::config::Game_Constants_Field<float,0x11f7c>():object->Type->Radius;
        if(!(distance<radius*radius)) continue;
        bool blocks=false;
        if(Player_By_Id(own->Owner) &&  ::players::Control_Source_Present<bool, void*>(Player_By_Id(s->Object->Owner))) {
            auto* target=fleet->Target;
            blocks=target && target->LinkType && target->LinkType->Blocks==1;
        } else {
            auto* previous=Route_Object(s,true);
            auto* current=Route_Object(s,false);
            auto* a=previous?previous->LinkType:nullptr;
            auto* b=current?current->LinkType:nullptr;
            blocks=(a && a->Blocks!=0) || (b && b->Blocks!=0);
        }
        if(blocks) { result=true; break; }
    }
    if(candidates.Data) free_local(candidates.Data,candidates.Flags);
    return finish(result);
}
REIMPL_REPLACE(0x140433090,leaf::FleetBehaviorClass_Check_Proximity_OC);
}
