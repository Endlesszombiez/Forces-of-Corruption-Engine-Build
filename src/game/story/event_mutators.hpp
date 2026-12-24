#pragma once
#include <cstdint>
namespace engine::story {
std::uintptr_t Add_Dialog_Text(void*,void*,void*);
void Collect_Parameter_Names(void**,void**,void*);
std::uintptr_t Set_Event_Parameter(void*,void*,void*);
std::uintptr_t Set_Reward_Parameter(void*,void*,void*);
}
