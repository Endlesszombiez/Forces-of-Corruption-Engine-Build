#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::config {
struct Production_Configuration {
 std::int32_t CB_Flash_Count=3;
 float Allow_Reinforcement_Percentage_Normalized=0.4f;
 float Speed_Factor=1.0f;
 std::uint8_t Pay_As_You_Go=1;
 std::int32_t Queue_Limit=5;
 std::uint8_t AI_Uses_Pop_Cap=0;
 float Tech_Speed[5]{1.0f,1.0f,1.0f,1.0f,1.0f};
};
enum class Production_Setting {Speed,Pay_As_You_Go,Queue_Limit,AI_Pop_Cap,Tech0,Tech1,Tech2,Tech3,Tech4,CB_Flash_Count,Reinforcement_Percentage};
void Construct_Production_Configuration(void* owner);
void Destroy_Production_Configuration(void* owner) noexcept;
void Reset_Production_Setting(void* owner,Production_Setting);
void Bind_Production_Configuration(void* owner);
void* Production_Configuration_Owner() noexcept;
const Production_Configuration& Production_Configuration_For(void* owner);
const Production_Configuration& Current_Production_Configuration();
bool Apply_Production_Property(void* owner,const game_stl::String& name,const game_stl::String& value);
}
