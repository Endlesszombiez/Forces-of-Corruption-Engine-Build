#include "game/render/frame_handoff.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/terrain_source_grid.hpp"
#include "game/render/window_state.hpp"
#include "game/render/device_state.hpp"
#include "game/threading/thread_identity.hpp"
// Recovery group og. Original names are unknown where RTTI is unavailable.
#include "core/hook.hpp"
#include "game/leaf/leaf_og/leaf_api_og.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/net/bit_stream.hpp"
#include "game/net/float_quantizer.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include "game/render/texture_pipeline.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <immintrin.h>
#include <limits>
namespace {
template<class F> F Slot(void* p,std::size_t n) { return (*static_cast<F**>(p))[n]; }
template<class F> F Import(reimpl::Import va) { return *reimpl::at<F>(va); }
using RefFn=std::uint32_t(*)(void*);
using DeleteFn=void*(*)(void*,std::uint32_t);
void* Heap() { return Import<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap)(); }
void* Heap_Allocate(std::uint64_t bytes) { return Import<LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc)(Heap(),0,bytes); }
void* Heap_Reallocate(void* p,std::uint64_t bytes) { return Import<LPVOID(WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc)(Heap(),0,p,bytes); }
void* Allocate(std::uint64_t bytes) { return reimpl::call<void*>(0x140769c9c,bytes); }
std::uint64_t Array_Bytes(std::uint64_t count,std::uint64_t stride,std::uint64_t cookie=0) {
    const auto max=(std::numeric_limits<std::uint64_t>::max)();
    if(count>max/stride) return max;
    const auto bytes=count*stride;
    return bytes>max-cookie?max:bytes+cookie;
}
struct Array { void* VTable; void* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(Array)==0x18);
static_assert(offsetof(Array,VTable)==0);
static_assert(offsetof(Array,Data)==8);
static_assert(offsetof(Array,Count)==0x10);
static_assert(offsetof(Array,Capacity)==0x14);
std::int32_t Capacity(const Array& a) { return static_cast<std::int32_t>(a.Capacity<<1)>>1; }
// alParticles: constructor 14015e2d0; +118 points to its particle definition.
struct ParticleDefinition { std::uint8_t Unknown[0x410]; std::int32_t SortOrder; };
static_assert(offsetof(ParticleDefinition,SortOrder)==0x410);
struct Particles { void* VTable; std::uint8_t Unknown08[0x110]; ParticleDefinition* Definition; };
static_assert(offsetof(Particles,VTable)==0);
static_assert(offsetof(Particles,Definition)==0x118);
// alParticles slots 0/1, 1401f92b0/1401f92c0: uint32 AddRef/Release(self).
void AddRef(Particles* p) { Slot<RefFn>(p,0)(p); }
void Release(Particles* p) { Slot<RefFn>(p,1)(p); }
void Assign(Particles** dst,Particles** src) {
    if(*dst==*src) return;
    if(*dst) Release(*dst);
    *dst=*src; if(*dst) AddRef(*dst);
}
struct Float4 { float Values[4]; };
static_assert(sizeof(Float4)==0x10);
static_assert(offsetof(Float4,Values)==0);
struct Cookie { std::uint64_t Count; Float4 Values[1]; };
static_assert(offsetof(Cookie,Count)==0);
static_assert(offsetof(Cookie,Values)==8);
Float4* Allocate_Colors(std::uint64_t count) {
    auto* block=static_cast<Cookie*>(Allocate(Array_Bytes(count,16,8)));
    if(!block) return nullptr;
    block->Count=count; auto* values=block->Values;
    for(std::uint64_t i=0;i<count;++i) Float4_Set_One(values[i].Values);
    return values;
}
}
namespace leaf {
void* Insertion_Sort_Particles_OG(void* begin,void* end) {
    auto** first=static_cast<Particles**>(begin); auto** last=static_cast<Particles**>(end);
    if(first==last || first+1==last) return end;
    for(auto** next=first+1;next!=last;++next) {
        auto* value=*next; if(value) AddRef(value);
        auto** hole=next;
        if(value->Definition->SortOrder<(*first)->Definition->SortOrder) {
            do { Assign(hole,hole-1); --hole; } while(hole!=first);
        } else {
            while(value->Definition->SortOrder<(*(hole-1))->Definition->SortOrder) { Assign(hole,hole-1); --hole; }
        }
        if(*hole!=value) { if(*hole) Release(*hole); *hole=value; AddRef(value); }
        Release(value);
    }
    return end;
}
REIMPL_REPLACE(0x140174f60,leaf::Insertion_Sort_Particles_OG);
void Make_Particles_Heap_OG(void* begin,void* end) {
    auto** first=static_cast<Particles**>(begin); auto** last=static_cast<Particles**>(end);
    const auto count=last-first; auto parent=count>>1; if(parent<=0) return;
    const auto bottom=(count-1)>>1;
    do {
        auto* value=first[parent-1]; --parent; if(value) AddRef(value);
        auto hole=parent;
        while(hole<bottom) {
            const auto right=hole*2+2,left=right-1;
            const auto child=first[right]->Definition->SortOrder>=first[left]->Definition->SortOrder?right:left;
            Assign(first+hole,first+child); hole=child;
        }
        if(hole==bottom && !(count&1)) { Assign(first+hole,first+count-1); hole=count-1; }
        while(parent<hole) {
            const auto above=(hole-1)>>1;
            if(first[above]->Definition->SortOrder>=value->Definition->SortOrder) break;
            Assign(first+hole,first+above); hole=above;
        }
        if(first[hole]!=value) { if(first[hole]) Release(first[hole]); first[hole]=value; if(value) AddRef(value); }
        if(value) Release(value);
    } while(parent>0);
}
REIMPL_REPLACE(0x140175110,leaf::Make_Particles_Heap_OG);
std::uint64_t Find_Media_File_OG(char* output,std::int32_t capacity,const char* filename) {
    char basename[0x110]; char* filepart=nullptr;
    if(!filename || !output || capacity<1) return 0x80070057u;
    const auto copy=Import<LPSTR(WINAPI*)(LPSTR,LPCSTR)>(reimpl::Import::KERNEL32_lstrcpyA);
    copy(output,""); copy(basename,"");
    const auto length=Import<DWORD(WINAPI*)(LPCSTR,DWORD,LPSTR,LPSTR*)>(reimpl::Import::KERNEL32_GetFullPathNameA)(filename,static_cast<DWORD>(capacity),output,&filepart);
    if(!length || capacity<=static_cast<std::int32_t>(length)) return 0x80004005u;
    if(filepart) Import<LPSTR(WINAPI*)(LPSTR,LPCSTR,int)>(reimpl::Import::KERNEL32_lstrcpynA)(basename,filepart,0x104);
    const auto open=Import<HANDLE(WINAPI*)(LPCSTR,DWORD,DWORD,LPSECURITY_ATTRIBUTES,DWORD,DWORD,HANDLE)>(reimpl::Import::KERNEL32_CreateFileA);
    const auto close=Import<BOOL(WINAPI*)(HANDLE)>(reimpl::Import::KERNEL32_CloseHandle);
    auto handle=open(output,0x80000000u,1,nullptr,3,0,nullptr);
    if(handle!=INVALID_HANDLE_VALUE) { close(handle); return 0; }
    handle=open(basename,0x80000000u,1,nullptr,3,0,nullptr);
    if(handle!=INVALID_HANDLE_VALUE) {
        reimpl::original<char*(*)(char*,const char*,std::uint64_t)>(0x140783a84)(output,basename,static_cast<std::uint64_t>(capacity));
        output[capacity-1]=0; close(handle); return 0;
    }
    const auto result=Find_DirectX_SDK_Media_CT(output,capacity);
    if(static_cast<std::int32_t>(result)<0) return result;
    const auto len=Import<int(WINAPI*)(LPCSTR)>(reimpl::Import::KERNEL32_lstrlenA);
    const auto output_length=len(output); const auto name_length=len(basename);
    if(static_cast<std::int32_t>(static_cast<std::uint32_t>(output_length)+static_cast<std::uint32_t>(name_length))>=capacity) return 0x80070057u;
    Import<LPSTR(WINAPI*)(LPSTR,LPCSTR)>(reimpl::Import::KERNEL32_lstrcatA)(output,basename);
    handle=open(output,0x80000000u,1,nullptr,3,0,nullptr);
    if(handle!=INVALID_HANDLE_VALUE) { close(handle); return 0; }
    reimpl::original<char*(*)(char*,const char*,std::uint64_t)>(0x140783a84)(output,filename,static_cast<std::uint64_t>(capacity));
    output[capacity-1]=0; return 0x80070002u;
}
REIMPL_REPLACE(0x1401a6be0,leaf::Find_Media_File_OG);
void Resize_Color_Array_OG(void* self,std::uint32_t requested,std::uint8_t set_count,std::uint8_t preserve) {
    auto* a=static_cast<Array*>(self);
    if(!requested) Clear_Record16_Array_OE(self);
    else {
        const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(requested)));
        if(!a->Data) {
            a->Data=(a->Capacity&0x80000000u)?Heap_Allocate(count*16):Allocate_Colors(count);
            a->Capacity=(a->Capacity&0x80000000u)|(requested&0x7fffffffu); a->Count=0;
        } else {
            Float4* buffer;
            if(a->Capacity&0x80000000u) buffer=static_cast<Float4*>(Heap_Reallocate(a->Data,count*16));
            else {
                buffer=Allocate_Colors(count);
                if(preserve) for(std::int32_t i=0,n=(std::min)(static_cast<std::int32_t>(requested),Capacity(*a));i<n;++i) buffer[i]=static_cast<Float4*>(a->Data)[i];
                auto* first=static_cast<Float4*>(a->Data);
                if(first) {
                    auto* cookie=reinterpret_cast<Cookie*>(reinterpret_cast<std::uint64_t*>(first)-1);
                    auto* current=first+cookie->Count;
                    for(auto n=cookie->Count;n;--n) { --current;  }
                    reimpl::call<void>(0x140769ca4,cookie,cookie->Count*16+8);
                }
            }
            a->Data=buffer; a->Capacity=(a->Capacity&0x80000000u)|(requested&0x7fffffffu);
            a->Count=(std::min)(a->Count,static_cast<std::int32_t>(requested));
        }
    }
    if(set_count) a->Count=Capacity(*a);
}
REIMPL_REPLACE(0x140297b20,leaf::Resize_Color_Array_OG);
} // namespace leaf

