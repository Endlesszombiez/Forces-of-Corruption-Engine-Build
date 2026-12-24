#include "effect_records.hpp"
#include "effect_object.hpp"
#include "game/foundation/memory.hpp"
#include <windows.h>
#include <algorithm>
#include <cstring>
#include <new>
namespace engine::graphics {
namespace {
constexpr std::uint32_t Heap_Bit=0x80000000u;
std::uint32_t Ref(void* object,unsigned slot) {
    return reinterpret_cast<std::uint32_t(*)(void*)>((*static_cast<void***>(object))[slot])(object);
}
void Copy_Name(game_stl::String& to,const game_stl::String& from) {
    if(from.Size<16) std::memcpy(to.Buffer,from.c_str(),static_cast<std::size_t>(from.Size)+1);
    else {
        auto* text=static_cast<char*>(game_stl::Allocate_Bytes(from.Size+1));
        std::memcpy(text,from.c_str(),static_cast<std::size_t>(from.Size)+1);
        to.Pointer=text;to.Capacity=from.Size;
    }
    to.Size=from.Size;
}
void* Delete_Vector(void* self,std::uint32_t flags) {
    Destroy_Effect_Texture_Vector(self);
    if(flags&1) foundation::Deallocate_Sized(self,sizeof(Effect_Texture_Vector));
    return self;
}
struct Vector_Table {decltype(&Delete_Vector) Delete;};
const Vector_Table Table{Delete_Vector};
}
void* Effect_Texture_Vector_Vtable() noexcept {return const_cast<Vector_Table*>(&Table);}
std::uintptr_t Destroy_Effect_Texture_Record(void* self) {
    auto* record=static_cast<Effect_Texture_Record*>(self);
    game_stl::Tidy(&record->Name);
    return record->Reference?Ref(record->Reference,1):0;
}
void* Delete_Effect_Texture_Records(void* self,std::uint32_t flags) {
    auto* first=static_cast<Effect_Texture_Record*>(self);
    if(!(flags&2)) {
        Destroy_Effect_Texture_Record(first);
        if(flags&1)foundation::Deallocate_Sized(first,sizeof(*first));
        return self;
    }
    auto* cookie=reinterpret_cast<std::uint64_t*>(first)-1;
    const auto count=*cookie;
    for(auto i=count;i;--i)Destroy_Effect_Texture_Record(first+i-1);
    if(flags&1)foundation::Deallocate_Sized(cookie,count*sizeof(*first)+8);
    return cookie;
}
void Clear_Effect_Texture_Vector(void* self) {
    auto& v=*static_cast<Effect_Texture_Vector*>(self);
    if(!v.Data)return;
    // Heap-backed vectors are the original raw-storage mode, not constructed
    // C++ record arrays. Their caller owns any element lifetime work.
    if(v.Capacity&Heap_Bit)HeapFree(GetProcessHeap(),0,v.Data);
    else Delete_Effect_Texture_Records(v.Data,3);
    v.Data=nullptr;v.Count=0;v.Capacity&=Heap_Bit;
}
void Destroy_Effect_Texture_Vector(void* self) {
    static_cast<Effect_Texture_Vector*>(self)->Vtable=Effect_Texture_Vector_Vtable();
    Clear_Effect_Texture_Vector(self);
}
void Resize_Effect_Texture_Vector(void* self,std::uint32_t capacity,std::uint8_t activate,std::uint8_t preserve) {
    auto& v=*static_cast<Effect_Texture_Vector*>(self);
    if(capacity&Heap_Bit)throw std::bad_array_new_length();
    if(!capacity) {Clear_Effect_Texture_Vector(self);if(activate)v.Count=0;return;}
    auto* old=v.Data;
    Effect_Texture_Record* data=nullptr;
    if(v.Capacity&Heap_Bit) {
        const auto bytes=static_cast<std::size_t>(capacity)*sizeof(*data);
        data=static_cast<Effect_Texture_Record*>(old?HeapReAlloc(GetProcessHeap(),0,old,bytes):HeapAlloc(GetProcessHeap(),0,bytes));
        if(!data)throw std::bad_alloc();
    } else {
        auto* allocation=static_cast<std::uint64_t*>(foundation::Allocate(static_cast<std::size_t>(capacity)*sizeof(*data)+8));
        *allocation=capacity;data=reinterpret_cast<Effect_Texture_Record*>(allocation+1);
        for(std::uint32_t i=0;i<capacity;++i) {
            // Deterministic values for newly introduced fields; names/references
            // are constructed across the entire capacity, including inactive slots.
            std::memset(data+i,0,sizeof(*data));data[i].Name.Capacity=15;
        }
        try {
            if(old&&preserve)for(std::uint32_t i=0;i<std::min(capacity,v.Capacity&~Heap_Bit);++i) {
                auto& target=data[i];const auto& source=old[i];
                Copy_Name(target.Name,source.Name);
                target.Reference=source.Reference;if(target.Reference)Ref(target.Reference,0);
                target.Value=source.Value;target.Index=source.Index;target.Flags=source.Flags&3;
            }
        } catch(...) {Delete_Effect_Texture_Records(data,3);throw;}
        if(old)Delete_Effect_Texture_Records(old,3);
    }
    v.Data=data;v.Capacity=(v.Capacity&Heap_Bit)|capacity;
    v.Count=activate?static_cast<std::int32_t>(capacity):(old?std::min(v.Count,static_cast<std::int32_t>(capacity)):0);
}
void Clear_Effect_Bindings(void* self) {
    auto* bytes=static_cast<std::byte*>(self);
    // Recovered alD3dEffect cache fields, deliberately preserving pass and
    // description fields between them.
    for(auto offset:{0x70,0xa8,0xb8})std::memset(bytes+offset,0,8);
    std::memset(bytes+0xa4,0,4);std::memset(bytes+0xc0,0,0x78);
    auto& v=*reinterpret_cast<Effect_Texture_Vector*>(bytes+0x150);
    for(std::int32_t i=0;i<v.Count;++i)if(v.Data[i].Reference) {
        Ref(v.Data[i].Reference,1);v.Data[i].Reference=nullptr;
    }
    Clear_Effect_Texture_Vector(&v);
}
}

#include "core/hook.hpp"
REIMPL_REPLACE(0x1401b1200,engine::graphics::Destroy_Effect_Texture_Vector);
REIMPL_REPLACE(0x1401b14a0,engine::graphics::Delete_Vector);
REIMPL_REPLACE(0x1401b1520,engine::graphics::Clear_Effect_Texture_Vector);

namespace engine::graphics {
std::int32_t Find_Effect_Texture_Index(void* object,const char* name){
 const auto& textures=static_cast<alD3dEffect*>(object)->Textures;
 for(int i=0;i<textures.Count;++i)if(_stricmp(textures.Data[i].Name.c_str(),name)==0)return i;
 return -1;
}
}
REIMPL_REPLACE(0x1401afbb0,engine::graphics::Find_Effect_Texture_Index);
