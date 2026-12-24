#pragma once
// DynamicVectorClass storage management shared by every element type: the
// element array, active count and the capacity word. The routines below touch
// only that layout (see game/io/dynamic_vector.hpp); the element-typed
// variants are separate functions.
#include <cstdint>

namespace foundation {

// 0x14001f910: frees the element array and resets the vector to empty. The
// allocation-owned bit (bit 31 of the capacity word) is kept; the capacity is
// cleared. HeapFree when bit 31 is set, engine CRT free otherwise.
void free_dynamic_vector_storage(void* vector);

// 0x140021ec0: sets the capacity of a vector of 4-byte elements.
//   capacity == 0: frees the storage (as above).
//   Otherwise allocates or grows the array. Heap-owned storage (bit 31) uses
//   HeapAlloc/HeapReAlloc, which keeps the data. Other storage is reallocated
//   through operator new and only copies the old elements when `copy_old`.
//   Invalid signed31-bit capacities throw length_error; allocation failure throws
//   bad_alloc without changing existing storage. The active count is clamped
//   to the new capacity. `set_count` sets the
//   active count to the new capacity afterwards.
void set_dword_vector_capacity(void* vector, std::uint32_t capacity, char set_count, char copy_old);

}  // namespace foundation
