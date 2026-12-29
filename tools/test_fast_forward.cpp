// Standalone C++17 test, compile with the project's src include directory.
#include "game/timing/fast_forward.hpp"
#include <cassert>

int main() {
    engine::timing::Fast_Forward_Pacing pacing;
    int first = 0, next = 0;
    assert(!pacing.Midpoint(&first, 2, 2, 1000));
    pacing.Completed(&first, 4, 2, 90, 100);
    assert(!pacing.Midpoint(&first, 6, 4, 179)); // costly render
    assert(pacing.Midpoint(&first, 6, 4, 180));
    assert(!pacing.Midpoint(&first, 6, 2, 200)); // paused
    assert(!pacing.Midpoint(&first, 5, 3, 200));
    assert(!pacing.Midpoint(&first, 7, 5, 200));
    assert(!pacing.Midpoint(&first, 10, 8, 200)); // missed presentation
    assert(!pacing.Midpoint(&next, 6, 4, 200));
    assert(!pacing.Midpoint(nullptr, 6, 4, 200));
    pacing.Completed(&first, 6, 4, 180, 182);
    assert(!pacing.Midpoint(&first, 6, 4, 300)); // waiting on same step
    assert(!pacing.Midpoint(&first, 8, 6, 300)); // regular draw
    pacing.Completed(&first, 8, 6, 301, 303);
    assert(!pacing.Midpoint(&first, 10, 8, 335));
    assert(pacing.Midpoint(&first, 10, 8, 336));
    pacing.Completed(&next, 0xfffffffcu, 0xffffffffu, 0xfffffffeu, 1);
    assert(pacing.Midpoint(&next, 0xfffffffeu, 1, 34));
    pacing = {};
    assert(!pacing.Midpoint(&next, 0xfffffffeu, 1, 34));
}
