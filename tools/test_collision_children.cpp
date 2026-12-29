#include "game/render/collision_children.hpp"
#include <bit>
#include <cassert>
#include <cstdio>
#include <random>
#include <vector>

using namespace engine::graphics::collision_children;

int main() {
    static Index index;
    std::mt19937 random(987);
    int owner, storage[2];
    for (unsigned trial = 0; trial < 8000; ++trial) {
        const unsigned size = trial % Limit + 1;
        auto* children = storage + (trial & 1);
        std::vector<unsigned> active(size);
        for (auto& v : active) v = random() % 4;
        for (unsigned change = 0; change < 3; ++change) {
            Changed(&owner);
            active[random() % size] ^= 1;
            auto enabled = [&](unsigned i) { return active.at(i) != 0; };
            auto& result = index.Get(&owner, children, size, enabled);
            assert(result.Current(&owner, children, size));
            assert(!result.Current(&owner, children, size + 1));
            assert(!result.Current(&owner, storage + !(trial & 1), size));
            // Repeated lookups must not reclassify the dispatch tables.
            index.Get(&owner, children, size, [](unsigned) { assert(false); return false; });
            unsigned next = 0;
            for (unsigned base = 0; base < size; base += 64) {
                auto bits = result.words[base / 64];
                while (bits) {
                    while (next < size && !enabled(next)) ++next;
                    assert(next < size && next == base + std::countr_zero(bits));
                    ++next;
                    bits &= bits - 1;
                }
            }
            while (next < size) { assert(!enabled(next)); ++next; }
        }
    }
    // Eviction by a nested query, followed by reuse at the old address.
    static unsigned char pool[2 * 65536 + 64];
    auto* a = pool;
    auto* b = a + 16;
    while (b < pool + sizeof pool && Slot(b) != Slot(a)) b += 16;
    assert(b < pool + sizeof pool);
    auto& original = index.Get(a, storage, 64, [](unsigned) { return false; });
    index.Get(b, storage, 64, [](unsigned) { return true; });
    assert(!original.Current(a, storage, 64));
    Changed(a);
    assert(index.Get(a, storage, 64, [](unsigned) { return true; }).words[0] == UINT64_MAX);
    Changed(a);
    assert(!original.Current(a, storage, 64));
    std::puts("24000 ordered masks, mutation, identity, eviction and address reuse passed");
}
