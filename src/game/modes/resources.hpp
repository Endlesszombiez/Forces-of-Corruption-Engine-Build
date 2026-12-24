#pragma once
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/statics/msvc_stl.hpp"
class PacketClass;
namespace engine::modes {
struct Mode_Request {
    std::uint8_t Active,Pad1[3];
    std::int32_t Kind,Attacker,Planet_Id;
    game_stl::String Map,Defender;
    void* Preferred;
    game_stl::String Override;
    std::uint8_t Persistent,Pad79[3];
    std::int32_t Camera_Mode;
    std::uint8_t Cinematic,Alternate,Pad82[2];
    std::int32_t Campaign_Id;
    std::uint8_t Started,Ready,Pathfinder;
};
static_assert(sizeof(Mode_Request)==0x90 && offsetof(Mode_Request,Map)==0x10 && offsetof(Mode_Request,Override)==0x58 && offsetof(Mode_Request,Pathfinder)==0x8a);
// Reset clears strings without freeing capacity. Destruction then tidies all3.
void Reset_Mode_Request(void*) noexcept;
void Destroy_Mode_Request(void*) noexcept;
class Request_Copy {
public:
    explicit Request_Copy(const Mode_Request&);
    ~Request_Copy(){Destroy_Mode_Request(&Value);}
    Request_Copy(const Request_Copy&)=delete;
    Request_Copy& operator=(const Request_Copy&)=delete;
    Mode_Request Value;
};
// Mode entries are borrowed pointers; vector destruction never deletes modes.
void* Construct_Mode_Vector(void*) noexcept;
void Destroy_Mode_Vector(void*) noexcept;
void* Delete_Mode_Vector(void*,std::uint32_t);
struct Vote_Record {std::int32_t Player,Type;std::uint32_t Parameter;};
struct Vote_Resources {
    foundation::OwnedTrivialVector<PacketClass*> Packets;
    Vote_Record* Records;
    game_stl::String Name;
    std::uint32_t Hash;
    std::uint8_t Active,Padding45[3];
    std::int32_t Count;
};
static_assert(sizeof(Vote_Record)==12 && sizeof(Vote_Resources)==0x50 && offsetof(Vote_Resources,Records)==0x18 && offsetof(Vote_Resources,Name)==0x20 && offsetof(Vote_Resources,Count)==0x48);
// Separate process-lifetime global dialog owner (original a2aaa0).
// Lazy initialization retries after allocation failure; shutdown is repeatable.
Vote_Resources* Global_Dialog_Votes();
void Shutdown_Global_Dialog_Votes() noexcept;
// Record bytes, Hash, Count and padding remain unwritten until used, as recovered.
void* Construct_Vote_Resources(void*);
// Packet pointers are borrowed from PacketPool, not individually deleted here.
void Destroy_Vote_Resources(void*) noexcept;
void Begin_Vote(void*,const char* name);
// Active sessions consume queued pool-acquired packets. A processing/return
// failure leaves the unprocessed suffix queued; the current packet is consumed.
// PacketPool must outlive processing and every queued handle.
void Process_Vote_Packets(void*);
// Consumes a newly popped pool handle even if queue growth fails.
void Enqueue_Vote_Packet(void*,PacketClass*);
}
