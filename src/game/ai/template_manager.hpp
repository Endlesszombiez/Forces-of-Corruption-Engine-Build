#pragma once
#include "game/ai/proposal_manager.hpp"
namespace engine::ai {
void*& Template_Registry_Slot();
bool Initialize_Template_Registry();
void Shutdown_Template_Registry();
void* Construct_Template_Registry(void*,std::uint64_t);
void Destroy_Template_Registry_Base(void*);
void* Delete_Template_Registry_Base(void*,std::uint32_t);
void* Delete_Template_Registry(void*,std::uint32_t);
bool Is_Template_Manager(void*) noexcept;
void Release_Template_Record(void*,void*);
}
