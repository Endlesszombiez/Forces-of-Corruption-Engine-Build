#include "game/modes/threat_players.hpp"
#include <cstdio>
#include <vector>

int main() {
    unsigned cases = 0;
    for (int players : {0, 1, 7, 22, 63, 64, 65, 200}) {
        for (bool observer : {false, true}) {
            engine::modes::Threat_Players recipients;
            int lookups = 0;
            for (int cell = 0; cell < 128; ++cell) {
                auto related = [=](int i) { return ((i * 7 + (observer ? cell : 0)) % 5) < 3; };
                std::vector<int> expected, actual;
                for (int i = 0; i < players; ++i) if (related(i)) expected.push_back(i);
                recipients.Visit(players, !observer, [&](int i) { ++lookups; return related(i); },
                                 [&](int i) { actual.push_back(i); });
                if (actual != expected) return 1;
                ++cases;
            }
            if (lookups != players * (observer || players > 64 ? 128 : 1)) return 2;
            int selected = -1;
            recipients.Visit(6, false, [](int i) {return i == 2;}, [&](int i) {selected = i;});
            if (selected != 2) return 3;
            recipients.Visit(6, true, [](int i) {return i == 4;}, [&](int i) {selected = i;});
            if (selected != 4) return 4;
            recipients.Visit(3, true, [](int i) {return i == 1;}, [&](int i) {selected = i;});
            if (selected != 1) return 5;
        }
    }
    std::printf("PASS %u influence cells, callbacks and roster changes\n", cases);
}
