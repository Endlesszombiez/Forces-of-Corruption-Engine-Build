#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t DemolitionAbilityClass_Validate_RM(void* self); // 0x1406f6870
std::uintptr_t LeechShieldsAbilityClass_Validate_RM(void* self); // 0x140718790
std::uint32_t SystemSpyAbilityClass_Validate_RM(void* self); // 0x14070fd20
void* Set_Terrain_Color_RM(void* self,std::int32_t x,std::int32_t y,float* color); // 0x1403bbb60
std::uint32_t HintPerceptualEvaluatorClass_Load_RM(void* self,void* input); // 0x1406def90
void ContrastInstantiationMarshallerClass_Filter_RM(void* self,void* instance); // 0x14072af80
void Insert_Dword_Range_RM(void* self,void* first,void* last); // 0x14052d1a0
void StoryEventConstructLevelClass_Remove_Planet_RM(void* self,const void* planet); // 0x14045d1c0
std::uint32_t TacticalCombatantDataPackClass_Save_RM(void* self,void* output); // 0x140381170
std::uint32_t Save_Mode_Value_RM(void* self,void* output); // 0x140386c50
void Reflect_Transform_RM(float* self,const float* plane); // 0x14022d990
void* Predict_Position_RM(void* self,float time); // 0x140393b70
std::uint32_t PlanetaryDataPackClass_Save_RM(void* self,void* output); // 0x1404bbef0
}
