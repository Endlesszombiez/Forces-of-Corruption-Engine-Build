#pragma once
#include <cstdint>
namespace engine::input {
struct Mouse_Command_Mapping {std::int32_t Event,Action;};
// Exact initialized pairs at 1409cf230/1409cf2a0 in shipped 07daeeaec9d1.
// Include the sentinel; neither table owns runtime state.
inline constexpr Mouse_Command_Mapping Alternate_Mouse_Commands[]={
 {0,0},{1,1},{6,2},{2,3},{3,4},{7,5},{4,6},{5,7},{8,8},{9,18},{10,19},{11,20},{-1,-1}};
inline constexpr Mouse_Command_Mapping Primary_Mouse_Commands[]={
 {0,9},{1,10},{6,11},{2,12},{3,13},{7,14},{4,15},{5,16},{8,17},{9,18},{10,19},{11,20},{-1,-1}};
// Shared camera anchor at 140a61810: two floats in zero-initialized PE storage.
inline float* Camera_Mouse_Anchor() noexcept {static float anchor[2]{};return anchor;}
inline std::int32_t& Previous_Mouse_Event() noexcept {static std::int32_t event=-1;return event;}
}
