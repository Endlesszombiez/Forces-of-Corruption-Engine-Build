#pragma once
#include <cstdint>
class ChunkWriterClass;
namespace leaf {
void* Object_Bounds_Or_Zero_CR(void* self); // 0x140405320
bool Path_State_Is_Idle_CR(void* self); // 0x14041ce90
void Capture_Command_Object_IDs_CR(void* self,void* objects,void* target,std::uint32_t value,std::int32_t command,std::uint32_t flags); // 0x140429da0
bool Any_Contained_Type_Matches_CR(void* self,void* container,void* target); // 0x140431770
float Maximum_Contained_Type_Value_CR(void* self,float stopValue); // 0x140431b50
void Set_Unique_Tracked_Object_CR(void* self,void* object,std::uint8_t enabled); // 0x14044aae0
std::int32_t Find_Type_In_Category_CR(std::int32_t type,std::int32_t category); // 0x1404acd50
std::int32_t Last_Matching_Vector2_Record_CR(void* self,const float* point); // 0x1404b7ab0
void** Find_U64_Hash_Node_CR(void* self,void** result,const std::uint8_t* key); // 0x140496570
void* Find_Named_Registry_Object_CR(const char* name); // 0x140488e00
bool Path_Record_Sequences_Equal_CR(const void* self,const void* other); // 0x14040ded0
void** Erase_Path_Record_CR(void* self,void** result,void* position); // 0x140425ac0
std::uint8_t Save_Pointer_Range_CR(ChunkWriterClass* writer,void* range,std::uint32_t chunk,void* context,std::uint32_t flags); // 0x14040a790
std::uint8_t Save_Intrusive_Object_List_CR(ChunkWriterClass* writer,void* list,void* context,std::uint32_t flags); // 0x1404f98a0
}
