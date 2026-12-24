#pragma once
#include <cstdint>
#include <string>
namespace leaf {
void Issue_Global_Escort_Order_XV(void* target,std::uint8_t audio); // 0x140037230
void Process_All_Sorted_Object_Keys_XV(void* context); // 0x14018a6c0
bool Initialize_Tactical_Evaluators_XV(void* self); // 0x1406d33e0
void* Construct_Galactic_Free_Store_XV(void* self,void* owner); // 0x14068eaf0
void* Construct_Galactic_Task_Force_XV(void* self); // 0x1406cce20
void* Construct_Space_Task_Force_XV(void* self); // 0x1406e4810
void Initialize_Player_Evaluators_XV(void* self); // 0x1406e09c0
void Sort_Dialog_Control_Preserve_Selection_XV(void* self,std::int32_t id,const std::string* key,void* comparator,std::uint8_t update); // 0x1401c4a10
void Resample_Spline_Mesh_XV(void* self); // 0x140156720
bool Evaluate_Signed_Object_Value_XV(void* self,void* context,double* output); // 0x14065f000
std::uint32_t Load_Movement_Data_XV(void* self,void* stream); // 0x14055b640
std::uint32_t Load_Owner_Groups_XV(void* self,void* stream); // 0x1403befb0
void Build_Direct_Movement_Path_XV(void* self,void* object); // 0x1404c8910
void Build_Curved_Movement_Path_XV(void* self,void* object); // 0x1404c8b90
void Transfer_Contained_Object_XV(void* self,void* object); // 0x1404446b0
std::uint32_t Update_Visibility_Cells_XV(void* self,void* object,std::uint32_t frame); // 0x1405373c0
void* Construct_Task_Force_Definition_XV(void* self,void* input); // 0x14066f5d0
void Collect_Default_Production_Records_XV(void* self,void* context); // 0x140727940
void Display_Chat_Message_XV(void* self); // 0x140049cd0
std::uint32_t Initialize_Enum_Managers_XV(); // 0x14046ea70
std::uint64_t Search_Region_Path_XV(void* self,void* output); // 0x1405a3020
float* Group_Formation_Placement_XV(void* self,float* output,void* objects,void* order,void* accepted); // 0x1405d2060
}
