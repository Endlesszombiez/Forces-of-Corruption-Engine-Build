#pragma once
#include <cstdint>
namespace leaf {
void* Adjust_Inspect_Heap_PT(void* base, std::int64_t hole, std::int64_t count, void* value, bool (*compare)(void*, void*)); // 0x14010d830
bool Record_Bar_Frame_PT(void* texture,void* bink,unsigned width,unsigned height);
std::uintptr_t Copy_Bink_To_Texture_PT(void* self, void* bink); // 0x14018ddc0
std::uintptr_t End_Ice_Effect_PT(void* self); // 0x140193e00
std::uintptr_t Copy_Editbox_Selection_PT(void* self); // 0x1401f4180
void Clear_Eight_Dynamic_Vectors_PT(void* self); // 0x1404fc6e0
float Movement_Time_Factor_PT(void* self, void* object); // 0x140372ae0
float Movement_Scaled_Factor_PT(void* self, void* object); // 0x140373080
float* Clamp_Position_To_Mode_PT(void* self, float* point, void* object); // 0x140583150
float Scroll_Progress_PT(void* self); // 0x1401d5d00
std::uintptr_t Set_Editbox_Selection_Style_PT(void* self, std::uint8_t enabled); // 0x1401f54b0
std::uintptr_t Set_Object_List_Counters_PT(void* self, std::uint8_t down); // 0x14033ff50
std::uintptr_t Set_Object_Behavior_Counters_PT(void* self, std::uint8_t up, std::uint8_t locomotor); // 0x1406331e0
std::uint32_t Release_Render_Globals_PT(); // 0x14017ee50
std::uintptr_t Send_Connection_State_Packet_PT(void* unused, void* state); // 0x14024ffd0
std::uintptr_t Reset_Tactical_Components_PT(void* self); // 0x1402f8d00
std::uintptr_t Set_Tactical_Component_Positions_PT(void* self); // 0x1402fcc10
std::uintptr_t Remove_Attached_Model_PT(void* self); // 0x1403a5840
std::uintptr_t Release_Mode_Selection_PT(void* self); // 0x140035b10
std::uintptr_t Release_Selection_References_PT(void* unused, void* object); // 0x1403c1d80
std::uintptr_t Release_Selection_Models_PT(void* unused, void* object); // 0x1403c1e60
}
