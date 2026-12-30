#pragma once
#include <atomic>
#include <cstdint>
#include <cstdio>

// Private frame replay only. The queue callback has no pointer to a tape,
// a window, or engine state. Presenter identity is opaque and never dereferenced.
// Match the two records offline so Present never waits for the submission thread.
namespace engine::graphics::vk_receipts {
struct Scope;
inline thread_local Scope* active=nullptr;
inline std::atomic<bool> observe_queue{false};

struct Scope {
    Scope* previous=active;
    unsigned id,offers=0;
    int acquire=-1;
    explicit Scope(unsigned frame) noexcept : id(frame) {
        active=this;
        observe_queue.store(true,std::memory_order_release);
    }
    Scope(const Scope&)=delete;
    ~Scope() { active=previous; }
    bool Accepted() const noexcept { return offers==1 && acquire==0; }
};

inline void Enqueue(const void* presenter,unsigned long long frame,int status) noexcept {
    if (!active) return;
    ++active->offers;
    active->acquire=status;
    std::fprintf(stderr,"Fork vk enqueue id=%u presenter=%llu frame=%llu status=%d\n",
        active->id,static_cast<unsigned long long>(reinterpret_cast<std::uintptr_t>(presenter)),frame,status);
}

inline void Result(const void* presenter,unsigned long long frame,int status) noexcept {
    // Keep listening through final device release including late results.
    if (!observe_queue.load(std::memory_order_acquire)) return;
    std::fprintf(stderr,"Fork vk result presenter=%llu frame=%llu status=%d\n",
        static_cast<unsigned long long>(reinterpret_cast<std::uintptr_t>(presenter)),frame,status);
    if (status<0) std::fprintf(stderr,"Fork vk failure queue=%d\n",status);
}
}
