#pragma once
#include <cstdint>
namespace leaf {
void* Get_Item_470_If_Count_Positive_Entry(void* self); // 0x1402ad0e0
bool Erase_Record108_Keep_Order_JE_Entry(void* self, std::int32_t index); // 0x1400c3b10
void Rehash_Integer_Table_KU(void* self, std::uint64_t requested); // 0x140048860
void Tidy_Internet_Player_Vector_KU(void* self); // 0x14007b310
std::uint32_t Collect_Team_Ids_KU(); // 0x140083c10
void Populate_Dialog_Lines_KU(void* name, void* value); // 0x140094030
void Filter_Server_List_KU(); // 0x1400c3200
void Update_Server_Filter_Controls_KU(); // 0x1400c4b00
void Populate_Alternate_Dialog_Lines_KU(void* name, void* value); // 0x1400da250
void Make_Wide_Name_Heap_KU(void* first, void* last); // 0x1400da6b0
void* Sift_Wide_Name_Heap_KU(void* data, std::int64_t hole, std::uint64_t count, void* value); // 0x1400daf30
void Append_Story_Recap_KU(void* value); // 0x140108720
void Append_Blank_Story_Lines_KU(std::int32_t count); // 0x1401091b0
std::uint32_t Select_Story_Goal_KU(const char* name, std::int32_t category); // 0x140109d30
void Sum_Story_Statistics_KU(); // 0x14010bd40
void Rehash_String_Table_KU(void* self, std::uint64_t requested); // 0x14011fa50
void* Assign_Dword_Record_KU(void* destination, const void* source); // 0x140130720
void Build_Texture_Transform_KU(void* self); // 0x140134e80
float Query_Terrain_Height_KU(void* self, const float* position); // 0x140136660
bool Camera_Pixel_Ray_KU(void* self, std::int32_t x, std::int32_t y, float* origin, float* direction); // 0x140140fa0
void* Construct_Asset_Manager_KU(void* self); // 0x1401419f0
} // namespace leaf
