#pragma once
#include <cstdint>
namespace engine::ai {
void Install_Plan_Behavior_Tables(void*) noexcept;
void Install_Plan_Behavior_Base_Tables(void*) noexcept;
void* Delete_Plan_Behavior(void*,std::uint32_t);
void* New_Plan_Behavior_Diagnostic(void* diagnostic_subobject);
void* Plan_Behavior_Diagnostic_Type(void*);
}
namespace leaf {void Destroy_Plan_Behavior_Contents_YY(void*);}
