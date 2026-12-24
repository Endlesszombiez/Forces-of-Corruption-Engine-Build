#include "process_memory.hpp"
#include <windows.h>
#include <psapi.h>
#include <mutex>
namespace foundation {
namespace {
struct Provider {
 std::mutex Lock;
 HMODULE Module=nullptr;
 ~Provider(){if(Module)FreeLibrary(Module);}
};
bool Read(PROCESS_MEMORY_COUNTERS& counters){
 static Provider provider;
 std::lock_guard guard(provider.Lock);
 // A failed load is retried on the next call,as in both recovered wrappers.
 if(!provider.Module)provider.Module=LoadLibraryW(L"psapi.dll");
 if(!provider.Module)return false;
 using Query=BOOL(WINAPI*)(HANDLE,PPROCESS_MEMORY_COUNTERS,DWORD);
 auto query=reinterpret_cast<Query>(GetProcAddress(provider.Module,"GetProcessMemoryInfo"));
 return query&&query(GetCurrentProcess(),&counters,sizeof(counters));
}
}
std::uint64_t Process_Pagefile_Usage(){PROCESS_MEMORY_COUNTERS counters{};return Read(counters)?counters.PagefileUsage:0;}
std::uint64_t Process_Working_Set(){PROCESS_MEMORY_COUNTERS counters{};return Read(counters)?counters.WorkingSetSize:0;}
}
