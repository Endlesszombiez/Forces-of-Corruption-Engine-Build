#pragma once
#include <cstdint>
namespace leaf {
void Texture_Transform_Rows_CK(const float* parameters, float time, float* first, float* second); // 0x14015d880
float* Add_Saturated_Color_CK(const float* first, float* result, const float* second); // 0x1401f9700
std::uint32_t Classify_Point_Six_Planes_CK(const void* self, const float* point); // 0x14020bd00
float* Screen_To_Texture_CK(void* self, float* result, float x, float y); // 0x14026b270
void* Assign_Three_String_Record_CK(void* self, const void* source); // 0x14010a170
void* Move_Pair_Vector_CK(void* self, void* source); // 0x14010efd0
std::uint32_t Reserve_Count_CK(void* self, std::uint32_t count, std::uint8_t force); // 0x14023c340
std::int32_t Query_Hook_Progress_CK(void* self, std::uint32_t value, std::int32_t* count, std::int32_t* complete); // 0x1401d2a90
void Save_Key_Settings_CK(void* self, void* profile); // 0x140212d80
void Load_Key_Settings_CK(void* self, void* profile); // 0x140212e60
bool Indexed_List_Has_Related_Object_CK(void* self, void* object, std::int32_t index); // 0x14025a250
bool Insert_Reference_Pointer_CK(void* self, const void* value, std::int32_t index); // 0x14025c330
void Add_Unique_Callback_Context_CK(void* self, void* callback, void* context); // 0x140206580
char* Lowercase_Base_Name_CK(char* result, const char* path); // 0x1401438b0
}
