#pragma once
#include <array>
#include <cstdint>
#include <memory>
#include <new>

namespace engine::ai {
inline constexpr unsigned Max_Travel_Nodes = 350;
// One rebuild only. The original filter marks BOTH endpoints of each
// nonnegative directed pair. An isolated planet never enters the matrix.
class Travel_Pairs {
    std::unique_ptr<double[]> costs;
    unsigned width=0;
    std::array<unsigned,Max_Travel_Nodes> indices;
public:
    template<class T, class Distance>
    bool Capture(T* const* objects,unsigned n,Distance distance) {
        size=width=0;
        if (!n || n>Max_Travel_Nodes) return false;
        costs.reset(new(std::nothrow) double[n*n]);
        if (!costs) return false;
        width=n;
        bool included[Max_Travel_Nodes]{};
        for (unsigned i=0; i<n; ++i) {
            for (unsigned j=0; j<n; ++j) {
                const bool same=objects[i]==objects[j];
                const double cost=same ? 0.0 : distance(objects[i],objects[j]);
                costs[i*n+j]=cost;
                if (!same && cost>=0.0) included[i]=included[j]=true;
            }
        }
        for (unsigned i=0; i<n; ++i) if (included[i]) indices[size++]=i;
        return true;
    }
    unsigned size=0;
    unsigned Index(unsigned i) const noexcept { return indices[i]; }
    double Cost(unsigned i,unsigned j) const noexcept { return costs[indices[i]*width+indices[j]]; }
};
}
