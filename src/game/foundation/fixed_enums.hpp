#pragma once
#include <cstdint>
namespace foundation {
enum class Fixed_Enum : std::uint8_t {Sellable,Production_Queue,Ability_Activation,Map_Environment,Victory,Damage,Hardpoint,Move_Action,Force_Alignment,Occupation,Difficulty,Visibility,Subgame_Mode,Goal_Application,Goal_State,Cell_Passability,Space_Collision,Reachability,Model_Animation,Locomotor_State,Formation_Formup_Wait,Unit_Ability,Space_Layer,Light_Effect,Unit_Collision,Formation_Grouping,Action_Relevance,Clash_Type,Edge_Annotation,Arrangement,Emitter_Type,Corruption_Type,Count};
void* Create_Fixed_Enum(Fixed_Enum kind);
void*& Fixed_Enum_Slot(Fixed_Enum kind);
bool Initialize_Fixed_Enum(Fixed_Enum kind);
void Destroy_Fixed_Enum(Fixed_Enum kind);
void Destroy_Fixed_Enums();
}