namespace {
// alTerrain: fields from 140131980; renderer constructed by 14018e060.
struct Terrain {
    std::uint8_t Unknown00[0x10]; std::int32_t Width,Height;
    Array Colors,Indices; std::uint8_t Unknown48[0x38]; std::uint8_t Dirty;
    std::uint8_t Unknown81[0x57]; void* Renderer;
};
static_assert(offsetof(Terrain,Width)==0x10);
static_assert(offsetof(Terrain,Height)==0x14);
static_assert(offsetof(Terrain,Colors)==0x18);
static_assert(offsetof(Terrain,Indices)==0x30);
static_assert(offsetof(Terrain,Dirty)==0x80);
static_assert(offsetof(Terrain,Renderer)==0xd8);
std::int32_t Grid_Size(std::int32_t n) {
    float x=static_cast<float>(n)*0.032258064f; // 1408190f4
    auto i=_mm_cvttss_si32(_mm_set_ss(x));
    if(i!=(-2147483647-1) && static_cast<float>(i)!=x) {
        const auto sign=static_cast<std::uint32_t>(_mm_movemask_ps(_mm_set1_ps(x)))&1;
        i=static_cast<std::int32_t>(static_cast<std::uint32_t>(i)+(sign^1)); x=static_cast<float>(i);
    }
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(x)))*31u+1);
}
struct RenderWindow { std::uint8_t Unknown[0x30]; IDirect3DSwapChain9* SwapChain; };
static_assert(offsetof(RenderWindow,SwapChain)==0x30);
// ID3DXBuffer returned by D3DXCreateBuffer: slots 2 Release,
// 3 GetBufferPointer, 4 GetBufferSize.
using BufferSize=std::uint32_t(*)(void*);
using BufferPointer=void*(*)(void*);
struct Weather {
    std::uint8_t Enabled; std::uint8_t Unknown01[3]; std::uint32_t State;
    std::uint8_t Unknown08[0x28]; std::uint8_t Active; std::uint8_t Unknown31[3];
    std::int32_t Index; std::uint32_t Counter; std::uint8_t Unknown3c[4];
    std::uint64_t Current[3]; std::uint32_t Flags; std::uint8_t Unknown5c[4];
    Array Intermittent,Loop,Ambient; Array First[5]; Array Second[5]; std::uint64_t Tail[16];
};
static_assert(offsetof(Weather,Enabled)==0);
static_assert(offsetof(Weather,State)==4);
static_assert(offsetof(Weather,Active)==0x30);
static_assert(offsetof(Weather,Index)==0x34);
static_assert(offsetof(Weather,Counter)==0x38);
static_assert(offsetof(Weather,Current)==0x40);
static_assert(offsetof(Weather,Flags)==0x58);
static_assert(offsetof(Weather,Intermittent)==0x60);
static_assert(offsetof(Weather,Loop)==0x78);
static_assert(offsetof(Weather,Ambient)==0x90);
static_assert(offsetof(Weather,First)==0xa8);
static_assert(offsetof(Weather,Second)==0x120);
static_assert(offsetof(Weather,Tail)==0x198);
}
namespace leaf {
std::uintptr_t alTerrain_Resize_Grid_OG(void* self,std::int32_t x,std::int32_t y) {
    return engine::graphics::Resize_Terrain_Source_Grid_With_Shared_Quality(self,x,y);
}
REIMPL_REPLACE(0x140131980,leaf::alTerrain_Resize_Grid_OG);
std::uintptr_t Capture_Back_Buffer_OG(void** output,std::uint32_t* size) {
    *output=nullptr;*size=0;
    const auto status=engine::graphics::frames::Readback();
    if(FAILED(status))return static_cast<std::uint32_t>(status);
    auto* window=*engine::graphics::Current_Window_Field<RenderWindow*>();
    auto* device=*engine::graphics::Device_Field<IDirect3DDevice9*>();
    IDirect3DSurface9* surface=nullptr;
    HRESULT hr=window&&window->SwapChain?window->SwapChain->GetBackBuffer(0,D3DBACKBUFFER_TYPE_MONO,&surface):device->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&surface);
    if(FAILED(hr)||!surface)return static_cast<std::uint32_t>(hr);
    using SaveSurface=HRESULT(WINAPI*)(void**,int,IDirect3DSurface9*,const PALETTEENTRY*,const RECT*);
    using SaveTexture=HRESULT(WINAPI*)(void**,int,IDirect3DBaseTexture9*,const PALETTEENTRY*);
    // D3DX allocates the output buffers; creating buffers before these calls
    // would lose the previous references. Both images retain the BMP format.
    void* buffer=nullptr;
    hr=(*reimpl::at<SaveSurface>(reimpl::Import::d3dx9_43_D3DXSaveSurfaceToFileInMemory))(&buffer,0,surface,nullptr,nullptr);
    surface->Release();
    if(FAILED(hr)||!buffer){if(buffer)Slot<RefFn>(buffer,2)(buffer);return static_cast<std::uint32_t>(hr);}
    IDirect3DTexture9* texture=nullptr;
    hr=engine::graphics::Decode_Texture_2D(device,Slot<BufferPointer>(buffer,3)(buffer),Slot<BufferSize>(buffer,4)(buffer),256,256,1,0,D3DFMT_UNKNOWN,D3DPOOL_SYSTEMMEM,0xffffffffu,0xffffffffu,0,nullptr,nullptr,&texture);
    Slot<RefFn>(buffer,2)(buffer);
    if(FAILED(hr)||!texture){if(texture)texture->Release();return static_cast<std::uint32_t>(hr);}
    void* encoded=nullptr;
    hr=(*reimpl::at<SaveTexture>(reimpl::Import::d3dx9_43_D3DXSaveTextureToFileInMemory))(&encoded,0,texture,nullptr);
    texture->Release();
    if(FAILED(hr)||!encoded){if(encoded)Slot<RefFn>(encoded,2)(encoded);return static_cast<std::uint32_t>(hr);}
    const auto count=Slot<BufferSize>(encoded,4)(encoded);void* result=nullptr;
    try{result=Allocate(count);std::memcpy(result,Slot<BufferPointer>(encoded,3)(encoded),count);}catch(...){Slot<RefFn>(encoded,2)(encoded);throw;}
    Slot<RefFn>(encoded,2)(encoded);*output=result;*size=count;return 0;
}
REIMPL_REPLACE(0x140178df0,leaf::Capture_Back_Buffer_OG);
void Clear_Weather_State_OG(void* self) {
    audio::Clear_Weather_Audio(*static_cast<audio::Weather_Audio_Manager*>(self));
}
REIMPL_REPLACE(0x140324200,leaf::Clear_Weather_State_OG);
} // namespace leaf

