#include "game/net/network_statistics.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstdlib>
#include <memory>
#include <stdexcept>
namespace net {
NetworkStatisticsRecord* NetworkStatistics::Find_Unlocked(const void* key,bool create) {
    if(!key) return nullptr;
    std::uint64_t address;std::memcpy(&address,key,8);
    for(int i=0;i<Records.Count();++i) if(Records[i].Address==address) return &Records[i];
    if(!create) return nullptr;
    NetworkStatisticsRecord record{};record.Address=address;Records.Append(record);return &Records[Records.Count()-1];
}
void NetworkStatistics::Add(const void* key,unsigned counter,std::uint32_t amount) {
    if(counter!=1 && counter!=2) throw std::out_of_range("Invalid network byte counter");
    std::lock_guard guard(Lock);if(auto* record=Find_Unlocked(key,true)) record->Counters[counter]+=amount+28U;
}
std::int32_t NetworkStatistics::Field(const void* key,unsigned counter) {
    if(counter>=7) throw std::out_of_range("Invalid network statistics counter");
    std::lock_guard guard(Lock);const auto* record=Find_Unlocked(key,false);return record?std::bit_cast<std::int32_t>(record->Counters[counter]):0;
}
std::int32_t NetworkStatistics::Sum(unsigned counter) {
    if(counter>=7) throw std::out_of_range("Invalid network statistics counter");
    std::lock_guard guard(Lock);std::uint32_t sum=0;for(int i=0;i<Records.Count();++i) sum+=Records[i].Counters[counter];return std::bit_cast<std::int32_t>(sum);
}
std::optional<NetworkStatisticsRecord> NetworkStatistics::Snapshot(const void* key) {
    std::lock_guard guard(Lock);const auto* record=Find_Unlocked(key,false);return record?std::optional(*record):std::nullopt;
}
std::size_t NetworkStatistics::Count() { std::lock_guard guard(Lock);return Records.Count(); }
void NetworkStatistics::Set_Interval(std::uint32_t interval) { std::lock_guard guard(Lock);Interval=interval; }
void NetworkStatistics::Clear() { std::lock_guard guard(Lock);Records.Clear(); }
NetworkStatisticsRecord* NetworkStatistics::Find_Borrowed(const void* key,bool create) { std::lock_guard guard(Lock);return Find_Unlocked(key,create); }
void NetworkStatistics::Update(std::uint32_t now) {
    std::lock_guard guard(Lock);
    if(!Interval || now<=Interval+Previous) return;
    const auto elapsed=now-Previous;
    // The recovered rate formula divides by elapsed/10. Defer an interval
    // shorter than10ms (including wrap anomalies) instead of dividing by zero.
    if(elapsed/10==0) return;
    Previous=now;
    for(int i=0;i<Records.Count();++i) {
        auto& r=Records[i];
        for(unsigned index:{1U,2U}) {
            const auto bytes=r.Counters[index];r.Counters[index]=0;
            const auto rate=((bytes*100U)/(elapsed/10))*8U;r.Counters[index+2]=rate;
            if(std::bit_cast<std::int32_t>(r.Counters[index+4])<std::bit_cast<std::int32_t>(rate)) r.Counters[index+4]=rate;
        }
        if(r.Counters[3] || r.Counters[4]) r.Counters[0]=now;
    }
    for(int i=Records.Count()-1;i>=0;--i) if(now-Records[i].Counters[0]>30000U) {
        const auto count=Records.Count()-i-1;
        if(count) std::memmove(Records.Vector+i,Records.Vector+i+1,static_cast<std::size_t>(count)*sizeof(NetworkStatisticsRecord));
        --Records.ActiveCount;
    }
}
namespace {
struct Holder { std::mutex Lock;std::unique_ptr<NetworkStatistics> Value; };
Holder& Primary() { static Holder holder;return holder; }
void Clear_Primary() { auto& holder=Primary();std::lock_guard guard(holder.Lock);if(holder.Value) holder.Value->Clear(); }
}
NetworkStatistics& Primary_Network_Statistics() {
    auto& holder=Primary();std::lock_guard guard(holder.Lock);if(!holder.Value) holder.Value=std::make_unique<NetworkStatistics>();return *holder.Value;
}
void Shutdown_Network_Statistics() { auto& holder=Primary();std::lock_guard guard(holder.Lock);holder.Value.reset(); }
int Register_Statistics_Clear() { (void)Primary_Network_Statistics();return std::atexit(Clear_Primary); }
int Initialize_Statistics_Lock() { (void)Primary_Network_Statistics();return std::atexit(Shutdown_Network_Statistics); }
void Destroy_Statistics_Vector() { Clear_Primary(); }
std::int32_t Incoming_Rate(const void* key) { return Primary_Network_Statistics().Field(key,3); }
std::int32_t Outgoing_Rate(const void* key) { return Primary_Network_Statistics().Field(key,4); }
std::int32_t Peak_Incoming(const void* key) { return Primary_Network_Statistics().Field(key,5); }
std::int32_t Peak_Outgoing(const void* key) { return Primary_Network_Statistics().Field(key,6); }
}
namespace leaf {
void* Find_Or_Create_Network_Statistics_CU(const void* key,std::uint8_t create) { return net::Primary_Network_Statistics().Find_Borrowed(key,create!=0); }
void Update_Bandwidth_Rates_SS(std::uint32_t now) { net::Primary_Network_Statistics().Update(now); }
void Destroy_Second_Critical_Section_ADA() { net::Shutdown_Network_Statistics(); }
}
namespace leaf_fo {
void Add_To_Statistics_Counter_1(std::uintptr_t,const void* key,std::int32_t bytes) { net::Primary_Network_Statistics().Add(key,1,static_cast<std::uint32_t>(bytes)); }
void Add_To_Statistics_Counter_2_Locked(std::uintptr_t,const void* key,std::int32_t bytes) { net::Primary_Network_Statistics().Add(key,2,static_cast<std::uint32_t>(bytes)); }
std::int32_t Sum_Statistics_Counter_4() { return net::Primary_Network_Statistics().Sum(4); }
std::int32_t Sum_Statistics_Counter_3() { return net::Primary_Network_Statistics().Sum(3); }
}
REIMPL_REPLACE(0x14021e910,leaf::Find_Or_Create_Network_Statistics_CU);
REIMPL_REPLACE(0x14021e7b0,leaf::Update_Bandwidth_Rates_SS);
REIMPL_REPLACE(0x14021e3b0,leaf_fo::Add_To_Statistics_Counter_1);
REIMPL_REPLACE(0x14021e3e0,leaf_fo::Add_To_Statistics_Counter_2_Locked);
REIMPL_REPLACE(0x14021e730,leaf_fo::Sum_Statistics_Counter_4);
REIMPL_REPLACE(0x14021e770,leaf_fo::Sum_Statistics_Counter_3);
REIMPL_REPLACE(0x14021e430,net::Incoming_Rate);
REIMPL_REPLACE(0x14021e4f0,net::Outgoing_Rate);
REIMPL_REPLACE(0x14021e5b0,net::Peak_Incoming);
REIMPL_REPLACE(0x14021e670,net::Peak_Outgoing);
REIMPL_REPLACE(0x140014e50,net::Register_Statistics_Clear);
REIMPL_REPLACE(0x140014e60,net::Initialize_Statistics_Lock);
REIMPL_REPLACE(0x1407ed8f0,net::Destroy_Statistics_Vector);
REIMPL_REPLACE(0x1407ed960,leaf::Destroy_Second_Critical_Section_ADA);
