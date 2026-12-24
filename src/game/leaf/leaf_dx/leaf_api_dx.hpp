#pragma once
#include <cstdint>
// Leaf routines in group leaf_dx that other recovered code calls directly.
// The object parameter is untyped; the definition casts it to its own layout.

namespace leaf {

// 0x140355340: releases the records of the vector at vector (begin at +0, end
// at +8). Each record's object at +0x40 gets its virtual slot 1 called (when
// non-null), then end is set back to begin. Original name unknown.
void* Release_Records_Clear(void* vector);  // returns begin (rax) on the non-empty path

}  // namespace leaf

namespace leaf_dx {
// Original50c270 returns canonical AL=0 or1; id is a raw dword.
bool Lookup_Chain_Or_Bits_10_11(void* self,std::uint32_t id);
// Original4f71e0: gate on second vector, then test every live first-vector item.
bool All_Items10_Satisfy_Predicate(void* self);
void* Construct_String_Int_Record(void*);
void Reset_Block_Byte_Table(void* self); // original4f5950, existing native owner
}
