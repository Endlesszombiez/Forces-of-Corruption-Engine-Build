#pragma once
#include <chrono>
#include <cstdint>
#include <cstdio>

namespace engine::simulation {
// Diagnostic only. Store the callback's module offset, never the behavior,
// object, vtable or model. Resolve offsets with this build's PDB offline.
class Behavior_Profile {
    using Clock=std::chrono::steady_clock;
    struct Entry { std::uintptr_t offset; unsigned calls; long long ns; };
    struct Storage {
        Entry entries[256];
        unsigned missed;
    };
    static inline thread_local Storage scratch{};
    static inline thread_local Behavior_Profile* current=nullptr;
    Behavior_Profile* previous=current;
    unsigned tick;
    std::uintptr_t base;
public:
    Behavior_Profile(unsigned frame,std::uintptr_t module) noexcept : tick(frame),base(module) {
        current=module && !previous ? this : nullptr;
    }
    Behavior_Profile(const Behavior_Profile&)=delete;
    class Span {
        Entry* entry=nullptr;
        Clock::time_point start;
    public:
        template<class Fn>
        explicit Span(Fn fn) noexcept {
            if (!current) return;
            const auto offset=reinterpret_cast<std::uintptr_t>(fn)-current->base;
            unsigned index=unsigned((offset>>4)^(offset>>13))&255u;
            for (unsigned i=0;i<256;++i) {
                auto& cell=scratch.entries[(index+i)&255u];
                if (!cell.calls || cell.offset==offset) {
                    cell.offset=offset;
                    ++cell.calls;
                    entry=&cell;
                    start=Clock::now();
                    return;
                }
            }
            ++scratch.missed;
        }
        Span(const Span&)=delete;
        ~Span() {
            if (entry) entry->ns+=std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now()-start).count();
        }
    };
    ~Behavior_Profile() {
        if (current==this) {
            for (auto& e:scratch.entries) {
                if (!e.calls) continue;
                std::fprintf(stderr,"Fork behavior sync=%u rva=%llx calls=%u ns=%lld\n",
                    tick,static_cast<unsigned long long>(e.offset),e.calls,e.ns);
                e={};
            }
            if (scratch.missed) {
                std::fprintf(stderr,"Fork behavior sync=%u missed=%u\n",tick,scratch.missed);
                scratch.missed=0;
            }
        }
        current=previous;
    }
};
}
