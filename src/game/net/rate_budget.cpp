#include "game/net/rate_budget.hpp"
#include "game/timing/clock.hpp"
#include "core/hook.hpp"
#include <cstdlib>
#include <memory>
#include <mutex>
#include <system_error>
namespace net {
namespace {
struct Guard { CRITICAL_SECTION& Value;explicit Guard(CRITICAL_SECTION& value):Value(value){EnterCriticalSection(&Value);}~Guard(){LeaveCriticalSection(&Value);} };
struct Holder { std::mutex Lock;std::unique_ptr<RateBudget> Value; };
Holder& Primary() { static Holder holder;return holder; }
}
RateBudget::RateBudget() { if(!InitializeCriticalSectionAndSpinCount(&Lock,4000)) throw std::system_error(static_cast<int>(GetLastError()),std::system_category(),"Initialize rate budget"); }
RateBudget::~RateBudget() { DeleteCriticalSection(&Lock); }
bool RateBudget::Reserve(std::uint32_t bytes,bool force) { Guard guard(Lock);if(!force && bytes>Limit-Used) return false;Used+=bytes;return true; }
std::uint32_t RateBudget::Update(std::uint32_t now) {
    Guard guard(Lock);if(!now) now=engine::timing::Clock_Elapsed();
    const std::uint32_t product=(now-Last)*Rate;const auto elapsed=(product/1000U)>>3;
    Used=Used>=elapsed?Used-elapsed:0;Last=now;return Used;
}
void RateBudget::Configure(std::uint32_t limit,std::uint32_t rate) { Guard guard(Lock);Limit=limit;Rate=rate; }
RateBudget* Primary_Rate_Budget() { auto& holder=Primary();std::lock_guard guard(holder.Lock);if(!holder.Value) holder.Value=std::make_unique<RateBudget>();return holder.Value.get(); }
void Shutdown_Rate_Budget() { auto& holder=Primary();std::lock_guard guard(holder.Lock);holder.Value.reset(); }
int Initialize_Primary_Rate_Budget() { (void)Primary_Rate_Budget();return std::atexit(Shutdown_Rate_Budget); }
}
namespace leaf {
void* Construct_Locked_Pair_MF(void* self) { return ::new(self) net::RateBudget; }
std::uint32_t Reserve_Count_CK(void* self,std::uint32_t count,std::uint8_t force) { return static_cast<net::RateBudget*>(self)->Reserve(count,force!=0)?1U:0U; }
std::uintptr_t Update_Timer_Budget_OZ(void* self,std::uint32_t now) { return static_cast<net::RateBudget*>(self)->Update(now); }
void Destroy_Critical_Section_ADC() { net::Shutdown_Rate_Budget(); }
}
REIMPL_REPLACE(0x14023c310,leaf::Construct_Locked_Pair_MF);
REIMPL_REPLACE(0x14023c340,leaf::Reserve_Count_CK);
REIMPL_REPLACE(0x14023c3a0,leaf::Update_Timer_Budget_OZ);
REIMPL_REPLACE(0x140014b30,net::Initialize_Primary_Rate_Budget);
REIMPL_REPLACE(0x1407ed1f0,leaf::Destroy_Critical_Section_ADC);
