#pragma once
#include <array>
#include <cstdint>
namespace engine::camera {
// Camera selection, tracks and shake share this stream. Free effects and
// deterministic simulation use different owners/streams.
// Group flybys use native storage. The scope helper remains for legacy callers.
std::uint32_t& Random_State() noexcept;
void Reset_Cinematic_Random() noexcept;
using Legacy_Cinematic_Entry=bool(*)(void*,void*,void*);
bool Invoke_Legacy_Cinematic(std::uint32_t& legacy,void* self,void* mode,void* objects,Legacy_Cinematic_Entry entry);
// Native adapter for callers that still pass the legacy vector layout.
bool Start_Group_Cinematic_Legacy(void* self,void* mode,void* objects);
// Noise frequency, noise offset, X/Y amplitude, roll, ease in, ease out.
std::array<float,7> Build_Noise_Parameters(float strength,float distance,std::int32_t ticks);
}
