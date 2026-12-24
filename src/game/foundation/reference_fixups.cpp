#include "reference_fixups.hpp"
#include "reference_fixup_runtime.hpp"
#include "completion_callbacks.hpp"
#include "memory.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <algorithm>
#include <bit>
#include <cstring>
#include <cstdlib>
#include <new>
#include <stdexcept>
namespace foundation {
namespace {
struct Queue_Table {void*(*Delete)(void*,std::uint32_t) noexcept;void* Terminator;};
constinit const Queue_Table queue_table{delete_reference_fixup_queue,nullptr};
constinit Fixup_Queue queues[4]{
    {const_cast<Queue_Table*>(&queue_table),nullptr,0,0,0},{const_cast<Queue_Table*>(&queue_table),nullptr,0,0,0},
    {const_cast<Queue_Table*>(&queue_table),nullptr,0,0,0},{const_cast<Queue_Table*>(&queue_table),nullptr,0,0,0}};
constinit FixupRecord reference_staging{},notification_staging{};
constinit bool exit_registered[4]{};
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
thread_local std::int64_t heap_successes=-1;
thread_local void(*allocation_observer)()=nullptr;
#endif
void Before_Allocation(){
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
    if(auto observer=allocation_observer){allocation_observer=nullptr;observer();}
#endif
}
bool Heap_Allocation_Allowed() noexcept{
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
    // Simulate the API returning null,so tests exercise the production failure
    // check rather than throwing before the process-heap allocation path.
    if(heap_successes==0)return false;if(heap_successes>0)--heap_successes;
#endif
    return true;
}
void Arm_Exit(Fixup_Queue* queue){
    for(unsigned index=0;index<4;++index)if(queue==queues+index && !exit_registered[index]){
        using Register=std::int32_t(*)();const Register entries[]{register_primary_fixups_exit,register_alternate_fixups_exit,register_primary_notifications_exit,register_alternate_notifications_exit};
        if(entries[index]())throw std::runtime_error("Reference queue exit registration failed");return;
    }
}
void Grow(Fixup_Queue& queue){
    if(queue.ActiveCount<queue.VectorMax)return;
    const auto capacity=static_cast<std::uint32_t>(queue.VectorMax);
    resize_fixup_queue(&queue,capacity+(std::max)(capacity/10,10u),0,1);
}
void Reset(Fixup_Queue& queue){
    queue.ActiveCount=0;std::uint32_t word;std::memcpy(&word,reinterpret_cast<unsigned char*>(&queue)+0x14,4);
    if(std::bit_cast<std::int32_t>(word<<1)<20000)resize_fixup_queue(&queue,10000,0,1);
}
void Notify(Fixup_Queue& queue){
    auto count=queue.ActiveCount;
    for(std::int32_t index=0;index<count;++index){
        // Copy before virtual AddRef;the callback may replace notification storage.
        const auto record=queue.Vector[index];
        if(record.destination){auto* destination=reinterpret_cast<void**>(record.destination);if(*destination){
            auto* base=reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(*destination)+record.saved);
            using AddRef=std::uint32_t(*)(void*);(*reinterpret_cast<AddRef**>(base))[0](base);
            count=queue.ActiveCount;
        }}
    }
}
std::int32_t Register_Exit(unsigned index,void(*callback)()){
    const auto result=std::atexit(callback);if(!result)exit_registered[index]=true;return result;
}
}
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
void testing::Fail_Fixup_Heap_After(std::int64_t successes) noexcept{heap_successes=successes;}
void testing::Set_Fixup_Allocation_Observer(void(*observer)()) noexcept{allocation_observer=observer;}
#endif
bool reference_fixup_destinations_in_range(std::uint64_t begin,std::uint64_t bytes) noexcept{
    if(!begin || !bytes)return false;
    for(auto& queue:queues)for(std::int32_t i=0;i<queue.ActiveCount;++i)if(queue.Vector[i].destination-begin<bytes)return true;
    return false;
}
void retire_reference_fixup_destinations(std::uint64_t begin,std::uint64_t bytes) noexcept{
    if(!begin || !bytes)return;
    for(auto& queue:queues)for(std::int32_t i=0;i<queue.ActiveCount;++i)if(queue.Vector[i].destination-begin<bytes)queue.Vector[i].destination=0;
}
void relocate_reference_fixup_destinations(std::uint64_t begin,std::uint64_t bytes,std::uint64_t replacement) noexcept{
    if(!begin || !bytes)return;
    for(auto& queue:queues)for(std::int32_t i=0;i<queue.ActiveCount;++i){auto& destination=queue.Vector[i].destination;if(destination-begin<bytes)destination=replacement+(destination-begin);}
}
Fixup_Queue& reference_fixup_queue(bool alternate) noexcept{return queues[alternate?1:0];}
Fixup_Queue& reference_notification_queue(bool alternate) noexcept{return queues[alternate?3:2];}
void destroy_reference_fixup_queue(void* storage) noexcept{
    auto& queue=*static_cast<Fixup_Queue*>(storage);queue.VTable=const_cast<Queue_Table*>(&queue_table);
    if(!queue.Vector)return;
    if(queue.IsAllocated)HeapFree(GetProcessHeap(),0,queue.Vector);else Deallocate(queue.Vector);
    queue.Vector=nullptr;queue.ActiveCount=0;queue.VectorMax=0;
}
REIMPL_REPLACE(0x1401ff850,destroy_reference_fixup_queue);
void* delete_reference_fixup_queue(void* queue,std::uint32_t flags) noexcept{
    destroy_reference_fixup_queue(queue);if(flags&1)Deallocate_Sized(queue,0x18);return queue;
}
REIMPL_REPLACE(0x1401fe290,delete_reference_fixup_queue);
void destroy_primary_fixups() noexcept{destroy_reference_fixup_queue(queues);}
void destroy_alternate_fixups() noexcept{destroy_reference_fixup_queue(queues+1);}
void destroy_primary_notifications() noexcept{destroy_reference_fixup_queue(queues+2);}
void destroy_alternate_notifications() noexcept{destroy_reference_fixup_queue(queues+3);}
std::int32_t register_primary_fixups_exit(){return Register_Exit(0,destroy_primary_fixups);}
std::int32_t register_alternate_fixups_exit(){return Register_Exit(1,destroy_alternate_fixups);}
std::int32_t register_primary_notifications_exit(){return Register_Exit(2,destroy_primary_notifications);}
std::int32_t register_alternate_notifications_exit(){return Register_Exit(3,destroy_alternate_notifications);}
void resize_fixup_queue(void* storage,std::uint32_t capacity,char set_count,char preserve){
    auto& queue=*static_cast<Fixup_Queue*>(storage);
    if(capacity>0x3fffffffu)throw std::length_error("Reference queue capacity exceeded");
    if(!capacity){
        if(queue.Vector){if(queue.IsAllocated)HeapFree(GetProcessHeap(),0,queue.Vector);else Deallocate(queue.Vector);queue.Vector=nullptr;queue.VectorMax=queue.ActiveCount=0;}
    }else {
        Arm_Exit(&queue);auto* old=queue.Vector;FixupRecord* fresh;
        Before_Allocation();
        if(queue.IsAllocated){fresh=Heap_Allocation_Allowed()?static_cast<FixupRecord*>(old?HeapReAlloc(GetProcessHeap(),0,old,static_cast<std::size_t>(capacity)*32):HeapAlloc(GetProcessHeap(),0,static_cast<std::size_t>(capacity)*32)):nullptr;if(!fresh)throw std::bad_alloc();}
        else {
            fresh=static_cast<FixupRecord*>(Allocate(static_cast<std::size_t>(capacity)*32));
            for(std::uint32_t index=0;index<capacity;++index){fresh[index].destination=0;fresh[index].saved=0;}
            if(old && preserve){const auto copies=(std::min)(static_cast<int>(capacity),static_cast<int>(queue.VectorMax));if(copies>0)std::memcpy(fresh,queue.Vector,static_cast<std::size_t>(copies)*32);}
            // Reload after allocation,as original:the allocator can reenter engine code.
            Deallocate(queue.Vector);
        }
        const auto count=queue.ActiveCount;queue.Vector=fresh;queue.VectorMax=static_cast<int>(capacity);queue.ActiveCount=old?(std::min)(count,static_cast<int>(capacity)):0;
    }
    if(set_count)queue.ActiveCount=queue.VectorMax;
}
REIMPL_REPLACE(0x1401ff8c0,resize_fixup_queue);
void reset_reference_fixups(){
    Reset(reference_fixup_queue(true));Reset(reference_notification_queue(true));clear_identity_map(&live_reference_fixup_map(true));reset_completion_callbacks(true);
    Reset(reference_fixup_queue(false));Reset(reference_notification_queue(false));clear_identity_map(&live_reference_fixup_map(false));reset_completion_callbacks(false);
}
REIMPL_REPLACE(0x1401fea70,reset_reference_fixups);
std::uint64_t resolve_saved_identity(std::uint64_t saved,std::uint64_t auxiliary,std::int32_t flags){
    if(!saved || saved==0x3fffff)return 0;
    auto& map=live_reference_fixup_map(reference_fixup_mode());IdentityNode* found=nullptr;find_identity(&map,&found,&saved);
    if(found==map.sentinel){report_reference_fixup_miss(saved,auxiliary,flags);return 0;}return found->value;
}
REIMPL_REPLACE(0x1401ff1d0,resolve_saved_identity);
void resolve_reference_fixup(FixupRecord* record){
    if(!record->destination)return;
    const auto resolved=resolve_saved_identity(record->saved,record->auxiliary,static_cast<std::int32_t>(record->flags_word));
    *reinterpret_cast<std::uint64_t*>(record->destination)=resolved;
}
REIMPL_REPLACE(0x1401ff0e0,resolve_reference_fixup);
std::int32_t enqueue_reference_fixup(std::uint64_t destination,std::uint64_t saved,std::uint64_t auxiliary,std::uint32_t flags){
    reference_staging.destination=destination;reference_staging.saved=saved;reference_staging.auxiliary=auxiliary;
    reference_staging.flags_word=(reference_staging.flags_word&0xffffffff00000000ull)|flags;
    auto& queue=reference_fixup_queue(reference_fixup_mode());Grow(queue);
    const auto index=queue.ActiveCount;queue.Vector[index]=reference_staging;queue.ActiveCount=index+1;return index;
}
REIMPL_REPLACE(0x1401fe4a0,enqueue_reference_fixup);
void add_unique_reference_notification(std::uint64_t destination,std::uint64_t adjustment_header,std::uint64_t saved,std::uint64_t auxiliary,std::uint32_t flags){
    auto& initial=reference_notification_queue(reference_fixup_mode());
    for(int index=0;index<initial.ActiveCount;++index)if(initial.Vector[index].destination==destination)return;
    const auto reference=enqueue_reference_fixup(destination,saved,auxiliary,flags);
    notification_staging.flags_word=(notification_staging.flags_word&0xffffffff00000000ull)|static_cast<std::uint32_t>(reference);
    notification_staging.saved=adjustment_header-0x10;notification_staging.destination=destination;notification_staging.auxiliary=saved;
    auto& queue=reference_notification_queue(reference_fixup_mode());Grow(queue);
    queue.Vector[queue.ActiveCount]=notification_staging;++queue.ActiveCount;
}
void* complete_reference_fixups(){
    auto& alternate=reference_fixup_queue(true);auto& primary=reference_fixup_queue(false);
    set_reference_fixup_mode(true);for(int i=0;i<alternate.ActiveCount;++i)resolve_reference_fixup(alternate.Vector+i);
    set_reference_fixup_mode(false);Notify(reference_notification_queue(true));
    for(int i=0;i<primary.ActiveCount;++i)resolve_reference_fixup(primary.Vector+i);
    Notify(reference_notification_queue(false));run_completion_callbacks(true);run_completion_callbacks(false);
    Reset(alternate);Reset(reference_notification_queue(true));clear_identity_map(&live_reference_fixup_map(true));reset_completion_callbacks(true);
    Reset(primary);Reset(reference_notification_queue(false));clear_identity_map(&live_reference_fixup_map(false));return reset_completion_callbacks(false);
}
bool reference_fixups_overlap(std::uint64_t begin,std::int32_t byte_count){
    const auto alternate=reference_fixup_mode();const auto end=begin+static_cast<std::uint64_t>(static_cast<std::int64_t>(byte_count));
    auto overlap=[=](std::uint64_t destination){return destination+8>begin && destination<end;};
    const auto& queue=reference_fixup_queue(alternate);for(int i=0;i<queue.ActiveCount;++i)if(overlap(queue.Vector[i].destination))return true;
    const auto& map=live_reference_fixup_map(alternate);for(auto* node=map.sentinel->next;node!=map.sentinel;node=node->next)if(overlap(node->value))return true;
    return false;
}
REIMPL_REPLACE(0x1401fef40,reference_fixups_overlap);
}
namespace leaf {std::int32_t Enqueue_Reference_Fixup_Entry(std::uint64_t destination,std::uint64_t saved,std::uint64_t auxiliary,std::uint32_t flags){return foundation::enqueue_reference_fixup(destination,saved,auxiliary,flags);}}
