#pragma once
#include <cstdint>
class ChunkWriterClass;
namespace leaf {
void* Insert_Identity_Dword_QJ(void* self,void* output,const void* value); // 0x1402220f0
void* Insert_Integer_Pointer_QJ(void* self,void* output,const void* value); // 0x140241df0
void* Insert_Dword_Pointer_QJ(void* self,void* output,const void* value); // 0x1402d1860
void* Insert_Pair_Auto_Growth_QJ(void* self,void* output,const void* value); // 0x140257870
void* Insert_Pair_QJ(void* self,void* output,const void* value); // 0x140258fe0
void* Insert_String_Pointer_QJ(void* self,void* output,const void* value); // 0x14023b240
void Copy_Table_Range_QJ(void*,const void* first,const void* last,void* destination); // 0x140222690
std::uint32_t Build_Frustum_QJ(void* self,const std::uint32_t* matrix,const float* minimum,const float* maximum,float nearZ,float farZ); // 0x140232df0
void Rotate_Vector_Quaternion_QJ(const float* q,const float* v,float* out); // 0x140234d90
std::uint64_t Copy_Named_Record_QJ(void*,void* destination,const void* source); // 0x14025d310
bool Release_Cached_Raster_QJ(void* self,void* object); // 0x140260f10
void Expand_Scene_Bounds_QJ(void* self,float horizontal,float value); // 0x1402753e0
void Destroy_Mode_Manager_QJ(void* self); // 0x140289750
std::uint32_t Save_Object_List_QJ(void* self,ChunkWriterClass* writer,std::uint8_t flag); // 0x140297d50
bool Append_Record48_QJ(void* self,const void* value); // 0x14029ba80
bool Prepend_Record88_QJ(void* self,void* value); // 0x14029bb40
void* Pop_Command_Packet_QJ(void*,void* source,std::uint32_t* command); // 0x1402c1000
void* Delete_Named_Elements_QJ(void* self,std::uint32_t flags); // 0x1402dc850
void Position_Ten_Components_QJ(void* self); // 0x1402fca50
void* Construct_Environment_QJ(void* self); // 0x140271d20
void Initialize_Spherical_Samples_QJ(); // 0x1402378a0
std::uintptr_t Start_Thread_QJ(void* self); // 0x14022e490
std::int32_t Add_Reference_Count_QJ(void* self,std::uint64_t key,std::uint32_t increment); // 0x1402821b0
} // namespace leaf
