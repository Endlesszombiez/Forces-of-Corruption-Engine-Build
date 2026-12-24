// Leaf group fx: a named acquire of a ThreadLockMutexClass. Original name
// unknown. Unlike the scoped LockClass in game/core/thread_lock.hpp, this stores
// the caller's name as the owner on success and does not clear it.

#include "core/hook.hpp"
#include "game/core/debug.hpp"
#include "game/core/thread_lock.hpp"

#include <cstdint>

namespace leaf_fx {
namespace {

using Wait = DWORD(WINAPI*)(HANDLE, DWORD);

// The first argument receives the lock pointer before the wait (also when the
// wait fails). A wait of 10 seconds that does not return WAIT_OBJECT_0 logs
// the current owner ("Unknown" when none) and leaves the owner unchanged. A
// successful wait stores the name as the owner. A null lock does nothing. The
// first argument is returned in every case.
void* Acquire_Thread_Lock_Named(void* out, ThreadLockMutexClass* lock, const char* name) {
    auto** holder = static_cast<ThreadLockMutexClass**>(out);
    if (lock != nullptr) {
        *holder = lock;
        const DWORD status = (*reimpl::at<Wait>(reimpl::Import::KERNEL32_WaitForSingleObject))(lock->Mutex, 10000);
        if (status != WAIT_OBJECT_0) {
            const char* owner = lock->Owner != nullptr ? lock->Owner : "Unknown";
            if (name != nullptr) {
                Debug_Printf("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012", name, owner);
            } else {
                Debug_Printf("ThreadLockMutexClass -- Failed to obtain mutex within 10 seconds (current owner is %s)\012", owner);
            }
            return out;
        }
        lock->Owner = name;
    }
    return out;
}

}  // namespace
}  // namespace leaf_fx

REIMPL_REPLACE(0x140332eb0, leaf_fx::Acquire_Thread_Lock_Named);
