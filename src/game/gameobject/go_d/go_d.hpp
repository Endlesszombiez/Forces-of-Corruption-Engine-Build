#pragma once
// GameObjectClass accessors recovered from 0x140388000-0x1403b0000 (round go_d).
// Free functions taking the object as their first argument.
#include <cstdint>

class GameObjectClass;

namespace gameobject {

void Set_Linked_Object(GameObjectClass* object, GameObjectClass* linked);
bool Is_Selection_Flag_Set(GameObjectClass* object);
std::uint32_t Get_Type_Flag_Byte(GameObjectClass* object, bool masked);
std::uint32_t Get_Locomotor_Value_D0_High_Byte(GameObjectClass* object);
bool Has_Special_Ability_Count_Positive(GameObjectClass* object);
std::int32_t Get_Unknown2A0_Int_Or_Minus_One(GameObjectClass* object);
float Get_Unknown2A0_Float_Or_Minus_One(GameObjectClass* object);
void Set_Unknown2A0_Value_D4(GameObjectClass* object, float value, std::uint8_t force);
void Mark_Hard_Points_Kind_Range(GameObjectClass* object);

}  // namespace gameobject
