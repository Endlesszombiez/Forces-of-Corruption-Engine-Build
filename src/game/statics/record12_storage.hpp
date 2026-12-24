#pragma once
#include <cstdint>
namespace statics {
// Native shared storage for trivially destructible 12-byte records.
void* Allocate_Record12_Storage(void* allocator, std::uint64_t count); // 0x140141630
void Adopt_Record12_Storage(void* vector, void* first, std::uint64_t size, std::uint64_t capacity); // 0x1401538e0
}
