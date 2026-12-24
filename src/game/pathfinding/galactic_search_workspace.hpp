#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <utility>
#include <vector>

namespace engine::pathfinding {
// Each successful relaxation needs a fresh path and queue entry. The 3N
// native pools are a fast path, not a bound on improvements. Earlier path
// addresses must remain stable until the caller has copied the result.
template<class Path, class Entry, float Entry::*Priority>
class Galactic_Search_Workspace {
    struct Pair { Path path; Entry entry; };
    static constexpr std::size_t block_size = 64;

    Path* paths;
    Entry* entries;
    Entry** slots;
    std::uint32_t& paths_used;
    std::uint32_t& entries_used;
    std::uint32_t& native_heap_used;
    std::size_t native_limit;
    std::size_t used = 0;
    std::size_t extra_count = 0;
    std::vector<std::unique_ptr<Pair[]>> blocks;
    std::vector<Entry*> extra_heap;

    Pair& Extra_Pair() {
        if (!extra_count) {
            // Switch before the first spill entry can reach native storage.
            // Heap indices start at 1. Copy only live slots, in their exact
            // order, without exposing any temporary addresses to the owner.
            extra_heap.resize(used + 1);
            if (used) std::copy_n(slots + 1, used, extra_heap.data() + 1);
            native_heap_used = 0;
            slots = extra_heap.data();
        }
        if (extra_count % block_size == 0)
            blocks.push_back(std::make_unique<Pair[]>(block_size));
        return blocks.back()[extra_count++ % block_size];
    }

public:
    template<class Paths, class Entries, class Heap>
    Galactic_Search_Workspace(Paths& path_pool, std::uint32_t& path_count,
                              Entries& entry_pool, std::uint32_t& entry_count,
                              Heap& heap, std::uint32_t& heap_count)
        : paths(path_pool.First), entries(entry_pool.First), slots(heap.First),
          paths_used(path_count), entries_used(entry_count), native_heap_used(heap_count),
          native_limit((std::min)({path_pool.size(), entry_pool.size(), heap.size() ? heap.size()-1 : 0})) {
        paths_used = entries_used = native_heap_used = 0;
    }

    std::pair<Path*, Entry*> Acquire() {
        if (paths_used < native_limit)
            return {paths + paths_used++, entries + entries_used++};
        auto& pair = Extra_Pair();
        return {&pair.path, &pair.entry};
    }

    // Preserve the native binary heap's strict comparison and left-child
    // tie break. Unordered priorities also stop the upward walk.
    void Push(Entry* entry) {
        if (extra_count && used + 1 >= extra_heap.size()) {
            extra_heap.push_back(nullptr);
            slots = extra_heap.data();
        }
        auto index = ++used;
        if (!extra_count) native_heap_used = static_cast<std::uint32_t>(used);
        while (index > 1) {
            auto* parent = slots[index >> 1];
            if (!(parent->*Priority > entry->*Priority)) break;
            slots[index] = parent;
            index >>= 1;
        }
        slots[index] = entry;
    }

    Entry* Pop() {
        if (!used) return nullptr;
        auto* result = slots[1];
        slots[1] = slots[used--];
        if (!extra_count) native_heap_used = static_cast<std::uint32_t>(used);
        std::size_t index = 1;
        for (;;) {
            const auto left = index*2, right = left+1;
            auto best = index;
            if (left <= used && slots[best]->*Priority > slots[left]->*Priority) best = left;
            if (right <= used && slots[best]->*Priority > slots[right]->*Priority) best = right;
            if (best == index) break;
            std::swap(slots[index], slots[best]);
            index = best;
        }
        return result;
    }
};
}
