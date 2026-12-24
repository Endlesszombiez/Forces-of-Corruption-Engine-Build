#include "game/platform/steam_identity.hpp"
#include "game/platform/steam_lifecycle.hpp"
namespace engine::steam {
bool Initialize_Identity_API() {
    auto& state=Shared_Identity();state.Reset_Startup_Values();
    if(!state.Enabled)return true;
    return state.Initialize(Shared_Context(),Shared_Lease(),Shared_Lifecycle_Api(),&Warning_Message);
}
void Acquire_API() { Shared_Lease().Acquire(Shared_Context(),Shared_Lifecycle_Api(),&Warning_Message); }
bool Initialize_Context() { Acquire_API();return Shared_Context().Get()->Fields[6]!=nullptr; }
std::uintptr_t Release_API() {
    // An unmatched shutdown must not load the SDK or call it.
    if(!Shared_Lease().Count())return 0;
    return Shared_Lease().Release(Shared_Lifecycle_Api());
}
}
