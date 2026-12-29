#include "queued_events.hpp"
#include "game/application/runtime.hpp"
#include "game/application/development_session.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/reference_fixups.hpp"
#include <windows.h>
#include <algorithm>
#include <cstring>
#include <limits>
#include <memory>
#include <map>
#include <stdexcept>
namespace engine::story {
bool Background_Story_Updates() {
    static const bool enabled=engine::development::Background() &&
        !engine::development::Environment("EAW_FORK_CAMPAIGN").empty() &&
        engine::development::Environment("EAW_FORK_STORY_UPDATES")=="1";
    return enabled;
}
namespace {
constexpr std::uint32_t Heap_Bit=0x80000000u;
struct Operation {
    Queue* Target; Operation* Previous; bool Allow_Post=false, Defer_Post=false;
    static thread_local Operation* Active;
    Operation(Queue& q,bool posting=false):Target(&q),Previous(Active) {
        for(auto* p=Active;p;p=p->Previous)if(p->Target==&q) {
            if(!posting || !p->Allow_Post)throw std::logic_error("story queue lifecycle reentry");
            break;
        }
        Active=this;
    }
    Operation* Parent_For(const Queue& q) const noexcept {
        for(auto* p=Previous;p;p=p->Previous)if(p->Target==&q)return p;
        return nullptr;
    }
    ~Operation(){Active=Previous;}
};
thread_local Operation* Operation::Active=nullptr;
void Retire(void* p,std::size_t size) noexcept {if(p)foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(p),size);}
void Validate(const Queue& q) {
    auto capacity=q.Capacity&~Heap_Bit;
    if(q.Count<0 || static_cast<std::uint32_t>(q.Count)>capacity || (capacity!=0 && !q.Data) || (!capacity && q.Data))throw std::logic_error("invalid story event queue");
}
void Free_Array(Queue& q) noexcept {
    if(q.Data){Retire(q.Data,static_cast<std::size_t>(q.Capacity&~Heap_Bit)*sizeof(Event*));
        if(q.Capacity&Heap_Bit)HeapFree(GetProcessHeap(),0,q.Data);else foundation::Deallocate(q.Data);}
    q.Data=nullptr;q.Count=0;q.Capacity&=Heap_Bit;
}
// Delayed proximity checks can arrive by the thousands. Keep the queue's
// Event* ABI and give each entry a stable address through growth, partial
// delivery and nested posts. The owner thread serializes queue operations.
// A range lookup also accepts standalone records from other producers.
struct Proximity_Block {
    Event Entries[256];
    unsigned Used, Live;
};
using Blocks = std::map<std::uintptr_t, Proximity_Block*>;
// The index exists only while there are live blocks. Avoid static destruction
// ordering with mode cleanup, which can itself run during CRT shutdown.
constinit Blocks* blocks = nullptr;
constinit Proximity_Block* current = nullptr;

Event* Allocate_Proximity() {
    if (!current) {
        auto* block = static_cast<Proximity_Block*>(foundation::Allocate(sizeof(Proximity_Block)));
        block->Used = block->Live = 0;
        try {
            if (!blocks) blocks = new Blocks;
            blocks->emplace(reinterpret_cast<std::uintptr_t>(block->Entries), block);
        } catch (...) {
            if (blocks && blocks->empty()) { delete blocks; blocks = nullptr; }
            foundation::Deallocate(block);
            throw;
        }
        current = block;
    }
    auto* block = current;
    ++block->Live;
    auto* entry = &block->Entries[block->Used++];
    if (block->Used == std::size(block->Entries)) current = nullptr;
    return entry;
}
bool Release_Proximity(Event* entry) noexcept {
    if (!blocks) return false;
    const auto address = reinterpret_cast<std::uintptr_t>(entry);
    auto it = blocks->upper_bound(address);
    if (it == blocks->begin()) return false;
    --it;
    auto* block = it->second;
    if (address - it->first >= sizeof(block->Entries)) return false;
    if (--block->Live == 0) {
        if (block == current) current = nullptr;
        blocks->erase(it);
        foundation::Deallocate(block);
        if (blocks->empty()) { delete blocks; blocks = nullptr; }
    }
    return true;
}
void Delete_Event(Event* e) noexcept {
    if(!e)return;
    if(e->Text.Capacity>=16)Retire(e->Text.Pointer,e->Text.Capacity+1);
    game_stl::Tidy(&e->Text);Retire(e,sizeof(Event));
    if (!Release_Proximity(e)) foundation::Deallocate_Sized(e,sizeof(Event));
}
void Clear_Contents(Queue& q) {
    Validate(q);
    for(std::int32_t i=0;i<q.Count;++i){auto* e=q.Data[i];Retire(q.Data+i,sizeof(Event*));q.Data[i]=nullptr;Delete_Event(e);}
    Free_Array(q);
}
void Grow(Queue& q) {
    const auto capacity=q.Capacity&~Heap_Bit;
    if(static_cast<std::uint32_t>(q.Count)<capacity)return;
    const auto next=std::uint64_t(capacity)+std::max(capacity/10,10u);
    if(next>std::numeric_limits<std::int32_t>::max())throw std::length_error("story event capacity");
    const auto bytes=static_cast<std::size_t>(next)*sizeof(Event*);
    auto** fresh=static_cast<Event**>((q.Capacity&Heap_Bit)?HeapAlloc(GetProcessHeap(),0,bytes):foundation::Allocate(bytes));
    if(!fresh)throw std::bad_alloc();
    std::memset(fresh,0,bytes);
    if(q.Count)std::memcpy(fresh,q.Data,static_cast<std::size_t>(q.Count)*sizeof(Event*));
    const auto count=q.Count;const auto flags=q.Capacity&Heap_Bit;
    Free_Array(q);q.Data=fresh;q.Count=count;q.Capacity=flags|static_cast<std::uint32_t>(next);
}
void Append(Queue& q,std::int32_t kind,void* player,void* first,void* second,const Services& cb) {
    Validate(q);
    auto* storage = kind == Unit_Proximity && &cb == &Native_Services()
        ? Allocate_Proximity() : static_cast<Event*>(foundation::Allocate(sizeof(Event)));
    std::unique_ptr<Event,decltype(&Delete_Event)> e(storage,Delete_Event);
    game_stl::Construct_Empty(&e->Text);
    e->Kind=kind;e->Owned_Level=0;e->Player=player;e->First=first;e->Second=second;
    // Era, technology and credit adapters pass a caller-owned dword.
    // Own its exact bits before return, including unsigned credit values.
    if((kind==9 || kind==0x0a || kind==0x0e) && first){std::memcpy(&e->Owned_Level,first,sizeof(e->Owned_Level));e->First=&e->Owned_Level;}
    // Time and pause arguments are stack locals in the story updater.
    // Keep the float bits and one pause byte for elapsed/objective timeout.
    // Buffer[0] stays the empty-string terminator; byte 1 is unused at size 0.
    if(kind==0x10 || kind==0x34){
        if(first){std::memcpy(&e->Owned_Level,first,sizeof(e->Owned_Level));e->First=&e->Owned_Level;}
        if(second){std::memcpy(e->Text.Buffer+1,second,1);e->Second=e->Text.Buffer+1;}
    }
    // Political-control passes a caller-owned second dword; conquered-planet
    // passes a temporary game string as the first payload. Own both for delay.
    if(kind==0x0b && second){e->Owned_Level=*static_cast<const std::int32_t*>(second);e->Second=&e->Owned_Level;}
    if(kind==3 && first){const auto& name=*static_cast<const game_stl::String*>(first);
        leaf::Assign_String_TA(&e->Text,name.c_str(),name.Size);e->First=&e->Text;}
    if(kind==0x21 && first){
        leaf::Assign_String_TA(&e->Text,static_cast<const char*>(first),std::strlen(static_cast<const char*>(first)));e->First=const_cast<char*>(e->Text.c_str());
    }
    if(kind==30){if(!first)throw std::invalid_argument("null story speech text");
        leaf::Assign_String_TA(&e->Text,static_cast<const char*>(first),std::strlen(static_cast<const char*>(first)));e->First=const_cast<char*>(e->Text.c_str());}
    Grow(q);
    Retire(q.Data+q.Count,sizeof(Event*));q.Data[q.Count++]=e.release();
    // Publication is complete: a trailing log failure leaves the queue owner.
    cb.Log(false);
}
// Same category array as Subplot in subplot_runtime.cpp and Dispatch_Story_Event_MT.
struct Category { void* Table; void** Items; std::int32_t Count; std::uint32_t Capacity; };
struct Handler {
    std::byte Pad[0x58];
    Category Categories[61];
    std::byte Gap[0x50];
    std::uint8_t Enabled;
};
static_assert(sizeof(Category)==0x18 && offsetof(Category,Count)==0x10);
static_assert(offsetof(Handler,Categories)==0x58 && offsetof(Handler,Enabled)==0x660);
struct Node {Node* Next;std::byte Pad[0x10];Handler* Value;};
struct Owner {std::byte Pad[0x40];void* Mode;std::byte Gap[0x20];Node* Head;std::byte Gap2[0x30];Queue Delayed;};
static_assert(offsetof(Owner,Head)==0x68 && offsetof(Owner,Delayed)==0xa0);
Route Routing(void* raw,std::int32_t kind) {
    auto* active=engine::application::Current().Story_Activity;
    if(!active || *engine::modes::Manager_Field<std::uint8_t,0x1e4>())return Route::Drop;
    auto& o=*static_cast<Owner*>(raw);
    if(o.Mode==*engine::modes::Manager_Field<void*,0x38>() && (*active || Background_Story_Updates() || leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0>()) || *events::Scheduled_Field<std::uint8_t,0xbe>()))return Route::Deliver;
    return (((static_cast<std::uint32_t>(kind)-8)&0xffffffee)!=0 || kind==9)?Route::Delay:Route::Drop;
}
void Deliver(void* raw,std::int32_t kind,void* player,void* first,void* second) {
    auto& o=*static_cast<Owner*>(raw);
    for(auto* n=o.Head->Next;n!=o.Head;n=n->Next)if(n->Value->Enabled)leaf::Dispatch_Story_Event_MT(n->Value,kind,player,first,second);
}
void Log(bool executing){leaf::Story_Log_Printf_NL(executing?"STORY DELAYED EVENT - Executing event.\r\n":"STORY DELAYED EVENT - This event is being sent to an inactive mode.\r\n");}
}
bool Needs_Unit_Proximity_Scan(void* raw) {
    // A nested post may be deferred by Pump, or rejected by a cleanup guard.
    // Preserve both paths, and never discard delayed events based on today's listeners.
    if (Operation::Active) return true;
    auto* active = engine::application::Current().Story_Activity;
    if (!active || (!*active && !Background_Story_Updates())) return true;
    if (Routing(raw, Unit_Proximity) != Route::Deliver) return true;

    // With no callbacks the enabled plots cannot change during this scan.
    // Even a single entry retains the original walk and all per-object checks.
    auto* head = static_cast<Owner*>(raw)->Head;
    for (auto* n = head->Next; n != head; n = n->Next)
        if (n->Value->Enabled && n->Value->Categories[Unit_Proximity].Count) return true;
    return false;
}
const Services& Native_Services() noexcept {static const Services cb{Routing,Deliver,Log};return cb;}
Queue& Events(void* raw) noexcept {return static_cast<Owner*>(raw)->Delayed;}
Cleanup_Guard::Cleanup_Guard(Queue& q):Target(&q),Previous(nullptr) {
    // Keep a normal operation on the heap only for the public cross-file guard.
    // Allocation occurs before any cleanup effect and is retryable.
    Previous=new Operation(q);
}
Cleanup_Guard::~Cleanup_Guard(){delete static_cast<Operation*>(Previous);}
void Cleanup_Guard::Clear(){Clear_Contents(*Target);}
void Clear(Queue& q){Operation op(q);Clear_Contents(q);}
void Enqueue(Queue& q,std::int32_t kind,void* player,void* first,void* second,const Services& cb){Operation op(q,true);Append(q,kind,player,first,second,cb);}
void Post(void* raw,std::int32_t kind,void* player,void* first,void* second,const Services& cb) {
    auto& q=Events(raw);Operation op(q,true);
    auto route=cb.Routing(raw,kind);
    if(route==Route::Drop)return;
    auto* parent=op.Parent_For(q);
    if(route==Route::Delay || (parent && parent->Defer_Post))Append(q,kind,player,first,second,cb);
    else {op.Allow_Post=true;cb.Deliver(raw,kind,player,first,second);}
}
void Pump(void* raw,const Services& cb) {
    auto& q=Events(raw);Operation op(q);Validate(q);const auto count=q.Count;
    for(std::int32_t i=0;i<count;++i) {
        auto* e=q.Data[i];if(!e)continue;
        auto route=cb.Routing(raw,e->Kind);if(route==Route::Delay)continue;
        cb.Log(true); // A log error precedes any delivery attempt: retain e.
        Retire(q.Data+i,sizeof(Event*));q.Data[i]=nullptr;
        std::unique_ptr<Event,decltype(&Delete_Event)> consumed(e,Delete_Event);
        if(route==Route::Deliver){op.Allow_Post=true;op.Defer_Post=true;try{cb.Deliver(raw,e->Kind,e->Player,e->First,e->Second);}catch(...){op.Allow_Post=false;op.Defer_Post=false;throw;}op.Allow_Post=false;op.Defer_Post=false;}
    }
    // Callback append may grow Data. Re-read it and compact the live prefix and
    // new tail only after successful delivery; exceptions leave safe null holes.
    std::int32_t out=0;
    for(std::int32_t i=0;i<q.Count;++i){auto* e=q.Data[i];Retire(q.Data+i,sizeof(Event*));if(e){if(out!=i){Retire(q.Data+out,sizeof(Event*));q.Data[out]=e;q.Data[i]=nullptr;}++out;}}
    q.Count=out;if(!out)Free_Array(q);
}
}
