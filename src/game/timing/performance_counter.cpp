#include "performance_counter.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <bit>
#include <stdexcept>
#include <system_error>
namespace engine::timing {
namespace {
std::int64_t Read_Frequency(void*) {
    LARGE_INTEGER value;
    if(!QueryPerformanceFrequency(&value))throw std::system_error(GetLastError(),std::system_category(),"QueryPerformanceFrequency");
    return value.QuadPart;
}
std::int64_t Read_Counter(void*) {
    LARGE_INTEGER value;
    if(!QueryPerformanceCounter(&value))throw std::system_error(GetLastError(),std::system_category(),"QueryPerformanceCounter");
    return value.QuadPart;
}
std::int64_t Frequency(const Counter_Source& source) {
    const auto frequency=source.Frequency(source.Context);
    if(frequency<=0)throw std::domain_error("Performance counter frequency must be positive");
    return frequency;
}
std::int64_t Difference(std::int64_t now,std::int64_t origin) noexcept {
    return std::bit_cast<std::int64_t>(static_cast<std::uint64_t>(now)-static_cast<std::uint64_t>(origin));
}
}
Counter_Source Windows_Counter_Source() noexcept {return {nullptr,Read_Frequency,Read_Counter};}
Performance_Counter::Performance_Counter(Counter_Source source):Source(source) {
    if(!Source.Frequency || !Source.Sample)throw std::invalid_argument("Missing performance counter provider");
}
Counter_Snapshot Performance_Counter::Snapshot() const {std::lock_guard guard(Lock);return State;}
std::int64_t Performance_Counter::Initialize_Locked() {
    const auto frequency=Frequency(Source);
    const auto origin=Source.Sample(Source.Context);
    State={true,frequency,frequency/1000,origin};
    return origin;
}
std::int64_t Performance_Counter::Initialize() {std::lock_guard guard(Lock);return Initialize_Locked();}
std::int64_t Performance_Counter::Reset_Origin() {
    std::lock_guard guard(Lock);
    if(!State.Ready) {
        const auto frequency=Frequency(Source);
        // Cold recursive reset sampled once in the inner call, then once in
        // the outer call. Commit only the latter, preserving both OS reads.
        Source.Sample(Source.Context);
        const auto origin=Source.Sample(Source.Context);
        State={true,frequency,frequency/1000,origin};
    }else State.Origin=Source.Sample(Source.Context);
    return State.Origin;
}
std::int64_t Performance_Counter::Elapsed_Milliseconds() {
    std::lock_guard guard(Lock);if(!State.Ready)Initialize_Locked();
    const auto now=Source.Sample(Source.Context);
    // Real Windows QPC frequencies support this integer divisor. An injected
    // sub-kHz frequency must fail explicitly rather than divide by zero.
    if(!State.Millisecond_Divisor)throw std::domain_error("Performance counter frequency below one kilohertz");
    return Difference(now,State.Origin)/State.Millisecond_Divisor;
}
double Performance_Counter::Elapsed_Seconds() {
    std::lock_guard guard(Lock);if(!State.Ready)Initialize_Locked();
    return static_cast<double>(Difference(Source.Sample(Source.Context),State.Origin))/static_cast<double>(State.Frequency);
}
std::uint32_t Performance_Counter::Low() {
    std::lock_guard guard(Lock);if(!State.Ready)Initialize_Locked();
    return static_cast<std::uint32_t>(Source.Sample(Source.Context));
}
double Performance_Counter::Frequency_Over_Billion() {
    std::lock_guard guard(Lock);if(!State.Ready)Initialize_Locked();
    return static_cast<double>(State.Frequency)/1000000000.0;
}
Performance_Counter& Counter(){static Performance_Counter value;return value;}
std::int64_t Counter_Initialize(){return Counter().Initialize();}
std::int64_t Counter_Reset(){return Counter().Reset_Origin();}
std::int64_t Counter_Milliseconds(){return Counter().Elapsed_Milliseconds();}
double Counter_Seconds(){return Counter().Elapsed_Seconds();}
std::uint32_t Counter_Low(){return Counter().Low();}
double Counter_Frequency_Over_Billion(){return Counter().Frequency_Over_Billion();}
}
namespace leaf {
std::int64_t Init_Perf_Counter_Globals(){return engine::timing::Counter_Initialize();}
std::uint32_t Query_Perf_Counter_Low(){return engine::timing::Counter_Low();}
}
REIMPL_REPLACE(0x140222e20,leaf::Init_Perf_Counter_Globals);
REIMPL_REPLACE(0x140222e90,engine::timing::Counter_Milliseconds);
REIMPL_REPLACE(0x140222ed0,engine::timing::Counter_Reset);
REIMPL_REPLACE(0x140222f50,engine::timing::Counter_Seconds);
REIMPL_REPLACE(0x140222fa0,leaf::Query_Perf_Counter_Low);
REIMPL_REPLACE(0x140222fd0,engine::timing::Counter_Frequency_Over_Billion);
