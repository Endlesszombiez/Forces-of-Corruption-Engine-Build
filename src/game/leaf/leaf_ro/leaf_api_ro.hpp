#pragma once
#include <cstdint>
namespace leaf {
bool DemolitionAbilityClass_Activate_RO(void* self,void* owner,void* target); // 0x1406f6620
std::uintptr_t Draw3DTextCrawlClass_Destroy_RO(void* self); // 0x1405d8d00
void* TeamLocomotorBehaviorClass_Create_RO(); // 0x14062f730
bool SpaceFreeStoreClass_Remove_RO(void* self,void* object); // 0x1406907d0
std::uintptr_t Attach_Matching_Object_Signals_RO(void* self,void* object,std::int32_t player,void* array); // 0x14073db90
float Get_Level_Hardpoint_Ratio_RO(void* self); // 0x140396070
std::uintptr_t Attach_Eligible_Path_Object_RO(void* self,void* argument); // 0x140504880
void Set_Model_Animation_Pair_RO(void* self,void* first,float blend,void* second,float frame,float weight); // 0x14012d0f0
void Set_Terrain_Cell_Color_RO(void* self,void* argument,std::uint8_t update,const float* color); // 0x1403bb6d0
void* Scene2dClass_Construct_RO(void* self); // 0x14025be50
std::uintptr_t Set_Parent_Transform_RO(void* self,const float* transform); // 0x14013f910
void Steam_Poll_Peers_RO(void* self); // 0x14006b950
std::uint32_t Advance_Model_Animation_State_RO(void* self,void* record,float time); // 0x1402650f0
void* ModelClass_Construct_RO(void* self); // 0x140263a20
void* LuaScriptClass_Destroy_RO(void* self); // 0x1402427e0
void* Insert_Pair_Qword_RO(void* self,void* result,const void* key); // 0x140585040
void* Insert_Pair_Vector_RO(void* self,void* result,const void* key); // 0x140585720
void GameModeClass_Destroy_RO(void* self); // 0x14035ad70
bool Set_Model_Animation_State_RO(void* self,std::int32_t group,std::uint32_t index,std::uint8_t mode,float duration,float speed,float time,std::int32_t transition); // 0x140265560
bool Evaluate_Filtered_Object_Cost_RO(void* self,void* argument,double* result); // 0x1406dbd50
}