namespace {
struct NetworkRecord { std::uint32_t Kind; float Value; Array Objects; std::uint32_t State,Mode,Flags; std::uint8_t Unknown2c[4]; Array Others; game_stl::String Name; };
static_assert(offsetof(NetworkRecord,Kind)==0);
static_assert(offsetof(NetworkRecord,Value)==4);
static_assert(offsetof(NetworkRecord,Objects)==8);
static_assert(offsetof(NetworkRecord,State)==0x20);
static_assert(offsetof(NetworkRecord,Mode)==0x24);
static_assert(offsetof(NetworkRecord,Flags)==0x28);
static_assert(offsetof(NetworkRecord,Others)==0x30);
static_assert(offsetof(NetworkRecord,Name)==0x48);
struct Interpolator { void* VTable; std::uint8_t Valid; std::uint8_t Unknown09[7]; game_stl::Vector<std::uint64_t> Points; };
static_assert(sizeof(Interpolator)==0x28);
static_assert(offsetof(Interpolator,VTable)==0);
static_assert(offsetof(Interpolator,Valid)==8);
static_assert(offsetof(Interpolator,Points)==0x10);
// SlicerAbilityClass, constructor 140618470 installs LinearInterpolator at
// +1a8/+1d0/+1f8. Slot 1 is 1402c7460(self,float,float).
struct Slicer {
    std::uint8_t Unknown00[0x18]; game_stl::String Name; std::uint8_t Unknown38[4];
    std::int32_t Activation; std::uint8_t Unknown40; std::uint8_t Despawn;
    std::uint8_t Unknown42[0x136]; Array MinTimes,MaxTimes; Interpolator Curves[3];
};
static_assert(offsetof(Slicer,Name)==0x18);
static_assert(offsetof(Slicer,Activation)==0x3c);
static_assert(offsetof(Slicer,Despawn)==0x41);
static_assert(offsetof(Slicer,MinTimes)==0x178);
static_assert(offsetof(Slicer,MaxTimes)==0x190);
static_assert(offsetof(Slicer,Curves)==0x1a8);
}
namespace leaf {
std::uint32_t Read_Network_Record_OG(void* self,void* stream) {
    if(!stream) return 0;
    auto* s=static_cast<BitStreamClass*>(stream); auto* p=static_cast<NetworkRecord*>(self);
    if(!s->Can_Read_Bits(4+8))return 0;
    p->Kind=s->Read_Bits(4);
    if(!s->Read_String(*reinterpret_cast<std::string*>(&p->Name)))return 0;
    if(!s->Can_Read_Bits(net::Event_Quantizers()[8].Bits+4+6+8+3+3))return 0;
    p->Value=Read_Quantized_Field(s,8);
    const auto mission=s->Read_Bits(4);
    p->Mode=mission==15 ? 0xffffffffu : mission; // -1 is stored in four bits.
    p->Flags=s->Read_Bits(6);
    p->State=s->Read_Bits(8);
    const auto count=s->Read_Bits(3);
    const auto other_count=s->Read_Bits(3);
    if(!s->Can_Read_Bits(32*(count+other_count)))return 0;
    auto read_types=[&](Array& types,std::uint32_t size) {
        foundation::free_dynamic_vector_storage(&types);
        if(size) Resize_Pointer_Vector_BV(&types,size,0,0);
        for(std::uint32_t i=0;i<size;++i) {
            const auto id=s->Read_Bits(32);
            void* type=id?Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),id):nullptr;
            if(id&&!type)return false;
            static_cast<void**>(types.Data)[types.Count++]=type;
        }
        return true;
    };
    return read_types(p->Objects,count)&&read_types(p->Others,other_count);
}
REIMPL_REPLACE(0x140523010,leaf::Read_Network_Record_OG);
std::uintptr_t SlicerAbilityClass_Validate_OG(void* self) {
    auto* p=static_cast<Slicer*>(self); Validate_Special_Ability_NT(self);
    auto good=static_cast<std::uint8_t>(Validate_Respawn_Times_CS(self,&p->MinTimes,"Min_Respawn_Time_Per_Tech_Level"))&1u;
    good&=static_cast<std::uint8_t>(Validate_Respawn_Times_CS(self,&p->MaxTimes,"Max_Respawn_Time_Per_Tech_Level"));
    std::uintptr_t result=0;
    auto warn=[&](const char* format){engine::abilities::Warn(format,p->Name.c_str());};
    bool clear=good==0;
    if(good==1) {
        for(int i=0;i<5;++i) {
            if(static_cast<float*>(p->MinTimes.Data)[i]>static_cast<float*>(p->MaxTimes.Data)[i]) {
                const auto text=std::string("Error: (%s) Min Respawn Time cannot be greater than Max Respawn Time!\nCheck the value for Tech Level ")+std::to_string(i+1)+".";
                warn(text.c_str()); clear=true; break;
            }
        }
    }
    if(clear) { foundation::free_dynamic_vector_storage(&p->MinTimes); foundation::free_dynamic_vector_storage(&p->MaxTimes); }
    if(p->Activation!=6) { warn("Error: (%s) The only currently supported Activation_Style is Ground_Activated."); p->Activation=6; }
    if(!p->Despawn) { warn("Error: (%s) The Slicer ability must cause the owner to despawn."); p->Despawn=1; }
    const char* errors[]={"Error: (%s) Chance_Mod_By_Base_Level must have at least two control points!","Error: (%s) Chance_Mod_By_Planet_Difficulty must have at least two control points!","Error: (%s) Price_Mod_By_Planet_Tech_Availability must have at least two control points!"};
    for(int i=0;i<3;++i) {
        auto& curve=p->Curves[i];
        result=static_cast<std::uintptr_t>((reinterpret_cast<std::intptr_t>(curve.Points.Last)-reinterpret_cast<std::intptr_t>(curve.Points.First))>>3);
        if(static_cast<std::int32_t>(result)>=2) continue;
        warn(errors[i]); curve.Points.Last=curve.Points.First; curve.Valid=0;
        using Add=std::uintptr_t(*)(void*,float,float);
        // LinearInterpolator slot 1, 1402c7460: RAX is preserved under rule 5.
        const float y=i==2?1.0f:0.0f;
        Slot<Add>(&curve,1)(&curve,0.0f,y);
        result=Slot<Add>(&curve,1)(&curve,5.0f,y);
    }
    return result;
}
REIMPL_REPLACE(0x140619980,leaf::SlicerAbilityClass_Validate_OG);
}

