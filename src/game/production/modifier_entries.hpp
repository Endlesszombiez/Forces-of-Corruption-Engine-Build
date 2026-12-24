#pragma once
#include <cstdint>
namespace engine::production {
// Borrow the native reduction value; missing keys are inserted in the owner map.
void* Object_Cost_Modifier_Entry(void* production_data,std::uint64_t type_key);
void* Object_Time_Modifier_Entry(void* production_data,std::uint64_t type_key);
void* Player_Cost_Modifier_Entry(void* player,const void* type);
void* Player_Time_Modifier_Entry(void* player,const void* type);
}
