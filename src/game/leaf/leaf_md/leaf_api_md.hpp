#pragma once
#include <cstdint>
namespace leaf {
float* Path_Lateral_Correction_MD(void* self, float* out, void* path, std::uint32_t index, const float* point); // 0x14042d440
std::uint32_t Save_Global_Records_MD(void* writer); // 0x14047f3f0
void Rehash_String_Seed_MD(void* self, std::uint64_t count); // 0x140483470
void* Construct_Name_Owner_MD(void* self); // 0x14048b300
void Rehash_Qword_MD(void* self, std::uint64_t count); // 0x1404989b0
void Set_Attacker_Entry_MD(void* self, void* entry); // 0x1404ab550
void Rehash_Object_Id_MD(void* self, std::uint64_t count); // 0x1404d6680
std::uint32_t Save_Identity_List_MD(void* self, void* writer); // 0x1404e69a0
void Select_Weighted_Record_MD(void* self, float scale, void* key, void* records, std::uint32_t* selected); // 0x14060c200
void* Construct_Planet_Reachability_MD(void* self, void* owner, void* context); // 0x140663530
void* Construct_Composite_MD(void* self, const void* source); // 0x1406709a0
bool Save_Spatial_Owner_MD(void* self, void* writer); // 0x1406b5250
void Assign_Dword_Flag_Hash_MD(void* self, const void* source); // 0x1406d66a0
bool Collect_Unlisted_First_MD(void* self, void* source, float radius, void* output); // 0x1406fed40
bool Collect_Unlisted_Second_MD(void* self, void* source, float radius, void* output); // 0x140711eb0
// Required exports of existing anonymous implementations; see REPORT.txt.
std::int64_t Hash_String_To_Seed_MD_Entry(void* self, const void* key); // 0x140482ca0
void* Copy_Record52_Head_MD_Entry(void* self, void* out, std::uint32_t index); // 0x14054feb0
void Rotate_Float_Pair_By_Angle_Approx_MD_Entry(float* pair, float angle); // 0x1404aaa40
bool Write_Micro_Record_Text_MD_Entry(void* self, void* writer); // 0x14047f210
bool Write_Saved_Record_Chunk_MD_Entry(std::uint64_t self, void* writer); // 0x1404e6810
bool Write_Four_Group_Record_MD_Entry(void* self, void* writer); // 0x1406b53d0
}
