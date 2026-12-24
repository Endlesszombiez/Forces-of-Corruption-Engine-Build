// Fork runtime entry for the shipped scalar operator new. The native allocator
// already provides zero-size allocation, new-handler retry and bad_alloc behavior.
#include "core/hook.hpp"
#include "game/foundation/memory.hpp"
REIMPL_REPLACE(0x140769c58,foundation::Allocate);
// The array entry is a thunk of the same allocator (chunk_00188.c).
REIMPL_REPLACE(0x140769c9c,foundation::Allocate);
// Sized scalar/array delete thunks and their common unsized free target.
REIMPL_REPLACE(0x140769c94,foundation::Deallocate_Sized);
REIMPL_REPLACE(0x140769ca4,foundation::Deallocate_Sized);
REIMPL_REPLACE(0x1407864b8,foundation::Deallocate);
