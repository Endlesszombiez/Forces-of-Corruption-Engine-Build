#pragma once
#include "game/ai/proposal_manager.hpp"
#include "game/foundation/identity_map.hpp"
namespace engine::ai {
struct Goal_Record {
 game_stl::String Name;
 std::uint32_t Flags;
 std::int32_t Mode,Category,Reachability;
 float Weight,Scale;
 game_stl::Vector<game_stl::String> Requirements;
 foundation::IdentityMap Dependencies;
 game_stl::Vector<game_stl::String> Effects;
 float Tracking_Duration,Per_Failure_Desire_Adjust,Activation_Tracking_Duration,Per_Activation_Failure_Desire_Adjust;
};
static_assert(sizeof(Goal_Record)==0xb8&&offsetof(Goal_Record,Dependencies)==0x50&&offsetof(Goal_Record,Effects)==0x90);
void*& Goal_Registry_Slot();
bool Initialize_Goal_Registry();
void Shutdown_Goal_Registry();
void* Construct_Goal_Registry(void*,std::uint64_t);
void Destroy_Goal_Registry_Base(void*);
void* Delete_Goal_Registry_Base(void*,std::uint32_t);
void* Delete_Goal_Registry(void*,std::uint32_t);
bool Is_Goal_Manager(void*) noexcept;
void Release_Goal_Record(void*,void*);
void Destroy_Goal_Record(void*);
void* Create_Goal_Record(const game_stl::String*,void*);
}
