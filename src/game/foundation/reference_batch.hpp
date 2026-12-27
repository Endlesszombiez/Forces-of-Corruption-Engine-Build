#pragma once
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include <cstdint>
#include <new>
#include <vector>

namespace foundation {
// During synchronous XML parsing these registries only append and remove.
// Index slots instead of shifting the entire pointer array for each removal.
// Publish a dense list in registration order before any lookup or on unwind.
template<class T>
class ReferenceBatch final {
    using List = DynamicVectorClass<T*>;
    inline static thread_local ReferenceBatch* current = nullptr;
    ReferenceBatch* previous = current;
    List* list;

    // One link per indexed slot, including duplicates. Offsets survive normal
    // vector growth. The buckets and links never own the referenced objects.
    static constexpr int End = -1, Removed = -2;
    std::vector<int> heads, next;
    int holes = 0;

    static ReferenceBatch* Find(List* target) noexcept {
        for (auto* p = current; p; p = p->previous)
            if (p->list == target) return p;
        return nullptr;
    }

    int& Bucket(T* entry) noexcept {
        const auto address = reinterpret_cast<std::uintptr_t>(entry);
        return heads[(address * 0x9e3779b97f4a7c15ULL) >> 48];
    }

    void Compact() noexcept {
        if (holes) {
            int out = 0;
            for (int i = 0; i < list->ActiveCount; ++i) {
                if (i < static_cast<int>(next.size()) && next[i] == Removed) continue;
                list->Vector[out++] = list->Vector[i];
            }
            list->ActiveCount = out;
            holes = 0;
        }
        heads.clear();
        next.clear();
    }

    void Finish() noexcept {
        Compact();
        list = nullptr;
    }

    bool TryRemove(T* entry) noexcept {
        if (list->ActiveCount < 512) return false;
        try {
            if (heads.empty()) heads.assign(1u << 16, End);
            for (int i = static_cast<int>(next.size()); i < list->ActiveCount; ++i) {
                auto& head = Bucket(list->Vector[i]);
                next.push_back(head);
                head = i;
            }
        } catch (const std::bad_alloc&) {
            // Appends beyond the indexed prefix are still live.
            Finish();
            return false;
        }

        // Chains are newest first. The last matching slot is the first
        // registration, exactly as in Remove_First_Vector_Pointer_BV.
        int* oldest = nullptr;
        for (int* link = &Bucket(entry); *link != End; link = &next[*link])
            if (list->Vector[*link] == entry) oldest = link;
        if (oldest) {
            const int slot = *oldest;
            *oldest = next[slot];
            next[slot] = Removed;
            list->Vector[slot] = nullptr;
            if (++holes > list->ActiveCount / 2) Compact();
        }
        return true;
    }

public:
    explicit ReferenceBatch(List* target) noexcept : list(target) {
        Expose(target);
        current = this;
    }
    ~ReferenceBatch() { Finish(); current = previous; }
    ReferenceBatch(const ReferenceBatch&) = delete;
    ReferenceBatch& operator=(const ReferenceBatch&) = delete;

    // External callers can replace pointers. Stop batching on exposure.
    static List* Expose(List* target) noexcept {
        if (auto* batch = Find(target)) batch->Finish();
        return target;
    }
    static void Remove(List* target, T* entry) {
        if (auto* batch = Find(target); batch && batch->TryRemove(entry)) return;
        leaf::Remove_First_Vector_Pointer_BV(target, &entry);
    }
};
}
