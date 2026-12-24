#pragma once
#include <cstdint>

// Entries supplied by other groups.
void* Element16_At(void* base, std::int32_t index); // 0x1401fe0d0
namespace leaf {
void* Construct_CountedRecordArray_Entry(void* self); // 0x140490610, leaf_it.cpp
void Zero_Object_6c_Entry(void* self); // 0x1402364c0

std::int32_t Initialize_Mode_Manager_KO(); // 0x140016fa0
std::int32_t Initialize_Tree_Text_Globals_KO(); // 0x140018ae0
void Destroy_Internet_Player_KO(void* self); // 0x14001ece0
void* Delete_Strings_KO(void* self, std::uint32_t flags); // 0x14001eef0
void* Delete_WStrings_KO(void* self, std::uint32_t flags); // 0x14001f020
void* Delete_Text_Pairs_KO(void* self, std::uint32_t flags); // 0x14001f520
std::uint64_t Assign_Qword_Storage_KO(void* self, std::uint64_t count, std::uint64_t value); // 0x140048250
void* Move_Five_Text_Records_KO(void* first, void* last, void* destination); // 0x14007a3b0
void Dispatch_Play_List_KO(void* value); // 0x1400c9790
std::int32_t Compare_Ranked_Wide_Names_KO(const void* left, const void* right); // 0x140104510
void* Find_String_Hash_Position_KO(void* self, void* result, const void* key, std::uint64_t hash); // 0x14011f570
void Append_Geometry_KO(void* self, void** vertices, std::uint16_t** indices, std::uint32_t* base); // 0x14012fe50
std::uint32_t Coordinates_To_Grid_KO(void* self, float x, float y, std::int32_t* out_x, std::int32_t* out_y); // 0x140136000
std::uint32_t Resolve_Asset_Path_KO(const char* original, char* path, char* normalized); // 0x14013f450
bool Read_Cone_Chunks_KO(void* self, void* input); // 0x14014b300
std::uint8_t Query_Vertical_Segment_KO(void* self, const float* position); // 0x140155d90
void Read_Transformed_Vertex_KO(void* self, std::int32_t index, float* output); // 0x140169b60
std::uint32_t Set_Presentation_Parameters_KO(void* window, const void* rectangle); // 0x14017a010
void Reset_Render_Globals_KO(); // 0x140195820
void Destroy_Three_Vector_Range_KO(void* first, void* last); // 0x1401a1500
}
