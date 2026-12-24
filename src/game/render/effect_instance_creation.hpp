#pragma once
#include "game/render/effect_globals.hpp"
#include "game/render/effect_instance.hpp"
namespace engine::graphics {
// Null effect clears the old binding, matching a failed original name lookup.
// Allocation failure preserves the destination. Factory outputs have refcount0;
// the instance retains one reference to its effect and each owned parameter.
HRESULT Bind_Instance_Effect(alD3dEffectInstance& target,alD3dEffect* effect) noexcept;
HRESULT Bind_Named_Effect_Instance(alD3dEffectInstance& target,const char* name,
    const Effect_Load_Options& options,bool may_load) noexcept;
HRESULT Create_Named_Effect_Instance(const char* name,const Effect_Load_Options& options,
    bool may_load,alD3dEffectInstance** output) noexcept;
}
namespace leaf {
void* Create_Named_Effect_Instance(const char* name);
}
