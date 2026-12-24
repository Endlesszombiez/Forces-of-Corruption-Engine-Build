#pragma once
#include <Windows.h>
#include <cstdint>
#include <cstddef>
namespace net {
class RateBudget {
public:
    std::uint32_t Used=0,Limit=0,Last=0,Rate=0;
    CRITICAL_SECTION Lock;
    RateBudget();
    ~RateBudget();
    RateBudget(const RateBudget&)=delete;
    bool Reserve(std::uint32_t bytes,bool force);
    std::uint32_t Update(std::uint32_t now);
    void Configure(std::uint32_t limit,std::uint32_t rate);
};
static_assert(sizeof(RateBudget)==0x38 && offsetof(RateBudget,Lock)==0x10);
RateBudget* Primary_Rate_Budget();
void Shutdown_Rate_Budget();
}
