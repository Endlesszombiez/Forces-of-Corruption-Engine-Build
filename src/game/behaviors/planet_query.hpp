#pragma once
#include <cstdint>

namespace engine::planets {
// Find_Closest_Filtered_Object_NT invokes a single-argument predicate synchronously.
// Keep its owner and optional prerequisite local to this thread and restore nested queries.
struct Query_Filter {
    std::int32_t Owner = -1;
    void* Prerequisite = nullptr;
};
inline thread_local Query_Filter Current_Filter;

class Scoped_Filter {
    Query_Filter Previous = Current_Filter;
public:
    explicit Scoped_Filter(std::int32_t owner, void* prerequisite = nullptr) {
        Current_Filter = {owner, prerequisite};
    }
    ~Scoped_Filter() { Current_Filter = Previous; }
    Scoped_Filter(const Scoped_Filter&) = delete;
    Scoped_Filter& operator=(const Scoped_Filter&) = delete;
};
}
