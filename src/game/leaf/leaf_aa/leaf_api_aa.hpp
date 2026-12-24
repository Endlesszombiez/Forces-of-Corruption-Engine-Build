#pragma once
// Leaf routines in group leaf_aa that other recovered code calls directly.
// Object parameters are untyped; the definitions cast to their own partial
// layout structs (see leaf_aa.cpp). Original names are unknown.
#include <cstdint>

namespace leaf {
// Native 0x140310830; preserves the cached-width comparison and SSE float order.
float Count_Times_Scale_Fraction(void* self,void* param);
void Reset_Command_Counter_AA(void*,std::uintptr_t,std::uintptr_t); // 0x1402f4940
void Set_Clamped_Fraction_Lerp_AA(void*,float,std::uint8_t); // 0x1402d0600
bool Tree_All_Pairs_Equal_Entry(void* self); // 0x140282450

// Returns true when `self` is an entry of the pointer list at
// self->+0x2b0->+0xc8 (the list's count is at +0x18, its items at +0x10).
bool Is_In_2b0_C8_List(void* self);  // 0x140397060

// Allocates and constructs the 0x2c0-byte object stored at self->+0xa8 when
// that pointer is null. A failed allocation stores null.
void Ensure_Sub_A8(void* self);  // 0x140390ad0

// Looks up the factory at table entry 0x218. Returns false when it is null,
// otherwise true when the flag test 0x14034ce60 on it returns zero.
bool Factory_0x218_Not_Flagged();  // 0x1402f9c30

}  // namespace leaf

namespace leaf {bool Type_Has_Special_Abilities_AA(void* self); // 140374da0
}

namespace leaf {
// Original3a84f0;write XYZ at90 and set dirty bit0 only when values differ.
void Set_Secondary_Orientation_AA(void*,const void*);
}
