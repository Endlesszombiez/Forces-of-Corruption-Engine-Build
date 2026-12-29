#include "game/modes/threat_terms.hpp"
#include <cassert>
#include <bit>
#include <random>
#include <array>
#include <cstdio>

int main() {
    using namespace engine::modes;
    Threat_Terms<16> terms;
    std::mt19937 rng(716);
    std::array<float,32> values{};
    std::uint64_t hits=0;
    for (unsigned q=0;q<10000;++q) {
        const auto stamp=terms.Next();
        for (auto& v:values) v=float(int(rng()%100000)-50000)/7.f;
        float sum=0,reference=0;
        for (unsigned i=0;i<256;++i) {
            float& v=values[rng()%values.size()];
            auto compute=[&]{ return v*.74f; };
            sum+=terms.Read(stamp,&v,compute,q%2!=0,hits);
            reference+=compute();
            if (i==128) {
                auto nested=terms.Next();
                assert(terms.Read(nested,&v,[]{return 8.f;},false,hits)==8.f);
            }
        }
        assert(std::bit_cast<unsigned>(sum)==std::bit_cast<unsigned>(reference));
    }
    assert(hits>0);
    auto stamp=terms.Next();
    terms.Read(stamp,&values,[]{return -0.f;},false,hits);
    assert(std::bit_cast<unsigned>(terms.Read(stamp,&values,[]{return 0.f;},false,hits))==0x80000000u);
    assert(!Threat_Profile::active);
    {
        Threat_Profile work(Threat_Profile::Run,1);
        Threat_Traversal outer;
        assert(outer.Term(&values,[]{return 2.f;})==2.f);
        {
            Threat_Profile nested(Threat_Profile::Run,1);
            Threat_Traversal inner;
            assert(inner.Term(&values,[]{return 5.f;})==5.f);
        }
        assert(outer.Term(&values,[]{return 2.f;})==2.f);
    }
    assert(!Threat_Profile::active);
    std::printf("%llu hits, ordered sums, signed zero, nested traversal and reuse passed\n",hits);
}
