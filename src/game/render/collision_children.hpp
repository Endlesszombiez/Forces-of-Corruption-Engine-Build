#pragma once
#include <atomic>
#include <cstdint>

namespace engine::graphics::collision_children {
// Only a zero-result, side-effect-free dispatch can be omitted. Positions
// stay in attachment order. Flags, transforms, bounds and hit decisions
// are never retained. Hash collisions merely force a fresh classification.
constexpr unsigned Slots = 4096, Limit = 512;
inline std::atomic<std::uint64_t> generations[Slots]{};
inline unsigned Slot(const void* owner) noexcept {
    const auto key = reinterpret_cast<std::uintptr_t>(owner) >> 4;
    return (key ^ (key >> 12) ^ (key >> 24)) & (Slots - 1);
}
inline void Changed(const void* owner) noexcept {
    generations[Slot(owner)].fetch_add(1, std::memory_order_relaxed);
}

struct Entry {
    const void* owner;
    const void* storage;
    std::uint64_t version;
    unsigned count;
    std::uint64_t words[Limit / 64];

    bool Current(const void* model, const void* first, unsigned size) const noexcept {
        return owner == model && storage == first && count == size &&
               version == generations[Slot(model)].load(std::memory_order_relaxed);
    }
};
class Index {
    Entry entries[Slots]{};
public:
    template<class Active>
    const Entry& Get(const void* model, const void* first, unsigned count, Active active) noexcept {
        const unsigned slot = Slot(model);
        Entry& entry = entries[slot];
        if (!entry.Current(model, first, count)) {
            entry.owner = model;
            entry.storage = first;
            entry.version = generations[slot].load(std::memory_order_relaxed);
            entry.count = count;
            for (unsigned i = 0; i < count; ++i) {
                auto& word = entry.words[i / 64];
                if (!(i % 64)) word = 0;
                if (active(i)) word |= std::uint64_t{1} << (i % 64);
            }
        }
        return entry;
    }
};

// Identify the final native mesh class without invoking Runtime_Type.
// Hand-built tables, including ones with custom intersection slots,
// continue through their virtual dispatch.
inline std::atomic<void**> mesh_table{};
inline void Register_Mesh(void* mesh) noexcept {
    if (!mesh_table.load(std::memory_order_relaxed))
        mesh_table.store(*static_cast<void***>(mesh), std::memory_order_relaxed);
}
}
