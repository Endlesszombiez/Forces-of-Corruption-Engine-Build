#pragma once
#include <cstdint>
namespace engine::lua {
const void* Budget_Wrapper_Type() noexcept;
void* New_Budget_Wrapper(std::int32_t kind,void* borrowed_plan=nullptr);
void* Delete_Budget_Wrapper(void*,std::uint32_t);
std::uintptr_t Flush_Budget_Unallocated(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
}
