#pragma once
#include "game/foundation/allocator.hpp"
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>
class alD3dTexture;
namespace engine::graphics {
// Native ownership for the driver's recovered64-byte texture-table region.
// Cache access, reload and destruction are serialized by the asset owner.
class Texture_Cache {
    using Entry=std::pair<const std::string,alD3dTexture*>;
    std::unordered_map<std::string,alD3dTexture*,std::hash<std::string>,std::equal_to<std::string>,foundation::Allocator<Entry>> Textures;
public:
    Texture_Cache();
    ~Texture_Cache();
    Texture_Cache(const Texture_Cache&)=delete;
    Texture_Cache& operator=(const Texture_Cache&)=delete;
    alD3dTexture* Find_Load(const char*,bool fallback,bool mipmaps,std::int32_t kind);
    void Clear();
    void Compact();
    void Reload_Changed(bool force);
    std::size_t Count() const noexcept {return Textures.size();}
    void Prepare_Reloads(class Texture_Reload_Queue&);
};
class Texture_Reload_Queue {
    std::vector<alD3dTexture*,foundation::Allocator<alD3dTexture*>> Textures;
    friend class Texture_Cache;
public:
    Texture_Reload_Queue()=default;
    ~Texture_Reload_Queue();
    Texture_Reload_Queue(const Texture_Reload_Queue&)=delete;
    Texture_Reload_Queue& operator=(const Texture_Reload_Queue&)=delete;
    void Clear();
    void Drain();
    std::size_t Count() const noexcept {return Textures.size();}
};
static_assert(sizeof(Texture_Cache)==0x40);
static_assert(sizeof(Texture_Reload_Queue)==0x18);
Texture_Cache& Driver_Texture_Cache(void*) noexcept;
Texture_Reload_Queue& Driver_Texture_Reloads(void*) noexcept;
void Initialize_Driver_Texture_Cache(void*);
void Clear_Driver_Texture_Cache(void*);
void Destroy_Driver_Texture_Cache(void*);
}
