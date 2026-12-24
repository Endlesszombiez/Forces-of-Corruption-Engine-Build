#pragma once
#include <cstdint>
namespace leaf {
bool Load_Properties_MI(void* self, void* reader); // 0x14014f6b0
float Bound_Radius_MI(const void* self); // 0x1401a59e0
void* GUIGadgetProgressbarClass_Clear_MI(void* self); // 0x1401f2d40
std::uint32_t Open_File_Into_MI(const char* name, void** out); // 0x14021d630
void* Open_Named_File_MI(void* unused, const char* name); // 0x140245a60
void* HeroClashManagerClass_Delete_MI(void* self, std::uint32_t flags); // 0x14056c3c0
std::uint32_t AITargetLocationWrapper_Load_MI(void* self, void* context, void* reader); // 0x14060e760
void* MarkupBlockStatus_Delete_MI(void* self, std::uint32_t flags); // 0x14069c930
void* LandBomberLocomotorBehaviorClass_Get_Angles_MI(void* self, void* output); // 0x140645a70
bool EliminateHeroAbilityClass_Can_Target_MI(void* unused, void* source, void* target); // 0x1406f8d10
}
namespace leaf {
std::int32_t Count_Production_Types_MI(void* self, void* type, std::int32_t kind); // 0x1404d3630
std::uintptr_t SpaceModeClass_Update_Fog_MI(void* self); // 0x1404d8de0
std::uintptr_t PerceptualEvaluatorClass_Evaluate_MI(void* self, void* context, void* result); // 0x14064d890
}
namespace leaf {
std::uintptr_t ShellComponentClass_Update_Transform_MI(void* self, const float* translation, const float* scale); // 0x140353730
void* AITargetPerceptionNodeClass_Delete_MI(void* self, std::uint32_t flags); // 0x1404db2a0
void* AIProposedSetNodeClass_Delete_MI(void* self, std::uint32_t flags); // 0x1406c7d80
bool Sum_Planet_Force_Value_MI(void* self, void* context, double* result); // 0x1406d9470
}
namespace leaf {
void ProductionBehaviorClass_Clear_Queues_MI(void* unused, void* object); // 0x140403240
bool Has_Moving_Collision_MI(void* self, void* object); // 0x140509210
}
