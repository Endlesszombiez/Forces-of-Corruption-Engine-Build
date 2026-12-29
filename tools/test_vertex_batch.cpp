// Standalone x64 differential test. Link the vertex registry, declarations,
// vertex_formats, mesh_vertices and foundation/memory, with /O2 /Ob1.
#include "game/render/vertex_batch.hpp"
#include "core/hook.hpp"
#include <chrono>
#include <cstdio>
#include <random>
#include <vector>

namespace reimpl { Registrar::Registrar(Replacement&) noexcept {} }

int main() {
    if (FAILED(model::Initialize_Vertex_Types())) return 1;
    std::mt19937 rng(10923);
    const unsigned original = _mm_getcsr();
    unsigned cases = 0;
    std::uint64_t checked = 0, pool = 0;
    using Clock = std::chrono::steady_clock;
    std::chrono::nanoseconds elapsed[5]{};
    for (unsigned mode : {0u, 0x8040u}) {
        _mm_setcsr((original & ~0x8040u) | mode);
        for (int format=0; format<15; ++format) {
            const auto* type=model::Get_Vertex_Type(format);
            if (!type) return 2;
            for (unsigned size : {128u,144u}) {
                for (unsigned n : {1u,255u,256u,1025u,2048u,4057u,8192u}) {
                    const auto stride = type->Methods->Size(type) + (n % 4);
                    std::vector<std::uint8_t> input(n*size), expected(n*stride+16,0xcd);
                    for (auto& byte : input) byte = std::uint8_t(rng());
                    for (unsigned i=0; i<n; ++i) {
                        auto* src=input.data()+i*size;
                        std::uint8_t general[144]{};
                        if (size==128) model::upgrade_legacy_vertex(general,src);
                        else std::memcpy(general,src,144);
                        type->Methods->Pack(type,expected.data()+i*stride,general);
                    }
                    for (unsigned workers : {0u,1u,2u,4u}) {
                        std::vector<std::uint8_t> actual(expected.size(),0xcd);
                        engine::graphics::Vertex_Batch block{*type,input.data(),actual.data(),size,stride};
                        const auto begin=Clock::now();
                        const auto offloaded=engine::jobs::Ranges(block,n,1024).Join(workers);
                        if (n==8192) elapsed[workers]+=Clock::now()-begin;
                        if ((!workers && offloaded) || offloaded>n || actual!=expected) {
                            std::fprintf(stderr,"format=%d size=%u count=%u workers=%u\n",format,size,n,workers);
                            return 3;
                        }
                        ++cases;
                        checked+=n;
                        pool+=offloaded;
                    }
                }
            }
        }
    }
    _mm_setcsr(original);
    model::Clear_Vertex_Types();
    std::printf("%u cases, %llu vertices, %llu on workers\n",cases,checked,pool);
    for (unsigned i : {0u,1u,2u,4u})
        std::printf("%u workers, 60 large chunks in %.3f ms\n",i,elapsed[i].count()/1.e6);
}
