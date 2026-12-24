#pragma once
#include <cstdint>
namespace leaf {
void* alLightSource_Delete_OM(void* self, std::uint32_t flags); // 0x14014ba30
std::uint32_t alSimpleScene_Cast_Ray_OM(void* self, void* query); // 0x1401b2a10
std::uintptr_t alSimpleScene_Render_OM(void* self, void* context); // 0x1401b33b0
void* Scene2dClass_Delete_OM(void* self, std::uint32_t flags); // 0x14025bfe0
bool Is_Unowned_Planet_OM(void* self); // 0x1403ffe50
void* AIDiagnosticsManagerClass_Delete_OM(void* self, std::uint32_t flags); // 0x1404757a0
std::uintptr_t Ensure_Execution_Pathfinder_OM(void* self); // 0x140524c10
std::uintptr_t SpaceRetreatCoordinatorClass_Clear_OM(void* self); // 0x140534b20
std::uintptr_t LandTeamContainerLocomotorBehaviorClass_Set_Target_OM(void* self, void* target); // 0x1405adec0
bool Evaluate_Planet_Owner_Count_OM(void* self, void* context, double* output); // 0x14065c820
std::uint8_t LandPerceptionSystemClass_Save_OM(void* self, void* writer, std::uint8_t flag); // 0x1406b9840
std::uint32_t TacticalRegionAITargetLocationClass_Save_OM(void* self, void* writer); // 0x140725750
bool Evaluate_Object_Timer_OM(void* self, void* context, double* output); // 0x140733730
}
