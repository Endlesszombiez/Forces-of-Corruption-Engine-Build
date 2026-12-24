#pragma once
#include "game/platform/steam_context.hpp"
#include <string>
namespace engine::steam {
using Warning_Hook=void(*)(int,const char*);
class Lease_State {
public:
    explicit Lease_State(std::uint32_t count=0,std::uint8_t logged_on=0) noexcept:
        Count_(count),Logged_On_(logged_on) {}
    // Keep one shared lease even when SDK initialization returns false.
    void Acquire(Provider&,Lifecycle_Api,Warning_Hook);
    std::uintptr_t Release(Lifecycle_Api);
    std::uint32_t Count() const noexcept { return Count_; }
    std::uint8_t& Logged_On() noexcept { return Logged_On_; }
private:
    std::uint32_t Count_;
    std::uint8_t Logged_On_;
};
Lease_State& Shared_Lease();
void Acquire_API();
bool Initialize_Context();
std::uintptr_t Release_API();
std::string Format_Warning_Message(int severity,const char* message);
void Warning_Message(int severity,const char* message) noexcept;
}
