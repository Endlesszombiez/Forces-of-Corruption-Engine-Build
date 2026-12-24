#pragma once
// Leaf routines (src/game/leaf/leaf_g) that other recovered code calls
// directly. Object parameters are untyped; each definition casts to its own
// partial layout struct. Original names are unknown for all of them.
#include <cstdint>

namespace leaf {

std::uint32_t Byte_30_Of_Ptr_1F0_Or_Zero(void* self);            // 0x14035f790
void* Entry_Value_At_Or_Null(void* self, std::int32_t index);     // 0x140373670
void* Query_Slot2_Then_Forward(void* self);                       // 0x140396380
std::uint32_t Byte_D1_Of_Ptr_298_Or_Zero(void* self);            // 0x14039a370
void Refresh_Object_Then_Forward(void* self);                     // 0x1403a9880

void Clear_Stream_Entry_List(void* self);  // 0x1402d2790

}  // namespace leaf

namespace leaf {
bool List_Contains_Pointer(void* self, void* key); // 0x1403751a0
}
namespace leaf {
std::int32_t Forward_To_1402d5440(void* first, void* second, void* third, void* fourth, float fifth,
                                  std::uint8_t sixth); // 0x1402d5240
}
