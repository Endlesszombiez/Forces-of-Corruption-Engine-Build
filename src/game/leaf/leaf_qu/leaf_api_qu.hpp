#pragma once
#include <cstdint>

namespace leaf {
void* GUIGadgetProgressbarClass_Delete_QU(void* object, std::uint32_t flags); // 0x1401f22e0
void* alParticleGroup_Delete_QU(void* object, std::uint32_t flags); // 0x140175d80
void* Fogged_Planet_Force_Delete_QU(void* object, std::uint32_t flags); // 0x1406d85e0
bool Create_Simple_Render_Task_QU(void* object, void* state); // 0x1403801d0
std::uintptr_t Set_Signal_Target_QU(void* object, void* target); // 0x1406e1690
void* GUIGadgetRadiobuttonClass_Delete_QU(void* object, std::uint32_t flags); // 0x1401f13e0
void* LuaFOWCellsClass_Delete_QU(void* object, std::uint32_t flags); // 0x1406a5320
void* Create_Perception_System_QU(void* object); // 0x1405f52e0
std::uint8_t Save_Story_Value_QU(void* object, void* writer); // 0x140462f20
std::uint8_t Save_Evaluator_Values_QU(void* object, void* writer, std::uint8_t mode); // 0x1406e4760
std::uint32_t Codec_Unshift_QU(void* object, std::uint64_t* state, char* first, char* last, char** next); // 0x140582a50
std::uintptr_t Apply_Range_To_Players_QU(void* object, void* owner); // 0x140537660
bool Can_Relate_Component_QU(void* object, void* first, void* second); // 0x1406eef00
float* Get_Text_Metric_Ratios_QU(void* object, std::uint32_t* zero_width, float* width_ratio, std::uint32_t* zero_height, float* height_ratio); // 0x140278710
} // namespace leaf
