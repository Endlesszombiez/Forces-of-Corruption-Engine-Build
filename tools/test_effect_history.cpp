#include "game/render/effect_history.hpp"
#include <cassert>
#include <thread>
#include <limits>
using namespace engine::graphics::effects;

int main() {
    auto ids=std::make_unique<Identity>();
    int record,emitter;
    const auto a=ids->Get(&record,1,&emitter,0);
    assert(a && a==ids->Get(&record,1,&emitter,0));
    const auto b=ids->Get(&record,1,&emitter,1);
    assert(a!=b && b!=ids->Get(&record,2,&emitter,1));
    ids->next=~Id{};
    assert(!ids->Get(&record,1,&emitter,3));
    Point zero{};
    float point[]={2,4,-2};
    assert(zero.Blend(point,.5f) && point[0]==1 && point[1]==2 && point[2]==-1);
    point[0]=65;
    assert(!zero.Blend(point,.5f) && point[0]==65);
    point[0]=std::numeric_limits<float>::quiet_NaN();
    assert(!zero.Blend(point,.5f));

    Timeline history;
    auto* p=history.Begin(1,0xffffffffu);
    assert(p && !history.Read());
    for (unsigned i=1;i<=Packet::Limit;++i) assert(p->Append(i,{{float(i),2,3}}));
    assert(history.Finish());
    // A second presentation of this tick must not overwrite its packet.
    assert(!history.Begin(1,0xffffffffu) && !history.Read());
    auto deadline=Clock::now()+std::chrono::seconds(3);
    do {
        p=history.Begin(1,0);
        assert(Clock::now()<deadline);
        std::this_thread::yield();
    } while (!history.Read());
    assert(p);
    for (unsigned i=1;i<=Packet::Limit;++i)
        assert(history.Read()->Find(i) && history.Read()->Find(i)->xyz[0]==float(i));
    assert(!history.Read()->Find(Packet::Limit+1));
    assert(p->Append(1,zero) && p->Append(1,{{1,2,3}}));
    assert(history.Finish());
    do {
        p=history.Begin(1,1);
        assert(Clock::now()<deadline);
        std::this_thread::yield();
    } while (!history.Read());
    assert(!history.Read()->Find(1));
    assert(p && !p->Append(0,zero) && !history.Finish());
    assert(history.Begin(2,1) && !history.Read());
    for (unsigned i=0;i<300;++i) {
        if (auto* write=history.Begin(2,i)) {
            for (unsigned j=1;j<=Packet::Limit;++j) write->Append(j,zero);
            if (i%2) assert(!write->Append(3,zero));
            assert(history.Finish()==(i%2==0));
        }
        if (i%5==0) history.Reset();
    }
    {
        Frame outer(true,1,55);
        Frame nested(true,1,55);
        Reset();
    }
    assert(!active && !stream);
    std::puts("Effect generation, tick wrap, collision, cut, overflow, asynchronous retirement and reset passed");
}
