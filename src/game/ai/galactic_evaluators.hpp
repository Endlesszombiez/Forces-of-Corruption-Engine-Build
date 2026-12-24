#pragma once
#include <cstdint>
namespace engine::ai {
using Galactic_Player_Callback=bool(*)(void*,void*,const double*,std::uint32_t);
Galactic_Player_Callback Resolve_Galactic_Player_Callback(std::uintptr_t);
void* New_Galactic_Player_Callback(std::uintptr_t,std::int32_t);
void Install_Galactic_Player_Evaluator_Tables(void*) noexcept;
void* Delete_Galactic_Player_Evaluator(void*,std::uint32_t);
void Install_Galactic_Game_Evaluator_Tables(void*) noexcept;
void Install_Game_Force_Evaluator_Tables(void*) noexcept;
}
