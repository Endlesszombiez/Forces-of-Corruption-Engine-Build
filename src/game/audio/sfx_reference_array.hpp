#pragma once
#include "game/audio/sfx_event_reference.hpp"
#include "game/io/dynamic_vector.hpp"
#include <cstdint>
namespace audio {
using SFXReferenceArray = DynamicVectorClass<SFXEventReferenceClass>;
// Recovered one-slot dispatch table, now backed by the engine's deleting destructor.
void Bind_SFX_Reference_Array_VTable(void* array) noexcept;
void Initialize_SFX_Reference_Array(void* array) noexcept;
void* Destroy_SFX_Reference_Array(void* array, std::uint32_t flags);
void Append_SFX_Reference_Array(void* array, const std::string& name);
}
