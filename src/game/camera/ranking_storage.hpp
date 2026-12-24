#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/identity_map.hpp"
namespace engine::camera {
// b38ff0 primary and b39008 map alias share one nonpolymorphic record.
// Output entries and map keys are borrowed; map values are integer counts.
struct Ranking_State {game_stl::Vector<void*> Output;foundation::IdentityMap References;};
static_assert(offsetof(Ranking_State,Output)==0);
static_assert(offsetof(Ranking_State,References)==0x18);
static_assert(sizeof(Ranking_State)==0x58);
Ranking_State& Camera_Ranking();
const Ranking_State* Peek_Camera_Ranking() noexcept;
int Initialize_Camera_Ranking();
void Shutdown_Camera_Ranking() noexcept;
// Concurrent ranking/initialization/shutdown and callback destruction unsupported.
}
