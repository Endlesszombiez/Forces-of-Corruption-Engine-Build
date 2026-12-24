#include "asset_registration.hpp"
#include "game/render/asset_manager.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/render/particle_registry.hpp"
#include "game/render/ref_count.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_oo/leaf_api_oo.hpp"
#include "game/leaf/leaf_on/leaf_api_on.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include <cstring>
#include <new>
namespace g=engine::graphics;
namespace {
using References=DynamicVectorClass<void*>;
void Release_References(References& v) {
    for(int i=0;i<v.ActiveCount;++i)if(v.Vector[i]) {
        auto* resource=static_cast<RefCountClass*>(v.Vector[i]);
        g::Release_Owned_Render_Reference(resource);
        v.Vector[i]=nullptr;
    }
    v.ActiveCount=0;
}
void Reset_References(References& v) {
    Release_References(v);
    // Clear preserves capacity and replaces its pointer storage as recovered.
    // Reserve first so failure leaves a valid empty array for destruction/retry.
    const auto capacity=v.VectorMax;
    if(!capacity){foundation::resize_trivial_vector(&v,0,false,false);return;}
    void* fresh=v.IsAllocated?HeapAlloc(GetProcessHeap(),0,static_cast<std::size_t>(capacity)*8):foundation::Allocate(static_cast<std::size_t>(capacity)*8);
    if(!fresh)throw std::bad_alloc();
    if(v.IsAllocated)HeapFree(GetProcessHeap(),0,v.Vector);else foundation::Deallocate(v.Vector);
    v.Vector=static_cast<void**>(fresh);
}
template<unsigned Kind> void* Delete_References(void*,std::uint32_t);
template<unsigned Kind> void** Reference_Table(){static void* table[]={reinterpret_cast<void*>(&Delete_References<Kind>)};return table;}
template<unsigned Kind> void Destroy_References(References& v) {
    v.VTable=Reference_Table<Kind>();foundation::resize_trivial_vector(&v,0,false,false);
}
template<unsigned Kind> void* Delete_References(void* self,std::uint32_t flags) {
    Destroy_References<Kind>(*static_cast<References*>(self));if(flags&1)foundation::Deallocate(self);return self;
}
void Destroy_Names(DynamicVectorClass<std::string>& v);
void* Delete_Names(void* self,std::uint32_t flags) {
    auto* first=static_cast<DynamicVectorClass<std::string>*>(self);
    if(flags&2){auto* cookie=reinterpret_cast<std::uint64_t*>(self)-1;for(auto count=*cookie;count;--count)Destroy_Names(first[count-1]);if(flags&1)foundation::Deallocate(cookie);return cookie;}
    Destroy_Names(*first);if(flags&1)foundation::Deallocate(self);return self;
}
void** Names_Table(){static void* table[]={reinterpret_cast<void*>(&Delete_Names)};return table;}
void Destroy_Names(DynamicVectorClass<std::string>& v) {
    v.VTable=Names_Table();if(!v.Vector)return;
    if(v.IsAllocated)HeapFree(GetProcessHeap(),0,v.Vector);
    else {auto* cookie=reinterpret_cast<std::uint64_t*>(v.Vector)-1;for(auto count=*cookie;count;--count)v.Vector[count-1].~basic_string();foundation::Deallocate(cookie);}
    v.Vector=nullptr;v.VectorMax=0;v.ActiveCount=0;
}
void* Delete_Manager(void* self,std::uint32_t flags) {
    leaf::alAssetManager_Destroy_OO(self);if(flags&1)foundation::Deallocate(self);return self;
}
void** Manager_Table(){static void* table[]={reinterpret_cast<void*>(&Delete_Manager)};return table;}
}
namespace leaf {
void* Construct_Load_Context_OJ(void* self) {
    auto& c=*static_cast<g::Asset_Load_Context*>(self);::new(&c.Name) std::string;
    c.Renderable=nullptr;c.Root=nullptr;c.Renderables={Reference_Table<0>(),nullptr,0,0,0};c.Animations={Reference_Table<1>(),nullptr,0,0,0};c.Emitters={Reference_Table<2>(),nullptr,0,0,0};
    try {foundation::resize_trivial_vector(&c.Renderables,256,false,false);}catch(...){c.Name.~basic_string();throw;}
    return self;
}
REIMPL_REPLACE(0x140149b40,leaf::Construct_Load_Context_OJ);
std::uintptr_t Clear_Asset_PU(void* self) {
    auto& c=*static_cast<g::Asset_Load_Context*>(self);Release_References(c.Renderables);Release_References(c.Animations);Release_References(c.Emitters);
    Destroy_References<2>(c.Emitters);Destroy_References<1>(c.Animations);Destroy_References<0>(c.Renderables);
    std::uintptr_t result=reinterpret_cast<std::uintptr_t>(Reference_Table<0>());
    if(c.Root){result=g::Release_Owned_Render_Reference(c.Root);c.Root=nullptr;}
    c.Name.~basic_string();::new(&c.Name) std::string;return result;
}
REIMPL_REPLACE(0x140149c20,leaf::Clear_Asset_PU);
void* Construct_Asset_Manager_KU(void* self) {
    g::Require_Unreserved_Asset_Manager(nullptr);
    auto& m=*static_cast<g::Asset_Manager*>(self);m.VTable=Manager_Table();
    m.Renderables={Reference_Table<0>(),nullptr,0,0,0};m.Animations={Reference_Table<1>(),nullptr,0,0,0};m.Emitters={Reference_Table<2>(),nullptr,0,0,0};
    g::Initialize_Driver_Texture_Cache(self);
    m.Names={Names_Table(),nullptr,0,0,0};m.Enabled=1;std::memset(m.Path,0,sizeof m.Path);
    *g::Asset_Manager_Field<void*>()=self;return self;
}
REIMPL_REPLACE(0x1401419f0,leaf::Construct_Asset_Manager_KU);
std::uintptr_t alAssetManager_Clear_ON(void* self) {
    g::Require_Unreserved_Asset_Manager(self);
    auto& m=*static_cast<g::Asset_Manager*>(self);Reset_References(m.Renderables);
    g::Clear_Driver_Texture_Cache(self);Reset_References(m.Animations);Reset_References(m.Emitters);
    return g::Clear_Particle_Registry();
}
REIMPL_REPLACE(0x140141e30,leaf::alAssetManager_Clear_ON);
void alAssetManager_Destroy_OO(void* self) {
    g::Require_Unreserved_Asset_Manager(self);
    auto& m=*static_cast<g::Asset_Manager*>(self);m.VTable=Manager_Table();
    Release_References(m.Renderables);g::Clear_Driver_Texture_Cache(self);
    Release_References(m.Animations);Release_References(m.Emitters);g::Clear_Particle_Registry();Destroy_Names(m.Names);
    g::Destroy_Driver_Texture_Cache(self);Destroy_References<2>(m.Emitters);Destroy_References<1>(m.Animations);Destroy_References<0>(m.Renderables);
}
REIMPL_REPLACE(0x140141b10,leaf::alAssetManager_Destroy_OO);
}
REIMPL_REPLACE(0x1401451f0,Delete_Manager);
REIMPL_REPLACE(0x140144f60,(Destroy_References<1>));
REIMPL_REPLACE(0x140145130,(Delete_References<1>));
REIMPL_REPLACE(0x140144fd0,(Destroy_References<2>));
REIMPL_REPLACE(0x140145170,(Delete_References<2>));
REIMPL_REPLACE(0x140145040,(Destroy_References<0>));
REIMPL_REPLACE(0x1401451b0,(Delete_References<0>));

namespace engine::graphics {
void* Initialize_Startup_Asset_Manager(){
 if(auto* existing=*Asset_Manager_Storage())return existing;
 void* allocation=foundation::Allocate(sizeof(Asset_Manager));
 try{return leaf::Construct_Asset_Manager_KU(allocation);}
 catch(...){foundation::Deallocate_Sized(allocation,sizeof(Asset_Manager));throw;}
}
void Destroy_Startup_Asset_Manager(){
 if(auto* manager=*Asset_Manager_Storage()){Delete_Manager(manager,1);*Asset_Manager_Storage()=nullptr;}
}
}
