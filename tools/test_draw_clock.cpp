#include "game/timing/draw_clock.hpp"
#include "game/timing/fixed_step.hpp"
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
    assert(!clock.Yield_To_Step(1,0,0));
    clock.Bind(10,30);
    clock.Begin(0xfffffff0u);
    assert(!clock.Yield_To_Step(0,0xfffffff0u,17));
    assert(clock.Yield_To_Step(1,0xfffffff0u,17));
    assert(clock.Yield_To_Step(2,0,0));
    assert(!clock.Yield_To_Step(3,0,0));
    clock.Begin(20);
    assert(!clock.Yield_To_Step(54,0,0));
    assert(clock.Yield_To_Step(28,28,0));
    clock.Bind(11,30);
    assert(!clock.Yield_To_Step(28,28,0));

    // At 17 ms per update plus a 7 ms draw, two draws fit in 33.3 ms.
    // Overshooting a single deadline must not halve long-run throughput.
    for (bool carry:{false,true}) {
        engine::timing::Fixed_Step sim;
        engine::timing::Draw_Clock draw;
        draw.Bind(1,60);
        unsigned now=0,frame=0,drawn=0;
        for (;now<20000 && drawn<2000;++drawn) {
            unsigned sampled=now;
            sim.Sample(1,frame,now,30,0);
            if (sim.Commit()) { ++frame; now+=17; }
            now+=draw.Delay(now);
            draw.Begin(now,carry);
            assert(draw.Delay(now)>=9 && draw.Delay(now)<=17);
            now+=7;
            now+=draw.Rest(now,sampled,sim.Delay());
        }
        assert(frame>=599 && frame<=600);
        assert(carry ? drawn>=1199 && drawn<=1201 : drawn<650);
    }
    // Long stalls retain at most one half-period, even across a wrap.
    clock.Bind(2,60);
    clock.Begin(0xffffff00u,true);
    clock.Begin(800,true);
    assert(clock.Delay(800)==9);
    clock.Begin(809,true);
    assert(clock.Delay(809)==16);
    // The next fixed step can become due inside a pre-draw sleep.
    // A late consumer wake must not spend the same idle budget twice.
    clock.Bind(6,60);
    clock.Begin(0xfffffff8u);
    assert(clock.Step_Wait(0xfffffffbu,0xfffffff8u,10)==7);
    assert(clock.Step_Wait(0xfffffffbu,0xfffffff8u,17)==0);
    assert(clock.Step_Wait(0xfffffffbu,0xfffffff8u,18)==0);
    assert(clock.Rest(1,0xfffffff8u,10)==1);
    assert(!clock.Rest(2,0xfffffff8u,10));
    assert(!clock.Step_Wait(2,0xfffffff8u,10));
    assert(clock.Yield_To_Step(2,0xfffffff8u,10));
    assert(clock.Step_Wait(2,2,3)==3);
    assert(clock.Yield_To_Step(5,2,3));
    assert(!clock.Step_Wait(5,5,1));
    assert(!clock.Yield_To_Step(6,5,1));
    assert(!clock.Yield_To_Step(9,5,1));
    clock.Begin(9);
    assert(clock.Step_Wait(9,9,1)==1);

    // A long update exhausts the half-period carry. Snapping to the
    // nearest grid point would replace the 9 ms recovery with 24 ms.
    clock.Bind(8,60);
    clock.Begin(26,true);
    clock.Begin(53,true);
    assert(clock.Delay(53)==9);
    clock.Align(34,30,20,7000000);
    assert(clock.Delay(53)==9);

    // Start on each possible phase, including timer rollover. A stable
    // 2 ms producer finishes on a fixed-step deadline every second draw.
    for (unsigned offset=0;offset<33;++offset) {
        engine::timing::Draw_Clock draw;
        draw.Bind(5,60);
        const auto origin=0xffffff00u;
        unsigned now=origin+offset;
        unsigned aligned=0;
        for (unsigned i=0;i<600;++i) {
            draw.Begin(now,true);
            draw.Align(now,30,((now-origin)*30u)%1000,2000000);
            const auto delay=draw.Delay(now);
            assert(delay>=9 && delay<=25);
            if (i) {
                const auto phase=((now-origin+2)*30u)%1000;
                assert(phase<30 || (phase>=500 && phase<530));
                aligned+=phase<30;
            }
            now+=delay;
        }
        assert(aligned>=299 && now-origin>=9991 && now-origin<=10042);
    }
    clock.Bind(7,60);
    clock.Begin(42);
    clock.Align(42,30,1010,2000000);
    assert(clock.Delay(42)==17);
    clock.Align(42,30,0,9000000);
    assert(clock.Delay(42)==17);
    clock.Align(42,24,0,2000000);
    assert(clock.Delay(42)==17);
    // Charge every tick after a 600 ms spawn with a 30 Hz presentation cap.
    for (auto fps:{30u,60u,75u,144u}) {
        engine::timing::Fixed_Step sim;
        engine::timing::Draw_Clock draw;
        draw.Bind(1,fps);
        unsigned now=0,frame=0,coalesced=0,drawn=0;
        for (unsigned pump=0;now<12000 && pump<10000;++pump) {
            unsigned sampled=now;
            sim.Sample(1,frame,now,30,0);
            if (sim.Commit()) {
                ++frame;
                now+=frame==40 ? 600 : 4;
                if (draw.Yield_To_Step(now,sampled,sim.Delay())) { ++coalesced; continue; }
            }
            now+=draw.Delay(now);
            draw.Begin(now);
            ++drawn;
            now+=1;
            now+=draw.Rest(now,sampled,sim.Delay());
        }
        assert(now>=12000 && frame>=359 && frame<=360 && drawn>300 && coalesced);
        assert(frame*1000+sim.Credit()<=now*30);
    }
    std::puts("Draw deadlines, recovery, split waits, unsigned wrap, stall and mode reset passed");
}
