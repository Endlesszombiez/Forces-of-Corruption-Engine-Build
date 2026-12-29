#include "game/modes/threat_cells.hpp"
#include <cassert>
#include <vector>

using Cells = engine::modes::Threat_Cells;
struct Item { int* Owner; int id; };
struct Link { Link* Next; ::Item* Item; };
struct List { Link Sentinel; };

int main() {
    int owners[]{0,1,2,3};
    Item items[]{{owners,1},{owners,2},{owners+1,3},{owners+1,4},{owners+2,5},{owners,6}};
    List list{};
    Link nodes[6];
    auto build = [&] {
        list.Sentinel.Next = nodes;
        for (unsigned i=0; i<6; ++i) nodes[i] = {i==5 ? &list.Sentinel : nodes+i+1, items+i};
    };
    build();
    int excluded=1;
    std::vector<int> seen;
    auto visit = [&] {
        seen.clear();
        return Cells::Visit(&list, [&](void* p) {
            auto* owner = static_cast<int*>(p);
            return *owner != excluded ? owner : nullptr;
        }, [&](void* item, int& owner) {
            assert(static_cast<Item*>(item)->Owner == &owner);
            seen.push_back(static_cast<Item*>(item)->id);
        });
    };
    assert(!visit());
    {
        Cells scope(Cells::Mode::Verify);
        assert(visit() && seen==std::vector<int>({1,2,5,6}));
        excluded = 0;
        assert(visit() && seen==std::vector<int>({3,4,5}));
        Cells::Invalidate(&list);
        nodes[1].Next = nodes+3;
        assert(visit() && seen==std::vector<int>({4,5}));
        {
            Cells nested(Cells::Mode::Run);
            build();
            assert(visit() && seen==std::vector<int>({3,4,5}));
        }
        assert(visit() && seen==std::vector<int>({3,4,5}));
    }
    assert(!visit());
    {
        Cells scope(Cells::Mode::Run);
        for (int i=0; i<16384; ++i) {
            Cells::Invalidate(&list);
            assert(visit());
        }
        Cells::Invalidate(&list);
        assert(!visit() && seen.empty());
    }
    Cells reset(Cells::Mode::Run);
    assert(visit() && seen==std::vector<int>({3,4,5}));
}
