#pragma once
#include "difficulty_manager.hpp"
namespace engine::ai {
Difficulty_Record* Player_Adjustment_Dummy();
Difficulty_Record* Personality_Adjustment_Dummy();
void Shutdown_Player_Adjustment_Dummy() noexcept;
void Shutdown_Personality_Adjustment_Dummy() noexcept;
}
