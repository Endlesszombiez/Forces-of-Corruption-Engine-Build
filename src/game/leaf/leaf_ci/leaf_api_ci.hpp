#pragma once
#include <cstdint>
namespace leaf {
bool Production_Lists_Have_Type_Flag_CI(void* behavior, void* object, std::int32_t flag); // 0x140401db0
void* Find_Building_Type_CI(void* registry, std::int32_t level, void* faction, std::int32_t flag); // 0x140407b60
void Set_Command_Objects_CI(void* command, std::int32_t player, std::int32_t kind, std::uint8_t flag0, std::uint8_t flag1, void* objects, std::uint8_t flag2); // 0x1403afd90
std::uint32_t Terrain_Cell_Color_CI(void* self, std::int32_t x, std::int32_t y); // 0x1403b8090
std::uint32_t Containment_Can_Leave_CI(void* behavior); // 0x140431590
std::uint32_t Containment_Has_Active_Child_CI(void* behavior, void* owner); // 0x140431680
void Restore_Type_Ability_States_CI(void* object); // 0x1403a82a0
bool Type_Ability_Is_Available_CI(void* behavior,std::int32_t requested); // 0x14042f820
void* Select_Type_Sound_CI(void* type,void* object); // 0x140373700
float Alternate_Scaled_Height_CI(void* type); // 0x140372100
}
