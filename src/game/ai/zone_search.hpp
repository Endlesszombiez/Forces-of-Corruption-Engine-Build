#pragma once
#include <cstdint>
#include <vector>

namespace engine::ai {
using Zone_Edges=std::vector<std::vector<unsigned>>;

// A blocked source may escape through any of its neighbors. Keep the first
// largest component and breadth-first order, which decides filtered picks.
template<class Blocked>
std::vector<unsigned> Reachable_Zones(const Zone_Edges& edges,unsigned start,Blocked blocked) {
    std::vector<bool> visited(edges.size());
    std::vector<unsigned> best;
    auto visit=[&](unsigned seed) {
        if(visited[seed])return;
        visited[seed]=true;
        if(blocked(seed))return;
        std::vector<unsigned> queue{seed};
        for(std::size_t i=0;i<queue.size();++i) {
            for(unsigned adjacent:edges[queue[i]]) {
                if(visited[adjacent])continue;
                visited[adjacent]=true;
                if(!blocked(adjacent))queue.push_back(adjacent);
            }
        }
        if(queue.size()>best.size())best.swap(queue);
    };
    visit(start);
    if(best.empty())for(unsigned neighbor:edges[start])visit(neighbor);
    return best;
}
inline bool Zone_Cache_Due(std::uint32_t frame,std::uint32_t previous,std::uint32_t rate) {
    return previous==0xffffffffu||frame-previous>10u*rate;
}
}
