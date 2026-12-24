#include "system_memory.hpp"
#include "core/hook.hpp"
#include <windows.h>
namespace foundation {
std::uint64_t Total_Physical_Memory_Kb() noexcept {
    const auto module=GetModuleHandleW(L"Kernel32.dll");if(!module)return 0;
    const auto extended=reinterpret_cast<BOOL(WINAPI*)(LPMEMORYSTATUSEX)>(GetProcAddress(module,"GlobalMemoryStatusEx"));
    const auto legacy=reinterpret_cast<void(WINAPI*)(LPMEMORYSTATUS)>(GetProcAddress(module,"GlobalMemoryStatus"));
    if(extended){MEMORYSTATUSEX status{};status.dwLength=sizeof status;if(extended(&status))return status.ullTotalPhys>>10;}
    if(legacy){MEMORYSTATUS status{};legacy(&status);return static_cast<std::uint64_t>(status.dwTotalPhys)>>10;}
    return 0;
}
}
namespace leaf {std::uint64_t Total_Physical_Memory_Kb(){return foundation::Total_Physical_Memory_Kb();}}
REIMPL_REPLACE(0x140216650,leaf::Total_Physical_Memory_Kb);
