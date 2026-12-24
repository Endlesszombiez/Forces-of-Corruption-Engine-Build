#pragma once
#include <cstdint>
namespace leaf {
bool Is_Lookup_Object_Enabled_RC(void* object, std::uintptr_t unused, std::uintptr_t third, std::uintptr_t fourth); // 0x14003af90
std::uintptr_t CableAttackAbilityClass_Validate_RC(void* self); // 0x1406f3ed0
void* StoryPlotWrapper_Delete_RC(void* self, std::uint32_t flags); // 0x140724350
void Clear_Owned_Connections_RC(void* self); // 0x140207c10
void* GalacticCameraClass_Delete_RC(void* self, std::uint32_t flags); // 0x1403c2b80
void* StoryEventEnterClass_Delete_RC(void* self, std::uint32_t flags); // 0x140450e90
void* TacticalLocationPerceptualEvaluatorClass_Delete_RC(void* self, std::uint32_t flags); // 0x14072c720
std::uintptr_t Remove_Owner_List_Object_RC(void* unused, void* owner, void* target); // 0x1405314a0
bool SiphonCreditsAbilityClass_Check_RC(void* self, void* owner, void* entity); // 0x14070e8c0
void* TeletypeTextClass_Delete_RC(void* self, std::uint32_t flags); // 0x140278360
void* IncomeStreamAbilityClass_Delete_RC(void* self, std::uint32_t flags); // 0x140703840
void Invert_Affine_Matrix_RC(const void* input, void* output); // 0x14022d390
std::uintptr_t Invalidate_Mode_Set_Values_RC(void* self, std::int32_t index); // 0x1403bb3d0
std::uintptr_t Set_Story_Number_Or_Name_RC(void* self, std::int32_t parameter, const void* values); // 0x140464150
bool Initialize_Steam_Context_RC(); // 0x14006bd20
std::uintptr_t BombingBlockStatus_Remove_RC(void* self, void* target); // 0x14073dab0
void* MeleeHeroClashClass_Delete_RC(void* self, std::uint32_t flags); // 0x1406ab9b0
std::uintptr_t Destroy_Owned_Record_Range_RC(void* first, void* last); // 0x1401c9d70
std::uintptr_t Steam_Lobby_Join_Result_RC(void* self, void* incoming, std::uint8_t failed); // 0x140072bf0
std::uintptr_t Validate_Damage_Bonus_RC(void* self); // 0x1406fb740
void Reset_Raster_State_RC(void* self); // 0x1401c7ae0
std::uintptr_t Clear_Collision_System_RC(void* self); // 0x140506f00
}
