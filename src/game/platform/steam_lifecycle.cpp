#include "game/platform/steam_lifecycle.hpp"
#include <stdexcept>
namespace engine::steam {
Lease_State& Shared_Lease() { static Lease_State state;return state; }
void Lease_State::Acquire(Provider& context,Lifecycle_Api api,Warning_Hook hook) {
    const auto previous=Count_++;
    if(previous==0 && api.Initialize()) {
        auto* user=context.Get()->Fields[1];
        if(!user)throw std::runtime_error("Steam initialization returned no user interface");
        Logged_On_=reinterpret_cast<std::uint8_t(*)(void*)>((*static_cast<void***>(user))[1])(user);
        auto* utils=context.Get()->Fields[3];
        if(!utils)throw std::runtime_error("Steam initialization returned no utilities interface");
        reinterpret_cast<void(*)(void*,Warning_Hook)>((*static_cast<void***>(utils))[16])(utils,hook);
    }
}
std::uintptr_t Lease_State::Release(Lifecycle_Api api) {
    if(!Count_)return 0;
    if(--Count_==0)return api.Shutdown();
    return Count_;
}
}
