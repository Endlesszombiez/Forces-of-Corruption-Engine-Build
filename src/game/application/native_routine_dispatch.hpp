#pragma once
#include <cstddef>
#include <cstdint>
namespace reimpl::native_entry {
struct Routine_Dispatch_Stats {std::size_t Registered,Ambiguous;std::uint64_t Resolved,Missing;};
// Enable only after executable static registrations have completed.
void Enable_Routine_Dispatch() noexcept;
Routine_Dispatch_Stats Routine_Dispatch_Statistics() noexcept;
}
