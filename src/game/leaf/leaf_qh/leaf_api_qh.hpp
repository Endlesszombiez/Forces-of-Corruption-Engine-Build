#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Resize_Type_Selection_Vector_QH(void* self,std::int32_t count,std::uint8_t activate,std::uint8_t preserve); // 0x140304540
std::uintptr_t TacticalAIManagerClass_Clear_Systems_QH(void* self); // 0x1405f5d70
void* Find_Mode_Rule_Result_QH(void* self,void* player,std::uint8_t side); // 0x14035db50
std::uintptr_t Advance_Camera_Track_QH(void* self); // 0x14044c7a0
std::uint32_t LandModeClass_Save_QH(void* self,void* stream); // 0x1403bafd0
std::uint32_t SpaceModeClass_Save_QH(void* self,void* stream); // 0x1404d9300
void* Create_Story_Event_QH(std::uint32_t type); // 0x140453310
void Destroy_Text_Record_QH(void* self); // 0x14053ee10
std::uint32_t Initialize_Transition_Resources_QH(); // 0x14017dc80
float Update_Team_Movement_Speed_QH(void* self); // 0x1405aaf70
}
