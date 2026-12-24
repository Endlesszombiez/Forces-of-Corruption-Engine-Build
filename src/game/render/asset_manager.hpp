#pragma once
#include "game/io/dynamic_vector.hpp"
#include "game/render/texture_cache.hpp"
#include <string>
class RefCountClass;
namespace engine::graphics {
// Owned root lifetime with the recovered field offsets. Pointer arrays retain
// their recovered flags/allocator policy for existing model/animation callers.
struct Asset_Load_Context {
    std::string Name;
    void* Renderable;
    RefCountClass* Root;
    DynamicVectorClass<void*> Renderables,Animations,Emitters;
};
static_assert(sizeof(Asset_Load_Context)==0x78);
static_assert(offsetof(Asset_Load_Context,Root)==0x28);
static_assert(offsetof(Asset_Load_Context,Renderables)==0x30);
struct Asset_Manager {
    void** VTable;
    DynamicVectorClass<void*> Renderables,Animations,Emitters;
    Texture_Cache Textures;
    Texture_Reload_Queue Reloads;
    char Path[0x104];
    std::uint8_t Enabled,Reserved1ad[3];
    DynamicVectorClass<std::string> Names;
};
static_assert(sizeof(Asset_Manager)==0x1c8);
static_assert(offsetof(Asset_Manager,Renderables)==8);
static_assert(offsetof(Asset_Manager,Animations)==0x20);
static_assert(offsetof(Asset_Manager,Emitters)==0x38);
static_assert(offsetof(Asset_Manager,Textures)==0x50);
static_assert(offsetof(Asset_Manager,Reloads)==0x90);
static_assert(offsetof(Asset_Manager,Path)==0xa8);
static_assert(offsetof(Asset_Manager,Enabled)==0x1ac);
static_assert(offsetof(Asset_Manager,Names)==0x1b0);
}
