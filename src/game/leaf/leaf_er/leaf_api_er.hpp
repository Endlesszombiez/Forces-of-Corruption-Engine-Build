#pragma once
// Leaf group er routines that other recovered code calls directly. Original
// names are unknown; see leaf_er_tables.cpp for the definition.
#include <cstdint>

namespace leaf {

// 0x1403cd460: forwards the object of table slot `index` to 0x1403de570.
std::uint64_t Forward_Element_Object_Call(void* owner, std::int32_t index);

}  // namespace leaf

namespace leaf_er {
void Scale_Three_Floats_Entry(void*,float*);
void Release_Slot_Pointer_Entry(void*,std::int32_t);
void Release_Owned_Pair_Entry(void*);
}
