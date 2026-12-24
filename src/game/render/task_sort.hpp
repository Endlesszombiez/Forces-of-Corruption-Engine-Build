#pragma once
#include <cstdint>
namespace engine::graphics {
// Unsigned instance key at task.Material(+18)->Key_Hash(+5c).
void Sort_Three_Object_Keys(void* first,void* second,void* third);
void* Partition_Object_Keys(void* result,void* first,void* last,std::uint8_t predicate);
void Sort_Object_Keys(void** first,void** last,std::int64_t budget,std::uint8_t predicate=0);
// Descending float at task.Distance(+28), including recovered tie/NaN branches.
void Median_Descending_Objects(void* first,void* middle,void* last);
void* Partition_Descending_Objects(void* result,void* first,void* last);
void Sort_Descending_Objects(void* first,void* last,std::int64_t budget,std::uint8_t tag=0);
}
