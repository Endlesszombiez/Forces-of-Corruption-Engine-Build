#pragma once
#include "game/platform/steam_context.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::steam {
// SteamPeerLobbyClass keeps these strings at their recovered member offsets.
struct Persona_Owner {
    std::uint8_t Prefix[0x278];
    game_stl::String Name,Identity;
};
static_assert(offsetof(Persona_Owner,Name)==0x278 && offsetof(Persona_Owner,Identity)==0x298);
struct Persona_Runtime { Interfaces*(*Context)(); std::uint32_t(*Elapsed)(); };
const Persona_Runtime& Persona_Services();
class Persona_Throttle {
public:
    explicit Persona_Throttle(std::uint64_t last=0) noexcept:Last_(last) {}
    void Refresh(void* owner,std::uint32_t elapsed,const Persona_Runtime&);
    std::uint64_t Last() const noexcept { return Last_; }
private:
    std::uint64_t Last_;
};
Persona_Throttle& Shared_Persona_Throttle();
void Refresh_Persona(void* owner);
game_stl::String* Persona_Identity(void* owner) noexcept;
}
