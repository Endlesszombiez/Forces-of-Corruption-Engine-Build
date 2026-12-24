#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::config {
struct Perception_Configuration {
    std::int32_t Fog_Cells_Per_Threat_Cell=1;
    float Space_Threat_Look_Ahead_Time=0.0f,Land_Threat_Look_Ahead_Time=0.0f;
    float Space_Threat_Range_Cap=1000.0f,Land_Threat_Range_Cap=500.0f;
    float Space_Evaluator_Region_Size=1000.0f,Land_Evaluator_Region_Size=1000.0f;
    float Garrisoned_Max_Attack_Distance_Multiplier=1.0f;
    std::uint8_t AI_Uses_Fog[3]{0,0,0}; // Galactic, land, space (mode order).
    float Object_Max_Health_Multiplier_Space=1.0f,Object_Max_Health_Multiplier_Land=1.0f;
    float Elevated_Vulnerability_Duration=15.0f,Elevated_Vulnerability_Factor=-3.0f;
    float Space_Elevated_Vulnerability_Duration=15.0f,Space_Elevated_Vulnerability_Factor=-3.0f;
    // Movement factors used by perception look-ahead share the GameConstants owner.
    float Fleeing_Infantry_Speed_Bonus=1.5f,Engines_Disabled_Speed_Modifier=1.0f,Base_Shield_Speed_Modifier=1.0f;
};
enum class Perception_Float_Setting {
    Space_Look_Ahead,Land_Look_Ahead,Space_Range_Cap,Land_Range_Cap,Garrisoned_Distance,
    Fleeing_Speed,Disabled_Engines_Speed,Shield_Speed,Space_Region_Size,Land_Region_Size,
    Space_Health,Land_Health,Land_Vulnerability_Duration,Land_Vulnerability_Factor,Space_Vulnerability_Duration,Space_Vulnerability_Factor
};
// Reset one setting at its own recovered GameConstants initialization point.
void Reset_Perception_Float_Setting(void* owner,Perception_Float_Setting);
void* Perception_Configuration_Owner() noexcept;
float Evaluator_Region_Size(std::uint32_t mode);
float Threat_Look_Ahead_Time(std::uint32_t mode);
float Threat_Range_Cap(std::uint32_t mode);
float Garrisoned_Attack_Distance_Multiplier();
float Fleeing_Infantry_Speed_Bonus();
float Engines_Disabled_Speed_Modifier();
float Base_Shield_Speed_Modifier();
std::uint8_t AI_Uses_Fog_Of_War(std::uint32_t mode);
void Reset_AI_Fog_Setting(void* owner,std::uint32_t mode);
// Per-GameConstants ownership. Construction establishes owned defaults; reset
// mirrors the original member exactly at its recovered initialization point.
void Construct_Perception_Configuration(void* owner);
void Reset_Perception_Configuration(void* owner);
void Destroy_Perception_Configuration(void* owner) noexcept;
void Bind_Perception_Configuration(void* owner);
const Perception_Configuration& Perception_Configuration_For(void* owner);
// Requires explicit application binding; never substitutes an unbound default.
const Perception_Configuration& Current_Perception_Configuration();
bool Apply_Perception_Property(void* owner,const game_stl::String& name,const game_stl::String& value);
}
