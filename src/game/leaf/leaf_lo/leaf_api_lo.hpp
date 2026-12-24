#pragma once
#include <cstdint>
namespace game_stl { struct String; }
namespace leaf {
bool StoryEventEnterClass_Matches(void* object, void*, void* target); // 0x140452650
bool StoryEventLoadTacticalClass_Matches(void* object, void* source, void* target); // 0x140452880
void StoryEventRetreatClass_Set_Parameter(void* object, std::int32_t parameter, game_stl::String** values); // 0x140466740
std::uint32_t StoryPlotWrapper_Load(void* object, void*, void* input); // 0x1407245f0
std::uint8_t StoryPlotWrapper_Save(void* object, void*, void* output); // 0x140724700
void* SuperLaserAbilityClass_Delete(void* object, std::uint32_t flags); // 0x140714ee0
std::uint64_t SurfaceFXBehaviorClass_Release_Handles(void* object); // 0x140644fa0
void* TacticalAIManagerClass_Create_Evaluator(void* object); // 0x1405f5230
bool TacticalBribeAbilityClass_Can_Target(void*, void* source, void* target); // 0x1405b0f70
std::uint8_t TacticalBuildBlockStatus_Save(void* object, void* context, void* output); // 0x14073b4b0
void TacticalBuildBlockStatus_Object_Removed(void* object, void* removed); // 0x14073b990
bool TacticalBuildObjectsBehaviorClass_Can_Build(void* object, void* owner); // 0x14042e610
std::uint8_t TacticalBuildObjectsDataPackClass_Save(void* object, void* output); // 0x1405614b0
void TacticalPerceptionGridClass_Refresh_Cell(void* object, void* source, std::int32_t cell); // 0x140657bb0
std::uint8_t TacticalUnitAITargetLocationClass_Save(void* object, void* output); // 0x1407250a0
float* TaskForceClass_Average_Position(void* object, float* out); // 0x1405fcc60
void* TaskForceDefinitionClass_TeamDef_Delete(void* object, std::uint32_t flags); // 0x14066faa0
void TeamLocomotorBehaviorClass_Attach(void* object, void* owner); // 0x14062f7a0
std::uint64_t TextButtonComponentClass_Set_Blink(void* object, std::uint8_t enabled, std::uint8_t alternate, std::uint8_t restart); // 0x1403514c0
float TextComponentClass_Update_Blink(void* object, float elapsed); // 0x140350910
void* TheAIDataManagerClass_Delete(void* object, std::uint32_t flags); // 0x140474830
void* TheShipNamesManagerClass_NameListStruct_Delete(void* object, std::uint32_t flags); // 0x1404e5a40
void* List_Front_Value_Or_Null_LO_Entry(void* self); // 0x14053bd80
void Store_Byte_As_Unit_Float_LO_Entry(float* out, std::uint8_t value); // 0x1401f9530
}
