#pragma once
#include <cstdint>
#include "game/statics/msvc_stl.hpp"
namespace foundation {
struct Completion_Callback {void* Function;void* Context;};
using Completion_List=game_stl::Vector<Completion_Callback>;
static_assert(sizeof(Completion_Callback)==16 && offsetof(Completion_Callback,Context)==8);
// Plain callbacks borrow contexts; owned callbacks use explicit cleanup below.
// Lists own storage,not plain callback contexts. The explicit mode allows completion
// ordering to remain separate from the shared save/load mode boundary.
const Completion_List& completion_callbacks(bool alternate) noexcept;
void append_completion_callback(bool alternate,void* function,void* context);
struct Owned_Completion;
// Ownership transfers only after successful append. Cleanup must be noexcept
// and must not modify the completion list. Successful invocation cleans context;
// its record remains inert until reset, so retry after later failure is safe.
Owned_Completion* append_owned_completion_callback(bool alternate,void(*function)(void*),void* context,void(*cleanup)(void*) noexcept);
void cancel_owned_completion_callback(Owned_Completion* entry) noexcept;
// Matches owned callbacks in both lists. Predicate and cleanup must not mutate
// completion lists; cancelled contexts may remain held until publication finishes.
void cancel_owned_completion_callbacks(void(*function)(void*),bool(*matches)(const void*,const void*) noexcept,const void* key) noexcept;
// Keep the token and context alive while publishing dependent fixup records.
// Reset/destroy cancels immediately but cleanup waits for the final release.
// Invocation during publication is rejected before touching incomplete context.
void hold_owned_completion_publication(Owned_Completion* entry) noexcept;
bool owned_completion_pending(const Owned_Completion* entry) noexcept;
bool finish_owned_completion_publication(Owned_Completion* entry) noexcept;
// Internal list cleanup also handles reset during an executing callback.
void release_owned_completion(Completion_Callback& entry) noexcept;
void run_completion_callbacks(bool alternate);
// Reset retains capacity and returns begin,as the recovered completion entry.
void* reset_completion_callbacks(bool alternate) noexcept;
void destroy_primary_completion_callbacks() noexcept;
void destroy_alternate_completion_callbacks() noexcept;
std::int32_t register_primary_completion_exit();
std::int32_t register_alternate_completion_exit();
// Production adapter reads the engine-owned shared save/load mode.
void enqueue_completion_callback(void* function,void* context);
}
