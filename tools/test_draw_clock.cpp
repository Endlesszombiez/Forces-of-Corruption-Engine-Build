#include "game/timing/campaign_clock.hpp"
#include "game/timing/fixed_step.hpp"
#include <cassert>
#include <cstdio>
#include <initializer_list>
void Publication_Timing() {
    engine::timing::Campaign_Clock timeline;
    auto& visual=timeline.visual;
    auto& sim=timeline.step;
    sim.Sample(7,9,10,30,10);
    sim.Sample(7,9,110,30,10);
    assert(sim.Commit() && sim.Credit()==2000);
    visual.Publish(7,3,10,1000000000);
    assert(visual.Matches(7,3,10) && !visual.Matches(8,3,10) &&
           !visual.Matches(7,4,10) && !visual.Matches(7,3,11));
    assert(visual.Fraction(1000000001,30)==1.f);
    visual.Captured(12000000);
    visual.Captured(2000000); // the repeat must not train the next capture
    visual.Publish(7,3,11,1100000000);
    assert(visual.Lead()==12000000 && sim.Credit()==2000);
    assert(visual.Fraction(1103000000,30)==.45f);
    assert(visual.Fraction(1099999999,30)==1.f && visual.Fraction(1103000000,0)==1.f);
    assert(visual.Fraction(1140000000,30)==1.f && visual.Fraction(2400000000,30)==1.f);
    visual.Captured(50000000);
    assert(visual.Fraction(1104000000,30)==1.f);
    visual.Publish(7,3,12,1200000000);
    assert(visual.Fraction(1200000000,30)==1.f);
    visual.Publish(7,3,13,1300000000);
    assert(!visual.Lead());
    visual.Captured(2000000);
    visual.Publish(7,3,15,1400000000);
    assert(!visual.Lead());
    visual.Captured(2000000);
    visual.Publish(8,3,16,1500000000);
    assert(!visual.Lead());
    visual.Captured(2000000);
    visual.Publish(8,4,17,1600000000);
    assert(!visual.Lead());
    visual.Captured(2000000);
    visual.Publish(8,4,18,1700000000);
    assert(visual.Lead() && sim.Credit()==2000);
    ++engine::timing::load_sequence;
    assert(timeline.Refresh() && !visual.Matches(8,4,18) && !visual.Lead());
}
int main() {
    Publication_Timing();
    for (unsigned start : {500u,0xfffffffdu}) {
        engine::timing::Draw_Clock draw;
        draw.Bind(5,60);
        assert(!draw.Repeat_Due(5,60,30,1000,start));
        draw.Begin(start);
        assert(!draw.Repeat_Due(5,60,30,1000,start+16));
        assert(draw.Repeat_Due(5,60,30,1000,start+17));
        assert(!draw.Repeat_Due(5,60,30,999,start+17));
        assert(!draw.Repeat_Due(6,60,30,2000,start+17));
        assert(!draw.Repeat_Due(5,120,30,2000,start+17));
        assert(!draw.Repeat_Due(5,60,0,2000,start+17));
        draw.Begin(start+50,true);
        assert(!draw.Repeat_Due(5,60,30,1000,start+58));
        assert(draw.Repeat_Due(5,60,30,1000,start+59));
        draw.Begin(start+59,true);
        assert(!draw.Repeat_Due(5,60,30,1000,start+59));
        draw.Bind(5,30);
        draw.Begin(start+60);
        assert(!draw.Repeat_Due(5,30,30,2000,start+100));
    }
    {
        // The observation never grants a step. Only the second SL sample
        // and successful Commit pay, including across timer wrap.
        for (unsigned start : {100u,0xfffffffdu}) {
            engine::timing::Fixed_Step step;
            step.Sample(6,12,start,30,start-30);
            assert(step.Credit()==900 && step.Delay()==4);
            assert(!step.Due_After_Draw(6,12,start+3,30,60));
            assert(step.Due_After_Draw(6,12,start+4,30,60));
            assert(!step.Due_After_Draw(7,12,start+4,30,60));
            assert(!step.Due_After_Draw(6,13,start+4,30,60));
            assert(!step.Due_After_Draw(6,12,start+4,120,60));
            assert(!step.Due_After_Draw(6,12,start+9,30,60));
            assert(!step.Due_After_Draw(6,12,start+4,30,144));
            assert(!step.Commit() && step.Credit()==900);
            step.Sample(6,12,start+4,30,start-30);
            assert(!step.Due_After_Draw(6,12,start+5,30,60));
            assert(step.Commit() && step.Credit()==20 && !step.Commit());
            step.Sample(6,13,start+104,30,start+4);
            assert(step.Credit()==3020 && !step.Due_After_Draw(6,13,start+105,30,60));
            step.Sample(6,13,start+105,0,start+4);
            assert(!step.Due_After_Draw(6,13,start+106,0,60));
        }
    }
    {
        engine::timing::Campaign_Clock timeline;
        auto& draw=timeline.draws;
        auto& sim=timeline.step;
        sim.Sample(5,10,100,30,100);
        draw.Bind(5,60);
        draw.Begin(100);
        draw.Align(100,30,0,3000000,10,true);
        draw.Begin(114);
        draw.Align(114,30,420,1000000,10,true);
        sim.Sample(5,10,220,30,220);
        assert(!timeline.Refresh() && sim.Credit()==3600 && draw.Delay(114)>0);
        assert(timeline.presentation.Split(220,40,220,30)==33);
        timeline.pacing.Completed(&sim,8,8,1,2);
        assert(timeline.pacing.Midpoint(&sim,10,10,220));
        ++engine::timing::load_sequence;
        assert(timeline.Refresh() && !timeline.Refresh());
        assert(!timeline.pacing.Midpoint(&sim,10,10,220));
        assert(!timeline.presentation.Take(220));
        assert(!draw.Active());
        draw.Bind(5,60);
        assert(!draw.Delay(220));
        sim.Sample(5,10,220,30,219);
        assert(sim.Credit()==30 && sim.Delay()==33);
    }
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
    // The first display needs 6 ms to publish, its same-sync successor
    // only 1 ms. Train through simultaneous wall-time and sync rollover.
    // A single moving average would wake too early on every repeat.
    for (auto origin:{0u,0xffffffd0u}) {
        engine::timing::Draw_Clock draw;
        draw.Bind(1,60);
        unsigned now=10;
        for (unsigned i=0;i<600;++i) {
            const unsigned sync=0xffffffffu+now*30/1000;
            const unsigned credit=now*30%1000;
            const bool fresh=i%2==0;
            assert(sync==0xffffffffu+i/2);
            draw.Begin(origin+now,true);
            draw.Align(origin+now,30,credit,fresh ? 6000000 : 1000000,sync,true);
            const auto delay=draw.Delay(origin+now);
            if (i==0) assert(delay==18); // No observed repeat yet.
            if (i==1) assert(delay==16);
            if (i==2) assert(delay==22);
            if (i>=2) {
                const auto finish=(now+(fresh ? 6u : 1u))*30%1000;
                assert(fresh ? finish>=500 && finish<530 : finish<30);
            }
            assert(delay>=9 && delay<=25);
            now+=delay;
        }
        assert(now==10011);
    }
    for (unsigned change=0;change<5;++change) {
        engine::timing::Draw_Clock draw;
        draw.Bind(1,60);
        draw.Begin(10);draw.Align(10,30,300,6000000,10,true);
        draw.Begin(28);draw.Align(28,30,840,1000000,10,true);
        if (change==0) draw.Bind(2,60);
        if (change==1) draw.Align(28,30,1000,1000000,10,true);
        draw.Begin(44);
        draw.Align(44,30,320,6000000,change==2 ? 12 : 11,change!=3);
        assert(draw.Delay(44)==(change==4 ? 22u : 17u));
    }
    // A third draw in one sync neither alternates the labels nor trains
    // the repeat cost.
    {
        engine::timing::Draw_Clock draw;
        draw.Bind(1,60);
        draw.Begin(0);draw.Align(0,30,0,6000000,1,true);
        draw.Begin(11);draw.Align(11,30,330,1000000,1,true);
        draw.Begin(28);draw.Align(28,30,840,7500000,1,true);
        assert(draw.Delay(28)==16);
        draw.Begin(44);draw.Align(44,30,320,6000000,2,true);
        assert(draw.Delay(44)==22);
    }
    // Other presentation ratios keep the legacy predictor unchanged.
    for (unsigned fps:{30u,75u,90u,120u}) {
        engine::timing::Draw_Clock legacy,split;
        legacy.Bind(1,fps);split.Bind(1,fps);
        unsigned now=0;
        for (unsigned i=0;i<120;++i) {
            legacy.Begin(now,true);split.Begin(now,true);
            auto cost=i%2 ? 1000000u : 3000000u;
            legacy.Align(now,30,now*30%1000,cost);
            split.Align(now,30,now*30%1000,cost,now*30/1000,true);
            assert(legacy.Delay(now)==split.Delay(now));
            now+=legacy.Delay(now);
        }
    }
    // A sub-millisecond repeat would otherwise be admitted only after
    // the next simulation step. Wake for owner work but keep both deadlines.
    {
        engine::timing::Draw_Clock draw;
        draw.Bind(5,60);
        draw.Begin(16);
        draw.Align(16,30,480,400000,123,true);
        const auto due=draw.Delay(16);
        assert(due==17);
        assert(draw.Rest(16,16,18)==due-2);
        assert(draw.Rest(16,16,due)==due-2);
        assert(draw.Rest(16,16,due-1)==due-1);
        assert(draw.Rest(16,16,due+3)==due);
        assert(draw.Rest(16+due-1,16,18)==0);
        assert(draw.Delay(16+due-1)==1);
        assert(draw.Delay(16+due)==0);
        assert(draw.Rest(34,16,18)==0);
        draw.Bind(0,60);
        assert(!draw.Active());
    }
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
