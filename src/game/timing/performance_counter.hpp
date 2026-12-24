#pragma once
#include <cstdint>
#include <mutex>
namespace engine::timing {
struct Counter_Source {
    void* Context;
    std::int64_t (*Frequency)(void*);
    std::int64_t (*Sample)(void*);
};
Counter_Source Windows_Counter_Source() noexcept;
struct Counter_Snapshot {
    bool Ready=false;
    std::int64_t Frequency=0, Millisecond_Divisor=0, Origin=0;
};
// Independent of both the application pause/delta timer and WinMM epoch.
// Queries are serialized; failed providers never publish partial initialization.
class Performance_Counter {
public:
    explicit Performance_Counter(Counter_Source source=Windows_Counter_Source());
    Counter_Snapshot Snapshot() const;
    std::int64_t Initialize();
    std::int64_t Reset_Origin();
    std::int64_t Elapsed_Milliseconds();
    double Elapsed_Seconds();
    std::uint32_t Low();
    double Frequency_Over_Billion();
private:
    std::int64_t Initialize_Locked();
    Counter_Source Source;
    Counter_Snapshot State;
    mutable std::recursive_mutex Lock;
};
Performance_Counter& Counter();
std::int64_t Counter_Initialize();
std::int64_t Counter_Reset();
std::int64_t Counter_Milliseconds();
double Counter_Seconds();
std::uint32_t Counter_Low();
double Counter_Frequency_Over_Billion();
}
