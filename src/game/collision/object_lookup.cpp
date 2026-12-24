#include "game/collision/collision_common.hpp"

#include <cstdint>

namespace collision {

// Id lookup in the object registry. Layout: sentinel node at +0x88, bucket
// base at +0x98 (16-byte buckets: head node, first node), bucket index mask at
// +0xb0. Nodes: next at +0x8, id key (int32) at +0x10, object at +0x18. Within
// a bucket the chain is ordered by key; the search stops at the bucket head.
void* Find_Object_By_Id(void* registry, std::uint32_t id) {
    // Hash: (x mod 0x1f31d) * 0x41a7 - (x / 0x1f31d) * 0xb14 on the masked id,
    // computed in 32-bit unsigned arithmetic, then made non-negative.
    const std::uint32_t masked = (id ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::uint32_t folded = (masked % 0x1f31du) * 0x41a7u + (masked / 0x1f31du) * 0xfffff4ecu;
    const std::int32_t hashed = static_cast<std::int32_t>(folded);
    const std::int64_t slot = hashed >= 0 ? static_cast<std::int64_t>(hashed)
                                          : static_cast<std::int64_t>(hashed) + 0x7fffffff;
    const std::uint64_t index = static_cast<std::uint64_t>(slot) & Field<std::uint64_t>(registry, 0xb0);

    std::uint8_t* bucket = Field<std::uint8_t*>(registry, 0x98) + index * 16;
    std::uint8_t* head = Field<std::uint8_t*>(bucket, 0);
    std::uint8_t* sentinel = Field<std::uint8_t*>(registry, 0x88);
    std::uint8_t* node = Field<std::uint8_t*>(bucket, 8);
    if (node == sentinel) return nullptr;

    const std::int32_t target = static_cast<std::int32_t>(id);
    std::int32_t key = Field<std::int32_t>(node, 0x10);
    if (target < key) {
        // Walk forward until the key is not below the target; stop at the bucket head.
        do {
            if (node == head) return nullptr;
            node = Field<std::uint8_t*>(node, 8);
        } while (target < Field<std::int32_t>(node, 0x10));
        key = Field<std::int32_t>(node, 0x10);
    }
    // The original's overflow-flag comparison is the plain signed test key >= target.
    if (key >= target) {
        if (!node) node = sentinel;
        if (node != sentinel) return Field<void*>(node, 0x18);
    }
    return nullptr;
}

}  // namespace collision

REIMPL_REPLACE(0x1402aca60, collision::Find_Object_By_Id);
