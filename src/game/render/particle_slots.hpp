#pragma once
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

namespace engine::graphics::particle_slots {
// A zero bit means the slot is still in the reset/retired state. A one
// means "inspect the record", not "draw it". The simulation, unsorted
// draw and sorted draw use three different predicates on the same age.
enum class Mode { Off, Indexed, Verify };
Mode Setting() noexcept;

class Index {
    static constexpr unsigned Limit = 2048, Slots = 32768;
    struct Entry {
        std::atomic<const void*> records;
        unsigned count;
        std::uint64_t candidates[Limit/64];
    };
    // Only the particle owner can access its bits. Separate owners can
    // collide, including from other threads. Never evict a live entry.
    static Entry& Lookup(const void* records) noexcept {
        static Entry entries[Slots]{};
        auto key = reinterpret_cast<std::uintptr_t>(records) >> 4;
        return entries[(key ^ (key >> 15) ^ (key >> 30)) & (Slots-1)];
    }
    Entry* entry = nullptr;
    bool verify = false;
    static void Count(unsigned n, bool draw) noexcept {
        struct Stats { std::uint64_t skipped[2]{}, checked[2]{}, next = 10000000; };
        static thread_local Stats stats;
        ++stats.checked[draw];
        stats.skipped[draw] += n;
        if (stats.skipped[0] + stats.skipped[1] >= stats.next) {
            std::fprintf(stderr, "Fork particle slots update=%llu draw=%llu update_checks=%llu draw_checks=%llu mismatch=0\n",
                stats.skipped[0], stats.skipped[1], stats.checked[0], stats.checked[1]);
            stats.next += 10000000;
        }
    }
public:
    static void Forget(const void* records) noexcept {
        if (!records) return;
        auto& slot = Lookup(records);
        if (slot.records.load(std::memory_order_relaxed) == records)
            slot.records.store(nullptr, std::memory_order_release);
    }
    static void Reset(const void* records, unsigned count) noexcept {
        if (!records || count < 64 || count > Limit || Setting() == Mode::Off) return;
        auto& slot = Lookup(records);
        const void* expected = nullptr;
        if (!slot.records.compare_exchange_strong(expected, records, std::memory_order_acquire) &&
            expected != records) return;
        slot.count = count;
        for (unsigned i=0; i<(count+63)/64; ++i) slot.candidates[i] = 0;
    }
    static void Mark(const void* records, unsigned i, bool candidate) noexcept {
        if (!records) return;
        auto& slot = Lookup(records);
        if (slot.records.load(std::memory_order_relaxed) != records || i >= slot.count) return;
        auto& word = slot.candidates[i/64];
        const auto bit = std::uint64_t{1} << (i%64);
        if (candidate) word |= bit;
        else word &= ~bit;
    }
    Index(const void* records, unsigned count) noexcept {
        if (!records || count < 64 || count > Limit) return;
        auto& slot = Lookup(records);
        if (slot.records.load(std::memory_order_relaxed) == records && count == slot.count) {
            entry = &slot;
            verify = Setting() == Mode::Verify;
        }
    }
    explicit operator bool() const noexcept { return entry != nullptr; }

    // Re-read after each candidate. A retirement can recursively emit
    // into a higher slot, even in the very same word.
    template<bool Draw, class Age>
    unsigned Next(unsigned first, unsigned count, Age age) const noexcept {
        unsigned i = first;
        while (i < count) {
            const auto bits = entry->candidates[i/64] >> (i%64);
            if (bits) {
                i += std::countr_zero(bits);
                break;
            }
            i = (i | 63u) + 1;
        }
        if (i > count) i = count;
        if (verify) {
            for (auto j=first; j<i; ++j) {
                if (age(j) != -1.f) {
                    std::fprintf(stderr, "Fork particle slots mismatch=1 index=%u count=%u draw=%d\n", j, count, int(Draw));
                    std::abort();
                }
            }
            Count(i-first, Draw);
        }
        return i;
    }
};
}
