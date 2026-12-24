#pragma once
#include "game/ai/proposal_manager.hpp"
namespace engine::ai {
void*& Plan_Registry_Slot();
bool Initialize_Plan_Registry();
void Shutdown_Plan_Registry();
void* Construct_Plan_Registry(void*,std::uint64_t);
void Destroy_Plan_Registry_Base(void*);
void* Delete_Plan_Registry_Base(void*,std::uint32_t);
void* Delete_Plan_Registry(void*,std::uint32_t);
bool Is_Plan_Manager(void*) noexcept;
void Release_Plan_Record(void*,void*);
void Install_Plan_Record_Table(void*) noexcept;
void Install_Task_Record_Table(void*) noexcept;
void Install_Team_Record_Table(void*) noexcept;
void Install_Plan_Reference_Base(void*) noexcept;
void Destroy_Plan_Reference_Map(void*);
void* Construct_Team_Record(void*);
}

namespace engine::ai {
void Append_Plan_Goal(void*,const void*);
void Assign_Plan_Name(void*,const game_stl::String*);
std::int32_t Sum_Task_Sizes(void*);
void Normalize_Task_Sizes(void*,std::int32_t);
}
