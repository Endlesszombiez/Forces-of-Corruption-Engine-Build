#pragma once
// GameObjectClass accessors and setters recovered from 0x140388000-0x1403b0000
// (round go_c). Free functions taking the object as their first argument.
#include <cstdint>

class GameObjectClass;
class TacticalCombatantDataPackClass;

namespace gameobject {

// Accessors (go_c_accessors.cpp).
float* Get_Position_With_Type_Offset(GameObjectClass* object, float* out);
bool Has_Type_Flags_13_14(GameObjectClass* object);
std::uint32_t Get_Locomotor_Byte_28D(GameObjectClass* object);
float Get_Special_Ability_Value_8C(GameObjectClass* object);
float Get_Special_Ability_Value_94(GameObjectClass* object);
float Get_Type_Value_3C8_Clamped_Floor(GameObjectClass* object);
void* Get_Pointer_Table_Entry(GameObjectClass* object, std::int8_t index);
int Count_Hard_Points_With_Flag_4D(GameObjectClass* object);
int Count_Hard_Points_Of_Kind(GameObjectClass* object, std::uint32_t kind);
int Count_Eligible_Hard_Points_Of_Kind(GameObjectClass* object, std::uint32_t kind);
std::uint8_t* Find_First_Hard_Point_Flag_50(GameObjectClass* object);

// Setters and creators (go_c_setters.cpp).
TacticalCombatantDataPackClass* Create_Tactical_Combatant_Data(GameObjectClass* object);
void Set_GUI_Index(GameObjectClass* object, std::int32_t index);
void Set_Light_Effect_Value_2C(GameObjectClass* object, std::int32_t value);
void Set_Special_Ability_Value_98(GameObjectClass* object, std::uint8_t value);
void Set_Locomotor_Value_2A0(GameObjectClass* object, float value);

}  // namespace gameobject
