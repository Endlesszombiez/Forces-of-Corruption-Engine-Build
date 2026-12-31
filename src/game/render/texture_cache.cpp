#include "game/render/texture_cache.hpp"
#include "game/simulation/work_profile.hpp"
#include "game/render/texture.hpp"
#include "game/render/texture_loading.hpp"
#include "game/render/asset_paths.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "core/hook.hpp"
#include <new>
#include <stdexcept>
#include "game/render/render_thread.hpp"
namespace engine::graphics {
namespace {
void* asset_manager=nullptr;
void Release_Owned_Reference(alD3dTexture* texture){
    // Release reaches zero before deferred-delete publication. A failed queue
    // allocation leaves the object alive; restore ownership so the caller can
    // retry without dropping the last pointer to that resource.
    Release_Owned_Render_Reference(texture);
}
}
void** Asset_Manager_Storage() noexcept {return &asset_manager;}
Texture_Cache::Texture_Cache()=default;
Texture_Cache::~Texture_Cache(){Clear();}
alD3dTexture* Texture_Cache::Find_Load(const char* name,bool fallback,bool mipmaps,std::int32_t kind){
    if(!name || !*name)return nullptr;
    std::string requested(name);for(auto& ch:requested)if(ch>='a' && ch<='z')ch=static_cast<char>(ch-'a'+'A');
    const auto key=Asset_Basename(requested.c_str());auto found=Textures.find(key);
    if(found!=Textures.end())return found->second;
    if(kind!=0 && kind!=1)return nullptr;
    engine::simulation::Work_Profile::Span cost(engine::simulation::Work_Profile::AssetTexture);
    // Reserve the cache entry before loading. Once creation is queued, no
    // container allocation may fail and strand a queued pointer to freed data.
    auto inserted=Textures.emplace(key,nullptr).first;
    try {
        alD3dTexture* texture=kind==0?static_cast<alD3dTexture*>(Load_Texture_2D(requested.c_str(),fallback,mipmaps)):static_cast<alD3dTexture*>(Load_Texture_Cube(requested.c_str()));
        if(!texture){Textures.erase(inserted);return nullptr;}
        texture->AddRef();inserted->second=texture;return texture;
    }catch(...){Textures.erase(inserted);throw;}
}
void Texture_Cache::Clear(){for(auto& entry:Textures){auto* texture=entry.second;if(texture)Release_Owned_Reference(texture);entry.second=nullptr;}Textures.clear();}
void Texture_Cache::Compact(){for(auto it=Textures.begin();it!=Textures.end();){auto* texture=it->second;if(!texture || texture->RefCount<=1){if(texture)Release_Owned_Reference(texture);it=Textures.erase(it);}else ++it;}}
void Texture_Cache::Reload_Changed(bool force){
    if(!Textures.empty() && !Is_Render_Thread())throw std::logic_error("Texture reload requires the render thread");
    for(auto& entry:Textures){auto* texture=entry.second;if(!texture || texture->Label.empty())continue;
        FileClass file(texture->Label);if(!file.Open(FILE_ACCESS_READ,false)){const auto dds=Texture_DDS_Path(texture->Label.c_str());if(!file.Open_Name(dds.c_str(),FILE_ACCESS_READ,false,false))continue;}
        const auto stamp=file.Get_Date_Time();file.Close();if(force || stamp!=texture->Date)texture->Reload_File(Texture_Quality());
    }
}
Texture_Reload_Queue::~Texture_Reload_Queue(){Clear();}
void Texture_Reload_Queue::Clear(){while(!Textures.empty()){auto* texture=Textures.back();if(texture)Release_Owned_Reference(texture);Textures.pop_back();}}
void Texture_Reload_Queue::Drain(){if(!Textures.empty() && !Is_Render_Thread())throw std::logic_error("Texture reload requires the render thread");while(!Textures.empty()){auto* texture=Textures.back();if(texture)texture->Reload_File(Texture_Quality());if(texture)Release_Owned_Reference(texture);Textures.pop_back();}}
void Texture_Cache::Prepare_Reloads(Texture_Reload_Queue& queue){
    Texture_Reload_Queue fresh;fresh.Textures.reserve(Textures.size());
    for(auto& entry:Textures)if(entry.second){entry.second->AddRef();fresh.Textures.push_back(entry.second);}
    queue.Clear();fresh.Textures.swap(queue.Textures);
}
Texture_Cache& Driver_Texture_Cache(void* owner) noexcept {return *reinterpret_cast<Texture_Cache*>(static_cast<unsigned char*>(owner)+0x50);}
Texture_Reload_Queue& Driver_Texture_Reloads(void* owner) noexcept {return *reinterpret_cast<Texture_Reload_Queue*>(static_cast<unsigned char*>(owner)+0x90);}
void Initialize_Driver_Texture_Cache(void* owner){::new(&Driver_Texture_Cache(owner)) Texture_Cache;::new(&Driver_Texture_Reloads(owner)) Texture_Reload_Queue;}
void Clear_Driver_Texture_Cache(void* owner){Driver_Texture_Cache(owner).Clear();Driver_Texture_Reloads(owner).Clear();}
void Destroy_Driver_Texture_Cache(void* owner){Driver_Texture_Reloads(owner).~Texture_Reload_Queue();Driver_Texture_Cache(owner).~Texture_Cache();if(asset_manager==owner)asset_manager=nullptr;}
}
namespace leaf {
void* Find_Load_Texture_YI(void* self,const char* name,std::uint8_t fallback,std::uint8_t mipmaps,std::int32_t kind){return engine::graphics::Driver_Texture_Cache(self).Find_Load(name,fallback!=0,mipmaps!=0,kind);}
REIMPL_REPLACE(0x1401427f0,leaf::Find_Load_Texture_YI);
void Flush_Resources_TY(void* self){auto& queue=engine::graphics::Driver_Texture_Reloads(self);engine::graphics::Driver_Texture_Cache(self).Prepare_Reloads(queue);queue.Drain();}
REIMPL_REPLACE(0x140143f90,leaf::Flush_Resources_TY);
void Reload_Changed_Textures_SM(void* self,std::uint8_t force){engine::graphics::Driver_Texture_Cache(self).Reload_Changed(force!=0);}
REIMPL_REPLACE(0x140142bd0,leaf::Reload_Changed_Textures_SM);
void Drain_Resource_Vector_ZR(void* self,std::int32_t count,std::uintptr_t,std::uintptr_t){if(count>0)engine::graphics::Driver_Texture_Reloads(self).Drain();}
REIMPL_REPLACE(0x140144080,leaf::Drain_Resource_Vector_ZR);
}
