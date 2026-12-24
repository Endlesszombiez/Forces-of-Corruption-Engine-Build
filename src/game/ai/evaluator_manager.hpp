#pragma once
#include "game/ai/proposal_manager.hpp"
namespace engine::ai {
void*& Evaluator_Registry_Slot();
bool Initialize_Evaluator_Registry();
void Shutdown_Evaluator_Registry();
void Clear_Evaluator_Registry(void*);
void* Construct_Evaluator_Registry(void*,std::uint64_t);
void Destroy_Evaluator_Registry_Base(void*);
void* Delete_Evaluator_Registry_Base(void*,std::uint32_t);
void* Delete_Evaluator_Registry(void*,std::uint32_t);
bool Is_Evaluator_Manager(void*) noexcept;
void Release_Evaluator_Script(void*,void*);
}
