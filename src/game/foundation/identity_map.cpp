#include "game/foundation/reference_identity_maps.hpp"
#include "game/foundation/reference_fixup_runtime.hpp"
#include "game/foundation/identity_map.hpp"
#include "core/hook.hpp"
namespace foundation {
namespace {
// Maps and mode flag (see the header).
IdentityMap* LiveMap(bool alternate) {
    return &live_reference_fixup_map(alternate);
}
IdentityMap* SavedMap(bool alternate) {
    return &saved_reference_identity_map(alternate);
}
bool Mode() { return reference_fixup_mode(); }

// Hash: Schrage's method for (16807 * x) mod (2^31 - 1) on x = (low32(key) ^
// 0xdeadbeef) & 0x7fffffff, giving a non-negative int.
std::int32_t HashWord(std::uint64_t key) {
    const std::uint32_t x = (static_cast<std::uint32_t>(key) ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::int64_t word = static_cast<std::int64_t>(x % 127773u) * 16807 -
                              static_cast<std::int64_t>(x / 127773u) * 2836;
    std::int64_t adjusted = word;
    if (word < 0) adjusted = word + 0x7fffffff;
    return static_cast<std::int32_t>(adjusted);
}

IdentityBucket& BucketFor(IdentityMap* map, std::uint64_t key) {
    return map->buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(HashWord(key))) &
                        map->mask];
}

// Registers saved -> live in one live map (fast path, then insert).
void RegisterIn(IdentityMap* map, std::uint64_t saved, std::uint64_t live) {
    IdentityBucket& bucket = BucketFor(map, saved);
    IdentityNode* candidate = bucket.last;
    if (candidate != map->sentinel) {
        std::uint64_t candidate_key = candidate->key;
        bool skip_fast_path = false;
        if (saved < candidate_key) {
            do {
                if (candidate == bucket.first) {
                    skip_fast_path = true;
                    break;
                }
                candidate = candidate->previous;
            } while (saved < candidate->key);
            candidate_key = candidate->key;
        }
        if (!skip_fast_path && saved <= candidate_key && candidate != map->sentinel) {
            IdentityNode* slot = nullptr;
            find_identity(map, &slot, &saved);
            // Quirk kept: a miss compares the sentinel's value too.
            if (slot->value == live) return;
        }
    }
    const std::uint64_t pair[2] = {saved, live};
    IdentityInsertResult result;
    try_insert_identity(map, &result, pair);
}

}
void register_saved_identity(std::uint64_t saved, std::uint64_t live) {
    if (saved == 0) return;
    RegisterIn(LiveMap(Mode()), saved, live);
}
REIMPL_REPLACE(0x1401fe2d0, register_saved_identity);

void note_saved_identity(std::uint64_t saved) {
    IdentityInsertResult result;
    get_or_create_identity(SavedMap(Mode()), &result, &saved);
    result.node->value = 0;
}
REIMPL_REPLACE(0x1401fec80, note_saved_identity);

bool contains_saved_identity(std::uint64_t saved){
    auto* map=SavedMap(Mode());IdentityNode* found=nullptr;find_identity(map,&found,&saved);return found!=map->sentinel;
}

}
