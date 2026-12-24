#pragma once
#include <cstdint>
namespace leaf {
void* Insert_Name_Pointer_LR(void* self, void* result, void* key); // 0x1402499d0
void* Insert_Name_Dword_LR(void* self, void* result, void* key); // 0x140250c60
void* Insert_Name_Byte_LR(void* self, void* result, void* value); // 0x1402542d0
std::uint8_t Save_Field_Records_LR(void* self, void* writer); // 0x140264f50
std::uint32_t Build_Quad_Vertices_LR(void* self, void* records, std::int32_t* index); // 0x14026ba90
void Expand_Mask_RGBA_LR(void* self, const std::uint8_t* mask, void* pixels, std::int32_t pitch, float scale); // 0x14026d120
void* Delete_Five_String_Records_LR(void* self, std::uint32_t flags); // 0x140272aa0
void Post_Object_Records_LR(void* self, void* object, std::int32_t mode, std::uint8_t flag); // 0x14028a080
void* Partition_Object_Distance_LR(void* result, void* first, void* last, const float* origin); // 0x1402990e0
void* Insert_Id_Vector_LR(void* self, void* result, const std::int32_t* key); // 0x140299d70
void* Construct_Game_Object_Manager_LR(void* self); // 0x14029a0c0
std::uint64_t Move_Records48_LR(void* self, std::int32_t destination, std::int32_t source, std::int32_t count); // 0x1402b2fe0
void* Partition_Float_Pairs_LR(void* result, void* first, void* last); // 0x1402c3300
void* Partition_Float_Triples_LR(void* result, void* first, void* last, std::uint8_t unused); // 0x1402c3670
void Build_Radial_Fan_LR(void* unused, void* self, void** vertices, void** indices, std::uint16_t* base); // 0x1403078c0
}
