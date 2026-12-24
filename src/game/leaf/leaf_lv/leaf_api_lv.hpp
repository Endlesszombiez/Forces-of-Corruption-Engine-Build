#pragma once
#include <cstdint>

namespace leaf {
std::uintptr_t Steam_Call_Result_Run_LV(void* self, void* result, std::uintptr_t, std::uintptr_t r9); // 0x14007c360
void alRenderable_Update_Parent_LV(void* self); // 0x14012ef10
void alTerrain_Submit_Render_LV(void* self, void* context); // 0x140132350
std::uint32_t Vertex_Type_Size_LV(std::int32_t index); // 0x14017c470
std::uint32_t Vertex_Type_Format_LV(std::int32_t index); // 0x14017c490
std::uint32_t Vertex_Type_Read_Position_LV(std::int32_t index, const void* vertex, void* position); // 0x14017c510
std::uint32_t Vertex_Type_Read_Normal_LV(std::int32_t index, const void* vertex, void* normal); // 0x14017c530
std::uint32_t Vertex_Type_Pack_LV(std::int32_t index, void* vertex, const void* general); // 0x14017c550
std::uint32_t Reset_Timer_Base_LV(); // 0x1401fe270
void Invoke_Command_Bar_Options_LV(void* self); // 0x14030ac30
void FrameSyncEvent_Execute_LV(void* self); // 0x1404c1e50
}
