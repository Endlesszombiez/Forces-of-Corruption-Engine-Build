#include "mesh_support.hpp"
#include "game/model/vertex_types.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>
namespace engine::graphics {
namespace {
const char* Alternate="_ALT";const char* LOD="_LOD";
struct Header {void* Table;Mesh_Submesh* Data;std::int32_t Count;std::uint32_t Capacity;};
Mesh_Submeshes& Adopt(void* object){
 auto* raw=static_cast<Header*>(object);const auto data=raw->Data;const auto count=raw->Count;const auto capacity=raw->Capacity;
 // Start the native one-slot vector interface without destroying its storage.
 auto* value=::new(object) Mesh_Submeshes;value->Data=data;value->Count=count;value->Capacity=capacity;return *value;
}
void Release_Items(Mesh_Submesh* data,std::uint64_t count) noexcept {while(count){auto& item=data[--count];if(item.Effect)item.Effect->Release();if(item.Mesh)item.Mesh->Release();}}
void Clear_Storage(Mesh_Submeshes& value) noexcept {
 if(value.Data){if(value.Capacity&0x80000000u)HeapFree(GetProcessHeap(),0,value.Data);
 else {auto* cookie=reinterpret_cast<std::uint64_t*>(value.Data)-1;Release_Items(value.Data,*cookie);foundation::Deallocate(cookie);}}
 value.Data=nullptr;value.Count=0;value.Capacity&=0x80000000u;
}
}
bool Mesh_Has_Skin(const void* object) noexcept {if(!object)return false;auto* type=model::Get_Vertex_Type(static_cast<const alD3dMesh*>(object)->Format);return type&&type->Methods->Has_Skin(type);}
std::int32_t Mesh_Bone_Count(const void* object) noexcept {return object?static_cast<const alD3dMesh*>(object)->Bones.Count:0;}
// This recovered entry uses an unchecked signed index; callers validate their
// loop bounds with Mesh_Bone_Count. Preserve that ABI, including dword bits.
std::uint32_t Mesh_Bone_Index(const void* object,std::int32_t index) noexcept {return object?static_cast<std::uint32_t>(static_cast<const alD3dMesh*>(object)->Bones.Values[index]):0;}
const char** Alternate_Marker_Field() noexcept{return &Alternate;}const char** LOD_Marker_Field() noexcept{return &LOD;}
std::int32_t Parse_Mesh_Alternate(const char* text) noexcept {if(!text||!Alternate)return -1;auto* match=std::strstr(text,Alternate);return match?static_cast<std::int32_t>(std::strtol(match+std::strlen(Alternate),nullptr,10)):-1;}
std::int32_t Parse_Mesh_LOD(const char* text) noexcept {if(!text||!LOD)return -1;auto* match=std::strstr(text,LOD);if(!match)return -1;char digit[2]={match[std::strlen(LOD)],0};return static_cast<std::int32_t>(std::strtol(digit,nullptr,10));}
const char* Gloss_Effect_Name(bool skin) noexcept{return skin?"RSkinGloss":"MeshGloss";}
HRESULT Create_Gloss_Effect(bool skin,const Effect_Load_Options& options,bool may_load,alD3dEffectInstance** output) noexcept{return Create_Named_Effect_Instance(Gloss_Effect_Name(skin),options,may_load,output);}
void* Create_Gloss_Effect_Entry(bool skin){return leaf::Create_Named_Effect_Instance(Gloss_Effect_Name(skin));}
Mesh_Submeshes::~Mesh_Submeshes(){Clear_Storage(*this);}
void* Assign_Submesh(void* object,const void* source){auto& to=*static_cast<Mesh_Submesh*>(object);const auto from=*static_cast<const Mesh_Submesh*>(source);
 if(to.Mesh!=from.Mesh){if(from.Mesh)from.Mesh->AddRef();if(to.Mesh)to.Mesh->Release();to.Mesh=from.Mesh;}
 if(to.Effect!=from.Effect){if(from.Effect)from.Effect->AddRef();if(to.Effect)to.Effect->Release();to.Effect=from.Effect;}return object;
}
void Clear_Submeshes(void* object) noexcept {auto& value=Adopt(object);Clear_Storage(value);}
void Resize_Submeshes(void* object,std::int32_t count,std::uint8_t set_count,std::uint8_t copy_old){
 if(count<0)throw std::length_error("Negative submesh capacity");
 auto& old=*static_cast<Header*>(object);const auto flag=old.Capacity&0x80000000u;const auto old_capacity=old.Capacity&0x7fffffffu;
 if(!count){Clear_Submeshes(object);return;}
 Mesh_Submesh* data=nullptr;
 if(flag){
  // Heap-owned arrays retain borrowed cells, matching the recovered branch.
  const auto bytes=static_cast<std::size_t>(count)*sizeof(Mesh_Submesh);
  data=static_cast<Mesh_Submesh*>(old.Data?HeapReAlloc(GetProcessHeap(),HEAP_ZERO_MEMORY,old.Data,bytes):HeapAlloc(GetProcessHeap(),HEAP_ZERO_MEMORY,bytes));if(!data)throw std::bad_alloc();
 }else{
  const auto bytes=static_cast<std::size_t>(count)*sizeof(Mesh_Submesh);auto* cookie=static_cast<std::uint64_t*>(foundation::Allocate(bytes+8));*cookie=static_cast<std::uint64_t>(count);data=reinterpret_cast<Mesh_Submesh*>(cookie+1);std::memset(data,0,bytes);
  if(copy_old&&old.Data)for(std::uint32_t i=0;i<std::min(static_cast<std::uint32_t>(count),old_capacity);++i)Assign_Submesh(data+i,old.Data+i);
 }
 const bool had_old=old.Data!=nullptr;const auto active=old.Count;
 if(!flag&&old.Data){auto* cookie=reinterpret_cast<std::uint64_t*>(old.Data)-1;Release_Items(old.Data,*cookie);foundation::Deallocate(cookie);}
 auto& value=Adopt(object);value.Data=data;value.Capacity=flag|static_cast<std::uint32_t>(count);value.Count=set_count?count:had_old?std::min(active,count):0;
}
}
REIMPL_REPLACE(0x14013e8a0,engine::graphics::Mesh_Has_Skin);
REIMPL_REPLACE(0x14013e8c0,engine::graphics::Mesh_Bone_Count);
REIMPL_REPLACE(0x14013e8e0,engine::graphics::Mesh_Bone_Index);
REIMPL_REPLACE(0x14013f8c0,engine::graphics::Parse_Mesh_Alternate);
REIMPL_REPLACE(0x14014d510,engine::graphics::Parse_Mesh_LOD);
REIMPL_REPLACE(0x14013e060,engine::graphics::Create_Gloss_Effect_Entry);
REIMPL_REPLACE(0x14014de10,engine::graphics::Assign_Submesh);
REIMPL_REPLACE(0x14014e1b0,engine::graphics::Resize_Submeshes);
REIMPL_REPLACE(0x14014e020,engine::graphics::Clear_Submeshes);
