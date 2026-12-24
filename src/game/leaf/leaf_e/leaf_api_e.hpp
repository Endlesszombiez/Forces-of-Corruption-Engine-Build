#pragma once
// Leaf routines in group leaf_e that other recovered code calls directly.
// Object parameters are untyped; each definition casts to its own partial
// layout struct (see leaf_e.hpp).
#include <cstdint>

namespace leaf {

// Sets bit 1 of byte [index] of the holder array at owner+0xe8 to value*2.
void Set_Bit1_Of_Byte_At(void* owner, std::int32_t index, std::uint8_t value);  // 0x14012d430

// Stores value at owner+0x2c unless the current thread is the owner thread
// (global 0x140a155d0) while the global flag 0x140a62740 is set.
void Set_Byte_2c_Unless_Owner_Thread(void* owner, std::uint8_t value);         // 0x14012fba0

}  // namespace leaf
