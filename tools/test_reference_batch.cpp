// Standalone test. Build from an x64 developer prompt with
// cl /std:c++20 /EHsc /O2 /I src tools\test_reference_batch.cpp /Fo:build\refs.obj /Fe:build\refs.exe
#include "game/foundation/reference_batch.hpp"
#include <algorithm>
#include <cstdio>
#include <random>
#include <stdexcept>
#include <vector>

using Batch = foundation::ReferenceBatch<void>;
using List = DynamicVectorClass<void*>;

// The standalone executable has no engine dispatch. Model the production
// fallback's first-match semantics, including an entry absent from the list.
bool leaf::Remove_First_Vector_Pointer_BV(void* raw, const void* key) {
    auto& list = *static_cast<List*>(raw);
    for (int i = 0; i < list.ActiveCount; ++i) {
        if (list[i] != *static_cast<void* const*>(key)) continue;
        for (++i; i < list.ActiveCount; ++i) list[i-1] = list[i];
        --list.ActiveCount;
        return true;
    }
    return false;
}

struct Fixture {
    std::vector<void*> storage, expected;
    List list{};

    void Append(void* p) {
        storage.resize(list.ActiveCount + 1);
        list.Vector = storage.data();
        list[list.ActiveCount++] = p;
        expected.push_back(p);
    }
    void Remove(void* p) {
        Batch::Remove(&list, p);
        auto it = std::find(expected.begin(), expected.end(), p);
        if (it != expected.end()) expected.erase(it);
    }
    void Check() {
        if (list.ActiveCount != static_cast<int>(expected.size()) ||
            !std::equal(expected.begin(), expected.end(), list.Vector))
            throw std::runtime_error("Reference count or order changed");
    }
};

int main() {
    int keys[8192]{};
    // Cross the batching threshold in both directions. Keep a live null
    // alongside removed slots and make sure an absent removal is harmless.
    Fixture small;
    {
        Batch batch(&small.list);
        small.Append(nullptr);
        for (int i = 0; i < 511; ++i) small.Append(keys + i);
        small.Remove(keys + 700);
        for (int i = 0; i < 258; ++i) small.Remove(keys + i);
        small.Check();
        for (int i = 0; i < 258; ++i) small.Append(keys + i);
        small.Remove(keys + 510);
        small.Remove(keys + 510);
    }
    small.Check();

    Fixture a, b;
    std::mt19937 random(32470);
    try {
        Batch first(&a.list);
        Batch second(&b.list);
        for (auto& key : keys) {
            a.Append(&key);
            b.Append(&key);
            if (random() % 3 == 0) a.Remove(&key);
        }
        for (int i = 0; i < 20000; ++i) {
            auto* key = &keys[random() % 8192];
            a.Remove(key);
            a.Append(key);
            b.Remove(key);
        }
        Batch::Expose(&b.list);
        b.Check();
        // Mutate through the published list. A later removal must see this.
        std::reverse(b.list.Vector, b.list.Vector + b.list.ActiveCount);
        std::reverse(b.expected.begin(), b.expected.end());
        b.Remove(b.expected.front());
        b.Check();
        throw 1;
    } catch (int) {
        a.Check();
        b.Check();
    }
    {
        Batch outer(&a.list);
        a.Remove(a.expected.front());
        Batch nested(&a.list);
        a.Check();
        auto* repeated = a.expected[10];
        a.Remove(a.expected[20]);
        a.Append(repeated);
        a.Remove(repeated);
    }
    a.Check();
    std::puts("Reference batch ordering, reuse, duplicates, nesting and unwind passed");
}
