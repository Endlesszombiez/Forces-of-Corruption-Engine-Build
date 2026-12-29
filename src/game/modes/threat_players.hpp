#pragma once
#include <cstdint>

namespace engine::modes {
// One record's influence rectangle is published or removed synchronously.
// Player relationships are fixed during that traversal. Retain the matching
// indices in player order, without retaining any pointers into the registry.
class Threat_Players {
    static constexpr int capacity = 64;
    int matches[capacity];
    int size = -1, previous = -1;
public:
    template<class Related, class Apply>
    void Visit(int count, bool stable, Related related, Apply apply) {
        if (!stable || count > capacity) {
            size = -1;
            for (int i = 0; i < count; ++i) if (related(i)) apply(i);
        } else if (size < 0 || previous != count) {
            previous = count;
            size = 0;
            for (int i = 0; i < count; ++i) {
                if (!related(i)) continue;
                matches[size++] = i;
                apply(i);
            }
        } else {
            for (int j = 0; j < size; ++j) apply(matches[j]);
        }
    }
};
}
