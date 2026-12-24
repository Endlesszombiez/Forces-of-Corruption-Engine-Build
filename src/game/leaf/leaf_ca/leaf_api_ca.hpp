#pragma once
#include <cstdint>
#include <string>
class ChunkWriterClass;
namespace leaf {
void Finish_Pending_Group_CA(void* self); // 0x1403bf660
float Sum_Production_Intervals_CA(std::uintptr_t unused,void* object,std::int32_t index); // 0x140401ba0
float Mean_Aggregate_Value_CA(void* self); // 0x140405230
std::uint32_t All_Collected_Object_Gates_CA(std::uintptr_t unused,void* object); // 0x1404357d0
void Set_Modal_Suspension_CA(void* self,bool enable); // 0x14044afe0
void* Lookup_Uppercase_Name_CA(void* self,const std::string* name); // 0x140479210
bool Apply_Light_Configuration_CA(void* self,void* object); // 0x14048e880
float Integrated_Ramp_CA(std::uintptr_t unused,float position,float rise,float fall); // 0x14049bb40
bool Save_Timed_Type_CA(void* self,ChunkWriterClass* writer); // 0x1404ad6d0
void Destroy_Child_Objects_CA(std::uintptr_t unused,void* object,void* reporter); // 0x1404f3a20
bool Group_Contains_Object_CA(void* self,void* object); // 0x1404f72e0
float* Union_Positive_Rectangles_CA(float* out,const float* a,const float* b); // 0x1406b0c90
std::string* Copy_Stored_Name_CA(void* self,std::string* out); // 0x1406f5460
}
