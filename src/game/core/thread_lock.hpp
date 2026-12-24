#pragma once
// ThreadLockMutexClass: a Win32 mutex with a debug owner name. Its scoped
// LockClass is inlined at every use; a wait longer than ten seconds logs and
// proceeds without ownership.
#include <windows.h>

#include "game/core/debug.hpp"

class ThreadLockMutexClass {
public:
    class LockClass {
    public:
        explicit LockClass(ThreadLockMutexClass& lock) : Lock(&lock) {
            if (WaitForSingleObject(Lock->Mutex, 10000) == WAIT_OBJECT_0) {
                Lock->Owner = nullptr;
            } else {
                Debug_Printf(
                    "ThreadLockMutexClass -- Failed to obtain mutex within 10 seconds (current owner is %s)\n",
                    Lock->Owner ? Lock->Owner : "Unknown");
            }
        }
        ~LockClass() {
            const char* owner = Lock->Owner;
            Lock->Owner = nullptr;
            if (!ReleaseMutex(Lock->Mutex))
                Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\n",
                             GetLastError(), "RunDebugBuild", owner);
        }
        LockClass(const LockClass&) = delete;
        LockClass& operator=(const LockClass&) = delete;

    private:
        ThreadLockMutexClass* Lock;
    };

    HANDLE Mutex;
    const char* Owner;
};
static_assert(sizeof(ThreadLockMutexClass) == 0x10);
