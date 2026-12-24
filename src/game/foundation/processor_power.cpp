#include "processor_power.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <algorithm>
#include <array>
#include <limits>
#include <vector>
namespace foundation {
Processor_Information& Processor() noexcept {static Processor_Information value;return value;}
std::uint32_t Processor_Maximum_MHz(std::span<const Processor_Power> records,bool succeeded) noexcept {
 // Recovered failure value in 048f20; successful all-zero results remain zero.
 if(!succeeded)return 0x929;
 std::uint32_t maximum=0;for(const auto& r:records)maximum=std::max({maximum,r.Maximum_MHz,r.Current_MHz});return maximum;
}
bool Query_Processor_Power(std::span<Processor_Power> records) noexcept {
 if(records.size()>std::numeric_limits<ULONG>::max()/sizeof(Processor_Power))return false;
 std::array<wchar_t,MAX_PATH+16> path{};const auto n=GetSystemDirectoryW(path.data(),MAX_PATH);
 if(!n||n>=MAX_PATH)return false;
 constexpr wchar_t suffix[]=L"\\powrprof.dll";std::copy(std::begin(suffix),std::end(suffix),path.begin()+n);
 auto module=LoadLibraryW(path.data());if(!module)return false;
 using Query=LONG(WINAPI*)(int,void*,ULONG,void*,ULONG);
 auto query=reinterpret_cast<Query>(GetProcAddress(module,"CallNtPowerInformation"));
 const bool success=query&&query(11,nullptr,0,records.data(),static_cast<ULONG>(records.size_bytes()))==0;
 FreeLibrary(module);return success;
}
void Initialize_Processor_Power(){
 SYSTEM_INFO info{};GetSystemInfo(&info);auto& state=Processor();if(info.dwNumberOfProcessors>1)state.Count=info.dwNumberOfProcessors;
 std::vector<Processor_Power> records(info.dwNumberOfProcessors);
 state.Maximum_MHz=Processor_Maximum_MHz(records,Query_Processor_Power(records));
}
}
REIMPL_REPLACE(0x140048f20,foundation::Initialize_Processor_Power);
