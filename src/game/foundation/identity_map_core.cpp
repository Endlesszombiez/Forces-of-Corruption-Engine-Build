#include "game/foundation/memory.hpp"
#include "game/foundation/identity_map.hpp"

#include <cmath>
#include <cstring>

#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include <memory>
#include <stdexcept>

namespace foundation {
namespace {

#ifdef REIMPL_ALLOCATION_FAULT_TESTING
thread_local std::uint32_t initialization_allocations=0;
thread_local void(*initialization_observer)()=nullptr;
void Observe_Initialization(){
    if(!initialization_observer)return;
    if(initialization_allocations){--initialization_allocations;return;}
    auto observer=initialization_observer;initialization_observer=nullptr;observer();
}
#endif
constexpr std::uint64_t kMaxBucketCount = std::uint64_t{1} << 59;
constexpr std::uint64_t kMaxCount = 0x7ffffffffffffff;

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

IdentityNode* AllocateNode() {
    return static_cast<IdentityNode*>(foundation::Allocate(sizeof(IdentityNode)));
}

void FreeNode(IdentityNode* node) {
    foundation::Deallocate(static_cast<void*>(node));
}

struct Position {
    IdentityNode* before;  // node to insert in front of (or sentinel)
    IdentityNode* found;   // node with the key, or null
};

// Locates `key` within its bucket's range. Walks back from bucket.last.
Position Locate(IdentityMap* map, std::uint64_t key) {
    IdentityBucket& bucket = BucketFor(map, key);
    IdentityNode* candidate = bucket.last;
    IdentityNode* before = map->sentinel;
    if (candidate != map->sentinel) {
        while (key < candidate->key) {
            before = candidate;
            if (candidate == bucket.first) return {before, nullptr};
            candidate = candidate->previous;
        }
        before = candidate->next;
        if (key <= candidate->key) return {before, candidate};
    }
    return {before, nullptr};
}

// Unsigned to float as the original does it: values >= 2^63 halved and doubled.
float ToFloat(std::uint64_t value) {
    if (value >> 63) {
        const std::uint64_t half = (value >> 1) | (value & 1);
        const float converted = static_cast<float>(static_cast<std::int64_t>(half));
        return converted + converted;
    }
    return static_cast<float>(static_cast<std::int64_t>(value));
}

// Float to unsigned 64 as the original does it (see grow_identity_buckets).
std::uint64_t FloatToU64(float value) {
    constexpr float kTwo63 = 9223372036854775808.0f;
    std::int64_t offset = 0;
    if (value >= kTwo63) {
        value = value - kTwo63;
        if (value < kTwo63) offset = INT64_MIN;
    }
    std::int64_t truncated;
    if (value >= -kTwo63 && value < kTwo63) {
        truncated = static_cast<std::int64_t>(value);
    } else {
        truncated = INT64_MIN;
    }
    return static_cast<std::uint64_t>(truncated + offset);
}

// Splices `node` (currently between node->previous and `next`) in front of `before`.
void SpliceNode(IdentityNode* node, IdentityNode* next, IdentityNode* before) {
    IdentityNode* previous = node->previous;
    previous->next = next;
    IdentityNode* next_previous = next->previous;
    next_previous->next = before;
    IdentityNode* before_previous = before->previous;
    before_previous->next = node;
    before->previous = next_previous;
    next->previous = previous;
    node->previous = before_previous;
}

// Shared insert: allocates a node and links it in key order.
IdentityInsertResult* Insert(IdentityMap* map, IdentityInsertResult* out, const std::uint64_t* key,
                             bool pair, std::uint64_t value,bool dword=false) {
    const std::uint64_t hash_key = *key;
    Position position = Locate(map, hash_key);
    if (position.found != nullptr) {
        out->node = position.found;
        out->inserted = false;
        return out;
    }
    if (map->count == kMaxCount) {
        throw std::length_error("Identity map size exceeded");
    }
    std::unique_ptr<IdentityNode,decltype(&FreeNode)> owned(AllocateNode(),FreeNode);
    IdentityNode* node = owned.get();
    node->key = hash_key;
    if(dword){const auto low=static_cast<std::uint32_t>(value);std::memcpy(&node->value,&low,4);}
    else node->value = pair ? value : 0;

    const float load = ToFloat(map->count + 1) / ToFloat(map->bucket_count);
    if (map->maximum_load <= load && load != map->maximum_load) {
        grow_identity_buckets(map);
        position = Locate(map, hash_key);
    }
    IdentityNode* predecessor = position.before->previous;
    map->count = map->count + 1;
    node->next = position.before;
    node->previous = predecessor;
    predecessor->next = node;
    position.before->previous = node;

    IdentityBucket& bucket = BucketFor(map, hash_key);
    out->node = owned.release();
    out->inserted = true;
    if (bucket.first == map->sentinel) {
        bucket.first = node;
    } else if (bucket.first == position.before) {
        bucket.first = node;
        return out;
    } else if (bucket.last != predecessor) {
        return out;
    }
    bucket.last = node;
    return out;
}

}  // namespace

#ifdef REIMPL_ALLOCATION_FAULT_TESTING
void testing::Observe_Identity_Map_Initialization(std::uint32_t prior_allocations,void(*observer)()) noexcept{initialization_allocations=prior_allocations;initialization_observer=observer;}
#endif
void Initialize_Identity_Map(IdentityMap* map){
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
    Observe_Initialization();
#endif
    std::unique_ptr<IdentityNode,decltype(&FreeNode)> head(AllocateNode(),FreeNode);
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
    Observe_Initialization();
#endif
    auto* buckets=static_cast<IdentityBucket*>(game_stl::Allocate_Bytes(8*sizeof(IdentityBucket)));
    head->next=head.get();head->previous=head.get();
    for(int i=0;i<8;++i)buckets[i]={head.get(),head.get()};
    *reinterpret_cast<std::uint8_t*>(&map->opaque_00)=0;map->maximum_load=1;
    map->sentinel=head.release();map->count=0;map->buckets=buckets;map->buckets_end=buckets+8;map->buckets_capacity=map->buckets_end;map->mask=7;map->bucket_count=8;
}
void Destroy_Identity_Map(IdentityMap* map) noexcept {
    clear_identity_map(map);
    game_stl::Deallocate_Bytes(map->buckets,static_cast<std::uint64_t>(map->buckets_end-map->buckets)*sizeof(IdentityBucket));
    FreeNode(map->sentinel);map->sentinel=nullptr;map->buckets=map->buckets_end=map->buckets_capacity=nullptr;map->count=0;
}
void* Insert_Identity_Dword(void* self,void* output,const void* pair){
    std::uint64_t key;std::uint32_t value;std::memcpy(&key,pair,8);std::memcpy(&value,static_cast<const unsigned char*>(pair)+8,4);
    return Insert(static_cast<IdentityMap*>(self),static_cast<IdentityInsertResult*>(output),&key,true,value,true);
}
IdentityNode** find_identity(IdentityMap* map, IdentityNode** out, const std::uint64_t* key) {
    IdentityBucket& bucket = BucketFor(map, *key);
    IdentityNode* candidate = bucket.last;
    if (candidate != map->sentinel) {
        for (;;) {
            if (candidate->key <= *key) {
                // Only an exact match counts; a larger candidate key is a miss.
                *out = candidate->key < *key ? map->sentinel : candidate;
                return out;
            }
            if (candidate == bucket.first) break;
            candidate = candidate->previous;
        }
    }
    *out = map->sentinel;
    return out;
}
REIMPL_REPLACE(0x1401ff780, find_identity);

IdentityInsertResult* get_or_create_identity(IdentityMap* map, IdentityInsertResult* out,
                                             const std::uint64_t* key) {
    return Insert(map, out, key, false, 0);
}
REIMPL_REPLACE(0x1401ff2b0, get_or_create_identity);

IdentityInsertResult* try_insert_identity(IdentityMap* map, IdentityInsertResult* out,
                                          const std::uint64_t* pair) {
    return Insert(map, out, &pair[0], true, pair[1]);
}
REIMPL_REPLACE(0x1401ff510, try_insert_identity);

void grow_identity_buckets(IdentityMap* map) {
    const std::uint64_t old_buckets = map->bucket_count;
    const float rounded = std::ceil(ToFloat(map->count + 1) / map->maximum_load);
    const std::uint64_t minimum_raw = FloatToU64(rounded);
    const std::uint64_t minimum = minimum_raw > 8 ? minimum_raw : 8;
    std::uint64_t request = old_buckets;
    if (old_buckets < minimum) {
        if (old_buckets > 0x1ff || old_buckets * 8 < minimum) {
            request = minimum;
        } else {
            request = old_buckets * 8;
        }
    }
    rebuild_identity_buckets(map, request);
}
REIMPL_REPLACE(0x1401ffa90, grow_identity_buckets);

void rebuild_identity_buckets(IdentityMap* map, std::uint64_t requested) {
    if (requested > kMaxBucketCount) {
        throw std::length_error("Identity map bucket count exceeded");
    }
    IdentityNode* sentinel = map->sentinel;
    const std::uint64_t bits = (requested - 1) | 1;
    unsigned highest = 0;
    for (std::uint64_t remainder = bits; remainder >>= 1;) ++highest;
    const std::uint64_t count = std::uint64_t{1} << ((highest + 1) & 63);

    // Preserve the recovered aligned-vector ABI and existing storage on failure.
    const auto old_count=map->buckets?static_cast<std::uint64_t>(map->buckets_end-map->buckets):0;
    if(count>old_count){
        auto* fresh=static_cast<IdentityBucket*>(game_stl::Allocate_Bytes(count*sizeof(IdentityBucket)));
        for(std::uint64_t i=0;i<count;++i)fresh[i]={sentinel,sentinel};
        game_stl::Deallocate_Bytes(map->buckets,old_count*sizeof(IdentityBucket));
        map->buckets=fresh;map->buckets_end=fresh+count;map->buckets_capacity=map->buckets_end;
    }else for(auto* bucket=map->buckets;bucket!=map->buckets_end;++bucket)*bucket={sentinel,sentinel};
    map->mask = count - 1;
    map->bucket_count = count;

    IdentityNode* node = sentinel->next;
    while (node != sentinel) {
        IdentityNode* next = node->next;
        IdentityBucket& bucket = BucketFor(map, node->key);
        if (bucket.first == sentinel) {
            bucket.first = node;
            bucket.last = node;
        } else {
            IdentityNode* position = bucket.last;
            if (node->key >= position->key) {
                IdentityNode* before = position->next;
                if (before != node) SpliceNode(node, next, before);
                bucket.last = node;
            } else {
                while (position != bucket.first) {
                    position = position->previous;
                    if (node->key >= position->key) break;
                }
                if (node->key < position->key) {
                    SpliceNode(node, next, position);
                    bucket.first = node;
                } else {
                    SpliceNode(node, next, position->next);
                }
            }
        }
        node = next;
    }
}
REIMPL_REPLACE(0x1400db660, rebuild_identity_buckets);

IdentityNode* erase_identity_range(IdentityMap* map, IdentityNode* first, IdentityNode* last) {
    if (first == last) return last;
    IdentityBucket* bucket_base = map->buckets;
    IdentityNode* predecessor = first->previous;
    IdentityNode* sentinel = map->sentinel;
    IdentityBucket* bucket = &bucket_base[HashWord(first->key) & map->mask];
    IdentityNode* original_first = bucket->first;
    IdentityNode* bucket_last = bucket->last;
    IdentityNode* node = first;
    IdentityNode* next;
    for (;;) {
        IdentityNode* removed = node;
        next = node->next;
        FreeNode(removed);
        --map->count;
        if (removed == bucket_last) {
            if (original_first == first) {
                bucket->first = sentinel;
                bucket->last = sentinel;
            } else {
                bucket->last = predecessor;
            }
            break;
        }
        if (next == last) {
            if (original_first == first) bucket->first = next;
            predecessor->next = next;
            next->previous = predecessor;
            return last;
        }
        node = next;
    }
    while (next != last) {
        bucket = &bucket_base[HashWord(next->key) & map->mask];
        bucket_last = bucket->last;
        for (;;) {
            IdentityNode* removed = next;
            next = next->next;
            FreeNode(removed);
            --map->count;
            if (removed == bucket_last) {
                bucket->first = sentinel;
                bucket->last = sentinel;
                break;
            }
            if (next == last) {
                bucket->first = next;
                predecessor->next = next;
                next->previous = predecessor;
                return last;
            }
        }
    }
    predecessor->next = next;
    next->previous = predecessor;
    return last;
}
REIMPL_REPLACE(0x1400db820, erase_identity_range);

void clear_identity_map(IdentityMap* map) {
    if (map->count == 0) return;
    if (map->count < (map->bucket_count >> 3)) {
        erase_identity_range(map, map->sentinel->next, map->sentinel);
        return;
    }
    IdentityNode* sentinel = map->sentinel;
    sentinel->previous->next = nullptr;
    IdentityNode* node = sentinel->next;
    while (node != nullptr) {
        IdentityNode* next = node->next;
        FreeNode(node);
        node = next;
    }
    sentinel->next = sentinel;
    sentinel->previous = sentinel;
    map->count = 0;

    // Original: refill the bucket storage with the sentinel in (end - begin + 7) >> 3
    // eight-byte slots (0 when end < begin).
    const auto begin = reinterpret_cast<std::uintptr_t>(map->buckets);
    const auto end = reinterpret_cast<std::uintptr_t>(map->buckets_end);
    const std::uint64_t slots = begin > end ? 0 : (end - begin + 7) >> 3;
    const auto value = reinterpret_cast<std::uintptr_t>(sentinel);
    for (std::uint64_t i = 0; i < slots; ++i) {
        std::memcpy(reinterpret_cast<unsigned char*>(begin) + i * 8, &value, 8);
    }
}
REIMPL_REPLACE(0x1400db9f0, clear_identity_map);

}  // namespace foundation
