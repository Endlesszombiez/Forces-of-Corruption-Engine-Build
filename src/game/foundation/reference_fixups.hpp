#pragma once
// Reference fixups: records that patch a saved pointer into a live one once the
// identity maps are filled. A record is 0x20 bytes:
//   [0] destination (address of the slot to write), [1] saved identity,
//   [2] auxiliary context (a name, printed on failure), [3] flags (low dword)
//   with the high dword left as it was.
// Owned reference and notification queues and shared mode.
#include <cstdint>
#include <cstddef>
#include "game/io/dynamic_vector.hpp"

namespace foundation {

struct FixupRecord {
    std::uint64_t destination;  // [0]
    std::uint64_t saved;        // [1]
    std::uint64_t auxiliary;    // [2] const char* in practice
    std::uint64_t flags_word;   // [3] flags in the low dword
};
static_assert(sizeof(FixupRecord) == 0x20);

// 0x1401ff8c0: sets capacity for 0x20-byte records. Engine allocations zero
// each record's first16 bytes;process-heap allocations retain their raw bytes.
// Preserve copies capacity records,including inactive entries. Zero frees storage.
void resize_fixup_queue(void* queue, std::uint32_t capacity, char set_count, char preserve);

// 0x1401fea70: empties both reference queues and notification queues, clears
// the live identity maps and the completion callback lists.
void reset_reference_fixups();

// 0x1401ff0e0: writes the resolved value of `record` into its destination.
void resolve_reference_fixup(FixupRecord* record);

// 0x1401ff1d0: resolves a saved identity in the live map; 0 when zero, the
// sentinel value 0x3fffff, or missing (a diagnostic is printed for a miss).
std::uint64_t resolve_saved_identity(std::uint64_t saved, std::uint64_t auxiliary, std::int32_t flags);

// 0x1401fe4a0: appends a record to the selected queue; returns its index.
std::int32_t enqueue_reference_fixup(std::uint64_t destination, std::uint64_t saved,
                                     std::uint64_t auxiliary, std::uint32_t flags);

using Fixup_Queue=DynamicVectorClass<FixupRecord>;
static_assert(sizeof(Fixup_Queue)==0x18 && offsetof(Fixup_Queue,Vector)==8 && offsetof(Fixup_Queue,ActiveCount)==0x10);
// Save/load queue operations are serialized,including allocator callback reentry.
Fixup_Queue& reference_fixup_queue(bool alternate) noexcept;
Fixup_Queue& reference_notification_queue(bool alternate) noexcept;
void destroy_reference_fixup_queue(void* queue) noexcept;
void* delete_reference_fixup_queue(void* queue,std::uint32_t flags) noexcept;
void destroy_primary_fixups() noexcept;
void destroy_alternate_fixups() noexcept;
void destroy_primary_notifications() noexcept;
void destroy_alternate_notifications() noexcept;
std::int32_t register_primary_fixups_exit();
std::int32_t register_alternate_fixups_exit();
std::int32_t register_primary_notifications_exit();
std::int32_t register_alternate_notifications_exit();
// Notice record:destination,base adjustment(argument2-0x10),saved identity,
// low32 reference index/high32 retained staging bytes. Dedup uses destination only.
void add_unique_reference_notification(std::uint64_t destination,std::uint64_t adjustment_header,
    std::uint64_t saved,std::uint64_t auxiliary,std::uint32_t flags);
void* complete_reference_fixups();
// Recovered1fef40 numeric overlap test;unsigned wrapping arithmetic,no dereferences.
// Native storage movement must retain every queued destination, in both modes
// and notifications. Queries/relocation inspect numeric addresses only.
bool reference_fixup_destinations_in_range(std::uint64_t begin,std::uint64_t bytes) noexcept;
// Retire records before the destination storage is destroyed. Record indices,
// saved identities and callback ordering remain intact; retired slots are skipped.
void retire_reference_fixup_destinations(std::uint64_t begin,std::uint64_t bytes) noexcept;
void relocate_reference_fixup_destinations(std::uint64_t begin,std::uint64_t bytes,std::uint64_t replacement) noexcept;
bool reference_fixups_overlap(std::uint64_t begin,std::int32_t byte_count);
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
namespace testing {
void Fail_Fixup_Heap_After(std::int64_t successes) noexcept;
void Set_Fixup_Allocation_Observer(void(*observer)()) noexcept;
}
#endif
}  // namespace foundation
