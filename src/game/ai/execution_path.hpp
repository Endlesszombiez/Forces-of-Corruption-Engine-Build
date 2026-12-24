#pragma once
#include <cstdint>
namespace engine::ai {
void Build_Initial_Galactic_Paths(void* finder);
bool Restoring_Galactic_Paths() noexcept;
void Install_Execution_Path_Base_Table(void*) noexcept;
void Install_Land_Execution_Path_Table(void*) noexcept;
void Install_Galactic_Execution_Path_Table(void*) noexcept;
void* Delete_Galactic_Execution_Path(void*,std::uint32_t);
}
