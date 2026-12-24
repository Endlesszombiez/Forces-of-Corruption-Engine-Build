#pragma once
// Leaf routines in group leaf_ag that other recovered code calls directly.
// Object parameters are untyped; the definitions cast to their own partial
// layout structs (see leaf_ag.cpp). Original names are unknown.
#include <cstdint>

namespace leaf {
void Add_Offsets_If_Active(void*,std::int32_t*,std::int32_t*); // 0x14012fde0


// Releases the buffer at self->+0x20 (operator delete) when it is set, then
// stores ptr at +0x20 and count at +0x28. Returns nothing meaningful.
void Replace_Owned_Ptr_And_Count(void* self, void* ptr, std::int32_t count);  // 0x140056400

// Stores 0x1401854d0(global 0x140a6fe48, a) into *first and
// 0x1401ace10(global 0x140a6fe60, b) into *second; always returns true.
bool Store_Two_Global_Lookups(std::int32_t a, std::uint64_t* first, std::uint32_t b, std::uint64_t* second);  // 0x14017fc10

}  // namespace leaf

namespace leaf {
std::uint64_t Forward_Two_Args_To_Global_Slot44(std::uint32_t a, std::uint64_t b); // 0x140177800
}

namespace leaf {
std::uint64_t Count_And_Forward_Three_To_Global_Slot67(std::uint32_t a, std::uint32_t b, std::uint32_t c); // 0x140177b60
}
