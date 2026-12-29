#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
namespace engine::story {
struct Event {
    std::int32_t Kind, Owned_Level; // Owned dword bits: era9,tech10,credits14,political11,time16/52.
    void *Player, *First, *Second;
    game_stl::String Text; // For16/52, unused inline byte1 owns the pause byte (Size0/Buffer0=0).
};
struct Queue {void* Table;Event** Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(sizeof(Event)==0x40 && offsetof(Event,Owned_Level)==4 && offsetof(Event,Player)==8 && offsetof(Event,First)==0x10 && offsetof(Event,Second)==0x18 && offsetof(Event,Text)==0x20);
static_assert(sizeof(Queue)==0x18 && offsetof(Queue,Data)==8 && offsetof(Queue,Count)==0x10 && offsetof(Queue,Capacity)==0x14);
enum class Route {Drop, Delay, Deliver};
struct Services {
    Route (*Routing)(void*,std::int32_t);
    void (*Deliver)(void*,std::int32_t,void*,void*,void*);
    void (*Log)(bool executing);
};
const Services& Native_Services() noexcept;
// A hidden campaign can service story events while its window stays inactive.
bool Background_Story_Updates();
inline constexpr std::int32_t Unit_Proximity = 42;
// Re-evaluate after servicing scripts, immediately before walking the live registry.
bool Needs_Unit_Proximity_Scan(void* owner);
Queue& Events(void*) noexcept;
// Queue operations are serialized on the engine thread. Immediate listener posts
// recurse synchronously; posts into a pumping queue append for a later pass.
// Nested pump/clear/destruction of an active queue is rejected.
// Hold this guard across destruction of borrowed plot owners, after Clear().
class Cleanup_Guard {
public:
    explicit Cleanup_Guard(Queue&);
    ~Cleanup_Guard();
    void Clear();
    Cleanup_Guard(const Cleanup_Guard&)=delete;
    Cleanup_Guard& operator=(const Cleanup_Guard&)=delete;
private:
    Queue* Target;
    void* Previous;
};
void Post(void*,std::int32_t,void*,void*,void*,const Services& = Native_Services());
void Enqueue(Queue&,std::int32_t,void*,void*,void*,const Services& = Native_Services());
// Snapshot Count bounds each pass. Retire a delivered event before listener
// invocation: partial listener failure consumes that event, propagates the
// error and leaves all other events pending. There is no callback rollback.
void Pump(void*,const Services& = Native_Services());
void Clear(Queue&);
}
namespace leaf {
void Post_Technology_Story_Event_FI(void*,std::int32_t,void*);
// Existing native32acc0: delete listed plots in map order, then clear the map.
void Destroy_Listed_Story_Objects_FI(void*);
}

namespace engine::story {
// Existing native32e7d0: post kind8 for own/effective and eligible carried types.
void Post_Removed_Object_Types(void* collector,void* object);
}
