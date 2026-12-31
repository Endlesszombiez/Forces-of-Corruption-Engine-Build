#pragma once
#include "draw_clock.hpp"
#include "publication_clock.hpp"
#include "fast_forward.hpp"
#include "fixed_step.hpp"
#include "presentation_wait.hpp"

namespace engine::timing {
// ACT and the native slot loader run on the same owner. A save can
// restore the very same mode address and sync number. Neither identifies
// a timeline. Device resets and rejected snapshots must preserve debt.
inline std::uint64_t load_sequence=0;
struct Campaign_Clock {
    Fixed_Step step;
    Fast_Forward_Pacing pacing;
    Presentation_Wait presentation;
    Draw_Clock draws;
    Publication_Clock visual;
    std::uint64_t observed=load_sequence;

    bool Refresh() noexcept {
        if (observed==load_sequence) return false;
        *this=Campaign_Clock{};
        return true;
    }
};
}
