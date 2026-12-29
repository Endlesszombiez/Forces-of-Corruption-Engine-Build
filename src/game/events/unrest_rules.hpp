#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace engine::unrest {
struct Rules {
    int Base = 4, Conquest = 4, ConquestDays = 5, Response = 2;
    int Frigate = 50, Acclamator = 50, Victory = 75, Destroyer = 100;
    int Hero = 25, Tarkin = 75, Vader = 90, Threshold = 60;
    bool Sabotage = true, Destruction = true, Defection = true, DeathStar = true, AI = true;
};

// Stored as two ordinary campaign flags. No engine object pointers or new save chunks.
struct State {
    int Points = 0; // hundredths
    int Crossed = 0, Deadline = 0, Strike = 0, Occupied = 0;
    int Fear = 0, Outrage = 0, Spread = 0, Theft = 0;
    int Level() const { return Points / 100; }
    int Penalty() const {
        return Theft ? 100 : Points >= 8000 ? 50 : Points >= 6000 ? 25 : Points >= 4000 ? 10 : 0;
    }
    int Pack() const {
        return Points | Crossed << 14 | Deadline << 18 | Strike << 22 | Occupied << 24;
    }
    int Effects() const { return Fear | Outrage << 2 | Spread << 4 | Theft << 6; }
    static State Decode(unsigned a, unsigned b) {
        State s;
        if (a < (1u<<30) && (a & 16383) <= 10000) {
            s.Points = a & 16383;
            s.Crossed = (a >> 14) & 15;
            s.Deadline = (a >> 18) & 15;
            s.Strike = (a >> 22) & 3;
            s.Occupied = (a >> 24) & 63;
        }
        if (b < 128) {
            s.Fear = b & 3;
            s.Outrage = (b >> 2) & 3;
            s.Spread = (b >> 4) & 3;
            s.Theft = b >> 6;
        }
        return s;
    }
};

struct Forces {
    int Pressure = 0, Ground = 0, Buildings = 0, Heroes = 0;
    double Orbit = 1, Command = 1;
    bool Emperor = false;
    void Ship(int percent) { Orbit *= (100-percent)/100.; }
    void Hero(int percent, int reduction) {
        Command *= (100-percent)/100.;
        Heroes += reduction;
    }
    bool Suppressed() const { return Emperor || Orbit == 0 || Command == 0; }
    int Change() const {
        return int(std::lround(100 * (std::max(0,Pressure)*Orbit*Command -
            std::min(10,Ground) - Buildings - Heroes)));
    }
};

enum class Incident { None, Strike, Theft, Sabotage, Destroy, Coordinated };
struct Result { Incident Event = Incident::None; bool Revolt = false; };

inline int Stage(int level) { return std::clamp(level/20,0,5); }
inline constexpr int Risk[] = {5,10,20,30};
inline int Threshold(const Rules& r, int i) { return r.Threshold + 10*i; }

// The caller provides independent rolls. Visiting the UI never consumes a roll.
template<class Roll>
Result Advance(State& s, const Rules& r, const Forces& f, Roll&& roll) {
    if (f.Emperor) { s = {}; return {}; }
    const int before = s.Points;
    s.Points = std::clamp(before + f.Change(),0,10000);
    for (int* timer : {&s.Occupied,&s.Fear,&s.Outrage,&s.Spread,&s.Strike,&s.Theft})
        if (*timer) --*timer;
    if (s.Points < 4000) s.Crossed = 0;
    if (s.Points < 9000) s.Deadline = 0;
    if (f.Suppressed()) return {};
    Result result;
    if (s.Deadline) {
        if (--s.Deadline == 0) result.Revolt = true;
    } else if (s.Points == 10000) s.Deadline = r.Response;
    for (int i=0; i<4; ++i) {
        const int mark = 100*Threshold(r,i);
        if (before >= mark || s.Points < mark || (s.Crossed & (1<<i))) continue;
        s.Crossed |= 1<<i;
        if (!r.Sabotage || roll(100) >= Risk[i]) continue;
        const int outcome = roll(100);
        const auto incident = outcome < 30 ? Incident::Strike : outcome < 55 ? Incident::Theft :
            outcome < 75 || !r.Destruction ? Incident::Sabotage :
            outcome < 95 ? Incident::Destroy : Incident::Coordinated;
        // One headline per day even if a large shock crosses several thresholds.
        result.Event = std::max(result.Event, incident);
    }
    if (result.Event == Incident::Theft) s.Theft = 1;
    if (result.Event == Incident::Strike) s.Strike = std::max(1,s.Strike);
    if (result.Event == Incident::Sabotage) s.Strike = 2;
    return result;
}
}
