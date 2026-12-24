#include "queue.hpp"
#include "event.hpp"
#include "game/foundation/memory.hpp"
#include "game/players/registry_access.hpp"
#include <bit>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
namespace events {
namespace {
const Queue_Table base_table{Clear_Queue,Append_Event};
alignas(Event_Queue) std::byte outgoing[sizeof(Event_Queue)]{};
bool initialized=false,exit_registered=false;
Event_Queue& Queue(void* p){return *static_cast<Event_Queue*>(p);}
void Index(std::int32_t i){if(i<0 || i>=players::kPlayerCapacity)throw std::out_of_range("Event counter player is outside engine storage");}
void Unlinked(Event_Queue& q,EventClass* e){if(!e)throw std::invalid_argument("Cannot append a null event");if(e->Next || e->Previous || q.First==e || q.Last==e)throw std::logic_error("Event is already linked");}
}
void* Construct_Queue(void* p){auto& q=Queue(p);q.Table=&base_table;q.First=q.Last=nullptr;q.Count=0;q.Counters=nullptr;q.Counters=static_cast<std::uint32_t*>(foundation::Allocate(players::kPlayerCapacity*sizeof(std::uint32_t)));std::memset(q.Counters,0,players::kPlayerCapacity*sizeof(std::uint32_t));return p;}
REIMPL_REPLACE(0x1404b39e0,Construct_Queue);
bool Append_Event(void* p,void* value){auto& q=Queue(p);auto* e=static_cast<EventClass*>(value);Unlinked(q,e);e->Previous=q.Last;e->Next=nullptr;if(q.Last)q.Last->Next=e;q.Last=e;if(!q.First)q.First=e;q.Count=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(q.Count)+1);e->AddRef();return true;}
REIMPL_REPLACE(0x1404b3a80,Append_Event);
void Detach_Event(void* p,EventClass* e){auto& q=Queue(p);if(e->Next)e->Next->Previous=e->Previous;if(e->Previous)e->Previous->Next=e->Next;if(q.First==e)q.First=e->Next;if(q.Last==e)q.Last=e->Previous;--q.Count;e->Next=e->Previous=nullptr;}
EventClass* Take_First(void* p){auto& q=Queue(p);auto* e=q.First;if(!e)return nullptr;q.First=e->Next;if(q.First)q.First->Previous=nullptr;else q.Last=nullptr;e->Next=e->Previous=nullptr;--q.Count;return e;}
std::uintptr_t Clear_Queue(void* p){auto& q=Queue(p);std::uintptr_t result=0;if(q.Counters){std::memset(q.Counters,0,players::kPlayerCapacity*sizeof(std::uint32_t));result=reinterpret_cast<std::uintptr_t>(q.Counters);}while(q.Count>0){auto* e=Take_First(p);if(!e)throw std::logic_error("Event queue count disagrees with links");result=e->Release();}return result;}
REIMPL_REPLACE(0x1404b3b10,Clear_Queue);
void Destroy_Queue(void* p){auto& q=Queue(p);q.Table=&base_table;Clear_Queue(p);foundation::Deallocate(q.Counters);q.Counters=nullptr;}
REIMPL_REPLACE(0x1404b3a50,Destroy_Queue);
void Increment_Counter(void* p,std::int32_t i){auto* counters=Queue(p).Counters;if(counters){Index(i);++counters[i];}}
REIMPL_REPLACE(0x1404b3ad0,Increment_Counter);
std::uint32_t Event_Count(void* p,std::int32_t i){auto* counters=Queue(p).Counters;if(!counters)return 0;Index(i);return counters[i];}
REIMPL_REPLACE(0x1404b3af0,Event_Count);
bool Publish_Outgoing(void* p,void* value,bool suppress,std::int32_t (*local_player)()){
 auto& q=Queue(p);auto* e=static_cast<EventClass*>(value);if(!e)return false;Unlinked(q,e);
 if(suppress)for(auto* old=q.Last;old;old=old->Previous){if(!old->Unknown_Slot_7() && !old->Unknown_Slot_8())continue;if(old->Unknown_Slot_7() && !static_cast<ScheduledEventClass*>(old)->Unknown_Slot_9())break;if(static_cast<std::uint32_t>(old->Type)<=0x3a && old->Type==e->Type){delete e;return false;}}
 Append_Event(p,e);if(e->Unknown_Slot_7())Increment_Counter(p,local_player());return true;
}
Event_Queue* Acquire_Outgoing(const Queue_Table* table){if(!initialized){Construct_Queue(outgoing);if(!exit_registered){if(std::atexit(Shutdown_Outgoing)){Destroy_Queue(outgoing);throw std::runtime_error("Could not register event queue shutdown");}exit_registered=true;}Queue(outgoing).Table=table;initialized=true;}return reinterpret_cast<Event_Queue*>(outgoing);}
void Shutdown_Outgoing(){if(initialized){Destroy_Queue(outgoing);initialized=false;}}
REIMPL_REPLACE(0x1407f0830,Shutdown_Outgoing);
}
