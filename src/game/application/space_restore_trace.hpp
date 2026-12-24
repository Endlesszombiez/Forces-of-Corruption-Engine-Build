#pragma once
#include <cstdint>
#include <cstdio>
#include <cstring>

// Private ion save/reload observer. Sample existing decisions only on the
// simulation thread. No extra gameplay queries.
namespace engine::application::space_trace {
inline thread_local bool active = false;
inline constexpr unsigned Visibility_Updates = 10;
inline constexpr unsigned Reveal_Limit = 4096;
inline thread_local unsigned reveals = 0, queries = 0;
bool Observing_Visibility() noexcept;
template<class View> void Observe_Thresholds(const char* phase,const View& view) noexcept {
    if (!Observing_Visibility()) return;
    for (const auto& s:view.Sources)
        std::fprintf(stderr,"Fork ion threshold: phase=%s frame=%u actor=%u owner=%u squared=%.9g\n",
                     phase,view.Frame,s.Actor,s.Owner,s.State->Threshold);
}
// Track firing and hardpoint decisions through the later cruiser volleys.
inline constexpr unsigned Hardpoint_Updates = 64;
inline constexpr unsigned Random_Access_Limit = 4096;
inline thread_local bool hardpoints = false;
inline thread_local unsigned frame = 0;
// Ordered live formations only. Slot indices come from the target's own list.
void Observe_Formation(const void* queue,const char* event,int index=-1,
                       unsigned actor=0x3fffff,const void* coordinator=nullptr,
                       unsigned sync=0,unsigned period=0) noexcept;
void Observe_Player_Trees(const void* mode,const char* phase) noexcept;
void Observe_Firing_Reset(const void* point,bool same_target,unsigned before,bool loading) noexcept;
inline std::uint32_t Id(const void* object) noexcept {
    std::uint32_t id = 0x3fffff;
    if (object) std::memcpy(&id,static_cast<const char*>(object)+0x50,sizeof id);
    return id;
}
// Record only the two existing probe calls during an order comparison.
// An aim lookup may resolve a different, contained target.
struct Order_Probe;
inline thread_local Order_Probe* order_probe = nullptr;
struct Order_Probe {
    Order_Probe* previous = order_probe;
    const char* outcome = "missing";
    unsigned effective = 0x3fffff;
    int point = -1, count = 0, choice = -1;
    Order_Probe() noexcept { order_probe = this; }
    ~Order_Probe() { order_probe = previous; }
    Order_Probe(const Order_Probe&) = delete;
    Order_Probe& operator=(const Order_Probe&) = delete;
};

// Only active inside the existing aim lookup. Observe the actual selected
// queue record without a second eligibility or attachment query.
struct Aim_Lookup;
inline thread_local Aim_Lookup* lookup = nullptr;
struct Aim_Lookup {
    Aim_Lookup* previous = lookup;
    const void* queue = nullptr;
    unsigned parent = 0x3fffff, owners = 0, entries = 0;
    int selected = -1;
    const char* source = "none";
    const char* gate = "unused";
    Aim_Lookup() noexcept { lookup = this; }
    ~Aim_Lookup() { lookup = previous; }
    Aim_Lookup(const Aim_Lookup&) = delete;
    Aim_Lookup& operator=(const Aim_Lookup&) = delete;
};

struct Grid_Query {
    unsigned Frame, Actor, Target;
};
inline thread_local const Grid_Query* query = nullptr;

class Scoped_Grid_Query {
    const Grid_Query* previous = query;
    Grid_Query sample{};
public:
    Scoped_Grid_Query(unsigned tick,const void* actor,const void* target) noexcept {
        if (active) {
            sample = {tick,Id(actor),Id(target)};
            query = &sample;
        }
    }
    ~Scoped_Grid_Query() { query = previous; }
};
}
