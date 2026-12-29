#include "game/ai/literal_cache.hpp"
#include "game/ai/literal_index.hpp"
#include <cassert>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>

using namespace engine::ai::perception_detail;
struct Node {
    Node *Left, *Parent, *Right;
    bool Nil;
    unsigned Key;
    unsigned Index;
};

int main() {
    using Index=engine::ai::Literal_Index;
    Index::Session session(true);
    auto* index=Index::Current();
    assert(index);
    double value=0;
    index->Remember(16,32,1.5);
    assert(index->Find(16,32,value) && value==1.5);
    assert(!index->Find(32,16,value));
    {
        Index::Write mutation(reinterpret_cast<void*>(32));
        assert(!index->Find(16,32,value));
        { Index::Write inner(nullptr); }
        index->Remember(16,32,2.5);
    }
    assert(!index->Find(16,32,value));
    index->Remember(16,32,3.5);
    Index::Retire(reinterpret_cast<void*>(32));
    assert(!index->Find(16,32,value));
    index->Remember(16,32,4.5);
    { Index::Session disabled(false); assert(!Index::Current()); }
    assert(Index::Current()==index && !index->Find(16,32,value));
    for (unsigned i=1;i<=200000;++i) {
        index->Remember(i*16,64,double(i));
        assert(index->Find(i*16,64,value) && value==i);
    }
    for (unsigned i=1;i<=200000;++i)
        if (index->Find(i*16,64,value)) assert(value==i);
    Index::Retire_Programs();
    for (unsigned i=1;i<=200000;++i) assert(!index->Find(i*16,64,value));
    std::mt19937 rng(5761);
    unsigned probes=0;
    Node head{};
    head.Nil=true;
    for (unsigned count=0;count<=512;++count) {
        std::vector<Node> data(count);
        std::vector<Node*> order;
        head.Parent=&head;
        for (unsigned i=0;i<count;++i) {
            Node* parent=&head;
            auto** link=&head.Parent;
            unsigned key=rng()%17;
            while (!(*link)->Nil) {
                parent=*link;
                link=key<parent->Key ? &parent->Left : &parent->Right;
            }
            data[i]={&head,parent,&head,false,key,i};
            *link=&data[i];
            order.push_back(*link);
        }
        std::stable_sort(order.begin(),order.end(),[](auto* a,auto* b){return a->Key<b->Key;});
        for (unsigned trial=0;trial<512;++trial) {
            const unsigned key=rng()%19;
            const unsigned marker=rng()%(count+1);
            const unsigned stop=rng()%(count+1);
            const auto compare=[&](const Node& n) {
                if (n.Index==stop) return Match::Fallback;
                return n.Index%37==marker%37 ? Match::Exact : Match::Different;
            };
            const Node* expected=nullptr;
            for (auto* item:order) {
                if (item->Key!=key) continue;
                if (compare(*item)==Match::Fallback) break;
                if (compare(*item)==Match::Exact) { expected=item; break; }
            }
            if (Find_Literal(&head,key,compare)!=expected) return EXIT_FAILURE;
            ++probes;
        }
    }
    std::printf("Passed %u ordered cache probes\n",probes);
}
