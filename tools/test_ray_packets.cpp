#include "game/render/ray_packets.hpp"
#include <array>
#include <cmath>
#include <cstdio>
#include <random>
#include <vector>

using namespace engine::graphics;
struct Entry { float Bounds[6]; };

int main() {
    rays::Index<2,128> index;
    index.verify=true;
    std::mt19937 random(729);
    auto coord=[&] { return (int(random()%200001)-100000)*.125f; };
    auto bits=[&] { return std::bit_cast<float>(std::uint32_t(random())); };
    Entry rows[3][132]{};
    Entry* keys[3][132]{};
    unsigned counts[3]{};
    unsigned long long tested=0;
    for (unsigned step=0;step<100000;++step) {
        unsigned which=random()%3;
        auto* entries=keys[which];
        auto& count=counts[which];
        auto* node=rows[which];
        if (!count || step%13==0) {
            index.Invalidate(node);
            count=1+random()%132;
            for (unsigned i=0;i<count;++i) {
                entries[i]=node+i;
                for (unsigned j=0;j<6;++j)
                    entries[i]->Bounds[j]=step%7 ? (j<3 ? coord() : std::abs(coord())*.25f) : bits();
            }
        } else if (step%5==0) {
            index.Invalidate(node);
            std::swap(entries[random()%count],entries[count-1]);
        } else {
            const unsigned i=random()%count;
            entries[i]->Bounds[random()%6]=coord();
            index.Move(node,i,entries[i]->Bounds);
        }
        if (!(step%97)) index.Clear();
        float segment[9]{};
        for (unsigned i=0;i<3;++i) {
            segment[i]=step%11 ? coord() : bits();
            segment[6+i]=step%11 ? coord() : bits();
        }
        if (!(step%3)) segment[6+(step/3)%3]=0;
        if (!(step%17)) {
            auto* b=entries[0]->Bounds;
            for (unsigned i=0;i<3;++i) {
                segment[i]=b[i]-b[i+3]-4;
                segment[6+i]=(step%2 ? 4.f : 8.f);
            }
        }
        Segment_Box_Test test(segment);
        rays::Ray ray(segment);
        std::vector<Entry*> actual,expected;
        index.Visit(node,entries,count,ray,test,[&](Entry* e){actual.push_back(e);});
        for (unsigned i=0;i<count;++i)
            if (test.Intersects(entries[i]->Bounds)) expected.push_back(entries[i]);
        if (expected!=actual) return 1;
        tested+=count;
    }
    const auto& s=index.stats;
    std::printf("Matched %llu boxes, %u packed, %u hits, %u reuses, %u updates\n",
        tested,s.verified,s.accepted,s.reused,s.moved);
    return !s.moved || !s.reused || !s.accepted || s.verified!=s.packed;
}
