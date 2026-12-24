#pragma once
// Leaf group ix: entry points into other leaf groups that this group calls.
// Object parameters are untyped; the definitions cast them to their own layouts.
#include <cstdint>

namespace leaf {
std::int32_t Lookup_Id_Remap_IX(void*,std::int32_t);
void Clear_Identity_Map_Global_Pair_IX(); // 0x1401feef0
// Imported from leaf_t (0x1405566a0, anonymous-namespace routine): copies the
// position record of the object into `out` and returns `out`.
void* Record12_Copy_Current_Or_Default_Entry(void* self, void* out);  // 0x1405566a0
}  // namespace leaf
