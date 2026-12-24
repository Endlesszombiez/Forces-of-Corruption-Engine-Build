#pragma once
#include <cstdint>
namespace leaf {
void Prepare_Movement_ZL(void* object); // 0x14038f5d0
void Pop_Movement_Order_ZL(void* self); // 0x1404105a0
void Set_Movement_Destination_ZL(void* self, const void* order); // 0x1404f8200
std::uint8_t Eject_Garrison_Object_ZL(void* self, void* object); // 0x140444dd0
void Eject_Garrison_Objects_ZL(void* self, void* source); // 0x140444c40
void Attack_And_Coordinate_ZL(void* event, void* object, void* coordinator, void* system); // 0x1403afe60
void* Create_Team_From_List_ZL(void* self, void* list, void* type, std::uint8_t flag, void* extra); // 0x1402a5790
}
namespace leaf {
void Move_Object_List_ZL(void* self, void* list, const float* point, const void* order, std::uint8_t stop, std::uint8_t skipState); // 0x1402a7b80
bool Spawn_Unit_Near_Point_ZL(void* self, void* type, void* owner, const float* from, const float* to, std::uint8_t attach); // 0x140595650
}
namespace leaf {
bool Spawn_Selected_Type_ZL(void* self, void* settings, void* type, std::uint8_t attach); // 0x140594dc0
bool Select_And_Spawn_Type_ZL(void* self, void* settings); // 0x140594600
}
namespace leaf {
void Execute_Attack_Event_ZL(void* event); // 0x1403af790
void Activate_Barrage_ZL(void* self, float* point); // 0x1405920b0
bool Set_Barrage_Ability_ZL(void* object, std::uint8_t active, const float* point); // 0x1403a1930
}
namespace leaf {
void Cancel_Movement_For_Objects_ZL(void* system, void* objects); // 0x1404261f0
void Change_Locomotor_State_ZL(void* object, void* system, std::uint8_t active); // 0x1403a9910
bool Boost_Move_To_Point_ZL(void* object, std::uintptr_t unused, const float* point); // 0x1403a38d0
}

namespace leaf {
bool Set_Interdict_Ability_ZL(void* object, std::uint8_t active, std::int32_t player); // 0x1403a2240
}
