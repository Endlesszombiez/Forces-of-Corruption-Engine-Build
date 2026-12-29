#include "game/timing/draw_clock.hpp"
#include <cassert>
#include <cstdio>
#include <initializer_list>
int main() {
    engine::timing::Draw_Clock clock;
    assert(!clock.Active() && !clock.Delay(100));
    for (auto fps : {30u,60u,75u,144u,200u}) {
        clock.Bind(5,fps);
        unsigned start=0xffffffe0u, now=start;
        for (unsigned i=0;i<120*fps;++i) {
            clock.Begin(now);
            auto draw_cost=i%4;
            auto rest=clock.Rest(now+draw_cost,now,4);
            assert(rest+draw_cost<=4);
            now+=draw_cost+rest;
            now+=clock.Delay(now);
            assert(clock.Delay(now)==0);
            assert(now-start==((i+1)*1000+fps-1)/fps);
        }
        assert(now-start==120000);
    }
    clock.Bind(2,60);
    assert(clock.Delay(100)==0);
    clock.Begin(100);
    assert(clock.Rest(101,100,0)==0);
    assert(clock.Rest(104,100,7)==3);
    assert(clock.Rest(104,100,34)==13);
    clock.Begin(3000);
    assert(clock.Delay(3000)==17);
    clock.Bind(0,60);
    assert(!clock.Active() && !clock.Delay(3000));
    std::puts("Draw deadlines, split waits, unsigned wrap, stall and mode reset passed");
}
