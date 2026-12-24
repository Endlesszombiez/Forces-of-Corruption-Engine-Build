#pragma once
#include <cstddef>
#include <cstdint>

namespace foundation {
// Engine CRT allocation. Successful zero-byte requests still own a unique block.
// Allocation retries through this engine's new-handler, then throws on failure.
void* Allocate(std::size_t bytes);
// Nonthrowing CRT reallocation; failure preserves block. Zero size frees it.
void* Try_Reallocate(void* block, std::size_t bytes) noexcept;
void Deallocate(void* block) noexcept;
void Deallocate_Sized(void* block, std::uint64_t bytes) noexcept;
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
// Only the dedicated fault-test target compiles this deterministic allocation gate.
namespace testing {
void Fail_Allocation_After(std::size_t successes) noexcept;
void Disable_Allocation_Failure() noexcept;
// Raw engine blocks outstanding; valid when test-owned blocks use this allocator.
std::uint64_t Outstanding_Allocations() noexcept;
}
#endif
}  // namespace foundation
