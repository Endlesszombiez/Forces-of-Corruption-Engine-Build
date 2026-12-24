#pragma once
#include <cstddef>
#include <cstdint>
class EventClass;
namespace events {
// Recovered two-slot ABI: no virtual destructor; queue lifetime is explicit.
struct Queue_Table {std::uintptr_t (*Clear)(void*);bool (*Append)(void*,void*);};
struct Event_Queue {const Queue_Table* Table;EventClass* First;EventClass* Last;std::int32_t Count;std::byte Padding[4];std::uint32_t* Counters;};
static_assert(sizeof(Event_Queue)==0x28 && offsetof(Event_Queue,Counters)==0x20);
void* Construct_Queue(void*);
void Destroy_Queue(void*);
// Incoming events must be detached from every queue before append/publication.
// Null links cannot identify a singleton retained by a different queue.
bool Append_Event(void*,void*);
// Internal transfer: event must currently belong to this queue.
void Detach_Event(void*,EventClass*);
EventClass* Take_First(void*); // Transfers the queue's retained reference.
std::uintptr_t Clear_Queue(void*);
void Increment_Counter(void*,std::int32_t);
std::uint32_t Event_Count(void*,std::int32_t);
// Environment policy is supplied by the production adapter; sender lookup occurs
// only for an accepted scheduled event, after append as in the recovered body.
// An invalid local ID therefore throws with append/refcount already committed.
bool Publish_Outgoing(void*,void*,bool suppress_duplicates,std::int32_t (*local_player)());
Event_Queue* Acquire_Outgoing(const Queue_Table*);
void Shutdown_Outgoing();
// Production adapter retains the real game-mode context; no invented default.
void* Outgoing_Storage();
template<class T,std::size_t Offset=0>T* Outgoing_Field(){return reinterpret_cast<T*>(static_cast<std::byte*>(Outgoing_Storage())+Offset);}
}
