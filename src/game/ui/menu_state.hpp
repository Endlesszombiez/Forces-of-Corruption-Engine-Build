#pragma once
#include <cstdint>
namespace engine::ui {
// Distinct raster release obligations and primary-scene render primitives.
// RG owns explicit cleanup; no automatic resource destruction at CRT shutdown.
struct Main_Menu_Resource_State {
 void* Raster_A=nullptr;void* Raster_B=nullptr;
 void* Primitive_A=nullptr;void* Primitive_B=nullptr;
};
inline Main_Menu_Resource_State& Main_Menu_Resources(){static constinit Main_Menu_Resource_State resources;return resources;}
// One signed view of the original 32-bit dialog ID; failed creation is -1.
inline std::int32_t& Main_Menu_Dialog_Id(){static std::int32_t id=-1;return id;}
// Set only by completed menu publication; clear follows existing menu cleanup.
inline std::uint8_t& Main_Menu_Active(){static std::uint8_t active=0;return active;}
// Process one-time latch, owned overlay primitive and independent wraparound timer.
// Explicit callback/RG cleanup owns deletion; no automatic resource teardown.
struct Main_Menu_Fade_State {std::uint8_t Started=0;void* Primitive=nullptr;std::uint32_t Started_At=0;};
inline Main_Menu_Fade_State& Main_Menu_Fade(){static constinit Main_Menu_Fade_State fade;return fade;}
}
