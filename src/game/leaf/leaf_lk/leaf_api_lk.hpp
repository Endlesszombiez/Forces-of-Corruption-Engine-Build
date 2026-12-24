#pragma once
#include <cstdint>

namespace leaf {
std::int32_t Initialize_Global_Large_Node_Table_LK(); // 0x140014c50
std::int32_t Initialize_Global_Name_Tree_LK(); // 0x140019100
std::int32_t Initialize_Global_Small_Node_Table_LK(); // 0x14001a900
void* Delete_Players_Command_LK(void* self, std::uint32_t flags); // 0x14001f7a0
void* Delete_Std_Exception_LK(void* self, std::uint32_t flags); // 0x14001f810
void Release_Registered_Block16_LK(void* self); // 0x140025a50
void Release_Registered_Byte_Unchecked_LK(void* self); // 0x14002dd00
void Release_Registered_Byte_LK(void* self); // 0x14004b1e0
std::uint32_t Compare_Object_Wide_Names_LK(void* unused, const void* left, const void* right); // 0x14008c840
void Set_Load_Progress_LK(float progress); // 0x14008e8c0
void Check_Disconnect_Timeout_LK(std::uint32_t time); // 0x14009ba60
void* Construct_Player_Description_LK(void* self); // 0x1400cc8d0
bool Queue_Selected_Speech_LK(); // 0x1400f9fa0
bool Queue_Selected_Speech_With_Player_LK(); // 0x1400f9fe0
std::uint64_t Set_Global_Target_Byte_LK(std::uint8_t value); // 0x140105f90
void Set_Dialog_Mode_Flags_LK(std::uint32_t mode); // 0x14012acf0
void Close_Dialog_On_Zero_LK(const std::int32_t* value); // 0x14012b030
void* Destroy_Terrain_Shadow_Blob_LK(void* self); // 0x14012f4e0
float Get_Global_Render_Value_LK(float* result); // 0x14013d8f0
void* Construct_Al_Renderable_LK(void* self); // 0x14013f590
void* Destroy_Al_Renderable_LK(void* self); // 0x14013f770
void* Delete_Al_Renderable_LK(void* self, std::uint32_t flags); // 0x14013ffa0
void* Copy_Records48_LK(const void* first, const void* last, void* destination); // 0x140148230
bool Classify_Render_Box_LK(void* self, const void* const* view); // 0x1401598c0
const void* Copy_Records44_LK(void* unused, const void* first, const void* last, void* destination); // 0x14015d5d0

// One-line exports appended to the existing owners.
void Destroy_Console_Command_Name_LK_Entry(void* self); // 0x14001ec70
void* Pointer_Vector_48_Element_LK_Entry(void* self, std::int32_t index); // 0x140320d20
std::uint64_t Clear_Target_Flag_LK_Entry(void* self, float value, std::uint8_t enabled, float zero, float scale); // 0x140271700
}
