#pragma once
#include "game/ai/travel_pairs.hpp"
#include <array>
#include <cstdint>
#include <windows.h>

namespace engine::ai {
namespace travel_detail {
struct Walk_Rows {
    const std::uint32_t* hops;
    unsigned count, begin, end;
    bool symmetric;

    void Walk(std::uint32_t* totals) const noexcept {
        for (unsigned i=begin; i<end; ++i) {
            for (unsigned j=symmetric ? i+1 : 0; j<count; ++j) {
                if (i==j) continue;
                auto next=hops[j*count+i];
                if (next==UINT32_MAX) continue;
                while (next!=i) {
                    ++totals[next];
                    next=hops[next*count+i];
                }
            }
        }
    }
};
struct alignas(64) Range : Walk_Rows {
    std::array<std::uint32_t,Max_Travel_Nodes> usage;
};
inline void CALLBACK Walk_Range(PTP_CALLBACK_INSTANCE,void* context,PTP_WORK) noexcept {
    auto& range=*static_cast<Range*>(context);
    range.Walk(range.usage.data());
}
}

// The caller owns both matrices until every submitted range has joined.
// No allocation, object access, floating point or random draws on workers.
inline void Count_Travel_Usage(const std::uint32_t* hops,unsigned count,bool symmetric,
                               std::uint32_t* totals,unsigned workers=2) noexcept {
    using namespace travel_detail;
    if (count<256 || count>Max_Travel_Nodes || workers>4 || !workers) {
        Walk_Rows{hops,count,0,count,symmetric}.Walk(totals);
        return;
    }
    Range ranges[4]{};
    PTP_WORK work[4]{};
    unsigned begin=0;
    for (unsigned i=0; i<workers; ++i) {
        auto& r=ranges[i];
        r.hops=hops;
        r.count=count;
        r.symmetric=symmetric;
        r.begin=begin;
        begin=r.end=count*(i+1)/(workers+1);
        work[i]=CreateThreadpoolWork(Walk_Range,&r,nullptr);
        if (work[i]) SubmitThreadpoolWork(work[i]);
        else r.Walk(r.usage.data());
    }
    Walk_Rows{hops,count,begin,count,symmetric}.Walk(totals);
    for (unsigned i=0; i<workers; ++i) {
        if (work[i]) {
            WaitForThreadpoolWorkCallbacks(work[i],FALSE);
            CloseThreadpoolWork(work[i]);
        }
        for (unsigned j=0; j<count; ++j) totals[j]+=ranges[i].usage[j];
    }
}
}
