#pragma once
#include <cstdint>

namespace leaf {
// Original538330; select by query+38 and execute the existing native swept query.
void* Find_Element_By_Key_From_Source_38_Entry(void* self,void* query);
std::uint32_t Query_Collision_Mask_Entry(void* self,void* query);
void* Find_Element_By_Key_Int_20_Entry(void* self, std::int32_t key);
}

// Original4f3b80:unsigned bounds,then signed32 element offset;context ignored.
namespace leaf {void* Pointer_Element_At_C8_Entry(void* context,void* object,std::uint32_t index);}
