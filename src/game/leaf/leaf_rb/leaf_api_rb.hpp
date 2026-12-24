#pragma once
#include <cstdint>
namespace leaf {
void* AIBuildTaskClass_Delete_RB(void* self, std::uint32_t flags); // 0x140647ce0
std::uintptr_t BaseDestructionAbilityClass_Validate_RB(void* self); // 0x1406ef9f0
void* WeatherproofAbilityClass_Delete_RB(void* self,std::uint32_t flags); // 0x1407116d0
std::uintptr_t MarkupBlockStatus_Clear_Reference_RB(void* self,void* target); // 0x14069d880
std::uintptr_t Reset_Animation_State_RB(void* self); // 0x14027b7d0
std::uintptr_t FleetBehaviorClass_Clear_RB(void*,void* object); // 0x140435770
void* PlanetIncomeGamblingAbilityClass_Delete_RB(void* self,std::uint32_t flags); // 0x140708210
std::uintptr_t Release_Pointer_Range_RB(void*,void** first,void** last); // 0x14060df40
void* RedirectBlasterAbilityClass_Delete_RB(void* self,std::uint32_t flags); // 0x140709c30
std::uintptr_t TargetingBehaviorClass_Attach_RB(void* self,void* object); // 0x1405670b0
void* PlanetForcePerceptualEvaluatorClass_Delete_RB(void* self,std::uint32_t flags); // 0x1406d86a0
void Reset_Lua_Debugger_RB(); // 0x140248be0
std::uintptr_t Read_Optional_Interface_Buffer_RB(void* self); // 0x140178cc0
void* IncomeStreamModAbilityClass_Delete_RB(void* self,std::uint32_t flags); // 0x140703ee0
bool GalacticModeClass_Is_Paused_RB(void* self); // 0x1404b2360
void* DemolitionAbilityClass_Delete_RB(void* self,std::uint32_t flags); // 0x1406f6590
std::uintptr_t Copy_Reference_Records_RB(void*,void* begin,void* end,void* output); // 0x14058b6c0
std::uintptr_t StoryEventObjectiveTimeoutClass_Activate_RB(void* self); // 0x140451290
std::uintptr_t ClusterBombAbilityClass_Validate_RB(void* self); // 0x140718e30
std::uintptr_t ReduceTechnologyPriceAbilityClass_Validate_RB(void* self); // 0x14070c260
std::uintptr_t Destroy_Reference_Record_RB(void* self); // 0x140586210
void Set_Mode_Camera_Position_RB(void*,const float* point); // 0x140448c20
}
