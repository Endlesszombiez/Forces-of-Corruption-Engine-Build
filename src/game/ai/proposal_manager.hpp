#pragma once
#include "game/foundation/converter_registry.hpp"
namespace engine::ai {
struct Proposal_Manager {void** Table;foundation::Converter_Names Names{};};
static_assert(sizeof(Proposal_Manager)==0x48 && offsetof(Proposal_Manager,Names)==8);
void* Construct_Named_Pointer_Manager(void*,const game_stl::String*,void**,void**);
void Destroy_Named_Pointer_Manager_Base(void*,void**);
void*& Proposal_Registry_Slot();
bool Initialize_Proposal_Registry();
void Shutdown_Proposal_Registry();
void* Construct_Proposal_Registry(void*,std::uint64_t name);
void Destroy_Proposal_Registry_Base(void*);
void* Delete_Proposal_Registry_Base(void*,std::uint32_t);
void* Delete_Proposal_Registry(void*,std::uint32_t);
void* Construct_Proposal_Set(void*,const game_stl::String*);
void Destroy_Proposal_Set_Base(void*);
void* Delete_Proposal_Set_Base(void*,std::uint32_t);
void* Delete_Proposal_Set(void*,std::uint32_t);
bool Is_Proposal_Manager(void*) noexcept;
void Clear_Proposal_Manager(void*);
void Release_Proposal_Pair(void*,void*);
bool Insert_Proposal_Value(void*,const game_stl::String*,void*);
}

namespace engine::ai {void Destroy_Proposal_Name_Index(foundation::Converter_Names&) noexcept;}

namespace engine::ai {void Clear_Proposal_Name_Index(foundation::Converter_Names&) noexcept;}
