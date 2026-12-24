#pragma once
#include <cstdint>
namespace gameobject {
inline constexpr char Default_Team_Type_Name[]="Team"; // original851668
inline constexpr char Squad_Leader_Behavior_Token[]="SQUAD_LEADER"; // original8695b8/8695c0
// Existing nested stores through team+28 -> owner+110, when non-null.
void Set_Team_Group_Type(void* team,void* type);  // original406210, field50
void Set_Team_Source_Type(void* team,void* type); // original406180, field58
}

namespace gameobject {
// Existing nested destination stores raw XYZ words and mode10 when owner+110 exists.
void Set_Team_Destination(void* team,const void* xyz);
// Preserve every byte value;other fields and null extension state are unchanged.
void Set_Team_Flag_44(void* team,std::uint8_t value);
void Set_Team_Flag_45(void* team,std::uint8_t value);
}

namespace gameobject {
// Existing team extension+88 float;absent extension returns exact1e18 sentinel.
float Team_Formation_Residual(void* team);
}
