#pragma once
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <new>

namespace engine::modes {
// Flatten only the shared membership layer, on demand, during a single
// update of the players. Per-player visibility, ratings, health, modifiers
// and speed remain live. Order and multiplicity are part of the score.
class Threat_Cells {
    static constexpr unsigned Capacity = 262144, Max_Groups = 65536;
    struct Group { void* owner; unsigned begin, end; };
    struct Cell { void* list; unsigned begin, end; std::uint64_t epoch; };
    struct Storage {
        Cell cells[8192]{};
        void* items[Capacity];
        Group groups[Max_Groups];
        std::uint64_t epoch = 0;
        unsigned cursor, group_count;
        Cell& Lookup(void* list) {
            const auto bits = reinterpret_cast<std::uintptr_t>(list) >> 4;
            return cells[(bits ^ (bits >> 13)) & 8191];
        }
    };
    static inline thread_local Threat_Cells* current = nullptr;
    Threat_Cells* previous;
    Storage* data = nullptr;
    bool verify;
    std::uint64_t built = 0, reused = 0, overflow = 0, runs = 0;

    void Reset() {
        ++data->epoch;
        data->cursor = data->group_count = 0;
    }

public:
    enum class Mode { Off, Run, Verify };
    explicit Threat_Cells(Mode mode) : previous(current), verify(mode == Mode::Verify) {
        if (mode != Mode::Off) {
            static thread_local std::unique_ptr<Storage> scratch(new (std::nothrow) Storage);
            data = scratch.get();
            if (data) Reset();
        }
        current = data ? this : nullptr;
    }
    Threat_Cells(const Threat_Cells&) = delete;
    ~Threat_Cells() {
        current = previous;
        if (previous) previous->Reset();
        if (verify && built)
            std::fprintf(stderr, "Fork cell records built=%llu reused=%llu overflow=%llu runs=%llu\n",
                         built, reused, overflow, runs);
    }

    static bool Active() noexcept { return current != nullptr; }
    static bool Verify() noexcept { return current && current->verify; }
    // Called after any unlink observer, before a node is freed or reused.
    static void Invalidate(void* list) noexcept {
        if (auto* scope = current) {
            auto& cell = scope->data->Lookup(list);
            if (cell.list == list) cell.list = nullptr;
        }
    }

    template<class List, class Eligible, class Score>
    static bool Visit(List* list, Eligible eligible, Score score) {
        auto* scope = current;
        if (!scope) return false;
        auto* sentinel = &list->Sentinel;
        auto* first = sentinel->Next;
        if (first == sentinel || first->Next == sentinel) return false;
        auto& storage = *scope->data;
        auto& cell = storage.Lookup(list);
        if (cell.epoch != storage.epoch || cell.list != list) {
            unsigned end = storage.cursor, count = storage.group_count;
            Group* group = nullptr;
            for (auto* node = first; node != sentinel; node = node->Next) {
                auto* item = node->Item;
                const bool new_group = !group || group->owner != item->Owner;
                if (end == Capacity || (new_group && count == Max_Groups)) {
                    if (scope->verify) ++scope->overflow;
                    return false;
                }
                if (new_group) {
                    group = storage.groups + count++;
                    *group = {item->Owner, end, end};
                }
                storage.items[end++] = item;
                group->end = end;
            }
            cell = {list, storage.group_count, count, storage.epoch};
            if (scope->verify) scope->built += end - storage.cursor;
            storage.cursor = end;
            storage.group_count = count;
        } else if (scope->verify) {
            auto* node = first;
            for (unsigned i = cell.begin; i < cell.end; ++i) {
                const auto& group = storage.groups[i];
                for (unsigned j = group.begin; j < group.end; ++j) {
                    if (node == sentinel || storage.items[j] != node->Item || group.owner != node->Item->Owner)
                        std::abort();
                    node = node->Next;
                    ++scope->reused;
                }
            }
            if (node != sentinel) std::abort();
        }
        // Only consecutive hardpoints are grouped. An ineligible ship
        // skips the run. An eligible ship still contributes every term.
        if (scope->verify) scope->runs += cell.end - cell.begin;
        for (unsigned i = cell.begin; i < cell.end; ++i) {
            const auto& group = storage.groups[i];
            if (auto* entry = eligible(group.owner))
                for (unsigned j = group.begin; j < group.end; ++j) score(storage.items[j], *entry);
        }
        return true;
    }
};
}
