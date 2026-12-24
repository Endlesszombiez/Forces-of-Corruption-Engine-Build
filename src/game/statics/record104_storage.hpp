#pragma once
#include <cstdint>
namespace statics {
// Native storage for trivially destructible 104-byte movement records.
void* Allocate_Record104_Storage(void* allocator, std::uint64_t count); // original4258b0
void Deallocate_Record104_Storage(void* allocator, void* pointer, std::uint64_t count); // existing3ee6a0 owner
void Adopt_Record104_Storage(void* vector, void* first, std::uint64_t size, std::uint64_t capacity); // existing4254a0 owner
}
