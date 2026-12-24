#pragma once
#include <cstdint>
namespace engine::ai {
void Install_Budget_Goal_Table(void*) noexcept;
void* Delete_Budget_Goal(void*,std::uint32_t);
void* New_Budget_Goal_Diagnostic(void*);
void Install_Budget_Category_Table(void*) noexcept;
void* New_Budget_Category_Diagnostic(void*);
}
