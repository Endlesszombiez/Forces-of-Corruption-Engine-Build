#pragma once

// Entry points of this group's routines that other groups may call. Object parameters
// are untyped; the definitions in leaf_ju.cpp cast them to their own layouts.

#include <cstdint>

namespace leaf {

// Entry of 0x14035e330 (leaf_s.cpp, anonymous): item `index` of the object's pointer
// list, or null. Declared here because leaf_s.cpp appends the wrapper at its end.
void* Indexed_Element_Or_Null_Entry(void* self, std::int32_t index);

// Entry of 0x1405c7900 (leaf_an.cpp, anonymous): true when the qword list at +0x40 holds value.
bool Qword_List_Contains_Entry(void* self, std::uint64_t value);

}  // namespace leaf

namespace leaf {bool Read_Planetary_Chunk_Records_JU(void* self,void* reader);}

namespace leaf {
// Original4252a0;publish both formation ID-map vectors into member locomotor records.
void Copy_Formation_Id_Values_JU(void* self);
}
