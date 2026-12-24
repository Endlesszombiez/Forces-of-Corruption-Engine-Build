#pragma once
#include <cstdint>
namespace leaf {
void Check_Planetary_Revolt_AAV(void* self,void* planet,std::int32_t kind,std::int32_t owner); // 0x1403f98a0
void Update_Planet_Control_AAV(void* self,void* planet,std::int32_t owner,float control); // 0x1403fb040
void Reset_Planet_Control_AAV(void* self,void* planet,std::int32_t owner); // 0x1403f8060
bool Change_Planet_Faction_AAV(void* self,void* planet,void* faction); // 0x1403f7280
void Reward_Change_Owner_AAV(void* self); // 0x14045eae0
std::uintptr_t Reward_Change_Faction_AAV(void* self); // 0x140460e70
}
