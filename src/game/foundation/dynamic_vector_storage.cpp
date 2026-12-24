#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "core/hook.hpp"

namespace foundation {
void free_dynamic_vector_storage(void* vector) {
    resize_trivial_vector(static_cast<DynamicVectorClass<std::uint32_t>*>(vector),0,false,false);
}
REIMPL_REPLACE(0x14001f910, free_dynamic_vector_storage);
void set_dword_vector_capacity(void* vector, std::uint32_t capacity, char set_count, char copy_old) {
    resize_trivial_vector(static_cast<DynamicVectorClass<std::uint32_t>*>(vector),capacity,set_count!=0,copy_old!=0);
}
REIMPL_REPLACE(0x140021ec0, set_dword_vector_capacity);
}  // namespace foundation
