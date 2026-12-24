#pragma once
#include "game/foundation/owned_trivial_vector.hpp"
#include <mutex>
#include <optional>
namespace net {
struct NetworkStatisticsRecord {
    std::uint64_t Address=0;
    std::uint32_t Counters[7]{}; // last active, received bytes, sent bytes, rates, peaks
    std::uint32_t Reserved=0;
};
static_assert(sizeof(NetworkStatisticsRecord)==0x28);
class NetworkStatistics {
    std::mutex Lock;
    foundation::OwnedTrivialVector<NetworkStatisticsRecord> Records;
    std::uint32_t Interval=1000,Previous=0;
    NetworkStatisticsRecord* Find_Unlocked(const void* key,bool create);
public:
    void Add(const void* key,unsigned counter,std::uint32_t amount);
    std::int32_t Field(const void* key,unsigned counter);
    std::int32_t Sum(unsigned counter);
    std::optional<NetworkStatisticsRecord> Snapshot(const void* key);
    std::size_t Count();
    void Update(std::uint32_t now);
    void Clear();
    void Set_Interval(std::uint32_t interval);
    // Legacy entry ABI only: pointer is borrowed until growth, erase or clear;
    // caller must externally serialize all use after this function returns.
    NetworkStatisticsRecord* Find_Borrowed(const void* key,bool create);
};
NetworkStatistics& Primary_Network_Statistics();
void Shutdown_Network_Statistics();
}

namespace leaf_fo {
std::int32_t Sum_Statistics_Counter_4();  // 0x14021e730
std::int32_t Sum_Statistics_Counter_3();  // 0x14021e770
}
