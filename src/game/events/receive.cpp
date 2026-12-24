#include "receive.hpp"
#include "event.hpp"
#include "factory.hpp"
#include "queue.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include <cstring>
#include <memory>

namespace events {
namespace {
// A popped packet remains owned by the pool's All list. Return can allocate;
// fallback removes that membership without allocating. Cleanup must preserve
// any active factory/decode/execute exception.
struct Packet_Owner {
    net::PacketPool& Pool;
    PacketClass* Packet;
    ~Packet_Owner() noexcept {
        if(Packet) { try { Pool.Return(Packet); } catch(...) { Pool.Discard_Acquired(Packet); } }
    }
    PacketClass* Release() noexcept { auto* result=Packet;Packet=nullptr;return result; }
    void Return() {
        auto* packet=Release();
        try { Pool.Return(packet); } catch(...) { Pool.Discard_Acquired(packet);throw; }
    }
};
void Decode(void* queue,PacketClass* packet,std::uint32_t count,std::int32_t source_player) {
    const auto attempts=count?count:1u;
    for(std::uint32_t i=0;i<attempts;++i) {
        std::uint32_t type;
        if(!Read_Event_Type(packet,&type) || type>58) break;
        std::unique_ptr<EventClass> event(static_cast<EventClass*>(Create_Event(static_cast<std::int32_t>(type))));
        if(!event || !event->Unpack(packet)) break;
        if(event->Unknown_Slot_7()) {
            Append_Event(queue,event.get());
            // The queue now owns its reference, even if the counter rejects an ID.
            event.release();
            Increment_Counter(queue,source_player);
        } else event->Execute();
    }
}
}
PacketClass* Pop_Command_Packet(net::Connection* source,std::uint32_t* count) {
    *count=0;
    if(!source) return nullptr;
    auto& pool=*net::Primary_Packet_Pool();
    for(auto kind:{net::PacketFilterId::Kind2,net::PacketFilterId::Kind3}) {
        auto* filter=net::Packet_Filter(kind);
        auto* packet=source->Read(true,true,filter);
        if(!packet) packet=source->Read(false,true,filter);
        if(!packet) continue;
        Packet_Owner owner{pool,packet};
        net::Consume_Packet_Filter(filter,packet);
        if(kind==net::PacketFilterId::Kind3) *count=packet->Read_Bits(5);
        return owner.Release();
    }
    return nullptr;
}
void Dispatch_Received_Events(void* queue,bool enabled,std::int32_t mode) {
    if(!enabled || (mode!=1 && mode!=2 && mode!=4)) return;
    auto& pool=*net::Primary_Packet_Pool();
    auto& connections=*net::Primary_Connections();
    const auto count=players::Primary_Count();
    for(std::int32_t i=0;i<count;++i) {
        void* player=collision::Find_Owner_By_Index(players::Primary_Storage(),i);
        if(!player || player==leaf::Current_Pointer(players::Primary_Storage())) continue;
        std::int32_t id;std::memcpy(&id,static_cast<std::byte*>(player)+0x4c,sizeof(id));
        auto* source=connections.By_Id(id);
        if(!source) continue;
        std::uint32_t commands;
        while(auto* packet=Pop_Command_Packet(source,&commands)) {
            Packet_Owner owner{pool,packet};
            Decode(queue,packet,commands,id);
            owner.Return();
        }
    }
}
}
