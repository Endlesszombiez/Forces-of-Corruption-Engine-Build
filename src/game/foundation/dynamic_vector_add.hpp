#pragma once
// DynamicVectorClass<T>::Add for trivial element types. Both storage modes
// now use the engine allocator/process heap and share failure-safe growth.
#include "game/foundation/trivial_vector_storage.hpp"

namespace foundation {
template<class T>
void dynamic_vector_add_inline(DynamicVectorClass<T>* vector, const T& value) {
    append_trivial_vector(vector,value);
}
}  // namespace foundation
