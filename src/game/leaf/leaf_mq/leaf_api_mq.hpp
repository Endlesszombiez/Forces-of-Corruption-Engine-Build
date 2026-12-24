#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t GUIGadgetTrackbarSliderClass_Reset_MQ(void* self); // 0x1401d6000
std::uintptr_t GUIGadgetEditboxClass_Animate_MQ(void* self,float value); // 0x1401e73d0
std::uintptr_t GUIGadgetVScrollbarClass_Animate_MQ(void* self,float value); // 0x1401ed620
std::uintptr_t GUIGadgetPushbuttonClass_Reset_MQ(void* self); // 0x1401ef380
std::uintptr_t GUIGadgetProgressbarClass_Reset_MQ(void* self); // 0x1401f29a0
std::uintptr_t GUIGadgetProgressbarClass_Animate_MQ(void* self,float value); // 0x1401f2e60
std::uintptr_t DrawRectClass_Move_MQ(void* self,float x,float y); // 0x14026c820
bool PositionWrapper_Equals_MQ(void* self,void* other); // 0x14060ef00
void Create_Draw_Primitive_MQ(void* unused,void* vector,const float* rect,const void* color); // 0x1401f3510

bool alD3dEffect_On_Lost_Device_MQ(void* self); // 0x1401ae640
void* alD3dTransitionEffectAlphaFade_Delete_MQ(void* self,std::uint32_t flags); // 0x1401b24c0
std::uintptr_t LandModeClass_Remove_Zone_MQ(void* self,std::int32_t index); // 0x1403baaf0
bool TeamLocomotorBehaviorClass_Set_Destination_MQ(void* self,const float* destination); // 0x14062fe10
bool Evaluate_Planet_Flag205_MQ(void* self,void* context,double* result); // 0x14065bb30
bool Evaluate_Planet_Flag206_MQ(void* self,void* context,double* result); // 0x14065bc70
bool GalacticGoalSystemClass_Contains_Or_Unreachable_MQ(void* self,void* goal); // 0x1406b84f0
bool EnableRadarAbilityClass_Remove_MQ(void* self,void* object,void* target); // 0x1406f9830

std::uintptr_t Update_Draw_Primitives_MQ(float elapsed); // 0x140195650
std::uintptr_t alSimpleScene_Add_Renderable_MQ(void* self,void* renderable); // 0x1401b34a0
void* AIPlanetBuildQueueClass_Delete_MQ(void* self,std::uint32_t flags); // 0x14053b720
}
