#pragma once
#include <cstdint>
class ChunkWriterClass;
namespace leaf {
bool Compare_Selection_Distance_QC(void* first, void* second); // 0x14043b320
void* Insert_Qword_Tree_QC(void* self, void* out, const void* key); // 0x1404961c0
void* Insert_Object_Tasks_Copy_QC(void* self, void* out, void* value); // 0x1404d19e0
void* Insert_Object_Tasks_Move_QC(void* self, void* out, void* value); // 0x1404d1eb0
void* Insert_Composite_Move_QC(void* self, void* out, void* value); // 0x1404da590
void* Insert_Composite_Copy_QC(void* self, void* out, const void* value); // 0x1404da7a0
void* Copy_Name_Nested_Hash_QC(void* self, const void* source); // 0x1404e0b50
bool Project_To_Collision_Boundary_QC(void* object, void* peer, float* output); // 0x14067c1a0
std::uint32_t Save_Object_Record_QC(void* self, ChunkWriterClass* writer); // 0x140693200
}
