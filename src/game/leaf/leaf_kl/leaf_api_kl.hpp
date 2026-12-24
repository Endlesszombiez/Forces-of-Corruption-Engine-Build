#pragma once
#include <cstdint>
namespace leaf {
void* Copy_Shape_Range_KL(void*, void* first, void* last, void* output);  // 0x140359f00
void Copy_Shape_Range_Void_KL(void*, void* first, void* last, void* output);  // 0x14035a000
void* Construct_Shape_Record_KL(void* self);  // 0x14035ac50
void* Construct_Type_Option_Flags_KL(void* self);  // 0x140367100
void Append_Filtered_Type_Pointers_KL(void* self, void* output, std::int32_t bit);  // 0x140407f60
void Truncate_Path_Arrays_KL(void* self, std::uint32_t index);  // 0x140411560
std::uint32_t Lookup_Name_Index_KL(void* self, const void* text);  // 0x140427410
void* Construct_Spatial_State_KL(void* self, void* object);  // 0x140440be0
void* Lookup_Type_Name_KL(void* self, const void* text);  // 0x140471360
void* First_Filtered_Map_Value_KL(void* self, std::uint8_t flag_c9, std::uint8_t flag_c8);  // 0x140479750
void* Find_Named_Record_KL(void* self, const void* key);  // 0x14047bd60
void* Find_Named_Record_Or_Default_KL(void* self, const void* key);  // 0x14047be50
std::uint32_t Cached_File_Crc_KL(void*, void* record);  // 0x14047c580
void Destroy_List_Record_KL(void* self);  // 0x1404b3e40
void Reserve_Records24_KL(void* self, std::uint64_t capacity);  // 0x1404bde50
bool Grid_Point_Is_Clear_KL(void* self, const float* point);  // 0x1404c0e00
void* Assign_Registered_Text_KL(void* self, const void* source);  // 0x1404c4940
void Update_Hash_Entry_KL(void* self, const void* key_object, std::uint64_t value, std::uint64_t auxiliary);  // 0x1404d2b00
bool Any_Unrelated_Object_In_Radius_KL(void* self, std::uint32_t key, const float* point);  // 0x1404d8d10
std::uint64_t Lookup_Global_Hash_Value_KL(std::uint32_t key);  // 0x1404dd450
}
