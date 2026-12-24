#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t File_CRC_SL(const char* filename, std::uint32_t previous); // 0x14004f060
std::uintptr_t Handle_Value_Signal_SL(void* self, std::uintptr_t pass_rdx, std::uintptr_t event, std::uintptr_t pass_r9); // 0x140731f00
void* Insert_Record16_SL(void* self, void* position, const void* value); // 0x14010c400
void Assign_Pairs8_SL(void* self, const void* first, const void* last); // 0x1405a5c60
void* Insert_Pointer_Vector_SL(void* self, void* position, const void* value); // 0x1404381d0
void Grow_Vector_Pairs_SL(void* self, std::uint64_t count, const std::uint8_t* value); // 0x14019c6f0
void Transform_Random_Point_SL(void* self, float* point, float* direction, std::uint8_t state); // 0x14014d010
}
namespace leaf {
void Grow_Records10_SL(void* self, std::uint64_t count); // 0x1401a4740
void Grow_Mask_Records40_SL(void* self, std::uint64_t count); // 0x140673490
void* Insert_Dword_SL(void* self, void* position, const std::uint32_t* value); // 0x1402d1630
std::uintptr_t Assign_Records28_SL(void* self, const void* first, const void* last); // 0x14016b9b0
void* Grow_TextureRects_SL(void* self, std::uint64_t count); // 0x1401ca3e0
void* Insert_Locomotor_Element_SL(void* self, void* position, const void* value); // 0x1405538c0
void* Insert_Text_Record208_SL(void* self, void* position, const void* value); // 0x1400799f0
void Grow_Keyed_Text_SL(void* self, std::uint64_t count); // 0x14024c7a0
}
namespace leaf {
void Resize_Word_Vector_SL(void* self, std::uint32_t count, std::uint8_t activate, std::uint8_t preserve); // 0x140339350
void* Erase_Bit_Range_SL(void* self, void* output, const void* first, const void* last); // 0x14067ddc0
void Measure_Text_Prefix_SL(void* self); // 0x1403509e0
bool Read_Budget_Allowances_SL(void* self, void* cursor); // 0x140672d20
std::uintptr_t Draw_Buffer_Primitives_SL(std::int32_t vertex_buffer, std::uint32_t first, std::int32_t index_buffer, std::uint32_t start_index, std::uint32_t vertices, std::uint32_t primitives, std::int32_t type, std::uint32_t effect, std::int32_t alternate, std::int32_t cull); // 0x1401805b0
}
namespace leaf {
bool Add_Outgoing_Event_SL(void* self, void* value); // 0x1403b01f0
void Collect_Selection_Rect_SL(void* self, void* output, const float* first, const float* last); // 0x1402f67c0
}
namespace leaf {
bool Can_Advance_Frame_SL(void* self, std::uint32_t now, std::int32_t* delay, std::uint8_t* command_wait); // 0x14027c5f0
float Compute_Alignment_Income_SL(void* unused, void* object, void* breakdown); // 0x1403f4f90
}
namespace leaf {
bool Team_Target_In_Range_SL(void* self, const float* from, void* target, void* hardpoint, const float* override_position); // 0x1405673b0
}
