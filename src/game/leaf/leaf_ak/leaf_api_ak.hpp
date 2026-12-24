#pragma once
// Leaf routines in group leaf_ak that other recovered code calls directly.
// Object parameters are untyped; the definitions cast to their own partial
// layout structs (see leaf_ak.cpp). Original names are unknown.
#include <cstdint>

namespace leaf {

// Tail-forwards to slot 0x198 (index 51) of the object held in the global at
// 0x140a6d480 as (object, a, b, a) and returns the callee's rax.
std::uint64_t Forward_U32_U64_To_Global_Slot51(std::uint32_t a, std::uint64_t b);  // 0x140177bd0

// Tail-forwards to slot 0x1a8 (index 53) of the object in the global at
// 0x140a6d480 as (object, a, b, a) and returns the callee's rax.
std::uint64_t Forward_U32_U32_To_Global_Slot53(std::uint32_t a, std::uint32_t b);  // 0x140177bf0

// Stores 0x140185400(global 0x140a6fe50, a) into *first and
// 0x1401ace10(global 0x140a6fe60, b) into *second; always returns true.
bool Store_Global_Lookup_Pair(std::uint32_t a, std::uint64_t* first, std::uint32_t b,
                              std::uint64_t* second);  // 0x14017ff00

// Removes the 16-bit entry at `index` from the vector at self (data at +0,
// count at +0xc) and sets the flag at +0x18. Returns false when the index is
// out of range or the vector is empty.
bool Remove_Short_Entry_At(void* self, std::int32_t index);  // 0x1401d2890

std::uint64_t Dispatch_By_Flags_Or_Vcall(void* self);  // 0x14038e480

}  // namespace leaf

// 0x1403856a0. Borrowed attachment receiver/owner; receiver must be nonnull.
namespace leaf { void* Select_Owner_Object_AK(void* self); }

// 0x14034be40. Borrowed model/name; writes three native bone-position floats.
namespace leaf { void Get_Triple_Via_Object_C8_AK(void* self, std::uint64_t name, float* out); }

namespace leaf { void Clear_Weapon_Reference_AK(void*,void**); }
