#include "game/foundation/memory.hpp"
#include <cstdlib>
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
#include <atomic>
#endif
#include <limits>
#include <new>

#ifdef REIMPL_ALLOCATION_FAULT_TESTING
namespace { thread_local std::int64_t allocations_left=-1,observer_left=-1;thread_local void(*allocation_observer)()=nullptr; std::atomic<std::uint64_t> outstanding_allocations{}; }
void foundation::testing::Fail_Allocation_After(std::size_t successes) noexcept { allocations_left=static_cast<std::int64_t>(successes); }
namespace foundation::testing {void Observe_Allocation_After(std::size_t successes,void(*observer)()) noexcept {observer_left=static_cast<std::int64_t>(successes);allocation_observer=observer;}}
void foundation::testing::Disable_Allocation_Failure() noexcept { allocations_left=-1; }
std::uint64_t foundation::testing::Outstanding_Allocations() noexcept { return outstanding_allocations.load(); }
#endif
void* foundation::Allocate(std::size_t bytes) {
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
    if(observer_left==0){auto callback=allocation_observer;observer_left=-1;allocation_observer=nullptr;if(callback)callback();}
    else if(observer_left>0)--observer_left;
    if (allocations_left==0) throw std::bad_alloc();
    if (allocations_left>0) --allocations_left;
#endif
    for (;;) {
        if (void* block = std::malloc(bytes ? bytes : 1)) {
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
            ++outstanding_allocations;
#endif
            return block;
        }
        if (auto handler = std::get_new_handler()) {
            handler();
            continue;
        }
        if (bytes == (std::numeric_limits<std::size_t>::max)()) throw std::bad_array_new_length();
        throw std::bad_alloc();
    }
}

void foundation::Deallocate(void* block) noexcept {
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
    if(block)--outstanding_allocations;
#endif
    std::free(block);
}
void foundation::Deallocate_Sized(void* block, std::uint64_t) noexcept { Deallocate(block); }

void* foundation::Try_Reallocate(void* block, std::size_t bytes) noexcept {
    if (bytes == 0) { Deallocate(block); return nullptr; }
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
    if (allocations_left == 0) return nullptr;
    if (allocations_left > 0) --allocations_left;
#endif
    void* result = std::realloc(block, bytes);
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
    if (result && !block) ++outstanding_allocations;
#endif
    return result;
}
