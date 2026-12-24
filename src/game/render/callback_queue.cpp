#include "game/render/callback_queue.hpp"
#include "game/foundation/memory.hpp"
#include "game/render/ref_count.hpp"
#include "game/render/render_thread.hpp"
#include <atomic>
#include "core/hook.hpp"
#include <memory>
#include <mutex>
#include <new>
#include <stdexcept>
namespace engine::graphics {
namespace {
struct Record {
    Render_Callback Function;
    void* Argument;
    Record* Next;
    Callback_Release Release;
};
struct Queue {
    Record* First = nullptr;
    Record* Last = nullptr;
    std::size_t Count = 0;
    void Clear() noexcept {
        while (First) { auto* record = First; First = record->Next; if(record->Release)record->Release(record->Argument); foundation::Deallocate(record); }
        Last = nullptr; Count = 0;
    }
};
struct Queues {
    std::mutex Storage;
    std::atomic_flag Consumer = ATOMIC_FLAG_INIT;
    Queue Before, After;
    ~Queues() { Before.Clear(); After.Clear(); }
};
Queues& State() { static Queues queues; return queues; }
void Append(Queue& queue, Render_Callback callback, void* argument,Callback_Release release=nullptr) {
    if (!callback) throw std::invalid_argument("null render callback");
    // Allocate before publication. Failure leaves all existing jobs untouched.
    std::unique_ptr<Record, decltype(&foundation::Deallocate)> record(
        new (foundation::Allocate(sizeof(Record))) Record{callback, argument, nullptr,release},
        &foundation::Deallocate);
    std::lock_guard lock(State().Storage);
    if (queue.Last) queue.Last->Next = record.get(); else queue.First = record.get();
    queue.Last = record.release(); ++queue.Count;
}
void Drain(Queue& queue) {
    for (;;) {
        Render_Callback callback;
        void* argument;
        Callback_Release release;
        {
            std::lock_guard lock(State().Storage);
            if (!queue.First) return;
            auto* record = queue.First;
            callback = record->Function; argument = record->Argument;release=record->Release;
            queue.First = record->Next;
            if (!queue.First) queue.Last = nullptr;
            --queue.Count;
            foundation::Deallocate(record);
        }
        try{callback(argument);}catch(...){if(release)release(argument);throw;}
        if(release)release(argument);
    }
}
class Consumer_Guard {
public:
    Consumer_Guard() {
        if (State().Consumer.test_and_set(std::memory_order_acquire))
            throw std::logic_error("render callback consumer already active");
    }
    ~Consumer_Guard() { State().Consumer.clear(std::memory_order_release); }
    Consumer_Guard(const Consumer_Guard&) = delete;
    Consumer_Guard& operator=(const Consumer_Guard&) = delete;
};
void Discard(Queue& queue) {
    Consumer_Guard consumer;
    Queue removed;{std::lock_guard lock(State().Storage);removed=queue;queue={};}
    removed.Clear();
}
void Legacy_Before(std::uintptr_t callback, std::uintptr_t argument) {
    Enqueue_Before(reinterpret_cast<Render_Callback>(callback), reinterpret_cast<void*>(argument));
}
std::uintptr_t Legacy_After(std::uintptr_t callback, std::uintptr_t argument) {
    return Enqueue_After(reinterpret_cast<Render_Callback>(callback), reinterpret_cast<void*>(argument));
}
}
void Enqueue_Before(Render_Callback callback, void* argument) { Append(State().Before, callback, argument); }
void Enqueue_Before_Owned(Render_Callback callback,void* argument,Callback_Release release){if(!release)throw std::invalid_argument("Missing callback release");Append(State().Before,callback,argument,release);}
std::uintptr_t Enqueue_After(Render_Callback callback, void* argument) {
    Append(State().After, callback, argument);
    // The recovered append left either the argument or a vector insertion
    // pointer in RAX. Its only engine caller discards the value after Destroy.
    return reinterpret_cast<std::uintptr_t>(argument);
}
std::uintptr_t Queue_Render_Object_Destruction(RefCountClass* object) {
    return Enqueue_After(+[](void* argument) {
        if (argument) static_cast<RefCountClass*>(argument)->RefCountClass::Destroy();
    }, object);
}
std::uintptr_t Destroy_Render_Object(RefCountClass* object) {
    if (!Is_Render_Thread()) return Queue_Render_Object_Destruction(object);
    const auto result = object ? reinterpret_cast<std::uintptr_t>(object) : Render_Thread_Id();
    if (object) object->RefCountClass::Destroy();
    return result;
}
void Run_Render_Callbacks() {
    if (Render_Thread_Id()!=0 && !Is_Render_Thread())
        throw std::logic_error("render callbacks require the render thread");
    Consumer_Guard consumer;
    Drain(State().Before);
    Drain(State().After);
}
std::size_t Pending_Render_Callbacks(Callback_Phase phase) {
    std::lock_guard lock(State().Storage);
    switch (phase) {
    case Callback_Phase::Before: return State().Before.Count;
    case Callback_Phase::After: return State().After.Count;
    }
    throw std::invalid_argument("invalid render callback phase");
}
void Discard_Before_Callbacks() { Discard(State().Before); }
void Discard_After_Callbacks() { Discard(State().After); }
REIMPL_REPLACE(0x14013cad0, Legacy_Before);
REIMPL_REPLACE(0x14013cb30, Legacy_After);
REIMPL_REPLACE(0x14013cb90, Run_Render_Callbacks);
REIMPL_REPLACE(0x1407eaf60, Discard_After_Callbacks);
REIMPL_REPLACE(0x1407eafd0, Discard_Before_Callbacks);
}
