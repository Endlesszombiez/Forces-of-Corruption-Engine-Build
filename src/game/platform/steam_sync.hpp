#pragma once
#include <Windows.h>
namespace engine::steam {
// Startup/shutdown is serialized by the application. Ordinary lock use supports
// concurrent callers and recursive callback/peer operations on the same thread.
class Peer_Mutex {
public:
    Peer_Mutex();
    ~Peer_Mutex();
    Peer_Mutex(const Peer_Mutex&)=delete;
    Peer_Mutex& operator=(const Peer_Mutex&)=delete;
    void Initialize();
    void Shutdown() noexcept;
    void lock();
    void unlock() noexcept;
    CRITICAL_SECTION& Native_Section();
private:
    CRITICAL_SECTION Section_{};
    bool Initialized_=false;
};
Peer_Mutex& Peer_Synchronization();
void Initialize_Peer_Synchronization();
void Shutdown_Peer_Synchronization();
}
