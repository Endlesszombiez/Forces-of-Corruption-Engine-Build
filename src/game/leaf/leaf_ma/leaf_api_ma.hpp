#pragma once
#include <cstdint>
namespace leaf {
std::int32_t Initialize_Type_Registry_MA(); // 0x140018290
void Set_Render_Record_Enabled_MA(void* self,std::int32_t id,std::uint8_t enabled); // 0x140172f60
void Remove_Window_Swap_Chain_MA(std::uintptr_t window); // 0x140176b20
void alD3dTerrainRender_Update_All_MA(void* self,std::uint8_t a,std::uint8_t b,std::uint8_t c); // 0x14018fad0
void Enumerate_Multisample_Modes_MA(void* self,void* request); // 0x1401a9450
void GUIGadgetEditboxClass_Hide_MA(void* self); // 0x1401e5180
void GUIGadgetFrameClass_Set_Visible_MA(void* self,std::uint8_t visible); // 0x1401f91d0
void Resume_Stream_By_Id_MA(void* self,std::int32_t id); // 0x14022ce60
void ButtonComponentClass_Set_Disabled_MA(void* self,std::uint8_t disabled); // 0x14034b7e0
std::uintptr_t PlanetaryBehaviorClass_Receive_Signal_MA(void* self,void* generator,std::int32_t signal,void* data); // 0x1403fcd60
void* DifficultyAdjustmentManagerClass_Delete_MA(void* self,std::uint32_t flags); // 0x140484ce0
void GalacticModeClass_Get_Camera_Vectors_MA(void* self,float* point,float* origin,float* direction); // 0x1404b1600
void GameObjectWrapper_Receive_Destroy_MA(void* self,void*,std::int32_t signal); // 0x14057f1b0
std::uintptr_t WalkLocomotorBehaviorClass_Turn_MA(void* self,const float* desired); // 0x140620710
std::uintptr_t LandTeamInfantryLocomotorBehaviorClass_Turn_MA(void* self,const float* desired); // 0x14062d400
void* TeamTargetingBehaviorClass_Find_Type_Entry_MA(void* self,std::int32_t index); // 0x14062ecc0
bool Evaluate_Planet_Table_Ratio_MA(void* self,void*,double* result); // 0x14065ae20
bool AbsorbBlasterAbilityClass_Apply_MA(void* self,void* recipient,void* source); // 0x1406ee840
void IncomeStreamAbilityClass_Refresh_Player_MA(void* self,void* player); // 0x140703ae0
float TerrainTypeInstantiationMarshallerClass_Evaluate_MA(void*,std::int32_t index,void* context); // 0x140727c40
} // namespace leaf
