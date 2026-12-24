#pragma once
#include <cstddef>
#include <cstdint>
class RefCountClass;
namespace engine::graphics {
using Render_Callback = void (*)(void*);
enum class Callback_Phase { Before, After };
// FIFO phases: creation/refresh before destruction. Argument ownership stays
// with the caller, which must keep it alive until invocation. Never enqueue a
// second destruction for an already queued object.
void Enqueue_Before(Render_Callback callback, void* argument);
// On successful enqueue ownership transfers to the queue. Owned arguments are
// released after invocation (including exceptions) or discard.
// Release must not throw; it runs outside the queue mutex.
using Callback_Release=void(*)(void*) noexcept;
void Enqueue_Before_Owned(Render_Callback,void*,Callback_Release);
std::uintptr_t Enqueue_After(Render_Callback callback, void* argument);
// Bypass an overridden deferred Destroy when the After phase executes.
std::uintptr_t Queue_Render_Object_Destruction(RefCountClass* object);
// Delete immediately on the renderer; otherwise defer to the After phase.
std::uintptr_t Destroy_Render_Object(RefCountClass* object);
// One consumer, called by the engine's render/loading completion path. Enqueue
// is thread safe; callbacks execute without the queue lock. Recursive or
// concurrent drains throw. After renderer initialization, wrong-thread drains
// throw without consuming jobs; pre-render CPU callback drains remain allowed.
// Appends to the phase being drained run this cycle. Before work added during
// After waits for the next drain. A throwing callback is consumed; later work
// remains queued, and the exception propagates to the caller.
void Run_Render_Callbacks();
std::size_t Pending_Render_Callbacks(Callback_Phase phase);
// Legacy vector shutdown was shallow. Raw callbacks discard only records; owned
// callbacks also release their arguments. These operations must follow the final normal drain while their resource owners still live.
void Discard_Before_Callbacks();
void Discard_After_Callbacks();
}
