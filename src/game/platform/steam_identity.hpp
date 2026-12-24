#pragma once
#include "game/platform/steam_lifecycle.hpp"
namespace engine::steam {
struct User_Id { std::uint32_t Account,Attributes; };
static_assert(sizeof(User_Id)==8);
struct Identity_State {
    std::uint8_t Enabled=1,Apps_Flag=0;
    std::uint64_t Id=0;
    std::uint32_t Startup_Value_A=0,Startup_Value_B=0,Account=0;
    void Reset_Startup_Values() noexcept { Startup_Value_A=Startup_Value_B=0x7ed6; }
    bool Initialize(Provider&,Lease_State&,Lifecycle_Api,Warning_Hook);
};
Identity_State& Shared_Identity();
bool Initialize_Identity_API();
}
