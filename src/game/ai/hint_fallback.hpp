#pragma once
#include <cstdint>
namespace engine::ai {
void* Empty_Player_Hint_Map();
void Destroy_Hint_Values_Map(void*) noexcept;
void* Construct_Hint_Evaluator(void*);
void* Delete_Hint_Evaluator(void*,std::uint32_t);
}
