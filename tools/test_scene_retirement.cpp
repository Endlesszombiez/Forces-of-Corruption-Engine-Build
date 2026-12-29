#include "game/render/scene_retirement.hpp"
#include <cassert>
#include <cstdio>
using engine::graphics::Scene_Retirement;
using engine::graphics::Retirement_Watch;
int main() {
    int groups[513]{};
    auto pair=[&](Scene_Retirement& r) {
        assert(r.Add(groups+1) && r.Add(groups) && r.Start(2,12,30));
        assert(!r.Add(groups+2));
        r.Task(groups+2);
        r.Check(2,12,30);
    };
    for (unsigned failure=0;failure<=6;++failure) {
        Scene_Retirement r;
        pair(r);
        if (failure==1) r.Task(groups);
        if (failure==2) r.Check(2,12,32);
        r.Take(groups+(failure==3 ? 0 : 1),12,30);
        if (failure!=4) r.Take(groups,11,31);
        if (failure==5) r.Take(groups+2,10,32);
        assert(r.Finish(0,10,failure==6 ? 33 : 32)==!failure);
    }
    Scene_Retirement outer,inner;
    pair(outer);
    pair(inner);
    {
        Retirement_Watch watch(outer);
        { Retirement_Watch nested(inner); Retirement_Watch::Task(groups); }
        assert(inner.Error() && !outer.Error());
        Retirement_Watch::Task(groups+1);
        assert(outer.Error());
    }
    Scene_Retirement duplicate,full,empty,wrap;
    assert(!empty.Start(0,1,0) && !empty.Add(nullptr));
    assert(duplicate.Add(groups) && duplicate.Add(groups) && !duplicate.Start(2,12,30));
    assert(wrap.Add(groups) && !wrap.Start(1,1,UINT64_MAX));
    for (int i=0;i<512;++i) assert(full.Add(groups+i));
    assert(!full.Add(groups+512) && !full.Start(513,600,1));
    assert(full.Start(512,600,1));
    for (unsigned i=0;i<512;++i) full.Take(groups+i,600-i,1+i);
    assert(full.Finish(0,88,513));
    std::puts("Deferred removal order, task veto, revision, capacity and wrap passed");
}
