#pragma once
#include <cstdint>

namespace leaf {
bool Insert_Dependency_Link_KK(void* owner, void* destination, void* source, std::uint8_t unique);  // 0x14020ab10
void Fill_Bit_Array_KK(void* self, std::uint8_t value);  // 0x14020b9e0
void* Construct_Wide_Name_Set_KK(void* self);  // 0x1402260d0
void* Read_Axis_Triple_KK(void* self, void* out, std::uint32_t index);  // 0x14022fd70
void Reserve_Records28_KK(void* self, std::uint64_t capacity);  // 0x140231b10
void Prepare_Quaternion_Angle_KK(const float* first, const float* second, void* out);  // 0x1402358e0
void Destroy_String_List_Nodes_KK(void* unused, void* list);  // 0x140241a90
void Reserve_Records32_KK(void* self, std::uint64_t capacity);  // 0x14024c4a0
void Move_Two_String_Records_KK(void* unused, void* first, void* last, void* destination);  // 0x140250720
void Move_Tagged_Two_String_Records_KK(void* unused, void* first, void* last, void* destination);  // 0x140253970
std::uint32_t Write_Scaled_Quad_KK(void* self, std::int32_t scale, std::uint32_t color);  // 0x14026b5d0
void Reset_Shift_Table_Owner_KK(void* self);  // 0x14027d570
void Clear_Tree_Hash_Map_KK(void* self);  // 0x140289530
void Destroy_Two_String_Records72_KK(void* unused, void* first, void* last);  // 0x1402cb610
void Destroy_Ten_String_Owner_KK(void* self);  // 0x1402db820
void* Assign_Pointer_Vector_Record_KK(void* self, void* source);  // 0x1402dc3e0
void* Guarded_Record32_KK(void* self, std::uint32_t category, std::int32_t index);  // 0x14033e210
void Destroy_Two_String_Records80_KK(void* unused, void* first, void* last);  // 0x14033f600
void* Move_Vector_Records48_KK(void* first, void* last, void* destination);  // 0x140341190
void Set_Record_Colors_KK(void* self, const float* rgba);  // 0x1403511c0

// Entry-point appends to recovered helper owners.
std::uint32_t Take_Record_Slot_KK_Entry(std::int32_t step, void** record, std::int32_t* next);
void Initialize_Dword_Shift_Table_KK_Entry(void* table);
void* Erase_Keyed_Node_Range_KK_Entry(void* map, void* first, void* last);
}
