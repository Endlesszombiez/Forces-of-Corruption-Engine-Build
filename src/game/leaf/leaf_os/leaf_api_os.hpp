#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Position_Menu_Version_Text_OS(); // 0x1400c6b80
void** Copy_References_18_OS(void** first,void** last,void** out); // 0x1400cc7b0
std::uintptr_t Texture_Get_Size_OS(void* self,void* width,void* height); // 0x14013e360
std::uintptr_t End_Scene_And_Release_Targets_OS(); // 0x1401781f0
void* alD3dRenderTarget_Destroy_OS(void* self); // 0x140198020
std::uint32_t Bind_Depth_Buffer_OS(void* self); // 0x140198b00
std::uintptr_t Set_Wipe_Direction_OS(void* self,const float* direction); // 0x1401b1da0
void* WinsockAsyncSocketImpl_Delete_OS(void* self,std::uint32_t flags); // 0x1402276d0
std::uintptr_t Request_Cursor_Visibility_OS(void* self,std::uint8_t show); // 0x140262490
std::uintptr_t Set_Hierarchy_Model_Flag_OS(void* self,std::uint8_t value); // 0x140265b70
std::uintptr_t Reset_Animation_Request_OS(void* self); // 0x140278e80
void* First_Player_With_Flag_OS(void* self); // 0x140281400
std::uintptr_t Clear_Ten_Render_Records_OS(void* self); // 0x1402e9c30
std::uintptr_t Reset_Map_And_Buffer_OS(void* self); // 0x140321220
void** Copy_References_08_OS(void** first,void** last,void** out); // 0x140366a20
std::uintptr_t Reset_Owned_Buffer_OS(void* self); // 0x14052af00
std::uintptr_t StoryPlot_Reset_Events_OS(void* self); // 0x14052fc10
std::uintptr_t Query_Targeting_At_Object_OS(void* self,void* target,void* context); // 0x140568340
void* AIDiagnosticsClass_Get_Text_OS(void* self,void* output); // 0x1405f67f0
std::uintptr_t WalkLocomotorBehaviorClass_Stop_OS(void* self); // 0x14061e440
void* Create_Land_Game_Evaluator_OS(); // 0x1406d4d50
void* Create_Land_Location_Evaluator_OS(); // 0x1406d5620
bool HackAbilityClass_Can_Hack_OS(void* self,void* target); // 0x140701b60
std::uint32_t Compare_Ramp_And_Release_OS(void** first,void** second); // 0x1407220c0
} // namespace leaf
