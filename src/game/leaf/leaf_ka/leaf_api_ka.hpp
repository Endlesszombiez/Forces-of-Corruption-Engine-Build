#pragma once

// Entry points used by this group. The leaf_ea and leaf_n definitions are appended at the
// end of their owners' .cpp files (their originals sit in anonymous namespaces or take
// types that only that file can name).

#include <cstdint>

namespace leaf {
bool Transform_Vector_By_Affine_Block_Entry(const void* owner,const void* input,void* output,bool useA);

// Entry of 0x14020b070 (leaf_n.cpp, anonymous): out = a + b, components 1 and 2 wrapped as headings.
float* Angle_Vec3_Add_Entry(const float* a, float* out, const float* b);

}  // namespace leaf

namespace leaf_ea {

// Entry of 0x140538950 (leaf_ea_containers.cpp; its Lookup12/Triple12 types are anonymous).
bool Copy_Triple_By_Base_Index_Clamped_Entry(const void* lookup, std::int32_t key, void* out);

}  // namespace leaf_ea

namespace leaf {bool Find_Triple_By_Id_KA_Entry(void* map,std::uint32_t id,std::int32_t index,void* output);}
