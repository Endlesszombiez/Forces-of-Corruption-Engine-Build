#include "game_scene.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <windows.h>
namespace engine::graphics {
namespace {
constexpr std::uint32_t HeapBit=0x80000000u;
std::uint32_t Capacity(const Environment_Vector& v){return v.Flags&~HeapBit;}
Game_Environment* Allocate(std::uint32_t count){
 if(count>(SIZE_MAX-8)/sizeof(Game_Environment))throw std::bad_array_new_length();
 auto* cookie=static_cast<std::uint64_t*>(foundation::Allocate(8+sizeof(Game_Environment)*count));*cookie=count;
 auto* data=reinterpret_cast<Game_Environment*>(cookie+1);
 for(std::uint32_t i=0;i<count;++i)leaf::Construct_Environment_QJ(data+i);
 return data;
}
void Retire(Game_Environment* data,std::uint32_t flags) noexcept {
 if(!data)return;
 if(flags&HeapBit)HeapFree(GetProcessHeap(),0,data);
 else leaf::Delete_Five_String_Records_LR(data,3);
}
struct Stage {Game_Environment* Data;std::uint32_t Flags;~Stage(){Retire(Data,Flags);}};
}
void Install_Environment_Vector(void* p) noexcept {static void* table[]={reinterpret_cast<void*>(Delete_Environment_Vector)};static_cast<Environment_Vector*>(p)->Table=table;}
void Clear_Environment_Vector(void* raw) noexcept {auto& v=*static_cast<Environment_Vector*>(raw);Retire(v.Data,v.Flags);v.Data=nullptr;v.Count=0;v.Flags&=HeapBit;}
void* Delete_Environment_Vector(void* raw,std::uint32_t flags){Install_Environment_Vector(raw);Clear_Environment_Vector(raw);if(flags&1)foundation::Deallocate_Sized(raw,sizeof(Environment_Vector));return raw;}
void Resize_Environment_Vector(void* raw,std::uint32_t count,std::uint8_t setCount,std::uint8_t preserve){
 auto& v=*static_cast<Environment_Vector*>(raw);
 if(count>INT_MAX)throw std::length_error("Environment vector capacity exceeded");
 if(!count){Clear_Environment_Vector(raw);return;}
 const auto heap=v.Flags&HeapBit;
 if(heap){
  // Recovered heap mode is externally managed raw storage: no record constructor
  // or destructor. Keep the original allocation reachable if Windows returns null.
  auto* data=static_cast<Game_Environment*>(v.Data?HeapReAlloc(GetProcessHeap(),0,v.Data,sizeof(Game_Environment)*count):HeapAlloc(GetProcessHeap(),0,sizeof(Game_Environment)*count));
  if(!data)throw std::bad_alloc();v.Data=data;
 }else{
  Stage stage{Allocate(count),0};
  if(preserve && v.Data)for(std::uint32_t i=0;i<std::min(count,Capacity(v));++i)leaf::Assign_Configuration_Record_UB(stage.Data+i,v.Data+i);
  Retire(v.Data,v.Flags);v.Data=stage.Data;stage.Data=nullptr;
 }
 v.Count=setCount?static_cast<std::int32_t>(count):std::min(v.Count,static_cast<std::int32_t>(count));v.Flags=heap|count;
}
void Reset_Environment_Vector(void* raw){
 auto& v=*static_cast<Environment_Vector*>(raw);const auto count=Capacity(v);if(!count){Clear_Environment_Vector(raw);return;}
 const auto heap=v.Flags&HeapBit;
 Stage stage{heap?static_cast<Game_Environment*>(HeapAlloc(GetProcessHeap(),0,sizeof(Game_Environment)*count)):Allocate(count),heap};
 if(!stage.Data)throw std::bad_alloc();Retire(v.Data,v.Flags);v.Data=stage.Data;stage.Data=nullptr;v.Count=0;
}
}
