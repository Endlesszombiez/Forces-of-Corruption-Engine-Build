#pragma once
#include <atomic>
#include <windows.h>
#include <xmmintrin.h>

namespace engine::jobs {
// One submission per lease. The worker operates only on the owned packet.
// Poll never blocks the consumer. Draining also covers exception unwinding
// and cancelled or unconsumed work, before packet storage can be destroyed.
template<class Packet>
class Snapshot_Work {
    Packet packet{};
    PTP_WORK handle = nullptr;
    unsigned controls = 0;
    bool submitted = false;
    std::atomic<bool> ready{false};

    static void CALLBACK Dispatch(PTP_CALLBACK_INSTANCE, void* context, PTP_WORK) noexcept {
        auto& work = *static_cast<Snapshot_Work*>(context);
        const unsigned previous = _mm_getcsr();
        _mm_setcsr(work.controls);
        static_assert(noexcept(work.packet.Prepare()));
        work.packet.Prepare();
        _mm_setcsr(previous);
        // Last access. A new submission can reuse the same handle and packet
        // as soon as the owner observes publication and retires this lease.
        work.ready.store(true, std::memory_order_release);
    }

public:
    Snapshot_Work() = default;
    Snapshot_Work(const Snapshot_Work&) = delete;
    Snapshot_Work& operator=(const Snapshot_Work&) = delete;

    bool Try_Recycle() noexcept {
        if (submitted && !Poll()) return false;
        ready.store(false, std::memory_order_relaxed);
        submitted = false;
        return true;
    }
    Packet* Input() noexcept { return submitted ? nullptr : &packet; }
    bool Submit() noexcept {
        if (submitted) return false;
        controls = _mm_getcsr();
        if ((controls & _MM_MASK_MASK) != _MM_MASK_MASK) return false;
        if (!handle) handle = CreateThreadpoolWork(Dispatch, this, nullptr);
        if (!handle) return false;
        submitted = true;
        SubmitThreadpoolWork(handle);
        return true;
    }
    const Packet* Poll() const noexcept {
        return ready.load(std::memory_order_acquire) ? &packet : nullptr;
    }
    void Drain() noexcept {
        if (handle) {
            WaitForThreadpoolWorkCallbacks(handle, TRUE);
            CloseThreadpoolWork(handle);
            handle = nullptr;
        }
        submitted = false;
        ready.store(false, std::memory_order_relaxed);
    }
    ~Snapshot_Work() { Drain(); }
};

// One producer/consumer (the render owner). A late worker can finish after
// its scene retires. Never wait for a free slot or expose its old result.
template<class Packet, unsigned Capacity>
class Snapshot_Queue {
    struct Slot {
        Snapshot_Work<Packet> work;
        bool leased = false;
    } slots[Capacity];
public:
    class Lease {
        Slot* slot = nullptr;
    public:
        Lease() = default;
        Lease(const Lease&) = delete;
        Lease& operator=(const Lease&) = delete;
        ~Lease() { if (slot) slot->leased = false; }
        Packet* Acquire(Snapshot_Queue& queue) noexcept {
            if (slot) return nullptr;
            for (auto& item : queue.slots) {
                if (item.leased || !item.work.Try_Recycle()) continue;
                slot = &item;
                slot->leased = true;
                return slot->work.Input();
            }
            return nullptr;
        }
        bool Submit() noexcept { return slot && slot->work.Submit(); }
        const Packet* Poll() const noexcept { return slot ? slot->work.Poll() : nullptr; }
    };
    // Device reset/shutdown invalidates even a published result. A nested
    // reset cannot hand out an outer scene's slot before its lease expires.
    void Reset() noexcept {
        for (auto& slot : slots) {
            slot.work.Drain();
            *slot.work.Input() = Packet{};
        }
    }
};
}
