#pragma once
#include <cstdint>

namespace leaf {
std::uint64_t Erase_Qword_Key_LS(void* self, const std::uint64_t* key); // 0x140320330
void* Insert_Unsigned_Zero_Record_LS(void* self, void* result, const void* key); // 0x140325a40
bool Save_Reference_Settings_LS(void* self, void* writer); // 0x140340b00
bool Save_Named_Record_Settings_LS(void* self, void* writer); // 0x140344430
void Destroy_String_Settings_LS(void* self); // 0x14034a8d0
std::uint32_t Consume_Surface_Name_LS(void* text); // 0x140356f60
std::int32_t Append_Rotated_Bounds_LS(void* unused, void* object, void* vector); // 0x14035dec0
void Assign_NameRef_Hash_List_LS(void* self, const void* source); // 0x140379890
void* Insert_Empty_List_LS(void* self, void* result, const void* key); // 0x140388370
void Destroy_Container_Owner_LS(void* self); // 0x1403b54d0
bool Save_Reference_Groups_LS(void* self, void* writer); // 0x1403bf740
void Update_Camera_Transform_LS(void* self); // 0x1403c3590
void* Partition_By_Distance_LS(void* result, void* first, void* last, const float* point); // 0x1403c5390
void* Insert_Pointer_Vector_LS(void* self, void* result, const void* value); // 0x14040c020
void* Insert_Four_Dwords_LS(void* self, void* result, const void* value); // 0x14040c2a0

bool Write_Chunk_Record_Names_LS_Entry(void* self, void* writer); // 0x1403441f0
void Clear_Record_Vectors_LS_Entry(void* self); // 0x1403b5380
void Sort_Three_By_Distance_LS_Entry(void* first, void* second, void* third, const float* point); // 0x1403c5200
std::uint64_t Bucket_Count_For_Size_JL(void* self, std::uint64_t count); // 0x1403f28e0
void* Copy_Construct_Pointer_Vector_JL(void* self, const void* source); // 0x14040d040
void* Assign_And_Set_Flag_LS_Entry(void* self, const void* source); // 0x1404c4920
void Copy_Block48_LS_Entry(void* self, const std::uint32_t* source); // 0x140261bd0
void Set_Sub_Floats_LS_Entry(void* self, float a, float b); // 0x140261a80
float* Transform_Scale_Offset_LS_Entry(void* self, float* out); // 0x14020d310
void* Line_Point_LS_Entry(const void* self, void* out); // 0x14020d380
void* Line_Point_Reverse_LS_Entry(const void* self, void* out); // 0x14020d3b0
}
