#pragma once
#include "game/ai/proposal_manager.hpp"
namespace engine::ai {
struct Difficulty_Manager {Proposal_Manager Base;game_stl::String Filename;std::uint64_t Timestamp;};
struct Difficulty_Record {game_stl::String Name;float Adjustments[14];};
static_assert(sizeof(Difficulty_Manager)==0x70&&sizeof(Difficulty_Record)==0x58);
void*& Difficulty_Registry_Slot();
bool Initialize_Difficulty_Registry();
void Shutdown_Difficulty_Registry();
void* Construct_Difficulty_Registry(void*,std::uint64_t);
void Destroy_Difficulty_Registry_Base(void*);
void* Delete_Difficulty_Registry_Base(void*,std::uint32_t);
void* Delete_Difficulty_Registry(void*,std::uint32_t);
bool Is_Difficulty_Manager(void*) noexcept;
void Release_Difficulty_Record(void*,void*);
void* New_Difficulty_Record(const void*);
}
