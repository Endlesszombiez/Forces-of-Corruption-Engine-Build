// Standalone x64 regression and timing harness. See GALACTIC_PERFORMANCE_PLAN.md.
#include "game/ai/travel_paths.hpp"
#include "game/ai/travel_usage.hpp"
#include "game/ai/travel_weight_cache.hpp"
#include <algorithm>
#include <vector>
#include <chrono>
#include <cstdio>
#include <stdexcept>
using namespace engine::ai;
using Counts=std::vector<unsigned>;

void require(bool ok) {
    if (!ok) throw std::runtime_error("Travel regression");
}

void filter_test() {
    unsigned ids[]{0,1,2,3,4};
    unsigned* list[]{ids,ids+1,ids+2,ids+3,ids+4,ids+1};
    auto cost=[](unsigned* a,unsigned* b) {
        if (*a==*b || (*a==1 && *b==2)) return 0.0;
        if (*a==2 && *b==4) return 10000.25;
        return -1.0;
    };
    Travel_Pairs pairs;
    unsigned calls=0;
    require(pairs.Capture(list,6,[&](unsigned* a,unsigned* b) { ++calls; return cost(a,b); }));
    require(calls==28 && pairs.size==4);
    const unsigned expected[]{1,2,4,5};
    for (unsigned i=0; i<4; ++i) {
        require(pairs.Index(i)==expected[i]);
        for (unsigned j=0; j<4; ++j)
            require(pairs.Cost(i,j)==cost(list[expected[i]],list[expected[j]]));
    }
    require(!pairs.Capture(list,351,cost) && pairs.size==0);
    require(pairs.Capture(list,1,cost) && pairs.size==0);
    Travel_Weight_Cache cache;
    auto* entry=cache.Select(1,false,350);
    require(entry && entry!=cache.Select(1,true,350) && entry!=cache.Select(2,false,350));
    float position[]{0,1,2};
    cache.scratch.Begin(350,1,2);
    cache.scratch.Planet(3,5,position,true,1);
    cache.scratch.Connection(349);
    entry->inputs=cache.scratch;
    require(entry->Matches(cache.scratch));
    for (auto& word:cache.scratch.words) {
        word^=1;
        require(!entry->Matches(cache.scratch));
        word^=1;
        require(entry->Matches(cache.scratch));
    }
}

void sample(unsigned n,unsigned shape) {
    std::vector<double> input(n*n,-1);
    Counts initial(n*n,UINT32_MAX);
    for (unsigned i=0;i<n;++i) {
        input[i*n+i]=0;
        auto link=[&](unsigned j,double cost) {
            input[i*n+j]=cost;
            initial[i*n+j]=j;
        };
        if (shape==0) {
            for (unsigned g:{1u,7u,23u}) {
                const auto j=(i+g)%n;
                link(j,1+(i+3*g)%13);
                input[j*n+i]=input[i*n+j];
                initial[j*n+i]=i;
            }
        } else if (shape==1) {
            if (i) link(i-1,1);
            if (i+1<n) link(i+1,1);
        } else for (unsigned j=0;j<n;++j) {
            if (i==j) continue;
            if (shape==2 && (i==0 || j==0)) link(j,1);
            if (shape==3 && i/8==j/8 && i<j) link(j,j-i);
            if (shape==4) link(j,1);
        }
    }
    Travel_Path_Cache cache;
    auto costs=input;
    auto hops=initial;
    Relax_Travel_Paths(costs.data(),hops.data(),n);
    using Clock=std::chrono::steady_clock;
    std::vector<double> samples;
    for (int i=-2;i<11;++i) {
        auto a=input;
        auto b=initial;
        const auto start=Clock::now();
        cache.Resolve(a.data(),b.data(),n);
        const auto us=std::chrono::duration<double,std::micro>(Clock::now()-start).count();
        require(std::memcmp(a.data(),costs.data(),costs.size()*sizeof(double))==0 && b==hops);
        if (i>=0) samples.push_back(us);
    }
    std::sort(samples.begin(),samples.end());
    std::printf("nodes=%u shape=%u warm_us=%.1f",n,shape,samples[5]);
    for (bool symmetric:{false,true}) {
        Counts reference(n),actual(n);
        for (unsigned i=0;i<n;++i) for(unsigned j=0;j<n;++j) {
            if (i==j || (symmetric && i>j)) continue;
            auto next=hops[j*n+i];
            if (next==UINT32_MAX) continue;
            while (next!=i) { ++reference[next]; next=hops[next*n+i]; }
        }
        std::printf(" %s_us=",symmetric?"symmetric":"directed");
        for (auto workers:{0u,1u,2u,4u}) {
            samples.clear();
            for (int i=-2;i<11;++i) {
                std::fill(actual.begin(),actual.end(),0);
                const auto start=Clock::now();
                Count_Travel_Usage(hops.data(),n,symmetric,actual.data(),workers);
                const auto us=std::chrono::duration<double,std::micro>(Clock::now()-start).count();
                require(actual==reference);
                if (i>=0) samples.push_back(us);
            }
            std::sort(samples.begin(),samples.end());
            std::printf("%.1f,",samples[5]);
        }
    }
    std::puts("");
    // A hop-only change and a cost-only change must each invalidate a hit.
    if (shape==4) {
        initial[1]=UINT32_MAX;
        cache.Resolve(input.data(),initial.data(),n);
        require(initial[1]==UINT32_MAX);
        input[1]=0.25;
        cache.Resolve(input.data(),initial.data(),n);
        require(input[1]==0.25);
        input[1]=1;
        initial[1]=1;
        cache.Resolve(input.data(),initial.data(),n);
        require(input==costs && initial==hops);
    }
}

int main() {
    filter_test();
    for (unsigned n:{49u,50u,55u,128u,255u,256u,257u,275u,320u,321u,350u,351u}) {
        sample(n,0);
        if (n==256 || n==350) for (unsigned shape=1;shape<=4;++shape) sample(n,shape);
    }
    std::puts("PASS");
}
