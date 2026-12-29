#include "game/render/particle_slots.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <random>
#include <thread>
#include <vector>

using namespace engine::graphics::particle_slots;
Mode engine::graphics::particle_slots::Setting() noexcept { return Mode::Verify; }

int main() {
    std::array<float,2049> ages;
    auto* key = ages.data();
    std::mt19937 random(439);
    unsigned trials=0;
    for (unsigned count : {1,63,64,65,97,127,128,129,255,459,1024,2047,2048,2049}) {
        Index::Reset(key,count);
        if (count<64 || count>2048) {
            assert(!Index(key,count));
            continue;
        }
        std::fill_n(key,count,-1.f);
        for (unsigned trial=0;trial<500;++trial) {
            if (trial==250) {
                Index::Reset(key,count);
                std::fill_n(key,count,-1.f);
            }
            Index index(key,count);
            assert(index && !Index(key,count+1));
            for (int k=0;k<17;++k) {
                unsigned j=random()%count;
                bool on=(random()%4)==0;
                ages[j]=on?0.f:-1.f;
                Index::Mark(key,j,on);
            }
            std::vector<unsigned> actual, expected;
            for (unsigned i=0;i<count;++i) {
                i=index.Next<false>(i,count,[&](unsigned j){return ages[j];});
                if (i==count) break;
                actual.push_back(i);
                if (i+1<count && random()%9==1) {
                    ages[i+1]=0;
                    Index::Mark(key,i+1,true);
                }
            }
            for (unsigned i=0;i<count;++i) if (ages[i]>=0) expected.push_back(i);
            assert(actual==expected);
            actual.clear();
            for (unsigned i=0;i<count;++i) {
                i=index.Next<true>(i,count,[&](unsigned j){return ages[j];});
                if (i<count) actual.push_back(i);
            }
            assert(actual==expected);
            ++trials;
        }
        Index::Forget(key);
        assert(!Index(key,count));
    }
    // Different owners mapping to the same entry cannot overwrite each other.
    auto* first=reinterpret_cast<void*>(0x10000);
    auto* other=reinterpret_cast<void*>(0x90010);
    Index::Reset(first,128);
    Index::Mark(first,67,true);
    std::thread competing([&]{
        Index::Reset(other,128);
        assert(!Index(other,128));
        Index::Mark(other,2,true);
        Index::Forget(other);
    });
    competing.join();
    assert(Index(first,128).Next<true>(0,128,[](unsigned){return -1.f;})==67);
    Index::Forget(first);
    Index::Reset(other,128);
    assert(Index(other,128));
    Index::Forget(other);
    std::printf("Matched %u ordered update and draw trials\n",trials);
}
