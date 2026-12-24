#pragma once
#include <cstdint>
namespace audio {
// Focus gates one pause lease with Active; explicit pauses nest independently.
void Pause_For_Focus(void* owner);
void Resume_From_Focus(void* owner);
void Pause_All(void* owner);
void Resume_All(void* owner);
// Apply both preferences before asking Miles to service active playback.
void Service_With_Preferences(std::int32_t first,std::int32_t second);
std::int32_t Set_Service_Preferences(std::uintptr_t unused,std::uint32_t first,std::uint32_t second);
}
