// Leaf group kd: ready-retry routines whose direct callees are recovered.
// Original names are unknown; the name describes the behaviour.
// REPORT.txt lists every assigned address and whether it was done or skipped.

#include "core/hook.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_kd/leaf_api_kd.hpp"

#include <cstdint>
#include <cstring>

namespace {

using DwordVector = DynamicVectorClass<std::uint32_t>;

// ---- 0x140523650: insert a 4-byte element at an index (vector of dwords) ------------
// The capacity word is the 31-bit VectorMax plus IsAllocated (bit 31). When the count has
// reached the capacity, the vector grows to max(capacity / 10, 10) + capacity elements
// with copy_old set and set_count clear. Elements from the index up move one slot later
// (memmove when IsAllocated is set; otherwise top-down element copies, same result). The
// value is read after that move, as the original does, so an aliasing pointer sees the
// shifted contents. The result is the stored dword with its low byte replaced by 1 (eax
// holds the dword, then `mov al, 1`).
std::uint32_t Insert_Dword_At(DwordVector* vector, const std::uint32_t* value, std::int32_t index) {
    const std::int32_t capacity = vector->VectorMax;
    if (vector->ActiveCount >= capacity) {
        std::int32_t grow = capacity / 10;  // signed division (imul by 0x66666667)
        if (grow < 10) {
            grow = 10;
        }
        foundation::set_dword_vector_capacity(vector, static_cast<std::uint32_t>(grow + capacity), 0, 1);
    }

    const std::int32_t count = vector->ActiveCount;
    if (index < count) {
        const std::int32_t moved = count - index;  // non-zero here
        if (vector->IsAllocated != 0) {
            // memmove(data + index + 1, data + index, moved * 4)
            std::memmove(vector->Vector + index + 1, vector->Vector + index,
                         static_cast<std::size_t>(moved) * sizeof(std::uint32_t));
        } else {
            // Element-by-element from the top: data[k + 1] = data[k] for k = count - 1 down to index.
            for (std::int32_t k = count - 1; k >= index; --k) {
                vector->Vector[k + 1] = vector->Vector[k];
            }
        }
    }

    const std::uint32_t item = *value;  // read after the shift
    vector->Vector[index] = item;
    ++vector->ActiveCount;
    return (item & 0xffffff00u) | 1u;
}
REIMPL_REPLACE(0x140523650, Insert_Dword_At);

}  // namespace
