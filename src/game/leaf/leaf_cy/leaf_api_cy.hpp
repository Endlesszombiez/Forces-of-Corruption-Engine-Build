#pragma once
#include <cstdint>
class ChunkReaderClass;
namespace leaf {
void* Construct_PlanetIncomeGambling_Ability_CY(void* self); // 0x1407081b0
void* Construct_PoliticalControlBonus_Ability_CY(void* self); // 0x1407089d0
void* Construct_PoliticalTransitionBonus_Ability_CY(void* self); // 0x140709590
void* Construct_RedirectBlaster_Ability_CY(void* self); // 0x140709bc0
void* Construct_ReduceProductionPrice_Ability_CY(void* self); // 0x14070a280
void* Construct_ReduceProductionTime_Ability_CY(void* self); // 0x14070b040
void* Construct_ReduceTechnologyPrice_Ability_CY(void* self); // 0x14070bd00
void* Construct_RetreatProtection_Ability_CY(void* self); // 0x14070d580
void* Construct_SabotagePoliticalControl_Ability_CY(void* self); // 0x14070dbb0
void* Construct_SiphonCredits_Ability_CY(void* self); // 0x14070e390
void* Construct_SystemSpy_Ability_CY(void* self); // 0x14070f3d0
void* Construct_TractorBeamAttack_Ability_CY(void* self); // 0x140710080
void* Construct_VehicleThief_Ability_CY(void* self); // 0x140711230
void* Construct_Weatherproof_Ability_CY(void* self); // 0x140711680
void* Construct_Berserker_Ability_CY(void* self); // 0x140712d20
void* Construct_ForceSight_Ability_CY(void* self); // 0x1407139f0
void* Construct_ShieldFlare_Ability_CY(void* self); // 0x14071c820
void* Construct_CorruptSystems_Ability_CY(void* self); // 0x14071d2d0
void* Construct_PermanentWeaponSwap_Ability_CY(void* self); // 0x14071e710
void* Find_Named_Ability_Object_CY(void* self,void* object); // 0x140706d30
void* Get_Movement_Target_Value_CY(void* self); // 0x14071f980
std::uint32_t Query_Movement_Complete_CY(void* self); // 0x14071fbe0
void* Find_Plan_Group_CY(void* self,std::uint32_t key); // 0x140722020
std::uint32_t Load_Point_Micro_Chunks_CY(void* unused,ChunkReaderClass* reader,void* output); // 0x14073fe90
void* Construct_Free_Store_Movement_Status_CY(void* self); // 0x14071f630
void* Construct_Space_Ambush_Status_CY(void* self); // 0x140739f90
void* Construct_Plan_Reference_List_CY(void* self,void* owner); // 0x1407258c0
void* Construct_Contrast_Marshaller_CY(void* self); // 0x14072aa50
void* Create_Story_Plot_Wrapper_CY(void* plot,void* script); // 0x1407243c0
void* Create_Story_Event_Wrapper_CY(void* event,void* script); // 0x14073e590
void Add_Matching_Contrast_Statistics_CY(void* unused,void* self,void* source,void* target); // 0x140729f60
std::uint32_t Mark_Visible_Cell_CY(void* self,std::uint32_t x,std::uint32_t y); // 0x14072cd00
}
