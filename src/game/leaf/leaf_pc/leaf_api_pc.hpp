#pragma once
#include <cstdint>
namespace leaf {
void* Delete_Internet_Player_PC(void* self, std::uint32_t flags); // 0x14001f270
float Timer_Command_PC(std::int32_t command); // 0x1401a7370
void Select_Named_Gadget_PC(void* self, std::int32_t window, const void* name, std::uint8_t selected); // 0x1401c2d70
std::uintptr_t Resize_Record16_PC(void* self, std::int32_t count, std::uint8_t set_count, std::uint8_t copy); // 0x14022eb30
std::uintptr_t Refresh_Model_Bounds_PC(void* self); // 0x1402660f0
void Clear_Preview_Scene_PC(void* self); // 0x140271a10
void Distribute_Type_Value_PC(void* self, void* object, void* type); // 0x14029bcd0
std::int32_t Sum_Player_Production_PC(void* self, std::int32_t player, std::uint8_t include_queue); // 0x1402abb20
std::uintptr_t Resize_Record40_PC(void* self, std::int32_t count, std::uint8_t set_count, std::uint8_t copy); // 0x140303cf0
bool Check_Mode_Grid_Points_PC(void* self, std::int32_t player, void* object, std::uint8_t force); // 0x14035f470
float Minimum_Selected_Speed_PC(void* self); // 0x14041b2a0
void* Choose_Combat_Type_PC(void* self, void** combatant); // 0x14060c710
}
