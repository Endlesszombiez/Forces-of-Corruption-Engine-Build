#pragma once
#include <cstdint>
namespace engine::ai {
// Install only vptrs; recovered field initialization and cleanup keep their order.
const void* Potential_Plan_Primary_Table() noexcept;
const void* Potential_Plan_Reference_Table() noexcept;
void Install_Potential_Plan_Tables(void*) noexcept;
void Install_Potential_Plan_Bases(void*) noexcept;
void* Delete_Potential_Plan(void*, std::uint32_t flags);
void* Delete_Potential_Plan_Reference(void*, std::uint32_t flags);
}
