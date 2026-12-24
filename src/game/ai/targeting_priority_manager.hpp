#pragma once
#include "game/ai/proposal_manager.hpp"
#include "game/foundation/name_references.hpp"
namespace engine::ai {
struct Priority_File {game_stl::String Name;std::uint64_t Timestamp;};
struct Targeting_Priority_Manager {Proposal_Manager Base;game_stl::String Filename;game_stl::Vector<Priority_File> Files;};
struct Targeting_Priority_Record {
 game_stl::String Name;void* Weighted;foundation::Name_Reference_Vector Exclusions;
 std::uint64_t Category_Exclusions,Property_Exclusions;
 game_stl::Vector<std::uint32_t> Hardpoint_Priorities,Hardpoint_Exclusions;
};
static_assert(sizeof(Priority_File)==0x28&&sizeof(Targeting_Priority_Manager)==0x80&&sizeof(Targeting_Priority_Record)==0x88);
static_assert(offsetof(Targeting_Priority_Manager,Filename)==0x48&&offsetof(Targeting_Priority_Manager,Files)==0x68);
static_assert(offsetof(Targeting_Priority_Record,Exclusions)==0x28&&offsetof(Targeting_Priority_Record,Hardpoint_Priorities)==0x58);
void*& Targeting_Priority_Registry_Slot();
bool Initialize_Targeting_Priority_Registry();
void Shutdown_Targeting_Priority_Registry();
void* Construct_Targeting_Priority_Registry(void*,std::uint64_t);
void Destroy_Targeting_Priority_Registry_Base(void*);
void* Delete_Targeting_Priority_Registry_Base(void*,std::uint32_t);
void* Delete_Targeting_Priority_Registry(void*,std::uint32_t);
bool Is_Targeting_Priority_Manager(void*) noexcept;
void Release_Targeting_Priority_Record(void*,void*);
void* Construct_Targeting_Priority_Record(void*,const void*);
void Refresh_Targeting_Priority_References(void*);
}

namespace engine::ai {bool Load_Targeting_Priority_Database(Targeting_Priority_Manager&,const game_stl::String&,bool);}
