#include "batching.hpp"
#include "event.hpp"
#include "publication.hpp"
#include "queue.hpp"
#include "scheduled_queue.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/net/acquired_packet.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_handler.hpp"
#include "game/players/registry_access.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include <bit>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <vector>

namespace events {
namespace {
struct Pause {
    std::uint8_t Previous=net::Network_Pause_Flag();
    Pause(){net::Network_Pause_Flag()=1;}
    ~Pause(){net::Network_Pause_Flag()=Previous;}
};
struct Batch {
    net::Acquired_Packet Owner;
    unsigned Count=0;
    int Count_Position=0;
    bool Reliable=false,Attempted=false;
    Batch(net::PacketPool& pool,bool scheduled):Owner(pool,pool.Acquire()),Reliable(scheduled){
        auto* p=Owner.Packet;p->Reset();
        if(!net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind3),p))
            throw std::length_error("Packet cannot hold event filter");
        Count_Position=p->Write_Position;
        if(!p->Write_Bits(0,5))throw std::length_error("Packet cannot hold event count");
    }
    void Finish(){
        auto* p=Owner.Packet;const auto end=p->Write_Position;p->Write_Position=Count_Position;
        const bool ok=p->Write_Bits(Count,5);p->Write_Position=end;
        if(!ok)throw std::logic_error("Prepared event count no longer fits");
    }
};
struct Prepared_Event {EventClass* Event;Batch* Packet;};
// Intrusive queue references are transferred, without dropping the last owner
// or invoking an allocating/throwing virtual service during the commit.
void Transfer_Back(Event_Queue& source,Event_Queue& target,EventClass* event) noexcept {
    Detach_Event(&source,event);event->Previous=target.Last;
    if(target.Last)target.Last->Next=event;else target.First=event;
    target.Last=event;++target.Count;
}
void Transfer_Front(Event_Queue& source,Event_Queue& target,EventClass* event) noexcept {
    Detach_Event(&source,event);event->Next=target.First;
    if(target.First)target.First->Previous=event;else target.Last=event;
    target.First=event;++target.Count;
}
}
void Pack_Outgoing_Events(void* outgoing){
    auto* player=leaf::Current_Pointer(players::Primary_Storage());if(!player)return;
    std::int32_t local;std::memcpy(&local,static_cast<std::byte*>(player)+0x4c,sizeof(local));
    auto& source=*static_cast<Event_Queue*>(outgoing);
    auto& scheduled=*Scheduled_Field<Event_Queue>();
    if(&source==&scheduled)throw std::invalid_argument("Outgoing and scheduled queues must differ");
    Pause pause;
    auto& pool=*net::Primary_Packet_Pool();net::Acquired_Packet scratch{pool,pool.Acquire()};
    std::vector<std::unique_ptr<Batch>> batches;
    std::vector<Batch*> order;
    std::vector<Prepared_Event> events;
    Batch* active[2]{};
    const auto flush=[&](unsigned kind){
        auto* batch=active[kind];if(!batch)return;
        batch->Finish();order.push_back(batch);active[kind]=nullptr;
    };
    EventClass* previous=nullptr;
    for(auto* event=source.First;event;event=event->Next){
        if(event->Previous!=previous)throw std::logic_error("Outgoing event links disagree");
        previous=event;
        const bool is_scheduled=event->Unknown_Slot_7();
        if(is_scheduled)static_cast<ScheduledEventClass*>(event)->ExecuteFrame=std::bit_cast<std::int32_t>(engine::simulation::Next_Aligned_Frame(engine::simulation::Synchronizer_Storage()));
        if(event->PlayerID!=local){events.push_back({event,nullptr});continue;}
        const unsigned kind=is_scheduled?1:0;
        scratch.Packet->Reset();const auto before=scratch.Packet->Write_Position;
        if(!event->Pack(scratch.Packet))throw std::length_error("Event refused measurement Pack");
        const auto bits=static_cast<std::int64_t>(scratch.Packet->Write_Position)-before;
        if(bits<0 || bits>INT32_MAX-5)throw std::length_error("Invalid event Pack size");
        if(active[kind] && (active[kind]->Count==31 || !active[kind]->Owner.Packet->Can_Write_Bits(static_cast<int>(bits)+5)))flush(kind);
        if(!active[kind]){
            auto batch=std::make_unique<Batch>(pool,is_scheduled);
            active[kind]=batch.get();batches.push_back(std::move(batch));
        }
        auto& batch=*active[kind];auto* packet=batch.Owner.Packet;
        if(!packet->Can_Write_Bits(static_cast<int>(bits)+5))throw std::length_error("Event cannot fit an empty batch");
        const auto start=packet->Write_Position;
        if(!event->Pack(packet))throw std::length_error("Event refused destination Pack");
        if(static_cast<std::int64_t>(packet->Write_Position)-start!=bits)throw std::length_error("Event Pack size changed between streams");
        ++batch.Count;
        if(!is_scheduled && event->Unknown_Slot_8())batch.Reliable=true;
        events.push_back({event,&batch});
    }
    if(previous!=source.Last || events.size()!=static_cast<std::size_t>(source.Count))throw std::logic_error("Outgoing event count disagrees with links");
    flush(1);flush(0);
    // Return may allocate. Complete it before any event transfer/publication.
    scratch.Return();
    for(auto& entry:events)Transfer_Back(source,scheduled,entry.Event);
    try{
        for(auto* batch:order){
            batch->Attempted=true;
            Broadcast_Packet(batch->Owner.Release(),batch->Reliable);
        }
    }catch(...){
        // Reverse traversal + prepend restores FIFO before any events added by
        // transport reentrancy. Attempted packets may already have reached peers.
        for(auto i=events.rbegin();i!=events.rend();++i)
            if(i->Packet && !i->Packet->Attempted)Transfer_Front(scheduled,source,i->Event);
        throw;
    }
}
}
