// Build with foundation/memory.cpp and REIMPL_ALLOCATION_FAULT_TESTING.
#include "game/render/texture_scratch.hpp"
#include <cstdio>
#include <new>
#include <stdexcept>
#include <thread>

using engine::graphics::Texture_Scratch;
using namespace foundation::testing;

void require(bool value) {
    if (!value) throw std::runtime_error("Texture scratch ownership");
}

int main() {
    constexpr unsigned small = 1u << 20, large = 9u << 20;
    const auto baseline = Outstanding_Allocations();
    auto* pending = Texture_Scratch::Acquire(small);
    {
        Texture_Scratch pass;
        auto* first = Texture_Scratch::Acquire(small);
        auto* other = Texture_Scratch::Acquire(small);
        require(first != other && pending != first && pending != other);
        Texture_Scratch::Release(first, small);
        Texture_Scratch::Release(other, small);
        auto* big = Texture_Scratch::Acquire(large);
        Texture_Scratch::Release(big, large);
        require(Outstanding_Allocations() == baseline + 3);
        {
            Texture_Scratch nested;
            auto* local = Texture_Scratch::Acquire(small);
            require(local != other);
            Texture_Scratch::Release(local, small);
        }
        std::thread thread([&] {
            auto* separate = Texture_Scratch::Acquire(small);
            require(separate != other);
            Texture_Scratch::Release(separate, small);
        });
        thread.join();
        Fail_Allocation_After(0);
        require(Texture_Scratch::Acquire(large) == big);
        require(Texture_Scratch::Acquire(small) == other);
        bool failed = false;
        try { Texture_Scratch::Acquire(small); }
        catch (const std::bad_alloc&) { failed = true; }
        Disable_Allocation_Failure();
        require(failed);
        Texture_Scratch::Release(big, large);
        Texture_Scratch::Release(other, small);
        auto* tiny = Texture_Scratch::Acquire(512);
        Texture_Scratch::Release(tiny, 512);
        Texture_Scratch::Release(nullptr, small);
        require(Outstanding_Allocations() == baseline + 3);
    }
    require(Outstanding_Allocations() == baseline + 1);
    Texture_Scratch::Release(pending, small);
    require(Outstanding_Allocations() == baseline);
    std::puts("PASS texture scratch reuse, lifetimes, nesting, thread isolation and allocation failure");
}
