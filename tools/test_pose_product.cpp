#include "game/anim/pose_session.hpp"
#include <cassert>
#include <cstdio>
#include <limits>
#include <random>
#include <thread>
#include <stdexcept>
using namespace engine::animation;
struct Matrix { float Row[3][4]; };

int main() {
    std::mt19937 gen(4781);
    std::uniform_real_distribution<float> value(-2000,2000);
    Matrix p{},m{},actual{},expected{};
    for (unsigned trial=0;trial<500000;++trial) {
        for (auto* mat:{&m,&p})
            for (auto& row:mat->Row)
                for (float& v:row)
                    v=trial%5 ? value(gen) : (gen()%2 ? -0.f : 0.f);
        for (unsigned i=0;i<3;++i)
            for (unsigned j=0;j<4;++j) {
                auto r=p.Row[i];
                const float xy=r[0]*m.Row[0][j]+r[1]*m.Row[1][j];
                const float z=r[2]*m.Row[2][j];
                expected.Row[i][j]=xy+(j==3 ? z+r[3] : z);
            }
        assert(Packed_Product(p,m,actual));
        assert(!std::memcmp(&actual,&expected,sizeof actual));
    }
    m.Row[2][3]=std::numeric_limits<float>::infinity();
    assert(!Packed_Product(p,m,actual));
    m.Row[2][3]=std::numeric_limits<float>::quiet_NaN();
    assert(!Packed_Product(p,m,actual));
    using Lease=Sample_Lease<Matrix>;
    assert(!Lease(257).Get() && !Lease(0).Get());
    try {
        Lease outer(256);
        assert(outer.Get() && !Lease(1).Get());
        std::thread worker([&] {
            Lease own(2);
            assert(own.Get() && own.Get()!=outer.Get());
        });
        worker.join();
        throw std::runtime_error("sampling failed");
    } catch (const std::runtime_error&) {}
    assert(Lease(1).Get());
    for (bool verify:{true,false}) {
        Pose_Session session(true,verify);
        session.Tick(1);
        float sample[24]{};
        int calls=0;
        auto fill=[&] { ++calls; sample[23]=4; };
        session.Sample_Local(&p,1,2,sample,fill);
        sample[23]=0;
        session.Sample_Local(&p,1,2,sample,fill);
        assert(sample[23]==4 && calls==(verify ? 2 : 1));
        if (verify) {
            bool rejected=false;
            try { session.Sample_Local(&p,1,2,sample,[&]{ sample[23]=5; }); }
            catch (const std::runtime_error&) { rejected=true; }
            assert(rejected);
        }
        calls=0;
        Pose_Session::Invalidate();
        session.Sample_Local(&p,1,2,sample,fill);
        session.Sample_Local(&p,2,2,sample,fill);
        session.Tick(2);
        session.Sample_Local(&p,2,2,sample,fill);
        assert(calls==3);
    }
    std::puts("6,000,000 pose components, nonfinite rejection and reentrant scratch passed");
}
