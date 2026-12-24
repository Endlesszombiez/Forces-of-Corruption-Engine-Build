#pragma once
#include <cstdint>
namespace engine::behaviors {
std::uint32_t Byte_Table_Lookup_Or_One(void* self,void* player);
void* Pointer_Table_Entry_Or_Null(void* self,std::int32_t index);
std::int32_t Table_Count_18_Or_Zero(void* self);
}