#include "game/chunk/chunk_writer.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
namespace {
struct BombardEntry { std::uint8_t Bytes[0x48]; };
static_assert(sizeof(BombardEntry)==0x48);
// +8 is restored by 140528bf0 from Find_Child_By_Id(14028a950).
struct BombardState {
    std::uint8_t Enabled; std::uint8_t Unknown01[7]; game::GameModeClass* Mode;
    std::uint32_t Time; std::uint8_t Unknown14[4]; Array Entries;
};
static_assert(offsetof(BombardState,Enabled)==0);
static_assert(offsetof(BombardState,Mode)==8);
static_assert(offsetof(BombardState,Time)==0x10);
static_assert(offsetof(BombardState,Entries)==0x18);
struct FactionChange { std::int32_t ObjectId,OldOwner,NewOwner; std::uint8_t Unknown0c[0xc]; std::int32_t* Units; std::int32_t Count; };
static_assert(offsetof(FactionChange,ObjectId)==0);
static_assert(offsetof(FactionChange,OldOwner)==4);
static_assert(offsetof(FactionChange,NewOwner)==8);
static_assert(offsetof(FactionChange,Units)==0x18);
static_assert(offsetof(FactionChange,Count)==0x20);
struct TypeFlags { std::uint8_t Unknown[0x2e]; std::uint8_t Eligible; };
static_assert(offsetof(TypeFlags,Eligible)==0x2e);
struct PlanetStatus { std::uint8_t Unknown[0x13c]; std::int32_t Owner; std::uint8_t Unknown140[8]; std::int32_t State; };
static_assert(offsetof(PlanetStatus,Owner)==0x13c);
static_assert(offsetof(PlanetStatus,State)==0x148);
struct Object {
    void* VTable; std::uint8_t Unknown08[0x50]; std::int32_t Owner;
    std::uint8_t Unknown5c[0x5c]; PlanetStatus* Planet;
    std::uint8_t Unknownc0[0x1d8]; TypeFlags* Type;
    std::uint8_t Unknown2a0[0x96]; std::uint8_t Fleet;
    std::uint8_t Unknown337[0x69]; std::uint8_t Flags;
};
static_assert(offsetof(Object,VTable)==0);
static_assert(offsetof(Object,Owner)==0x58);
static_assert(offsetof(Object,Planet)==0xb8);
static_assert(offsetof(Object,Type)==0x298);
static_assert(offsetof(Object,Fleet)==0x336);
static_assert(offsetof(Object,Flags)==0x3a0);
struct Behavior { std::uint8_t Unknown[0x28]; Object* Owner; };
static_assert(offsetof(Behavior,Owner)==0x28);
void* Interface(Object* p,std::int32_t id) {
    // GameObjectClass/IRootClass slot 2, 140395ac0(self,int32).
    return Slot<void*(*)(void*,std::int32_t)>(p,2)(p,id);
}
void Root_Add(void* p) { Slot<RefFn>(p,0)(p); }
void Root_Release(void* p) { Slot<RefFn>(p,1)(p); }
bool Active_Combatant(void* p) {
    // Interface 19 is CombatantBehaviorClass; slot 41, 140638f20 -> bool.
    return Slot<bool(*)(void*)>(p,41)(p);
}
}
namespace leaf {
std::uint32_t Save_Planetary_Bombardment_OG(void* self,void* writer) {
    auto* p=static_cast<BombardState*>(self);
    if(!p->Mode) return 0;
    auto* w=static_cast<ChunkWriterClass*>(writer);
    // GameModeClass slot 28; land/space/galactic implementations
    // 14018ceb0 / 14018cec0 / 14017d070 all return int32.
    auto mode=static_cast<std::int32_t>(p->Mode->Get_Sub_Mode_Type());
    auto count=p->Entries.Count;
    std::uint8_t good=static_cast<std::uint8_t>(w->Begin_Chunk(4))&1;
    auto field=[&](std::uint8_t id,const void* data,std::int32_t bytes) {
        good&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(id));
        good&=static_cast<std::uint8_t>(w->Write(data,bytes,nullptr));
        good&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
    };
    field(0,&p->Enabled,1); field(1,&mode,4); field(2,&p->Time,4); field(5,&count,4);
    good&=static_cast<std::uint8_t>(w->End_Chunk());
    for(std::int32_t i=0;i<p->Entries.Count;++i) {
        good&=static_cast<std::uint8_t>(w->Begin_Chunk(3));
        good&=Save_Flags_OF(static_cast<BombardEntry*>(p->Entries.Data)+i,w);
        good&=static_cast<std::uint8_t>(w->End_Chunk());
    }
    return good;
}
REIMPL_REPLACE(0x140529c90,leaf::Save_Planetary_Bombardment_OG);
bool Has_Opposing_Active_Forces_OG(void* registry,void* change) {
    auto* c=static_cast<FactionChange*>(change);
    if(!c) return false;
    // AutoResolveClass slot 28, 14060c650: byte at +8. Global installed
    // by 140490de0, vtable 1408755b8.
    if(Slot<std::uint8_t(*)(void*)>(*engine::simulation::Auto_Resolve_Field<void*,0x0>(),28)(*engine::simulation::Auto_Resolve_Field<void*,0x0>())) return true;
    if(c->OldOwner==c->NewOwner) return false;
    auto* planet=static_cast<Object*>(collision::Find_Object_By_Id(registry,static_cast<std::uint32_t>(c->ObjectId)));
    bool old_force=false,new_force=false;
    for(std::int32_t i=0;i<c->Count;++i) {
        auto* object=static_cast<Object*>(collision::Find_Object_By_Id(registry,static_cast<std::uint32_t>(c->Units[i])));
        if((object->Flags&2) || !object->Type->Eligible) continue;
        void* combatant=Interface(object,19);
        if(!combatant) continue;
        Root_Add(combatant);
        if(Active_Combatant(combatant)==true) {
            if(object->Owner==c->OldOwner) old_force=true;
            else if(object->Owner==c->NewOwner) new_force=true;
        }
        Root_Release(combatant);
    }
    auto* fleets=static_cast<Array*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(planet));
    if(fleets) for(std::int32_t i=0;i<fleets->Count;++i) {
        auto* object=static_cast<Object**>(fleets->Data)[i];
        if((object->Flags&2) || !object->Type->Eligible || object->Fleet==255) continue;
        auto* fleet=static_cast<Behavior*>(Interface(object,4));
        if(fleet) Root_Add(fleet);
        // FleetBehaviorClass interface 4; its member count/index helpers read
        // owner in RDX, not the unused RCX.
        using Count=std::uint32_t(*)(void*,void*);
        using At=Object*(*)(void*,void*,std::uint32_t);
        std::uint32_t index=0;
        if(static_cast<std::uint32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(fleet,fleet->Owner))) do {
            auto* member=reimpl::original<At>(0x140432710)(fleet,fleet->Owner,index);
            void* combatant=nullptr;
            if(member) {
                combatant=Interface(member,19);
                if(combatant) Root_Add(combatant);
            }
            // Preserve the original's null-member dereference when the
            // member list contains null: the Fleet marker test still runs.
            if((combatant && Active_Combatant(combatant)==true) || member->Fleet!=255) {
                if(member->Owner==c->OldOwner) old_force=true;
                else if(member->Owner==c->NewOwner) new_force=true;
            }
            if(combatant) Root_Release(combatant);
            ++index;
        } while(index<static_cast<std::uint32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(fleet,fleet->Owner)));
        Root_Release(fleet);
    }
    if((planet->Planet->State && planet->Planet->Owner==c->NewOwner) || new_force) return old_force;
    return false;
}
REIMPL_REPLACE(0x1402befe0,leaf::Has_Opposing_Active_Forces_OG);
}
