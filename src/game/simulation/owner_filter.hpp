#pragma once
#include <cstdint>
namespace engine::simulation {
// Shared scan selectors remain live across callbacks and after a scan returns.
struct Owner_Filter_State {
    std::uint8_t Alternate=0;
    std::int32_t Owner=-1;
};
inline Owner_Filter_State& Owner_Filter(){static Owner_Filter_State state;return state;}
}
