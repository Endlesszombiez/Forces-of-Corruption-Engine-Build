#pragma once
#include "game/render/effect_object.hpp"
#include "game/render/particle_constants.hpp"
#include "game/render/effect_loading.hpp"
#include <string>
namespace engine::graphics {
// Same recovered two-method reference-list interface as the particle lists.
// Owns one reference per member. Calls serialize on the renderer/asset owner.
Particle_Reference_List& Effect_Cache_Registry() noexcept;
bool Cache_Effect(alD3dEffect* effect);
void Clear_Effect_Cache();
std::uint8_t Effect_Cache_Ready() noexcept;
void Update_Effect_Cache_Ready() noexcept;
std::string Effect_Cache_Key(const char* name);
alD3dEffect* Find_Cached_Effect(const char* name);
void Add_Effect_Search_Path(const char* prefix);
void Clear_Effect_Search_Paths() noexcept;
std::size_t Effect_Search_Path_Count() noexcept;
const std::string& Effect_Search_Path(std::size_t index);
// Successful output is borrowed from the cache; caller AddRef if retaining it.
// Missing file returns HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND), not a dummy.
HRESULT Load_Cached_Effect_File(const char* name,const char* extension,
    const Effect_Load_Options& options,alD3dEffect** output) noexcept;
HRESULT Reload_Cached_Effect_Files(bool force,alD3dEffect* skip,
    const Effect_Load_Options& options) noexcept;
HRESULT Reload_All_Cached_Effects(alD3dEffect* skip,alD3dEffect* context,
    const Effect_Load_Options& options) noexcept;
HRESULT Set_Cached_Effect_State_Manager(void* manager) noexcept;
}
