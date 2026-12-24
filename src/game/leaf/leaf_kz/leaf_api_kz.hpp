#pragma once
#include <cstdint>
class ChunkReaderClass;
class ChunkWriterClass;
namespace leaf {
void* Construct_StoryEvent_KZ(void* self); // 0x1404501d0
void Destroy_Trees_And_Strings_KZ(void* self); // 0x140468030
std::uint32_t Registry_File_Date_Matches_KZ(void* self, const void* name); // 0x140475080
void* Construct_AIDiagnostics_Manager_KZ(void* self); // 0x140475660
void* Delete_Cleared_Three_Strings_KZ(void* self, std::uint32_t flags); // 0x140478d90
void* Delete_Three_Strings_KZ(void* self, std::uint32_t flags); // 0x14047d820
bool Interpolate_Keyframes_KZ(void* self, std::int32_t frame, float* a, float* b, float* position); // 0x14049d420
void* Get_Adjustment_KZ(void* self); // 0x1404b0500
std::uint32_t Load_Record_List_KZ(void* self, ChunkReaderClass* reader); // 0x1404b8a40
std::uint8_t Save_Record_Tree_KZ(void* self, ChunkWriterClass* writer); // 0x1404bbc70
void* Find_Named_Record_KZ(void* self, void* output, void* type, const void* name); // 0x1404c5bd0
std::uint8_t Save_Named_Records_KZ(void* self, ChunkWriterClass* writer); // 0x1404c6120
void* Move_Small_Hash_Map_KZ(void* self, void* source); // 0x1404dac90
void* Construct_Perception_Bindings_KZ(void* self, void* context, const std::uint64_t* pair); // 0x1404dae40
std::uint32_t Lookup_Composite_Flag_KZ(void* self, const void* name, std::uint64_t key); // 0x1404dd530
void Rehash_Name_Map_KZ(void* self, std::uint64_t count); // 0x1404e04d0
std::uint64_t Move_Large_Hash_Map_KZ(void* unused, void* destination, void* source); // 0x1404e1420
void* Find_Context_Name_Map_KZ(const void* name, void* context); // 0x1404e1e50
void Reset_Name_Map_Vector_KZ(void* self, void* storage, std::uint64_t count, std::uint64_t capacity); // 0x1404e4ec0
void Tidy_Three_Strings_KZ_Entry(void* self); // 0x14047d720
void Clear_Three_Strings_KZ_Entry(void* self); // 0x140478020
void* Find_String_Bucket_Range_KZ_Entry(void* self, void* out, const void* key, std::uint64_t hash); // 0x1404da0a0
}
