// Build with cl /std:c++20 /EHsc /I src tools/test_imperial_unrest.cpp
#include "game/events/unrest_rules.hpp"
#include <cassert>

using namespace engine::unrest;

int main() {
    Rules rules;
    Forces f{8};
    f.Ship(rules.Acclamator);
    assert(f.Change()==400);
    f.Ship(rules.Victory);
    assert(f.Change()==100);
    f.Hero(rules.Hero,2);
    assert(f.Change()==-125);
    f.Ship(rules.Destroyer);
    assert(f.Suppressed() && f.Change()==-200);

    State s{10000,15,2,2,63,3,3,3,1};
    auto copy=State::Decode(s.Pack(),s.Effects());
    assert(copy.Pack()==s.Pack() && copy.Effects()==s.Effects());
    assert(copy.Points==10000 && copy.Strike==2 && copy.Deadline==2 && copy.Occupied==63);
    assert(copy.Theft && copy.Spread==3 && copy.Fear==3 && copy.Outrage==3);
    auto missing=State::Decode(0xfa0a1f01,0xfa0a1f01);
    assert(!missing.Pack() && !missing.Effects());
    auto never=[](int){ assert(false); return 0; };
    Advance(s,rules,f,never);
    assert(s.Deadline==2 && s.Points==9800 && s.Strike==1 && !s.Theft && s.Occupied==62);
    f.Emperor=true;
    Advance(s,rules,f,never);
    assert(!s.Pack() && !s.Effects());

    f={8};
    s={9500};
    assert(!Advance(s,rules,f,never).Revolt && s.Deadline==2);
    assert(!Advance(s,rules,f,never).Revolt && s.Deadline==1);
    Forces blockade{8};
    blockade.Ship(100);
    assert(!Advance(s,rules,blockade,never).Revolt && s.Deadline==1);
    assert(Advance(s,rules,f,never).Revolt);
    s={9000,15,1};
    f.Ground=9;
    assert(!Advance(s,rules,f,never).Revolt && !s.Deadline && s.Points==8900);

    f={1};
    int calls=0;
    auto destroy=[&](int bound) { assert(bound==100); return ++calls%2 ? 0 : 90; };
    s={5900};
    assert(Advance(s,rules,f,destroy).Event==Incident::Destroy && calls==2);
    assert(s.Crossed==1 && s.Penalty()==25);
    s.Points=5900;
    Advance(s,rules,f,never);
    s.Points=3800;
    Advance(s,rules,f,never);
    assert(!s.Crossed && !s.Penalty());
    s.Points=5900;
    rules.Destruction=false;
    assert(Advance(s,rules,f,destroy).Event==Incident::Sabotage && s.Strike==2);
    rules.Sabotage=false;
    f.Pressure=50;
    Advance(s,rules,f,never);
    assert(s.Crossed==15 && s.Penalty()==50 && s.Strike==1);

    rules={};
    f={1};
    for (int i=0;i<4;++i) {
        s={Threshold(rules,i)*100-100};
        int rolls=0;
        auto miss=[&](int){ ++rolls; return Risk[i]; };
        assert(Advance(s,rules,f,miss).Event==Incident::None && rolls==1);
        assert(s.Crossed==(1<<i));
    }
    for (auto incident : {Incident::Strike, Incident::Theft, Incident::Sabotage,
                          Incident::Destroy, Incident::Coordinated}) {
        constexpr int sample[]{0,0,30,55,75,95};
        int rolls=0;
        auto hit=[&](int){ return ++rolls==1 ? 4 : sample[int(incident)]; };
        s={5900};
        assert(Advance(s,rules,f,hit).Event==incident && rolls==2);
        if (incident==Incident::Theft) {
            assert(s.Penalty()==100);
            Advance(s,rules,f,never);
            assert(s.Penalty()==25);
        }
    }
    // A large jump rolls each newly crossed threshold once, with just one incident.
    calls=0;
    s={3900};
    f={60};
    assert(Advance(s,rules,f,destroy).Event==Incident::Destroy && calls==8);
    assert(s.Crossed==15 && s.Level()==99);
    s={0,0,0,0,rules.ConquestDays};
    Forces quiet;
    for(int i=0;i<rules.ConquestDays;++i) Advance(s,rules,quiet,never);
    assert(!s.Occupied);
}
