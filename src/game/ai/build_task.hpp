#pragma once
#include <cstdint>
namespace engine::ai {
// Shared original b3995c: zero-initialized tactical production identity counter.
std::uint32_t& Build_Task_Production_Id() noexcept;
void Install_Build_Task_Tables(void*) noexcept;
void Install_Build_Task_Base_Tables(void*) noexcept;
void Destroy_Build_Task_Generator(void*);
void* Delete_Build_Task(void*,std::uint32_t);
}
namespace leaf {void* Destroy_Build_Task_Contents_RB(void*,std::uint32_t);}
