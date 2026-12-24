#pragma once
#include <cstddef>
#include <cstdint>
class EventClass;
class GameObjectClass;
namespace events {
inline constexpr std::size_t kScheduledQueueBytes=0x170;
struct Event_List {EventClass* First;EventClass* Last;std::int32_t Count;std::byte Padding[4];};
static_assert(sizeof(Event_List)==0x18);
struct Schedule_Services {bool (*Network_Mode)();std::int32_t (*Snap_Frame)(std::int32_t);};
void* Construct_Scheduled_Queue(void*);
void Destroy_Scheduled_Queue(void*);
std::uintptr_t Clear_Scheduled_Queue(void*);
void* Scheduled_Storage();
void Shutdown_Scheduled_Queue();
// Original held replay-list routines pass this global instance identifier to
// native providers. Translate identity only; never read original object bytes.
void* Normalize_Scheduled_Instance(void*,const void* original_instance);
void* Resolve_Scheduled_Instance(void*);
template<class T,std::size_t Offset=0>T* Scheduled_Field(){static_assert(Offset<kScheduledQueueBytes);return reinterpret_cast<T*>(static_cast<std::byte*>(Scheduled_Storage())+Offset);}
void Record_Event(void*,void*);
void Process_Frame_Events(void*,std::int32_t,const Schedule_Services&);
void Drain_Local_Events(void* outgoing,void* scheduled);
// Compatibility entry; native radar overlays read this queue's replay flag.
void Queue_Original_Overlay(GameObjectClass*);
}
