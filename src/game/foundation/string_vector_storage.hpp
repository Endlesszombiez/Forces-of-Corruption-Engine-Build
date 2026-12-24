#pragma once
// DynamicVectorClass<std::string> storage management (search root lists and
// similar). Non-heap element arrays are allocated with a count cookie in the
// 8 bytes before the elements, as the original's new[] layout does, so that
// the destructor can find the element count.
#include <cstdint>

#include "game/io/dynamic_vector.hpp"

#include <string>

namespace foundation {

// 0x1400674e0: destroys the elements and frees the array (heap-owned arrays
// are freed without destroying their elements, as the original does) and
// resets the vector to empty.
void clear_string_vector(DynamicVectorClass<std::string>* vector);

// 0x140069970: sets the capacity of a DynamicVectorClass<std::string>. Same
// contract as set_dword_vector_capacity: capacity 0 clears; grows or shrinks
// the array (copy_old copies the old strings); clamps the count; set_count
// sets the count to the new capacity.
void set_string_vector_capacity(DynamicVectorClass<std::string>* vector, std::uint32_t capacity,
                                char set_count, char copy_old);

}  // namespace foundation
