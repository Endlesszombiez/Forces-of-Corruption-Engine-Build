#pragma once
#include <cstddef>
#include "game/io/dynamic_vector.hpp"
namespace engine::ui {
enum class Diagnostic_Overlay_Kind { Network, Profile };
struct Diagnostic_Overlay {
    std::uint8_t Enabled,Padding[7];
    void* Font; // Borrowed from the shared font manager.
    DynamicVectorClass<void*> Lines;
    std::int32_t Used;
    union {std::int32_t Rate;std::uint32_t Last_Update;};
};
static_assert(sizeof(Diagnostic_Overlay)==0x30 && offsetof(Diagnostic_Overlay,Lines)==0x10 && offsetof(Diagnostic_Overlay,Used)==0x28 && offsetof(Diagnostic_Overlay,Rate)==0x2c);
Diagnostic_Overlay* Network_Diagnostic_Overlay();
Diagnostic_Overlay* Profile_Diagnostic_Overlay();
// Recovered static finalizers release vector storage only. Callers must disable
// rows while scenes/renderables are still alive, before this operation.
void Release_Diagnostic_Overlay_Storage(Diagnostic_Overlay_Kind);
// Explicit shutdown uses the existing row cleanup first; failure retains storage.
void Shutdown_Diagnostic_Overlay(Diagnostic_Overlay_Kind);
}
