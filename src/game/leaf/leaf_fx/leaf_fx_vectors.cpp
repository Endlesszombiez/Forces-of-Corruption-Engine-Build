#include "game/foundation/type_value_copy.hpp"
// Leaf group fx: DynamicVectorClass helpers. Original names are unknown for
// both routines; the names describe what each one does. The vector layout is
// game/io/dynamic_vector.hpp (capacity is the 31-bit VectorMax field, bit 31 is
// IsAllocated).

#include "core/hook.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"

#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"

namespace leaf_fx {
namespace {

// ---- 0x1402f91e0 -----------------------------------------------------------
// Original name unknown. Inserts *value at index in a vector of pointers and
// returns true. When the array is full (count >= capacity) it grows first to
// capacity + max(capacity / 10, 10), through the pointer-vector resize with
// activate = 0 and preserve = 1. Elements from index up move one slot higher
// (0x14025c3c0 moves count - index elements), then the count goes up by one.
bool Insert_Pointer_At(DynamicVectorClass<void*>* self, void* const* value, std::int32_t index) {
    const std::int32_t capacity = self->VectorMax;
    if (self->ActiveCount >= capacity) {
        std::int32_t grow = capacity / 10;
        if (grow < 10) {
            grow = 10;
        }
        leaf::Resize_Pointer_Vector_BV(self, static_cast<std::uint32_t>(capacity + grow), 0, 1);
    }
    if (index < self->ActiveCount) {
        leaf::Move_Qword_Range_JK(self, index + 1, index, self->ActiveCount - index);
    }
    self->Vector[index] = *value;
    ++self->ActiveCount;
    return true;
}

// ---- 0x14036be20 -----------------------------------------------------------
// Original name unknown. Copy assignment for a DynamicVectorClass with 4-byte
// elements; returns self (also when self == source). The old storage is freed
// first (0x14001f910, which keeps bit 31 and clears the capacity). The new
// capacity is the source's VectorMax: the store keeps self's IsAllocated bit
// and takes the source's low 31 bits. Only a nonzero capacity resizes and
// copies, and only then is the count taken from the source. The count is
// re-read from the source on every element, as the original does.
DynamicVectorClass<std::int32_t>* Assign_Dword_Vector(DynamicVectorClass<std::int32_t>* self,
                                                     const DynamicVectorClass<std::int32_t>* source) {
    if (self == source) {
        return self;
    }
    foundation::free_dynamic_vector_storage(self);
    self->VectorMax = source->VectorMax;
    const std::int32_t capacity = self->VectorMax;
    if (capacity != 0) {
        leaf::Resize_Dword_Vector_CE(self, capacity, false, true);
        std::int32_t count = source->ActiveCount;
        std::int32_t index = 0;
        if (count > 0) {
            do {
                self->Vector[index] = source->Vector[index];
                ++index;
                count = source->ActiveCount;
            } while (index < count);
        }
        self->ActiveCount = count;
    }
    return self;
}

}  // namespace
}  // namespace leaf_fx

REIMPL_REPLACE(0x1402f91e0, leaf_fx::Insert_Pointer_At);
REIMPL_REPLACE(0x14036be20, leaf_fx::Assign_Dword_Vector);

namespace leaf { void* Assign_Dword_Vector_FX(void* destination,const void* source) { return leaf_fx::Assign_Dword_Vector(static_cast<DynamicVectorClass<std::int32_t>*>(destination),static_cast<const DynamicVectorClass<std::int32_t>*>(source)); } }
