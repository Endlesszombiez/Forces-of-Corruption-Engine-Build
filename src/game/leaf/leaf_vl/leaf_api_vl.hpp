#pragma once
#include <cstdint>
namespace leaf {
void Erase_String_Tree40_VL(std::uintptr_t a,std::uintptr_t b,void* node); // 0x1400e8fe0
void Erase_String_Tree48_VL(std::uintptr_t a,std::uintptr_t b,void* node); // 0x14006ad60
void Clear_Child_Tree_VL(void* self); // 0x1405f6080
void* Delete_Text_Button_VL(void* self,std::uint32_t flags); // 0x14034b150
std::uint32_t Count_Type_Dependencies_VL(void* self,void* type,std::uint8_t all); // 0x140281c70
void Aggregate_Object_Values_VL(void* self,void* output); // 0x14069bdc0
void Print_Script_Value_A_VL(std::uintptr_t owner,std::uint32_t id,void* input); // 0x140737010
void Print_Script_Value_B_VL(std::uintptr_t owner,std::uint32_t id,void* input); // 0x140734040
void Print_Script_Value_C_VL(std::uintptr_t owner,std::uint32_t id,void* input); // 0x14066cda0
void Print_Script_Value_D_VL(std::uintptr_t owner,std::uint32_t id,void* input); // 0x1406611a0
void Sort_Object_Keys_VL(void** first,void** last,std::int64_t budget,std::uint8_t predicate); // 0x1401b0eb0
void Sort_Collision_Keys_VL(void** first,void** last,std::int64_t budget,std::uint8_t predicate); // 0x140503f10
void Quantize_Bounds_Tree_VL(void* self,const float* minimum,const float* maximum,void* output,void* indices); // 0x1401a41b0
std::uint8_t Intersect_Quantized_Tree_VL(void* self,void* entry,const float* minimum,const float* maximum,void* query); // 0x1401a2ab0
void Subdivide_Sphere_Edge_VL(const float* a,const float* b,const float* extra,void* list,void* iterator,float scale,float threshold); // 0x1404cc780
void Optimize_Path_Interval_VL(void* self,void* path,float start,float end); // 0x1405a4130
void Enumerate_Files_Recursive_VL(const char* directory,const char* extension,std::uint8_t recurse,void* output); // 0x1401bbd60
void Enumerate_UPnP_Children_VL(void* self,void* device); // 0x140224990
std::uintptr_t Move_Object_And_Team_VL(void* self,const float* position,std::uint8_t skipState,std::uint8_t stop); // 0x14039f800
void Handle_Replay_Save_Event_VL(void* event); // 0x1400e0f20
void Parse_Radar_Database_VL(void* self,void* cursor); // 0x1403572c0
}
