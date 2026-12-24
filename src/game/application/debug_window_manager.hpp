#pragma once
#include <cstdint>
#include <cstddef>
namespace engine::application {
struct Debug_Window_Manager {
 void* Table;void* Child;void* Instance;void* Window;unsigned char Reserved[0x18];unsigned char Enabled;
};
static_assert(sizeof(Debug_Window_Manager)==0x40&&offsetof(Debug_Window_Manager,Enabled)==0x38);
void Install_Debug_Manager_Table(void*) noexcept;
void* Get_Debug_Window_Manager();
void* Peek_Debug_Window_Manager() noexcept;
void Destroy_Debug_Window_Manager();
void* Debug_Window_Holder() noexcept;
void* Delete_Debug_Window_Holder(void*,std::uint32_t);
void Reset_Debug_Window_Holder() noexcept;
int Initialize_Debug_Window_Holder();
using Diagnostic_Command=std::uint32_t(*)(const char*);
Diagnostic_Command Debug_Command() noexcept;
void Set_Debug_Command(std::uint64_t) noexcept;
}
