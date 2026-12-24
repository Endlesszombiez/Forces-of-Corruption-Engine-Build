#pragma once
#include "game/render/effect_cache.hpp"
namespace engine::graphics {
alD3dEffect* Default_Effect() noexcept;
alD3dEffect* Global_Engine_Effect() noexcept;
alD3dEffect* Alamo_Engine_Effect() noexcept;
bool Effects_Initialized() noexcept;
// Returned pointers are borrowed. Loading is restricted to the render thread.
alD3dEffect* Find_Engine_Effect(const char* name,const Effect_Load_Options& options,bool may_load);
HRESULT Initialize_Engine_Effects(const Effect_Load_Options& options) noexcept;
std::uint32_t Shutdown_Engine_Effects() noexcept;
void Release_Default_Effect() noexcept;
void Release_Global_Engine_Effect() noexcept;
void Release_Alamo_Engine_Effect() noexcept;
}
