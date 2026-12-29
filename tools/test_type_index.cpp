#include "game/simulation/type_index.hpp"
#include <cassert>
#include <array>
#include <vector>
#include <random>
#include <cstdio>
int main() {
    using Index=engine::simulation::Type_Index<256,4>;
    Index index;
    std::mt19937 rng(818);
    int a,b,objects[200],types[32];
    Index::Handle previous{};
    unsigned matches=0;
    for (unsigned phase=0;phase<5000;++phase) {
        auto* list=phase%2 ? &a : &b;
        std::array<std::vector<void*>,32> reference;
        assert(index.Start(list));
        assert(!index.Resolve(previous));
        unsigned n=rng()%257;
        for (unsigned j=0;j<n;++j) {
            unsigned kind=rng()%32;
            auto* p=objects+rng()%200;
            assert(index.Append(p,types+kind));
            reference[kind].push_back(p);
        }
        index.Publish();
        assert(!index.Resolve(previous));
        for (unsigned k=0;k<32;++k) {
            std::vector<void*> result;
            assert(index.Select(list,types+k,[&](auto id){
                previous=id;
                result.push_back(index.Resolve(id));
                ++matches;
            }));
            assert(result==reference[k]);
        }
        index.Invalidate(list);
        assert(!index.Resolve(previous) && !index.Valid(list));
    }
    assert(index.Start(&a));
    for (unsigned j=0;j<256;++j) assert(index.Append(&b,types));
    assert(!index.Append(&b,types));
    index.Publish();
    assert(!index.Valid(&a));
    assert(index.Start(&a) && index.Append(&b,types));
    index.Publish();
    assert(!index.Select(&a,types,[&](auto handle) {
        assert(index.Resolve(handle)==&b);
        index.Invalidate(&a);
        assert(!index.Resolve(handle));
    }));
    using namespace engine::simulation;
    auto work=std::make_unique<Registry_Work>();
    {
        Registry_Phase phase(work.get(),1);
        auto& registry=work->index;
        assert(registry.Start(&a));
        registry.Publish();
        Membership_Changed(&b);
        assert(registry.Valid(&a));
        Object_Type_Changed();
        assert(!registry.Valid(&a));
        assert(registry.Start(&a));
        registry.Publish();
        { Registry_Phase nested(nullptr,2); }
        assert(!registry.Valid(&a));
        assert(registry.Start(&a));
        registry.Publish();
    }
    assert(!current_registry && !work->index.Valid(&a));
    std::printf("%u ordered matches including collisions, invalidation and overflow passed\n",matches);
}
