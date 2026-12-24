#pragma once
#include <cstdint>
namespace leaf {
// Native facade for the first case-insensitive hardpoint-name match (0x140394d40).
void* Find_Item_By_Name_GJ(void* owner, const char* name);
// Native facade for0x14032a6f0. Key is the counted MSVC game string.
std::int32_t Objective_State_GJ(void* story,const void* key);
// Native completion/failure entries preserve first-match lookup and soundful rebuild.
void Complete_Objective_GJ(void* story,const void* key);
void Fail_Objective_GJ(void* story,const void* key);
}
