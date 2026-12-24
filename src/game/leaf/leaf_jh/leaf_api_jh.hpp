#pragma once
#include <cstdint>
// Leaf group jh: entry points for recovered routines in other leaf groups that
// are in an anonymous namespace there (one-line wrapper appended to the owner).
namespace leaf {

// 0x140471530 (Clear_Name_And_Two_Maps in leaf_ik.cpp): clears the object.
void Clear_Name_And_Two_Maps_Entry(void* self);

// 0x140479810 and 0x1406b0d90 (leaf_jh_objects.cpp).
void Clear_Name_And_Two_Maps_B_Entry(void* self);
std::uint64_t Clear_Then_Tidy_Byte_Vector_Entry(void* self);

// 0x14072a880: destroy the captured old record range, free storage, then adopt.
void Adopt_Marshaller_Record_Storage_Entry(void* self, void* first, std::uint64_t count, std::uint64_t capacity);

}  // namespace leaf

namespace leaf {void Resize_Player_Hint_Maps_JH(void* self,std::uint64_t count);}

namespace leaf {void* Construct_Player_Hint_Map_JH(void* self);}
