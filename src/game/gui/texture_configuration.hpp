#pragma once
#include "game/gui/component_registry.hpp"
#include "game/render/atlas_index.hpp"
#include <array>
#include <map>
#include <string>
#include <vector>
namespace gui {
using TextureList=std::vector<std::string,atlas::Allocator<std::string>>;
using TextureMap=std::map<std::string,TextureList,std::less<>,atlas::Allocator<std::pair<const std::string,TextureList>>>;
// All source consumers use this native map. Reserved bytes retain the embedded
// owner's subsequent recovered offsets; they do not emulate the legacy hash ABI.
struct TextureOverrides {TextureMap Values;std::uint8_t Reserved[0x30]{};};
static_assert(sizeof(TextureOverrides)==0x40);
struct TextureStorage {
    TextureOverrides Overrides;
    std::array<std::string,ComponentRegistry::Count> Defaults;
    void Swap(TextureStorage& other) noexcept {Overrides.Values.swap(other.Overrides.Values);Defaults.swap(other.Defaults);}
};
static_assert(offsetof(TextureStorage,Defaults)==0x40&&sizeof(TextureStorage)==0xb40);
struct PreparedTextures {TextureStorage Value;TextureList Pending;};
TextureStorage& Texture_Storage(void* owner) noexcept;
const TextureStorage& Texture_Storage(const void* owner) noexcept;
void Construct_Texture_Storage(void* owner);
void Destroy_Texture_Storage(void* owner) noexcept;
void Clear_Texture_Storage(void* owner) noexcept;
void Destroy_Texture_Overrides(void*) noexcept;
void Clear_Texture_Overrides(void*) noexcept;
bool Is_No_Texture(std::string_view) noexcept;
bool Read_Texture_Rect(const TextureStorage&,const atlas::Index&,std::string_view name,std::int32_t index,std::uint32_t* values);
const std::string* Select_Texture(const TextureStorage&,std::string_view name,std::int32_t index) noexcept;
// The cursor starts on Default, as in the GUI loader. Failed preparation restores
// it and preserves output/current storage. Success leaves it on the last set.
// Pending contains real renderer texture requests for defaults absent from the
// native atlas. The caller must resolve them before publication.
bool Prepare_Textures(const TextureStorage&,void* cursor,const atlas::Index&,PreparedTextures&);
bool Publish_Textures(TextureStorage&,PreparedTextures&) noexcept;
}
