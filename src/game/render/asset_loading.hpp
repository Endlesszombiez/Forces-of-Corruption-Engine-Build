#pragma once
#include "asset_manager.hpp"
#include "model_loading.hpp"
namespace engine::graphics {
class Asset_Load_Scope {
 alignas(Asset_Load_Context) std::byte Storage[sizeof(Asset_Load_Context)];
 bool Active=false;
public:
 Asset_Load_Scope();
 ~Asset_Load_Scope() noexcept(false);
 Asset_Load_Scope(const Asset_Load_Scope&)=delete;
 Asset_Load_Scope& operator=(const Asset_Load_Scope&)=delete;
 Asset_Load_Context& Get() noexcept{return *reinterpret_cast<Asset_Load_Context*>(Storage);}
 void Clear();
};
void Set_Load_Skeleton(void*,void*) noexcept;
void* Get_Load_Skeleton(const void*) noexcept;
void Set_Load_Root(void*,void*);
void* Get_Load_Root(const void*) noexcept;
void Add_Load_Renderable(void*,void*);
std::int32_t Load_Renderable_Count(const void*) noexcept;
void* Get_Load_Renderable(const void*,std::int32_t) noexcept;
void Add_Load_Animation(void*,void*);
void* Get_Load_Animation(const void*,std::int32_t) noexcept;
void Add_Load_Emitter(void*,void*);
std::int32_t Load_Emitter_Count(const void*) noexcept;
void* Get_Load_Emitter(const void*,std::int32_t) noexcept;
// Context owns references; publication acquires independent manager references.
// Callers serialize access to manager/context, as for the existing asset loader.
void Reserve_Asset_Renderable(Asset_Manager&);
void Add_Asset_Renderable(Asset_Manager&,void*);
void Add_Asset_Animation(Asset_Manager&,void*);
void Publish_Load_Context(Asset_Manager&,const Asset_Load_Context&);
void* Clone_Asset_Renderable(void*,const char*);
std::uintptr_t Add_Unique_Asset_Emitter(void*,void*);
// Synchronous renderer assembly. A rejected model leaves a null context slot,
// retaining the file's mesh indexes for subsequent hierarchy references.
HRESULT Load_Context_Mesh(Asset_Load_Context&,ChunkReaderClass&,const Model_Load_Options&) noexcept;
}
