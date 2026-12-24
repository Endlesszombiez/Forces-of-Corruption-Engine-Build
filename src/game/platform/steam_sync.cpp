#include "game/platform/steam_sync.hpp"
#include "game/leaf/leaf_ada/leaf_api_ada.hpp"
#include "core/hook.hpp"
#include <system_error>
namespace engine::steam {
Peer_Mutex::Peer_Mutex(){Initialize();}
Peer_Mutex::~Peer_Mutex(){Shutdown();}
void Peer_Mutex::Initialize(){
    if(Initialized_)return;
    if(!InitializeCriticalSectionAndSpinCount(&Section_,0xfa0))
        throw std::system_error(static_cast<int>(GetLastError()),std::system_category(),"Steam peer synchronization");
    Initialized_=true;
}
void Peer_Mutex::Shutdown() noexcept{if(Initialized_){DeleteCriticalSection(&Section_);Initialized_=false;}}
void Peer_Mutex::lock(){Initialize();EnterCriticalSection(&Section_);}
void Peer_Mutex::unlock() noexcept{LeaveCriticalSection(&Section_);}
CRITICAL_SECTION& Peer_Mutex::Native_Section(){Initialize();return Section_;}
Peer_Mutex& Peer_Synchronization(){static Peer_Mutex mutex;return mutex;}
void Initialize_Peer_Synchronization(){Peer_Synchronization().Initialize();}
void Shutdown_Peer_Synchronization(){Peer_Synchronization().Shutdown();}
}
namespace leaf {void Destroy_Global_Critical_Section_ADA(){engine::steam::Shutdown_Peer_Synchronization();}}
REIMPL_REPLACE(0x140012720,engine::steam::Initialize_Peer_Synchronization);
REIMPL_REPLACE(0x1407e7960,leaf::Destroy_Global_Critical_Section_ADA);
