#pragma once
#include <cstdint>
namespace engine::graphics {
std::int32_t Hierarchy_Name_Count(void* hierarchy);
const char* Hierarchy_Name(void* hierarchy,std::int32_t index);
// 145fb0: first case-insensitive name match in the skeleton string table.
// Empty/negative count does not access the holder or key. Nonempty tables
// require valid table storage and key, as in the original engine.
std::int32_t Find_Model_String_Index(void* table,const char* key);
}
