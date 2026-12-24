#pragma once
#include <cstdint>
#include <d3d9.h>
class RefCountClass;
namespace engine::graphics {
using Frame_Recovery=std::int32_t(*)();
// The full engine installs its actual reset service at module initialization.
// Native hosts install their reset coordinator before rendering frames.
void Set_Frame_Recovery(Frame_Recovery) noexcept;
std::uint32_t& Completed_Render_Frames() noexcept;
RefCountClass* Deferred_Frame_Resource() noexcept; // borrowed
void Assign_Deferred_Frame_Resource(RefCountClass*); // retains a changed value
void Clear_Deferred_Frame_Resource();
int Initialize_Frame_Resource_On_Exit() noexcept;
// Runs actual presentation, cache invalidation, diagnostic advancement, texture
// reload draining and deferred release. Returns the presentation HRESULT.
// Resource/reload exceptions propagate with their existing retry ownership.
HRESULT Complete_Render_Frame();
}
