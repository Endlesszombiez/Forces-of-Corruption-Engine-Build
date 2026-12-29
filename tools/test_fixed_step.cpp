#include "game/timing/fixed_step.hpp"
#include <cassert>
#include <cstdio>
#include <initializer_list>

using engine::timing::Fixed_Step;

int main() {
    for (unsigned rate : {10u, 20u, 30u, 45u, 60u, 120u}) {
        Fixed_Step clock;
        unsigned frame = 0;
        constexpr unsigned start = 0xfffff000u;
        for (unsigned ms = 0; ms <= 120000; ++ms) {
            clock.Sample(1, frame, start + ms, rate, start);
            if (!clock.Delay()) {
                assert(clock.Commit());
                ++frame;
            }
            assert(!clock.Commit());
            assert(frame == ms * rate / 1000);
            assert(clock.Credit() == ms * rate % 1000);
        }
    }

    Fixed_Step clock;
    clock.Sample(1, 100, 10000, 30, 0);
    assert(clock.Commit()); // no debt from loading
    clock.Sample(1, 101, 10349, 30, 10000);
    assert(clock.Credit() == 10470);
    clock.Sample(1, 101, 10349, 0, 10000);
    clock.Sample(1, 101, 90349, 0, 10000);
    assert(!clock.Commit() && clock.Credit() == 10470);
    for (unsigned i=0;i<50;++i) {
        clock.Sample(1,102+i,90349+i,0,10000);
        assert(!clock.Commit() && clock.Credit()==10470);
    }
    clock.Sample(1,152,90400,120,10000);
    for (unsigned i = 0; i < 10; ++i) {
        assert(clock.Delay() == 0 && clock.Commit());
        clock.Sample(1, 153 + i, 90400, 120, 10000);
    }
    assert(clock.Credit() == 470 && clock.Delay() == 5);
    clock.Sample(1, 162, 90405, 30, 10000);
    assert(clock.Commit() && clock.Credit() == 70);
    clock.Sample(1, 163, 90505, 30, 90405);
    clock.Sample(1, 163, 90605, 30, 90405); // withheld command, no tick charged
    assert(clock.Credit() == 6070);
    clock.Sample(1, 0, 90605, 30, 90605); // restore in the same mode
    assert(!clock.Commit() && clock.Delay() == 34);
    clock.Sample(2, 0, 91000, 30, 90999);
    assert(clock.Credit() == 30);
    clock.Sample(0, 0, 92000, 0, 91000);
    assert(clock.Credit() == 0 && !clock.Commit());
    std::puts("Fixed-step cadence, wrap, stall, pause, rate, admission and restore passed");
}
