#include <cstdint>
#pragma once
// Leaf routines in group leaf_ik that other recovered code calls directly.
// Object parameters are untyped; the definitions cast to their own layouts
// (see leaf_ik.cpp). Original names are unknown.

namespace leaf {

// Destroys every Holder20 in the vector at self (frees each holder's Elem16
// storage, deletes the 0x20-byte holders), then sets Last back to First.
void Clear_Holder_Pointer_Vector(void* vector);  // 0x1403ef3f0

}  // namespace leaf

namespace leaf {void* Move_Name56_Records_Entry(void* first,void* last,void* destination);}

namespace leaf {void* Move_Name16_Records_IK(void*,void*,void*);}

namespace leaf {void Tidy_Line_Record_Vector_IK(void*);}

namespace leaf {void* Construct_Three_String_Record_IK(void*);}

// Counted DWORD fill; returns destination + count. The value is read even at count zero.
namespace leaf {std::uint32_t* Fill_Dwords_IK(void* owner,void* destination,std::uint64_t count,const void* value);}
namespace leaf {void* Rebind_Line_Record_Vector_IK(void* vector,void* first,std::uint64_t count,std::uint64_t capacity);} // 0x140380250
